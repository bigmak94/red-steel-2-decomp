// LyN render TU, 0x801FE94C-0x8020186C (packet D0147): libvorbis 1.1.x floor1.c (floor1_look .. floor1_inverse2)
// and info.c (_v_readstring .. vorbis_synthesis_headerin), compiled with loop unrolling (optimize_for_size off).
// The code below is the reference libvorbis source with the engine's fn_ names; every function matches byte for byte.
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void exit(int status);
extern "C" void* fn_801E8BAC(long count, unsigned long size);   // _ogg_calloc
extern "C" void fn_801E8C68(void* p);                           // _ogg_free
extern "C" void fn_801ED3F8(void* b, unsigned char* buf, int bytes);   // oggpack_readinit
extern "C" void fn_801ED248(void* b, unsigned long value, int bits);   // oggpack_write
extern "C" long fn_801ED548(void* b, int bits);                 // oggpack_read
extern "C" void fn_801ED69C(void* p);                           // _vi_psy_free
extern "C" void fn_801F4460(struct VStaticCodebook_* b);        // vorbis_staticbook_destroy
extern "C" void fn_801F44A0(struct VCodebook_* b);              // vorbis_book_clear
extern "C" void* fn_801FB630(void* vb, long size);              // _vorbis_block_alloc
extern "C" int fn_801FCFB8(void* opb, struct VStaticCodebook_* s);   // vorbis_staticbook_unpack
extern "C" int fn_801FD2D4(struct VCodebook_* book, int a, void* b);  // vorbis_book_encode
extern "C" long fn_801FD524(struct VCodebook_* book, void* b);  // vorbis_book_decode
extern "C" int fn_801FE4FC(unsigned int v);                     // ilog
extern "C" int fn_801FE934(const void* a, const void* b);       // icomp (qsort comparator)
extern "C" double fn_802B809C(double v);                        // rint
#define rint fn_802B809C
#define abs(x) __abs(x)

extern float lbl_8045E248[];   // FLOOR1_fromdB_LOOKUP[256]
#define FLOOR1_fromdB_LOOKUP lbl_8045E248
extern long lbl_8054E070;      // floor1_encode's static seq counter

// vorbis_info_floor1 (0x460 bytes)
struct VFloor1Info_ {
    int partitions;
    int partitionclass[31];
    int class_dim[16];
    int class_subs[16];
    int class_book[16];
    int class_subbook[16][8];
    int mult;
    int postlist[65];      // 0x344
    float maxover;         // 0x448
    float maxunder;
    float maxerr;
    float twofitweight;
    float twofitatten;     // 0x458
    int n;
};
// vorbis_look_floor1 (0x520 bytes)
struct VFloor1Look_ {
    int sorted_index[65];
    int forward_index[65];
    int reverse_index[65];
    int hineighbor[63];
    int loneighbor[63];
    int posts;             // 0x504
    int n;
    int quant_q;
    VFloor1Info_* vi;      // 0x510
    long phrasebits;
    long postbits;
    long frames;
};
// lsfit_acc
struct VLsfitAcc_ {
    long x0;
    long x1;
    long xa;
    long ya;
    long x2a;
    long y2a;
    long xya;
    long an;
};
struct VOggpack_ { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
struct VComment_ { char** user_comments; int* comment_lengths; int comments; char* vendor; };
struct VOggPacket_ { unsigned char* packet; long bytes; long b_o_s; };
struct VModeInfo_ { int blockflag; int windowtype; int transformtype; int mapping; };
struct VStaticCodebook_ { long dim; long entries; char pad[0x34 - 8]; };
struct VCodebook_ { long dim; long entries; char pad[0x2C - 8]; };
// codec_setup_info (0xE48 bytes)
struct VCodecSetup_ {
    long blocksizes[2];
    int modes;
    int maps;
    int floors;
    int residues;
    int books;
    int psys;
    VModeInfo_* mode_param[64];      // 0x20
    int map_type[64];                // 0x120
    void* map_param[64];             // 0x220
    int floor_type[64];              // 0x320
    void* floor_param[64];           // 0x420
    int residue_type[64];            // 0x520
    void* residue_param[64];         // 0x620
    VStaticCodebook_* book_param[256];   // 0x720
    VCodebook_* fullbooks;           // 0xB20
    void* psy_param[4];              // 0xB24
    char pad_e48[0xE48 - 0xB34];
};
struct VInfo_ { int version; int channels; long rate; long bitrate_upper; long bitrate_nominal; long bitrate_lower; long bitrate_window; VCodecSetup_* codec_setup; };
struct VDsp_ { long analysisp; VInfo_* vi; };
// vorbis_block (fields used here)
struct VBlock_ {
    float** pcm;
    VOggpack_ opb;         // 0x04
    long lW;
    long W;                // 0x1C
    long nW;
    int pcmend;            // 0x24
    char pad[0x40 - 0x28];
    VDsp_* vd;             // 0x40
};
// backend function tables: _floor_P, _mapping_P, _residue_P
struct VFuncFloor_ {
    void (*pack)(void*, VOggpack_*);
    void* (*unpack)(VInfo_*, VOggpack_*);
    void* (*look)(void*, void*);
    void (*free_info)(void*);
};
struct VFuncResidue_ {
    void (*pack)(void*, VOggpack_*);
    void* (*unpack)(VInfo_*, VOggpack_*);
    void* (*look)(void*, void*);
    void (*free_info)(void*);
};
struct VFuncMapping_ {
    void (*pack)(VInfo_*, void*, VOggpack_*);
    void* (*unpack)(VInfo_*, VOggpack_*);
    void (*free_info)(void*);
};
extern VFuncFloor_* lbl_8054D1C0[];     // _floor_P
extern VFuncMapping_* lbl_8054D1C8[];   // _mapping_P
extern VFuncResidue_* lbl_804561E0[];   // _residue_P

// 801FE94C floor1_look(vd, info)
extern "C" void* fn_801FE94C(void* vd, void* in) {
    int* sortpointer[65];
    VFloor1Info_* info = (VFloor1Info_*)in;
    VFloor1Look_* look = (VFloor1Look_*)fn_801E8BAC(1, sizeof(*look));
    int i, j, n = 0;

    look->vi = info;
    look->n = info->postlist[1];

    for (i = 0; i < info->partitions; i++) n += info->class_dim[info->partitionclass[i]];
    n += 2;
    look->posts = n;

    for (i = 0; i < n; i++) sortpointer[i] = info->postlist + i;
    qsort(sortpointer, n, sizeof(*sortpointer), fn_801FE934);

    for (i = 0; i < n; i++) look->forward_index[i] = sortpointer[i] - info->postlist;
    for (i = 0; i < n; i++) look->reverse_index[look->forward_index[i]] = i;
    for (i = 0; i < n; i++) look->sorted_index[i] = info->postlist[look->forward_index[i]];

    switch (info->mult) {
    case 1:
        look->quant_q = 256;
        break;
    case 2:
        look->quant_q = 128;
        break;
    case 3:
        look->quant_q = 86;
        break;
    case 4:
        look->quant_q = 64;
        break;
    }

    for (i = 0; i < n - 2; i++) {
        int lo = 0;
        int hi = 1;
        int lx = 0;
        int hx = look->n;
        int currentx = info->postlist[i + 2];
        for (j = 0; j < i + 2; j++) {
            int x = info->postlist[j];
            if (x > lx && x < currentx) {
                lo = j;
                lx = x;
            }
            if (x < hx && x > currentx) {
                hi = j;
                hx = x;
            }
        }
        look->loneighbor[i] = lo;
        look->hineighbor[i] = hi;
    }
    return look;
}

// 801FF0A0 render_point .. 801FFB08 post_Y
extern "C" int fn_801FF0A0(int x0, int x1, int y0, int y1, int x) {
    y0 &= 0x7fff;
    y1 &= 0x7fff;
    {
        int dy = y1 - y0;
        int adx = x1 - x0;
        int ady = abs(dy);
        int err = ady * (x - x0);
        int off = err / adx;
        if (dy < 0) return (y0 - off);
        return (y0 + off);
    }
}

extern "C" int fn_801FF0DC(const float* x) {
    int i = *x * 7.3142857f + 1023.5f;
    if (i > 1023) return (1023);
    if (i < 0) return (0);
    return i;
}

extern "C" void fn_801FF11C(int x0, int x1, int y0, int y1, float* d) {
    int dy = y1 - y0;
    int adx = x1 - x0;
    int ady = abs(dy);
    int base = dy / adx;
    int sy = (dy < 0 ? base - 1 : base + 1);
    int x = x0;
    int y = y0;
    int err = 0;

    ady -= abs(base * adx);

    d[x] *= FLOOR1_fromdB_LOOKUP[y];
    while (++x < x1) {
        err = err + ady;
        if (err >= adx) {
            err -= adx;
            y += sy;
        } else {
            y += base;
        }
        d[x] *= FLOOR1_fromdB_LOOKUP[y];
    }
}

extern "C" void fn_801FF1D8(int x0, int x1, int y0, int y1, int* d) {
    int dy = y1 - y0;
    int adx = x1 - x0;
    int ady = abs(dy);
    int base = dy / adx;
    int sy = (dy < 0 ? base - 1 : base + 1);
    int x = x0;
    int y = y0;
    int err = 0;

    ady -= abs(base * adx);

    d[x] = y;
    while (++x < x1) {
        err = err + ady;
        if (err >= adx) {
            err -= adx;
            y += sy;
        } else {
            y += base;
        }
        d[x] = y;
    }
}

extern "C" int fn_801FF25C(const float* flr, const float* mdct, int x0, int x1, VLsfitAcc_* a, int n, VFloor1Info_* info) {
    long i;
    int quantized = fn_801FF0DC(flr + x0);

    long xa = 0, ya = 0, x2a = 0, y2a = 0, xya = 0, na = 0, xb = 0, yb = 0, x2b = 0, y2b = 0, xyb = 0, nb = 0;

    memset(a, 0, sizeof(*a));
    a->x0 = x0;
    a->x1 = x1;
    if (x1 >= n) x1 = n - 1;

    for (i = x0; i <= x1; i++) {
        int quantized = fn_801FF0DC(flr + i);
        if (quantized) {
            if (mdct[i] + info->twofitatten >= flr[i]) {
                xa += i;
                ya += quantized;
                x2a += i * i;
                y2a += quantized * quantized;
                xya += i * quantized;
                na++;
            } else {
                xb += i;
                yb += quantized;
                x2b += i * i;
                y2b += quantized * quantized;
                xyb += i * quantized;
                nb++;
            }
        }
    }

    xb += xa;
    yb += ya;
    x2b += x2a;
    y2b += y2a;
    xyb += xya;
    nb += na;

    {
        int weight = nb * info->twofitweight / (na + 1);

        a->xa = xa * weight + xb;
        a->ya = ya * weight + yb;
        a->x2a = x2a * weight + x2b;
        a->y2a = y2a * weight + y2b;
        a->xya = xya * weight + xyb;
        a->an = na * weight + nb;
    }

    return (na);
}

extern "C" void fn_801FF464(VLsfitAcc_* a, int fits, int* y0, int* y1) {
    long x = 0, y = 0, x2 = 0, y2 = 0, xy = 0, an = 0, i;
    long x0 = a[0].x0;
    long x1 = a[fits - 1].x1;

    for (i = 0; i < fits; i++) {
        x += a[i].xa;
        y += a[i].ya;
        x2 += a[i].x2a;
        y2 += a[i].y2a;
        xy += a[i].xya;
        an += a[i].an;
    }

    if (*y0 >= 0) {
        x += x0;
        y += *y0;
        x2 += x0 * x0;
        y2 += *y0 * *y0;
        xy += *y0 * x0;
        an++;
    }

    if (*y1 >= 0) {
        x += x1;
        y += *y1;
        x2 += x1 * x1;
        y2 += *y1 * *y1;
        xy += *y1 * x1;
        an++;
    }

    if (an) {
        double fx = x;
        double fy = y;
        double fx2 = x2;
        double fxy = xy;
        double denom = 1. / (an * fx2 - fx * fx);
        double a = (fy * fx2 - fxy * fx) * denom;
        double b = (an * fxy - fx * fy) * denom;
        *y0 = rint(a + b * x0);
        *y1 = rint(a + b * x1);

        if (*y0 > 1023) *y0 = 1023;
        if (*y1 > 1023) *y1 = 1023;
        if (*y0 < 0) *y0 = 0;
        if (*y1 < 0) *y1 = 0;

    } else {
        *y0 = 0;
        *y1 = 0;
    }
}

extern "C" int fn_801FF854(int x0, int x1, int y0, int y1, const float* mask, const float* mdct, VFloor1Info_* info) {
    int dy = y1 - y0;
    int adx = x1 - x0;
    int ady = abs(dy);
    int base = dy / adx;
    int sy = (dy < 0 ? base - 1 : base + 1);
    int x = x0;
    int y = y0;
    int err = 0;
    int val = fn_801FF0DC(mask + x);
    int mse = 0;
    int n = 0;

    ady -= abs(base * adx);

    mse = (y - val);
    mse *= mse;
    n++;
    if (mdct[x] + info->twofitatten >= mask[x]) {
        if (y + info->maxover < val) return (1);
        if (y - info->maxunder > val) return (1);
    }

    while (++x < x1) {
        err = err + ady;
        if (err >= adx) {
            err -= adx;
            y += sy;
        } else {
            y += base;
        }

        val = fn_801FF0DC(mask + x);
        mse += ((y - val) * (y - val));
        n++;
        if (mdct[x] + info->twofitatten >= mask[x]) {
            if (val) {
                if (y + info->maxover < val) return (1);
                if (y - info->maxunder > val) return (1);
            }
        }
    }

    if (info->maxover * info->maxover / n > info->maxerr) return (0);
    if (info->maxunder * info->maxunder / n > info->maxerr) return (0);
    if (mse / n > info->maxerr) return (1);
    return (0);
}

extern "C" int fn_801FFB08(int* A, int* B, int pos) {
    if (A[pos] < 0)
        return B[pos];
    if (B[pos] < 0)
        return A[pos];
    return (A[pos] + B[pos]) >> 1;
}

// 801FFB3C floor1_fit .. 80200B4C floor1_inverse2
extern "C" int* fn_801FFB3C(void* vb, VFloor1Look_* look, const float* logmdct, const float* logmask) {
    long i, j;
    VFloor1Info_* info = look->vi;
    long n = look->n;
    long posts = look->posts;
    long nonzero = 0;
    VLsfitAcc_ fits[64];
    int fit_valueA[65];
    int fit_valueB[65];

    int loneighbor[65];
    int hineighbor[65];
    int* output = 0;
    int memo[65];

    for (i = 0; i < posts; i++) fit_valueA[i] = -200;
    for (i = 0; i < posts; i++) fit_valueB[i] = -200;
    for (i = 0; i < posts; i++) loneighbor[i] = 0;
    for (i = 0; i < posts; i++) hineighbor[i] = 1;
    for (i = 0; i < posts; i++) memo[i] = -1;

    if (posts == 0) {
        nonzero += fn_801FF25C(logmask, logmdct, 0, n, fits, n, info);
    } else {
        for (i = 0; i < posts - 1; i++)
            nonzero += fn_801FF25C(logmask, logmdct, look->sorted_index[i], look->sorted_index[i + 1], fits + i, n, info);
    }

    if (nonzero) {
        int y0 = -200;
        int y1 = -200;
        fn_801FF464(fits, posts - 1, &y0, &y1);

        fit_valueA[0] = y0;
        fit_valueB[0] = y0;
        fit_valueB[1] = y1;
        fit_valueA[1] = y1;

        for (i = 2; i < posts; i++) {
            int sortpos = look->reverse_index[i];
            int ln = loneighbor[sortpos];
            int hn = hineighbor[sortpos];

            if (memo[ln] != hn) {
                int lsortpos = look->reverse_index[ln];
                int hsortpos = look->reverse_index[hn];
                memo[ln] = hn;

                {
                    int lx = info->postlist[ln];
                    int hx = info->postlist[hn];
                    int ly = fn_801FFB08(fit_valueA, fit_valueB, ln);
                    int hy = fn_801FFB08(fit_valueA, fit_valueB, hn);

                    if (ly == -1 || hy == -1) {
                        exit(1);
                    }

                    if (fn_801FF854(lx, hx, ly, hy, logmask, logmdct, info)) {
                        int ly0 = -200;
                        int ly1 = -200;
                        int hy0 = -200;
                        int hy1 = -200;
                        fn_801FF464(fits + lsortpos, sortpos - lsortpos, &ly0, &ly1);
                        fn_801FF464(fits + sortpos, hsortpos - sortpos, &hy0, &hy1);

                        fit_valueB[ln] = ly0;
                        if (ln == 0) fit_valueA[ln] = ly0;
                        fit_valueA[i] = ly1;
                        fit_valueB[i] = hy0;
                        fit_valueA[hn] = hy1;
                        if (hn == 1) fit_valueB[hn] = hy1;

                        if (ly1 >= 0 || hy0 >= 0) {
                            for (j = sortpos - 1; j >= 0; j--)
                                if (hineighbor[j] == hn)
                                    hineighbor[j] = i;
                                else
                                    break;
                            for (j = sortpos + 1; j < posts; j++)
                                if (loneighbor[j] == ln)
                                    loneighbor[j] = i;
                                else
                                    break;
                        }
                    } else {
                        fit_valueA[i] = -200;
                        fit_valueB[i] = -200;
                    }
                }
            }
        }

        output = (int*)fn_801FB630(vb, sizeof(*output) * posts);

        output[0] = fn_801FFB08(fit_valueA, fit_valueB, 0);
        output[1] = fn_801FFB08(fit_valueA, fit_valueB, 1);

        for (i = 2; i < posts; i++) {
            int ln = look->loneighbor[i - 2];
            int hn = look->hineighbor[i - 2];
            int x0 = info->postlist[ln];
            int x1 = info->postlist[hn];
            int y0 = output[ln];
            int y1 = output[hn];

            int predicted = fn_801FF0A0(x0, x1, y0, y1, info->postlist[i]);
            int vx = fn_801FFB08(fit_valueA, fit_valueB, i);

            if (vx >= 0 && predicted != vx) {
                output[i] = vx;
            } else {
                output[i] = predicted | 0x8000;
            }
        }
    }

    return (output);
}

extern "C" int* fn_802002A0(void* vb, VFloor1Look_* look, int* A, int* B, int del) {
    long i;
    long posts = look->posts;
    int* output = 0;

    if (A && B) {
        output = (int*)fn_801FB630(vb, sizeof(*output) * posts);

        for (i = 0; i < posts; i++) {
            output[i] = ((65536 - del) * (A[i] & 0x7fff) + del * (B[i] & 0x7fff) + 32768) >> 16;
            if (A[i] & 0x8000 && B[i] & 0x8000) output[i] |= 0x8000;
        }
    }

    return (output);
}

extern "C" int fn_80200390(void* opb, VBlock_* vb, VFloor1Look_* look, int* post, int* ilogmask) {
    long i, j;
    VFloor1Info_* info = look->vi;
    long n = look->n;
    long posts = look->posts;
    VCodecSetup_* ci = vb->vd->vi->codec_setup;
    int out[65];
    VStaticCodebook_** sbooks = ci->book_param;
    VCodebook_* books = ci->fullbooks;

    if (post) {
        for (i = 0; i < posts; i++) {
            int val = post[i] & 0x7fff;
            switch (info->mult) {
            case 1:
                val >>= 2;
                break;
            case 2:
                val >>= 3;
                break;
            case 3:
                val /= 12;
                break;
            case 4:
                val >>= 4;
                break;
            }
            post[i] = val | (post[i] & 0x8000);
        }

        out[0] = post[0];
        out[1] = post[1];

        for (i = 2; i < posts; i++) {
            int ln = look->loneighbor[i - 2];
            int hn = look->hineighbor[i - 2];
            int x0 = info->postlist[ln];
            int x1 = info->postlist[hn];
            int y0 = post[ln];
            int y1 = post[hn];

            int predicted = fn_801FF0A0(x0, x1, y0, y1, info->postlist[i]);

            if ((post[i] & 0x8000) || (predicted == post[i])) {
                post[i] = predicted | 0x8000;
                out[i] = 0;
            } else {
                int headroom = (look->quant_q - predicted < predicted ? look->quant_q - predicted : predicted);

                int val = post[i] - predicted;

                if (val < 0)
                    if (val < -headroom)
                        val = headroom - val - 1;
                    else
                        val = -1 - (val << 1);
                else if (val >= headroom)
                    val = val + headroom;
                else
                    val <<= 1;

                out[i] = val;
                post[ln] &= 0x7fff;
                post[hn] &= 0x7fff;
            }
        }

        fn_801ED248(opb, 1, 1);

        look->frames++;
        look->postbits += fn_801FE4FC(look->quant_q - 1) * 2;
        fn_801ED248(opb, out[0], fn_801FE4FC(look->quant_q - 1));
        fn_801ED248(opb, out[1], fn_801FE4FC(look->quant_q - 1));

        for (i = 0, j = 2; i < info->partitions; i++) {
            int class_ = info->partitionclass[i];
            int cdim = info->class_dim[class_];
            int csubbits = info->class_subs[class_];
            int csub = 1 << csubbits;
            int bookas[8] = {0, 0, 0, 0, 0, 0, 0, 0};
            int cval = 0;
            int cshift = 0;
            int k, l;

            if (csubbits) {
                int maxval[8];
                for (k = 0; k < csub; k++) {
                    int booknum = info->class_subbook[class_][k];
                    if (booknum < 0) {
                        maxval[k] = 1;
                    } else {
                        maxval[k] = sbooks[info->class_subbook[class_][k]]->entries;
                    }
                }
                for (k = 0; k < cdim; k++) {
                    for (l = 0; l < csub; l++) {
                        int val = out[j + k];
                        if (val < maxval[l]) {
                            bookas[k] = l;
                            break;
                        }
                    }
                    cval |= bookas[k] << cshift;
                    cshift += csubbits;
                }
                look->phrasebits += fn_801FD2D4(books + info->class_book[class_], cval, opb);
            }

            for (k = 0; k < cdim; k++) {
                int book = info->class_subbook[class_][bookas[k]];
                if (book >= 0) {
                    if (out[j + k] < (books + book)->entries)
                        look->postbits += fn_801FD2D4(books + book, out[j + k], opb);
                }
            }
            j += cdim;
        }

        {
            int hx = 0;
            int lx = 0;
            int ly = post[0] * info->mult;
            for (j = 1; j < look->posts; j++) {
                int current = look->forward_index[j];
                int hy = post[current] & 0x7fff;
                if (hy == post[current]) {
                    hy *= info->mult;
                    hx = info->postlist[current];

                    fn_801FF1D8(lx, hx, ly, hy, ilogmask);

                    lx = hx;
                    ly = hy;
                }
            }
            for (j = hx; j < vb->pcmend / 2; j++) ilogmask[j] = ly;
            lbl_8054E070++;
            return (1);
        }
    } else {
        fn_801ED248(opb, 0, 1);
        memset(ilogmask, 0, vb->pcmend / 2 * sizeof(*ilogmask));
        lbl_8054E070++;
        return (0);
    }
}

extern "C" void* fn_802008B8(VBlock_* vb, VFloor1Look_* look) {
    VFloor1Info_* info = look->vi;
    VCodecSetup_* ci = vb->vd->vi->codec_setup;

    int i, j, k;
    VCodebook_* books = ci->fullbooks;

    if (fn_801ED548(&vb->opb, 1) == 1) {
        int* fit_value = (int*)fn_801FB630(vb, (look->posts) * sizeof(*fit_value));

        fit_value[0] = fn_801ED548(&vb->opb, fn_801FE4FC(look->quant_q - 1));
        fit_value[1] = fn_801ED548(&vb->opb, fn_801FE4FC(look->quant_q - 1));

        for (i = 0, j = 2; i < info->partitions; i++) {
            int class_ = info->partitionclass[i];
            int cdim = info->class_dim[class_];
            int csubbits = info->class_subs[class_];
            int csub = 1 << csubbits;
            int cval = 0;

            if (csubbits) {
                cval = fn_801FD524(books + info->class_book[class_], &vb->opb);

                if (cval == -1) goto eop;
            }

            for (k = 0; k < cdim; k++) {
                int book = info->class_subbook[class_][cval & (csub - 1)];
                cval >>= csubbits;
                if (book >= 0) {
                    // reference: if (... == -1) goto eop; (written inverted for the branch layout)
                    if ((fit_value[j + k] = fn_801FD524(books + book, &vb->opb)) != -1)
                        continue;
                    goto eop;
                } else {
                    fit_value[j + k] = 0;
                }
            }
            j += cdim;
        }

        for (i = 2; i < look->posts; i++) {
            int predicted = fn_801FF0A0(info->postlist[look->loneighbor[i - 2]],
                                        info->postlist[look->hineighbor[i - 2]],
                                        fit_value[look->loneighbor[i - 2]],
                                        fit_value[look->hineighbor[i - 2]],
                                        info->postlist[i]);
            int hiroom = look->quant_q - predicted;
            int loroom = predicted;
            int room = (hiroom < loroom ? hiroom : loroom) << 1;
            int val = fit_value[i];

            if (val) {
                if (val >= room) {
                    if (hiroom > loroom) {
                        val = val - loroom;
                    } else {
                        val = -1 - (val - hiroom);
                    }
                } else {
                    if (val & 1) {
                        val = -((val + 1) >> 1);
                    } else {
                        val >>= 1;
                    }
                }

                fit_value[i] = val + predicted;
                fit_value[look->loneighbor[i - 2]] &= 0x7fff;
                fit_value[look->hineighbor[i - 2]] &= 0x7fff;

            } else {
                fit_value[i] = predicted | 0x8000;
            }
        }

        return (fit_value);
    }
eop:
    return (0);
}

extern "C" int fn_80200B4C(VBlock_* vb, VFloor1Look_* look, void* memo, float* out) {
    VFloor1Info_* info = look->vi;

    VCodecSetup_* ci = vb->vd->vi->codec_setup;
    int n = ci->blocksizes[vb->W] / 2;
    int j;

    if (memo) {
        int* fit_value = (int*)memo;
        int hx = 0;
        int lx = 0;
        int ly = fit_value[0] * info->mult;
        for (j = 1; j < look->posts; j++) {
            int current = look->forward_index[j];
            int hy = fit_value[current] & 0x7fff;
            if (hy == fit_value[current]) {
                hy *= info->mult;
                hx = info->postlist[current];

                fn_801FF11C(lx, hx, ly, hy, out);

                lx = hx;
                ly = hy;
            }
        }
        for (j = hx; j < n; j++) out[j] *= FLOOR1_fromdB_LOOKUP[ly];
        return (1);
    }
    memset(out, 0, sizeof(*out) * n);
    return (0);
}

// 80200DF0 _v_readstring .. 80201708 vorbis_synthesis_headerin
extern "C" void fn_80200DF0(VOggpack_* o, char* buf, int bytes) {
    while (bytes--) {
        *buf++ = fn_801ED548(o, 8);
    }
}

extern "C" void fn_80200E58(VComment_* vc) {
    memset(vc, 0, sizeof(*vc));
}

extern "C" void fn_80200E64(VComment_* vc) {
    if (vc) {
        long i;
        for (i = 0; i < vc->comments; i++)
            if (vc->user_comments[i]) fn_801E8C68(vc->user_comments[i]);
        if (vc->user_comments) fn_801E8C68(vc->user_comments);
        if (vc->comment_lengths) fn_801E8C68(vc->comment_lengths);
        if (vc->vendor) fn_801E8C68(vc->vendor);
    }
    memset(vc, 0, sizeof(*vc));
}

extern "C" int fn_80200F18(VInfo_* vi, int zo) {
    VCodecSetup_* ci = vi->codec_setup;
    return ci ? ci->blocksizes[zo] : -1;
}

extern "C" void fn_80200F38(VInfo_* vi) {
    memset(vi, 0, sizeof(*vi));
    vi->codec_setup = (VCodecSetup_*)fn_801E8BAC(1, sizeof(VCodecSetup_));
}

extern "C" void fn_80200F7C(VInfo_* vi) {
    VCodecSetup_* ci = vi->codec_setup;
    int i;

    if (ci) {
        for (i = 0; i < ci->modes; i++)
            if (ci->mode_param[i]) fn_801E8C68(ci->mode_param[i]);

        for (i = 0; i < ci->maps; i++)
            lbl_8054D1C8[ci->map_type[i]]->free_info(ci->map_param[i]);

        for (i = 0; i < ci->floors; i++)
            lbl_8054D1C0[ci->floor_type[i]]->free_info(ci->floor_param[i]);

        for (i = 0; i < ci->residues; i++)
            lbl_804561E0[ci->residue_type[i]]->free_info(ci->residue_param[i]);

        for (i = 0; i < ci->books; i++) {
            if (ci->book_param[i]) {
                fn_801F4460(ci->book_param[i]);
            }
            if (ci->fullbooks)
                fn_801F44A0(ci->fullbooks + i);
        }
        if (ci->fullbooks)
            fn_801E8C68(ci->fullbooks);

        for (i = 0; i < ci->psys; i++)
            fn_801ED69C(ci->psy_param[i]);

        fn_801E8C68(ci);
    }

    memset(vi, 0, sizeof(*vi));
}

extern "C" int fn_80201148(VInfo_* vi, VOggpack_* opb) {
    VCodecSetup_* ci = vi->codec_setup;
    if (!ci) return (-129);

    vi->version = fn_801ED548(opb, 32);
    if (vi->version != 0) return (-134);

    vi->channels = fn_801ED548(opb, 8);
    vi->rate = fn_801ED548(opb, 32);

    vi->bitrate_upper = fn_801ED548(opb, 32);
    vi->bitrate_nominal = fn_801ED548(opb, 32);
    vi->bitrate_lower = fn_801ED548(opb, 32);

    ci->blocksizes[0] = 1 << fn_801ED548(opb, 4);
    ci->blocksizes[1] = 1 << fn_801ED548(opb, 4);

    if (vi->rate < 1) goto err_out;
    if (vi->channels < 1) goto err_out;
    if (ci->blocksizes[0] < 8) goto err_out;
    if (ci->blocksizes[1] < ci->blocksizes[0]) goto err_out;

    if (fn_801ED548(opb, 1) != 1) goto err_out;

    return (0);
err_out:
    fn_80200F7C(vi);
    return (-133);
}

extern "C" int fn_80201294(VComment_* vc, VOggpack_* opb) {
    int i;
    int vendorlen = fn_801ED548(opb, 32);
    if (vendorlen < 0) goto err_out;
    vc->vendor = (char*)fn_801E8BAC(vendorlen + 1, 1);
    fn_80200DF0(opb, vc->vendor, vendorlen);
    vc->comments = fn_801ED548(opb, 32);
    if (vc->comments < 0) goto err_out;
    vc->user_comments = (char**)fn_801E8BAC(vc->comments + 1, sizeof(*vc->user_comments));
    vc->comment_lengths = (int*)fn_801E8BAC(vc->comments + 1, sizeof(*vc->comment_lengths));

    for (i = 0; i < vc->comments; i++) {
        int len = fn_801ED548(opb, 32);
        if (len < 0) goto err_out;
        vc->comment_lengths[i] = len;
        vc->user_comments[i] = (char*)fn_801E8BAC(len + 1, 1);
        fn_80200DF0(opb, vc->user_comments[i], len);
    }
    if (fn_801ED548(opb, 1) != 1) goto err_out;

    return (0);
err_out:
    fn_80200E64(vc);
    return (-133);
}

extern "C" int fn_802013C4(VInfo_* vi, VOggpack_* opb) {
    VCodecSetup_* ci = vi->codec_setup;
    int i;
    if (!ci) return (-129);

    ci->books = fn_801ED548(opb, 8) + 1;
    for (i = 0; i < ci->books; i++) {
        ci->book_param[i] = (VStaticCodebook_*)fn_801E8BAC(1, 0x34);
        if (fn_801FCFB8(opb, ci->book_param[i])) goto err_out;
    }

    {
        int times = fn_801ED548(opb, 6) + 1;
        for (i = 0; i < times; i++) {
            int test = fn_801ED548(opb, 16);
            if (test < 0 || test >= 1) goto err_out;
        }
    }

    ci->floors = fn_801ED548(opb, 6) + 1;
    for (i = 0; i < ci->floors; i++) {
        ci->floor_type[i] = fn_801ED548(opb, 16);
        if (ci->floor_type[i] < 0 || ci->floor_type[i] >= 2) goto err_out;
        ci->floor_param[i] = lbl_8054D1C0[ci->floor_type[i]]->unpack(vi, opb);
        if (!ci->floor_param[i]) goto err_out;
    }

    ci->residues = fn_801ED548(opb, 6) + 1;
    for (i = 0; i < ci->residues; i++) {
        ci->residue_type[i] = fn_801ED548(opb, 16);
        if (ci->residue_type[i] < 0 || ci->residue_type[i] >= 3) goto err_out;
        ci->residue_param[i] = lbl_804561E0[ci->residue_type[i]]->unpack(vi, opb);
        if (!ci->residue_param[i]) goto err_out;
    }

    ci->maps = fn_801ED548(opb, 6) + 1;
    for (i = 0; i < ci->maps; i++) {
        ci->map_type[i] = fn_801ED548(opb, 16);
        if (ci->map_type[i] != 0) goto err_out;   // = (< 0 || >= VI_MAPB), VI_MAPB == 1
        ci->map_param[i] = lbl_8054D1C8[ci->map_type[i]]->unpack(vi, opb);
        if (!ci->map_param[i]) goto err_out;
    }

    ci->modes = fn_801ED548(opb, 6) + 1;
    for (i = 0; i < ci->modes; i++) {
        ci->mode_param[i] = (VModeInfo_*)fn_801E8BAC(1, sizeof(*ci->mode_param[i]));
        ci->mode_param[i]->blockflag = fn_801ED548(opb, 1);
        ci->mode_param[i]->windowtype = fn_801ED548(opb, 16);
        ci->mode_param[i]->transformtype = fn_801ED548(opb, 16);
        ci->mode_param[i]->mapping = fn_801ED548(opb, 8);

        if (ci->mode_param[i]->windowtype >= 1) goto err_out;
        if (ci->mode_param[i]->transformtype >= 1) goto err_out;
        if (ci->mode_param[i]->mapping >= ci->maps) goto err_out;
    }

    if (fn_801ED548(opb, 1) != 1) goto err_out;

    return (0);
err_out:
    fn_80200F7C(vi);
    return (-133);
}

extern "C" int fn_80201708(VInfo_* vi, VComment_* vc, VOggPacket_* op) {
    VOggpack_ opb;

    if (op) {
        fn_801ED3F8(&opb, op->packet, op->bytes);

        {
            char buffer[6];
            int packtype = fn_801ED548(&opb, 8);
            memset(buffer, 0, 6);
            fn_80200DF0(&opb, buffer, 6);
            if (memcmp(buffer, "vorbis", 6)) {
                return (-132);
            }
            switch (packtype) {
            case 0x01:
                if (!op->b_o_s) {
                    return (-133);
                }
                if (vi->rate != 0) {
                    return (-133);
                }

                return (fn_80201148(vi, &opb));

            case 0x03:
                if (vi->rate == 0) {
                    return (-133);
                }

                return (fn_80201294(vc, &opb));

            case 0x05:
                if (vi->rate == 0 || vc->vendor == 0) {
                    return (-133);
                }

                return (fn_802013C4(vi, &opb));

            default:
                return (-133);
                break;
            }
        }
    }
    return (-133);
}
