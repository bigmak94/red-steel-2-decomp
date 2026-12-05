// libogg (Xiph.org Ogg bitstream framing, 1.1.x framing.c), linked into the engine for Vorbis/Theora
// streams. Function names follow libogg; symbols stay fn_ until the renaming pass:
//   fn_801EC244 ogg_page_version      fn_801EC250 ogg_page_continued  fn_801EC260 ogg_page_bos
//   fn_801EC270 ogg_page_eos          fn_801EC280 ogg_page_granulepos fn_801EC354 ogg_page_serialno
//   fn_801EC384 ogg_page_pageno       fn_801EC3B4 ogg_stream_init     fn_801EC444 ogg_stream_clear
//   fn_801EC4B8 _os_body_expand       fn_801EC50C _os_lacing_expand   fn_801EC578 ogg_page_checksum_set
//   fn_801EC90C ogg_sync_init         fn_801EC940 ogg_sync_clear      fn_801EC98C ogg_sync_buffer
//   fn_801ECA48 ogg_sync_wrote        fn_801ECA70 ogg_sync_pageseek   fn_801ECC78 ogg_stream_pagein
//   fn_801ECFEC ogg_sync_reset        fn_801ED00C ogg_stream_reset    fn_801ED050 ogg_stream_reset_serialno
//   fn_801ED090 _packetout            fn_801ED1E4 ogg_stream_packetout fn_801ED1EC ogg_stream_packetpeek
// This TU was built with speed optimisation (two saved GPRs use stw pairs, loops are unrolled by 8)
// and without automatic inlining (the page accessors and ogg_sync_init are called with bl); functions are
// packed at 4-byte alignment (speed mode would align them to 16, which shifts the 32-byte loop padding).
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4
#include "LyN/lyn.h"

typedef long long ogg_int64_t;
typedef unsigned long ogg_uint32_t;

struct ogg_page { unsigned char* header; long header_len; unsigned char* body; long body_len; };
struct ogg_packet {
    unsigned char* packet;    // 0x00
    long bytes;               // 0x04
    long b_o_s;               // 0x08
    long e_o_s;               // 0x0c
    ogg_int64_t granulepos;   // 0x10
    ogg_int64_t packetno;     // 0x18
};
struct ogg_sync_state {
    unsigned char* data; int storage; int fill; int returned; int unsynced; int headerbytes; int bodybytes;
};
#pragma pack(2)
struct ogg_stream_state {
    unsigned char* body_data;   // 0x00
    long body_storage;          // 0x04
    long body_fill;             // 0x08
    long body_returned;         // 0x0c
    int* lacing_vals;           // 0x10
    ogg_int64_t* granule_vals;  // 0x14
    long lacing_storage;        // 0x18
    long lacing_fill;           // 0x1c
    long lacing_packet;         // 0x20
    long lacing_returned;       // 0x24
    unsigned char header[282];  // 0x28
    int header_fill;            // 0x142
    int e_o_s;                  // 0x146
    int b_o_s;                  // 0x14a
    long serialno;              // 0x14e
    long pageno;                // 0x152
    ogg_int64_t packetno;       // 0x156
    ogg_int64_t granulepos;     // 0x15e
};                              // 0x166
#pragma pack()

extern "C" void* fn_801E8C00(unsigned long size);              // _ogg_malloc
extern "C" void* fn_801E8C54(void* p, unsigned long size);     // _ogg_realloc
extern "C" void fn_801E8C68(void* p);                          // _ogg_free
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memmove(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" void* memchr(const void* p, int c, unsigned long n);
extern const ogg_uint32_t lbl_8042B1D0[256];   // crc_lookup (CRC-32, poly 0x04C11DB7, MSB-first)

extern "C" int fn_801EC244(ogg_page* og) { return (int)(og->header[4]); }
extern "C" int fn_801EC250(ogg_page* og) { return (int)(og->header[5] & 0x01); }
extern "C" int fn_801EC260(ogg_page* og) { return (int)(og->header[5] & 0x02); }
extern "C" int fn_801EC270(ogg_page* og) { return (int)(og->header[5] & 0x04); }

extern "C" ogg_int64_t fn_801EC280(ogg_page* og) {
    unsigned char* page = og->header;
    ogg_int64_t granulepos = page[13] & (0xff);
    granulepos = (granulepos << 8) | (page[12] & 0xff);
    granulepos = (granulepos << 8) | (page[11] & 0xff);
    granulepos = (granulepos << 8) | (page[10] & 0xff);
    granulepos = (granulepos << 8) | (page[9] & 0xff);
    granulepos = (granulepos << 8) | (page[8] & 0xff);
    granulepos = (granulepos << 8) | (page[7] & 0xff);
    granulepos = (granulepos << 8) | (page[6] & 0xff);
    return granulepos;
}

extern "C" int fn_801EC354(ogg_page* og) {
    return (og->header[14] | (og->header[15] << 8) | (og->header[16] << 16) | (og->header[17] << 24));
}

extern "C" long fn_801EC384(ogg_page* og) {
    return (og->header[18] | (og->header[19] << 8) | (og->header[20] << 16) | (og->header[21] << 24));
}

extern "C" int fn_801EC3B4(ogg_stream_state* os, int serialno) {
    if (os) {
        memset(os, 0, sizeof(*os));
        os->body_storage = 16 * 1024;
        os->body_data = (unsigned char*)fn_801E8C00(os->body_storage * sizeof(*os->body_data));
        os->lacing_storage = 1024;
        os->lacing_vals = (int*)fn_801E8C00(os->lacing_storage * sizeof(*os->lacing_vals));
        os->granule_vals = (ogg_int64_t*)fn_801E8C00(os->lacing_storage * sizeof(*os->granule_vals));
        os->serialno = serialno;
        return 0;
    }
    return -1;
}

extern "C" int fn_801EC444(ogg_stream_state* os) {
    if (os) {
        if (os->body_data) fn_801E8C68(os->body_data);
        if (os->lacing_vals) fn_801E8C68(os->lacing_vals);
        if (os->granule_vals) fn_801E8C68(os->granule_vals);
        memset(os, 0, sizeof(*os));
    }
    return 0;
}

extern "C" void fn_801EC4B8(ogg_stream_state* os, int needed) {
    if (os->body_storage <= os->body_fill + needed) {
        os->body_storage += (needed + 1024);
        os->body_data = (unsigned char*)fn_801E8C54(os->body_data, os->body_storage * sizeof(*os->body_data));
    }
}

extern "C" void fn_801EC50C(ogg_stream_state* os, int needed) {
    if (os->lacing_storage <= os->lacing_fill + needed) {
        os->lacing_storage += (needed + 32);
        os->lacing_vals = (int*)fn_801E8C54(os->lacing_vals, os->lacing_storage * sizeof(*os->lacing_vals));
        os->granule_vals = (ogg_int64_t*)fn_801E8C54(os->granule_vals, os->lacing_storage * sizeof(*os->granule_vals));
    }
}

extern "C" void fn_801EC578(ogg_page* og) {
    if (og) {
        ogg_uint32_t crc_reg = 0;
        int i;

        og->header[22] = 0;
        og->header[23] = 0;
        og->header[24] = 0;
        og->header[25] = 0;

        for (i = 0; i < og->header_len; i++)
            crc_reg = (crc_reg << 8) ^ lbl_8042B1D0[((crc_reg >> 24) & 0xff) ^ og->header[i]];
        for (i = 0; i < og->body_len; i++)
            crc_reg = (crc_reg << 8) ^ lbl_8042B1D0[((crc_reg >> 24) & 0xff) ^ og->body[i]];

        og->header[22] = (unsigned char)(crc_reg & 0xff);
        og->header[23] = (unsigned char)((crc_reg >> 8) & 0xff);
        og->header[24] = (unsigned char)((crc_reg >> 16) & 0xff);
        og->header[25] = (unsigned char)((crc_reg >> 24) & 0xff);
    }
}

extern "C" int fn_801EC90C(ogg_sync_state* oy) {
    if (oy) {
        memset(oy, 0, sizeof(*oy));
    }
    return 0;
}

extern "C" int fn_801EC940(ogg_sync_state* oy) {
    if (oy) {
        if (oy->data) fn_801E8C68(oy->data);
        fn_801EC90C(oy);
    }
    return 0;
}

extern "C" char* fn_801EC98C(ogg_sync_state* oy, long size) {
    if (oy->returned) {
        oy->fill -= oy->returned;
        if (oy->fill > 0) memmove(oy->data, oy->data + oy->returned, oy->fill);
        oy->returned = 0;
    }
    if (size > oy->storage - oy->fill) {
        long newsize = size + oy->fill + 4096;
        if (oy->data)
            oy->data = (unsigned char*)fn_801E8C54(oy->data, newsize);
        else
            oy->data = (unsigned char*)fn_801E8C00(newsize);
        oy->storage = newsize;
    }
    return (char*)oy->data + oy->fill;
}

extern "C" int fn_801ECA48(ogg_sync_state* oy, long bytes) {
    if (oy->fill + bytes > oy->storage) return -1;
    oy->fill += bytes;
    return 0;
}

extern "C" long fn_801ECA70(ogg_sync_state* oy, ogg_page* og) {
    unsigned char* page = oy->data + oy->returned;
    unsigned char* next;
    long bytes = oy->fill - oy->returned;

    if (oy->headerbytes == 0) {
        int headerbytes, i;
        if (bytes < 27) return 0;
        if (memcmp(page, "OggS", 4)) goto sync_fail;
        headerbytes = page[26] + 27;
        if (bytes < headerbytes) return 0;
        for (i = 0; i < page[26]; i++)
            oy->bodybytes += page[27 + i];
        oy->headerbytes = headerbytes;
    }

    if (oy->bodybytes + oy->headerbytes > bytes) return 0;

    {
        char chksum[4];
        ogg_page log;

        memcpy(chksum, page + 22, 4);
        memset(page + 22, 0, 4);

        log.header = page;
        log.header_len = oy->headerbytes;
        log.body = page + oy->headerbytes;
        log.body_len = oy->bodybytes;
        fn_801EC578(&log);

        if (memcmp(chksum, page + 22, 4)) {
            memcpy(page + 22, chksum, 4);
            goto sync_fail;
        }
    }

    {
        unsigned char* page = oy->data + oy->returned;
        long bytes;

        if (og) {
            og->header = page;
            og->header_len = oy->headerbytes;
            og->body = page + oy->headerbytes;
            og->body_len = oy->bodybytes;
        }

        oy->unsynced = 0;
        oy->returned += (bytes = oy->headerbytes + oy->bodybytes);
        oy->headerbytes = 0;
        oy->bodybytes = 0;
        return bytes;
    }

sync_fail:
    oy->headerbytes = 0;
    oy->bodybytes = 0;

    next = (unsigned char*)memchr(page + 1, 'O', bytes - 1);
    if (!next) next = oy->data + oy->fill;

    oy->returned = next - oy->data;
    return -(next - page);
}

extern "C" int fn_801ECC78(ogg_stream_state* os, ogg_page* og) {
    unsigned char* header = og->header;
    unsigned char* body = og->body;
    long bodysize = og->body_len;
    int segptr = 0;

    int version = fn_801EC244(og);
    int continued = fn_801EC250(og);
    int bos = fn_801EC260(og);
    int eos = fn_801EC270(og);
    ogg_int64_t granulepos = fn_801EC280(og);
    int serialno = fn_801EC354(og);
    long pageno = fn_801EC384(og);
    int segments = header[26];

    {
        long lr = os->lacing_returned;
        long br = os->body_returned;

        if (br) {
            os->body_fill -= br;
            if (os->body_fill) memmove(os->body_data, os->body_data + br, os->body_fill);
            os->body_returned = 0;
        }

        if (lr) {
            if (os->lacing_fill - lr) {
                memmove(os->lacing_vals, os->lacing_vals + lr, (os->lacing_fill - lr) * sizeof(*os->lacing_vals));
                memmove(os->granule_vals, os->granule_vals + lr, (os->lacing_fill - lr) * sizeof(*os->granule_vals));
            }
            os->lacing_fill -= lr;
            os->lacing_packet -= lr;
            os->lacing_returned = 0;
        }
    }

    if (serialno != os->serialno) return -1;
    if (version > 0) return -1;

    fn_801EC50C(os, segments + 1);

    if (pageno != os->pageno) {
        int i;
        for (i = os->lacing_packet; i < os->lacing_fill; i++)
            os->body_fill -= os->lacing_vals[i] & 0xff;
        os->lacing_fill = os->lacing_packet;

        if (os->pageno != -1) {
            os->lacing_vals[os->lacing_fill++] = 0x400;
            os->lacing_packet++;
        }
    }

    if (continued) {
        if (os->lacing_fill < 1 || os->lacing_vals[os->lacing_fill - 1] == 0x400) {
            bos = 0;
            for (; segptr < segments; segptr++) {
                int val = header[27 + segptr];
                body += val;
                bodysize -= val;
                if (val < 255) {
                    segptr++;
                    break;
                }
            }
        }
    }

    if (bodysize) {
        fn_801EC4B8(os, bodysize);
        memcpy(os->body_data + os->body_fill, body, bodysize);
        os->body_fill += bodysize;
    }

    {
        int saved = -1;
        while (segptr < segments) {
            int val = header[27 + segptr];
            os->lacing_vals[os->lacing_fill] = val;
            os->granule_vals[os->lacing_fill] = -1;

            if (bos) {
                os->lacing_vals[os->lacing_fill] |= 0x100;
                bos = 0;
            }

            if (val < 255) saved = os->lacing_fill;

            os->lacing_fill++;
            segptr++;

            if (val < 255) os->lacing_packet = os->lacing_fill;
        }

        if (saved != -1) {
            os->granule_vals[saved] = granulepos;
        }
    }

    if (eos) {
        os->e_o_s = 1;
        if (os->lacing_fill > 0) os->lacing_vals[os->lacing_fill - 1] |= 0x200;
    }

    os->pageno = pageno + 1;

    return 0;
}

extern "C" int fn_801ECFEC(ogg_sync_state* oy) {
    oy->fill = 0;
    oy->returned = 0;
    oy->unsynced = 0;
    oy->headerbytes = 0;
    oy->bodybytes = 0;
    return 0;
}

extern "C" int fn_801ED00C(ogg_stream_state* os) {
    os->body_fill = 0;
    os->body_returned = 0;

    os->lacing_fill = 0;
    os->lacing_packet = 0;
    os->lacing_returned = 0;

    os->header_fill = 0;

    os->e_o_s = 0;
    os->b_o_s = 0;
    os->pageno = -1;
    os->packetno = 0;
    os->granulepos = 0;

    return 0;
}

extern "C" int fn_801ED050(ogg_stream_state* os, int serialno) {
    fn_801ED00C(os);
    os->serialno = serialno;
    return 0;
}

extern "C" int fn_801ED090(ogg_stream_state* os, ogg_packet* op, int adv) {
    int ptr = os->lacing_returned;

    if (os->lacing_packet <= ptr) return 0;

    if (os->lacing_vals[ptr] & 0x400) {
        os->lacing_returned++;
        os->packetno++;
        return -1;
    }

    if (!op && !adv) return 1;

    {
        int size = os->lacing_vals[ptr] & 0xff;
        int bytes = size;
        int eos = os->lacing_vals[ptr] & 0x200;
        int bos = os->lacing_vals[ptr] & 0x100;

        while (size == 255) {
            int val = os->lacing_vals[++ptr];
            size = val & 0xff;
            if (val & 0x200) eos = 0x200;
            bytes += size;
        }

        if (op) {
            op->e_o_s = eos;
            op->b_o_s = bos;
            op->packet = os->body_data + os->body_returned;
            op->packetno = os->packetno;
            op->granulepos = os->granule_vals[ptr];
            op->bytes = bytes;
        }

        if (adv) {
            os->body_returned += bytes;
            os->lacing_returned = ptr + 1;
            os->packetno++;
        }
    }
    return 1;
}

extern "C" int fn_801ED1E4(ogg_stream_state* os, ogg_packet* op) { return fn_801ED090(os, op, 1); }
extern "C" int fn_801ED1EC(ogg_stream_state* os, ogg_packet* op) { return fn_801ED090(os, op, 0); }
