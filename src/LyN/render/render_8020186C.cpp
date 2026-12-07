// LyN render TU, 0x8020186C-0x80204BF8 (packet D0144): libvorbis 1.2.x (Xiph.org), linked into the engine.
// The code below is the reference libvorbis source with the engine's fn_ names:
//   lookup.c / lsp.c: fn_8020186C vorbis_ftoi        fn_8020188C vorbis_coslook   fn_80201918 vorbis_invsqlook
//                     fn_802019A8 vorbis_invsq2explook fn_802019C0 vorbis_fromdBlook fn_80201A38 vorbis_lsp_to_curve
//   mapping0.c:       fn_80201C6C mapping0_free_info  fn_80201CB0 ilog             fn_80201CDC mapping0_pack
//                     fn_80201E80 mapping0_unpack     fn_80202088 todB (scales.h)  fn_802020C8 mapping0_forward
//                     fn_80202C7C mapping0_inverse
//   mdct.c:           fn_802030C8 mdct_init           fn_80203420 mdct_butterfly_8 fn_802034A4 mdct_butterfly_16
//                     fn_80203634 mdct_butterfly_32   fn_802039A8 mdct_butterfly_first fn_80203B3C mdct_butterfly_generic
//                     fn_80203CE0 mdct_butterflies    fn_80203DA8 mdct_clear       fn_80203E08 mdct_bitreverse
//                     fn_80203F40 mdct_backward       fn_8020428C mdct_forward
// Like the rest of the Vorbis/Ogg code, this TU was built for speed (optimize_for_size off: loops unrolled,
// strength-reduced pointers), without automatic inlining and with function alignment 4.
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" double frexp(double value, int* exp);
extern "C" void* fn_801E8BAC(long count, unsigned long size);   // _ogg_calloc
extern "C" void* fn_801E8C00(unsigned long size);               // _ogg_malloc
extern "C" void fn_801E8C68(void* p);                           // _ogg_free
extern "C" void fn_801ED248(void* b, unsigned long value, int bits);   // oggpack_write
extern "C" long fn_801ED548(void* b, int bits);                 // oggpack_read

extern float lbl_8045E668[];    // COS_LOOKUP[COS_LOOKUP_SZ + 1]
extern float lbl_8045E86C[];    // INVSQ_LOOKUP[INVSQ_LOOKUP_SZ + 1]
extern float lbl_8045E8F0[];    // INVSQ2EXP_LOOKUP[]
extern float lbl_8045E9F4[];    // FROMdB_LOOKUP[FROMdB_LOOKUP_SZ]
extern float lbl_8045EA80[];    // FROMdB2_LOOKUP[FROMdB2_LOOKUP_SZ]

#define COS_LOOKUP_SZ 128
#define INVSQ_LOOKUP_SZ 32
#define INVSQ2EXP_LOOKUP_MIN (-32)
#define FROMdB_LOOKUP_SZ 35
#define FROMdB2_LOOKUP_SZ 32
#define FROMdB_SHIFT 5
#define FROMdB2_SHIFT 3
#define FROMdB2_MASK 31

// os.h vorbis_ftoi (generic, non-x86 version)
extern "C" int fn_8020186C(double f) {
    return (int)(f + .5);
}

/* interpolated lookup based cos function, domain 0 to PI only */
extern "C" float fn_8020188C(float a) {
    double d = a * (.31830989 * (float)COS_LOOKUP_SZ);
    int i = fn_8020186C(d - .5);

    return lbl_8045E668[i] + (d - i) * (lbl_8045E668[i + 1] - lbl_8045E668[i]);
}

/* interpolated 1./sqrt(p) where .5 <= p < 1. */
extern "C" float fn_80201918(float a) {
    double d = a * (2.f * (float)INVSQ_LOOKUP_SZ) - (float)INVSQ_LOOKUP_SZ;
    int i = fn_8020186C(d - .5f);
    return lbl_8045E86C[i] + (d - i) * (lbl_8045E86C[i + 1] - lbl_8045E86C[i]);
}

/* interpolated 1./sqrt(p) where .5 <= p < 1. */
extern "C" float fn_802019A8(int a) {
    return lbl_8045E8F0[a - INVSQ2EXP_LOOKUP_MIN];
}

/* interpolated lookup based fromdB function, domain -140dB to 0dB only */
extern "C" float fn_802019C0(float a) {
    int i = fn_8020186C(a * ((float)(-(1 << FROMdB2_SHIFT))) - .5f);
    return (i < 0) ? 1.f
                   : ((i >= (FROMdB_LOOKUP_SZ << FROMdB_SHIFT))
                          ? 0.f
                          : lbl_8045E9F4[i >> FROMdB_SHIFT] * lbl_8045EA80[i & FROMdB2_MASK]);
}

// lsp.c vorbis_lsp_to_curve (FLOAT_LOOKUP version; the fpu round-mode helpers are empty on this platform)
extern "C" void fn_80201A38(float* curve, int* map, int n, int ln, float* lsp, int m, float amp, float ampoffset) {
    int i;
    float wdel = 3.1415927f / ln;

    for (i = 0; i < m; i++) {
        lsp[i] = fn_8020188C(lsp[i]);
    }

    i = 0;
    while (i < n) {
        int k = map[i];
        int qexp;
        float p = .7071067812f;
        float q = .7071067812f;
        float w = fn_8020188C(wdel * k);
        float* ftmp = lsp;
        int c = m >> 1;

        do {
            q *= ftmp[0] - w;
            p *= ftmp[1] - w;
            ftmp += 2;
        } while (--c);

        if (m & 1) {
            /* odd order filter; slightly assymetric */
            /* the last coefficient */
            q *= ftmp[0] - w;
            q *= q;
            p *= p * (1.f - w * w);
        } else {
            /* even order filter; still symmetric */
            q *= q * (1.f + w);
            p *= p * (1.f - w);
        }

        q = frexp(p + q, &qexp);
        q = fn_802019C0(amp * fn_80201918(q) * fn_802019A8(qexp + m) - ampoffset);

        do {
            curve[i++] *= q;
        } while (map[i] == k);
    }
}

// mapping0.c ---------------------------------------------------------------------------------------------
// vorbis_info_mapping0 (backends.h, 0xC88 bytes)
struct vorbis_info_mapping0 {
    int submaps;                // 0x000
    int chmuxlist[256];         // 0x004
    int floorsubmap[16];        // 0x404
    int residuesubmap[16];      // 0x444
    int coupling_steps;         // 0x484
    int coupling_mag[256];      // 0x488
    int coupling_ang[256];      // 0x888
};

#define PACKETBLOBS 15

struct oggpack_buffer;
struct vorbis_look_floor;
struct vorbis_look_residue;
struct mdct_lookup;

// vorbis_info_psy_global (psy.h, 0x1EC bytes): sliding_lowpass at +0x174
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

// codec_setup_info (codec_internal.h)
struct codec_setup_info {
    long blocksizes[2];         // 0x000
    int modes;
    int maps;
    int floors;                 // 0x010
    int residues;               // 0x014
    int books;
    int psys;
    void* mode_param[64];       // 0x020
    int map_type[64];           // 0x120
    void* map_param[64];        // 0x220
    int floor_type[64];         // 0x320
    void* floor_param[64];      // 0x420
    int residue_type[64];       // 0x520
    void* residue_param[64];    // 0x620
    void* book_param[256];      // 0x720
    void* fullbooks;            // 0xB20
    void* psy_param[4];         // 0xB24
    vorbis_info_psy_global psy_g_param;   // 0xB34
};

struct vorbis_info {
    int version;
    int channels;               // 0x04
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    codec_setup_info* codec_setup;   // 0x1C
};

extern "C" void fn_80201C6C(void* i) {
    vorbis_info_mapping0* info = (vorbis_info_mapping0*)i;
    if (info) {
        memset(info, 0, sizeof(*info));
        fn_801E8C68(info);
    }
}

extern "C" int fn_80201CB0(unsigned int v) {
    int ret = 0;
    if (v) {
        --v;
    }
    while (v) {
        ret++;
        v >>= 1;
    }
    return ret;
}

extern "C" void fn_80201CDC(vorbis_info* vi, void* vm, oggpack_buffer* opb) {
    int i;
    vorbis_info_mapping0* info = (vorbis_info_mapping0*)vm;

    /* another 'we meant to do it this way' hack...  up to beta 4, we
       packed 4 binary zeros here to signify one submapping in use.  We
       now redefine that to mean four bitflags that indicate use of
       deeper features; bit0:submappings, bit1:coupling,
       bit2,3:reserved. This is backward compatable with all actual uses
       of the beta code. */

    if (info->submaps > 1) {
        fn_801ED248(opb, 1, 1);
        fn_801ED248(opb, info->submaps - 1, 4);
    } else {
        fn_801ED248(opb, 0, 1);
    }

    if (info->coupling_steps > 0) {
        fn_801ED248(opb, 1, 1);
        fn_801ED248(opb, info->coupling_steps - 1, 8);

        for (i = 0; i < info->coupling_steps; i++) {
            fn_801ED248(opb, info->coupling_mag[i], fn_80201CB0(vi->channels));
            fn_801ED248(opb, info->coupling_ang[i], fn_80201CB0(vi->channels));
        }
    } else {
        fn_801ED248(opb, 0, 1);
    }

    fn_801ED248(opb, 0, 2); /* 2,3:reserved */

    /* we don't write the channel submappings if we only have one... */
    if (info->submaps > 1) {
        for (i = 0; i < vi->channels; i++) {
            fn_801ED248(opb, info->chmuxlist[i], 4);
        }
    }
    for (i = 0; i < info->submaps; i++) {
        fn_801ED248(opb, 0, 8); /* time submap unused */
        fn_801ED248(opb, info->floorsubmap[i], 8);
        fn_801ED248(opb, info->residuesubmap[i], 8);
    }
}

/* also responsible for range checking */
extern "C" void* fn_80201E80(vorbis_info* vi, oggpack_buffer* opb) {
    int i;
    vorbis_info_mapping0* info = (vorbis_info_mapping0*)fn_801E8BAC(1, sizeof(*info));
    codec_setup_info* ci = vi->codec_setup;
    memset(info, 0, sizeof(*info));

    if (fn_801ED548(opb, 1)) {
        info->submaps = fn_801ED548(opb, 4) + 1;
    } else {
        info->submaps = 1;
    }

    if (fn_801ED548(opb, 1)) {
        info->coupling_steps = fn_801ED548(opb, 8) + 1;

        for (i = 0; i < info->coupling_steps; i++) {
            int testM = info->coupling_mag[i] = fn_801ED548(opb, fn_80201CB0(vi->channels));
            int testA = info->coupling_ang[i] = fn_801ED548(opb, fn_80201CB0(vi->channels));

            if (testM < 0 || testA < 0 || testM == testA || testM >= vi->channels || testA >= vi->channels) {
                goto err_out;
            }
        }
    }

    if (fn_801ED548(opb, 2) > 0) {
        goto err_out; /* 2,3:reserved */
    }

    if (info->submaps > 1) {
        for (i = 0; i < vi->channels; i++) {
            info->chmuxlist[i] = fn_801ED548(opb, 4);
            if (info->chmuxlist[i] >= info->submaps) {
                goto err_out;
            }
        }
    }
    for (i = 0; i < info->submaps; i++) {
        fn_801ED548(opb, 8); /* time submap unused */
        info->floorsubmap[i] = fn_801ED548(opb, 8);
        if (info->floorsubmap[i] >= ci->floors) {
            goto err_out;
        }
        info->residuesubmap[i] = fn_801ED548(opb, 8);
        if (info->residuesubmap[i] >= ci->residues) {
            goto err_out;
        }
    }

    return info;

err_out:
    fn_80201C6C(info);
    return 0;
}

// scales.h todB: fast log2-based dB estimate from the float's bit pattern
extern "C" float fn_80202088(const float* x) {
    union {
        unsigned int i;
        float f;
    } ix;
    ix.f = *x;
    ix.i = ix.i & 0x7fffffff;
    return (float)(ix.i * 7.17711438e-7f - 764.6161886f);
}

// ---- libvorbis 1.2.x mapping0.c: mapping0_forward / mapping0_inverse ----


// drft_lookup (smallft.h, 0x0C bytes)
struct drft_lookup {
    int n;
    float* trigcache;
    int* splitcache;
};

// vorbis_look_psy (psy.h, 0x34 bytes); only vi->normal_channel_p (+0x1F4) is read here
struct vorbis_info_psy_;
struct vorbis_look_psy {
    int n;                      // 0x00
    vorbis_info_psy_* vi;       // 0x04
    char pad8[0x34 - 0x08];
};
struct vorbis_info_psy_ {
    char pad0[0x1F4];
    int normal_channel_p;       // 0x1F4
};





// private_state (codec_internal.h): the encoder/decoder backend of vorbis_dsp_state
struct private_state {
    void* ve;                               // 0x00
    int window[2];                          // 0x04
    mdct_lookup** transform[2];     // 0x0C
    drft_lookup fft_look[2];                // 0x14
    int modebits;                           // 0x2C
    vorbis_look_floor** flr;                // 0x30
    vorbis_look_residue** residue;          // 0x34
    vorbis_look_psy* psy;                   // 0x38
};

// vorbis_dsp_state (ogg_int64_t members are 4-byte aligned in this build)
struct vorbis_dsp_state {
    int analysisp;              // 0x00
    vorbis_info* vi;            // 0x04
    char pad8[0x64 - 0x08];
    void* backend_state;        // 0x64
};

struct vorbis_block_internal {
    float** pcmdelay;           // 0x00
    float ampmax;               // 0x04
    int blocktype;              // 0x08
    oggpack_buffer* packetblob[PACKETBLOBS];   // 0x0C
};

struct vorbis_block {
    float** pcm;                // 0x00
    char opb[0x14];             // 0x04 oggpack_buffer
    long lW;                    // 0x18
    long W;                     // 0x1C
    long nW;                    // 0x20
    int pcmend;                 // 0x24
    int mode;                   // 0x28
    char pad2c[0x40 - 0x2C];
    vorbis_dsp_state* vd;       // 0x40
    char pad44[0x68 - 0x44];
    void* internal;             // 0x68
};

// backend function tables (backends.h)
struct vorbis_func_floor {
    void (*pack)(void*, oggpack_buffer*);
    void* (*unpack)(vorbis_info*, oggpack_buffer*);
    vorbis_look_floor* (*look)(vorbis_dsp_state*, void*);
    void (*free_info)(void*);
    void (*free_look)(vorbis_look_floor*);
    void* (*inverse1)(vorbis_block*, vorbis_look_floor*);                    // 0x14
    int (*inverse2)(vorbis_block*, vorbis_look_floor*, void*, float*);       // 0x18
};
struct vorbis_func_residue {
    void (*pack)(void*, oggpack_buffer*);
    void* (*unpack)(vorbis_info*, oggpack_buffer*);
    vorbis_look_residue* (*look)(vorbis_dsp_state*, void*);
    void (*free_info)(void*);
    void (*free_look)(vorbis_look_residue*);
    long** (*class_)(vorbis_block*, vorbis_look_residue*, float**, int*, int);                   // 0x14
    int (*forward)(oggpack_buffer*, vorbis_block*, vorbis_look_residue*, float**, float**, int*, int, long**);   // 0x18
    int (*inverse)(vorbis_block*, vorbis_look_residue*, float**, int*, int);                     // 0x1C
};
extern vorbis_func_floor* lbl_8054D1C0[];     // _floor_P
extern vorbis_func_residue* lbl_804561E0[];   // _residue_P

extern "C" void* fn_801FB630(vorbis_block* vb, long bytes);           // _vorbis_block_alloc
extern "C" long fn_801FB50C(vorbis_block* vb);                        // vorbis_bitrate_managed
extern "C" void fn_801FB058(float* d, int* winno, long* blocksizes, int lW, int W, int nW);   // _vorbis_apply_window
extern "C" void fn_801F7DD4(drft_lookup* l, float* data);             // drft_forward
extern "C" void fn_801EFBC0(vorbis_look_psy* p, float* logmdct, float* logmask);   // _vp_noise_mask
extern "C" void fn_801EFF10(vorbis_look_psy* p, float* logfft, float* logmask, float global_specmax,
                            float local_specmax);                                    // _vp_tonemask
extern "C" void fn_801F012C(vorbis_look_psy* p, float* noise, float* tone, int offset_select, float* logmask,
                            float* mdct, float* logmdct);                            // _vp_offset_and_mix
extern "C" void fn_801EF9A8(vorbis_look_psy* p, float* mdct, int* codedflr, float* residue,
                            int sliding_lowpass);                                    // _vp_remove_floor
extern "C" float** fn_801F05F4(vorbis_block* vb, vorbis_info_psy_global* g, vorbis_look_psy* p,
                               vorbis_info_mapping0* vi, float** mdct);              // _vp_quantize_couple_memo
extern "C" int** fn_801F07A4(vorbis_block* vb, vorbis_look_psy* p, vorbis_info_mapping0* vi,
                             float** mags);                                          // _vp_quantize_couple_sort
extern "C" void fn_801F1674(vorbis_info_psy_global* g, vorbis_look_psy* p, vorbis_info_mapping0* vi,
                            float** mdct);                                           // hf_reduction
extern "C" void fn_801F0B90(vorbis_look_psy* p, float* magnitudes, int* sortedindex);   // _vp_noise_normalize_sort
extern "C" void fn_801F0EB0(vorbis_look_psy* p, float* in, float* out, int* sortedindex);   // _vp_noise_normalize
extern "C" void fn_801F12D4(int blobno, vorbis_info_psy_global* g, vorbis_look_psy* p, vorbis_info_mapping0* vi,
                            float** res, float** mag_memo, int** mag_sort, int** ifloor, int* nonzero,
                            int sliding_lowpass);                                    // _vp_couple
extern "C" int* fn_801FFB3C(vorbis_block* vb, vorbis_look_floor* look, float* logmdct, float* logmask);   // floor1_fit
extern "C" int* fn_802002A0(vorbis_block* vb, vorbis_look_floor* look, int* A, int* B, int del);   // floor1_interpolate_fit
extern "C" int fn_80200390(oggpack_buffer* opb, vorbis_block* vb, vorbis_look_floor* look, int* post,
                           int* ilogmask);                                           // floor1_encode
extern "C" void fn_8020428C(mdct_lookup* init, float* in, float* out);                      // mdct_forward
extern "C" void fn_80203F40(mdct_lookup* init, float* in, float* out);                      // mdct_backward

// mapping0_forward: analysis of one block (window, MDCT + FFT, psychoacoustics, floor fits for every
// PACKETBLOB, then coupling, residue classification and encoding into each packet blob).
extern "C" int fn_802020C8(vorbis_block* vb) {
    vorbis_dsp_state* vd = vb->vd;
    vorbis_info* vi = vd->vi;
    codec_setup_info* ci = vi->codec_setup;
    private_state* b = (private_state*)vb->vd->backend_state;
    vorbis_block_internal* vbi = (vorbis_block_internal*)vb->internal;
    int n = vb->pcmend;
    int i, j, k;

    int* nonzero = (int*)__alloca(sizeof(*nonzero) * vi->channels);
    float** gmdct = (float**)fn_801FB630(vb, vi->channels * sizeof(*gmdct));
    int** ilogmaskch = (int**)fn_801FB630(vb, vi->channels * sizeof(*ilogmaskch));
    int*** floor_posts = (int***)fn_801FB630(vb, vi->channels * sizeof(*floor_posts));

    float global_ampmax = vbi->ampmax;
    float* local_ampmax = (float*)__alloca(sizeof(*local_ampmax) * vi->channels);
    int blocktype = vbi->blocktype;

    int modenumber = vb->W;
    vorbis_info_mapping0* info = (vorbis_info_mapping0*)ci->map_param[modenumber];
    vorbis_look_psy* psy_look = b->psy + blocktype + (vb->W ? 2 : 0);

    vb->mode = modenumber;

    for (i = 0; i < vi->channels; i++) {
        float scale = 4.f / n;
        float scale_dB;

        float* pcm = vb->pcm[i];
        float* logfft = pcm;

        gmdct[i] = (float*)fn_801FB630(vb, n / 2 * sizeof(**gmdct));

        scale_dB = fn_80202088(&scale) + .345; /* + .345 is a hack; the original todB estimation used on IEEE 754
                                                  compliant machines had a bug that returned dB values about a
                                                  third of a decibel too high */

        /* window the PCM data */
        fn_801FB058(pcm, b->window, ci->blocksizes, vb->lW, vb->W, vb->nW);

        /* transform the PCM data */
        /* only MDCT right now.... */
        fn_8020428C(b->transform[vb->W][0], pcm, gmdct[i]);

        /* FFT yields more accurate tonal estimation (not phase sensitive) */
        fn_801F7DD4(&b->fft_look[vb->W], pcm);
        logfft[0] = scale_dB + fn_80202088(pcm) + .345;
        local_ampmax[i] = logfft[0];
        for (j = 1; j < n - 1; j += 2) {
            float temp = pcm[j] * pcm[j] + pcm[j + 1] * pcm[j + 1];
            temp = logfft[(j + 1) >> 1] = scale_dB + .5f * fn_80202088(&temp) + .345;
            if (temp > local_ampmax[i]) {
                local_ampmax[i] = temp;
            }
        }

        if (local_ampmax[i] > 0.f) {
            local_ampmax[i] = 0.f;
        }
        if (local_ampmax[i] > global_ampmax) {
            global_ampmax = local_ampmax[i];
        }
    }

    {
        float* noise = (float*)fn_801FB630(vb, n / 2 * sizeof(*noise));
        float* tone = (float*)fn_801FB630(vb, n / 2 * sizeof(*tone));

        for (i = 0; i < vi->channels; i++) {
            /* the encoder setup assumes that all the modes used by any
               specific bitrate tweaking use the same floor */

            int submap = info->chmuxlist[i];

            /* the following makes things clearer to *me* anyway */
            float* mdct = gmdct[i];
            float* logfft = vb->pcm[i];

            float* logmdct = logfft + n / 2;
            float* logmask = logfft;

            vb->mode = modenumber;

            floor_posts[i] = (int**)fn_801FB630(vb, PACKETBLOBS * sizeof(**floor_posts));
            memset(floor_posts[i], 0, sizeof(**floor_posts) * PACKETBLOBS);

            for (j = 0; j < n / 2; j++) {
                logmdct[j] = fn_80202088(mdct + j) + .345;
            }

            /* first step; noise masking */
            fn_801EFBC0(psy_look, logmdct, noise);

            /* second step: tone masking, peak limiting and ATH */
            fn_801EFF10(psy_look, logfft, tone, global_ampmax, local_ampmax[i]);

            /* third step; offset the noise vectors, overlay tone masking, floor1 line fit */
            fn_801F012C(psy_look, noise, tone, 1, logmask, mdct, logmdct);

            /* this algorithm is hardwired to floor 1 for now */
            if (ci->floor_type[info->floorsubmap[submap]] != 1) {
                return -1;
            }

            floor_posts[i][PACKETBLOBS / 2] = fn_801FFB3C(vb, b->flr[info->floorsubmap[submap]], logmdct, logmask);

            /* are we managing bitrate?  If so, perform two more fits for
               later rate tweaking (fits represent hi/lo) */
            if (fn_801FB50C(vb) && floor_posts[i][PACKETBLOBS / 2]) {
                /* higher rate by way of lower noise curve */
                fn_801F012C(psy_look, noise, tone, 2, logmask, mdct, logmdct);

                floor_posts[i][PACKETBLOBS - 1] =
                    fn_801FFB3C(vb, b->flr[info->floorsubmap[submap]], logmdct, logmask);

                /* lower rate by way of higher noise curve */
                fn_801F012C(psy_look, noise, tone, 0, logmask, mdct, logmdct);

                floor_posts[i][0] = fn_801FFB3C(vb, b->flr[info->floorsubmap[submap]], logmdct, logmask);

                /* we also interpolate a range of intermediate curves for
                   intermediate rates */
                for (k = 1; k < PACKETBLOBS / 2; k++) {
                    floor_posts[i][k] = fn_802002A0(vb, b->flr[info->floorsubmap[submap]], floor_posts[i][0],
                                                    floor_posts[i][PACKETBLOBS / 2], k * 65536 / (PACKETBLOBS / 2));
                }
                for (k = PACKETBLOBS / 2 + 1; k < PACKETBLOBS - 1; k++) {
                    floor_posts[i][k] = fn_802002A0(vb, b->flr[info->floorsubmap[submap]],
                                                    floor_posts[i][PACKETBLOBS / 2], floor_posts[i][PACKETBLOBS - 1],
                                                    (k - PACKETBLOBS / 2) * 65536 / (PACKETBLOBS / 2));
                }
            }
        }
    }
    vbi->ampmax = global_ampmax;

    /*
      the next phases are performed once for vbr-only and PACKETBLOB
      times for bitrate managed modes.

      1) encode actual mode being used
      2) encode the floor for each channel, compute coded mask curve/res
      3) normalize and couple.
      4) encode residue
      5) save packet bytes to the packetblob vector
    */

    /* iterate over the many masking curve fits we've created */

    {
        float** res_bundle = (float**)__alloca(sizeof(*res_bundle) * vi->channels);
        float** couple_bundle = (float**)__alloca(sizeof(*couple_bundle) * vi->channels);
        int* zerobundle = (int*)__alloca(sizeof(*zerobundle) * vi->channels);
        int** sortindex = (int**)__alloca(sizeof(*sortindex) * vi->channels);
        float** mag_memo;
        int** mag_sort;

        if (info->coupling_steps) {
            mag_memo = fn_801F05F4(vb, &ci->psy_g_param, psy_look, info, gmdct);

            mag_sort = fn_801F07A4(vb, psy_look, info, mag_memo);

            fn_801F1674(&ci->psy_g_param, psy_look, info, mag_memo);
        }

        memset(sortindex, 0, sizeof(*sortindex) * vi->channels);
        if (psy_look->vi->normal_channel_p) {
            for (i = 0; i < vi->channels; i++) {
                float* mdct = gmdct[i];
                sortindex[i] = (int*)__alloca(sizeof(**sortindex) * n / 2);
                fn_801F0B90(psy_look, mdct, sortindex[i]);
            }
        }

        for (k = (fn_801FB50C(vb) ? 0 : PACKETBLOBS / 2); k <= (fn_801FB50C(vb) ? PACKETBLOBS - 1 : PACKETBLOBS / 2);
             k++) {
            oggpack_buffer* opb = vbi->packetblob[k];

            /* start out our new packet blob with packet type and mode */
            /* Encode the packet type */
            fn_801ED248((void*)opb, 0, 1);
            /* Encode the modenumber */
            /* Encode frame mode, pre,post windowsize, then dispatch */
            fn_801ED248((void*)opb, modenumber, b->modebits);
            if (vb->W) {
                fn_801ED248((void*)opb, vb->lW, 1);
                fn_801ED248((void*)opb, vb->nW, 1);
            }

            /* encode floor, compute masking curve, sep out residue */
            for (i = 0; i < vi->channels; i++) {
                int submap = info->chmuxlist[i];
                float* mdct = gmdct[i];
                float* res = vb->pcm[i];
                int* ilogmask = ilogmaskch[i] = (int*)fn_801FB630(vb, n / 2 * sizeof(**gmdct));

                nonzero[i] = fn_80200390(opb, vb, b->flr[info->floorsubmap[submap]], floor_posts[i][k], ilogmask);

                fn_801EF9A8(psy_look, mdct, ilogmask, res, ci->psy_g_param.sliding_lowpass[vb->W][k]);

                fn_801F0EB0(psy_look, res, res + n / 2, sortindex[i]);
            }

            /* our iteration is now based on masking curve, not prequant and
               coupling.  Only one prequant/coupling step */

            /* quantize/couple */
            /* incomplete implementation that assumes the tree is all depth
               one, or no tree at all */
            if (info->coupling_steps) {
                fn_801F12D4(k, &ci->psy_g_param, psy_look, info, vb->pcm, mag_memo, mag_sort, ilogmaskch, nonzero,
                            ci->psy_g_param.sliding_lowpass[vb->W][k]);
            }

            /* classify and encode by submap */
            for (i = 0; i < info->submaps; i++) {
                int ch_in_bundle = 0;
                long** classifications;
                int resnum = info->residuesubmap[i];

                for (j = 0; j < vi->channels; j++) {
                    if (info->chmuxlist[j] == i) {
                        zerobundle[ch_in_bundle] = 0;
                        if (nonzero[j]) {
                            zerobundle[ch_in_bundle] = 1;
                        }
                        res_bundle[ch_in_bundle] = vb->pcm[j];
                        couple_bundle[ch_in_bundle++] = vb->pcm[j] + n / 2;
                    }
                }

                classifications = lbl_804561E0[ci->residue_type[resnum]]->class_(
                    vb, b->residue[resnum], couple_bundle, zerobundle, ch_in_bundle);

                lbl_804561E0[ci->residue_type[resnum]]->forward(opb, vb, b->residue[resnum], couple_bundle, 0,
                                                                zerobundle, ch_in_bundle, classifications);
            }

            /* ok, done encoding.  Next protopacket. */
        }
    }

    return 0;
}

// mapping0_inverse: decode floors and residues of one block, undo coupling, apply the spectral envelope and
// run the inverse MDCT in place on every channel.
extern "C" int fn_80202C7C(vorbis_block* vb, void* l) {
    vorbis_dsp_state* vd = vb->vd;
    vorbis_info* vi = vd->vi;
    codec_setup_info* ci = vi->codec_setup;
    private_state* b = (private_state*)vd->backend_state;
    vorbis_info_mapping0* info = (vorbis_info_mapping0*)l;

    int i, j;
    long n = vb->pcmend = ci->blocksizes[vb->W];

    float** pcmbundle = (float**)__alloca(sizeof(*pcmbundle) * vi->channels);
    int* zerobundle = (int*)__alloca(sizeof(*zerobundle) * vi->channels);

    int* nonzero = (int*)__alloca(sizeof(*nonzero) * vi->channels);
    void** floormemo = (void**)__alloca(sizeof(*floormemo) * vi->channels);

    /* recover the spectral envelope; store it in the PCM vector for now */
    for (i = 0; i < vi->channels; i++) {
        int submap = info->chmuxlist[i];
        floormemo[i] = lbl_8054D1C0[ci->floor_type[info->floorsubmap[submap]]]->inverse1(
            vb, b->flr[info->floorsubmap[submap]]);
        if (floormemo[i]) {
            nonzero[i] = 1;
        } else {
            nonzero[i] = 0;
        }
        memset(vb->pcm[i], 0, sizeof(*vb->pcm[i]) * n / 2);
    }

    /* channel coupling can 'dirty' the nonzero listing */
    for (i = 0; i < info->coupling_steps; i++) {
        if (nonzero[info->coupling_mag[i]] || nonzero[info->coupling_ang[i]]) {
            nonzero[info->coupling_mag[i]] = 1;
            nonzero[info->coupling_ang[i]] = 1;
        }
    }

    /* recover the residue into our working vectors */
    for (i = 0; i < info->submaps; i++) {
        int ch_in_bundle = 0;
        for (j = 0; j < vi->channels; j++) {
            if (info->chmuxlist[j] == i) {
                if (nonzero[j]) {
                    zerobundle[ch_in_bundle] = 1;
                } else {
                    zerobundle[ch_in_bundle] = 0;
                }
                pcmbundle[ch_in_bundle++] = vb->pcm[j];
            }
        }

        lbl_804561E0[ci->residue_type[info->residuesubmap[i]]]->inverse(vb, b->residue[info->residuesubmap[i]],
                                                                         pcmbundle, zerobundle, ch_in_bundle);
    }

    /* channel coupling */
    for (i = info->coupling_steps - 1; i >= 0; i--) {
        float* pcmM = vb->pcm[info->coupling_mag[i]];
        float* pcmA = vb->pcm[info->coupling_ang[i]];

        for (j = 0; j < n / 2; j++) {
            float mag = pcmM[j];
            float ang = pcmA[j];

            if (mag > 0) {
                if (ang > 0) {
                    pcmM[j] = mag;
                    pcmA[j] = mag - ang;
                } else {
                    pcmA[j] = mag;
                    pcmM[j] = mag + ang;
                }
            } else {
                if (ang > 0) {
                    pcmM[j] = mag;
                    pcmA[j] = mag + ang;
                } else {
                    pcmA[j] = mag;
                    pcmM[j] = mag - ang;
                }
            }
        }
    }

    /* compute and apply spectral envelope */
    for (i = 0; i < vi->channels; i++) {
        float* pcm = vb->pcm[i];
        int submap = info->chmuxlist[i];
        lbl_8054D1C0[ci->floor_type[info->floorsubmap[submap]]]->inverse2(vb, b->flr[info->floorsubmap[submap]],
                                                                          floormemo[i], pcm);
    }

    /* transform the PCM data; takes PCM vector, vb; modifies PCM vector */
    /* only MDCT right now.... */
    for (i = 0; i < vi->channels; i++) {
        float* pcm = vb->pcm[i];
        fn_80203F40(b->transform[vb->W][0], pcm, pcm);
    }

    /* all done! */
    return 0;
}


// mdct.c ------------------------------------------------------------------------------------------------
// mdct_lookup (mdct.h, 0x14 bytes)
struct mdct_lookup {
    int n;          // 0x00
    int log2n;      // 0x04
    float* trig;    // 0x08 n + n/4 floats
    int* bitrev;    // 0x0C n/4 entries
    float scale;    // 0x10 4/n
};

extern "C" double cos(double x);
extern "C" double sin(double x);
extern "C" double fn_802B8454(double x);    // log
extern "C" double fn_802B809C(double x);    // rint

// libvorbis mdct.c mdct_init: trig table (n + n/4 floats), bit-reverse table (n/4 ints), scale 4/n.
// M_PI is a float constant here.
extern "C" void fn_802030C8(mdct_lookup* lookup, int n) {
    int* bitrev = (int*)fn_801E8C00(sizeof(*bitrev) * (n / 4));
    float* T = (float*)fn_801E8C00(sizeof(*T) * (n + n / 4));

    int i;
    int n2 = n >> 1;
    int log2n = lookup->log2n = (int)fn_802B809C(fn_802B8454((float)n) / fn_802B8454(2.f));
    lookup->n = n;
    lookup->trig = T;
    lookup->bitrev = bitrev;

    for (i = 0; i < n / 4; i++) {
        T[i * 2] = cos((3.1415927f / n) * (4 * i));
        T[i * 2 + 1] = -sin((3.1415927f / n) * (4 * i));
        T[n2 + i * 2] = cos((3.1415927f / (2 * n)) * (2 * i + 1));
        T[n2 + i * 2 + 1] = sin((3.1415927f / (2 * n)) * (2 * i + 1));
    }
    for (i = 0; i < n / 8; i++) {
        T[n + i * 2] = cos((3.1415927f / n) * (4 * i + 2)) * .5;
        T[n + i * 2 + 1] = -sin((3.1415927f / n) * (4 * i + 2)) * .5;
    }

    {
        int mask = (1 << (log2n - 1)) - 1, i, j;
        int msb = 1 << (log2n - 2);
        for (i = 0; i < n / 8; i++) {
            int acc = 0;
            for (j = 0; msb >> j; j++) {
                if ((msb >> j) & i) {
                    acc |= 1 << j;
                }
            }
            bitrev[i * 2] = ((~acc) & mask) - 1;
            bitrev[i * 2 + 1] = acc;
        }
    }
    lookup->scale = 4.f / n;
}

// libvorbis mdct.c mdct_butterfly_8: in-place 8-point butterfly (4 registers).
extern "C" void fn_80203420(float* x) {
    float r0 = x[6] + x[2];
    float r1 = x[6] - x[2];
    float r2 = x[4] + x[0];
    float r3 = x[4] - x[0];

    x[6] = r0 + r2;
    x[4] = r0 - r2;

    r0 = x[5] - x[1];
    r2 = x[7] - x[3];
    x[0] = r1 + r0;
    x[2] = r1 - r0;

    r0 = x[5] + x[1];
    r1 = x[7] + x[3];
    x[3] = r2 + r3;
    x[1] = r2 - r3;
    x[7] = r1 + r0;
    x[5] = r1 - r0;
}

// libvorbis mdct_butterfly_16 (cPI2_8 = 0.70710678f).
extern "C" void fn_802034A4(float* x) {
    float r0 = x[1] - x[9];
    float r1 = x[0] - x[8];

    x[8] += x[0];
    x[9] += x[1];
    x[0] = (r0 + r1) * 0.70710677f;
    x[1] = (r0 - r1) * 0.70710677f;

    r0 = x[3] - x[11];
    r1 = x[10] - x[2];
    x[10] += x[2];
    x[11] += x[3];
    x[2] = r0;
    x[3] = r1;

    r0 = x[12] - x[4];
    r1 = x[13] - x[5];
    x[12] += x[4];
    x[13] += x[5];
    x[4] = (r0 - r1) * 0.70710677f;
    x[5] = (r0 + r1) * 0.70710677f;

    r0 = x[14] - x[6];
    r1 = x[15] - x[7];
    x[14] += x[6];
    x[15] += x[7];
    x[6] = r0;
    x[7] = r1;

    fn_80203420(x);
    fn_80203420(x + 8);
}

// libvorbis mdct_butterfly_32 (cPI1_8 = 0.92387953f, cPI2_8 = 0.70710678f, cPI3_8 = 0.38268343f).
extern "C" void fn_80203634(float* x) {
    float r0 = x[30] - x[14];
    float r1 = x[31] - x[15];

    x[30] += x[14];
    x[31] += x[15];
    x[14] = r0;
    x[15] = r1;

    r0 = x[28] - x[12];
    r1 = x[29] - x[13];
    x[28] += x[12];
    x[29] += x[13];
    x[12] = r0 * 0.9238795f - r1 * 0.38268343f;
    x[13] = r0 * 0.38268343f + r1 * 0.9238795f;

    r0 = x[26] - x[10];
    r1 = x[27] - x[11];
    x[26] += x[10];
    x[27] += x[11];
    x[10] = (r0 - r1) * 0.70710677f;
    x[11] = (r0 + r1) * 0.70710677f;

    r0 = x[24] - x[8];
    r1 = x[25] - x[9];
    x[24] += x[8];
    x[25] += x[9];
    x[8] = r0 * 0.38268343f - r1 * 0.9238795f;
    x[9] = r1 * 0.38268343f + r0 * 0.9238795f;

    r0 = x[22] - x[6];
    r1 = x[7] - x[23];
    x[22] += x[6];
    x[23] += x[7];
    x[6] = r1;
    x[7] = r0;

    r0 = x[4] - x[20];
    r1 = x[5] - x[21];
    x[20] += x[4];
    x[21] += x[5];
    x[4] = r1 * 0.9238795f + r0 * 0.38268343f;
    x[5] = r1 * 0.38268343f - r0 * 0.9238795f;

    r0 = x[2] - x[18];
    r1 = x[3] - x[19];
    x[18] += x[2];
    x[19] += x[3];
    x[2] = (r1 + r0) * 0.70710677f;
    x[3] = (r1 - r0) * 0.70710677f;

    r0 = x[0] - x[16];
    r1 = x[1] - x[17];
    x[16] += x[0];
    x[17] += x[1];
    x[0] = r1 * 0.38268343f + r0 * 0.9238795f;
    x[1] = r1 * 0.9238795f - r0 * 0.38268343f;

    fn_802034A4(x);
    fn_802034A4(x + 16);
}

// libvorbis mdct_butterfly_first: N point first stage butterfly (in place, 2 registers).
extern "C" void fn_802039A8(float* T, float* x, long points) {
    float* x1 = x + points - 8;
    float* x2 = x + (points >> 1) - 8;
    float r0;
    float r1;

    do {
        r0 = x1[6] - x2[6];
        r1 = x1[7] - x2[7];
        x1[6] += x2[6];
        x1[7] += x2[7];
        x2[6] = r1 * T[1] + r0 * T[0];
        x2[7] = r1 * T[0] - r0 * T[1];

        r0 = x1[4] - x2[4];
        r1 = x1[5] - x2[5];
        x1[4] += x2[4];
        x1[5] += x2[5];
        x2[4] = r1 * T[5] + r0 * T[4];
        x2[5] = r1 * T[4] - r0 * T[5];

        r0 = x1[2] - x2[2];
        r1 = x1[3] - x2[3];
        x1[2] += x2[2];
        x1[3] += x2[3];
        x2[2] = r1 * T[9] + r0 * T[8];
        x2[3] = r1 * T[8] - r0 * T[9];

        r0 = x1[0] - x2[0];
        r1 = x1[1] - x2[1];
        x1[0] += x2[0];
        x1[1] += x2[1];
        x2[0] = r1 * T[13] + r0 * T[12];
        x2[1] = r1 * T[12] - r0 * T[13];

        x1 -= 8;
        x2 -= 8;
        T += 16;
    } while (x2 >= x);
}

// libvorbis mdct_butterfly_generic: N point butterfly with trig stride trigint.
extern "C" void fn_80203B3C(float* T, float* x, long points, long trigint) {
    float* x1 = x + points - 8;
    float* x2 = x + (points >> 1) - 8;
    float r0;
    float r1;

    do {
        r0 = x1[6] - x2[6];
        r1 = x1[7] - x2[7];
        x1[6] += x2[6];
        x1[7] += x2[7];
        x2[6] = r1 * T[1] + r0 * T[0];
        x2[7] = r1 * T[0] - r0 * T[1];

        T += trigint;

        r0 = x1[4] - x2[4];
        r1 = x1[5] - x2[5];
        x1[4] += x2[4];
        x1[5] += x2[5];
        x2[4] = r1 * T[1] + r0 * T[0];
        x2[5] = r1 * T[0] - r0 * T[1];

        T += trigint;

        r0 = x1[2] - x2[2];
        r1 = x1[3] - x2[3];
        x1[2] += x2[2];
        x1[3] += x2[3];
        x2[2] = r1 * T[1] + r0 * T[0];
        x2[3] = r1 * T[0] - r0 * T[1];

        T += trigint;

        r0 = x1[0] - x2[0];
        r1 = x1[1] - x2[1];
        x1[0] += x2[0];
        x1[1] += x2[1];
        x2[0] = r1 * T[1] + r0 * T[0];
        x2[1] = r1 * T[0] - r0 * T[1];

        T += trigint;

        x1 -= 8;
        x2 -= 8;
    } while (x2 >= x);
}

// libvorbis mdct_butterflies: first stage, generic stages, then 32-point blocks.
extern "C" void fn_80203CE0(mdct_lookup* init, float* x, long points) {
    float* T = init->trig;
    long stages = init->log2n - 5;
    long i, j;

    if (--stages > 0) {
        fn_802039A8(T, x, points);
    }

    for (i = 1; --stages > 0; i++) {
        for (j = 0; j < (1 << i); j++) {
            fn_80203B3C(T, x + (points >> i) * j, points >> i, 4 << i);
        }
    }

    for (j = 0; j < points; j += 32) {
        fn_80203634(x + j);
    }
}

// libvorbis mdct_clear
extern "C" void fn_80203DA8(mdct_lookup* l) {
    if (l) {
        if (l->trig) {
            fn_801E8C68(l->trig);
        }
        if (l->bitrev) {
            fn_801E8C68(l->bitrev);
        }
        memset(l, 0, sizeof(*l));
    }
}

// libvorbis mdct_bitreverse: bit-reverse permutation merged with the first post-rotation.
extern "C" void fn_80203E08(mdct_lookup* init, float* x) {
    long n = init->n;
    int* bit = init->bitrev;
    float* w0 = x;
    float* w1 = x = w0 + (n >> 1);
    float* T = init->trig + n;

    do {
        float* x0 = x + bit[0];
        float* x1 = x + bit[1];

        float r0 = x0[1] - x1[1];
        float r1 = x0[0] + x1[0];
        float r2 = r1 * T[0] + r0 * T[1];
        float r3 = r1 * T[1] - r0 * T[0];

        w1 -= 4;

        r0 = (x0[1] + x1[1]) * .5f;
        r1 = (x0[0] - x1[0]) * .5f;

        w0[0] = r0 + r2;
        w1[2] = r0 - r2;
        w0[1] = r1 + r3;
        w1[3] = r3 - r1;

        x0 = x + bit[2];
        x1 = x + bit[3];

        r0 = x0[1] - x1[1];
        r1 = x0[0] + x1[0];
        r2 = r1 * T[2] + r0 * T[3];
        r3 = r1 * T[3] - r0 * T[2];

        r0 = (x0[1] + x1[1]) * .5f;
        r1 = (x0[0] - x1[0]) * .5f;

        w0[2] = r0 + r2;
        w1[0] = r0 - r2;
        w0[3] = r1 + r3;
        w1[1] = r3 - r1;

        T += 4;
        bit += 4;
        w0 += 4;
    } while (w0 < w1);
}

// libvorbis mdct_backward: rotate, butterflies, bit-reverse, then rotate + window into out[0..n).
extern "C" void fn_80203F40(mdct_lookup* init, float* in, float* out) {
    int n = init->n;
    int n2 = n >> 1;
    int n4 = n >> 2;

    /* rotate */

    float* iX = in + n2 - 7;
    float* oX = out + n2 + n4;
    float* T = init->trig + n4;

    do {
        oX -= 4;
        oX[0] = -iX[2] * T[3] - iX[0] * T[2];
        oX[1] = iX[0] * T[3] - iX[2] * T[2];
        oX[2] = -iX[6] * T[1] - iX[4] * T[0];
        oX[3] = iX[4] * T[1] - iX[6] * T[0];
        iX -= 8;
        T += 4;
    } while (iX >= in);

    iX = in + n2 - 8;
    oX = out + n2 + n4;
    T = init->trig + n4;

    do {
        T -= 4;
        oX[0] = iX[4] * T[3] + iX[6] * T[2];
        oX[1] = iX[4] * T[2] - iX[6] * T[3];
        oX[2] = iX[0] * T[1] + iX[2] * T[0];
        oX[3] = iX[0] * T[0] - iX[2] * T[1];
        iX -= 8;
        oX += 4;
    } while (iX >= in);

    fn_80203CE0(init, out + n2, n2);
    fn_80203E08(init, out);

    /* rotate + window */

    {
        float* oX1 = out + n2 + n4;
        float* oX2 = out + n2 + n4;
        float* iX = out;
        T = init->trig + n2;

        do {
            oX1 -= 4;

            oX1[3] = iX[0] * T[1] - iX[1] * T[0];
            oX2[0] = -(iX[0] * T[0] + iX[1] * T[1]);

            oX1[2] = iX[2] * T[3] - iX[3] * T[2];
            oX2[1] = -(iX[2] * T[2] + iX[3] * T[3]);

            oX1[1] = iX[4] * T[5] - iX[5] * T[4];
            oX2[2] = -(iX[4] * T[4] + iX[5] * T[5]);

            oX1[0] = iX[6] * T[7] - iX[7] * T[6];
            oX2[3] = -(iX[6] * T[6] + iX[7] * T[7]);

            oX2 += 4;
            iX += 8;
            T += 8;
        } while (iX < oX1);

        iX = out + n2 + n4;
        oX1 = out + n4;
        oX2 = oX1;

        do {
            oX1 -= 4;
            iX -= 4;

            oX2[0] = -(oX1[3] = iX[3]);
            oX2[1] = -(oX1[2] = iX[2]);
            oX2[2] = -(oX1[1] = iX[1]);
            oX2[3] = -(oX1[0] = iX[0]);

            oX2 += 4;
        } while (oX2 < iX);

        iX = out + n2 + n4;
        oX1 = out + n2 + n4;
        oX2 = out + n2;
        do {
            oX1 -= 4;
            oX1[0] = iX[3];
            oX1[1] = iX[2];
            oX1[2] = iX[1];
            oX1[3] = iX[0];
            iX += 4;
        } while (oX1 > oX2);
    }
}

// libvorbis mdct_forward: window + rotate + step 1 into an alloca'd work buffer, butterflies, bit-reverse,
// then rotate + post-rotate + scale into out.
extern "C" void fn_8020428C(mdct_lookup* init, float* in, float* out) {
    int n = init->n;
    int n2 = n >> 1;
    int n4 = n >> 2;
    int n8 = n >> 3;
    float* w = (float*)__alloca(n * sizeof(*w)); /* forward needs working space */
    float* w2 = w + n2;

    /* rotate */

    /* window + rotate + step 1 */

    float r0;
    float r1;
    float* x0 = in + n2 + n4;
    float* x1 = x0 + 1;
    float* T = init->trig + n2;

    int i = 0;

    for (i = 0; i < n8; i += 2) {
        x0 -= 4;
        T -= 2;
        r0 = x0[2] + x1[0];
        r1 = x0[0] + x1[2];
        w2[i] = r1 * T[1] + r0 * T[0];
        w2[i + 1] = r1 * T[0] - r0 * T[1];
        x1 += 4;
    }

    x1 = in + 1;

    for (; i < n2 - n8; i += 2) {
        T -= 2;
        x0 -= 4;
        r0 = x0[2] - x1[0];
        r1 = x0[0] - x1[2];
        w2[i] = r1 * T[1] + r0 * T[0];
        w2[i + 1] = r1 * T[0] - r0 * T[1];
        x1 += 4;
    }

    x0 = in + n;

    for (; i < n2; i += 2) {
        T -= 2;
        x0 -= 4;
        r0 = -x0[2] - x1[0];
        r1 = -x0[0] - x1[2];
        w2[i] = r1 * T[1] + r0 * T[0];
        w2[i + 1] = r1 * T[0] - r0 * T[1];
        x1 += 4;
    }

    fn_80203CE0(init, w + n2, n2);
    fn_80203E08(init, w);

    /* roatate + post-rotate + scale */
    T = init->trig + n2;
    x0 = out + n2;

    for (i = 0; i < n4; i++) {
        x0--;
        out[i] = (w[0] * T[0] + w[1] * T[1]) * init->scale;
        x0[0] = (w[0] * T[1] - w[1] * T[0]) * init->scale;
        w += 2;
        T += 2;
    }
}
