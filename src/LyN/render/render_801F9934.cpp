// LyN render TU, 0x801F9934-0x801FCFB8 (packet D0164): all 24 functions written.
// Ogg Vorbis decoder support (libvorbis 1.2): vorbisfile.c (fn_801F9934 .. fn_801FAC10: ov_pcm_total,
// ov_info, ov_read, host_is_big_endian), block.c (fn_801FB568 vorbis_block_init, fn_801FB630
// _vorbis_block_alloc, fn_801FB6E0 block arena reset, fn_801FB794 vorbis_block_clear), synthesis.c
// (fn_801FBE7C vorbis_synthesis_restart, fn_801FBF04 vorbis_synthesis_init, fn_801FBF50 vorbis_synthesis_blockin,
// fn_801FCF00 vorbis_synthesis_pcmout, fn_801FCF80 vorbis_synthesis_read), info.c/dsp (fn_801FB840
// _vds_shared_init, fn_801FBBE8 vorbis_dsp_clear).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

extern void* lbl_8045E1E0[];                                            // vwin window tables (_vorbis_window_get)
extern "C" void* fn_801E8BAC(unsigned long count, unsigned long size);  // _ogg_calloc
extern "C" void* fn_801E8C00(unsigned long size);                       // _ogg_malloc
extern "C" void* fn_801E8C54(void* p, unsigned long size);              // _ogg_realloc
extern "C" void fn_801E8C68(void* p);                                   // _ogg_free
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_801ED1F4(void* ob);                                  // oggpack_writeinit
extern "C" void fn_801ED3B8(void* ob);                                  // oggpack_writeclear
extern "C" void fn_801F7E68(void* l);                                   // drft_clear
extern "C" void fn_801FB500(void* p);                                   // memset(p, 0, 0x2C)

// ---- structs (raw offsets, libvorbis layouts) ----
struct vorbis_info_ {
    long version;               // 0x00
    long channels;              // 0x04
    long rate;                  // 0x08
    long bitrate_upper;         // 0x0C
    long bitrate_nominal;       // 0x10
    long bitrate_lower;         // 0x14
    long bitrate_window;        // 0x18
    void* codec_setup;          // 0x1C
};

#pragma pack(4)  // the game built libvorbis with 4-byte aligned ogg_int64_t (granulepos at 0x34)
struct vorbis_dsp_state_ {
    long analysisp;             // 0x00
    vorbis_info_* vi;           // 0x04
    float** pcm;                // 0x08
    float** pcmret;             // 0x0C
    long pcm_storage;           // 0x10
    long pcm_current;           // 0x14
    long pcm_returned;          // 0x18
    long preextrapolate;        // 0x1C
    long eofflag;               // 0x20
    long lW;                    // 0x24
    long W;                     // 0x28
    long nW;                    // 0x2C
    long centerW;               // 0x30
    long long granulepos;       // 0x34 (4-byte aligned, see pragma pack)
    long long sequence;         // 0x3C
    long long glue_bits;        // 0x44
    long long time_bits;        // 0x4C
    long long floor_bits;       // 0x54
    long long res_bits;         // 0x5C
    void* backend_state;        // 0x64
};
#pragma pack()

struct vorbis_block_ {
    float** pcm;                // 0x00
    char opb[0x14];             // 0x04 oggpack_buffer
    long lW;                    // 0x18
    long W;                     // 0x1C
    long nW;                    // 0x20
    long pcmend;                // 0x24
    long mode;                  // 0x28
    long eofflag;               // 0x2C
    long long granulepos;       // 0x30
    long long sequence;         // 0x38
    vorbis_dsp_state_* vd;      // 0x40
    void* localstore;           // 0x44
    long localtop;              // 0x48
    long localalloc;            // 0x4C
    long totaluse;              // 0x50
    void* reap;                 // 0x54
    char pad58[0x10];           // 0x58
    void* internal;             // 0x68
};

struct vorbis_block_internal_ {
    long a0;                    // 0x00
    float ampmax;               // 0x04
    long a8;                    // 0x08
    void* packetblob[15];       // 0x0C
};

struct reap_ {
    void* data;                 // 0x00
    void* next;                 // 0x04
};

struct drft_lookup_ {
    long n;                     // 0x00
    float* trigcache;           // 0x04
    long* splitcache;           // 0x08
};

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
    int current_link;           // 0x60
    char bittrack[8];           // 0x64 (double, unaligned: write via *(double*)vf->bittrack)
    char samptrack[8];          // 0x6C
    char os[0x166];             // 0x74 ogg_stream_state
    char vd[0x68];              // 0x1DA vorbis_dsp_state
    char vb[0x6C];              // 0x242 vorbis_block
    long (*read_func)(void*, unsigned long, unsigned long, void*);   // 0x2AE
    long (*seek_func)(void*, long long, long);                       // 0x2B2
    long (*close_func)(void*);                                       // 0x2B6
    long (*tell_func)(void*);                                        // 0x2BA
};

extern "C" int fn_801F8230(double x);                      // (long)(0.5 + x)
extern "C" int fn_801F90DC(OggVF_* vf, void* op, int readp, int spanp);   // _fetch_and_process_packet
extern "C" int fn_801FCF00(vorbis_dsp_state_* v, float*** pcm);
extern "C" long fn_801FCF80(vorbis_dsp_state_* v, long n);
extern "C" vorbis_info_* fn_801FAB80(OggVF_* vf, long link);
extern "C" int fn_801FABE8();
extern float lbl_8054FD80;
extern float lbl_8054F284;
struct ogg_packet_ {
    unsigned char* packet;      // 0x00
    long bytes;                 // 0x04
    long b_o_s;                 // 0x08
    long e_o_s;                 // 0x0C
    long long granulepos;       // 0x10
    long long packetno;         // 0x18
};
struct ogg_page_ { unsigned char* header; long header_len; unsigned char* body; long body_len; };
extern "C" int fn_801F9F98(OggVF_* vf, long long pos);      // _ov_pcm_seek_page
extern "C" long fn_801F8E84(OggVF_* vf);                                 // _make_decode_ready
extern "C" int fn_801ED1EC(void* os, ogg_packet_* op);                 // ogg_stream_packetout
extern "C" long fn_801ED1E4(void* os, ogg_packet_* op);                  // ogg_stream_packetout (op NULL = discard)
extern "C" long fn_801F818C(vorbis_info_* vi, ogg_packet_* op);         // vorbis_packet_blocksize
extern "C" long fn_80200F18(vorbis_info_* vi, long flag);               // vorbis_info_blocksize
extern "C" long fn_801F806C(void* vb, ogg_packet_* op);                 // vorbis_synthesis (header part)
extern "C" long fn_801FBF50(void* vd, void* vb);                        // vorbis_synthesis_blockin
extern "C" long long fn_801F8368(OggVF_* vf, ogg_page_* og, long long n);    // _get_next_page
extern "C" long fn_801EC354(ogg_page_* og);                             // ogg_page_serialno
extern "C" void fn_801ECC78(void* os, ogg_page_* og);                   // ogg_stream_pagein
extern "C" void fn_801ED050(void* os, long serialno);                   // ogg_stream_reset_serialno
extern "C" void fn_801F909C(OggVF_* vf);                                // _decode_clear
extern "C" long long fn_801F9998(OggVF_* vf, long i);
extern "C" long fn_801F961C(void* vf, long b, long c, long d, long* t);   // _fetch_next
extern "C" long fn_801F976C(long b);                                       // next link step

// vorbisfile.c: copies a 4-word record and runs fn_801F961C on it; a zero result falls through to fn_801F976C
// NONMATCHING: 99.0% by-value struct copy: target loads the 4 words in offset order (r10,r9,r8,r0), ours loads word 0 last
extern "C" long fn_801F9934(void* a, long b, long c, long d, long* s) {
    long t[4];
    long w3, w2, w1, w0;
    w0 = s[0];
    w1 = s[1];
    w2 = s[2];
    w3 = s[3];
    t[0] = w0;
    t[1] = w1;
    t[2] = w2;
    t[3] = w3;
    long r = fn_801F961C(a, b, c, d, t);
    if (r != 0) return r;
    return fn_801F976C(b);
}

// ov_pcm_total(vf, i): total PCM samples of link i, or the sum over all links when i < 0
extern "C" long long fn_801F9998(OggVF_* vf, long i) {
    if (vf->ready_state < 2) return -131;
    if (vf->seekable == 0 || i >= vf->links) return -131;
    if (i < 0) {
        unsigned long long acc = 0;
        long link = 0;
        while (link < vf->links) {
            acc += (unsigned long long)fn_801F9998(vf, link);
            link++;
        }
        return (long long)acc;
    }
    long idx = i * 2 + 1;
    return vf->pcmlengths[idx];
}

extern "C" long fn_801EC3B4(void* os, long serialno);                    // ogg_stream_init
extern "C" long fn_801ED00C(void* os);                                   // ogg_stream_reset
extern "C" long fn_801EC444(void* os);                                   // ogg_stream_clear
extern "C" long fn_801EC270(ogg_page_* og);                              // ogg_page_eos
extern "C" void fn_801F82F8(OggVF_* vf, long long pos);      // _seek_helper (page seek setup)
extern "C" long fn_801FBE7C(vorbis_dsp_state_* v);                       // vorbis_synthesis_restart
extern double lbl_8054F340;                                              // 0.0

// ov_raw_seek(vf, pos): seek to raw byte offset pos; scans a scratch stream state for the first granulepos
extern "C" long fn_801F9A78(OggVF_* vf, long long pos) {
    char work_os[0x166];
    if (vf->ready_state < 2) return -131;
    if (!vf->seekable) return -138;
    if (pos < 0 || pos > vf->end) return -131;
    vf->pcm_offset = -1;
    fn_801ED050(vf->os, vf->current_serialno);
    fn_801FBE7C((vorbis_dsp_state_*)vf->vd);
    fn_801F82F8(vf, pos);
    {
        ogg_page_ og;
        ogg_packet_ op;
        long lastblock = 0;
        long accblock = 0;
        long thisblock;
        long eosflag;
        fn_801EC3B4(work_os, vf->current_serialno);
        fn_801ED00C(work_os);
        while (1) {
            if (vf->ready_state >= 3) {
                long result = fn_801ED1E4(work_os, &op);
                if (result > 0) {
                    if (((vorbis_info_*)vf->vi)[vf->current_link].codec_setup) {
                        thisblock = fn_801F818C((vorbis_info_*)vf->vi + vf->current_link, &op);
                        if (thisblock < 0) {
                            fn_801ED1E4(vf->os, 0);
                            thisblock = 0;
                        } else {
                            if (eosflag)
                                fn_801ED1E4(vf->os, 0);
                            else if (lastblock)
                                accblock += (lastblock + thisblock) >> 2;
                        }
                        if (op.granulepos != -1) {
                            int i, link = vf->current_link;
                            long long granulepos = op.granulepos - vf->pcmlengths[link * 2];
                            if (granulepos < 0) granulepos = 0;
                            for (i = 0; i < link; i++)
                                granulepos += vf->pcmlengths[i * 2 + 1];
                            vf->pcm_offset = granulepos - accblock;
                            break;
                        }
                        lastblock = thisblock;
                        continue;
                    } else
                        fn_801ED1E4(vf->os, 0);
                }
            }
            if (!lastblock) {
                if (fn_801F8368(vf, &og, -1) < 0) {
                    vf->pcm_offset = fn_801F9998(vf, -1);
                    break;
                }
            } else {
                vf->pcm_offset = -1;
                break;
            }
            if (vf->ready_state >= 3)
                if (vf->current_serialno != fn_801EC354(&og)) {
                    fn_801F909C(vf);
                    fn_801EC444(work_os);
                }
            if (vf->ready_state < 3) {
                long link;
                vf->current_serialno = fn_801EC354(&og);
                for (link = 0; link < vf->links; link++)
                    if (vf->serialnos[link] == vf->current_serialno) break;
                if (link == vf->links) goto seek_error;
                vf->current_link = link;
                fn_801ED050(vf->os, vf->current_serialno);
                fn_801ED050(work_os, vf->current_serialno);
                vf->ready_state = 3;
            }
            fn_801ECC78(vf->os, &og);
            fn_801ECC78(work_os, &og);
            eosflag = fn_801EC270(&og);
        }
    }
    fn_801EC444(work_os);
    *(double*)vf->bittrack = 0.0;
    *(double*)vf->samptrack = 0.0;
    return 0;
seek_error:
    vf->pcm_offset = -1;
    fn_801EC444(work_os);
    fn_801F909C(vf);
    return -137;
}

extern "C" long long fn_801EC280(ogg_page_* og);                        // ogg_page_granulepos
extern "C" int fn_801EC250(ogg_page_* og);                              // ogg_page_continued
extern "C" long long fn_801F84C4(OggVF_* vf, ogg_page_* og);            // _get_prev_page

// ov_pcm_seek_page(vf, pos): bisection search (CHUNKSIZE 8500) for the page holding pcm position pos
extern "C" int fn_801F9F98(OggVF_* vf, long long pos) {
    int link = -1;
    long long result = 0;
    long long total = fn_801F9998(vf, -1);
    if (vf->ready_state < 2) return -131;
    if (!vf->seekable) return -138;
    if (pos < 0 || pos > total) return -131;
    for (link = vf->links - 1; link >= 0; link--) {
        total -= vf->pcmlengths[link * 2 + 1];
        if (pos >= total) break;
    }
    {
        long long end = vf->offsets[link + 1];
        long long begin = vf->offsets[link];
        long long begintime = vf->pcmlengths[link * 2];
        long long endtime = vf->pcmlengths[link * 2 + 1] + begintime;
        long long target = pos - total + begintime;
        long long best = begin;
        ogg_page_ og;
        while (begin < end) {
            long long bisect;
            if (end - begin < 8500) {
                bisect = begin;
            } else {
                bisect = begin + (target - begintime) * (end - begin) / (endtime - begintime) - 8500;
                if (bisect <= begin) bisect = begin + 1;
            }
            fn_801F82F8(vf, bisect);
            while (begin < end) {
                result = fn_801F8368(vf, &og, end - vf->offset);
                if (result == -128) goto seek_error;
                if (result < 0) {
                    if (bisect <= begin + 1)
                        end = begin;
                    else {
                        if (bisect == 0) goto seek_error;
                        bisect -= 8500;
                        if (bisect <= begin) bisect = begin + 1;
                        fn_801F82F8(vf, bisect);
                    }
                } else {
                    long long granulepos = fn_801EC280(&og);
                    if (granulepos == -1) continue;
                    if (granulepos < target) {
                        best = result;
                        begin = vf->offset;
                        begintime = granulepos;
                        if (target - begintime > 44100) break;
                        bisect = begin;
                    } else {
                        if (bisect <= begin + 1)
                            end = begin;
                        else {
                            if (end == vf->offset) {
                                end = result;
                                bisect -= 8500;
                                if (bisect <= begin) bisect = begin + 1;
                                fn_801F82F8(vf, bisect);
                            } else {
                                end = result;
                                endtime = granulepos;
                                break;
                            }
                        }
                    }
                }
            }
        }
        {
            ogg_page_ og;
            ogg_packet_ op;
            fn_801F82F8(vf, best);
            vf->pcm_offset = -1;
            if (fn_801F8368(vf, &og, -1) < 0) return -2;
            if (link != vf->current_link) {
                fn_801F909C(vf);
                vf->current_link = link;
                vf->current_serialno = fn_801EC354(&og);
                vf->ready_state = 3;
            } else {
                fn_801FBE7C((vorbis_dsp_state_*)vf->vd);
            }
            fn_801ED050(vf->os, vf->current_serialno);
            fn_801ECC78(vf->os, &og);
            while (1) {
                result = fn_801ED1EC(vf->os, &op);
                if (result == 0) {
                    fn_801F82F8(vf, best);
                    while (1) {
                        result = fn_801F84C4(vf, &og);
                        if (result < 0) goto seek_error;
                        if (fn_801EC280(&og) > -1 || !fn_801EC250(&og)) {
                            return fn_801F9A78(vf, result);
                        }
                        vf->offset = result;
                    }
                }
                if (result < 0) {
                    result = -136;
                    goto seek_error;
                }
                if (op.granulepos != -1) {
                    vf->pcm_offset = op.granulepos - vf->pcmlengths[vf->current_link * 2];
                    if (vf->pcm_offset < 0) vf->pcm_offset = 0;
                    vf->pcm_offset += total;
                    break;
                } else
                    result = fn_801ED1E4(vf->os, 0);
            }
        }
    }
    if (vf->pcm_offset > pos || pos > fn_801F9998(vf, -1)) {
        result = -129;
        goto seek_error;
    }
    *(double*)vf->bittrack = 0.0;
    *(double*)vf->samptrack = 0.0;
    return 0;
seek_error:
    vf->pcm_offset = -1;
    fn_801F909C(vf);
    return (int)result;
}

// ov_pcm_seek(vf, pos): seek to the page holding pos, discard leading packets, decode up to pos
extern "C" int fn_801FA780(OggVF_* vf, long long pos) {
    int thisblock, lastblock = 0;
    int ret = fn_801F9F98(vf, pos);
    if (ret < 0) return ret;
    if ((ret = fn_801F8E84(vf))) return ret;
    while (1) {
        ogg_packet_ op;
        ogg_page_ og;
        int ret = fn_801ED1EC(vf->os, &op);
        if (ret > 0) {
            thisblock = fn_801F818C((vorbis_info_*)vf->vi + vf->current_link, &op);
            if (thisblock < 0) {
                fn_801ED1E4(vf->os, 0);
                continue;
            }
            if (lastblock) vf->pcm_offset += (lastblock + thisblock) >> 2;
            if (vf->pcm_offset + ((thisblock + fn_80200F18((vorbis_info_*)vf->vi, 1)) >> 2) >= pos) break;
            fn_801ED1E4(vf->os, 0);
            fn_801F806C(vf->vb, &op);
            fn_801FBF50(vf->vd, vf->vb);
            if (op.granulepos > -1) {
                int i;
                vf->pcm_offset = op.granulepos - vf->pcmlengths[vf->current_link * 2];
                if (vf->pcm_offset < 0) vf->pcm_offset = 0;
                for (i = 0; i < vf->current_link; i++)
                    vf->pcm_offset += vf->pcmlengths[i * 2 + 1];
            }
            lastblock = thisblock;
        } else {
            if (ret < 0 && ret != -3) break;
            if (fn_801F8368(vf, &og, -1) < 0) break;
            if (vf->current_serialno != fn_801EC354(&og)) fn_801F909C(vf);
            if (vf->ready_state < 3) {
                int link;
                vf->current_serialno = fn_801EC354(&og);
                for (link = 0; link < vf->links; link++)
                    if (vf->serialnos[link] == vf->current_serialno) break;
                if (link == vf->links) return -137;
                vf->current_link = link;
                fn_801ED050(vf->os, vf->current_serialno);
                vf->ready_state = 3;
                ret = fn_801F8E84(vf);
                if (ret) return ret;
                lastblock = 0;
            }
            fn_801ECC78(vf->os, &og);
        }
    }
    *(double*)vf->bittrack = 0.0;
    *(double*)vf->samptrack = 0.0;
    while (vf->pcm_offset < pos) {
        long long target = pos - vf->pcm_offset;
        long samples = fn_801FCF00((vorbis_dsp_state_*)vf->vd, 0);
        if (samples > target) samples = target;
        fn_801FCF80((vorbis_dsp_state_*)vf->vd, samples);
        vf->pcm_offset += samples;
        if (samples < target)
            if (fn_801F90DC(vf, 0, 1, 1) <= 0)
                vf->pcm_offset = fn_801F9998(vf, -1);
    }
    return 0;
}

// ov_info(vf, link): vorbis_info of link (or the current one when link < 0)
extern "C" vorbis_info_* fn_801FAB80(OggVF_* vf, long link) {
    if (vf->seekable != 0) {
        if (link < 0) {
            if (vf->ready_state >= 3) return (vorbis_info_*)((char*)vf->vi + vf->current_link * 0x20);
            return (vorbis_info_*)vf->vi;
        }
        if (link >= vf->links) return 0;
        return (vorbis_info_*)((char*)vf->vi + link * 0x20);
    }
    return (vorbis_info_*)vf->vi;
}

// host_is_big_endian: true when the first byte of 0xFEEDFACE in memory is 0xFE
extern "C" int fn_801FABE8() {
    unsigned long pattern = 0xFEEDFACE;
    unsigned char* bytewise = (unsigned char*)&pattern;
    return bytewise[0] == 0xFE;
}

// ov_read(vf, buffer, length, bigendianp, word, sgned, bitstream): decode and convert to 8/16-bit PCM
// NONMATCHING: 99.5% register allocation only (host_endian and bytespersample swap r31/r28)
extern "C" long fn_801FAC10(OggVF_* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream) {
    int i, j;
    float** pcm;
    int host_endian;
    long bytespersample;
    long samples;
    long channels;
    host_endian = fn_801FABE8();
    if (vf->ready_state < 2) return -131;
    while (1) {
        if (vf->ready_state == 4) {
            samples = fn_801FCF00((vorbis_dsp_state_*)vf->vd, &pcm);
            if (samples) break;
        }
        {
            int ret = fn_801F90DC(vf, 0, 1, 1);
            if (ret == -2) return 0;
            if (ret <= 0) return ret;
        }
    }
    if (samples > 0) {
        channels = fn_801FAB80(vf, -1)->channels;
        bytespersample = word * channels;
        if (samples > length / bytespersample) samples = length / bytespersample;
        if (samples <= 0) return -131;
        {
            int val;
            if (word == 1) {
                int off = (sgned ? 0 : 128);
                for (j = 0; j < samples; j++)
                    for (i = 0; i < channels; i++) {
                        val = fn_801F8230(pcm[i][j] * 128.f);
                        if (val > 127) val = 127;
                        else if (val < -128) val = -128;
                        *buffer++ = val + off;
                    }
            } else {
                int off = (sgned ? 0 : 32768);
                if (host_endian == bigendianp) {
                    if (sgned) {
                        for (i = 0; i < channels; i++) {
                            float* src = pcm[i];
                            short* dest = ((short*)buffer) + i;
                            for (j = 0; j < samples; j++) {
                                val = fn_801F8230(src[j] * 32768.f);
                                if (val > 32767) val = 32767;
                                else if (val < -32768) val = -32768;
                                *dest = val;
                                dest += channels;
                            }
                        }
                    } else {
                        for (i = 0; i < channels; i++) {
                            float* src = pcm[i];
                            short* dest = ((short*)buffer) + i;
                            for (j = 0; j < samples; j++) {
                                val = fn_801F8230(src[j] * 32768.f);
                                if (val > 32767) val = 32767;
                                else if (val < -32768) val = -32768;
                                *dest = val + off;
                                dest += channels;
                            }
                        }
                    }
                } else if (bigendianp) {
                    for (j = 0; j < samples; j++)
                        for (i = 0; i < channels; i++) {
                            val = fn_801F8230(pcm[i][j] * 32768.f);
                            if (val > 32767) val = 32767;
                            else if (val < -32768) val = -32768;
                            val += off;
                            *buffer++ = (val >> 8);
                            *buffer++ = (val & 0xff);
                        }
                } else {
                    int val;
                    for (j = 0; j < samples; j++)
                        for (i = 0; i < channels; i++) {
                            val = fn_801F8230(pcm[i][j] * 32768.f);
                            if (val > 32767) val = 32767;
                            else if (val < -32768) val = -32768;
                            val += off;
                            *buffer++ = (val & 0xff);
                            *buffer++ = (val >> 8);
                        }
                }
            }
        }
        fn_801FCF80((vorbis_dsp_state_*)vf->vd, samples);
        vf->pcm_offset += samples;
        if (bitstream) *bitstream = vf->current_link;
        return samples * bytespersample;
    } else {
        return samples;
    }
}

// fn_801FB044: entry i of the 32-bit pointer table lbl_8045E1E0
extern "C" void* fn_801FB044(long i) { return lbl_8045E1E0[i]; }

// _vorbis_apply_window(d, winno, blocksizes, lW, W, nW): window the block into d (left/right overlap halves)
extern "C" void fn_801FB058(float* d, long* winno, long* blocksizes, long lW, long W, long nW) {
    lW = W ? lW : 0;
    nW = W ? nW : 0;
    {
        const float* windowLW = (const float*)lbl_8045E1E0[winno[lW]];
        const float* windowNW = (const float*)lbl_8045E1E0[winno[nW]];
        long n = blocksizes[W];
        long ln = blocksizes[lW];
        long rn = blocksizes[nW];
        long leftbegin = n / 4 - ln / 4;
        long leftend = leftbegin + ln / 2;
        long rightbegin = n / 2 + n / 4 - rn / 4;
        long rightend = rightbegin + rn / 2;
        long i, p;
        for (i = 0; i < leftbegin; i++) d[i] = 0.0f;
        for (p = 0; i < leftend; i++, p++) d[i] *= windowLW[p];
        for (i = rightbegin, p = rn / 2 - 1; i < rightend; i++, p--) d[i] *= windowNW[p];
        for (; i < n; i++) d[i] = 0.0f;
    }
}

// ---- 0x801FB500 onward: block/dsp helpers ----
// fn_801FB500: clear a 0x2C-byte record (tail call to memset)
extern "C" void fn_801FB500(void* p) { memset(p, 0, 0x2C); }

// vb->vd->backend_state->(+0x4C) is non-null and points at a non-zero word
extern "C" long fn_801FB50C(vorbis_block_* vb) {
    char* p = (char*)vb->vd->backend_state + 0x4C;
    if (p != 0 && *(long*)p != 0) return 1;
    return 0;
}

// ilog2(v): number of bits of (v - 1), 0 for v == 0
extern "C" long fn_801FB53C(unsigned long v) {
    long r = 0;
    if (v != 0) v -= 1;
    while (v != 0) {
        r++;
        v >>= 1;
    }
    return r;
}

// vorbis_block_init(vd, vb)
// NONMATCHING: 99.2% vorbis_block_init: the loop counter and the packetblob walk pointer swap registers (r29/r30)
extern "C" long fn_801FB568(vorbis_dsp_state_* vd, vorbis_block_* vb) {
    memset(vb, 0, 0x6C);
    vb->vd = vd;
    vb->localalloc = 0;
    vb->localstore = 0;
    if (vd->analysisp != 0) {
        vorbis_block_internal_* vbi = (vorbis_block_internal_*)fn_801E8BAC(1, 0x48);
        long i = 0;
        vb->internal = vbi;
        vbi->ampmax = -9999.0f;
        do {
            if (i == 7) {
                vbi->packetblob[i] = (void*)vb->opb;
            } else {
                vbi->packetblob[i] = fn_801E8BAC(1, 0x14);
            }
            fn_801ED1F4(vbi->packetblob[i]);
            i++;
        } while (i < 15);
    }
    return 0;
}

// _vorbis_block_alloc(vb, bytes): bump-allocate from the block's local store, 8-byte aligned
extern "C" void* fn_801FB630(vorbis_block_* vb, unsigned long bytes) {
    long size = (bytes + 7) & ~7;
    if (size + vb->localtop > vb->localalloc) {
        if (vb->localstore != 0) {
            reap_* r = (reap_*)fn_801E8C00(8);
            vb->totaluse += vb->localtop;
            r->next = vb->reap;
            r->data = vb->localstore;
            vb->reap = r;
        }
        vb->localalloc = size;
        vb->localstore = fn_801E8C00(size);
        vb->localtop = 0;
    }
    {
        void* ret = (char*)vb->localstore + vb->localtop;
        vb->localtop += size;
        return ret;
    }
}

// block arena reset: free the reap chain, shrink the store to the total use, clear the pointers
extern "C" void fn_801FB6E0(vorbis_block_* vb) {
    reap_* r = (reap_*)vb->reap;
    while (r != 0) {
        reap_* next = (reap_*)r->next;
        fn_801E8C68(r->data);
        memset(r, 0, 8);
        fn_801E8C68(r);
        r = next;
    }
    if (vb->totaluse != 0) {
        vb->localstore = fn_801E8C54(vb->localstore, vb->totaluse + vb->localalloc);
        vb->localalloc += vb->totaluse;
        vb->totaluse = 0;
    }
    vb->localtop = 0;
    vb->reap = 0;
}

// vorbis_block_clear(vb)
extern "C" long fn_801FB794(vorbis_block_* vb) {
    long i;
    vorbis_block_internal_* vbi = (vorbis_block_internal_*)vb->internal;
    fn_801FB6E0(vb);
    if (vb->localstore != 0) fn_801E8C68(vb->localstore);
    if (vbi != 0) {
        for (i = 0; i < 15; i++) {
            fn_801ED3B8(vbi->packetblob[i]);
            if (i != 7) fn_801E8C68(vbi->packetblob[i]);
        }
        fn_801E8C68(vbi);
    }
    memset(vb, 0, 0x6C);
    return 0;
}

// ---- libvorbis codec_setup_info (raw offsets) and the vorbis_func tables ----
struct codec_setup_ {
    long blocksizes[2];         // 0x00
    long modes;                 // 0x08
    long maps;                  // 0x0C
    long floors;                // 0x10
    long residues;              // 0x14
    long books;                 // 0x18
    long psys;                  // 0x1C
    char pad20[0x300];          // 0x20 mode_param, map_type, map_param
    long floor_type[64];        // 0x320
    void* floor_param[64];      // 0x420
    long residue_type[64];      // 0x520
    void* residue_param[64];    // 0x620
    void* book_param[64];       // 0x720
    char pad820[0x300];         // 0x820
    void* fullbooks;            // 0xB20
    void* psy_param[4];         // 0xB24
    char psy_g_param[0x10];     // 0xB34
    char pad_b44[0xE44 - 0xB44]; // 0xB44
    long halfrate_flag;         // 0xE44
};

struct vorbis_func_ {
    char pad00[0x08];
    void* (*look)(void*, void*, void*);     // 0x08
    void* (*free_info)(void*);              // 0x0C
    void (*free_look)(void*, void*);        // 0x10
};

struct private_state_ {
    void* ve;                   // 0x00 envelope
    long window[2];             // 0x04
    void** transform[2];        // 0x0C
    drft_lookup_ fft_look[2];   // 0x14
    long modebits;              // 0x2C
    void** flr;                 // 0x30
    void** residue;             // 0x34
    char* psy;                  // 0x38
    void* psy_g_look;           // 0x3C
    void* header;               // 0x40
    void* header1;              // 0x44
    void* header2;              // 0x48
    char pad4C[0x18];           // 0x4C
};
extern void* lbl_8054D1C0[];    // floor function table (vorbis_func_floor*)
extern void* lbl_804561E0[];    // residue function table (vorbis_func_residue*)
extern "C" void fn_802030C8(void* mdct, long n);            // mdct_init
extern "C" void fn_801F7DFC(drft_lookup_* l, long n);       // drft_init
extern "C" void fn_801F452C(void* book, void* static_book); // vorbis_book_init_encode
extern "C" void fn_801F4678(void* book, void* static_book); // vorbis_book_init_decode
extern "C" void fn_801F4460(void* static_book);             // vorbis_staticbook_destroy
extern "C" void fn_801EE550(void* psy, void* psy_param, void* psy_g, long n, long rate);   // _vp_psy_init
extern "C" void fn_801EED84(void* psy);                     // _vp_psy_clear
extern "C" void fn_801ED658(void* psy_g);                   // _vp_global_free
extern "C" void fn_801FDB64(void* ve);                      // _ve_envelope_clear
extern "C" void fn_80203DA8(void* mdct);                    // mdct_clear

// _vds_shared_init(vd, vi, encp): backend state, MDCT/window tables, codebooks, pcm buffers
extern "C" long fn_801FB840(vorbis_dsp_state_* v, vorbis_info_* vi, long encp) {
    codec_setup_* ci = (codec_setup_*)vi->codec_setup;
    private_state_* b;
    long hs;
    long i;
    if (ci == 0) return 1;
    hs = ci->halfrate_flag;
    memset(v, 0, 0x68);
    b = (private_state_*)fn_801E8BAC(1, 0x80);
    v->backend_state = b;
    v->vi = vi;
    b->modebits = fn_801FB53C(ci->modes);
    b->transform[0] = (void**)fn_801E8BAC(1, 4);
    b->transform[1] = (void**)fn_801E8BAC(1, 4);
    b->transform[0][0] = fn_801E8BAC(1, 0x14);
    b->transform[1][0] = fn_801E8BAC(1, 0x14);
    fn_802030C8(b->transform[0][0], ci->blocksizes[0] >> hs);
    fn_802030C8(b->transform[1][0], ci->blocksizes[1] >> hs);
    b->window[0] = fn_801FB53C(ci->blocksizes[0]) - 6;
    b->window[1] = fn_801FB53C(ci->blocksizes[1]) - 6;
    if (encp != 0) {
        fn_801F7DFC(&b->fft_look[0], ci->blocksizes[0]);
        fn_801F7DFC(&b->fft_look[1], ci->blocksizes[1]);
        if (ci->fullbooks == 0) {
            ci->fullbooks = fn_801E8BAC(ci->books, 0x2C);
            for (i = 0; i < ci->books; i++) {
                fn_801F452C((char*)ci->fullbooks + i * 0x2C, ci->book_param[i]);
            }
        }
        b->psy = (char*)fn_801E8BAC(ci->psys, 0x34);
        for (i = 0; i < ci->psys; i++) {
            long* bp = (long*)ci->psy_param[i];
            long n = ci->blocksizes[bp[0]] / 2;
            fn_801EE550(b->psy + i * 0x34, bp, ci->psy_g_param, n, vi->rate);
        }
        v->analysisp = 1;
    } else if (ci->fullbooks == 0) {
        ci->fullbooks = fn_801E8BAC(ci->books, 0x2C);
        for (i = 0; i < ci->books; i++) {
            fn_801F4678((char*)ci->fullbooks + i * 0x2C, ci->book_param[i]);
            fn_801F4460(ci->book_param[i]);
            ci->book_param[i] = 0;
        }
    }
    v->pcm_storage = ci->blocksizes[1];
    v->pcm = (float**)fn_801E8C00(vi->channels * 4);
    v->pcmret = (float**)fn_801E8C00(vi->channels * 4);
    {
        long j;
        for (j = 0; j < vi->channels; j++) {
            v->pcm[j] = (float*)fn_801E8BAC(v->pcm_storage, 4);
        }
    }
    v->lW = 0;
    v->W = 0;
    v->centerW = ci->blocksizes[1] / 2;
    v->pcm_current = v->centerW;
    b->flr = (void**)fn_801E8BAC(ci->floors, 4);
    b->residue = (void**)fn_801E8BAC(ci->residues, 4);
    for (i = 0; i < ci->floors; i++) {
        vorbis_func_* f = (vorbis_func_*)lbl_8054D1C0[ci->floor_type[i]];
        b->flr[i] = f->look(v, ci->floor_param[i], f);
    }
    for (i = 0; i < ci->residues; i++) {
        vorbis_func_* f = (vorbis_func_*)lbl_804561E0[ci->residue_type[i]];
        b->residue[i] = f->look(v, ci->residue_param[i], f);
    }
    return 0;
}


// vorbis_dsp_clear(v): free the backend state (envelope, transforms, floors, residues, psy, fft), the pcm buffers
// NONMATCHING: 99.8% vorbis_dsp_clear: the pointer/offset registers of the floor and residue free_look loops swap (r25/r26)
extern "C" void fn_801FBBE8(vorbis_dsp_state_* v) {
    int i;
    if (v != 0) {
        vorbis_info_* vi = v->vi;
        codec_setup_* ci = (codec_setup_*)(vi ? vi->codec_setup : 0);
        private_state_* b = (private_state_*)v->backend_state;
        if (b != 0) {
            if (b->ve != 0) {
                fn_801FDB64(b->ve);
                fn_801E8C68(b->ve);
            }
            if (b->transform[0] != 0) {
                fn_80203DA8(b->transform[0][0]);
                fn_801E8C68(b->transform[0][0]);
                fn_801E8C68(b->transform[0]);
            }
            if (b->transform[1] != 0) {
                fn_80203DA8(b->transform[1][0]);
                fn_801E8C68(b->transform[1][0]);
                fn_801E8C68(b->transform[1]);
            }
            if (b->flr != 0) {
                for (i = 0; i < ci->floors; i++) {
                    vorbis_func_* f = (vorbis_func_*)lbl_8054D1C0[ci->floor_type[i]];
                    f->free_look(b->flr[i], f);
                }
                fn_801E8C68(b->flr);
            }
            if (b->residue != 0) {
                for (i = 0; i < ci->residues; i++) {
                    vorbis_func_* f = (vorbis_func_*)lbl_804561E0[ci->residue_type[i]];
                    f->free_look(b->residue[i], f);
                }
                fn_801E8C68(b->residue);
            }
            if (b->psy != 0) {
                for (i = 0; i < ci->psys; i++) {
                    fn_801EED84(b->psy + i * 0x34);
                }
                fn_801E8C68(b->psy);
            }
            if (b->psy_g_look != 0) fn_801ED658(b->psy_g_look);
            fn_801FB500((char*)b + 0x4C);
            fn_801F7E68(&b->fft_look[0]);
            fn_801F7E68(&b->fft_look[1]);
        }
        if (v->pcm != 0) {
            for (i = 0; i < vi->channels; i++) {
                if (v->pcm[i] != 0) fn_801E8C68(v->pcm[i]);
            }
            fn_801E8C68(v->pcm);
            if (v->pcmret != 0) fn_801E8C68(v->pcmret);
        }
        if (b != 0) {
            if (b->header != 0) fn_801E8C68(b->header);
            if (b->header1 != 0) fn_801E8C68(b->header1);
            if (b->header2 != 0) fn_801E8C68(b->header2);
            fn_801E8C68(b);
        }
        memset(v, 0, 0x68);
    }
}

// vorbis_synthesis_restart(v): derive centerW / pcm_current from the block sizes, reset the stream counters
extern "C" long fn_801FBE7C(vorbis_dsp_state_* v) {
    char* b = (char*)v->backend_state;
    char* ci;
    vorbis_info_* vi = v->vi;
    long hs;
    long centerW;
    if (b == 0) return -1;
    if (vi == 0) return -1;
    ci = (char*)vi->codec_setup;
    if (ci == 0) return -1;
    hs = *(long*)(ci + 0xE44);
    centerW = *(long*)(ci + 4) >> (hs + 1);
    v->centerW = centerW;
    v->pcm_current = centerW >> hs;
    v->pcm_returned = -1;
    v->granulepos = -1;
    v->sequence = -1;
    v->eofflag = 0;
    *(long long*)(b + 0x78) = -1;
    return 0;
}

// vorbis_synthesis_init(vd, vi): shared init, then restart; returns 1 on failure
extern "C" long fn_801FBF04(vorbis_dsp_state_* vd, vorbis_info_* vi) {
    if (fn_801FB840(vd, vi, 0) != 0) return 1;
    fn_801FBE7C(vd);
    return 0;
}

// vorbis_synthesis_blockin(v, vb): overlap/add the decoded block into the pcm double buffer, track granulepos
extern "C" long fn_801FBF50(void* vd_, void* vb_) {
    vorbis_dsp_state_* v = (vorbis_dsp_state_*)vd_;
    vorbis_block_* vb = (vorbis_block_*)vb_;
    vorbis_info_* vi = v->vi;
    codec_setup_* ci = (codec_setup_*)vi->codec_setup;
    private_state_* b = (private_state_*)v->backend_state;
    int hs = ci->halfrate_flag;
    int i, j;

    if (!vb) return -131;
    if (v->pcm_current > v->pcm_returned && v->pcm_returned != -1) return -131;

    v->lW = v->W;
    v->W = vb->W;
    v->nW = -1;

    if (v->sequence == -1 || v->sequence + 1 != vb->sequence) {
        v->granulepos = -1;
        *(long long*)((char*)b + 0x78) = -1;
    }

    v->sequence = vb->sequence;

    if (vb->pcm) {
        int n = ci->blocksizes[v->W] >> (hs + 1);
        int n0 = ci->blocksizes[0] >> (hs + 1);
        int n1 = ci->blocksizes[1] >> (hs + 1);

        int thisCenter;
        int prevCenter;

        v->glue_bits += *(long*)((char*)vb + 0x58);
        v->time_bits += *(long*)((char*)vb + 0x5C);
        v->floor_bits += *(long*)((char*)vb + 0x60);
        v->res_bits += *(long*)((char*)vb + 0x64);

        if (v->centerW) {
            thisCenter = n1;
            prevCenter = 0;
        } else {
            thisCenter = 0;
            prevCenter = n1;
        }

        for (j = 0; j < vi->channels; j++) {
            /* the overlap/add section */
            if (v->lW) {
                if (v->W) {
                    /* large/large */
                    float* w = (float*)fn_801FB044(b->window[1] - hs);
                    float* pcm = v->pcm[j] + prevCenter;
                    float* p = vb->pcm[j];
                    for (i = 0; i < n1; i++)
                        pcm[i] = pcm[i] * w[n1 - i - 1] + p[i] * w[i];
                } else {
                    /* large/small */
                    float* w = (float*)fn_801FB044(b->window[0] - hs);
                    float* pcm = v->pcm[j] + prevCenter + n1 / 2 - n0 / 2;
                    float* p = vb->pcm[j];
                    for (i = 0; i < n0; i++)
                        pcm[i] = pcm[i] * w[n0 - i - 1] + p[i] * w[i];
                }
            } else {
                if (v->W) {
                    /* small/large */
                    float* w = (float*)fn_801FB044(b->window[0] - hs);
                    float* pcm = v->pcm[j] + prevCenter;
                    float* p = vb->pcm[j] + n1 / 2 - n0 / 2;
                    for (i = 0; i < n0; i++)
                        pcm[i] = pcm[i] * w[n0 - i - 1] + p[i] * w[i];
                    for (; i < n1 / 2 + n0 / 2; i++)
                        pcm[i] = p[i];
                } else {
                    /* small/small */
                    float* w = (float*)fn_801FB044(b->window[0] - hs);
                    float* pcm = v->pcm[j] + prevCenter;
                    float* p = vb->pcm[j];
                    for (i = 0; i < n0; i++)
                        pcm[i] = pcm[i] * w[n0 - i - 1] + p[i] * w[i];
                }
            }

            /* the copy section */
            {
                float* pcm = v->pcm[j] + thisCenter;
                float* p = vb->pcm[j] + n;
                for (i = 0; i < n; i++)
                    pcm[i] = p[i];
            }
        }

        if (v->centerW)
            v->centerW = 0;
        else
            v->centerW = n1;

        if (v->pcm_returned == -1) {
            v->pcm_returned = thisCenter;
            v->pcm_current = thisCenter;
        } else {
            v->pcm_returned = prevCenter;
            v->pcm_current = prevCenter + ((ci->blocksizes[v->lW] / 4 + ci->blocksizes[v->W] / 4) >> hs);
        }
    }

    if (*(long long*)((char*)b + 0x78) == -1) {
        *(long long*)((char*)b + 0x78) = 0;
    } else {
        *(long long*)((char*)b + 0x78) += ci->blocksizes[v->lW] / 4 + ci->blocksizes[v->W] / 4;
    }

    if (v->granulepos == -1) {
        if (vb->granulepos != -1) {
            v->granulepos = vb->granulepos;
            if (*(long long*)((char*)b + 0x78) > v->granulepos) {
                if (vb->eofflag) {
                    v->pcm_current = v->pcm_current - ((*(long long*)((char*)b + 0x78) - v->granulepos) >> hs);
                } else {
                    v->pcm_returned = v->pcm_returned + ((*(long long*)((char*)b + 0x78) - v->granulepos) >> hs);
                    if (v->pcm_returned > v->pcm_current) v->pcm_returned = v->pcm_current;
                }
            }
        }
    } else {
        v->granulepos += ci->blocksizes[v->lW] / 4 + ci->blocksizes[v->W] / 4;
        if (vb->granulepos != -1 && v->granulepos != vb->granulepos) {
            if (v->granulepos > vb->granulepos) {
                long extra = v->granulepos - vb->granulepos;
                if (extra)
                    if (vb->eofflag) {
                        v->pcm_current -= extra >> hs;
                    }
            }
            v->granulepos = vb->granulepos;
        }
    }

    if (vb->eofflag) v->eofflag = 1;
    return 0;
}

// vorbis_synthesis_pcmout(v, pcm): pointers to the not-yet-returned samples of each channel
extern "C" int fn_801FCF00(vorbis_dsp_state_* v, float*** pcm) {
    vorbis_info_* vi = v->vi;
    if (v->pcm_returned > -1 && v->pcm_returned < v->pcm_current) {
        if (pcm) {
            int i;
            for (i = 0; i < vi->channels; i++)
                v->pcmret[i] = v->pcm[i] + v->pcm_returned;
            *pcm = v->pcmret;
        }
        return v->pcm_current - v->pcm_returned;
    }
    return 0;
}

// vorbis_synthesis_read(v, n): mark n samples as returned
extern "C" long fn_801FCF80(vorbis_dsp_state_* v, long n) {
    if (n != 0 && v->pcm_returned + n > v->pcm_current) return -131;
    v->pcm_returned += n;
    return 0;
}
