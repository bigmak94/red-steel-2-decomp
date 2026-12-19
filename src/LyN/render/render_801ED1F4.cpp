// LyN render TU tail, 0x801ED1F4-0x801F012C: libogg bitwise.c (oggpack_*), then libvorbis 1.2.x lib/psy.c
// (encoder psychoacoustics: tone curves, _vp_psy_init/_clear, seed/mask passes, bark noise fit), written
// verbatim from the reference sources (alloca = __alloca).
// Built with the same optimisation flags as render_801EC244.cpp (one TU, function_align 4).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

// libogg oggpack_buffer: endbyte, endbit, buffer, ptr, storage (0x14 bytes)
struct oggpack_buffer {
    long endbyte;               // 0x00
    int endbit;                 // 0x04
    unsigned char* buffer;      // 0x08
    unsigned char* ptr;         // 0x0c
    long storage;               // 0x10
};

extern "C" void* fn_801E8C00(unsigned long size);              // _ogg_malloc
extern "C" void* fn_801E8C54(void* p, unsigned long size);     // _ogg_realloc
extern "C" void fn_801E8C68(void* p);                          // _ogg_free
extern "C" void* memset(void* p, int c, unsigned long n);
extern const unsigned long lbl_8042B5D0[33];                   // mask[bits] = (1 << bits) - 1

// oggpack_writeinit
extern "C" void fn_801ED1F4(oggpack_buffer* b) {
    memset(b, 0, 0x14);
    b->buffer = (unsigned char*)fn_801E8C00(0x100);
    b->ptr = b->buffer;
    b->buffer[0] = 0;
    b->storage = 0x100;
}

// oggpack_write(b, value, bits)
// NONMATCHING: 99.7% mask base / ptr registers swapped (r4/r5) in the first block; logic verified
extern "C" void fn_801ED248(oggpack_buffer* b, unsigned long value, int bits) {
    if (b->endbyte + 4 >= b->storage) {
        b->buffer = (unsigned char*)fn_801E8C54(b->buffer, b->storage + 0x100);
        b->storage += 0x100;
        b->ptr = b->buffer + b->endbyte;
    }

    int e = b->endbit;
    value &= lbl_8042B5D0[bits];
    bits += e;
    b->ptr[0] = b->ptr[0] | value << e;

    if (bits >= 8) {
        b->ptr[1] = value >> (8 - b->endbit);
        if (bits >= 16) {
            b->ptr[2] = value >> (16 - b->endbit);
            if (bits >= 24) {
                b->ptr[3] = value >> (24 - b->endbit);
                if (bits >= 32) {
                    if (b->endbit)
                        b->ptr[4] = value >> (32 - b->endbit);
                    else
                        b->ptr[4] = 0;
                }
            }
        }
    }

    b->endbyte += bits / 8;
    b->ptr += bits / 8;
    b->endbit = bits & 7;
}

// oggpack_writeclear
extern "C" void fn_801ED3B8(oggpack_buffer* b) {
    fn_801E8C68(b->buffer);
    memset(b, 0, 0x14);
}

// oggpack_readinit(b, buf, bytes)
extern "C" void fn_801ED3F8(oggpack_buffer* b, unsigned char* buf, int bytes) {
    memset(b, 0, 0x14);
    b->buffer = b->ptr = buf;
    b->storage = bytes;
}

// oggpack_look(b, bits): peek without advancing, -1 past the end
extern "C" long fn_801ED450(oggpack_buffer* b, int bits) {
    long ret;
    unsigned long m = lbl_8042B5D0[bits];

    bits += b->endbit;

    if (b->endbyte + 4 >= b->storage) {
        if (b->endbyte * 8 + bits > b->storage * 8) return -1;
    }

    ret = b->ptr[0] >> b->endbit;
    if (bits > 8) {
        ret |= b->ptr[1] << (8 - b->endbit);
        if (bits > 16) {
            ret |= b->ptr[2] << (16 - b->endbit);
            if (bits > 24) {
                ret |= b->ptr[3] << (24 - b->endbit);
                if (bits > 32 && b->endbit)
                    ret |= b->ptr[4] << (32 - b->endbit);
            }
        }
    }
    return m & ret;
}

// oggpack_adv(b, bits): skip bits
extern "C" void fn_801ED514(oggpack_buffer* b, int bits) {
    bits += b->endbit;
    b->ptr += bits / 8;
    b->endbyte += bits / 8;
    b->endbit = bits & 7;
}

// oggpack_read(b, bits): read and advance, -1 past the end
extern "C" long fn_801ED548(oggpack_buffer* b, int bits) {
    long ret;
    unsigned long m = lbl_8042B5D0[bits];

    bits += b->endbit;

    if (b->endbyte + 4 >= b->storage) {
        ret = -1L;
        if (b->endbyte * 8 + bits > b->storage * 8) goto overflow;
    }

    ret = b->ptr[0] >> b->endbit;
    if (bits > 8) {
        ret |= b->ptr[1] << (8 - b->endbit);
        if (bits > 16) {
            ret |= b->ptr[2] << (16 - b->endbit);
            if (bits > 24) {
                ret |= b->ptr[3] << (24 - b->endbit);
                if (bits > 32 && b->endbit) {
                    ret |= b->ptr[4] << (32 - b->endbit);
                }
            }
        }
    }
    ret &= m;

overflow:
    b->ptr += bits / 8;
    b->endbyte += bits / 8;
    b->endbit = bits & 7;
    return ret;
}

// float bit helper: copysign(1.0f, x) done on the bit pattern
extern "C" float fn_801ED634(float x) {
    union { float f; unsigned long u; } v;
    v.f = x;
    v.u = (v.u & 0x80000000UL) | 0x3F800000UL;
    return v.f;
}

// frees a 0x24-byte object (if non-null)
extern "C" void fn_801ED658(void* p) {
    if (p != 0) {
        memset(p, 0, 0x24);
        fn_801E8C68(p);
    }
}

// frees a 0x20C-byte object (if non-null)
extern "C" void fn_801ED69C(void* p) {
    if (p != 0) {
        memset(p, 0, 0x20C);
        fn_801E8C68(p);
    }
}

// ---- libvorbis 1.2.x lib/psy.c (encoder psychoacoustics) ----
#define P_BANDS 17
#define P_LEVELS 8
#define P_LEVEL_0 30.
#define P_NOISECURVES 3
#define NOISE_COMPAND_LEVELS 40
#define EHMER_OFFSET 16
#define EHMER_MAX 56
#define MAX_ATH 88
#define NEGINF -9999.f
#define min(x, y) ((x) > (y) ? (y) : (x))
#define max(x, y) ((x) < (y) ? (y) : (x))

extern "C" double fn_802B844C(double);    // exp
extern "C" double fn_802B8454(double);    // log
extern "C" double fn_802B809C(double);    // rint
extern "C" double fn_802B75C4(double);    // atan
extern "C" double floor(double);
extern "C" double ceil(double);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
#define exp fn_802B844C
#define log fn_802B8454
#define rint fn_802B809C
#define atan fn_802B75C4

#define toOC(n) (log(n) * 1.442695f - 5.965784f)
#define fromOC(o) (exp(((o) + 5.965784f) * .693147f))
#define toBARK(n) (13.1f * atan(.00074f * (n)) + 2.24f * atan((n) * (n) * 1.85e-8f) + 1e-4f * (n))

struct vorbis_info_psy {
    int blockflag;                                   // 0x000
    float ath_adjatt;                                // 0x004
    float ath_maxatt;                                // 0x008
    float tone_masteratt[P_NOISECURVES];             // 0x00c
    float tone_centerboost;                          // 0x018
    float tone_decay;                                // 0x01c
    float tone_abs_limit;                            // 0x020
    float toneatt[P_BANDS];                          // 0x024
    int noisemaskp;                                  // 0x068
    float noisemaxsupp;                              // 0x06c
    float noisewindowlo;                             // 0x070
    float noisewindowhi;                             // 0x074
    int noisewindowlomin;                            // 0x078
    int noisewindowhimin;                            // 0x07c
    int noisewindowfixed;                            // 0x080
    float noiseoff[P_NOISECURVES][P_BANDS];          // 0x084
    float noisecompand[NOISE_COMPAND_LEVELS];        // 0x150
    float max_curve_dB;                              // 0x1f0
};

struct vorbis_info_psy_global {
    int eighth_octave_lines;                         // 0x00
};

struct vorbis_look_psy {
    int n;                                           // 0x00
    vorbis_info_psy* vi;                             // 0x04
    float*** tonecurves;                             // 0x08
    float** noiseoffset;                             // 0x0c
    float* ath;                                      // 0x10
    long* octave;                                    // 0x14 (in n.ocshift format)
    long* bark;                                      // 0x18
    long firstoc;                                    // 0x1c
    long shiftoc;                                    // 0x20
    int eighth_octave_lines;                         // 0x24 (power of two)
    int total_octave_lines;                          // 0x28
    long rate;                                       // 0x2c
    float m_val;                                     // 0x30 (AoTuV HF weighting)
};

extern float lbl_80450230[MAX_ATH];                          // ATH
extern const float lbl_80450390[P_BANDS][6][EHMER_MAX];      // tonemasks
extern const float lbl_80455D60[256];                        // FLOOR1_fromdB_INV_LOOKUP
#define ATH lbl_80450230
#define tonemasks lbl_80450390
#define FLOOR1_fromdB_INV_LOOKUP lbl_80455D60

// min_curve
extern "C" void fn_801ED6E0(float* c, float* c2) {
    int i;
    for (i = 0; i < EHMER_MAX; i++) if (c2[i] < c[i]) c[i] = c2[i];
}

// max_curve
extern "C" void fn_801ED7A0(float* c, float* c2) {
    int i;
    for (i = 0; i < EHMER_MAX; i++) if (c2[i] > c[i]) c[i] = c2[i];
}

// attenuate_curve
extern "C" void fn_801ED860(float* c, float att) {
    int i;
    for (i = 0; i < EHMER_MAX; i++)
        c[i] += att;
}

// setup_tone_curves
extern "C" float*** fn_801ED8D4(float curveatt_dB[P_BANDS], float binHz, int n,
                                float center_boost, float center_decay_rate) {
    int i, j, k, m;
    float ath[EHMER_MAX];
    float workc[P_BANDS][P_LEVELS][EHMER_MAX];
    float athc[P_LEVELS][EHMER_MAX];
    float* brute_buffer = (float*)__alloca(n * sizeof(*brute_buffer));

    float*** ret = (float***)fn_801E8C00(sizeof(*ret) * P_BANDS);

    memset(workc, 0, sizeof(workc));

    for (i = 0; i < P_BANDS; i++) {
        /* we add back in the ATH to avoid low level curves falling off to
           -infinity and unnecessarily cutting off high level curves in the
           curve limiting (last step). */
        int ath_offset = i * 4;
        for (j = 0; j < EHMER_MAX; j++) {
            float min = 999.;
            for (k = 0; k < 4; k++)
                if (j + k + ath_offset < MAX_ATH) {
                    if (min > ATH[j + k + ath_offset]) min = ATH[j + k + ath_offset];
                } else {
                    if (min > ATH[MAX_ATH - 1]) min = ATH[MAX_ATH - 1];
                }
            ath[j] = min;
        }

        /* copy curves into working space, replicate the 50dB curve to 30
           and 40, replicate the 100dB curve to 110 */
        for (j = 0; j < 6; j++)
            memcpy(workc[i][j + 2], tonemasks[i][j], EHMER_MAX * sizeof(*tonemasks[i][j]));
        memcpy(workc[i][0], tonemasks[i][0], EHMER_MAX * sizeof(*tonemasks[i][0]));
        memcpy(workc[i][1], tonemasks[i][0], EHMER_MAX * sizeof(*tonemasks[i][0]));

        /* apply centered curve boost/decay */
        for (j = 0; j < P_LEVELS; j++) {
            for (k = 0; k < EHMER_MAX; k++) {
                float adj = center_boost + __abs(EHMER_OFFSET - k) * center_decay_rate;
                if (adj < 0. && center_boost > 0) adj = 0.;
                if (adj > 0. && center_boost < 0) adj = 0.;
                workc[i][j][k] += adj;
            }
        }

        /* normalize curves so the driving amplitude is 0dB */
        /* make temp curves with the ATH overlayed */
        for (j = 0; j < P_LEVELS; j++) {
            fn_801ED860(workc[i][j], curveatt_dB[i] + 100. - (j < 2 ? 2 : j) * 10. - P_LEVEL_0);
            memcpy(athc[j], ath, EHMER_MAX * sizeof(**athc));
            fn_801ED860(athc[j], +100. - j * 10.f - P_LEVEL_0);
            fn_801ED7A0(athc[j], workc[i][j]);
        }

        /* Now limit the louder curves. */
        for (j = 1; j < P_LEVELS; j++) {
            fn_801ED6E0(athc[j], athc[j - 1]);
            fn_801ED6E0(workc[i][j], athc[j]);
        }
    }

    for (i = 0; i < P_BANDS; i++) {
        int hi_curve, lo_curve, bin;
        ret[i] = (float**)fn_801E8C00(sizeof(**ret) * P_LEVELS);

        /* which octave curves will we be compositing? */
        bin = floor(fromOC(i * .5) / binHz);
        lo_curve = ceil(toOC(bin * binHz + 1) * 2);
        hi_curve = floor(toOC((bin + 1) * binHz) * 2);
        if (lo_curve > i) lo_curve = i;
        if (lo_curve < 0) lo_curve = 0;
        if (hi_curve >= P_BANDS) hi_curve = P_BANDS - 1;

        for (m = 0; m < P_LEVELS; m++) {
            ret[i][m] = (float*)fn_801E8C00(sizeof(***ret) * (EHMER_MAX + 2));

            for (j = 0; j < n; j++) brute_buffer[j] = 999.;

            /* render the curve into bins, then pull values back into curve.
               The point is that any inherent subsampling aliasing results in
               a safe minimum */
            for (k = lo_curve; k <= hi_curve; k++) {
                int l = 0;

                for (j = 0; j < EHMER_MAX; j++) {
                    int lo_bin = fromOC(j * .125 + k * .5 - 2.0625) / binHz;
                    int hi_bin = fromOC(j * .125 + k * .5 - 1.9375) / binHz + 1;

                    if (lo_bin < 0) lo_bin = 0;
                    if (lo_bin > n) lo_bin = n;
                    if (lo_bin < l) l = lo_bin;
                    if (hi_bin < 0) hi_bin = 0;
                    if (hi_bin > n) hi_bin = n;

                    for (; l < hi_bin && l < n; l++)
                        if (brute_buffer[l] > workc[k][m][j])
                            brute_buffer[l] = workc[k][m][j];
                }

                for (; l < n; l++)
                    if (brute_buffer[l] > workc[k][m][EHMER_MAX - 1])
                        brute_buffer[l] = workc[k][m][EHMER_MAX - 1];
            }

            /* be equally paranoid about being valid up to next half ocatve */
            if (i + 1 < P_BANDS) {
                int l = 0;
                k = i + 1;
                for (j = 0; j < EHMER_MAX; j++) {
                    int lo_bin = fromOC(j * .125 + i * .5 - 2.0625) / binHz;
                    int hi_bin = fromOC(j * .125 + i * .5 - 1.9375) / binHz + 1;

                    if (lo_bin < 0) lo_bin = 0;
                    if (lo_bin > n) lo_bin = n;
                    if (lo_bin < l) l = lo_bin;
                    if (hi_bin < 0) hi_bin = 0;
                    if (hi_bin > n) hi_bin = n;

                    for (; l < hi_bin && l < n; l++)
                        if (brute_buffer[l] > workc[k][m][j])
                            brute_buffer[l] = workc[k][m][j];
                }

                for (; l < n; l++)
                    if (brute_buffer[l] > workc[k][m][EHMER_MAX - 1])
                        brute_buffer[l] = workc[k][m][EHMER_MAX - 1];
            }

            for (j = 0; j < EHMER_MAX; j++) {
                int bin = fromOC(j * .125 + i * .5 - 2.) / binHz;
                if (bin < 0) {
                    ret[i][m][j + 2] = -999.;
                } else {
                    if (bin >= n) {
                        ret[i][m][j + 2] = -999.;
                    } else {
                        ret[i][m][j + 2] = brute_buffer[bin];
                    }
                }
            }

            /* add fenceposts */
            for (j = 0; j < EHMER_OFFSET; j++)
                if (ret[i][m][j + 2] > -200.f) break;
            ret[i][m][0] = j;

            for (j = EHMER_MAX - 1; j > EHMER_OFFSET + 1; j--)
                if (ret[i][m][j + 2] > -200.f)
                    break;
            ret[i][m][1] = j;
        }
    }

    return ret;
}

// _vp_psy_init
extern "C" void fn_801EE550(vorbis_look_psy* p, vorbis_info_psy* vi,
                            vorbis_info_psy_global* gi, int n, long rate) {
    long i, j, lo = -99, hi = 1;
    long maxoc;
    memset(p, 0, sizeof(*p));

    p->eighth_octave_lines = gi->eighth_octave_lines;
    p->shiftoc = rint(log(gi->eighth_octave_lines * 8.f) / log(2.f)) - 1;

    p->firstoc = toOC(.25f * rate * .5 / n) * (1 << (p->shiftoc + 1)) - gi->eighth_octave_lines;
    maxoc = toOC((n + .25f) * rate * .5 / n) * (1 << (p->shiftoc + 1)) + .5f;
    p->total_octave_lines = maxoc - p->firstoc + 1;
    p->ath = (float*)fn_801E8C00(n * sizeof(*p->ath));

    p->octave = (long*)fn_801E8C00(n * sizeof(*p->octave));
    p->bark = (long*)fn_801E8C00(n * sizeof(*p->bark));
    p->vi = vi;
    p->n = n;
    p->rate = rate;

    /* AoTuV HF weighting */
    p->m_val = 1.;
    if (rate < 26000) p->m_val = 0;
    else if (rate < 38000) p->m_val = .94;   /* 32kHz */
    else if (rate > 46000) p->m_val = 1.275; /* 48kHz */

    /* set up the lookups for a given blocksize and sample rate */

    for (i = 0, j = 0; i < MAX_ATH - 1; i++) {
        int endpos = rint(fromOC((i + 1) * .125 - 2.) * 2 * n / rate);
        float base = ATH[i];
        if (j < endpos) {
            float delta = (ATH[i + 1] - base) / (endpos - j);
            for (; j < endpos && j < n; j++) {
                p->ath[j] = base + 100.;
                base += delta;
            }
        }
    }

    for (i = 0; i < n; i++) {
        float bark = toBARK(rate / (2 * n) * i);

        int lomin = vi->noisewindowlomin;   // (the target keeps lo + lomin as one induction value)
        for (; lo + lomin < i &&
               toBARK(rate / (2 * n) * lo) < (bark - vi->noisewindowlo); lo++);

        for (; hi <= n && (hi < i + vi->noisewindowhimin ||
               toBARK(rate / (2 * n) * hi) < (bark + vi->noisewindowhi)); hi++);

        p->bark[i] = ((lo - 1) << 16) + (hi - 1);
    }

    for (i = 0; i < n; i++)
        p->octave[i] = toOC((i + .25f) * .5 * rate / n) * (1 << (p->shiftoc + 1)) + .5f;

    p->tonecurves = fn_801ED8D4(vi->toneatt, rate * .5 / n, n,
                                vi->tone_centerboost, vi->tone_decay);

    /* set up rolling noise median */
    p->noiseoffset = (float**)fn_801E8C00(P_NOISECURVES * sizeof(*p->noiseoffset));
    for (i = 0; i < P_NOISECURVES; i++)
        p->noiseoffset[i] = (float*)fn_801E8C00(n * sizeof(**p->noiseoffset));

    for (i = 0; i < n; i++) {
        float halfoc = toOC((i + .5) * rate / (2. * n)) * 2.;
        int inthalfoc;
        float del;

        if (halfoc < 0) halfoc = 0;
        if (halfoc >= P_BANDS - 1) halfoc = P_BANDS - 1;
        inthalfoc = (int)halfoc;
        del = halfoc - inthalfoc;

        for (j = 0; j < P_NOISECURVES; j++)
            p->noiseoffset[j][i] =
                p->vi->noiseoff[j][inthalfoc] * (1. - del) +
                p->vi->noiseoff[j][inthalfoc + 1] * del;
    }
}

// _vp_psy_clear
extern "C" void fn_801EED84(vorbis_look_psy* p) {
    int i, j;
    if (p) {
        if (p->ath) fn_801E8C68(p->ath);
        if (p->octave) fn_801E8C68(p->octave);
        if (p->bark) fn_801E8C68(p->bark);
        if (p->tonecurves) {
            for (i = 0; i < P_BANDS; i++) {
                for (j = 0; j < P_LEVELS; j++) {
                    fn_801E8C68(p->tonecurves[i][j]);
                }
                fn_801E8C68(p->tonecurves[i]);
            }
            fn_801E8C68(p->tonecurves);
        }
        if (p->noiseoffset) {
            for (i = 0; i < P_NOISECURVES; i++) {
                fn_801E8C68(p->noiseoffset[i]);
            }
            fn_801E8C68(p->noiseoffset);
        }
        memset(p, 0, sizeof(*p));
    }
}

// seed_curve
extern "C" void fn_801EEE8C(float* seed, const float** curves, float amp,
                            int oc, int n, int linesper, float dBoffset) {
    int i, post1;
    int seedptr;
    const float *posts, *curve;

    int choice = (int)((amp + dBoffset - P_LEVEL_0) * .1f);
    choice = max(choice, 0);
    choice = min(choice, P_LEVELS - 1);
    posts = curves[choice];
    curve = posts + 2;
    post1 = (int)posts[1];
    seedptr = oc + (posts[0] - EHMER_OFFSET) * linesper - (linesper >> 1);

    for (i = posts[0]; i < post1; i++) {
        if (seedptr > 0) {
            float lin = amp + curve[i];
            if (seed[seedptr] < lin) seed[seedptr] = lin;
        }
        seedptr += linesper;
        if (seedptr >= n) break;
    }
}

// seed_loop
extern "C" void fn_801EEFBC(vorbis_look_psy* p, const float*** curves, const float* f,
                            const float* flr, float* seed, float specmax) {
    vorbis_info_psy* vi = p->vi;
    long n = p->n, i;
    float dBoffset = vi->max_curve_dB - specmax;

    /* prime the working vector with peak values */

    for (i = 0; i < n; i++) {
        float max = f[i];
        long oc = p->octave[i];
        while (i + 1 < n && p->octave[i + 1] == oc) {
            i++;
            if (f[i] > max) max = f[i];
        }

        if (max + 6.f > flr[i]) {
            oc = oc >> p->shiftoc;

            if (oc >= P_BANDS) oc = P_BANDS - 1;
            if (oc < 0) oc = 0;

            fn_801EEE8C(seed,
                        curves[oc],
                        max,
                        p->octave[i] - p->firstoc,
                        p->total_octave_lines,
                        p->eighth_octave_lines,
                        dBoffset);
        }
    }
}

// seed_chase
extern "C" void fn_801EF0F8(float* seeds, int linesper, long n) {
    long* posstack = (long*)__alloca(n * sizeof(*posstack));
    float* ampstack = (float*)__alloca(n * sizeof(*ampstack));
    long stack = 0;
    long pos = 0;
    long i;

    for (i = 0; i < n; i++) {
        if (stack < 2) {
            posstack[stack] = i;
            ampstack[stack++] = seeds[i];
        } else {
            while (1) {
                if (seeds[i] < ampstack[stack - 1]) {
                    posstack[stack] = i;
                    ampstack[stack++] = seeds[i];
                    break;
                } else {
                    if (i < posstack[stack - 1] + linesper) {
                        if (stack > 1 && ampstack[stack - 1] <= ampstack[stack - 2] &&
                            i < posstack[stack - 2] + linesper) {
                            /* we completely overlap, making stack-1 irrelevant.  pop it */
                            stack--;
                            continue;
                        }
                    }
                    posstack[stack] = i;
                    ampstack[stack++] = seeds[i];
                    break;
                }
            }
        }
    }

    /* the stack now contains only the positions that are relevant. Scan
       'em straight through */

    for (i = 0; i < stack; i++) {
        long endpos;
        if (i < stack - 1 && ampstack[i + 1] > ampstack[i]) {
            endpos = posstack[i + 1];
        } else {
            endpos = posstack[i] + linesper + 1; /* +1 is important, else bin 0 is
                                                    discarded in short frames */
        }
        if (endpos > n) endpos = n;
        for (; pos < endpos; pos++)
            seeds[pos] = ampstack[i];
    }

    /* there.  Linear-time chase */
}

// max_seeds
extern "C" void fn_801EF30C(vorbis_look_psy* p, float* seed, float* flr) {
    long n = p->total_octave_lines;
    int linesper = p->eighth_octave_lines;
    long linpos = 0;
    long pos;

    fn_801EF0F8(seed, linesper, n); /* for masking */

    pos = p->octave[0] - p->firstoc - (linesper >> 1);

    while (linpos + 1 < p->n) {
        float minV = seed[pos];
        long end = ((p->octave[linpos] + p->octave[linpos + 1]) >> 1) - p->firstoc;
        if (minV > p->vi->tone_abs_limit) minV = p->vi->tone_abs_limit;
        while (pos + 1 <= end) {
            pos++;
            if ((seed[pos] > NEGINF && seed[pos] < minV) || minV == NEGINF)
                minV = seed[pos];
        }

        end = pos + p->firstoc;
        for (; linpos < p->n && p->octave[linpos] <= end; linpos++)
            if (flr[linpos] < minV) flr[linpos] = minV;
    }

    {
        float minV = seed[p->total_octave_lines - 1];
        for (; linpos < p->n; linpos++)
            if (flr[linpos] < minV) flr[linpos] = minV;
    }
}

// bark_noise_hybridmp
// A, B, D (R) are deliberately uninitialised: the target has no initialisation code for them, so the
// original relies on the first or second loop running at least once. The no-op `x = x;` in the break
// blocks reproduces the target's block layout (exit edge placed before the loop body).
extern "C" void fn_801EF48C(int n, const long* b, const float* f, float* noise,
                            const float offset, const int fixed) {
    float* N = (float*)__alloca(n * sizeof(*N));
    float* X = (float*)__alloca(n * sizeof(*N));
    float* XX = (float*)__alloca(n * sizeof(*N));
    float* Y = (float*)__alloca(n * sizeof(*N));
    float* XY = (float*)__alloca(n * sizeof(*N));

    float tN, tX, tXX, tY, tXY;
    int i;

    int lo, hi;
    float R, A, B, D;
    float w, x, y;

    tN = tX = tXX = tY = tXY = 0.f;

    y = f[0] + offset;
    if (y < 1.f) y = 1.f;

    w = y * y * .5;

    tN += w;
    tX += w;
    tY += w * y;

    N[0] = tN;
    X[0] = tX;
    XX[0] = tXX;
    Y[0] = tY;
    XY[0] = tXY;

    for (i = 1, x = 1.f; i < n; i++, x += 1.f) {
        y = f[i] + offset;
        if (y < 1.f) y = 1.f;

        w = y * y;

        tN += w;
        tX += w * x;
        tXX += w * x * x;
        tY += w * y;
        tXY += w * x * y;

        N[i] = tN;
        X[i] = tX;
        XX[i] = tXX;
        Y[i] = tY;
        XY[i] = tXY;
    }

    for (i = 0, x = 0.f;; i++, x += 1.f) {
        lo = b[i] >> 16;
        if (lo >= 0) { x = x; break; }
        hi = b[i] & 0xffff;

        tN = N[hi] + N[-lo];
        tX = X[hi] - X[-lo];
        tXX = XX[hi] + XX[-lo];
        tY = Y[hi] + Y[-lo];
        tXY = XY[hi] - XY[-lo];

        A = tY * tXX - tX * tXY;
        B = tN * tXY - tX * tY;
        D = tN * tXX - tX * tX;
        R = (A + x * B) / D;
        if (R < 0.f)
            R = 0.f;

        noise[i] = R - offset;
    }

    for (;; i++, x += 1.f) {
        lo = b[i] >> 16;
        hi = b[i] & 0xffff;
        if (hi >= n) { x = x; break; }

        tN = N[hi] - N[lo];
        tX = X[hi] - X[lo];
        tXX = XX[hi] - XX[lo];
        tY = Y[hi] - Y[lo];
        tXY = XY[hi] - XY[lo];

        A = tY * tXX - tX * tXY;
        B = tN * tXY - tX * tY;
        D = tN * tXX - tX * tX;
        R = (A + x * B) / D;
        if (R < 0.f) R = 0.f;

        noise[i] = R - offset;
    }
    for (; i < n; i++, x += 1.f) {
        R = (A + x * B) / D;
        if (R < 0.f) R = 0.f;

        noise[i] = R - offset;
    }

    if (fixed <= 0) return;

    for (i = 0, x = 0.f;; i++, x += 1.f) {
        hi = i + fixed / 2;
        lo = hi - fixed;
        if (lo >= 0) { x = x; break; }

        tN = N[hi] + N[-lo];
        tX = X[hi] - X[-lo];
        tXX = XX[hi] + XX[-lo];
        tY = Y[hi] + Y[-lo];
        tXY = XY[hi] - XY[-lo];

        A = tY * tXX - tX * tXY;
        B = tN * tXY - tX * tY;
        D = tN * tXX - tX * tX;
        R = (A + x * B) / D;

        if (R - offset < noise[i]) noise[i] = R - offset;
    }
    for (;; i++, x += 1.f) {
        hi = i + fixed / 2;
        lo = hi - fixed;
        if (hi >= n) { x = x; break; }

        tN = N[hi] - N[lo];
        tX = X[hi] - X[lo];
        tXX = XX[hi] - XX[lo];
        tY = Y[hi] - Y[lo];
        tXY = XY[hi] - XY[lo];

        A = tY * tXX - tX * tXY;
        B = tN * tXY - tX * tY;
        D = tN * tXX - tX * tX;
        R = (A + x * B) / D;

        if (R - offset < noise[i]) noise[i] = R - offset;
    }
    for (; i < n; i++, x += 1.f) {
        R = (A + x * B) / D;
        if (R - offset < noise[i]) noise[i] = R - offset;
    }
}

// _vp_remove_floor
extern "C" void fn_801EF9A8(vorbis_look_psy* p, float* mdct, int* codedflr, float* residue,
                            int sliding_lowpass) {
    int i, n = p->n;

    if (sliding_lowpass > n) sliding_lowpass = n;

    for (i = 0; i < sliding_lowpass; i++) {
        residue[i] =
            mdct[i] * FLOOR1_fromdB_INV_LOOKUP[codedflr[i]];
    }

    for (; i < n; i++)
        residue[i] = 0.;
}

// _vp_noisemask
extern "C" void fn_801EFBC0(vorbis_look_psy* p, float* logmdct, float* logmask) {
    int i, n = p->n;
    float* work = (float*)__alloca(n * sizeof(*work));

    fn_801EF48C(n, p->bark, logmdct, logmask,
                140., -1);

    for (i = 0; i < n; i++) work[i] = logmdct[i] - logmask[i];

    fn_801EF48C(n, p->bark, work, logmask, 0.,
                p->vi->noisewindowfixed);

    for (i = 0; i < n; i++) work[i] = logmdct[i] - work[i];

    for (i = 0; i < n; i++) {
        int dB = logmask[i] + .5;
        if (dB >= NOISE_COMPAND_LEVELS) dB = NOISE_COMPAND_LEVELS - 1;
        if (dB < 0) dB = 0;
        logmask[i] = work[i] + p->vi->noisecompand[dB];
    }
}

// _vp_tonemask
extern "C" void fn_801EFF10(vorbis_look_psy* p, float* logfft, float* logmask,
                            float global_specmax, float local_specmax) {
    int i, n = p->n;

    float* seed = (float*)__alloca(sizeof(*seed) * p->total_octave_lines);
    float att = local_specmax + p->vi->ath_adjatt;
    for (i = 0; i < p->total_octave_lines; i++) seed[i] = NEGINF;

    /* set the ATH (floating below localmax, not global max by a
       specified att) */
    if (att < p->vi->ath_maxatt) att = p->vi->ath_maxatt;

    for (i = 0; i < n; i++)
        logmask[i] = p->ath[i] + att;

    /* tone masking */
    fn_801EEFBC(p, (const float***)p->tonecurves, logfft, logmask, seed, global_specmax);
    fn_801EF30C(p, seed, logmask);
}
