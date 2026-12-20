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
void GDK_images_CompressXo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    unsigned long n = (w * h) >> 1;
    if (n != 0) {
        for (; n != 0; n--) {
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
}

// 2x vertical downscale: each output word averages the word and the one a row below
// NONMATCHING: 95.5% register allocation only: the target keeps the row counter in r30 (and the second row word in r31) and the first row word in r12; here rows sits in r10 and the row words in r30/r31
void GDK_images_CompressYo2(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    unsigned long rows = h >> 1;
    if (rows != 0) {
        while (rows--) {
            unsigned long c = w;
            unsigned long* q = src + w;
            while (c--) {
                unsigned long r;
                unsigned long p = *src;
                r = *q;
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
// NONMATCHING: 95.7% register allocation only: the target keeps the row counter in r30 (and the second row word in r31) and the first row word in r12; here rows sits in r10 and the row words in r30/r31
extern "C" void fn_8001C580(unsigned long* src, unsigned long* dst, unsigned long w, unsigned long h) {
    unsigned long rows = h >> 1;
    if (rows != 0) {
        while (rows--) {
            unsigned long c = w;
            unsigned long* q = src + w;
            while (c--) {
                unsigned long r;
                unsigned long p = *src;
                r = *q;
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
extern "C" void fn_8001C654(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        *dst++ = ABGR_u32_Interpol2ColorsLerp(*src++, c, t);
    }
}

// lerp, keep the lerp alpha and take the RGB of the following source word
extern "C" void fn_8001C6C0(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        unsigned long a = ABGR_u32_Interpol2ColorsLerp(*src++, c, t) & 0xFF000000;
        *dst++ = (*src & 0x00FFFFFF) | a;
    }
}

// lerp, keep the lerp RGB and take the alpha of the following source word
extern "C" void fn_8001C73C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c, float t) {
    while (count--) {
        unsigned long a = ABGR_u32_Interpol2ColorsLerp(*src++, c, t) & 0x00FFFFFF;
        *dst++ = (*src & 0xFF000000) | a;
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

// alpha = (src alpha + c alpha) / 2, RGB kept
extern "C" void fn_8001C83C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long m = 0xFE000000;
    unsigned long cq = (c & m) >> 1;
    for (; count != 0; count--) {
        unsigned long s = *src++;
        *dst++ = cq + (s & 0x00FFFFFF) + ((s & m) >> 1);
    }
}

// alpha = 3/4 src alpha + 1/4 c alpha, RGB kept
extern "C" void fn_8001C87C(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long m = 0xFC000000;
    unsigned long cq = (c & m) >> 2;
    for (; count != 0; count--) {
        unsigned long s = *src++;
        *dst++ = cq + (s - ((s & m) >> 2));
    }
}

// RGB = (src + c) / 2 per byte lane, alpha kept
extern "C" void fn_8001C8B8(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long m = 0x00FEFEFE;
    unsigned long cq = (c & m) >> 1;
    for (; count != 0; count--) {
        unsigned long s = *src++;
        *dst++ = cq + (s & 0xFF000000) + ((s & m) >> 1);
    }
}

// RGB = 3/4 src + 1/4 c per byte lane, alpha kept
extern "C" void fn_8001C900(unsigned long* src, unsigned long* dst, unsigned long count, unsigned long c) {
    unsigned long m = 0x00FCFCFC;
    unsigned long cq = (c & m) >> 2;
    for (; count != 0; count--) {
        unsigned long s = *src++;
        *dst++ = cq + (s - ((s & m) >> 2));
    }
}

// buffer fix-up: copy row 0 to row 1, copy the last row to row h-2, then shift the first and last word of each row
extern "C" void fn_8001C944(unsigned long* buf, unsigned long w, unsigned long h) {
    unsigned long stride = w << 2;
    memcpy(buf + w, buf, stride);
    memcpy(buf + (h - 2) * w, buf + (h - 1) * w, stride);
    unsigned long* end = buf + h * w;
    unsigned long* p = buf;
    while (p < end) {
        p[1] = p[0];
        p[w - 2] = p[w - 1];
        p += w;
    }
}

// nearest-neighbour resample of src (sw x sh) into dst (dw x dh); in place through a temp buffer
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80040290(char* heap, unsigned long size);
extern "C" void fn_80040488(char* heap, void* p);
extern "C" void fn_8001C9E0(unsigned long* dst, unsigned long dw, unsigned long dh, unsigned long* src, unsigned long sw, unsigned long sh) {
    float fx = (float)sw / (float)dw;
    float fy = (float)sh / (float)dh;
    float sx;
    float sy;
    unsigned long* tmp;
    unsigned long size;
    if (dst == src) {
        if (dw == sw && dh == sh) {
            return;
        }
        size = dw * dh * 4;
        tmp = (unsigned long*)fn_80040290(lbl_804A807C, size);
        sy = 0.0f;
        for (unsigned long y = 0; y < dh; y++, sy += fy) {
            sx = 0.0f;
            for (unsigned long x = 0; x < dw; x++) {
                tmp[y * dw + x] = src[(long)sy * sw + (long)sx];
                sx += fx;
            }
        }
        memcpy(src, tmp, size);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    sy = 0.0f;
    for (unsigned long y = 0; y < dh; y++, sy += fy) {
        sx = 0.0f;
        for (unsigned long x = 0; x < dw; x++) {
            dst[y * dw + x] = src[(long)sy * sw + (long)sx];
            sx += fx;
        }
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

//// weight table for one axis (macro: a helper function would be a separate symbol)
#define GDK_CS_BUILD_TABLE(t, n, step, acc, last) do {     CS_Wt* p_ = (t);     for (unsigned long i_ = 0; i_ < (n); i_++) {         p_->start = acc >> 8;         p_->w0 = 0x100 - (acc & 0xFF);         acc += (step);         p_->end = acc >> 8;         if (p_->end == p_->start) {             p_->w0 = p_->w0 - (0x100 - (acc & 0xFF));         } else {             p_->wn = acc & 0xFF;         }         p_++;     }     p_[-1].end = (last) - 1;     p_[-1].wn = 0xFF; } while (0)

// The accumulator must be a local array (acc[4]): the compiler keeps it in r6-r9 ahead of its own temporaries.
// Note: cols/rows are allocated before the 2x pre-shrink checks and never freed on those recursive paths (engine leak).
void GDK_images_ConvertSize32(void* dst, unsigned short dst_w, unsigned short dst_h, void* src, unsigned short src_w, unsigned short src_h) {
    unsigned long acc[4];
    unsigned long xk;
    unsigned long yk;
    CS_Wt* cx;
    unsigned long x;
    CS_Wt* ry;
    unsigned long y;
    unsigned long div;
    unsigned char* p;
    unsigned long wy;
    unsigned long w;
    unsigned long wx;
    if (dst_w == src_w && src_h == dst_h) {
        memcpy(dst, src, dst_w * dst_h * 4);
        return;
    }
    CS_Wt* cols = (CS_Wt*)fn_8001CBD8(lbl_804A807C, dst_w << 4);
    CS_Wt* rows = (CS_Wt*)fn_8001CBD8(lbl_804A807C, dst_h << 4);
    unsigned long accx = 0;
    unsigned long sx = (src_w << 8) / dst_w;
    if (sx >= 0x10000) {
        int half = src_w >> 1;
        void* tmp = fn_80040290(lbl_804A807C, half * src_h * 4);
        GDK_images_CompressXo2((unsigned long*)src, (unsigned long*)tmp, src_w, src_h);
        GDK_images_ConvertSize32(dst, dst_w, dst_h, tmp, half, src_h);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    unsigned long accy = 0;
    unsigned long sy = (src_h << 8) / dst_h;
    if (sy >= 0x10000) {
        int half = src_h >> 1;
        void* tmp = fn_80040290(lbl_804A807C, src_w * half * 4);
        GDK_images_CompressYo2((unsigned long*)src, (unsigned long*)tmp, src_w, src_h);
        GDK_images_ConvertSize32(dst, dst_w, dst_h, tmp, src_w, half);
        fn_80040488(lbl_804A807C, tmp);
        return;
    }
    GDK_CS_BUILD_TABLE(cols, dst_w, sx, accx, src_w);
    GDK_CS_BUILD_TABLE(rows, dst_h, sy, accy, src_h);
    div = sx * sy;
    ry = rows;
    for (y = 0; y < dst_h; y++, ry++) {
        cx = cols;
        for (x = 0; x < dst_w; x++, cx++) {
            acc[3] = 0; acc[2] = 0; acc[1] = 0; acc[0] = 0;
            for (yk = ry->start; yk <= ry->end; yk++) {
                if (yk == ry->start) wy = ry->w0;
                else if (yk == ry->end) wy = ry->wn;
                else wy = 0x100;
                for (xk = cx->start; xk <= cx->end; xk++) {
                    if (xk == cx->start) wx = cx->w0;
                    else if (xk == cx->end) wx = cx->wn;
                    else wx = 0x100;
                    p = (unsigned char*)src + (xk + yk * src_w) * 4;
                    w = wx * wy;
                    acc[0] += p[0] * w;
                    acc[1] += p[1] * w;
                    acc[2] += p[2] * w;
                    acc[3] += p[3] * w;
                }
            }
            ((unsigned char*)dst)[0] = acc[0] / div;
            ((unsigned char*)dst)[1] = acc[1] / div;
            ((unsigned char*)dst)[2] = acc[2] / div;
            ((unsigned char*)dst)[3] = acc[3] / div;
            dst = (unsigned char*)dst + 4;
        }
    }
    fn_800403C4(lbl_804A807C, cols);
    fn_800403C4(lbl_804A807C, rows);
}

// 32-bit pixels (ABGR bytes) to 24-bit, colour bytes in reverse order
void GDK_images_Convert32To24BppInvertRB(unsigned char* dst, unsigned char* src, unsigned long w, unsigned long h) {
    for (unsigned long n = w * h; n != 0; n--) {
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
