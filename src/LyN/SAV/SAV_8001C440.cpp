// GDK image helpers (2x downscale and colour blends on packed 32-bit pixels), engine heap wrapper.
// Packed pixels are two 8-bit lanes per word (0xFF00FF00 / 0x00FF00FF) so the averages do not carry between lanes.

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* fn_80040290(char* heap, unsigned long size);
extern "C" void fn_80040488(char* heap, void* p);
unsigned long ABGR_u32_Interpol2ColorsLerp(unsigned long a, unsigned long b, float t);

extern char lbl_804A807C[0x480];                   // engine heap

// average of two packed words, each byte lane rounded down (a macro: the helper was not inlined)
#define GDK_AVG2(p, q) ((((((p) & 0xFF00FF00) >> 1) + (((q) & 0xFF00FF00) >> 1)) & 0xFF00FF00) |     ((((p) & 0x00FF00FF) + ((q) & 0x00FF00FF)) >> 1 & 0x00FF00FF))

// 2x horizontal downscale: each output word averages src[2i] and src[2i+1]
// NONMATCHING: 91% loop guard emitted as a duplicate beqlr
void GDK_images_CompressXo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    long n = (long)((w * h) >> 1);
    for (long i = 0; i < n; i++) {
        unsigned long p = src[0];
        unsigned long q = src[1];
        src += 2;
        unsigned long hi = ((p & 0xFF00FF00) >> 1) + ((q & 0xFF00FF00) >> 1);
        unsigned long lo = ((p & 0x00FF00FF) + (q & 0x00FF00FF)) >> 1;
        *dst = hi & 0xFF00FF00;
        *dst = *dst | (lo & 0x00FF00FF);
        dst++;
    }
}

// 2x vertical downscale: each output word averages the word and the one a row below
// NONMATCHING: 95% register allocation differs (target keeps the row counter in r30 and the stride in r10)
void GDK_images_CompressYo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    unsigned long rows = h >> 1;
    if (rows != 0) {
        while (rows--) {
            unsigned long c = w;
            unsigned long* q = src + w;
            while (c--) {
                unsigned long p = *src;
                unsigned long r = *q;
                src++;
                q++;
                unsigned long hi = ((p & 0xFF00FF00) >> 1) + ((r & 0xFF00FF00) >> 1);
                unsigned long lo = ((p & 0x00FF00FF) + (r & 0x00FF00FF)) >> 1;
                *dst = hi & 0xFF00FF00;
                *dst = *dst | (lo & 0x00FF00FF);
                dst++;
            }
            src += w;
        }
    }
}

// vertical downscale, then the RGB bytes of each output word are inverted (alpha kept)
// NONMATCHING: 95% register allocation differs (target keeps the row counter in r30 and the stride in r10)
extern "C" void fn_8001C580(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    unsigned long rows = h >> 1;
    if (rows != 0) {
        while (rows--) {
            unsigned long c = w;
            unsigned long* q = src + w;
            while (c--) {
                unsigned long p = *src;
                unsigned long r = *q;
                src++;
                q++;
                unsigned long hi = ((p & 0xFF00FF00) >> 1) + ((r & 0xFF00FF00) >> 1);
                unsigned long lo = ((p & 0x00FF00FF) + (r & 0x00FF00FF)) >> 1;
                *dst = hi & 0xFF00FF00;
                *dst = *dst | (lo & 0x00FF00FF);
                *dst = (~*dst & 0x00FFFFFF) | (*dst & 0xFF000000);
                dst++;
            }
            src += w;
        }
    }
}

// lerp each source word towards colour c with factor t
// NONMATCHING: 92% loop shape (while-count form) differs
extern "C" void fn_8001C654(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        *dst = ABGR_u32_Interpol2ColorsLerp(*src, c, t);
        src++;
        dst++;
    }
}

// lerp, keep the lerp alpha and take the RGB of the following source word
// NONMATCHING: 91% register allocation differs
extern "C" void fn_8001C6C0(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        unsigned long a = ABGR_u32_Interpol2ColorsLerp(*src, c, t);
        src++;
        *dst = (a & 0xFF000000) | (*src & 0x00FFFFFF);
        dst++;
    }
}

// lerp, keep the lerp RGB and take the alpha of the following source word
// NONMATCHING: 91% register allocation differs
extern "C" void fn_8001C73C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        unsigned long a = ABGR_u32_Interpol2ColorsLerp(*src, c, t);
        src++;
        *dst = (*src & 0xFF000000) | (a & 0x00FFFFFF);
        dst++;
    }
}

// (src + c) / 2 per byte lane
extern "C" void fn_8001C7B8(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long m = c & 0xFEFEFEFE;
    unsigned long ch = m >> 1;
    for (; count != 0; count--) {
        *dst = ((*src & 0xFEFEFEFE) >> 1) + ch;
        src++;
        dst++;
    }
}

// src - src/4 + c/4 per byte lane (masked)
extern "C" void fn_8001C7F8(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long cq = (c & 0xFCFCFCFC) >> 2;
    for (; count != 0; count--) {
        unsigned long s = *src;
        *dst = cq + (s - ((s & 0xFCFCFCFC) >> 2));
        src++;
        dst++;
    }
}

// NONMATCHING: 96% register allocation differs
extern "C" void fn_8001C83C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long cq = (c & 0xFFFFFF80) >> 1;
    for (; count != 0; count--) {
        unsigned long s = *src;
        *dst = cq + (s & 0x00FFFFFF) + ((s & 0xFFFFFF80) >> 1);
        src++;
        dst++;
    }
}

// NONMATCHING: 99% register allocation differs
extern "C" void fn_8001C87C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long cq = (c & 0xFFFFFFC0) >> 2;
    for (; count != 0; count--) {
        unsigned long s = *src;
        *dst = cq + (s - ((s & 0xFFFFFFC0) >> 2));
        src++;
        dst++;
    }
}

// NONMATCHING: 87% register allocation differs (target loads the word into r0, the count stays in r5)
extern "C" void fn_8001C8B8(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long cq = (c & 0x00FEFEFE) >> 1;
    while (count--) {
        unsigned long s = *src;
        unsigned long alpha = s & 0xFF000000;
        unsigned long half = (s & 0x00FEFEFE) >> 1;
        *dst = (cq + alpha) + half;
        src++;
        dst++;
    }
}

// NONMATCHING: 99.9% register allocation differs
extern "C" void fn_8001C900(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long cq = (c & 0x00FDFCFC) >> 2;
    for (; count != 0; count--) {
        unsigned long s = *src;
        *dst = cq + (s - ((s & 0x00FDFCFC) >> 2));
        src++;
        dst++;
    }
}

// buffer fix-up: copy row 0 to row 1, copy the last row to row h-2, then shift the first and last word of each row
// NONMATCHING: 96% register allocation differs (memcpy tail)
extern "C" void fn_8001C944(unsigned long* buf, unsigned long w, unsigned long h) {
    unsigned long stride = w << 2;
    memcpy((char*)buf + stride, buf, stride);
    memcpy((char*)buf + (h - 2) * w * 4, (char*)buf + (h - 1) * w * 4, stride);
    unsigned long* end = (unsigned long*)((char*)buf + h * stride);
    unsigned long* p = buf;
    while (p < end) {
        p[1] = p[0];
        unsigned long* q = p + w;
        q[-2] = q[-1];
        p = q;
    }
}

// nearest-neighbour resample of src (sw x sh) into dst (dw x dh); in place through a temp buffer
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80040290(char* heap, unsigned long size);
extern "C" void fn_80040488(char* heap, void* p);
// NONMATCHING: 96% register allocation in the resample loop
extern "C" void fn_8001C9E0(unsigned long* dst, unsigned long dw, unsigned long dh, unsigned long* src, unsigned long sw, unsigned long sh) {
    float fx = (float)sw / (float)dw;
    float fy = (float)sh / (float)dh;
    if (dst == src) {
        if (dw == sw && dh == sh) {
            return;
        }
        unsigned long size = dw * dh * 4;
        unsigned long* tmp = (unsigned long*)fn_80040290(lbl_804A807C, size);
        float sy = 0.0f;
        for (unsigned long y = 0; y < dh; y++) {
            float sx = 0.0f;
            for (unsigned long x = 0; x < dw; x++) {
                tmp[y * dw + x] = src[(long)sy * sw + (long)sx];
                sx += fx;
            }
            sy += fy;
        }
        memcpy(src, tmp, size);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    float sy = 0.0f;
    for (unsigned long y = 0; y < dh; y++) {
        float sx = 0.0f;
        for (unsigned long x = 0; x < dw; x++) {
            dst[y * dw + x] = src[(long)sy * sw + (long)sx];
            sx += fx;
        }
        sy += fy;
    }
}

// heap allocation from the current pool table
extern "C" void* fn_8001CBD8(void* heap, unsigned long size) {
    unsigned long* tbl = fn_802CC540(0);
    unsigned long idx = (tbl != 0) ? tbl[*(unsigned long*)((char*)heap + 0x388)] : 0;
    void* pool = *(void**)((char*)heap + idx * 0x2C + 0x3C);
    return fn_800400DC(heap, size, pool);
}

// resample src (src_w x src_h) to dst (dst_w x dst_h): separable area-weighted filter with 16-byte weight tables
struct CS_Wt {
    unsigned long start;   // first source index covered
    unsigned long w0;      // weight (1/256 units) of the first source index
    unsigned long end;     // last source index covered
    unsigned long wn;      // weight of the last source index
};

extern "C" void fn_800403C4(char* heap, void* p);

// weight table for one axis (macro: a helper function would be a separate symbol)
#define GDK_CS_BUILD_TABLE(t, n, step, last) do {     unsigned long acc_ = 0;     for (unsigned long i_ = 0; i_ < (n); i_++) {         (t)[i_].start = acc_ >> 8;         unsigned long f_ = acc_ & 0xFF;         acc_ += (step);         (t)[i_].w0 = 0x100 - f_;         (t)[i_].end = acc_ >> 8;         if ((t)[i_].end == (t)[i_].start) {             (t)[i_].w0 = (t)[i_].w0 - (0x100 - (acc_ & 0xFF));         } else {             (t)[i_].wn = acc_ & 0xFF;         }     }     (t)[(n) - 1].end = (last) - 1;     (t)[(n) - 1].wn = 0xFF; } while (0)

// NONMATCHING: 83% register allocation and loop layout differ (1080 of 1024 bytes); logic follows asm
void GDK_images_ConvertSize32(void* dst_v, unsigned short dst_w, unsigned short dst_h, void* src_v, unsigned short src_w, unsigned short src_h) {
    if (dst_w == src_w && dst_h == src_h) {
        memcpy(dst_v, src_v, (unsigned long)dst_w * dst_h * 4);
        return;
    }
    CS_Wt* cols = (CS_Wt*)fn_8001CBD8(lbl_804A807C, dst_w * 0x10);
    CS_Wt* rows = (CS_Wt*)fn_8001CBD8(lbl_804A807C, dst_h * 0x10);
    long sx = ((long)src_w << 8) / (long)dst_w;
    if ((unsigned long)sx >= 0x10000) {
        unsigned long half = (unsigned long)(src_w >> 1);
        void* tmp = fn_80040290(lbl_804A807C, half * src_h * 4);
        GDK_images_CompressXo2((unsigned long*)src_v, (unsigned long*)tmp, src_w, src_h);
        GDK_images_ConvertSize32(dst_v, dst_w, dst_h, tmp, (unsigned short)half, src_h);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    long sy = ((long)src_h << 8) / (long)dst_h;
    if ((unsigned long)sy >= 0x10000) {
        unsigned long half = (unsigned long)(src_h >> 1);
        void* tmp = fn_80040290(lbl_804A807C, src_w * half * 4);
        GDK_images_CompressYo2((unsigned long*)src_v, (unsigned long*)tmp, src_w, src_h);
        GDK_images_ConvertSize32(dst_v, dst_w, dst_h, tmp, src_w, (unsigned short)half);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    GDK_CS_BUILD_TABLE(cols, dst_w, sx, src_w);
    GDK_CS_BUILD_TABLE(rows, dst_h, sy, src_h);
    unsigned long div = (unsigned long)sx * (unsigned long)sy;
    unsigned char* dst = (unsigned char*)dst_v;
    unsigned char* src = (unsigned char*)src_v;
    for (unsigned long y = 0; y < dst_h; y++) {
        CS_Wt* ry = &rows[y];
        for (unsigned long x = 0; x < dst_w; x++) {
            CS_Wt* cx = &cols[x];
            unsigned long a0 = 0, a1 = 0, a2 = 0, a3 = 0;
            for (unsigned long yk = ry->start; yk <= ry->end; yk++) {
                unsigned long wy = (yk == ry->start) ? ry->w0 : ((yk == ry->end) ? ry->wn : 0x100);
                for (unsigned long xk = cx->start; xk <= cx->end; xk++) {
                    unsigned long wx = (xk == cx->start) ? cx->w0 : ((xk == cx->end) ? cx->wn : 0x100);
                    unsigned char* p = src + (xk + yk * src_w) * 4;
                    unsigned long w = wx * wy;
                    a0 += p[0] * w;
                    a1 += p[1] * w;
                    a2 += p[2] * w;
                    a3 += p[3] * w;
                }
            }
            dst[0] = (unsigned char)(a0 / div);
            dst[1] = (unsigned char)(a1 / div);
            dst[2] = (unsigned char)(a2 / div);
            dst[3] = (unsigned char)(a3 / div);
            dst += 4;
        }
    }
    fn_800403C4(lbl_804A807C, cols);
    fn_800403C4(lbl_804A807C, rows);
}

// 32-bit pixels (ABGR bytes) to 24-bit, colour bytes in reverse order
// NONMATCHING: 95% register allocation differs
void GDK_images_Convert32To24BppInvertRB(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    unsigned long n = w * h;
    for (unsigned long i = 0; i < n; i++) {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
        src += 4;
        dst += 3;
    }
}

// 32-bit rows (read bottom to top) to 24-bit, colour bytes in reverse order
extern "C" void fn_8001D07C(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    src += (h - 1) * w * 4;
    for (unsigned long r = 0; r < h; r++) {
        for (unsigned long c = 0; c < w; c++) {
            dst[0] = src[2];
            dst[1] = src[1];
            dst[2] = src[0];
            src += 4;
            dst += 3;
        }
        src -= w * 8;
    }
}

// 32-bit rows (read bottom to top) to 24-bit, colour bytes in order
extern "C" void fn_8001D0DC(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    src += (h - 1) * w * 4;
    for (unsigned long r = 0; r < h; r++) {
        for (unsigned long c = 0; c < w; c++) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            src += 4;
            dst += 3;
        }
        src -= w * 8;
    }
}

// clamp a to [b, c] with the fsel chain (the branchy C form does not match)
float f32_Limit(register float a, register float b, register float c) {
    register float x, y, r;
    asm {
        fsubs x, a, b
        fsubs y, a, c
        fsel x, x, a, b
        frsp x, x
        fsel r, y, c, x
        frsp r, r
    }
    return r;
}

// dispatch on the low byte of mode: 0, 1, 2 select a flag bit; flag != 0 adds 0x50
extern "C" void fn_80011884(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long flags);
extern "C" void fn_8001D158(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned char mode, unsigned long flag) {
    unsigned long f = (flag != 0) ? 0x50 : 0;
    switch (mode) {
    case 0:
        fn_80011884(a, (unsigned short)b, (unsigned short)c, d, f | 1);
        break;
    case 1:
        fn_80011884(a, (unsigned short)b, (unsigned short)c, d, f | 2);
        break;
    case 2:
        fn_80011884(a, (unsigned short)b, (unsigned short)c, d, f | 4);
        break;
    }
}

extern "C" void fn_800119A4(unsigned long e, unsigned short b, unsigned short c, unsigned long a, unsigned long flags);
extern "C" void fn_8001D1B8(unsigned long a, unsigned char mode, unsigned long b, unsigned long c, unsigned long d) {
    switch (mode) {
    case 0:
        fn_800119A4(d, (unsigned short)b, (unsigned short)c, a, 1);
        break;
    case 1:
        fn_800119A4(d, (unsigned short)b, (unsigned short)c, a, 2);
        break;
    case 2:
        fn_800119A4(d, (unsigned short)b, (unsigned short)c, a, 4);
        break;
    }
}
