// libvorbis 1.2.x (Xiph.org Vorbis audio decoder, float build), linked into the engine for Ogg Vorbis audio:
//   codebook.c  fn_801FCFB8 vorbis_staticbook_unpack .. fn_801FDA84 vorbis_book_decodevv_add
//   envelope.c  fn_801FDB64 _ve_envelope_clear
//   floor0.c    fn_801FDBEC floor0_free_info .. fn_801FE3A0 floor0_inverse2
//   floor1.c    fn_801FE474 floor1_free_info .. fn_801FE934 icomp
// The library was compiled as C: `#pragma cplusplus off` (C register allocation differs, e.g. in
// decode_packed_entry_number; C names are unmangled, so no extern "C" is needed). It was also compiled for
// SPEED (-O4,p): two saved GPRs use separate stw, loops are unrolled, _savegpr_N is used for many saved
// registers; `#pragma optimize_for_size off` reproduces it. atan is declared __attribute__((const)) as in MSL
// math.h (loads are CSE'd across its calls).
// The file holds four original TUs: no call crosses them inline (and none inlines within them), hence
// `#pragma dont_inline on`, which also keeps every function in address order. Functions are packed at
// 4-byte alignment in the DOL: `#pragma function_align 4` (speed mode defaults to 16 and then pads loop heads
// with nops).
// Helpers: fn_801E8C00 _ogg_malloc, fn_801E8BAC _ogg_calloc, fn_801E8C68 _ogg_free, fn_801ED248
// oggpack_write, fn_801ED450 oggpack_look, fn_801ED514 oggpack_adv, fn_801ED548 oggpack_read,
// fn_801F3B74 _ilog, fn_801F3F10 _book_maptype1_quantvals, fn_801F4374 vorbis_staticbook_clear,
// fn_80203DA8 mdct_clear, fn_801FB630 _vorbis_block_alloc, fn_80201A38 vorbis_lsp_to_curve,
// fn_802B75C4 atan.
#pragma cplusplus off
#pragma optimize_for_size off
#pragma dont_inline on
#pragma function_align 4

typedef struct oggpack_buffer oggpack_buffer;
struct oggpack_buffer {
    long endbyte;
    long endbit;
    unsigned char* buffer;
    unsigned char* ptr;
    long storage;
};

typedef struct static_codebook static_codebook;
struct static_codebook {
    long dim;             // 0x00
    long entries;         // 0x04
    long* lengthlist;     // 0x08
    long maptype;         // 0x0C
    long q_min;           // 0x10
    long q_delta;         // 0x14
    long q_quant;         // 0x18
    long q_sequencep;     // 0x1C
    long* quantlist;      // 0x20
    void* nearest_tree;   // 0x24
    void* thresh_tree;    // 0x28
    void* pigeon_tree;    // 0x2C
    long allocedp;        // 0x30
};

typedef struct codebook codebook;
struct codebook {
    long dim;                        // 0x00
    long entries;                    // 0x04
    long used_entries;               // 0x08
    static_codebook* c;              // 0x0C
    float* valuelist;                // 0x10
    unsigned long* codelist;         // 0x14
    long* dec_index;                 // 0x18
    char* dec_codelengths;           // 0x1C
    unsigned long* dec_firsttable;   // 0x20
    long dec_firsttablen;            // 0x24
    long dec_maxlength;              // 0x28
};

typedef struct codec_setup_info codec_setup_info;
struct codec_setup_info {
    long blocksizes[2];   // 0x00
    long modes;           // 0x08
    long maps;            // 0x0C
    long floors;          // 0x10
    long residues;        // 0x14
    long books;           // 0x18
    char pad1c[0xB20 - 0x1C];
    codebook* fullbooks;  // 0xB20
};

typedef struct vorbis_info vorbis_info;
struct vorbis_info {
    long version;
    long channels;
    long rate;
    long bitrate_upper;
    long bitrate_nominal;
    long bitrate_lower;
    long bitrate_window;
    codec_setup_info* codec_setup;   // 0x1C
};

typedef struct vorbis_dsp_state vorbis_dsp_state;
struct vorbis_dsp_state {
    long analysisp;
    vorbis_info* vi;      // 0x04
};

typedef struct vorbis_block vorbis_block;
struct vorbis_block {
    float** pcm;              // 0x00
    oggpack_buffer opb;       // 0x04
    long lW;                  // 0x18
    long W;                   // 0x1C
    long nW;                  // 0x20
    long pcmend;              // 0x24
    long mode;                // 0x28
    long eofflag;             // 0x2C
    long long granulepos;     // 0x30
    long long sequence;       // 0x38
    vorbis_dsp_state* vd;     // 0x40
};

typedef struct mdct_lookup mdct_lookup;
struct mdct_lookup {
    long n;
    long log2n;
    float* trig;
    long* bitrev;
    float scale;
};

typedef struct envelope_band envelope_band;
struct envelope_band {
    long begin;
    long end;
    float* window;
    float total;
};

typedef struct envelope_lookup envelope_lookup;
struct envelope_lookup {
    long ch;                     // 0x00
    long winlength;              // 0x04
    long searchstep;             // 0x08
    float minenergy;             // 0x0C
    mdct_lookup mdct;            // 0x10
    float* mdct_win;             // 0x24
    envelope_band band[7];       // 0x28
    void* filter;                // 0x98
    long stretch;                // 0x9C
    long* mark;                  // 0xA0
    long storage;                // 0xA4
    long current;                // 0xA8
    long curmark;                // 0xAC
    long cursor;                 // 0xB0
};

typedef struct vorbis_info_floor0 vorbis_info_floor0;
struct vorbis_info_floor0 {
    long order;        // 0x00
    long rate;         // 0x04
    long barkmap;      // 0x08
    long ampbits;      // 0x0C
    long ampdB;        // 0x10
    long numbooks;     // 0x14
    long books[16];    // 0x18
    float lessthan;    // 0x58
    float greaterthan; // 0x5C
};

typedef struct vorbis_look_floor0 vorbis_look_floor0;
struct vorbis_look_floor0 {
    long ln;               // 0x00
    long m;                // 0x04
    long** linearmap;      // 0x08
    long n[2];             // 0x0C
    vorbis_info_floor0* vi;// 0x14
    long bits;             // 0x18
    long frames;           // 0x1C
};

typedef struct vorbis_info_floor1 vorbis_info_floor1;
struct vorbis_info_floor1 {
    long partitions;           // 0x000
    long partitionclass[31];   // 0x004
    long class_dim[16];        // 0x080
    long class_subs[16];       // 0x0C0
    long class_book[16];       // 0x100
    long class_subbook[16][8]; // 0x140
    long mult;                 // 0x340
    long postlist[65];         // 0x344
    float maxover;             // 0x448
    float maxunder;            // 0x44C
    float maxerr;              // 0x450
    float twofitweight;        // 0x454
    float twofitatten;         // 0x458
    long n;                    // 0x45C
};

void* memset(void* p, int c, unsigned long n);
double floor(double x);
double fn_802B75C4(double x) __attribute__((const));   // atan: MSL declares it const (loads CSE across calls)
void* fn_801E8C00(unsigned long size);
void* fn_801E8BAC(unsigned long n, unsigned long size);
void fn_801E8C68(void* p);
void fn_801ED248(oggpack_buffer* b, unsigned long value, long bits);
long fn_801ED450(oggpack_buffer* b, long bits);
void fn_801ED514(oggpack_buffer* b, long bits);
long fn_801ED548(oggpack_buffer* b, long bits);
long fn_801F3B74(unsigned long v);
long fn_801F3F10(const static_codebook* b);
void fn_801F4374(static_codebook* b);
void fn_80203DA8(mdct_lookup* l);
void* fn_801FB630(vorbis_block* vb, long bytes);
void fn_80201A38(float* curve, long* map, long n, long ln, float* lsp, long m, float amp, float ampoffset);
unsigned long fn_801FD330(unsigned long x);
long fn_801FD3C8(codebook* book, oggpack_buffer* b);
void fn_801FDBEC(vorbis_info_floor0* info);
void fn_801FE474(vorbis_info_floor1* info);

#define toBARK(n) (13.1f * fn_802B75C4(.00074f * (n)) + 2.24f * fn_802B75C4((n) * (n) * 1.85e-8f) + 1e-4f * (n))

// vorbis_staticbook_unpack
long fn_801FCFB8(oggpack_buffer* opb, static_codebook* s) {
    long i, j;
    memset(s, 0, sizeof(*s));
    s->allocedp = 1;

    if (fn_801ED548(opb, 24) != 0x564342) goto _eofout;

    s->dim = fn_801ED548(opb, 16);
    s->entries = fn_801ED548(opb, 24);
    if (s->entries == -1) goto _eofout;

    switch ((int)fn_801ED548(opb, 1)) {
    case 0:
        s->lengthlist = (long*)fn_801E8C00(sizeof(*s->lengthlist) * s->entries);
        if (fn_801ED548(opb, 1)) {
            for (i = 0; i < s->entries; i++) {
                if (fn_801ED548(opb, 1)) {
                    long num = fn_801ED548(opb, 5);
                    if (num == -1) goto _eofout;
                    s->lengthlist[i] = num + 1;
                } else
                    s->lengthlist[i] = 0;
            }
        } else {
            for (i = 0; i < s->entries; i++) {
                long num = fn_801ED548(opb, 5);
                if (num == -1) goto _eofout;
                s->lengthlist[i] = num + 1;
            }
        }
        break;
    case 1: {
        long length = fn_801ED548(opb, 5) + 1;
        s->lengthlist = (long*)fn_801E8C00(sizeof(*s->lengthlist) * s->entries);
        for (i = 0; i < s->entries;) {
            long num = fn_801ED548(opb, fn_801F3B74(s->entries - i));
            if (num == -1) goto _eofout;
            for (j = 0; j < num && i < s->entries; j++, i++)
                s->lengthlist[i] = length;
            length++;
        }
    } break;
    default:
        return -1;
    }

    switch ((s->maptype = fn_801ED548(opb, 4))) {
    case 0:
        break;
    case 1:
    case 2:
        s->q_min = fn_801ED548(opb, 32);
        s->q_delta = fn_801ED548(opb, 32);
        s->q_quant = fn_801ED548(opb, 4) + 1;
        s->q_sequencep = fn_801ED548(opb, 1);
        {
            int quantvals = 0;
            switch (s->maptype) {
            case 1:
                quantvals = fn_801F3F10(s);
                break;
            case 2:
                quantvals = s->entries * s->dim;
                break;
            }
            s->quantlist = (long*)fn_801E8C00(sizeof(*s->quantlist) * quantvals);
            for (i = 0; i < quantvals; i++)
                s->quantlist[i] = fn_801ED548(opb, s->q_quant);
            if (quantvals && s->quantlist[quantvals - 1] == -1) goto _eofout;
        }
        break;
    default:
        goto _errout;
    }
    return 0;

_errout:
_eofout:
    fn_801F4374(s);
    return -1;
}

// vorbis_book_encode
long fn_801FD2D4(codebook* book, long a, oggpack_buffer* b) {
    fn_801ED248(b, book->codelist[a], book->c->lengthlist[a]);
    return book->c->lengthlist[a];
}

// bitreverse
unsigned long fn_801FD330(unsigned long x) {
    x = ((x >> 16) & 0x0000ffffUL) | ((x << 16) & 0xffff0000UL);
    x = ((x >> 8) & 0x00ff00ffUL) | ((x << 8) & 0xff00ff00UL);
    x = ((x >> 4) & 0x0f0f0f0fUL) | ((x << 4) & 0xf0f0f0f0UL);
    x = ((x >> 2) & 0x33333333UL) | ((x << 2) & 0xccccccccUL);
    return ((x >> 1) & 0x55555555UL) | ((x << 1) & 0xaaaaaaaaUL);
}

// decode_packed_entry_number
long fn_801FD3C8(codebook* book, oggpack_buffer* b) {
    int read = book->dec_maxlength;
    long lo, hi;
    long lok = fn_801ED450(b, book->dec_firsttablen);

    if (lok >= 0) {
        long entry = book->dec_firsttable[lok];
        if (entry & 0x80000000UL) {
            lo = (entry >> 15) & 0x7fff;
            hi = book->used_entries - (entry & 0x7fff);
        } else {
            fn_801ED514(b, book->dec_codelengths[entry - 1]);
            return entry - 1;
        }
    } else {
        lo = 0;
        hi = book->used_entries;
    }

    lok = fn_801ED450(b, read);

    while (lok < 0 && read > 1)
        lok = fn_801ED450(b, --read);
    if (lok < 0) return -1;

    {
        unsigned long testword = fn_801FD330((unsigned long)lok);

        while (hi - lo > 1) {
            long p = (hi - lo) >> 1;
            long test = book->codelist[lo + p] > testword;
            lo += p & (test - 1);
            hi -= p & (-test);
        }

        if (book->dec_codelengths[lo] <= read) {
            fn_801ED514(b, book->dec_codelengths[lo]);
            return lo;
        }
    }

    fn_801ED514(b, read);
    return -1;
}

// vorbis_book_decode
long fn_801FD524(codebook* book, oggpack_buffer* b) {
    long packed_entry = fn_801FD3C8(book, b);
    if (packed_entry >= 0) return book->dec_index[packed_entry];
    return packed_entry;
}

// vorbis_book_decodevs_add: interleaved-by-step accumulate (residue type 0)
long fn_801FD564(codebook* book, float* a, oggpack_buffer* b, int n) {
    int step = n / book->dim;
    long* entry = (long*)__alloca(sizeof(*entry) * step);
    float** t = (float**)__alloca(sizeof(*t) * step);
    int i, j, o;

    for (i = 0; i < step; i++) {
        entry[i] = fn_801FD3C8(book, b);
        if (entry[i] == -1) return -1;
        t[i] = book->valuelist + entry[i] * book->dim;
    }
    for (i = 0, o = 0; i < book->dim; i++, o += step)
        for (j = 0; j < step; j++)
            a[o + j] += t[j][i];
    return 0;
}

// vorbis_book_decodev_add: sequential accumulate (residue type 1)
long fn_801FD7B8(codebook* book, float* a, oggpack_buffer* b, int n) {
    int i, j, entry;
    float* t;

    if (book->dim > 8) {
        for (i = 0; i < n;) {
            entry = fn_801FD3C8(book, b);
            if (entry == -1) return -1;
            t = book->valuelist + entry * book->dim;
            for (j = 0; j < book->dim;)
                a[i++] += t[j++];
        }
    } else {
        for (i = 0; i < n;) {
            entry = fn_801FD3C8(book, b);
            if (entry == -1) return -1;
            t = book->valuelist + entry * book->dim;
            j = 0;
            switch ((int)book->dim) {
            case 8:
                a[i++] += t[j++];
            case 7:
                a[i++] += t[j++];
            case 6:
                a[i++] += t[j++];
            case 5:
                a[i++] += t[j++];
            case 4:
                a[i++] += t[j++];
            case 3:
                a[i++] += t[j++];
            case 2:
                a[i++] += t[j++];
            case 1:
                a[i++] += t[j++];
            case 0:
                break;
            }
        }
    }
    return 0;
}

// vorbis_book_decodev_set
long fn_801FD9D8(codebook* book, float* a, oggpack_buffer* b, int n) {
    int i, j, entry;
    float* t;

    for (i = 0; i < n;) {
        entry = fn_801FD3C8(book, b);
        if (entry == -1) return -1;
        t = book->valuelist + entry * book->dim;
        for (j = 0; j < book->dim;)
            a[i++] = t[j++];
    }
    return 0;
}

// vorbis_book_decodevv_add: channel-interleaved accumulate (residue type 2)
long fn_801FDA84(codebook* book, float** a, long offset, int ch, oggpack_buffer* b, int n) {
    long i, j, entry;
    int chptr = 0;

    for (i = offset / ch; i < (offset + n) / ch;) {
        entry = fn_801FD3C8(book, b);
        if (entry == -1) return -1;
        {
            const float* t = book->valuelist + entry * book->dim;
            for (j = 0; j < book->dim; j++) {
                a[chptr++][i] += t[j];
                if (chptr == ch) {
                    chptr = 0;
                    i++;
                }
            }
        }
    }
    return 0;
}

// _ve_envelope_clear (envelope.c)
void fn_801FDB64(envelope_lookup* e) {
    int i;
    fn_80203DA8(&e->mdct);
    for (i = 0; i < 7; i++)
        fn_801E8C68(e->band[i].window);
    fn_801E8C68(e->mdct_win);
    fn_801E8C68(e->filter);
    fn_801E8C68(e->mark);
    memset(e, 0, sizeof(*e));
}

// floor0_free_info
void fn_801FDBEC(vorbis_info_floor0* info) {
    if (info) {
        memset(info, 0, sizeof(*info));
        fn_801E8C68(info);
    }
}

// floor0_free_look
void fn_801FDC30(vorbis_look_floor0* look) {
    if (look) {
        if (look->linearmap) {
            if (look->linearmap[0]) fn_801E8C68(look->linearmap[0]);
            if (look->linearmap[1]) fn_801E8C68(look->linearmap[1]);
            fn_801E8C68(look->linearmap);
        }
        memset(look, 0, sizeof(*look));
        fn_801E8C68(look);
    }
}

// floor0_unpack
vorbis_info_floor0* fn_801FDCB0(vorbis_info* vi, oggpack_buffer* opb) {
    codec_setup_info* ci = vi->codec_setup;
    int j;

    vorbis_info_floor0* info = (vorbis_info_floor0*)fn_801E8C00(sizeof(*info));
    info->order = fn_801ED548(opb, 8);
    info->rate = fn_801ED548(opb, 16);
    info->barkmap = fn_801ED548(opb, 16);
    info->ampbits = fn_801ED548(opb, 6);
    info->ampdB = fn_801ED548(opb, 8);
    info->numbooks = fn_801ED548(opb, 4) + 1;

    if (info->order < 1) goto err_out;
    if (info->rate < 1) goto err_out;
    if (info->barkmap < 1) goto err_out;
    if (info->numbooks < 1) goto err_out;

    for (j = 0; j < info->numbooks; j++) {
        info->books[j] = fn_801ED548(opb, 8);
        if (info->books[j] < 0 || info->books[j] >= ci->books) goto err_out;
    }
    return info;

err_out:
    fn_801FDBEC(info);
    return 0;
}

// floor0_map_lazy_init: linear -> bark-scale bin map for the current block size
void fn_801FDDD8(vorbis_block* vb, vorbis_info_floor0* info, vorbis_look_floor0* look) {
    if (!look->linearmap[vb->W]) {
        vorbis_dsp_state* vd = vb->vd;
        vorbis_info* vi = vd->vi;
        codec_setup_info* ci = vi->codec_setup;
        int W = vb->W;
        int n = ci->blocksizes[W] / 2, j;

        float scale = look->ln / toBARK(info->rate / 2.f);

        look->linearmap[W] = (long*)fn_801E8C00((n + 1) * sizeof(**look->linearmap));
        for (j = 0; j < n; j++) {
            int val = floor(toBARK((info->rate / 2.f) / n * j) * scale);
            if (val >= look->ln) val = look->ln - 1;
            look->linearmap[W][j] = val;
        }
        look->linearmap[W][j] = -1;
        look->n[W] = n;
    }
}

// floor0_look
vorbis_look_floor0* fn_801FE15C(vorbis_dsp_state* vd, vorbis_info_floor0* info) {
    vorbis_look_floor0* look = (vorbis_look_floor0*)fn_801E8BAC(1, sizeof(*look));
    look->m = info->order;
    look->ln = info->barkmap;
    look->vi = info;

    look->linearmap = (long**)fn_801E8BAC(2, sizeof(*look->linearmap));

    return look;
}

// floor0_inverse1: decodes the LSP coefficients and amplitude of one block
float* fn_801FE1C4(vorbis_block* vb, vorbis_look_floor0* look) {
    vorbis_info_floor0* info = look->vi;
    int j, k;

    int ampraw = fn_801ED548(&vb->opb, info->ampbits);
    if (ampraw > 0) {
        long maxval = (1 << info->ampbits) - 1;
        float amp = (float)ampraw / maxval * info->ampdB;
        int booknum = fn_801ED548(&vb->opb, fn_801F3B74(info->numbooks));

        if (booknum != -1 && booknum < info->numbooks) {
            codec_setup_info* ci = vb->vd->vi->codec_setup;
            codebook* b = ci->fullbooks + info->books[booknum];
            float last = 0.f;

            float* lsp = (float*)fn_801FB630(vb, sizeof(*lsp) * (look->m + b->dim + 1));

            for (j = 0; j < look->m; j += b->dim)
                if (fn_801FD9D8(b, lsp + j, &vb->opb, b->dim) == -1) goto eop;
            for (j = 0; j < look->m;) {
                for (k = 0; k < b->dim; k++, j++) lsp[j] += last;
                last = lsp[j - 1];
            }

            lsp[look->m] = amp;
            return lsp;
        }
    }
eop:
    return 0;
}

// floor0_inverse2: LSP -> spectral envelope curve
long fn_801FE3A0(vorbis_block* vb, vorbis_look_floor0* look, void* memo, float* out) {
    vorbis_info_floor0* info = look->vi;

    fn_801FDDD8(vb, info, look);

    if (memo) {
        float* lsp = (float*)memo;
        float amp = lsp[look->m];

        fn_80201A38(out, look->linearmap[vb->W], look->n[vb->W], look->ln, lsp, look->m, amp, (float)info->ampdB);
        return 1;
    }
    memset(out, 0, sizeof(*out) * look->n[vb->W]);
    return 0;
}

// floor1_free_info
void fn_801FE474(vorbis_info_floor1* info) {
    if (info) {
        memset(info, 0, sizeof(*info));
        fn_801E8C68(info);
    }
}

// floor1_free_look
void fn_801FE4B8(void* look) {
    if (look) {
        memset(look, 0, 0x520);
        fn_801E8C68(look);
    }
}

// ilog
long fn_801FE4FC(unsigned long v) {
    long ret = 0;
    while (v) {
        ret++;
        v >>= 1;
    }
    return ret;
}

// ilog2
long fn_801FE51C(unsigned long v) {
    long ret = 0;
    if (v) --v;
    while (v) {
        ret++;
        v >>= 1;
    }
    return ret;
}

// floor1_pack
void fn_801FE548(vorbis_info_floor1* info, oggpack_buffer* opb) {
    int j, k;
    int count = 0;
    int rangebits;
    int maxposit = info->postlist[1];
    int maxclass = -1;

    fn_801ED248(opb, info->partitions, 5);
    for (j = 0; j < info->partitions; j++) {
        fn_801ED248(opb, info->partitionclass[j], 4);
        if (maxclass < info->partitionclass[j]) maxclass = info->partitionclass[j];
    }

    for (j = 0; j < maxclass + 1; j++) {
        fn_801ED248(opb, info->class_dim[j] - 1, 3);
        fn_801ED248(opb, info->class_subs[j], 2);
        if (info->class_subs[j]) fn_801ED248(opb, info->class_book[j], 8);
        for (k = 0; k < (1 << info->class_subs[j]); k++)
            fn_801ED248(opb, info->class_subbook[j][k] + 1, 8);
    }

    fn_801ED248(opb, info->mult - 1, 2);
    fn_801ED248(opb, fn_801FE51C(maxposit), 4);
    rangebits = fn_801FE51C(maxposit);

    for (j = 0, k = 0; j < info->partitions; j++) {
        count += info->class_dim[info->partitionclass[j]];
        for (; k < count; k++)
            fn_801ED248(opb, info->postlist[k + 2], rangebits);
    }
}

// floor1_unpack
vorbis_info_floor1* fn_801FE70C(vorbis_info* vi, oggpack_buffer* opb) {
    codec_setup_info* ci = vi->codec_setup;
    int j, k, count = 0, maxclass = -1, rangebits;

    vorbis_info_floor1* info = (vorbis_info_floor1*)fn_801E8BAC(1, sizeof(*info));
    info->partitions = fn_801ED548(opb, 5);
    for (j = 0; j < info->partitions; j++) {
        info->partitionclass[j] = fn_801ED548(opb, 4);
        if (maxclass < info->partitionclass[j]) maxclass = info->partitionclass[j];
    }

    for (j = 0; j < maxclass + 1; j++) {
        info->class_dim[j] = fn_801ED548(opb, 3) + 1;
        info->class_subs[j] = fn_801ED548(opb, 2);
        if (info->class_subs[j] < 0) goto err_out;
        if (info->class_subs[j]) info->class_book[j] = fn_801ED548(opb, 8);
        if (info->class_book[j] < 0 || info->class_book[j] >= ci->books) goto err_out;
        for (k = 0; k < (1 << info->class_subs[j]); k++) {
            info->class_subbook[j][k] = fn_801ED548(opb, 8) - 1;
            if (info->class_subbook[j][k] < -1 || info->class_subbook[j][k] >= ci->books) goto err_out;
        }
    }

    info->mult = fn_801ED548(opb, 2) + 1;
    rangebits = fn_801ED548(opb, 4);

    for (j = 0, k = 0; j < info->partitions; j++) {
        count += info->class_dim[info->partitionclass[j]];
        for (; k < count; k++) {
            int t = info->postlist[k + 2] = fn_801ED548(opb, rangebits);
            if (t < 0 || t >= (1 << rangebits)) goto err_out;
        }
    }
    info->postlist[0] = 0;
    info->postlist[1] = 1 << rangebits;

    return info;

err_out:
    fn_801FE474(info);
    return 0;
}

// icomp (qsort comparator)
int fn_801FE934(const void* a, const void* b) {
    return **(int**)a - **(int**)b;
}

