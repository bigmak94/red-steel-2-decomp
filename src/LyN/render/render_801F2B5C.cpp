// libvorbis 1.1.2 block 0x801F2B5C-0x801F5804 (packet D0143): res0.c (residue 0/1/2 forward/inverse),
// sharedbook.c (codebook construction) and smallft.c (drfti1, fdrffti, dradf2). The library TU was built
// for speed: -O4,p (optimize_for_size off), no auto-inlining, function alignment 4 (no loop padding nops),
// and MSL declares the math functions without side effects (__attribute__((const)): loads are CSE'd across them).
#include "LyN/lyn.h"
#pragma optimize_for_size off
#pragma function_align 4
#pragma auto_inline off

typedef unsigned int ogg_uint32_t;

struct oggpack_buffer;

struct vorbis_block {
    float** pcm;                // +0x00
    char opb[0x14];             // +0x04 oggpack_buffer
    long lW;                    // +0x18
    long W;                     // +0x1C
    long nW;                    // +0x20
    int pcmend;                 // +0x24
};

struct encode_aux_nearestmatch {
    long* ptr0;
    long* ptr1;
    long* p;
    long* q;
    long aux;
    long alloc;
};

struct encode_aux_threshmatch {
    float* quantthresh;
    long* quantmap;
    int quantvals;
    int threshvals;
};

struct static_codebook {
    long dim;                   // +0x00
    long entries;               // +0x04
    long* lengthlist;           // +0x08
    int maptype;                // +0x0C
    long q_min;                 // +0x10
    long q_delta;               // +0x14
    int q_quant;                // +0x18
    int q_sequencep;            // +0x1C
    long* quantlist;            // +0x20
    encode_aux_nearestmatch* nearest_tree;  // +0x24
    encode_aux_threshmatch* thresh_tree;    // +0x28
    void* pigeon_tree;          // +0x2C
    int allocedp;               // +0x30
};

struct codebook {
    long dim;                   // +0x00
    long entries;               // +0x04
    long used_entries;          // +0x08
    const static_codebook* c;   // +0x0C
    float* valuelist;           // +0x10
    ogg_uint32_t* codelist;     // +0x14
    int* dec_index;             // +0x18
    char* dec_codelengths;      // +0x1C
    ogg_uint32_t* dec_firsttable;  // +0x20
    int dec_firsttablen;        // +0x24
    int dec_maxlength;          // +0x28
};

struct vorbis_info_residue0 {
    long begin;                 // +0x00
    long end;                   // +0x04
    int grouping;               // +0x08
    int partitions;             // +0x0C
    int groupbook;              // +0x10
    int secondstages[64];       // +0x14
    int booklist[256];
};

struct vorbis_look_residue0 {
    vorbis_info_residue0* info; // +0x00
    int parts;                  // +0x04
    int stages;                 // +0x08
    codebook* fullbooks;        // +0x0C
    codebook* phrasebook;       // +0x10
    codebook*** partbooks;      // +0x14
    int partvals;               // +0x18
    int** decodemap;            // +0x1C
    long postbits;              // +0x20
    long phrasebits;            // +0x24
    long frames;                // +0x28
};

extern "C" void* memset(void*, int, unsigned long);
extern "C" void qsort(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" double ldexp(double x, int e) __attribute__((const));
extern "C" double floor(double x) __attribute__((const));
extern "C" double cos(double x) __attribute__((const));
extern "C" double sin(double x) __attribute__((const));
extern "C" double fn_802B845C(double x, double y) __attribute__((const));         // pow
extern "C" double fn_801F03C8(double x) __attribute__((const));                   // fabs (out of line)
extern "C" void* fn_801E8C00(unsigned long bytes);         // _ogg_malloc
extern "C" void* fn_801E8BAC(long n, long size);           // _ogg_calloc
extern "C" void fn_801E8C68(void* p);                      // _ogg_free
extern "C" void* fn_801FB630(vorbis_block* vb, long bytes);   // _vorbis_block_alloc
extern "C" int fn_801FD2D4(codebook* book, int a, oggpack_buffer* b);    // vorbis_book_encode
extern "C" long fn_801FD524(codebook* book, oggpack_buffer* b);          // vorbis_book_decode
extern "C" long fn_801FD564(codebook* book, float* a, oggpack_buffer* b, int n);  // vorbis_book_decodevs_add
extern "C" long fn_801FD7B8(codebook* book, float* a, oggpack_buffer* b, int n);  // vorbis_book_decodev_add
extern "C" long fn_801FDA84(codebook* book, float** a, long off, int ch, oggpack_buffer* b, int n);  // decodevv_add
extern "C" int fn_801F26AC(oggpack_buffer* opb, float* vec, int n, codebook* book, long* acc);  // _encodepart
extern "C" long** fn_801F272C(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int ch);  // _01class
extern "C" long** fn_801F29A4(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int ch);  // _2class

// _01forward
extern "C" int fn_801F2B5C(oggpack_buffer* opb, vorbis_block* vb, vorbis_look_residue0* look, float** in, int ch,
                           long** partword, int (*encode)(oggpack_buffer*, float*, int, codebook*, long*)) {
    long i, j, k, s;
    vorbis_info_residue0* info = look->info;

    int samples_per_partition = info->grouping;
    int possible_partitions = info->partitions;
    int partitions_per_word = look->phrasebook->dim;
    int n = info->end - info->begin;

    int partvals = n / samples_per_partition;
    long resbits[128];
    long resvals[128];

    memset(resbits, 0, sizeof(resbits));
    memset(resvals, 0, sizeof(resvals));

    for (s = 0; s < look->stages; s++) {
        for (i = 0; i < partvals;) {
            if (s == 0) {
                for (j = 0; j < ch; j++) {
                    long val = partword[j][i];
                    for (k = 1; k < partitions_per_word; k++) {
                        val *= possible_partitions;
                        if (i + k < partvals)
                            val += partword[j][i + k];
                    }
                    if (val < look->phrasebook->entries)
                        look->phrasebits += fn_801FD2D4(look->phrasebook, val, opb);
                }
            }

            for (k = 0; k < partitions_per_word && i < partvals; k++, i++) {
                long offset = i * samples_per_partition + info->begin;

                for (j = 0; j < ch; j++) {
                    if (s == 0) resvals[partword[j][i]] += samples_per_partition;
                    if (info->secondstages[partword[j][i]] & (1 << s)) {
                        codebook* statebook = look->partbooks[partword[j][i]][s];
                        if (statebook) {
                            int ret;
                            long* accumulator = 0;
                            ret = encode(opb, in[j] + offset, samples_per_partition, statebook, accumulator);
                            look->postbits += ret;
                            resbits[partword[j][i]] += ret;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// _01inverse
extern "C" int fn_801F2DE8(vorbis_block* vb, vorbis_look_residue0* look, float** in, int ch,
                           long (*decodepart)(codebook*, float*, oggpack_buffer*, int)) {
    long i, j, k, l, s;
    vorbis_info_residue0* info = look->info;

    int samples_per_partition = info->grouping;
    int partitions_per_word = look->phrasebook->dim;
    int n = info->end - info->begin;

    int partvals = n / samples_per_partition;
    int partwords = (partvals + partitions_per_word - 1) / partitions_per_word;
    int*** partword = (int***)__alloca(ch * sizeof(*partword));

    for (j = 0; j < ch; j++)
        partword[j] = (int**)fn_801FB630(vb, partwords * sizeof(*partword[j]));

    for (s = 0; s < look->stages; s++) {
        for (i = 0, l = 0; i < partvals; l++) {
            if (s == 0) {
                for (j = 0; j < ch; j++) {
                    int temp = fn_801FD524(look->phrasebook, (oggpack_buffer*)vb->opb);
                    if (temp == -1) goto eopbreak;
                    partword[j][l] = look->decodemap[temp];
                    if (partword[j][l] == 0) goto errout;
                }
            }

            for (k = 0; k < partitions_per_word && i < partvals; k++, i++)
                for (j = 0; j < ch; j++) {
                    long offset = info->begin + i * samples_per_partition;
                    if (info->secondstages[partword[j][l][k]] & (1 << s)) {
                        codebook* stagebook = look->partbooks[partword[j][l][k]][s];
                        if (stagebook) {
                            if (decodepart(stagebook, in[j] + offset, (oggpack_buffer*)vb->opb,
                                           samples_per_partition) == -1)
                                goto eopbreak;
                        }
                    }
                }
        }
    }

errout:
eopbreak:
    return 0;
}

// res0_inverse
extern "C" int fn_801F3030(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int* nonzero, int ch) {
    int i, used = 0;
    for (i = 0; i < ch; i++)
        if (nonzero[i])
            in[used++] = in[i];
    if (used)
        return fn_801F2DE8(vb, vl, in, used, fn_801FD564);
    else
        return 0;
}

// res1_forward
extern "C" int fn_801F308C(oggpack_buffer* opb, vorbis_block* vb, vorbis_look_residue0* vl, float** in, float** out,
                           int* nonzero, int ch, long** partword) {
    int i, j, used = 0, n = vb->pcmend / 2;
    for (i = 0; i < ch; i++)
        if (nonzero[i]) {
            if (out)
                for (j = 0; j < n; j++)
                    out[i][j] += in[i][j];
            in[used++] = in[i];
        }

    if (used) {
        int ret = fn_801F2B5C(opb, vb, vl, in, used, partword, fn_801F26AC);
        if (out) {
            used = 0;
            for (i = 0; i < ch; i++)
                if (nonzero[i]) {
                    for (j = 0; j < n; j++)
                        out[i][j] -= in[used][j];
                    used++;
                }
        }
        return ret;
    } else {
        return 0;
    }
}

// res1_class
extern "C" long** fn_801F34A8(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int* nonzero, int ch) {
    int i, used = 0;
    for (i = 0; i < ch; i++)
        if (nonzero[i])
            in[used++] = in[i];
    if (used)
        return fn_801F272C(vb, vl, in, used);
    else
        return 0;
}

// res1_inverse
extern "C" int fn_801F34FC(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int* nonzero, int ch) {
    int i, used = 0;
    for (i = 0; i < ch; i++)
        if (nonzero[i])
            in[used++] = in[i];
    if (used)
        return fn_801F2DE8(vb, vl, in, used, fn_801FD7B8);
    else
        return 0;
}

// res2_class
extern "C" long** fn_801F3558(vorbis_block* vb, vorbis_look_residue0* vl, float** in, int* nonzero, int ch) {
    int i, used = 0;
    for (i = 0; i < ch; i++)
        if (nonzero[i]) used++;
    if (used)
        return fn_801F29A4(vb, vl, in, ch);
    else
        return 0;
}

// res2_forward
extern "C" int fn_801F3598(oggpack_buffer* opb, vorbis_block* vb, vorbis_look_residue0* vl, float** in, float** out,
                           int* nonzero, int ch, long** partword) {
    long i, j, k, n = vb->pcmend / 2, used = 0;

    float* work = (float*)fn_801FB630(vb, ch * n * sizeof(*work));
    for (i = 0; i < ch; i++) {
        float* pcm = in[i];
        if (nonzero[i]) used++;
        for (j = 0, k = i; j < n; j++, k += ch)
            work[k] = pcm[j];
    }

    if (used) {
        int ret = fn_801F2B5C(opb, vb, vl, &work, 1, partword, fn_801F26AC);
        if (out) {
            for (i = 0; i < ch; i++) {
                float* pcm = in[i];
                float* sofar = out[i];
                for (j = 0, k = i; j < n; j++, k += ch)
                    sofar[j] += pcm[j] - work[k];
            }
        }
        return ret;
    } else {
        return 0;
    }
}

// res2_inverse
extern "C" int fn_801F39C8(vorbis_block* vb, vorbis_look_residue0* look, float** in, int* nonzero, int ch) {
    long i, k, l, s;
    vorbis_info_residue0* info = look->info;

    int samples_per_partition = info->grouping;
    int partitions_per_word = look->phrasebook->dim;
    int n = info->end - info->begin;

    int partvals = n / samples_per_partition;
    int partwords = (partvals + partitions_per_word - 1) / partitions_per_word;
    int** partword = (int**)fn_801FB630(vb, partwords * sizeof(*partword));

    for (i = 0; i < ch; i++) if (nonzero[i]) break;
    if (i == ch) return 0;

    for (s = 0; s < look->stages; s++) {
        for (i = 0, l = 0; i < partvals; l++) {
            if (s == 0) {
                int temp = fn_801FD524(look->phrasebook, (oggpack_buffer*)vb->opb);
                if (temp == -1) goto eopbreak;
                partword[l] = look->decodemap[temp];
                if (partword[l] == 0) goto errout;
            }

            for (k = 0; k < partitions_per_word && i < partvals; k++, i++)
                if (info->secondstages[partword[l][k]] & (1 << s)) {
                    codebook* stagebook = look->partbooks[partword[l][k]][s];
                    if (stagebook) {
                        if (fn_801FDA84(stagebook, in, i * samples_per_partition + info->begin, ch,
                                        (oggpack_buffer*)vb->opb, samples_per_partition) == -1)
                            goto eopbreak;
                    }
                }
        }
    }

errout:
eopbreak:
    return 0;
}

// _ilog
extern "C" long fn_801F3B74(unsigned int v) {
    long ret = 0;
    while (v) {
        ret++;
        v >>= 1;
    }
    return ret;
}

// _float32_unpack
extern "C" float fn_801F3B94(long val) {
    double mant = val & 0x1fffff;
    int sign = val & 0x80000000;
    long exp = (val & 0x7fe00000L) >> 21;
    if (sign) mant = -mant;
    return ldexp(mant, exp - (21 - 1) - 768);
}

// _make_words
extern "C" ogg_uint32_t* fn_801F3BF4(long* l, long n, long sparsecount) {
    long i, j, count = 0;
    ogg_uint32_t marker[33];
    ogg_uint32_t* r = (ogg_uint32_t*)fn_801E8C00((sparsecount ? sparsecount : n) * sizeof(*r));
    memset(marker, 0, sizeof(marker));

    for (i = 0; i < n; i++) {
        long length = l[i];
        if (length > 0) {
            ogg_uint32_t entry = marker[length];

            if (length < 32 && (entry >> length)) {
                fn_801E8C68(r);
                return 0;
            }
            r[count++] = entry;

            {
                for (j = length; j > 0; j--) {
                    if (marker[j] & 1) {
                        if (j == 1)
                            marker[1]++;
                        else
                            marker[j] = marker[j - 1] << 1;
                        break;
                    }
                    marker[j]++;
                }
            }

            for (j = length + 1; j < 33; j++)
                if ((marker[j] >> 1) == entry) {
                    entry = marker[j];
                    marker[j] = marker[j - 1] << 1;
                } else
                    break;
        } else if (sparsecount == 0)
            count++;
    }

    for (i = 0, count = 0; i < n; i++) {
        ogg_uint32_t temp = 0;
        for (j = 0; j < l[i]; j++) {
            temp <<= 1;
            temp |= (r[count] >> j) & 1;
        }

        if (sparsecount) {
            if (l[i])
                r[count++] = temp;
        } else
            r[count++] = temp;
    }

    return r;
}

// _book_maptype1_quantvals
extern "C" long fn_801F3F10(const static_codebook* b) {
    long vals = floor(fn_802B845C((float)b->entries, 1.f / b->dim));

    while (1) {
        long acc = 1;
        long acc1 = 1;
        int i;
        for (i = 0; i < b->dim; i++) {
            acc *= vals;
            acc1 *= vals + 1;
        }
        if (acc <= b->entries && acc1 > b->entries) {
            return vals;
        } else {
            if (acc > b->entries) {
                vals--;
            } else {
                vals++;
            }
        }
    }
}

// _book_unquantize
extern "C" float* fn_801F4098(const static_codebook* b, int n, int* sparsemap) {
    long j, k, count = 0;
    if (b->maptype == 1 || b->maptype == 2) {
        int quantvals;
        float mindel = fn_801F3B94(b->q_min);
        float delta = fn_801F3B94(b->q_delta);
        float* r = (float*)fn_801E8BAC(n * b->dim, sizeof(*r));

        switch (b->maptype) {
        case 1:
            quantvals = fn_801F3F10(b);
            for (j = 0; j < b->entries; j++) {
                if ((sparsemap && b->lengthlist[j]) || !sparsemap) {
                    float last = 0.f;
                    int indexdiv = 1;
                    for (k = 0; k < b->dim; k++) {
                        int index = (j / indexdiv) % quantvals;
                        float val = b->quantlist[index];
                        val = fn_801F03C8(val) * delta + mindel + last;
                        if (b->q_sequencep) last = val;
                        if (sparsemap)
                            r[sparsemap[count] * b->dim + k] = val;
                        else
                            r[count * b->dim + k] = val;
                        indexdiv *= quantvals;
                    }
                    count++;
                }
            }
            break;
        case 2:
            for (j = 0; j < b->entries; j++) {
                if ((sparsemap && b->lengthlist[j]) || !sparsemap) {
                    float last = 0.f;

                    for (k = 0; k < b->dim; k++) {
                        float val = b->quantlist[j * b->dim + k];
                        val = fn_801F03C8(val) * delta + mindel + last;
                        if (b->q_sequencep) last = val;
                        if (sparsemap)
                            r[sparsemap[count] * b->dim + k] = val;
                        else
                            r[count * b->dim + k] = val;
                    }
                    count++;
                }
            }
            break;
        }

        return r;
    }
    return 0;
}

// vorbis_staticbook_clear
extern "C" void fn_801F4374(static_codebook* b) {
    if (b->allocedp) {
        if (b->quantlist) fn_801E8C68(b->quantlist);
        if (b->lengthlist) fn_801E8C68(b->lengthlist);
        if (b->nearest_tree) {
            fn_801E8C68(b->nearest_tree->ptr0);
            fn_801E8C68(b->nearest_tree->ptr1);
            fn_801E8C68(b->nearest_tree->p);
            fn_801E8C68(b->nearest_tree->q);
            memset(b->nearest_tree, 0, sizeof(*b->nearest_tree));
            fn_801E8C68(b->nearest_tree);
        }
        if (b->thresh_tree) {
            fn_801E8C68(b->thresh_tree->quantthresh);
            fn_801E8C68(b->thresh_tree->quantmap);
            memset(b->thresh_tree, 0, sizeof(*b->thresh_tree));
            fn_801E8C68(b->thresh_tree);
        }

        memset(b, 0, sizeof(*b));
    }
}

// vorbis_staticbook_destroy
extern "C" void fn_801F4460(static_codebook* b) {
    if (b->allocedp) {
        fn_801F4374(b);
        fn_801E8C68(b);
    }
}

// vorbis_book_clear
extern "C" void fn_801F44A0(codebook* b) {
    if (b->valuelist) fn_801E8C68(b->valuelist);
    if (b->codelist) fn_801E8C68(b->codelist);

    if (b->dec_index) fn_801E8C68(b->dec_index);
    if (b->dec_codelengths) fn_801E8C68(b->dec_codelengths);
    if (b->dec_firsttable) fn_801E8C68(b->dec_firsttable);

    memset(b, 0, sizeof(*b));
}

// vorbis_book_init_encode
extern "C" int fn_801F452C(codebook* c, const static_codebook* s) {
    memset(c, 0, sizeof(*c));
    c->c = s;
    c->entries = s->entries;
    c->used_entries = s->entries;
    c->dim = s->dim;
    c->codelist = fn_801F3BF4(s->lengthlist, s->entries, 0);
    c->valuelist = fn_801F4098(s, s->entries, 0);

    return 0;
}

// bitreverse
extern "C" ogg_uint32_t fn_801F45AC(ogg_uint32_t x) {
    x = ((x >> 16) & 0x0000ffffUL) | ((x << 16) & 0xffff0000UL);
    x = ((x >> 8) & 0x00ff00ffUL) | ((x << 8) & 0xff00ff00UL);
    x = ((x >> 4) & 0x0f0f0f0fUL) | ((x << 4) & 0xf0f0f0f0UL);
    x = ((x >> 2) & 0x33333333UL) | ((x << 2) & 0xccccccccUL);
    return ((x >> 1) & 0x55555555UL) | ((x << 1) & 0xaaaaaaaaUL);
}

// sort32a
extern "C" int fn_801F4648(const void* a, const void* b) {
    return (**(ogg_uint32_t**)a > **(ogg_uint32_t**)b) - (**(ogg_uint32_t**)a < **(ogg_uint32_t**)b);
}

// vorbis_book_init_decode
extern "C" int fn_801F4678(codebook* c, const static_codebook* s) {
    int i, j, n = 0, tabn;
    int* sortindex;
    memset(c, 0, sizeof(*c));

    for (i = 0; i < s->entries; i++)
        if (s->lengthlist[i] > 0)
            n++;

    c->entries = s->entries;
    c->used_entries = n;
    c->dim = s->dim;

    {
        ogg_uint32_t* codes = fn_801F3BF4(s->lengthlist, s->entries, c->used_entries);
        ogg_uint32_t** codep = (ogg_uint32_t**)__alloca(sizeof(*codep) * n);

        if (codes == 0) goto err_out;

        for (i = 0; i < n; i++) {
            codes[i] = fn_801F45AC(codes[i]);
            codep[i] = codes + i;
        }

        qsort(codep, n, sizeof(*codep), fn_801F4648);

        sortindex = (int*)__alloca(n * sizeof(*sortindex));
        c->codelist = (ogg_uint32_t*)fn_801E8C00(n * sizeof(*c->codelist));
        for (i = 0; i < n; i++) {
            int position = codep[i] - codes;
            sortindex[position] = i;
        }

        for (i = 0; i < n; i++)
            c->codelist[sortindex[i]] = codes[i];
        fn_801E8C68(codes);
    }

    c->valuelist = fn_801F4098(s, n, sortindex);
    c->dec_index = (int*)fn_801E8C00(n * sizeof(*c->dec_index));

    for (n = 0, i = 0; i < s->entries; i++)
        if (s->lengthlist[i] > 0)
            c->dec_index[sortindex[n++]] = i;

    c->dec_codelengths = (char*)fn_801E8C00(n * sizeof(*c->dec_codelengths));
    for (n = 0, i = 0; i < s->entries; i++)
        if (s->lengthlist[i] > 0)
            c->dec_codelengths[sortindex[n++]] = s->lengthlist[i];

    c->dec_firsttablen = fn_801F3B74(c->used_entries) - 4;
    if (c->dec_firsttablen < 5) c->dec_firsttablen = 5;
    if (c->dec_firsttablen > 8) c->dec_firsttablen = 8;

    tabn = 1 << c->dec_firsttablen;
    c->dec_firsttable = (ogg_uint32_t*)fn_801E8BAC(tabn, sizeof(*c->dec_firsttable));
    c->dec_maxlength = 0;

    for (i = 0; i < n; i++) {
        if (c->dec_maxlength < c->dec_codelengths[i])
            c->dec_maxlength = c->dec_codelengths[i];
        if (c->dec_codelengths[i] <= c->dec_firsttablen) {
            ogg_uint32_t orig = fn_801F45AC(c->codelist[i]);
            for (j = 0; j < (1 << (c->dec_firsttablen - c->dec_codelengths[i])); j++)
                c->dec_firsttable[orig | (j << c->dec_codelengths[i])] = i + 1;
        }
    }

    {
        ogg_uint32_t mask = 0xfffffffeUL << (31 - c->dec_firsttablen);
        long lo = 0, hi = 0;

        for (i = 0; i < tabn; i++) {
            ogg_uint32_t word = i << (32 - c->dec_firsttablen);
            if (c->dec_firsttable[fn_801F45AC(word)] == 0) {
                while ((lo + 1) < n && c->codelist[lo + 1] <= word) lo++;
                while (hi < n && word >= (c->codelist[hi] & mask)) hi++;

                {
                    unsigned long loval = lo;
                    unsigned long hival = n - hi;

                    if (loval > 0x7fff) loval = 0x7fff;
                    if (hival > 0x7fff) hival = 0x7fff;
                    c->dec_firsttable[fn_801F45AC(word)] = 0x80000000UL | (loval << 15) | hival;
                }
            }
        }
    }

    return 0;
err_out:
    fn_801F44A0(c);
    return -1;
}

// smallft.c: drfti1 (ntryh = lbl_80456250, tpi = lbl_8054D1D0 in the original data)

extern "C" void fn_801F4D24(int n, float* wa, int* ifac) {
    static int ntryh[4] = { 4, 2, 3, 5 };
    static float tpi = 6.28318530717958648f;
    float arg, argh, argld, fi;
    int ntry = 0, i, j = -1;
    int k1, l1, l2, ib;
    int ld, ii, ip, is, nq, nr;
    int ido, ipm, nfm1;
    int nl = n;
    int nf = 0;

L101:
    j++;
    if (j < 4)
        ntry = ntryh[j];
    else
        ntry += 2;

L104:
    nq = nl / ntry;
    nr = nl - ntry * nq;
    if (nr != 0) goto L101;

    nf++;
    ifac[nf + 1] = ntry;
    nl = nq;
    if (ntry != 2) goto L107;
    if (nf == 1) goto L107;

    for (i = 1; i < nf; i++) {
        ib = nf - i + 1;
        ifac[ib + 1] = ifac[ib];
    }
    ifac[2] = 2;

L107:
    if (nl != 1) goto L104;
    ifac[0] = n;
    ifac[1] = nf;
    argh = tpi / n;
    is = 0;
    nfm1 = nf - 1;
    l1 = 1;

    if (nfm1 == 0) return;

    for (k1 = 0; k1 < nfm1; k1++) {
        ip = ifac[k1 + 2];
        ld = 0;
        l2 = l1 * ip;
        ido = n / l2;
        ipm = ip - 1;

        for (j = 0; j < ipm; j++) {
            ld += l1;
            i = is;
            argld = (float)ld * argh;
            fi = 0.f;
            for (ii = 2; ii < ido; ii += 2) {
                fi += 1.f;
                arg = fi * argld;
                wa[i++] = cos(arg);
                wa[i++] = sin(arg);
            }
            is += ido;
        }
        l1 = l2;
    }
}

// fdrffti
extern "C" void fn_801F50F0(int n, float* wsave, int* ifac) {
    if (n == 1) return;
    fn_801F4D24(n, wsave + n, ifac);
}

// dradf2
extern "C" void fn_801F5108(int ido, int l1, float* cc, float* ch, float* wa1) {
    int i, k;
    float ti2, tr2;
    int t0, t1, t2, t3, t4, t5, t6;

    t1 = 0;
    t0 = (t2 = l1 * ido);
    t3 = ido << 1;
    for (k = 0; k < l1; k++) {
        ch[t1 << 1] = cc[t1] + cc[t2];
        ch[(t1 << 1) + t3 - 1] = cc[t1] - cc[t2];
        t1 += ido;
        t2 += ido;
    }

    if (ido < 2) return;
    if (ido == 2) goto L105;

    t1 = 0;
    t2 = t0;
    for (k = 0; k < l1; k++) {
        t3 = t2;
        t4 = (t1 << 1) + (ido << 1);
        t5 = t1;
        t6 = t1 + t1;
        for (i = 2; i < ido; i += 2) {
            t3 += 2;
            t4 -= 2;
            t5 += 2;
            t6 += 2;
            tr2 = wa1[i - 2] * cc[t3 - 1] + wa1[i - 1] * cc[t3];
            ti2 = wa1[i - 2] * cc[t3] - wa1[i - 1] * cc[t3 - 1];
            ch[t6] = cc[t5] + ti2;
            ch[t4] = ti2 - cc[t5];
            ch[t6 - 1] = cc[t5 - 1] + tr2;
            ch[t4 - 1] = cc[t5 - 1] - tr2;
        }
        t1 += ido;
        t2 += ido;
    }

    if (ido % 2 == 1) return;

L105:
    t3 = (t2 = (t1 = ido) - 1);
    t2 += t0;
    for (k = 0; k < l1; k++) {
        ch[t1] = -cc[t2];
        ch[t1 - 1] = cc[t3];
        t1 += ido << 1;
        t2 += ido;
        t3 += ido;
    }
}
