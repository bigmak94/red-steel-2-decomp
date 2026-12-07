// libvorbis 1.2.x (Xiph.org), encoder side, linked into the engine: tail of psy.c and the start of res0.c.
// Symbols stay fn_ until the renaming pass:
//   fn_801F012C _vp_offset_and_mix       fn_801F0230 couple_lossless          fn_801F03C8 fabs (MSL, out of line)
//   fn_801F03D0 precomputed_couple_point fn_801F0454 dipole_hypot             fn_801F0524 round_hypot
//   fn_801F05F4 _vp_quantize_couple_memo fn_801F0730 apsort                   fn_801F07A4 _vp_quantize_couple_sort
//   fn_801F0B90 _vp_noise_normalize_sort fn_801F0EB0 _vp_noise_normalize      fn_801F12D4 _vp_couple
//   fn_801F1674 hf_reduction             fn_801F1AF8 res0_free_info           fn_801F1B3C res0_free_look
//   fn_801F1C04 ilog                     fn_801F1C24 icount                   fn_801F1C48 res0_pack
//   fn_801F1D7C res0_unpack              fn_801F1EF4 res0_look                fn_801F22A0 local_book_besterror
//   fn_801F26AC _encodepart              fn_801F272C _01class                 fn_801F29A4 _2class
// Like the rest of the Vorbis/Ogg code, this TU was built with speed optimisation (loops unrolled by 8,
// strength-reduced pointers) and without automatic inlining (fabs, ilog, icount are called with bl).
// The body is compiled as C (couple_lossless only matches as C: comparisons are int, not bool); C99 mode
// allows the if/else form of `partition` in _vp_couple (the C89 ternary form gives 98%).
// fabs and rint are declared pure: the target keeps in[j] in a register across those calls (_01class, _2class).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"
#pragma cplusplus off
#pragma c99 on

#define PACKETBLOBS 15

typedef unsigned long ogg_uint32_t;
typedef struct vorbis_block vorbis_block;
typedef struct oggpack_buffer oggpack_buffer;
typedef struct vorbis_info_psy vorbis_info_psy;
typedef struct vorbis_look_psy vorbis_look_psy;
typedef struct vorbis_info_psy_global vorbis_info_psy_global;
typedef struct vorbis_info_mapping0 vorbis_info_mapping0;
typedef struct encode_aux_threshmatch encode_aux_threshmatch;
typedef struct static_codebook static_codebook;
typedef struct codebook codebook;
typedef struct codec_setup_info codec_setup_info;
typedef struct vorbis_info vorbis_info;
typedef struct vorbis_dsp_state vorbis_dsp_state;
typedef struct vorbis_info_residue0 vorbis_info_residue0;
typedef struct vorbis_look_residue0 vorbis_look_residue0;

struct vorbis_info_psy {
    int blockflag;                  // 0x000
    float ath_adjatt;
    float ath_maxatt;
    float tone_masteratt[3];        // 0x00C
    float tone_centerboost;
    float tone_decay;
    float tone_abs_limit;
    float toneatt[17];
    int noisemaskp;                 // 0x068
    float noisemaxsupp;             // 0x06C
    float noisewindowlo;
    float noisewindowhi;
    int noisewindowlomin;
    int noisewindowhimin;
    int noisewindowfixed;
    float noiseoff[3][17];          // 0x084
    float noisecompand[40];         // 0x150
    float max_curve_dB;             // 0x1F0
    int normal_channel_p;           // 0x1F4
    int normal_point_p;             // 0x1F8
    int normal_start;               // 0x1FC
    int normal_partition;           // 0x200
    char normal_thresh_[8];         // 0x204: double normal_thresh (4-byte aligned in this build)
};
#define NORMAL_THRESH(vi) (*(double*)(vi)->normal_thresh_)

struct vorbis_look_psy {
    int n;                          // 0x00
    vorbis_info_psy* vi;            // 0x04
    float*** tonecurves;
    float** noiseoffset;            // 0x0C
    float* ath;
    long* octave;
    long* bark;
    long firstoc;
    long shiftoc;
    int eighth_octave_lines;
    int total_octave_lines;
    long rate;
    float m_val;                    // 0x30
};

struct vorbis_info_psy_global {
    int eighth_octave_lines;
    float preecho_thresh[7];
    float postecho_thresh[7];
    float stretch_penalty;
    float preecho_minenergy;
    float ampmax_att_per_sec;
    int coupling_pkHz[PACKETBLOBS];             // 0x048
    int coupling_pointlimit[2][PACKETBLOBS];    // 0x084
    int coupling_prepointamp[PACKETBLOBS];      // 0x0FC
    int coupling_postpointamp[PACKETBLOBS];     // 0x138
    int sliding_lowpass[2][PACKETBLOBS];        // 0x174
};

struct vorbis_info_mapping0 {
    int submaps;
    int chmuxlist[256];
    int floorsubmap[16];
    int residuesubmap[16];
    int coupling_steps;             // 0x484
    int coupling_mag[256];          // 0x488
    int coupling_ang[256];          // 0x888
};

struct encode_aux_threshmatch {
    float* quantthresh;
    long* quantmap;
    int quantvals;
    int threshvals;
};

struct static_codebook {
    long dim;
    long entries;
    long* lengthlist;               // 0x08
    int maptype;
    long q_min;
    long q_delta;
    int q_quant;
    int q_sequencep;
    long* quantlist;
    void* nearest_tree;
    encode_aux_threshmatch* thresh_tree;    // 0x28
    void* pigeon_tree;
    int allocedp;
};

struct codebook {
    long dim;                       // 0x00
    long entries;                   // 0x04
    long used_entries;
    static_codebook* c;             // 0x0C
    float* valuelist;               // 0x10
    ogg_uint32_t* codelist;
    int* dec_index;
    char* dec_codelengths;
    ogg_uint32_t* dec_firsttable;
    int dec_firsttablen;
    int dec_maxlength;
};                                  // 0x2C

struct codec_setup_info {
    char p0[0x18];
    int books;                      // 0x018
    char p1c[0xB20 - 0x1C];
    codebook* fullbooks;            // 0xB20
};

struct vorbis_info {
    int version;
    int channels;
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    codec_setup_info* codec_setup;  // 0x1C
};

struct vorbis_dsp_state {
    int analysisp;
    vorbis_info* vi;                // 0x04
};

struct vorbis_info_residue0 {
    long begin;                     // 0x000
    long end;                       // 0x004
    int grouping;                   // 0x008
    int partitions;                 // 0x00C
    int groupbook;                  // 0x010
    int secondstages[64];           // 0x014
    int booklist[256];              // 0x114
    float classmetric1[64];         // 0x514
    float classmetric2[64];         // 0x614
};                                  // 0x714

struct vorbis_look_residue0 {
    vorbis_info_residue0* info;     // 0x00
    int parts;                      // 0x04
    int stages;                     // 0x08
    codebook* fullbooks;            // 0x0C
    codebook* phrasebook;           // 0x10
    codebook*** partbooks;          // 0x14
    int partvals;                   // 0x18
    int** decodemap;                // 0x1C
    long postbits;
    long phrasebits;
    long frames;                    // 0x28
};                                  // 0x2C

void* fn_801FB630(vorbis_block* vb, long bytes);                    // _vorbis_block_alloc
void* fn_801E8BAC(unsigned long n, unsigned long size);             // _ogg_calloc
void* fn_801E8C00(unsigned long size);                              // _ogg_malloc
void fn_801E8C68(void* p);                                          // _ogg_free
void fn_801ED248(oggpack_buffer* b, unsigned long value, int bits); // oggpack_write
long fn_801ED548(oggpack_buffer* b, int bits);                      // oggpack_read
float fn_801ED634(float x);                                         // unitnorm
int fn_801FD2D4(codebook* book, int a, oggpack_buffer* b);          // vorbis_book_encode
double fn_802B809C(double x) __attribute__((pure));                 // rint
double fn_802B845C(double x, double y);                             // pow
double sqrt(double);
void* memset(void* p, int c, unsigned long n);
void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));

// fabs: the MSL inline, emitted out of line after its first user (couple_lossless) because inlining is off.
inline double fn_801F03C8(double x) __attribute__((pure));
inline double fn_801F03C8(double x) {
    return __fabs(x);
}

extern double lbl_80455CD0[];   // stereo_threshholds[]
extern double lbl_80455D18[];   // stereo_threshholds_limited[]
extern float lbl_80455D60[];    // FLOOR1_fromdB_INV_LOOKUP[256]
extern float lbl_80456160[];    // hypot_lookup[32]

// _vp_offset_and_mix
void fn_801F012C(vorbis_look_psy* p, float* noise, float* tone, int offset_select, float* logmask,
                            float* mdct, float* logmdct) {
    int i, n = p->n;
    float de, coeffi, cx;
    float toneatt = p->vi->tone_masteratt[offset_select];

    cx = p->m_val;

    for (i = 0; i < n; i++) {
        float val = noise[i] + p->noiseoffset[offset_select][i];
        if (val > p->vi->noisemaxsupp) val = p->vi->noisemaxsupp;
        logmask[i] = (val < tone[i] + toneatt) ? tone[i] + toneatt : val;

        if (offset_select == 1) {
            coeffi = -17.2f;
            val = val - logmdct[i];

            if (val > coeffi) {
                de = 1.0 - ((val - coeffi) * 0.005 * cx);
                if (de < 0) de = 0.0001f;
            } else {
                de = 1.0 - ((val - coeffi) * 0.0003 * cx);
            }

            mdct[i] *= de;
        }
    }
}

// couple_lossless
void fn_801F0230(float A, float B, float* qA, float* qB) {
    int test1 = fn_801F03C8(*qA) > fn_801F03C8(*qB);
    test1 -= fn_801F03C8(*qA) < fn_801F03C8(*qB);

    if (!test1) test1 = ((fn_801F03C8(A) > fn_801F03C8(B)) << 1) - 1;
    if (test1 == 1) {
        *qB = (*qA > 0.f ? *qA - *qB : *qB - *qA);
    } else {
        float temp = *qB;
        *qB = (*qB > 0.f ? *qA - *qB : *qB - *qA);
        *qA = temp;
    }

    if (*qB > fn_801F03C8(*qA) * 1.9999f) {
        *qB = -fn_801F03C8(*qA) * 2.f;
        *qA = -*qA;
    }
}

// precomputed_couple_point(premag, floorA, floorB, mag, ang)
void fn_801F03D0(float premag, int floorA, int floorB, float* mag, float* ang) {
    int test = (floorA > floorB) - 1;
    int offset = 31 - __abs(floorA - floorB);
    float floormag = lbl_80456160[((offset < 0) - 1) & offset] + 1.f;

    floormag *= lbl_80455D60[(floorB & test) | (floorA & (~test))];

    *mag = premag * floormag;
    *ang = 0.f;
}

// dipole_hypot
float fn_801F0454(float a, float b) {
    if (a > 0.) {
        if (b > 0.) return sqrt(a * a + b * b);
        if (a > -b) return sqrt(a * a - b * b);
        return -sqrt(b * b - a * a);
    }
    if (b < 0.) return -sqrt(a * a + b * b);
    if (-a > b) return -sqrt(a * a - b * b);
    return sqrt(b * b - a * a);
}

// round_hypot
float fn_801F0524(float a, float b) {
    if (a > 0.) {
        if (b > 0.) return sqrt(a * a + b * b);
        if (a > -b) return sqrt(a * a + b * b);
        return -sqrt(b * b + a * a);
    }
    if (b < 0.) return -sqrt(a * a + b * b);
    if (-a > b) return -sqrt(a * a + b * b);
    return sqrt(b * b + a * a);
}

// _vp_quantize_couple_memo
float** fn_801F05F4(vorbis_block* vb, vorbis_info_psy_global* g, vorbis_look_psy* p,
                               vorbis_info_mapping0* vi, float** mdct) {
    int i, j, n = p->n;
    float** ret = (float**)fn_801FB630(vb, vi->coupling_steps * sizeof(*ret));
    int limit = g->coupling_pointlimit[p->vi->blockflag][PACKETBLOBS / 2];

    for (i = 0; i < vi->coupling_steps; i++) {
        float* mdctM = mdct[vi->coupling_mag[i]];
        float* mdctA = mdct[vi->coupling_ang[i]];
        ret[i] = (float*)fn_801FB630(vb, n * sizeof(**ret));
        for (j = 0; j < limit; j++)
            ret[i][j] = fn_801F0454(mdctM[j], mdctA[j]);
        for (; j < n; j++)
            ret[i][j] = fn_801F0524(mdctM[j], mdctA[j]);
    }

    return ret;
}

// apsort
int fn_801F0730(const void* a, const void* b) {
    float f1 = fn_801F03C8(**(float**)a);
    float f2 = fn_801F03C8(**(float**)b);
    return (f1 < f2) - (f1 > f2);
}

// _vp_quantize_couple_sort
int** fn_801F07A4(vorbis_block* vb, vorbis_look_psy* p, vorbis_info_mapping0* vi, float** mags) {
    if (p->vi->normal_point_p) {
        int i, j, k, n = p->n;
        int** ret = (int**)fn_801FB630(vb, vi->coupling_steps * sizeof(*ret));
        int partition = p->vi->normal_partition;
        float** work = (float**)__alloca(sizeof(*work) * partition);

        for (i = 0; i < vi->coupling_steps; i++) {
            ret[i] = (int*)fn_801FB630(vb, n * sizeof(**ret));

            for (j = 0; j < n; j += partition) {
                for (k = 0; k < partition; k++) work[k] = mags[i] + k + j;
                qsort(work, partition, sizeof(*work), fn_801F0730);
                for (k = 0; k < partition; k++) ret[i][k + j] = work[k] - mags[i];
            }
        }
        return ret;
    }
    return 0;
}

// _vp_noise_normalize_sort
void fn_801F0B90(vorbis_look_psy* p, float* magnitudes, int* sortedindex) {
    int i, j, n = p->n;
    vorbis_info_psy* vi = p->vi;
    int partition = vi->normal_partition;
    float** work = (float**)__alloca(sizeof(*work) * partition);
    int start = vi->normal_start;

    for (j = start; j < n; j += partition) {
        if (j + partition > n) partition = n - j;
        for (i = 0; i < partition; i++) work[i] = magnitudes + i + j;
        qsort(work, partition, sizeof(*work), fn_801F0730);
        for (i = 0; i < partition; i++) {
            sortedindex[i + j - start] = work[i] - magnitudes;
        }
    }
}

// _vp_noise_normalize
void fn_801F0EB0(vorbis_look_psy* p, float* in, float* out, int* sortedindex) {
    int flag = 0, i, j = 0, n = p->n;
    vorbis_info_psy* vi = p->vi;
    int partition = vi->normal_partition;
    int start = vi->normal_start;

    if (start > n) start = n;

    if (vi->normal_channel_p) {
        for (; j < start; j++)
            out[j] = fn_802B809C(in[j]);

        for (; j + partition <= n; j += partition) {
            float acc = 0.;
            int k;

            for (i = j; i < j + partition; i++)
                acc += in[i] * in[i];

            for (i = 0; i < partition; i++) {
                k = sortedindex[i + j - start];

                if (in[k] * in[k] >= .25f) {
                    out[k] = fn_802B809C(in[k]);
                    acc -= in[k] * in[k];
                    flag = 1;
                } else {
                    if (acc < NORMAL_THRESH(vi)) break;
                    out[k] = fn_801ED634(in[k]);
                    acc -= 1.;
                }
            }

            for (; i < partition; i++) {
                k = sortedindex[i + j - start];
                out[k] = 0.;
            }
        }
    }

    for (; j < n; j++)
        out[j] = fn_802B809C(in[j]);
}

// _vp_couple
void fn_801F12D4(int blobno, vorbis_info_psy_global* g, vorbis_look_psy* p, vorbis_info_mapping0* vi,
                            float** res, float** mag_memo, int** mag_sort, int** ifloor, int* nonzero,
                            int sliding_lowpass) {
    int i, j, k, n = p->n;

    for (i = 0; i < vi->coupling_steps; i++) {
        if (nonzero[vi->coupling_mag[i]] || nonzero[vi->coupling_ang[i]]) {
            float* rM = res[vi->coupling_mag[i]];
            float* rA = res[vi->coupling_ang[i]];
            float* qM = rM + n;
            float* qA = rA + n;
            int* floorM = ifloor[vi->coupling_mag[i]];
            int* floorA = ifloor[vi->coupling_ang[i]];
            float prepoint = lbl_80455CD0[g->coupling_prepointamp[blobno]];
            float postpoint = lbl_80455CD0[g->coupling_postpointamp[blobno]];
            int partition;
            if (p->vi->normal_point_p) partition = p->vi->normal_partition;
            else partition = p->n;
            int limit = g->coupling_pointlimit[p->vi->blockflag][blobno];
            int pointlimit = limit;

            nonzero[vi->coupling_mag[i]] = 1;
            nonzero[vi->coupling_ang[i]] = 1;

            if (n > 1000)
                postpoint = lbl_80455D18[g->coupling_postpointamp[blobno]];

            for (j = 0; j < p->n; j += partition) {
                float acc = 0.f;

                for (k = 0; k < partition; k++) {
                    int l = k + j;

                    if (l < sliding_lowpass) {
                        if ((l >= limit && fn_801F03C8(rM[l]) < postpoint && fn_801F03C8(rA[l]) < postpoint) ||
                            (fn_801F03C8(rM[l]) < prepoint && fn_801F03C8(rA[l]) < prepoint)) {
                            fn_801F03D0(mag_memo[i][l], floorM[l], floorA[l], qM + l, qA + l);

                            if (fn_802B809C(qM[l]) == 0.f) acc += qM[l] * qM[l];
                        } else {
                            fn_801F0230(rM[l], rA[l], qM + l, qA + l);
                        }
                    } else {
                        qM[l] = 0.;
                        qA[l] = 0.;
                    }
                }

                if (p->vi->normal_point_p) {
                    for (k = 0; k < partition && acc >= NORMAL_THRESH(p->vi); k++) {
                        int l = mag_sort[i][j + k];
                        if (l < sliding_lowpass && l >= pointlimit && fn_802B809C(qM[l]) == 0.f) {
                            qM[l] = fn_801ED634(qM[l]);
                            acc -= 1.f;
                        }
                    }
                }
            }
        }
    }
}

// hf_reduction (aoTuV)
void fn_801F1674(vorbis_info_psy_global* g, vorbis_look_psy* p, vorbis_info_mapping0* vi,
                            float** mdct) {
    int i, j, n = p->n, de = 0.3 * p->m_val;
    int limit = g->coupling_pointlimit[p->vi->blockflag][PACKETBLOBS / 2];

    for (i = 0; i < vi->coupling_steps; i++) {
        for (j = limit; j < n; j++)
            mdct[i][j] *= (1.0 - de * ((float)(j - limit) / (float)(n - limit)));
    }
}

// res0_free_info
void fn_801F1AF8(vorbis_info_residue0* info) {
    if (info) {
        memset(info, 0, sizeof(*info));
        fn_801E8C68(info);
    }
}

// res0_free_look
void fn_801F1B3C(vorbis_look_residue0* look) {
    int j;
    if (look) {
        for (j = 0; j < look->parts; j++)
            if (look->partbooks[j]) fn_801E8C68(look->partbooks[j]);
        fn_801E8C68(look->partbooks);
        for (j = 0; j < look->partvals; j++)
            fn_801E8C68(look->decodemap[j]);
        fn_801E8C68(look->decodemap);

        memset(look, 0, sizeof(*look));
        fn_801E8C68(look);
    }
}

// ilog
int fn_801F1C04(unsigned int v) {
    int ret = 0;
    while (v) {
        ret++;
        v >>= 1;
    }
    return ret;
}

// icount
int fn_801F1C24(unsigned int v) {
    int ret = 0;
    while (v) {
        ret += v & 1;
        v >>= 1;
    }
    return ret;
}

// res0_pack
void fn_801F1C48(vorbis_info_residue0* info, oggpack_buffer* opb) {
    int j, acc = 0;
    fn_801ED248(opb, info->begin, 24);
    fn_801ED248(opb, info->end, 24);

    fn_801ED248(opb, info->grouping - 1, 24);
    fn_801ED248(opb, info->partitions - 1, 6);
    fn_801ED248(opb, info->groupbook, 8);

    for (j = 0; j < info->partitions; j++) {
        if (fn_801F1C04(info->secondstages[j]) > 3) {
            fn_801ED248(opb, info->secondstages[j], 3);
            fn_801ED248(opb, 1, 1);
            fn_801ED248(opb, info->secondstages[j] >> 3, 5);
        } else
            fn_801ED248(opb, info->secondstages[j], 4);
        acc += fn_801F1C24(info->secondstages[j]);
    }
    for (j = 0; j < acc; j++)
        fn_801ED248(opb, info->booklist[j], 8);
}

// res0_unpack
vorbis_info_residue0* fn_801F1D7C(vorbis_info* vi, oggpack_buffer* opb) {
    int j, acc = 0;
    vorbis_info_residue0* info = (vorbis_info_residue0*)fn_801E8BAC(1, sizeof(*info));
    codec_setup_info* ci = vi->codec_setup;

    info->begin = fn_801ED548(opb, 24);
    info->end = fn_801ED548(opb, 24);
    info->grouping = fn_801ED548(opb, 24) + 1;
    info->partitions = fn_801ED548(opb, 6) + 1;
    info->groupbook = fn_801ED548(opb, 8);

    for (j = 0; j < info->partitions; j++) {
        int cascade = fn_801ED548(opb, 3);
        if (fn_801ED548(opb, 1))
            cascade |= (fn_801ED548(opb, 5) << 3);
        info->secondstages[j] = cascade;

        acc += fn_801F1C24(cascade);
    }
    for (j = 0; j < acc; j++)
        info->booklist[j] = fn_801ED548(opb, 8);

    if (info->groupbook >= ci->books) goto errout;
    for (j = 0; j < acc; j++)
        if (info->booklist[j] >= ci->books) goto errout;

    return info;
errout:
    fn_801F1AF8(info);
    return 0;
}

// res0_look
vorbis_look_residue0* fn_801F1EF4(vorbis_dsp_state* vd, void* vr) {
    vorbis_info_residue0* info = (vorbis_info_residue0*)vr;
    vorbis_look_residue0* look = (vorbis_look_residue0*)fn_801E8BAC(1, sizeof(*look));
    codec_setup_info* ci = vd->vi->codec_setup;

    int j, k, acc = 0;
    int dim;
    int maxstage = 0;
    look->info = info;

    look->parts = info->partitions;
    look->fullbooks = ci->fullbooks;
    look->phrasebook = ci->fullbooks + info->groupbook;
    dim = look->phrasebook->dim;

    look->partbooks = (codebook***)fn_801E8BAC(look->parts, sizeof(*look->partbooks));

    for (j = 0; j < look->parts; j++) {
        int stages = fn_801F1C04(info->secondstages[j]);
        if (stages) {
            if (stages > maxstage) maxstage = stages;
            look->partbooks[j] = (codebook**)fn_801E8BAC(stages, sizeof(*look->partbooks[j]));
            for (k = 0; k < stages; k++)
                if (info->secondstages[j] & (1 << k)) {
                    look->partbooks[j][k] = ci->fullbooks + info->booklist[acc++];
                }
        }
    }

    look->partvals = fn_802B809C(fn_802B845C((float)look->parts, (float)dim));
    look->stages = maxstage;
    look->decodemap = (int**)fn_801E8C00(look->partvals * sizeof(*look->decodemap));
    for (j = 0; j < look->partvals; j++) {
        long val = j;
        long mult = look->partvals / look->parts;
        look->decodemap[j] = (int*)fn_801E8C00(dim * sizeof(*look->decodemap[j]));
        for (k = 0; k < dim; k++) {
            long deco = val / mult;
            val -= deco * mult;
            mult /= look->parts;
            look->decodemap[j][k] = deco;
        }
    }
    return look;
}

// local_book_besterror
int fn_801F22A0(codebook* book, float* a) {
    int dim = book->dim, i, k, o;
    int best = 0;
    encode_aux_threshmatch* tt = book->c->thresh_tree;

    for (k = 0, o = dim; k < dim; ++k) {
        float val = a[--o];
        i = tt->threshvals >> 1;

        if (val < tt->quantthresh[i]) {
            if (val < tt->quantthresh[i - 1]) {
                for (--i; i > 0; --i)
                    if (val >= tt->quantthresh[i - 1])
                        break;
            }
        } else {
            for (++i; i < tt->threshvals - 1; ++i)
                if (val < tt->quantthresh[i]) break;
        }

        best = (best * tt->quantvals) + tt->quantmap[i];
    }

    if (book->c->lengthlist[best] <= 0) {
        const static_codebook* c = book->c;
        int i, j;
        float bestf = 0.f;
        float* e = book->valuelist;
        best = -1;
        for (i = 0; i < book->entries; i++) {
            if (c->lengthlist[i] > 0) {
                float _this = 0.f;
                for (j = 0; j < dim; j++) {
                    float val = (e[j] - a[j]);
                    _this += val * val;
                }
                if (best == -1 || _this < bestf) {
                    bestf = _this;
                    best = i;
                }
            }
            e += dim;
        }
    }

    {
        float* ptr = book->valuelist + best * dim;
        for (i = 0; i < dim; i++)
            *a++ -= *ptr++;
    }

    return best;
}

// _encodepart
int fn_801F26AC(oggpack_buffer* opb, float* vec, int n, codebook* book, long* acc) {
    int i, bits = 0;
    int dim = book->dim;
    int step = n / dim;

    for (i = 0; i < step; i++) {
        int entry = fn_801F22A0(book, vec + i * dim);
        bits += fn_801FD2D4(book, entry, opb);
    }

    return bits;
}

// _01class
long** fn_801F272C(vorbis_block* vb, void* vl, float** in, int ch) {
    long i, j, k;
    vorbis_look_residue0* look = (vorbis_look_residue0*)vl;
    vorbis_info_residue0* info = look->info;

    int samples_per_partition = info->grouping;
    int possible_partitions = info->partitions;
    int n = info->end - info->begin;

    int partvals = n / samples_per_partition;
    long** partword = (long**)fn_801FB630(vb, ch * sizeof(*partword));
    float scale = 100. / samples_per_partition;

    for (i = 0; i < ch; i++) {
        partword[i] = (long*)fn_801FB630(vb, n / samples_per_partition * sizeof(*partword[i]));
        memset(partword[i], 0, n / samples_per_partition * sizeof(*partword[i]));
    }

    for (i = 0; i < partvals; i++) {
        int offset = i * samples_per_partition + info->begin;
        for (j = 0; j < ch; j++) {
            float max = 0.;
            float ent = 0.;
            for (k = 0; k < samples_per_partition; k++) {
                if (fn_801F03C8(in[j][offset + k]) > max) max = fn_801F03C8(in[j][offset + k]);
                ent += fn_801F03C8(fn_802B809C(in[j][offset + k]));
            }
            ent *= scale;

            for (k = 0; k < possible_partitions - 1; k++)
                if (max <= info->classmetric1[k] &&
                    (info->classmetric2[k] < 0 || (int)ent < info->classmetric2[k]))
                    break;

            partword[j][i] = k;
        }
    }

    look->frames++;

    return partword;
}

// _2class
long** fn_801F29A4(vorbis_block* vb, void* vl, float** in, int ch) {
    long i, j, k, l;
    vorbis_look_residue0* look = (vorbis_look_residue0*)vl;
    vorbis_info_residue0* info = look->info;

    int samples_per_partition = info->grouping;
    int possible_partitions = info->partitions;
    int n = info->end - info->begin;

    int partvals = n / samples_per_partition;
    long** partword = (long**)fn_801FB630(vb, sizeof(*partword));

    partword[0] = (long*)fn_801FB630(vb, n * ch / samples_per_partition * sizeof(*partword[0]));
    memset(partword[0], 0, n * ch / samples_per_partition * sizeof(*partword[0]));

    for (i = 0, l = info->begin / ch; i < partvals; i++) {
        float magmax = 0.f;
        float angmax = 0.f;
        for (j = 0; j < samples_per_partition; j += ch) {
            if (fn_801F03C8(in[0][l]) > magmax) magmax = fn_801F03C8(in[0][l]);
            for (k = 1; k < ch; k++)
                if (fn_801F03C8(in[k][l]) > angmax) angmax = fn_801F03C8(in[k][l]);
            l++;
        }

        for (j = 0; j < possible_partitions - 1; j++)
            if (magmax <= info->classmetric1[j] &&
                angmax <= info->classmetric2[j])
                break;

        partword[0][i] = j;
    }

    look->frames++;

    return partword;
}
