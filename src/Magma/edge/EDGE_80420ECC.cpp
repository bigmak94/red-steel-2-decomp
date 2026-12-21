#include "mgm_mode_edge.h"
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
// Evaluation context (edgeAnimSpuInitialize fills it): three work buffers for the command pipeline and the pose stack,
// a ring of `cap` poses. A pose that would be overwritten is saved in `hist` first.
struct EdgeAnimPoseStack {
    unsigned long f0;
    unsigned char* buffer[3];   // 0x04 one per pipeline slot: bufferBytes, then customBytes for the callbacks
    unsigned long bufferBytes;  // 0x10
    unsigned long customBytes;  // 0x14
    unsigned char* data;     // 0x18
    unsigned long cap;       // 0x1c
    unsigned char* hist;     // 0x20
    unsigned long histN;     // 0x24
    unsigned long stride;    // 0x28
    unsigned long off0;      // 0x2c
    unsigned long off1;      // 0x30
    unsigned long off2;      // 0x34
    unsigned long off3;      // 0x38
    unsigned long count;     // 0x3c
    unsigned long cur;       // 0x40
};
// Arrays of one pose: 0 joints, 1 joint weights, 2 user channels, 3 user weights, 4 flag word (bit 0 = the joint
// weights are used, bit 1 = the user weights are used).
struct EdgeAnimPose { unsigned char* p[5]; };
extern "C" int edgeAnimPoseStackGetPose(EdgeAnimPoseStack* s, EdgeAnimPose* out, unsigned long depth) {
    unsigned long idx;
    if (s->cur >= depth) idx = s->cur - depth;
    else idx = s->cap + s->cur - depth;
    unsigned char* base = s->data + s->stride * idx;
    unsigned char* a = base + s->off0;
    unsigned char* b = a + s->off1;
    unsigned char* c = b + s->off3;
    unsigned char* d = c + s->off2;
    out->p[0] = base;
    out->p[1] = c;
    out->p[2] = a;
    out->p[3] = d;
    out->p[4] = b;
    return 0;
}
extern "C" void edgeAnimPoseStackPush(EdgeAnimPoseStack* s) {
    if (s->cur == s->cap - 1) s->cur = 0;
    else s->cur = s->cur + 1;
    unsigned long n = ++s->count;
    if (n < s->cap) return;
    unsigned long nxt = s->cur + 1;
    if (nxt == s->cap) nxt = 0;
    unsigned long k = n - s->cap;
    if (k >= s->histN) return;
    if (s->hist == 0) return;
    memcpy(s->hist + k * s->stride, s->data + nxt * s->stride, s->stride);
}
// Skeleton header (the animated joints and user channels).
struct EdgeAnimBlendState {
    unsigned char pad0[0xc];
    unsigned short jointCount;   // 0xc
    unsigned short userCount;    // 0xe
    unsigned char pad1[4];
    unsigned int basePoseOff;    // 0x14 base pose, one EdgeAnimJoint per joint (offset from this field)
    unsigned char pad2[0x10];
    unsigned int userOff;        // 0x28 one flag byte per user channel (offset from this field, 0 = none)
};
extern "C" void edgeAnimBlendJointsLinear(void* out, unsigned char* outFlags, void* a, unsigned char* flagsA,
                                          void* b, unsigned char* flagsB, unsigned long count, float t);
extern "C" void edgeAnimBlendJointsRelative(void* out, unsigned char* outFlags, void* a, unsigned char* flagsA,
                                            void* ref, unsigned char* flagsR, unsigned long mode, unsigned long count, float t);
extern "C" void edgeAnimBlendUserLinear(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                        float* b, unsigned char* flagsB, unsigned char* flagsC,
                                        unsigned long count, float t);
extern "C" void edgeAnimBlendUserRelative(float* out, unsigned char* outFlags, float* a, unsigned char* flagsA,
                                          float* ref, unsigned char* flagsR, unsigned char* flagsC,
                                          unsigned long mode, float t, unsigned long count);
// Blends the poses at depths da (result), db and dc (inputs) of the pose stack. The blend operation (0-6) selects
// linear (0x100) or relative blending (0x0, 0x10, 0x11); the flag word of each input says which of its weights are
// used. The result has both kinds of weights (bits 0-1 set).
extern "C" void edgeAnimBlendPose(EdgeAnimPoseStack* s, unsigned long da, unsigned long db, unsigned long dc,
                                  long mode, const EdgeAnimBlendState* st, float t) {
    EdgeAnimPose A __attribute__((aligned(16)));
    EdgeAnimPose B __attribute__((aligned(16)));
    EdgeAnimPose C __attribute__((aligned(16)));
    edgeAnimPoseStackGetPose(s, &A, da);
    edgeAnimPoseStackGetPose(s, &B, db);
    edgeAnimPoseStackGetPose(s, &C, dc);
    unsigned int useUserB, useUserC;
    unsigned char* userFlags = st->userOff != 0 ? (unsigned char*)&st->userOff + st->userOff : 0;
    unsigned int flagsC = *(unsigned int*)C.p[4];
    unsigned int flagsB = *(unsigned int*)B.p[4];
    unsigned int useJointsC = flagsC & 1;
    useUserC = (flagsC >> 1) & 1;
    unsigned int useJointsB = flagsB & 1;
    useUserB = (flagsB >> 1) & 1;
    int m;
    switch (mode) {
    case 1: case 2: m = 0; break;
    case 5: case 6: m = 0x11; break;
    case 3: case 4: m = 0x10; break;
    default: m = 0x100; break;
    }
    if (m == 0x100) {
        unsigned char* weightsC = useJointsC ? C.p[1] : 0;
        unsigned char* weightsB = useJointsB ? B.p[1] : 0;
        edgeAnimBlendJointsLinear(A.p[0], A.p[1], B.p[0], weightsB, C.p[0], weightsC, st->jointCount, t);
        if (st->userCount != 0) {
            unsigned char* userWeightsC = useUserC ? C.p[3] : 0;
            unsigned char* userWeightsB = useUserB ? B.p[3] : 0;
            edgeAnimBlendUserLinear((float*)A.p[2], A.p[3], (float*)B.p[2], userWeightsB,
                                    (float*)C.p[2], userWeightsC, userFlags, st->userCount, t);
        }
    } else {
        unsigned char* weightsC = useJointsC ? C.p[1] : 0;
        unsigned char* weightsB = useJointsB ? B.p[1] : 0;
        edgeAnimBlendJointsRelative(A.p[0], A.p[1], B.p[0], weightsB, C.p[0], weightsC, m, st->jointCount, t);
        if (st->userCount != 0) {
            unsigned char* userWeightsC = useUserC ? C.p[3] : 0;
            unsigned char* userWeightsB = useUserB ? B.p[3] : 0;
            edgeAnimBlendUserRelative((float*)A.p[2], A.p[3], (float*)B.p[2], userWeightsB,
                                      (float*)C.p[2], userWeightsC, userFlags, m, t, st->userCount);
        }
    }
    *(unsigned int*)A.p[4] |= 3;
}

// Unsigned integer that holds a pointer (32 bits on the Wii).
#ifdef RS2_NATIVE
#include <stdint.h>
typedef uintptr_t EdgeAnimUPtr;
#else
typedef unsigned long EdgeAnimUPtr;
#endif

// Animation header ("EA03"), see EDGE_8041F738.cpp. Offsets are relative to their own field, 0 = absent.
struct EdgeAnimAnimation {
    unsigned int tag;                  // 0x00  0x45413033 "EA03"
    float duration;                    // 0x04
    float sampleFrequency;             // 0x08  frames per second (time * this = frame)
    unsigned short sizeHeader;         // 0x0c
    unsigned short numJoints;          // 0x0e
    unsigned short unk10;              // 0x10
    unsigned short numFrameSets;       // 0x12
    unsigned short unk14[10];          // 0x14
    unsigned int sizeJointWeights;     // 0x28  not 0: the animation has per-joint weights
    unsigned int addrJointWeights;     // 0x2c  their address, or 0: use the offset
    unsigned int offsetJointWeights;   // 0x30  relative to the start of the animation
    unsigned int offsetFrameSetDma;    // 0x34  {size, offset of the frame set} per frame set
    unsigned int offsetFrameSetInfo;   // 0x38  {u16 first frame, u16 intra frames} per frame set
};
struct EdgeAnimFrameSetInfo { unsigned short firstFrame, numIntraFrames; };
struct EdgeAnimFrameSetDma { unsigned int size, offset; };   // offset from the start of the animation

// Blend tree records, 16 bytes each (same definitions in EDGE_80421CB0.cpp).
struct EdgeAnimBlendLeaf {             // evaluate an animation
    const unsigned char* animation;    // 0x00  EdgeAnimAnimation
    unsigned short f4;                 // 0x04  not read by edgeAnim
    unsigned short flags;              // 0x06  bit 0 = mirror the result
    float time;                        // 0x08  seconds
    unsigned long userData;            // 0x0c  not read by edgeAnim
};
struct EdgeAnimBlendBranch {           // blend two results
    unsigned short operation;          // 0x00  0 linear; 1, 2 add; 3, 4 add at full weight; 5, 6 subtract
    unsigned short left;               // 0x02  child index, bit 14 = branch, bit 15 = leaf
    unsigned short right;              // 0x04
    unsigned short flags;              // 0x06  bit 0 = mirror the result
    float alpha;                       // 0x08  blend weight
    unsigned long userData;            // 0x0c  not read by edgeAnim
};

enum {
    EDGE_ANIM_CMD_END = 0,
    EDGE_ANIM_CMD_EVAL = 1,            // evaluate a leaf into the top pose
    EDGE_ANIM_CMD_PUSH_EVAL = 2,       // the same into a new pose
    EDGE_ANIM_CMD_BLEND_POP = 3,       // blend the two top poses into the lower one, drop the top one
    EDGE_ANIM_CMD_MIRROR = 4           // mirror the top pose
                                       // other values: user commands
};
struct EdgeAnimCommand { long type; const void* arg; };   // arg: blend tree record

// User callbacks. stage: -2 = first look at the command, -1 = one command later, 0 = the command was executed.
typedef void (*EdgeAnimLeafCallback)(EdgeAnimPoseStack* ctx, const EdgeAnimBlendLeaf* leaf, const EdgeAnimAnimation* anim,
                                     const EdgeAnimBlendState* skeleton, int stage, int tag, void* customBuffer);
typedef void (*EdgeAnimBranchCallback)(EdgeAnimPoseStack* ctx, const EdgeAnimBlendBranch* branch,
                                       const EdgeAnimBlendState* skeleton, int stage, int tag, void* customBuffer);
typedef void (*EdgeAnimUserCallback)(EdgeAnimPoseStack* ctx, const void* arg, const EdgeAnimBlendState* skeleton,
                                     int stage, int tag, void* customBuffer, long type);

extern "C" void _edgeAnimCopyQuadwords__FPvPCvUi(void* dst, const void* src, unsigned int n);
extern "C" int printf(const char* fmt, ...);
extern "C" unsigned long fn_802A61DC(float f);   // float -> unsigned
extern "C" void _edgeAnimMirrorJoints(void* joints, void* weights, const void* mirror, int count);
extern "C" void _edgeAnimEvaluate(void* joints, float* user, const EdgeAnimAnimation* anim, const void* frameSet,
                                  unsigned int numIntraFrames, unsigned int frame, float frac);

#define EDGE_ANIM_OFFSET(type, field) ((field) != 0 ? (const type*)((const unsigned char*)&(field) + (field)) : 0)

static inline void* edgeAnimCustomBuffer(EdgeAnimPoseStack* ctx, int slot) {
    return ctx->customBytes != 0 ? ctx->buffer[slot] + ctx->bufferBytes : 0;
}

// Drops the top pose and reloads the pose that its slot held before from `hist`.
static inline void edgeAnimPoseStackPop(EdgeAnimPoseStack* s) {
    unsigned long cur = s->cur;
    if (cur == 0) s->cur = s->cap - 1;
    else s->cur = cur - 1;
    if (s->count > s->cap) {
        unsigned long k = s->count - s->cap - 1;
        if (k < s->histN && s->hist != 0 && s->hist != 0) {   // the original tests it twice
            memcpy(s->data + cur * s->stride, s->hist + k * s->stride, s->stride);
        }
    }
    s->count--;
}

// Runs a command list. The result is the top pose of the stack.
// NONMATCHING: 99.9% two independent parameter moves of the prologue swapped; logic verified
// On the PlayStation 3 every command goes through three stages, one per pass of the loop
// (fetch the animation header, fetch the frame set, execute); the stages and their three slots are still here.
extern "C" void edgeAnimProcessCommandList(EdgeAnimPoseStack* ctx, const EdgeAnimCommand* cmd0,
                                           const EdgeAnimBlendState* skeleton, const void* mirror, int mirrorCount,
                                           EdgeAnimBranchCallback branchCallback, EdgeAnimLeafCallback leafCallback,
                                           EdgeAnimUserCallback userCallback) {
    EdgeAnimCommand none __attribute__((aligned(16)));
    EdgeAnimFrameSetInfo infos[3] __attribute__((aligned(16)));
    const EdgeAnimAnimation* anims[3] __attribute__((aligned(16)));
    const unsigned char* frameSets[3] __attribute__((aligned(16)));
    EdgeAnimPose pose __attribute__((aligned(16)));
    EdgeAnimPose mirrorPose __attribute__((aligned(16)));

    none.type = EDGE_ANIM_CMD_END;
    const EdgeAnimCommand* cmd2 = &none;
    const EdgeAnimCommand* cmd1 = &none;
    int slot2 = 0;
    int slot1 = 1;
    int slot0 = 2;

    while (cmd2->type != EDGE_ANIM_CMD_END || cmd1->type != EDGE_ANIM_CMD_END || cmd0->type != EDGE_ANIM_CMD_END) {
        // Stage 1: find the animation.
        switch (cmd0->type) {
        case EDGE_ANIM_CMD_END:
        case EDGE_ANIM_CMD_MIRROR:
            break;
        case EDGE_ANIM_CMD_EVAL:
        case EDGE_ANIM_CMD_PUSH_EVAL: {
            const EdgeAnimBlendLeaf* leaf = (const EdgeAnimBlendLeaf*)cmd0->arg;
            anims[slot0] = (const EdgeAnimAnimation*)leaf->animation;
            if (leafCallback != 0) {
                leafCallback(ctx, (const EdgeAnimBlendLeaf*)cmd0->arg, 0, skeleton, -2, slot0 + 25,
                             edgeAnimCustomBuffer(ctx, slot0));
            }
            break;
        }
        case EDGE_ANIM_CMD_BLEND_POP:
            if (branchCallback != 0) {
                branchCallback(ctx, (const EdgeAnimBlendBranch*)cmd0->arg, skeleton, -2, slot0 + 25,
                               edgeAnimCustomBuffer(ctx, slot0));
            }
            break;
        default:
            if (userCallback != 0) {
                userCallback(ctx, cmd0->arg, skeleton, -2, slot0 + 25, edgeAnimCustomBuffer(ctx, slot0), cmd0->type);
            }
            break;
        }

        // Stage 2: find the frame set that contains the time.
        switch (cmd1->type) {
        case EDGE_ANIM_CMD_END:
        case EDGE_ANIM_CMD_MIRROR:
            break;
        case EDGE_ANIM_CMD_EVAL:
        case EDGE_ANIM_CMD_PUSH_EVAL: {
            const EdgeAnimAnimation* anim = anims[slot1];
            if (anim->tag != 0x45413033) printf("edgeAnim: unexpected animation tag\n");
            const EdgeAnimFrameSetInfo* info = EDGE_ANIM_OFFSET(EdgeAnimFrameSetInfo, anim->offsetFrameSetInfo);
            unsigned int low = 0;
            unsigned int high = anim->numFrameSets - 1;
            float time = ((const EdgeAnimBlendLeaf*)cmd1->arg)->time * anim->sampleFrequency;
            if (time < 0.0f) time = 0.0f;
            unsigned short frame = (unsigned short)time;
            while (low + 1 < high) {
                unsigned int mid = (low + high) >> 1;
                unsigned int before = (unsigned int)(frame - info[mid].firstFrame) >> 31;
                high = before ? mid : high;
                low = before ? low : mid;
            }
            infos[slot1] = info[low];
            const EdgeAnimFrameSetDma* dma = EDGE_ANIM_OFFSET(EdgeAnimFrameSetDma, anim->offsetFrameSetDma);
            unsigned int offset = dma[low].offset;   // from the start of the animation
            frameSets[slot1] = (const unsigned char*)(offset + (EdgeAnimUPtr)((const EdgeAnimBlendLeaf*)cmd1->arg)->animation);
            if (leafCallback != 0) {
                leafCallback(ctx, (const EdgeAnimBlendLeaf*)cmd1->arg, 0, skeleton, -1, slot1 + 25,
                             edgeAnimCustomBuffer(ctx, slot1));
            }
            break;
        }
        case EDGE_ANIM_CMD_BLEND_POP:
            if (branchCallback != 0) {
                branchCallback(ctx, (const EdgeAnimBlendBranch*)cmd1->arg, skeleton, -1, slot1 + 25,
                               edgeAnimCustomBuffer(ctx, slot1));
            }
            break;
        default:
            if (userCallback != 0) {
                userCallback(ctx, cmd1->arg, skeleton, -1, slot1 + 25, edgeAnimCustomBuffer(ctx, slot1), cmd1->type);
            }
            break;
        }

        // Stage 3: execute.
        switch (cmd2->type) {
        case EDGE_ANIM_CMD_END:
            break;
        case EDGE_ANIM_CMD_PUSH_EVAL:
            edgeAnimPoseStackPush(ctx);
            // fall through
        case EDGE_ANIM_CMD_EVAL: {
            const EdgeAnimAnimation* anim = anims[slot2];
            edgeAnimPoseStackGetPose(ctx, &pose, 0);
            if (anim->sizeJointWeights != 0) {
                *(unsigned int*)pose.p[4] |= 3;
                // Only this local pointer changes: the weights are not copied into the pose, although the flags say so.
                pose.p[1] = anim->addrJointWeights != 0
                                ? (unsigned char*)(EdgeAnimUPtr)anim->addrJointWeights
                                : (unsigned char*)(anim->offsetJointWeights + (EdgeAnimUPtr)((const EdgeAnimBlendLeaf*)cmd2->arg)->animation);
            } else {
                *(unsigned int*)pose.p[4] &= ~3;
            }
            // Start from the base pose of the skeleton, user channels at 0.
            _edgeAnimCopyQuadwords__FPvPCvUi(pose.p[0], EDGE_ANIM_OFFSET(unsigned char, skeleton->basePoseOff),
                                             skeleton->jointCount * 0x30U >> 4);
            float* user = (float*)pose.p[2];
            for (unsigned int i = 0; i < skeleton->userCount; i++) user[i] = 0.0f;

            unsigned int firstFrame = infos[slot2].firstFrame;
            unsigned int numIntraFrames = infos[slot2].numIntraFrames;
            float time = ((const EdgeAnimBlendLeaf*)cmd2->arg)->time * anim->sampleFrequency;
            if (time < 0.0f) time = 0.0f;
            float frameSetTime = time - (float)firstFrame;
            unsigned int frame = fn_802A61DC(frameSetTime);
            float frac = frameSetTime - (float)frame;
            if (frame > numIntraFrames) {
                frame = numIntraFrames;
                frac = 1.0f;
            }
            _edgeAnimEvaluate(pose.p[0], (float*)pose.p[2], anim, frameSets[slot2], numIntraFrames, frame, frac);
            if (leafCallback != 0) {
                leafCallback(ctx, (const EdgeAnimBlendLeaf*)cmd2->arg, anim, skeleton, 0, slot2 + 25,
                             edgeAnimCustomBuffer(ctx, slot2));
            }
            break;
        }
        case EDGE_ANIM_CMD_BLEND_POP: {
            unsigned int operation = ((const EdgeAnimBlendBranch*)cmd2->arg)->operation;
            switch (operation) {
            case 0:
            case 1:
            case 3:
            case 5:
                edgeAnimBlendPose(ctx, 1, 1, 0, operation, skeleton, ((const EdgeAnimBlendBranch*)cmd2->arg)->alpha);
                break;
            case 2:
            case 4:
            case 6:
                edgeAnimBlendPose(ctx, 1, 0, 1, operation, skeleton, ((const EdgeAnimBlendBranch*)cmd2->arg)->alpha);
                break;
            }
            edgeAnimPoseStackPop(ctx);
            if (branchCallback != 0) {
                branchCallback(ctx, (const EdgeAnimBlendBranch*)cmd2->arg, skeleton, 0, slot2 + 25,
                               edgeAnimCustomBuffer(ctx, slot2));
            }
            break;
        }
        case EDGE_ANIM_CMD_MIRROR: {
            edgeAnimPoseStackGetPose(ctx, &mirrorPose, 0);
            _edgeAnimMirrorJoints(mirrorPose.p[0], mirrorPose.p[1], mirror, mirrorCount);
            break;
        }
        default:
            if (userCallback != 0) {
                userCallback(ctx, cmd2->arg, skeleton, 0, slot2 + 25, edgeAnimCustomBuffer(ctx, slot2), cmd2->type);
            }
            break;
        }

        // Next pass: every command moves one stage on.
        int slot = slot2;
        slot2 = slot1;
        slot1 = slot0;
        slot0 = slot;
        cmd2 = cmd1;
        cmd1 = cmd0;
        cmd0 = cmd0->type == EDGE_ANIM_CMD_END ? cmd0 : cmd0 + 1;
    }
}

// Defined after its caller (in the binary it stands before edgeAnimBlendPose): the original calls it out of line.
// Copies n quadwords (16 bytes each): 4 quadwords per unrolled pass, then the rest one at a time.
#pragma push
#pragma ppc_unroll_factor_limit 4
extern "C" void _edgeAnimCopyQuadwords__FPvPCvUi(void* dst, const void* src, unsigned int n) {
    unsigned int* d = (unsigned int*)dst;
    const unsigned int* s = (const unsigned int*)src;
    for (; n != 0; --n) {
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        d += 4;
        s += 4;
    }
}
#pragma pop
