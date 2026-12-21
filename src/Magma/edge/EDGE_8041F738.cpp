#include "mgm_mode_edge.h"
#pragma fp_contract off
#ifdef RS2_NATIVE
#include <math.h>
#endif

namespace SIMD {
struct Quaternion { float x, y, z, w; };
}

extern double lbl_8054F068;  // 2^52 + 2^31 (unsigned-to-float magic)
extern float lbl_8054F078;   // 1.0
extern float lbl_8054F0DC;   // 0.5
extern float lbl_8054F1D8;   // 3.0
extern float lbl_8054F418;   // 1/sqrt(2) (component offset)
extern float lbl_8054F420;   // sqrt(2)/32767 (component scale)

// NONMATCHING: 81% register allocation and load/op scheduling of the three component conversions
// Unpacks a rotation quaternion from 6 bytes: three 15-bit components and a 2-bit index of the dropped
// (largest) component, which is recomputed as sqrt(1 - x^2 - y^2 - z^2).
void _edgeAnimDecompressRotation(SIMD::Quaternion* q, const unsigned char* p) {
    unsigned short h = *(const unsigned short*)p;
    unsigned long w = *(const unsigned long*)(p + 2);
    long a1 = h & 0x7FFF;
    long a2 = w >> 17;
    long a3 = (w >> 2) & 0x7FFF;
    long mode = w & 3;
    float c1 = lbl_8054F420 * (float)a1 - lbl_8054F418;
    float c2 = lbl_8054F420 * (float)a2 - lbl_8054F418;
    float c3 = lbl_8054F420 * (float)a3 - lbl_8054F418;
    float x = ((lbl_8054F078 - c1 * c1) - c2 * c2) - c3 * c3;
#ifdef RS2_NATIVE
    float wv = sqrtf(x);
#else
    // The square root is the engine's inline one (frsqrte + one Newton step), register variables in this order.
    register float wv;
    register float xr = x;
    register float y;
    register float yy;
    register float half = lbl_8054F0DC;
    register float three = lbl_8054F1D8;
    asm {
        frsqrte y, xr
        fmuls yy, y, y
        fmuls y, y, half
        fnmsubs yy, yy, xr, three
        fmuls y, yy, y
        fmuls wv, xr, y
    }
#endif
    switch (mode) {
    case 0:
        q->x = wv; q->y = c1; q->z = c2; q->w = c3;
        break;
    case 1:
        q->x = c1; q->y = wv; q->z = c2; q->w = c3;
        break;
    case 2:
        q->x = c1; q->y = c2; q->z = wv; q->w = c3;
        break;
    default:
        q->x = c1; q->y = c2; q->z = c3; q->w = wv;
        break;
    }
}

// Unsigned integer that holds a pointer (32 bits on the Wii).
#ifdef RS2_NATIVE
#include <stdint.h>
typedef uintptr_t EdgeAnimUPtr;
#else
typedef unsigned long EdgeAnimUPtr;
#endif

// How a frame set stores its keyframes. A frame set covers the frames 0 .. n+1, n = number of intra frames (at most
// 128). Frame 0 (initial) and frame n+1 (final, shared with the next frame set) have a key for every animated
// channel. For the frames between, each channel has n bits, most significant bit first: bit k set = there is a key
// for frame k + 1. The keys of a channel are consecutive in the intra block.

// Key search state of one frame set evaluation.
struct EdgeAnimKeySearch {
    unsigned int setMask[4];    // 0x00  the first n bits set (n = intra frames of the frame set)
    unsigned int frameMask[4];  // 0x10  the first `frame` bits set: the keys at or before the evaluated frame
    unsigned long long left;    // 0x20  address of the key at or before the time (out)
    unsigned long long right;   // 0x28  address of the key after the time (out)
    unsigned int keyCount;      // 0x30  number of intra keys of the channel (out)
    unsigned int frame;         // 0x34  evaluated frame, relative to the frame set
    float frac;                 // 0x38  fraction of a frame past `frame`
};

// 32 bits of the key table that start `sh` bits (0-7) into word k. The table is a big-endian bit stream: fn_8041FC80
// reads it by bytes, so a native loader must not byte-swap it.
#ifdef RS2_NATIVE
static inline unsigned int edgeAnimTableWord(const unsigned char* b, unsigned int sh) {
    unsigned int hi = ((unsigned int)b[0] << 24) | ((unsigned int)b[1] << 16) | ((unsigned int)b[2] << 8) | b[3];
    return (hi << sh) | ((unsigned int)b[4] >> (8 - sh));
}
static inline int __cntlzw(unsigned int x) {
    int n = 0;
    while (n < 32 && (x & (0x80000000u >> n)) == 0) n++;
    return n;
}
#define EDGE_ANIM_TABLE_WORD(p, k, sh) edgeAnimTableWord((const unsigned char*)((p) + (k)), sh)
#else
// PowerPC: a shift by 32 (sh = 0) gives 0.
#define EDGE_ANIM_TABLE_WORD(p, k, sh) (((p)[k] << (sh)) | ((p)[(k) + 1] >> (32 - (sh))))
#endif

static inline unsigned int edgeAnimCountOnes(unsigned int x) {
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x + (x >> 4)) & 0x0F0F0F0F;
    return (x * 0x01010101) >> 24;
}

// Finds the two keys around the evaluated time for one channel. bitOffset = first bit of the channel in bitTable.
// Writes their addresses and the number of intra keys to s; returns the position between them (0 = left, 1 = right).
// NONMATCHING: 49.1% scheduling and register allocation of the four parallel bit counts; logic verified
extern "C" float fn_8041F860(EdgeAnimKeySearch* s, unsigned int keySize, const unsigned char* bitTable,
                             unsigned int bitOffset, const void* initialKey, const void* intraKeys,
                             const void* finalKey) {
    unsigned int left[4];
    unsigned int right[4];
    const unsigned int* p = (const unsigned int*)(bitTable + (bitOffset >> 3));
    unsigned int sh = bitOffset & 7;
    unsigned int b0 = EDGE_ANIM_TABLE_WORD(p, 0, sh) & s->setMask[0];
    right[0] = (b0 & ~s->frameMask[0]) | ~s->setMask[0];
    left[0] = b0 & s->frameMask[0];
    unsigned int b1 = EDGE_ANIM_TABLE_WORD(p, 1, sh) & s->setMask[1];
    right[1] = (b1 & ~s->frameMask[1]) | ~s->setMask[1];
    left[1] = b1 & s->frameMask[1];
    unsigned int b2 = EDGE_ANIM_TABLE_WORD(p, 2, sh) & s->setMask[2];
    right[2] = (b2 & ~s->frameMask[2]) | ~s->setMask[2];
    left[2] = b2 & s->frameMask[2];
    unsigned int b3 = EDGE_ANIM_TABLE_WORD(p, 3, sh) & s->setMask[3];
    right[3] = (b3 & ~s->frameMask[3]) | ~s->setMask[3];
    left[3] = b3 & s->frameMask[3];
    unsigned int total = edgeAnimCountOnes(b0) + edgeAnimCountOnes(b1) + edgeAnimCountOnes(b2) + edgeAnimCountOnes(b3);
    unsigned int before = edgeAnimCountOnes(left[0]) + edgeAnimCountOnes(left[1]) + edgeAnimCountOnes(left[2]) + edgeAnimCountOnes(left[3]);
    unsigned int frame = s->frame;

    int i = 3;
    while (i >= 0 && left[i] == 0) i--;
    int last;
    if (i < 0) last = -1;
    else last = i * 32 + __cntlzw(left[i] & (0 - left[i]));
    unsigned int sinceLeft = frame - last - 1;

    unsigned int n = 0;
    unsigned int first = 0;
    unsigned int w;
    do {
        w = right[n++];
        first += __cntlzw(w);
    } while (w == 0 && n < 4);
    unsigned int toRight = first - frame + 1;

    if (before == 0) s->left = (EdgeAnimUPtr)initialKey;
    else s->left = (EdgeAnimUPtr)intraKeys + (before - 1) * keySize;
    if (before == total) s->right = (EdgeAnimUPtr)finalKey;
    else s->right = (EdgeAnimUPtr)intraKeys + before * keySize;
    s->keyCount = total;
    return ((float)sinceLeft + s->frac) / (float)(toRight + sinceLeft);
}

// Same search as fn_8041F860, with the state passed as separate arguments, 64-bit key addresses and a key table read
// by bytes (probably the library's form for keys in another address space).
// NONMATCHING: 54.6% scheduling and register allocation of the byte loads and the four bit counts; logic verified
extern "C" float fn_8041FC80(unsigned long long* leftKey, unsigned long long* rightKey, unsigned int frame,
                             const unsigned int* setMask, const unsigned int* frameMask, unsigned int keySize,
                             const unsigned char* bitTable, unsigned int bitOffset, unsigned long long initialKey,
                             unsigned long long intraKeys, unsigned long long finalKey, unsigned int* keyCount,
                             float frac) {
    unsigned int left[4];
    unsigned int right[4];
    const unsigned char* p = bitTable + (bitOffset >> 3);
    unsigned int sh = bitOffset & 7;
    unsigned int w0 = ((unsigned int)p[0] << (sh + 24)) | (p[1] << (sh + 16)) | (p[2] << (sh + 8)) | (p[3] << sh) | (p[4] >> (8 - sh));
    unsigned int w1 = ((unsigned int)p[4] << (sh + 24)) | (p[5] << (sh + 16)) | (p[6] << (sh + 8)) | (p[7] << sh) | (p[8] >> (8 - sh));
    unsigned int w2 = ((unsigned int)p[8] << (sh + 24)) | (p[9] << (sh + 16)) | (p[10] << (sh + 8)) | (p[11] << sh) | (p[12] >> (8 - sh));
    unsigned int w3 = ((unsigned int)p[12] << (sh + 24)) | (p[13] << (sh + 16)) | (p[14] << (sh + 8)) | (p[15] << sh) | (p[16] >> (8 - sh));
    left[0] = w0 & frameMask[0];
    left[1] = w1 & frameMask[1];
    left[2] = w2 & frameMask[2];
    left[3] = w3 & frameMask[3];
    unsigned int b0 = w0 & setMask[0];
    unsigned int b1 = w1 & setMask[1];
    unsigned int b2 = w2 & setMask[2];
    unsigned int b3 = w3 & setMask[3];
    unsigned int before = edgeAnimCountOnes(left[0]) + edgeAnimCountOnes(left[1]) + edgeAnimCountOnes(left[2]) + edgeAnimCountOnes(left[3]);
    right[0] = (b0 & ~frameMask[0]) | ~setMask[0];
    right[1] = (b1 & ~frameMask[1]) | ~setMask[1];
    right[2] = (b2 & ~frameMask[2]) | ~setMask[2];
    right[3] = (b3 & ~frameMask[3]) | ~setMask[3];
    unsigned int total = edgeAnimCountOnes(b0) + edgeAnimCountOnes(b1) + edgeAnimCountOnes(b2) + edgeAnimCountOnes(b3);
    int i = 3;
    while (i >= 0 && left[i] == 0) i--;
    int last;
    if (i < 0) last = -1;
    else last = i * 32 + __cntlzw(left[i] & (0 - left[i]));
    unsigned int sinceLeft = frame - last - 1;

    unsigned int n = 0;
    unsigned int first = 0;
    unsigned int w;
    do {
        w = right[n++];
        first += __cntlzw(w);
    } while (w == 0 && n < 4);
    unsigned int toRight = first - frame + 1;

    if (before == 0) *leftKey = initialKey;
    else *leftKey = intraKeys + (before - 1) * keySize;
    if (before == total) *rightKey = finalKey;
    else *rightKey = intraKeys + before * keySize;
    *keyCount = total;
    return ((float)sinceLeft + frac) / (float)(toRight + sinceLeft);
}

struct EdgeAnimVec3 { float v[3]; };

// Joint pose (0x30 bytes): element 3 of the translation is never read or written.
struct EdgeAnimJointTransform {
    SIMD::Quaternion rotation;   // 0x00
    EdgeAnimVec3 translation;    // 0x10
    float translationW;          // 0x1c
    EdgeAnimVec3 scale;          // 0x20
    float scaleW;                // 0x2c  always set to 1
};

// Animation header ("EA03"). Offsets are relative to their own field, 0 = absent. The joint index arrays follow
// at 0x60: constant R, T, S and user, then animated R, T, S and user.
struct EdgeAnimAnimation {
    unsigned int tag;                  // 0x00  0x45413033 "EA03" (checked by the command list processor)
    float duration;                    // 0x04  not read here
    float sampleFrequency;             // 0x08  frames per second (time * this = frame)
    unsigned short sizeHeader;         // 0x0c  not read here
    unsigned short numJoints;          // 0x0e  not read here
    unsigned short unk10;              // 0x10  not read here
    unsigned short numFrameSets;       // 0x12  the last one only holds the final keys of the one before it
    unsigned short unk14;              // 0x14  not read here
    unsigned short numConstR;          // 0x16  channels with one value for the whole animation
    unsigned short numConstT;          // 0x18
    unsigned short numConstS;          // 0x1a
    unsigned short numConstUser;       // 0x1c
    unsigned short numAnimR;           // 0x1e  channels with keyframes
    unsigned short numAnimT;           // 0x20
    unsigned short numAnimS;           // 0x22
    unsigned short numAnimUser;        // 0x24
    unsigned short unk26;              // 0x26
    unsigned int sizeJointWeights;     // 0x28  not 0: the animation has one weight byte per joint
    unsigned int jointWeights;         // 0x2c  address of the weights, or 0
    unsigned int offsetJointWeights;   // 0x30  else their offset from the start of the animation
    unsigned int offsetFrameSetDma;    // 0x34  {size, offset of the frame set} per frame set
    unsigned int offsetFrameSetInfo;   // 0x38  {u16 first frame, u16 intra frames} per frame set
    unsigned int offsetConstR;         // 0x3c  6 bytes each (_edgeAnimDecompressRotation)
    unsigned int offsetConstT;         // 0x40  3 floats each
    unsigned int offsetConstS;         // 0x44  3 floats each
    unsigned int offsetConstUser;      // 0x48  1 float each
    unsigned int offsetPackingSpecs;   // 0x4c  not 0: bit-packed keys
    unsigned int unk50[4];             // 0x50
    unsigned short jointIndices[1];    // 0x60
};

// Frame set header: byte sizes of the blocks that follow it, in this order. The initial keys of the next frame set
// are the final keys of this one, so that header and its first four blocks are always loaded with it.
struct EdgeAnimFrameSet {
    unsigned short sizeInitialR;       // 0x00
    unsigned short sizeInitialT;       // 0x02
    unsigned short sizeInitialS;       // 0x04
    unsigned short sizeInitialUser;    // 0x06
    unsigned short sizeIntraR;         // 0x08
    unsigned short sizeIntraT;         // 0x0a
    unsigned short sizeIntraS;         // 0x0c  (the user keys after it start on a multiple of 4)
    unsigned short sizeIntraUser;      // 0x0e  (the next frame set after it starts on a multiple of 16)
    unsigned char data[1];             // 0x10
};

// 128-bit mask with the first n bits set (n <= 128), as four words, most significant bit first.
static inline void edgeAnimMakeMask(unsigned int* mask, unsigned int n) {
    long long hi, lo;
    if (n > 64) {
        hi = -1LL;
        lo = -1LL << (128 - n);
    } else if (n != 0) {
        hi = -1LL << (64 - n);
        lo = 0;
    } else {
        hi = 0;
        lo = 0;
    }
    mask[0] = (unsigned int)(hi >> 32);
    mask[1] = (unsigned int)hi;
    mask[2] = (unsigned int)(lo >> 32);
    mask[3] = (unsigned int)lo;
}

static inline void edgeAnimLoadVec3(float& x, float& y, float& z, const EdgeAnimVec3* p) {
    EdgeAnimVec3 v = *p;
    x = v.v[0];
    y = v.v[1];
    z = v.v[2];
}

// Two paired singles: copies a quaternion.
#ifdef RS2_NATIVE
typedef SIMD::Quaternion EdgeAnimQuatPair;
#else
struct EdgeAnimQuatPair { __vec2x32float__ xy, zw; };
#endif

extern "C" void fn_80421F54(float* out, const float* a, const float* b, const float* t);   // slerp

#define EDGE_ANIM_OFFSET(type, field) ((field) != 0 ? (const type*)((const unsigned char*)&(field) + (field)) : 0)
#define EDGE_ANIM_ALIGN(n, a) (((n) + ((a) - 1)) & ~((a) - 1))

// Evaluates one frame set of an animation at frame + frac (frame is relative to the frame set) into a joint pose and,
// if `user` is not 0, into the user channel array. Only the channels that the animation has are written.
// Rotations: slerp of two 48-bit keys; translations, scales and user channels: lerp of uncompressed floats.
// Native port: frameSet must stay aligned to 16 bytes (the block addresses are rounded in memory).
// NONMATCHING: 82.9% register allocation (the constant data pointers are spilled here); logic verified
extern "C" void _edgeAnimEvaluate(EdgeAnimJointTransform* joints, float* user, const EdgeAnimAnimation* anim,
                                  const EdgeAnimFrameSet* frameSet, unsigned int numIntraFrames, unsigned int frame,
                                  float frac) {
    unsigned int numConstR, numConstT, numConstS, numConstUser;
    unsigned int numAnimR, numAnimT, numAnimS, numAnimUser;
    const unsigned char *initialR, *initialT, *initialS, *initialUser;   // keys of the first frame
    const unsigned char *intraR, *intraT, *intraS, *intraUser;           // keys of the intra frames
    const unsigned char *finalR, *finalT, *finalS, *finalUser;           // keys of the last frame
    const unsigned char* bitTable;                                       // which intra frames have a key
    const unsigned short *constRIndex, *constTIndex, *constSIndex, *constUserIndex;
    const unsigned short *animRIndex, *animTIndex, *animSIndex, *animUserIndex;
    bool packed;
    unsigned int bitR, bitT, bitS, bitUser;
    const EdgeAnimVec3 *constT, *constS;
    const float* constUser;
    const unsigned char* constR;

    constR = EDGE_ANIM_OFFSET(unsigned char, anim->offsetConstR);
    constT = EDGE_ANIM_OFFSET(EdgeAnimVec3, anim->offsetConstT);
    constS = EDGE_ANIM_OFFSET(EdgeAnimVec3, anim->offsetConstS);
    constUser = EDGE_ANIM_OFFSET(float, anim->offsetConstUser);
    numConstR = anim->numConstR;
    numConstT = anim->numConstT;
    numConstS = anim->numConstS;
    numConstUser = anim->numConstUser;
    numAnimR = anim->numAnimR;
    numAnimT = anim->numAnimT;
    numAnimS = anim->numAnimS;
    numAnimUser = anim->numAnimUser;

    // Blocks of the frame set. With fewer than two frame sets there is no animated channel, and the pointers stay unset.
    if (anim->numFrameSets >= 2) {
        initialR = frameSet->data;
        initialT = initialR + frameSet->sizeInitialR;
        initialS = initialT + frameSet->sizeInitialT;
        initialUser = initialS + frameSet->sizeInitialS;
        bitTable = initialUser + frameSet->sizeInitialUser;
        intraR = bitTable + ((numIntraFrames * (numAnimR + numAnimT + numAnimS + numAnimUser) + 7) >> 3);
        intraT = intraR + frameSet->sizeIntraR;
        intraS = intraT + frameSet->sizeIntraT;
        intraUser = (const unsigned char*)EDGE_ANIM_ALIGN((EdgeAnimUPtr)(intraS + frameSet->sizeIntraS), (EdgeAnimUPtr)4);
        const EdgeAnimFrameSet* next =
            (const EdgeAnimFrameSet*)EDGE_ANIM_ALIGN((EdgeAnimUPtr)(intraUser + frameSet->sizeIntraUser), (EdgeAnimUPtr)16);
        finalR = next->data;
        finalT = finalR + next->sizeInitialR;
        finalS = finalT + next->sizeInitialT;
        finalUser = finalS + next->sizeInitialS;
    }

    // Joint (or user channel) index arrays, each padded to a multiple of 8 bytes (the first one to 16).
    constRIndex = anim->jointIndices;
    constTIndex = constRIndex + EDGE_ANIM_ALIGN(numConstR, 8);
    constSIndex = constTIndex + EDGE_ANIM_ALIGN(numConstT, 4);
    constUserIndex = constSIndex + EDGE_ANIM_ALIGN(numConstS, 4);
    animRIndex = constUserIndex + EDGE_ANIM_ALIGN(numConstUser, 4);
    animTIndex = animRIndex + EDGE_ANIM_ALIGN(numAnimR, 4);
    animSIndex = animTIndex + EDGE_ANIM_ALIGN(numAnimT, 4);
    animUserIndex = animSIndex + EDGE_ANIM_ALIGN(numAnimS, 4);

    // First bit of each channel group in the key table.
    bitR = 0;
    bitT = bitR + numAnimR * numIntraFrames;
    bitS = bitT + numAnimT * numIntraFrames;
    bitUser = bitS + numAnimS * numIntraFrames;

    packed = anim->offsetPackingSpecs != 0;

    EdgeAnimKeySearch s;
    s.frame = frame;
    s.frac = frac;
    edgeAnimMakeMask(s.setMask, numIntraFrames);
    edgeAnimMakeMask(s.frameMask, frame);

    // Bit-packed keys are not supported: the pose keeps what the caller put in it.
    if (packed) return;

    unsigned int i;
    for (i = 0; i < numConstR; i++) {
        _edgeAnimDecompressRotation(&joints[*constRIndex].rotation, constR);
        constRIndex++;
        constR += 6;
    }

    float slerp[4];
    slerp[1] = 0.99f;   // above this dot product the slerp is a plain lerp
    for (i = 0; i < numAnimR; i++) {
        SIMD::Quaternion q0, q1, q;
        // Both searches give the same result; the original calls them both.
        fn_8041FC80(&s.left, &s.right, s.frame, s.setMask, s.frameMask, 6, bitTable, bitR, (EdgeAnimUPtr)initialR,
                    (EdgeAnimUPtr)intraR, (EdgeAnimUPtr)finalR, &s.keyCount, s.frac);
        slerp[0] = fn_8041F860(&s, 6, bitTable, bitR, initialR, intraR, finalR);
        _edgeAnimDecompressRotation(&q0, (const unsigned char*)(EdgeAnimUPtr)s.left);
        _edgeAnimDecompressRotation(&q1, (const unsigned char*)(EdgeAnimUPtr)s.right);
        unsigned int joint = *animRIndex;
        fn_80421F54(&q.x, &q0.x, &q1.x, slerp);
        *(EdgeAnimQuatPair*)&joints[joint].rotation = *(EdgeAnimQuatPair*)&q;
        animRIndex++;
        initialR += 6;
        finalR += 6;
        intraR += s.keyCount * 6;
        bitR += numIntraFrames;
    }

    for (i = 0; i < numConstT; i++) {
        joints[constTIndex[i]].translation = constT[i];
    }
    for (i = 0; i < numAnimT; i++) {
        float t = fn_8041F860(&s, 12, bitTable, bitT, initialT, intraT, finalT);
        EdgeAnimJointTransform* out = &joints[*animTIndex++];
        float ax, ay, az, bx, by, bz;
        edgeAnimLoadVec3(ax, ay, az, (const EdgeAnimVec3*)(EdgeAnimUPtr)s.left);
        edgeAnimLoadVec3(bx, by, bz, (const EdgeAnimVec3*)(EdgeAnimUPtr)s.right);
        out->translation.v[0] = ax + (bx - ax) * t;
        out->translation.v[1] = ay + (by - ay) * t;
        out->translation.v[2] = az + (bz - az) * t;
        initialT += 12;
        finalT += 12;
        intraT += s.keyCount * 12;
        bitT += numIntraFrames;
    }

    for (i = 0; i < numConstS; i++) {
        EdgeAnimJointTransform* out = &joints[constSIndex[i]];
        out->scale = constS[i];
        out->scaleW = 1.0f;
    }
    for (i = 0; i < numAnimS; i++) {
        float t = fn_8041F860(&s, 12, bitTable, bitS, initialS, intraS, finalS);
        EdgeAnimJointTransform* out = &joints[*animSIndex++];
        float ax, ay, az, bx, by, bz;
        edgeAnimLoadVec3(ax, ay, az, (const EdgeAnimVec3*)(EdgeAnimUPtr)s.left);
        edgeAnimLoadVec3(bx, by, bz, (const EdgeAnimVec3*)(EdgeAnimUPtr)s.right);
        out->scale.v[0] = ax + (bx - ax) * t;
        out->scale.v[1] = ay + (by - ay) * t;
        out->scale.v[2] = az + (bz - az) * t;
        out->scaleW = 1.0f;
        initialS += 12;
        finalS += 12;
        intraS += s.keyCount * 12;
        bitS += numIntraFrames;
    }

    if (user != 0) {
        for (i = 0; i < numConstUser; i++) {
            user[constUserIndex[i]] = constUser[i];
        }
        for (i = 0; i < numAnimUser; i++) {
            float t = fn_8041F860(&s, 4, bitTable, bitUser, initialUser, intraUser, finalUser);
            float a = *(const float*)(EdgeAnimUPtr)s.left;
            float b = *(const float*)(EdgeAnimUPtr)s.right;
            user[*animUserIndex++] = a * (1.0f - t) + b * t;
            initialUser += 4;
            finalUser += 4;
            intraUser += s.keyCount * 4;
            bitUser += numIntraFrames;
        }
    }
}

// Layout of the SPU job state (fields at the offsets the code writes).
struct EdgeAnimSpuState {
    unsigned long n;             // 0x00
    unsigned long d0;            // 0x04
    unsigned long d1;            // 0x08
    unsigned long d2;            // 0x0c
    unsigned long bufferBytes;   // 0x10
    unsigned long extraBytes;    // 0x14
    unsigned long d3;            // 0x18
    unsigned long slotCount;     // 0x1c
    unsigned long t20;           // 0x20
    unsigned long t24;           // 0x24
    unsigned long slotBytes;     // 0x28
    unsigned long matrixBytes;   // 0x2c
    unsigned long scalarBytes;   // 0x30
    unsigned long alignedF;      // 0x34
    unsigned long c38;           // 0x38
    unsigned long z3c;           // 0x3c
    unsigned long lastSlot;      // 0x40
};
struct EdgeAnimSpuPair { unsigned long a, b; };

// NONMATCHING: 80.5% scheduling and register allocation for aligned sizes and buffer addresses.
extern "C" void edgeAnimSpuInitialize(EdgeAnimSpuState* s, const EdgeAnimSpuPair* tab, unsigned long n,
                                      unsigned long base, unsigned long remaining, unsigned long f, unsigned long g,
                                      unsigned long h, unsigned long i) {
    unsigned long bufferBytes = ((h + 15) & ~15UL) + 0x100;
    unsigned long extraBytes = (i + 15) & ~15UL;
    unsigned long stride = bufferBytes + extraBytes;
    unsigned long matrixSize = ((f + 4) & ~3UL) * 0x30;
    unsigned long scalarSize = ((g + 4) << 2) & ~15UL;
    unsigned long matrixBytes = (matrixSize + 15) & ~15UL;
    unsigned long scalarBytes = (scalarSize + 15) & ~15UL;
    unsigned long alignedF = (f + 3) & ~3UL;
    unsigned long alignedG = (g + 3) & ~3UL;
    unsigned long slotBytes = matrixBytes + scalarBytes + ((alignedF + alignedG + 15) & ~15UL) + 16;

    // Reserve three equal buffers before dividing the remaining space into slots.
    s->d0 = base;
    base += stride;
    remaining -= stride;
    s->d1 = base;
    base += stride;
    remaining -= stride;
    s->d2 = base;
    base += stride;
    remaining -= stride;

    unsigned long slotCount = remaining / slotBytes;
    s->bufferBytes = bufferBytes;
    s->extraBytes = extraBytes;
    s->slotBytes = slotBytes;
    s->c38 = 16;
    s->matrixBytes = matrixBytes;
    s->scalarBytes = scalarBytes;
    s->alignedF = alignedF;
    s->d3 = base;
    s->slotCount = slotCount;
    s->n = n;
    if (n < 6) {
        s->t20 = tab[n].b;
        s->t24 = tab[n].a / slotBytes;
    } else {
        s->t20 = 0;
        s->t24 = 0;
    }
    s->z3c = 0;
    s->lastSlot = s->slotCount - 1;
}
