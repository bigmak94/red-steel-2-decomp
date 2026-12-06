// LyN render TU, 0x801F5804-0x801F9934 (packet D0166).
// Vorbis decoder support: libvorbis smallft.c (FFTPACK real transforms: radf4 = fn_801F5804, radfg =
// fn_801F5D78, drftf1 = fn_801F7B14, drft_init/clear/forward = fn_801F7DFC/fn_801F7E68/fn_801F7DD4) and
// vorbisfile.c (OggVorbis_File is 0x2BE bytes: os @0x74, vd @0x1DA, vb @0x242, callbacks @0x2AE).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

extern "C" void* fn_801E8BAC(unsigned long count, unsigned long size);  // _ogg_calloc
extern "C" void* fn_801E8C00(unsigned long size);                       // _ogg_malloc
extern "C" void* fn_801E8C54(void* p, unsigned long size);              // _ogg_realloc
extern "C" void fn_801E8C68(void* p);                                   // _ogg_free
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_801F50F0(long n, float* wsave, long* ifac);          // fdrffti
extern "C" void fn_801F5108(long ido, long l1, float* cc, float* ch, float* wa1);   // dradf2
extern "C" void fn_801F5D78(long ido, long ip, long l1, long idl1, float* cc, float* c1, float* c2,
                            float* ch, float* ch2, float* wa);          // dradfg

// common helpers (declared here so every block can call them)
extern "C" char* fn_801EC98C(void* oy, long size);                    // ogg_sync_buffer
extern "C" int fn_801ECA48(void* oy, long bytes);                     // ogg_sync_wrote
extern "C" long fn_801ECA70(void* oy, void* og);                      // ogg_sync_pageseek
extern "C" int fn_801EC354(void* og);                                 // ogg_page_serialno
extern "C" long long fn_801EC280(void* og);                           // ogg_page_granulepos
extern "C" int fn_801ECFEC(void* oy);                                 // ogg_sync_reset
extern "C" int fn_801ECC78(void* os, void* og);                       // ogg_stream_pagein
extern "C" int fn_801ED050(void* os, int serialno);                   // ogg_stream_reset_serialno
extern "C" int fn_801ED1E4(void* os, void* op);                       // ogg_stream_packetout
extern "C" void fn_801ED3F8(void* opb, unsigned char* buf, long bytes);
extern "C" long fn_801ED548(void* opb, long bits);                    // oggpack_read

// ---- libvorbis smallft.c ----

// FFTPACK indexing helpers (1-based, as in the Fortran source)
#define CC4(i, k, j) cc[((i) - 1) + ido * (((k) - 1) + l1 * ((j) - 1))]
#define CH4(i, j, k) ch[((i) - 1) + ido * (((j) - 1) + 4 * ((k) - 1))]

// dradf4 (FFTPACK RADF4): real forward radix-4 pass.
// NONMATCHING: 29% logic follows FFTPACK radf4 (ido == 1 checked by hand); the target is unrolled by two over k
// with pointer strides, and the ido > 2 twiddle loop is not verified numerically
extern "C" void fn_801F5804(long ido, long l1, float* cc, float* ch, float* wa1, float* wa2, float* wa3) {
    const float hsqt2 = 0.7071067811865475f;
    long i, k, ic, idp2;
    float cr2, cr3, cr4, ci2, ci3, ci4, tr1, tr2, tr3, tr4, ti1, ti2, ti3, ti4;

    for (k = 1; k <= l1; k++) {
        tr1 = CC4(1, k, 2) + CC4(1, k, 4);
        tr2 = CC4(1, k, 1) + CC4(1, k, 3);
        CH4(1, 1, k) = tr1 + tr2;
        CH4(ido, 4, k) = tr2 - tr1;
        CH4(ido, 2, k) = CC4(1, k, 1) - CC4(1, k, 3);
        CH4(1, 3, k) = CC4(1, k, 4) - CC4(1, k, 2);
    }
    if (ido - 2 < 0) return;
    if (ido != 2) {
        idp2 = ido + 2;
        for (k = 1; k <= l1; k++) {
            for (i = 3; i <= ido; i += 2) {
                ic = idp2 - i;
                cr2 = wa1[i - 3] * CC4(i - 1, k, 2) + wa1[i - 2] * CC4(i, k, 2);
                ci2 = wa1[i - 3] * CC4(i, k, 2) - wa1[i - 2] * CC4(i - 1, k, 2);
                cr3 = wa2[i - 3] * CC4(i - 1, k, 3) + wa2[i - 2] * CC4(i, k, 3);
                ci3 = wa2[i - 3] * CC4(i, k, 3) - wa2[i - 2] * CC4(i - 1, k, 3);
                cr4 = wa3[i - 3] * CC4(i - 1, k, 4) + wa3[i - 2] * CC4(i, k, 4);
                ci4 = wa3[i - 3] * CC4(i, k, 4) - wa3[i - 2] * CC4(i - 1, k, 4);
                tr1 = cr2 + cr4;
                tr4 = cr4 - cr2;
                ti1 = ci2 + ci4;
                ti4 = ci2 - ci4;
                ti2 = CC4(i, k, 1) + ci3;
                ti3 = CC4(i, k, 1) - ci3;
                tr2 = CC4(i - 1, k, 1) + cr3;
                tr3 = CC4(i - 1, k, 1) - cr3;
                CH4(i - 1, 1, k) = tr1 + tr2;
                CH4(ic - 1, 4, k) = tr2 - tr1;
                CH4(i, 1, k) = ti1 + ti2;
                CH4(ic, 4, k) = ti1 - ti2;
                CH4(i - 1, 3, k) = ti4 + tr3;
                CH4(ic - 1, 2, k) = tr3 - ti4;
                CH4(i, 3, k) = tr4 + ti3;
                CH4(ic, 2, k) = tr4 - ti3;
            }
        }
        if (ido % 2 == 1) return;
    }
    for (k = 1; k <= l1; k++) {
        ti1 = -hsqt2 * (CC4(ido, k, 2) + CC4(ido, k, 4));
        tr1 = hsqt2 * (CC4(ido, k, 2) - CC4(ido, k, 4));
        CH4(ido, 1, k) = tr1 + CC4(ido, k, 1);
        CH4(ido, 3, k) = CC4(ido, k, 1) - tr1;
        CH4(1, 2, k) = ti1 - CC4(ido, k, 3);
        CH4(1, 4, k) = ti1 + CC4(ido, k, 3);
    }
}

// fn_801F5D78 (dradfg, FFTPACK RADFG, 7580 bytes): not written yet (see the packet report).

// drftf1 (FFTPACK DRFTF1): forward real FFT driver; wa/ifac come from drfti (fn_801F50F0).
extern "C" void fn_801F7B14(long n, float* c, float* ch, float* wa, long* ifac) {
    long k1, l1, l2, na, nf, ip, iw, ido, idl1, ix2, ix3, kh, i;

    nf = ifac[1];
    na = 1;
    l2 = n;
    iw = n;
    for (k1 = 0; k1 < nf; k1++) {
        kh = nf - k1;
        ip = ifac[kh + 1];
        l1 = l2 / ip;
        ido = n / l2;
        idl1 = ido * l1;
        iw -= (ip - 1) * ido;
        na = 1 - na;
        if (ip == 4) {
            ix2 = iw + ido;
            ix3 = ix2 + ido;
            if (na != 0) {
                fn_801F5804(ido, l1, ch, c, wa + iw - 1, wa + ix2 - 1, wa + ix3 - 1);
            } else {
                fn_801F5804(ido, l1, c, ch, wa + iw - 1, wa + ix2 - 1, wa + ix3 - 1);
            }
        } else if (ip == 2) {
            if (na == 0) {
                fn_801F5108(ido, l1, c, ch, wa + iw - 1);
            } else {
                fn_801F5108(ido, l1, ch, c, wa + iw - 1);
            }
        } else {
            if (ido == 1) na = 1 - na;
            if (na == 0) {
                fn_801F5D78(ido, ip, l1, idl1, c, c, c, ch, ch, wa + iw - 1);
                na = 1;
            } else {
                fn_801F5D78(ido, ip, l1, idl1, ch, ch, ch, c, c, wa + iw - 1);
                na = 0;
            }
        }
        l2 = l1;
    }
    if (na == 1) return;
    for (i = 0; i < n; i++) c[i] = ch[i];
}

struct drft_lookup_ {
    long n;             // +0x00
    float* trigcache;   // +0x04 (3n floats)
    long* splitcache;   // +0x08 (32 ints)
};

// drft_forward (libvorbis): drftf1(n, data, trigcache, trigcache + n, splitcache)
extern "C" void fn_801F7DD4(drft_lookup_* l, float* data) {
    if (l->n == 1) return;
    return fn_801F7B14(l->n, data, l->trigcache, l->trigcache + l->n, l->splitcache);
}

// drft_init (libvorbis): l->n = n; trigcache = calloc(3n, 4); splitcache = calloc(32, 4); fdrffti
extern "C" void fn_801F7DFC(drft_lookup_* l, long n) {
    l->n = n;
    l->trigcache = (float*)fn_801E8BAC((n * 4) - n, 4);
    l->splitcache = (long*)fn_801E8BAC(0x20, 4);
    fn_801F50F0(n, l->trigcache, l->splitcache);
}

// drft_clear (libvorbis): free both caches, zero the lookup
extern "C" void fn_801F7E68(drft_lookup_* l) {
    if (l != 0) {
        if (l->trigcache != 0) fn_801E8C68(l->trigcache);
        if (l->splitcache != 0) fn_801E8C68(l->splitcache);
        memset(l, 0, 12);
    }
}

// ---- vorbis info / packet structs (raw offsets) ----
struct ogg_packet_ {
    unsigned char* packet;      // 0x00
    long bytes;                 // 0x04
    long b_o_s;                 // 0x08
    long e_o_s;                 // 0x0c
    long long granulepos;       // 0x10
    long long packetno;         // 0x18
};
struct codec_setup_ {
    long blocksizes[2];         // 0x00
    long modes;                 // 0x08
    long maps;                  // 0x0c
    long floors;                // 0x10
    long residues;              // 0x14
    long books;                 // 0x18
    long psys;                  // 0x1c
    void* mode_param[64];       // 0x20
    long map_type[64];          // 0x120
    void* map_param[64];        // 0x220
};
struct vorbis_info_ {
    long version;               // 0x00
    long channels;              // 0x04
    long rate;                  // 0x08
    long bitrate_upper;         // 0x0c
    long bitrate_nominal;       // 0x10
    long bitrate_lower;         // 0x14
    long bitrate_window;        // 0x18
    codec_setup_* codec_setup;  // 0x1c
};
struct vorbis_info_mode_ {
    long blockflag;             // 0x00
    long windowtype;            // 0x04
    long transformtype;         // 0x08
    long mapping;               // 0x0c
};

extern "C" void* fn_801FB630(void* vb, unsigned long bytes);           // _vorbis_block_alloc
extern "C" void fn_801FB6E0(void* vb, void* vi);
// ---- vorbis block / synthesis structs (raw offsets) ----
struct vorbis_dsp_state_ {
    long analysisp;             // 0x00
    vorbis_info_* vi;           // 0x04
    char pad08[0x5C];           // 0x08
    void* backend_state;        // 0x64
};
struct vorbis_block_ {
    float** pcm;                // 0x00
    char opb[0x14];             // 0x04 oggpack_buffer
    long lW;                    // 0x18
    long W;                     // 0x1c
    long nW;                    // 0x20
    long pcmend;                // 0x24
    long mode;                  // 0x28
    long eofflag;               // 0x2c
    long long granulepos;       // 0x30
    long long sequence;         // 0x38
    vorbis_dsp_state_* vd;      // 0x40
    char pad44[0x28];           // 0x44
};
struct private_state_ {
    char pad00[0x2c];           // 0x00
    long modebits;              // 0x2c
};
struct mapping_func_ {
    char pad00[0x10];
    long (*inverse)(void* vb, void* map_param);     // 0x10
};
extern mapping_func_* lbl_8054D1C8[];

// vorbis_synthesis(vb, op): decode an audio packet's mode and mapping into vb
// NONMATCHING: 99% (4 bytes: register allocation of the pcm allocation loop)
extern "C" long fn_801F7EC8(vorbis_block_* vb, ogg_packet_* op) {
    vorbis_info_* vi = vb->vd->vi;
    private_state_* b = (private_state_*)vb->vd->backend_state;
    codec_setup_* ci = vi->codec_setup;
    char* opb = vb->opb;
    long mode;
    long i;
    long mapping;
    fn_801FB6E0(vb, vi);
    fn_801ED3F8(opb, op->packet, op->bytes);
    if (fn_801ED548(opb, 1) != 0) return -135;
    mode = fn_801ED548(opb, b->modebits);
    if (mode == -1) return -136;
    vb->mode = mode;
    vb->W = ((vorbis_info_mode_*)ci->mode_param[mode])->blockflag;
    if (vb->W != 0) {
        vb->lW = fn_801ED548(opb, 1);
        vb->nW = fn_801ED548(opb, 1);
        if (vb->nW == -1) return -136;
    } else {
        vb->lW = 0;
        vb->nW = 0;
    }
    vb->granulepos = op->granulepos;
    vb->sequence = op->packetno;
    vb->eofflag = op->e_o_s;
    vb->pcmend = ci->blocksizes[vb->W];
    vb->pcm = (float**)fn_801FB630(vb, vi->channels * 4);
    for (i = 0; i < vi->channels; i++) {
        vb->pcm[i] = (float*)fn_801FB630(vb, vb->pcmend * 4);
    }
    mapping = ((vorbis_info_mode_*)ci->mode_param[mode])->mapping;
    return lbl_8054D1C8[ci->map_type[mapping]]->inverse(vb, ci->map_param[mapping]);
}

// 0x801F806C: the mode/window header part of vorbis_synthesis (no mapping decode)
// NONMATCHING: 98% register allocation of the saved GPRs
extern "C" long fn_801F806C(vorbis_block_* vb, ogg_packet_* op) {
    vorbis_info_* vi = vb->vd->vi;
    char* opb = vb->opb;
    private_state_* b = (private_state_*)vb->vd->backend_state;
    codec_setup_* ci = vi->codec_setup;
    long mode;
    fn_801FB6E0(vb, vi);
    fn_801ED3F8(opb, op->packet, op->bytes);
    if (fn_801ED548(opb, 1) != 0) return -135;
    mode = fn_801ED548(opb, b->modebits);
    if (mode == -1) return -136;
    vb->mode = mode;
    vb->W = ((vorbis_info_mode_*)ci->mode_param[mode])->blockflag;
    if (vb->W != 0) {
        vb->lW = fn_801ED548(opb, 1);
        vb->nW = fn_801ED548(opb, 1);
        if (vb->nW == -1) return -136;
    } else {
        vb->lW = 0;
        vb->nW = 0;
    }
    vb->granulepos = op->granulepos;
    vb->sequence = op->packetno;
    vb->eofflag = op->e_o_s;
    vb->pcmend = 0;
    vb->pcm = 0;
    return 0;
}

// vorbis_packet_blocksize(vi, op): block size of an audio packet without decoding it
extern "C" long fn_801F818C(vorbis_info_* vi, ogg_packet_* op) {
    char opb[0x14];
    codec_setup_* ci = vi->codec_setup;
    long modebits;
    long v;
    long mode;
    fn_801ED3F8(opb, op->packet, op->bytes);
    if (fn_801ED548(opb, 1) != 0) return -135;
    modebits = 0;
    v = ci->modes;
    while (v > 1) {
        modebits++;
        v >>= 1;
    }
    mode = fn_801ED548(opb, modebits);
    if (mode == -1) return -136;
    return ci->blocksizes[((vorbis_info_mode_*)ci->mode_param[mode])->blockflag];
}

// ---- libvorbis vorbisfile.c (OggVorbis_File, 0x2BE bytes) ----

#pragma pack(2)
struct OggVF_ {
    void* datasource;           // 0x00
    long seekable;              // 0x04
    long long offset;           // 0x08
    long long end;              // 0x10
    char oy[0x1C];              // 0x18 ogg_sync_state
    long links;                 // 0x34
    long long* offsets;         // 0x38
    long long* dataoffsets;     // 0x3C
    long* serialnos;            // 0x40
    long long* pcmlengths;      // 0x44
    void* vi;                   // 0x48 vorbis_info[links] (0x20 each)
    void* vc;                   // 0x4C vorbis_comment[links] (0x10 each)
    long long pcm_offset;       // 0x50
    long ready_state;           // 0x58
    long current_serialno;      // 0x5C
    long current_link;          // 0x60
    double bittrack;            // 0x64
    double samptrack;           // 0x6C
    char os[0x166];             // 0x74 ogg_stream_state
    char vd[0x68];              // 0x1DA vorbis_dsp_state
    char vb[0x6C];              // 0x242 vorbis_block
    long (*read_func)(void*, unsigned long, unsigned long, void*);   // 0x2AE
    long (*seek_func)(void*, long long, long);                       // 0x2B2
    long (*close_func)(void*);                                       // 0x2B6
    long (*tell_func)(void*);                                        // 0x2BA
};
#pragma pack()

extern "C" int lbl_8054E260;            // errno


// 0x801F8230: (long)(0.5 + x)
extern "C" long fn_801F8230(double x) { return (long)(0.5 + x); }

// _seek_helper(vf, offset): seek the datasource to offset, reset the sync state
extern "C" void fn_801F82F8(OggVF_* vf, long long offset) {
    if (vf->datasource != 0) {
        vf->seek_func(vf->datasource, offset, 0);
        vf->offset = offset;
        fn_801ECFEC(vf->oy);
    }
}

// _get_data: read one CHUNKSIZE block into the sync buffer
extern "C" long fn_801F8250(OggVF_* vf) {
    long bytes;
    lbl_8054E260 = 0;
    if (vf->datasource != 0) {
        char* buffer = fn_801EC98C(vf->oy, 0x2134);
        bytes = vf->read_func(buffer, 1, 0x2134, vf->datasource);
        if (bytes > 0) fn_801ECA48(vf->oy, bytes);
        if (bytes == 0 && lbl_8054E260 != 0) return -1;
        return bytes;
    }
    return 0;
}

// _get_next_page(vf, og, boundary): find the next page at or after vf->offset (before boundary if > 0)
extern "C" long long fn_801F8368(OggVF_* vf, void* og, long long boundary) {
    if (boundary > 0) boundary += vf->offset;
    for (;;) {
        long more;
        if (boundary > 0 && vf->offset >= boundary) return -1;
        more = fn_801ECA70(vf->oy, og);
        if (more < 0) {
            vf->offset -= more;
        } else if (more == 0) {
            long ret;
            if (boundary == 0) return -1;
            ret = fn_801F8250(vf);
            if (ret == 0) return -2;
            if (ret < 0) return -128;
        } else {
            long long ret = vf->offset;
            vf->offset += more;
            return ret;
        }
    }
}

// _get_prev_page(vf, og): scan backwards in CHUNKSIZE steps for the last page before vf->offset
extern "C" long long fn_801F84C4(OggVF_* vf, void* og) {
    long long begin = vf->offset;
    long long end = begin;
    long long offset = -1;
    while (offset == -1) {
        begin -= 0x2134;
        if (begin < 0) begin = 0;
        fn_801F82F8(vf, begin);
        while (vf->offset < end) {
            long long ret = fn_801F8368(vf, og, end - vf->offset);
            if (ret == -128) return -128;
            if (ret < 0) break;
            offset = ret;
        }
    }
    fn_801F82F8(vf, offset);
    if (fn_801F8368(vf, og, 0x2134) < 0) return -129;
    return offset;
}

extern "C" void fn_801FBBE8(void* vd);                              // vorbis_dsp_clear
extern "C" void fn_801FB794(void* vb);                              // vorbis_block_clear
extern "C" long fn_801FBF04(void* vd, void* vi);                    // vorbis_synthesis_init
extern "C" long fn_801FB568(void* vd, void* vb);                    // vorbis_block_init
extern "C" void fn_801EC444(void* os);                              // ogg_stream_clear
extern "C" void fn_801EC940(void* oy);                              // ogg_sync_clear
extern "C" void fn_801EC90C(void* oy);                              // ogg_sync_init
extern "C" void fn_80200F7C(void* vi);                              // vorbis_info_clear
extern "C" void fn_80200E64(void* vc);                              // vorbis_comment_clear
extern "C" void fn_801EC3B4(void* os, long serialno);               // ogg_stream_init
extern "C" long fn_801F8950(OggVF_* vf, void* vi, void* vc, long* serialno, void* og);  // _fetch_headers
extern "C" long fn_801F8654(OggVF_* vf, long long first, long long begin, long long end, long serialno, long setp);  // _bisect_forward_serialno
extern "C" void fn_801F8B08(OggVF_* vf, long long offset);          // link table setup
extern "C" unsigned long fn_801F8F40(OggVF_* vf);                   // _open_seekable2
extern "C" unsigned long fn_801F9A78(OggVF_* vf, long a, long b);   // next stage (packet D0167 range)
struct ogg_page_ { unsigned char* header; long header_len; unsigned char* body; long body_len; };
extern "C" long fn_801F97F8(OggVF_* vf);                            // ov_clear body

// _bisect_forward_serialno (libvorbis vorbisfile.c): binary search for the end of the link run of serialno between
// begin and end. Args: vf, r5:r6 first (stored as offsets[setp]), r7:r8 begin, r9:r10 end, stack serialno, setp.
// Found link start begin is stored as offsets[setp+1] when no further link follows; otherwise recurses.
// NONMATCHING: 98% register allocation of the 64-bit bisect loop
extern "C" long fn_801F8654(OggVF_* vf, long long first, long long begin, long long end0, long serialno, long setp) {
    ogg_page_ og;
    long long end = end0;
    long long last = end0;
    long long bisect;
    long long ret;
    int pser;

    while (begin < end) {
        bisect = (end - begin < 0x2134) ? begin : (begin + end) / 2;
        fn_801F82F8(vf, bisect);
        ret = fn_801F8368(vf, &og, -1);
        if (ret == -128) return -128;
        if (ret < 0 || fn_801EC354(&og) != serialno) {
            end = bisect;
            if (ret >= 0) last = ret;
        } else {
            begin = ret + og.body_len + og.header_len;
        }
    }
    fn_801F82F8(vf, last);
    ret = fn_801F8368(vf, &og, -1);
    if (ret == -128) return -128;
    if (begin >= end0 || ret < 0) {
        long links = setp + 1;
        vf->links = links;
        vf->offsets = (long long*)fn_801E8C00((links + 1) * 8);
        vf->serialnos = (long*)fn_801E8C00(links * 4);
        vf->offsets[setp + 1] = begin;
    } else {
        pser = fn_801EC354(&og);
        long long sub = fn_801F8654(vf, last, vf->offset, end0, pser, setp + 1);
        if (sub == -128) return -128;
    }
    vf->offsets[setp] = first;
    vf->serialnos[setp] = serialno;
    return 0;
}

// _fetch_headers (libvorbis): read the first link's three header packets through vorbis_synthesis_headerin
// NONMATCHING: 99% register allocation of the packet loop
extern "C" long fn_80201708(void* vi, void* vc, void* op);         // vorbis_synthesis_headerin
extern "C" void fn_80200F38(void* vi);                              // vorbis_info_init
extern "C" void fn_80200E58(void* vc);                              // vorbis_comment_init
extern "C" long fn_801F8950(OggVF_* vf, void* vi, void* vc, long* serialno, void* og) {
    ogg_page_ sp8;
    ogg_packet_ sp18;
    void* pog = og;
    long i;
    long err;
    long ret;
    if (og == 0) {
        long long llret = fn_801F8368(vf, &sp8, 0x2134);
        if (llret == -128) return -128;
        if (llret < 0) return -132;
        pog = &sp8;
    }
    fn_801ED050(vf->os, fn_801EC354(pog));
    if (serialno != 0) *serialno = *(long*)(vf->os + 0x14e);
    vf->ready_state = 3;
    fn_80200F38(vi);
    fn_80200E58(vc);
    i = 0;
    while (i < 3) {
        fn_801ECC78(vf->os, pog);
        while (i < 3) {
            ret = fn_801ED1E4(vf->os, &sp18);
            if (ret == 0) break;
            if (ret == -1) {
                err = -133;
                goto fail;
            }
            err = fn_80201708(vi, vc, &sp18);
            if (err != 0) goto fail;
            i += 1;
        }
        if (i < 3) {
            if (fn_801F8368(vf, pog, 0x2134) < 0) {
                err = -133;
                goto fail;
            }
        }
    }
    return 0;
fail:
    fn_80200F7C(vi);
    fn_80200E64(vc);
    vf->ready_state = 2;
    return err;
}

// link table setup (libvorbis vorbisfile.c prefetch of all links): grow vi/vc, allocate dataoffsets and pcmlengths
// for vf->links, then for each link seek to its start, read its headers, and derive pcmlengths[2i] (total samples,
// from the packet sizes of its last pages) and pcmlengths[2i+1] (granulepos of the last page minus the first).
// Offsets of the (links+1)th entry are seeked to after each link. Constants read from the asm: r26:r27 and r28:r29 are 0.
// NONMATCHING: 90% register allocation of the per-link loop
extern "C" void fn_801F8B08(OggVF_* vf, long long offset) {
    ogg_page_ og;
    ogg_packet_ pkt;
    long i;
    long prev;
    long p;
    long l;
    long long accum;
    long long ret;
    long long gp;

    vf->vi = fn_801E8C54(vf->vi, vf->links << 5);
    vf->vc = fn_801E8C54(vf->vc, vf->links * 0x10);
    vf->dataoffsets = (long long*)fn_801E8C00(vf->links * 8);
    vf->pcmlengths = (long long*)fn_801E8C00(vf->links * 2 * 8);

    for (i = 0; i < vf->links; i++) {
        if (i == 0) {
            vf->dataoffsets[i] = offset;
            fn_801F82F8(vf, offset);
        } else {
            fn_801F82F8(vf, vf->offsets[i]);
            if (fn_801F8950(vf, (char*)vf->vi + i * 0x20, (char*)vf->vc + i * 0x10, 0, 0) < 0) {
                vf->dataoffsets[i] = -1;
            } else {
                vf->dataoffsets[i] = vf->offset;
            }
        }
        if (vf->dataoffsets[i] != -1) {
            accum = 0;
            prev = -1;
            fn_801ED050(vf->os, vf->serialnos[i]);
            for (;;) {
                ret = fn_801F8368(vf, &og, -1);
                if (ret < 0 || fn_801EC354(&og) != vf->serialnos[i]) break;
                fn_801ECC78(vf->os, &og);
                while ((p = fn_801ED1E4(vf->os, &pkt)) != 0) {
                    if (p > 0) {
                        l = fn_801F818C((vorbis_info_*)((char*)vf->vi + i * 0x20), &pkt);
                        if (prev != -1) {
                            long t = (prev + l) >> 2;
                            accum += t;
                        }
                        prev = l;
                    }
                }
                gp = fn_801EC280(&og);
                if (gp == -1) continue;
                accum = fn_801EC280(&og) - accum;
                break;
            }
            if (accum < 0) accum = 0;
            vf->pcmlengths[i * 2] = accum;
        }
        fn_801F82F8(vf, vf->offsets[i + 1]);
        for (;;) {
            ret = fn_801F84C4(vf, &og);
            if (ret < 0) {
                fn_80200F7C((char*)vf->vi + i * 0x20);
                fn_80200E64((char*)vf->vc + i * 0x10);
                break;
            }
            gp = fn_801EC280(&og);
            if (gp == -1) {
                vf->offset = ret;
                continue;
            }
            vf->pcmlengths[i * 2 + 1] = fn_801EC280(&og) - vf->pcmlengths[i * 2];
            break;
        }
    }
}

// _make_decode_ready: synthesis and block setup for the current link
extern "C" long fn_801F8E84(OggVF_* vf) {
    if (vf->ready_state > 3) return 0;
    if (vf->ready_state < 3) return -129;
    if (vf->seekable != 0) {
        if (fn_801FBF04(vf->vd, (char*)vf->vi + vf->current_link * 0x20) != 0) return -137;
    } else {
        if (fn_801FBF04(vf->vd, vf->vi) != 0) return -137;
    }
    fn_801FB568(vf->vd, vf->vb);
    vf->ready_state = 4;
    vf->bittrack = 0.0;
    vf->samptrack = 0.0;
    return 0;
}

// _open_seekable2 (libvorbis): seek to the end, find the last page, bisect the links
// NONMATCHING: 99.9% register allocation (the bisect call has no pad argument: 64-bit args start at r5)
extern "C" unsigned long fn_801F8F40(OggVF_* vf) {
    long serialno;
    long long offset;
    long long end;
    ogg_page_ og;
    serialno = vf->current_serialno;
    offset = vf->offset;
    vf->seek_func(vf->datasource, 0, 2);
    vf->offset = vf->end = vf->tell_func(vf->datasource);
    end = fn_801F84C4(vf, &og);
    if (end < 0) return (unsigned long)end;
    if (serialno != fn_801EC354(&og)) {
        if (fn_801F8654(vf, 0, 0, end + 1, serialno, 0) < 0) return (unsigned long)-128;
    } else {
        if (fn_801F8654(vf, 0, end, end + 1, serialno, 0) != 0) return (unsigned long)-128;
    }
    fn_801F8B08(vf, offset);
    return fn_801F9A78(vf, 0, 0);
}

// 0x801F909C: vorbis_dsp_clear(vd); vorbis_block_clear(vb); ready_state = 2
extern "C" void fn_801F909C(OggVF_* vf) {
    fn_801FBBE8(vf->vd);
    fn_801FB794(vf->vb);
    vf->ready_state = 2;
}

// _fetch_and_process_packet (libvorbis vorbisfile.c): state machine over ready_state. INITSET: take a packet from the
// stream, synthesize it, and update samptrack/bittrack and pcm_offset from its granulepos; otherwise read the next
// page (bittrack += header bits), switch streams, or set up the next link (fn_801F8950 / fn_801F8E84).
// NONMATCHING: 86% register allocation; the target unrolls the pcm sum loop by 8 (CodeWarrior), ours does not
extern "C" long fn_801FCF00(void* vd, void* pcm);
extern "C" void fn_801FBF50(void* vd, void* vb);
extern "C" long fn_801F90DC(OggVF_* vf, ogg_packet_* op_in, long readp, long spanp) {
    ogg_page_ og;
    ogg_packet_ pkt;
    ogg_packet_* op;
    long r;
    long before;
    long after;
    long long gp;
    long link;
    long i;
    long ret;

    for (;;) {
        if (vf->ready_state == 4) {
            for (;;) {
                op = (op_in != 0) ? op_in : &pkt;
                r = fn_801ED1E4(vf->os, op);
                op_in = 0;
                if (r == -1) return -3;
                if (r <= 0) break;
                gp = op->granulepos;
                if (fn_801F7EC8((vorbis_block_*)vf->vb, op) != 0) continue;
                before = fn_801FCF00(vf->vd, 0);
                if (before != 0) return -129;
                fn_801FBF50(vf->vd, vf->vb);
                after = fn_801FCF00(vf->vd, 0);
                vf->samptrack += (double)(after - before);
                vf->bittrack += (double)(op->bytes * 8);
                if (gp != -1 && op->e_o_s == 0) {
                    link = vf->seekable ? vf->current_link : 0;
                    if (vf->seekable && link > 0) {
                        gp -= vf->pcmlengths[link * 2];
                    }
                    if (gp < 0) gp = 0;
                    gp -= fn_801FCF00(vf->vd, 0);
                    for (i = 0; i < link; i++) {
                        gp += vf->pcmlengths[i * 2 + 1];
                    }
                    vf->pcm_offset = gp;
                }
                return 1;
            }
        }

        if (vf->ready_state >= 2) {
            if (readp == 0) return 0;
            ret = fn_801F8368(vf, &og, -1);
            if (ret < 0) return -2;
            vf->bittrack += (double)(og.header_len * 8);
            if (vf->ready_state == 4 && vf->current_serialno != fn_801EC354(&og)) {
                if (spanp == 0) return -2;
                fn_801F909C(vf);
                if (vf->seekable == 0) {
                    fn_80200F7C((char*)vf->vi);
                    fn_80200E64((char*)vf->vc);
                }
            }
        }

        if (vf->ready_state != 4) {
            if (vf->ready_state < 3) {
                if (vf->seekable != 0) {
                    vf->current_serialno = fn_801EC354(&og);
                    link = 0;
                    for (i = 0; i < vf->links; i++) {
                        if (vf->current_serialno == vf->serialnos[i]) break;
                        link++;
                    }
                    if (link == vf->links) return -137;
                    vf->current_link = link;
                    fn_801ED050(vf->os, vf->current_serialno);
                    vf->ready_state = 3;
                } else {
                    ret = fn_801F8950(vf, vf->vi, vf->vc, &vf->current_serialno, &og);
                    if (ret != 0) return ret;
                    vf->current_link++;
                }
            }
            ret = fn_801F8E84(vf);
            if (ret < 0) return ret;
        }
        fn_801ECC78(vf->os, &og);
    }
}

// _ov_open1(f, vf, initial, ibytes, callbacks)
struct ov_callbacks_ {
    long (*read_func)(void*, unsigned long, unsigned long, void*);
    long (*seek_func)(void*, long long, long);
    long (*close_func)(void*);
    long (*tell_func)(void*);
};

// NONMATCHING: 99.6% register allocation of the callback pointers
extern "C" long fn_801F961C(void* f, OggVF_* vf, char* initial, long ibytes, ov_callbacks_* cb) {
    long offsettest;
    long ret;
    if (f != 0) {
        offsettest = cb->seek_func(f, 0, 1);
    } else {
        offsettest = -1;
    }
    memset(vf, 0, 0x2BE);
    {
        void* tl = (void*)cb->tell_func;
        void* cl = (void*)cb->close_func;
        void* sk = (void*)cb->seek_func;
        void* rd = (void*)cb->read_func;
        vf->datasource = f;
        vf->read_func = (long (*)(void*, unsigned long, unsigned long, void*))rd;
        vf->seek_func = (long (*)(void*, long long, long))sk;
        vf->close_func = (long (*)(void*))cl;
        vf->tell_func = (long (*)(void*))tl;
    }
    fn_801EC90C(vf->oy);
    if (initial != 0) {
        char* buffer = fn_801EC98C(vf->oy, ibytes);
        memcpy(buffer, initial, ibytes);
        fn_801ECA48(vf->oy, ibytes);
    }
    if (offsettest != -1) vf->seekable = 1;
    vf->links = 1;
    vf->vi = fn_801E8BAC(1, 0x20);
    vf->vc = fn_801E8BAC(vf->links, 0x10);
    fn_801EC3B4(vf->os, -1);
    ret = fn_801F8950(vf, vf->vi, vf->vc, &vf->current_serialno, 0);
    if (ret < 0) {
        vf->datasource = 0;
        fn_801F97F8(vf);
    } else {
        vf->ready_state = 1;
    }
    return ret;
}

// ov_test_open
extern "C" long fn_801F976C(OggVF_* vf) {
    long ret;
    if (vf->ready_state != 1) return -131;
    vf->ready_state = 2;
    if (vf->seekable != 0) {
        ret = fn_801F8F40(vf);
        if (ret != 0) {
            vf->datasource = 0;
            fn_801F97F8(vf);
        }
        return ret;
    }
    vf->ready_state = 3;
    return 0;
}

// ov_clear body
extern "C" long fn_801F97F8(OggVF_* vf) {
    if (vf != 0) {
        fn_801FB794(vf->vb);
        fn_801FBBE8(vf->vd);
        fn_801EC444(vf->os);
        if (vf->vi != 0 && vf->links != 0) {
            long i;
            for (i = 0; i < vf->links; i++) {
                fn_80200F7C((char*)vf->vi + i * 0x20);
                fn_80200E64((char*)vf->vc + i * 0x10);
            }
            fn_801E8C68(vf->vi);
            fn_801E8C68(vf->vc);
        }
        if (vf->dataoffsets != 0) fn_801E8C68(vf->dataoffsets);
        if (vf->pcmlengths != 0) fn_801E8C68(vf->pcmlengths);
        if (vf->serialnos != 0) fn_801E8C68(vf->serialnos);
        if (vf->offsets != 0) fn_801E8C68(vf->offsets);
        fn_801EC940(vf->oy);
        if (vf->datasource != 0) vf->close_func(vf->datasource);
        memset(vf, 0, 0x2BE);
    }
    return 0;
}

