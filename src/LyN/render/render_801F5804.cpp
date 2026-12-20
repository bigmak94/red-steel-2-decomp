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

// dradf4 (libvorbis 1.2 smallft.c, non-const statics): real forward radix-4 pass.
extern "C" void fn_801F5804(long ido, long l1, float* cc, float* ch, float* wa1, float* wa2, float* wa3) {
    static float hsqt2 = .70710678118654752f;
    long i, k, t0, t1, t2, t3, t4, t5, t6;
    float ci2, ci3, ci4, cr2, cr3, cr4, ti1, ti2, ti3, ti4, tr1, tr2, tr3, tr4;
    t0 = l1 * ido;

    t1 = t0;
    t4 = t1 << 1;
    t2 = t1 + (t1 << 1);
    t3 = 0;

    for (k = 0; k < l1; k++) {
        tr1 = cc[t1] + cc[t2];
        tr2 = cc[t3] + cc[t4];

        ch[t5 = t3 << 2] = tr1 + tr2;
        ch[(ido << 2) + t5 - 1] = tr2 - tr1;
        t5 += (ido << 1);
        t6 = t5 - 1;   // libvorbis: ch[(t5+=(ido<<1))-1] (C rvalue; the C++ form folds the -1)
        ch[t6] = cc[t3] - cc[t4];
        ch[t5] = cc[t2] - cc[t1];

        t1 += ido;
        t2 += ido;
        t3 += ido;
        t4 += ido;
    }

    if (ido < 2) return;
    if (ido == 2) goto L105;

    t1 = 0;
    for (k = 0; k < l1; k++) {
        t2 = t1;
        t4 = t1 << 2;
        t5 = (t6 = ido << 1) + t4;
        for (i = 2; i < ido; i += 2) {
            t3 = (t2 += 2);
            t4 += 2;
            t5 -= 2;

            t3 += t0;
            cr2 = wa1[i - 2] * cc[t3 - 1] + wa1[i - 1] * cc[t3];
            ci2 = wa1[i - 2] * cc[t3] - wa1[i - 1] * cc[t3 - 1];
            t3 += t0;
            cr3 = wa2[i - 2] * cc[t3 - 1] + wa2[i - 1] * cc[t3];
            ci3 = wa2[i - 2] * cc[t3] - wa2[i - 1] * cc[t3 - 1];
            t3 += t0;
            cr4 = wa3[i - 2] * cc[t3 - 1] + wa3[i - 1] * cc[t3];
            ci4 = wa3[i - 2] * cc[t3] - wa3[i - 1] * cc[t3 - 1];

            tr1 = cr2 + cr4;
            tr4 = cr4 - cr2;
            ti1 = ci2 + ci4;
            ti4 = ci2 - ci4;

            ti2 = cc[t2] + ci3;
            ti3 = cc[t2] - ci3;
            tr2 = cc[t2 - 1] + cr3;
            tr3 = cc[t2 - 1] - cr3;

            ch[t4 - 1] = tr1 + tr2;
            ch[t4] = ti1 + ti2;

            ch[t5 - 1] = tr3 - ti4;
            ch[t5] = tr4 - ti3;

            ch[t4 + t6 - 1] = ti4 + tr3;
            ch[t4 + t6] = tr4 + ti3;

            ch[t5 + t6 - 1] = tr2 - tr1;
            ch[t5 + t6] = ti1 - ti2;
        }
        t1 += ido;
    }
    if (ido & 1) return;

L105:
    t2 = (t1 = t0 + ido - 1) + (t0 << 1);
    t3 = ido << 2;
    t4 = ido;
    t5 = ido << 1;
    t6 = ido;

    for (k = 0; k < l1; k++) {
        ti1 = -hsqt2 * (cc[t1] + cc[t2]);
        tr1 = hsqt2 * (cc[t1] - cc[t2]);

        ch[t4 - 1] = tr1 + cc[t6 - 1];
        ch[t4 + t5 - 1] = cc[t6 - 1] - tr1;

        ch[t4] = ti1 - cc[t1 + t0];
        ch[t4 + t5] = ti1 + cc[t1 + t0];

        t1 += ido;
        t2 += ido;
        t4 += t3;
        t6 += ido;
    }
}

// dradfg (libvorbis 1.2 smallft.c, verbatim apart from the counter of the L119 loop): general-radix forward pass.
extern "C" double cos(double);
extern "C" double sin(double);
extern "C" void fn_801F5D78(long ido, long ip, long l1, long idl1, float* cc, float* c1, float* c2,
                            float* ch, float* ch2, float* wa){

  static float tpi=6.283185307179586f;
  int idij,ipph,i,j,k,l,ic,ik,is;
  int t0,t1,t2,t3,t4,t5,t6,t7,t8,t9,t10;
  float dc2,ai1,ai2,ar1,ar2,ds2;
  int nbd;
  float dcp,arg,dsp,ar1h,ar2h;
  int idp2,ipp2;

  arg=tpi/(float)ip;
  dcp=cos(arg);
  dsp=sin(arg);
  ipph=(ip+1)>>1;
  ipp2=ip;
  idp2=ido;
  nbd=(ido-1)>>1;
  t0=l1*ido;
  t10=ip*ido;

  if(ido==1)goto L119;
  for(ik=0;ik<idl1;ik++)ch2[ik]=c2[ik];

  t1=0;
  for(j=1;j<ip;j++){
    t1+=t0;
    t2=t1;
    for(k=0;k<l1;k++){
      ch[t2]=c1[t2];
      t2+=ido;
    }
  }

  is=-ido;
  t1=0;
  if(nbd>l1){
    for(j=1;j<ip;j++){
      t1+=t0;
      is+=ido;
      t2= -ido+t1;
      for(k=0;k<l1;k++){
        idij=is-1;
        t2+=ido;
        t3=t2;
        for(i=2;i<ido;i+=2){
          idij+=2;
          t3+=2;
          ch[t3-1]=wa[idij-1]*c1[t3-1]+wa[idij]*c1[t3];
          ch[t3]=wa[idij-1]*c1[t3]-wa[idij]*c1[t3-1];
        }
      }
    }
  }else{

    for(j=1;j<ip;j++){
      is+=ido;
      idij=is-1;
      t1+=t0;
      t2=t1;
      for(i=2;i<ido;i+=2){
        idij+=2;
        t2+=2;
        t3=t2;
        for(k=0;k<l1;k++){
          ch[t3-1]=wa[idij-1]*c1[t3-1]+wa[idij]*c1[t3];
          ch[t3]=wa[idij-1]*c1[t3]-wa[idij]*c1[t3-1];
          t3+=ido;
        }
      }
    }
  }

  t1=0;
  t2=ipp2*t0;
  if(nbd<l1){
    for(j=1;j<ipph;j++){
      t1+=t0;
      t2-=t0;
      t3=t1;
      t4=t2;
      for(i=2;i<ido;i+=2){
        t3+=2;
        t4+=2;
        t5=t3-ido;
        t6=t4-ido;
        for(k=0;k<l1;k++){
          t5+=ido;
          t6+=ido;
          c1[t5-1]=ch[t5-1]+ch[t6-1];
          c1[t6-1]=ch[t5]-ch[t6];
          c1[t5]=ch[t5]+ch[t6];
          c1[t6]=ch[t6-1]-ch[t5-1];
        }
      }
    }
  }else{
    for(j=1;j<ipph;j++){
      t1+=t0;
      t2-=t0;
      t3=t1;
      t4=t2;
      for(k=0;k<l1;k++){
        t5=t3;
        t6=t4;
        for(i=2;i<ido;i+=2){
          t5+=2;
          t6+=2;
          c1[t5-1]=ch[t5-1]+ch[t6-1];
          c1[t6-1]=ch[t5]-ch[t6];
          c1[t5]=ch[t5]+ch[t6];
          c1[t6]=ch[t6-1]-ch[t5-1];
        }
        t3+=ido;
        t4+=ido;
      }
    }
  }

L119:
  for(ik=0;ik<idl1;ik++)c2[ik]=ch2[ik];

  t1=0;
  t2=ipp2*idl1;
  for(i=1;i<ipph;i++){   /* libvorbis: j (the counter is free here; i gives the original spill slots) */
    t1+=t0;
    t2-=t0;
    t3=t1-ido;
    t4=t2-ido;
    for(k=0;k<l1;k++){
      t3+=ido;
      t4+=ido;
      c1[t3]=ch[t3]+ch[t4];
      c1[t4]=ch[t4]-ch[t3];
    }
  }

  ar1=1.f;
  ai1=0.f;
  t1=0;
  t2=ipp2*idl1;
  t3=(ip-1)*idl1;
  for(l=1;l<ipph;l++){
    t1+=idl1;
    t2-=idl1;
    ar1h=dcp*ar1-dsp*ai1;
    ai1=dcp*ai1+dsp*ar1;
    ar1=ar1h;
    t4=t1;
    t5=t2;
    t6=t3;
    t7=idl1;

    for(ik=0;ik<idl1;ik++){
      ch2[t4++]=c2[ik]+ar1*c2[t7++];
      ch2[t5++]=ai1*c2[t6++];
    }

    dc2=ar1;
    ds2=ai1;
    ar2=ar1;
    ai2=ai1;

    t4=idl1;
    t5=(ipp2-1)*idl1;
    for(j=2;j<ipph;j++){
      t4+=idl1;
      t5-=idl1;

      ar2h=dc2*ar2-ds2*ai2;
      ai2=dc2*ai2+ds2*ar2;
      ar2=ar2h;

      t6=t1;
      t7=t2;
      t8=t4;
      t9=t5;
      for(ik=0;ik<idl1;ik++){
        ch2[t6++]+=ar2*c2[t8++];
        ch2[t7++]+=ai2*c2[t9++];
      }
    }
  }

  t1=0;
  for(j=1;j<ipph;j++){
    t1+=idl1;
    t2=t1;
    for(ik=0;ik<idl1;ik++)ch2[ik]+=c2[t2++];
  }

  if(ido<l1)goto L132;

  t1=0;
  t2=0;
  for(k=0;k<l1;k++){
    t3=t1;
    t4=t2;
    for(i=0;i<ido;i++)cc[t4++]=ch[t3++];
    t1+=ido;
    t2+=t10;
  }

  goto L135;

 L132:
  for(i=0;i<ido;i++){
    t1=i;
    t2=i;
    for(k=0;k<l1;k++){
      cc[t2]=ch[t1];
      t1+=ido;
      t2+=t10;
    }
  }

 L135:
  t1=0;
  t2=ido<<1;
  t3=0;
  t4=ipp2*t0;
  for(j=1;j<ipph;j++){

    t1+=t2;
    t3+=t0;
    t4-=t0;

    t5=t1;
    t6=t3;
    t7=t4;

    for(k=0;k<l1;k++){
      cc[t5-1]=ch[t6];
      cc[t5]=ch[t7];
      t5+=t10;
      t6+=ido;
      t7+=ido;
    }
  }

  if(ido==1)return;
  if(nbd<l1)goto L141;

  t1=-ido;
  t3=0;
  t4=0;
  t5=ipp2*t0;
  for(j=1;j<ipph;j++){
    t1+=t2;
    t3+=t2;
    t4+=t0;
    t5-=t0;
    t6=t1;
    t7=t3;
    t8=t4;
    t9=t5;
    for(k=0;k<l1;k++){
      for(i=2;i<ido;i+=2){
        ic=idp2-i;
        cc[i+t7-1]=ch[i+t8-1]+ch[i+t9-1];
        cc[ic+t6-1]=ch[i+t8-1]-ch[i+t9-1];
        cc[i+t7]=ch[i+t8]+ch[i+t9];
        cc[ic+t6]=ch[i+t9]-ch[i+t8];
      }
      t6+=t10;
      t7+=t10;
      t8+=ido;
      t9+=ido;
    }
  }
  return;

 L141:

  t1=-ido;
  t3=0;
  t4=0;
  t5=ipp2*t0;
  for(j=1;j<ipph;j++){
    t1+=t2;
    t3+=t2;
    t4+=t0;
    t5-=t0;
    for(i=2;i<ido;i+=2){
      t6=idp2+t1-i;
      t7=i+t3;
      t8=i+t4;
      t9=i+t5;
      for(k=0;k<l1;k++){
        cc[t7-1]=ch[t8-1]+ch[t9-1];
        cc[t6-1]=ch[t8-1]-ch[t9-1];
        cc[t7]=ch[t8]+ch[t9];
        cc[t6]=ch[t9]-ch[t8];
        t6+=t10;
        t7+=t10;
        t8+=ido;
        t9+=ido;
      }
    }
  }
}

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
extern "C" void fn_801FB6E0(void* vb);                                // _vorbis_block_ripcord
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
extern "C" long fn_801F7EC8(vorbis_block_* vb, ogg_packet_* op) {
    vorbis_info_* vi = vb->vd->vi;
    private_state_* b = (private_state_*)vb->vd->backend_state;
    codec_setup_* ci = vi->codec_setup;
    char* opb = vb->opb;
    long mode;
    long i;
    long mapping;
    fn_801FB6E0(vb);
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
extern "C" long fn_801F806C(vorbis_block_* vb, ogg_packet_* op) {
    private_state_* b = (private_state_*)vb->vd->backend_state;
    vorbis_info_* vi = vb->vd->vi;
    codec_setup_* ci = vi->codec_setup;
    char* opb = vb->opb;
    long mode;
    fn_801FB6E0(vb);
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
extern "C" long fn_801F8F40(OggVF_* vf);                   // _open_seekable2
extern "C" long fn_801F9A78(OggVF_* vf, long long pos);                 // ov_raw_seek
struct ogg_page_ { unsigned char* header; long header_len; unsigned char* body; long body_len; };
extern "C" long fn_801F97F8(OggVF_* vf);                            // ov_clear body

// _bisect_forward_serialno (libvorbis vorbisfile.c): binary search for the end of the link run of serialno between
// begin and end. Args: vf, r5:r6 first (stored as offsets[setp]), r7:r8 begin, r9:r10 end, stack serialno, setp.
// Found link start begin is stored as offsets[setp+1] when no further link follows; otherwise recurses.
extern "C" long fn_801F8654(OggVF_* vf, long long begin, long long searched, long long end, long currentno, long m) {
    long long endsearched = end;
    long long next = end;
    ogg_page_ og;
    long long ret;

    while (searched < endsearched) {
        long long bisect;

        if (endsearched - searched < 0x2134) {
            bisect = searched;
        } else {
            bisect = (searched + endsearched) / 2;
        }

        fn_801F82F8(vf, bisect);
        ret = fn_801F8368(vf, &og, -1);
        if (ret == -128) return -128;
        if (ret < 0 || fn_801EC354(&og) != currentno) {
            endsearched = bisect;
            if (ret >= 0) next = ret;
        } else {
            searched = ret + og.header_len + og.body_len;
        }
    }

    fn_801F82F8(vf, next);
    ret = fn_801F8368(vf, &og, -1);
    if (ret == -128) return -128;

    if (searched >= end || ret < 0) {
        vf->links = m + 1;
        vf->offsets = (long long*)fn_801E8C00((vf->links + 1) * sizeof(*vf->offsets));
        vf->serialnos = (long*)fn_801E8C00(vf->links * sizeof(*vf->serialnos));
        vf->offsets[m + 1] = searched;
    } else {
        ret = fn_801F8654(vf, next, vf->offset, end, fn_801EC354(&og), m + 1);
        if (ret == -128) return -128;
    }

    vf->offsets[m] = begin;
    vf->serialnos[m] = currentno;
    return 0;
}

// _fetch_headers (libvorbis): read the first link's three header packets through vorbis_synthesis_headerin
extern "C" long fn_80201708(void* vi, void* vc, void* op);         // vorbis_synthesis_headerin
extern "C" void fn_80200F38(void* vi);                              // vorbis_info_init
extern "C" void fn_80200E58(void* vc);                              // vorbis_comment_init
extern "C" long fn_801F8950(OggVF_* vf, void* vi, void* vc, long* serialno, void* og_ptr) {
    ogg_page_ og;
    ogg_packet_ op;
    long i, ret;
    if (og_ptr == 0) {
        long long llret = fn_801F8368(vf, &og, 0x2134);
        if (llret == -128) return -128;
        if (llret < 0) return -132;
        og_ptr = &og;
    }
    fn_801ED050(vf->os, fn_801EC354(og_ptr));
    if (serialno != 0) *serialno = *(long*)(vf->os + 0x14e);
    vf->ready_state = 3;
    fn_80200F38(vi);
    fn_80200E58(vc);
    i = 0;
    while (i < 3) {
        fn_801ECC78(vf->os, og_ptr);
        while (i < 3) {
            long result = fn_801ED1E4(vf->os, &op);
            if (result == 0) break;
            if (result == -1) {
                ret = -133;
                goto bail_header;
            }
            if ((ret = fn_80201708(vi, vc, &op))) {
                goto bail_header;
            }
            i++;
        }
        if (i < 3)
            if (fn_801F8368(vf, og_ptr, 0x2134) < 0) {
                ret = -133;
                goto bail_header;
            }
    }
    return 0;
bail_header:
    fn_80200F7C(vi);
    fn_80200E64(vc);
    vf->ready_state = 2;
    return ret;
}

// _prefetch_all_headers (libvorbis 1.1 vorbisfile.c, transcribed): grow vi/vc, allocate dataoffsets/pcmlengths,
// then per link: seek, fetch headers, pcmlengths[2i] = first granulepos minus the summed block sizes, and
// pcmlengths[2i+1] = granulepos of the link's last page minus pcmlengths[2i].
// Matches with the pcmlengths index written as i << 1: with i * 2 the shifts fold and the pcmlengths and vc
// induction variables merge.
struct vorbis_comment_ { char** user_comments; long* comment_lengths; long comments; char* vendor; };
extern "C" void fn_801F8B08(OggVF_* vf, long long dataoffset) {
    ogg_page_ og;
    long i;
    long long ret;

    vf->vi = fn_801E8C54(vf->vi, vf->links * sizeof(vorbis_info_));
    vf->vc = fn_801E8C54(vf->vc, vf->links * sizeof(vorbis_comment_));
    vf->dataoffsets = (long long*)fn_801E8C00(vf->links * sizeof(*vf->dataoffsets));
    vf->pcmlengths = (long long*)fn_801E8C00(vf->links * 2 * sizeof(*vf->pcmlengths));

    for (i = 0; i < vf->links; i++) {
        if (i == 0) {
            vf->dataoffsets[i] = dataoffset;
            fn_801F82F8(vf, dataoffset);
        } else {
            fn_801F82F8(vf, vf->offsets[i]);
            if (fn_801F8950(vf, (vorbis_info_*)vf->vi + i, (vorbis_comment_*)vf->vc + i, 0, 0) < 0) {
                vf->dataoffsets[i] = -1;
            } else {
                vf->dataoffsets[i] = vf->offset;
            }
        }

        if (vf->dataoffsets[i] != -1) {
            long long accumulated = 0;
            long lastblock = -1;
            long result;

            fn_801ED050(vf->os, vf->serialnos[i]);

            while (1) {
                ogg_packet_ op;

                ret = fn_801F8368(vf, &og, -1);
                if (ret < 0) break;
                if (fn_801EC354(&og) != vf->serialnos[i]) break;

                fn_801ECC78(vf->os, &og);
                while ((result = fn_801ED1E4(vf->os, &op))) {
                    if (result > 0) {
                        long thisblock = fn_801F818C((vorbis_info_*)vf->vi + i, &op);
                        if (lastblock != -1) accumulated += (lastblock + thisblock) >> 2;
                        lastblock = thisblock;
                    }
                }

                if (fn_801EC280(&og) != -1) {
                    accumulated = fn_801EC280(&og) - accumulated;
                    break;
                }
            }

            if (accumulated < 0) accumulated = 0;
            vf->pcmlengths[i << 1] = accumulated;
        }

        {
            long long end = vf->offsets[i + 1];
            fn_801F82F8(vf, end);

            while (1) {
                ret = fn_801F84C4(vf, &og);
                if (ret < 0) {
                    fn_80200F7C((vorbis_info_*)vf->vi + i);
                    fn_80200E64((vorbis_comment_*)vf->vc + i);
                    break;
                }
                if (fn_801EC280(&og) != -1) {
                    vf->pcmlengths[(i << 1) + 1] = fn_801EC280(&og) - vf->pcmlengths[i << 1];
                    break;
                }
                vf->offset = ret;
            }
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
extern "C" long fn_801F8F40(OggVF_* vf) {
    long serialno;
    long long offset;
    long long end;
    ogg_page_ og;
    serialno = vf->current_serialno;
    offset = vf->offset;
    vf->seek_func(vf->datasource, 0, 2);
    vf->offset = vf->end = vf->tell_func(vf->datasource);
    end = fn_801F84C4(vf, &og);
    if (end < 0) return (long)end;
    if (serialno != fn_801EC354(&og)) {
        if (fn_801F8654(vf, 0, 0, end + 1, serialno, 0) < 0) return -128;
    } else {
        if (fn_801F8654(vf, 0, end, end + 1, serialno, 0) != 0) return -128;
    }
    fn_801F8B08(vf, offset);
    return fn_801F9A78(vf, 0);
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
// Matches with the pcmlengths indexes written as link << 1 and (i << 1) + 1 (see fn_801F8B08).
extern "C" long fn_801FCF00(void* vd, void* pcm);
extern "C" void fn_801FBF50(void* vd, void* vb);
extern "C" long fn_801F90DC(OggVF_* vf, ogg_packet_* op_in, long readp, long spanp) {
    ogg_page_ og;

    while (1) {
        if (vf->ready_state == 4) {
            while (1) {
                ogg_packet_ op;
                ogg_packet_* op_ptr = (op_in ? op_in : &op);
                long result = fn_801ED1E4(vf->os, op_ptr);
                long long granulepos;

                op_in = 0;
                if (result == -1) return -3;
                if (result > 0) {
                    granulepos = op_ptr->granulepos;
                    if (!fn_801F7EC8((vorbis_block_*)vf->vb, op_ptr)) {
                        {
                            long oldsamples = fn_801FCF00(vf->vd, 0);
                            if (oldsamples) return -129;

                            fn_801FBF50(vf->vd, vf->vb);
                            vf->samptrack += fn_801FCF00(vf->vd, 0) - oldsamples;
                            vf->bittrack += op_ptr->bytes * 8;
                        }

                        if (granulepos != -1 && !op_ptr->e_o_s) {
                            long link = (vf->seekable ? vf->current_link : 0);
                            long i, samples;

                            if (vf->seekable && link > 0) granulepos -= vf->pcmlengths[link << 1];
                            if (granulepos < 0) granulepos = 0;

                            samples = fn_801FCF00(vf->vd, 0);

                            granulepos -= samples;
                            for (i = 0; i < link; i++) granulepos += vf->pcmlengths[(i << 1) + 1];
                            vf->pcm_offset = granulepos;
                        }
                        return 1;
                    }
                } else
                    break;
            }
        }

        if (vf->ready_state >= 2) {
            long long ret;
            if (!readp) return 0;
            if ((ret = fn_801F8368(vf, &og, -1)) < 0) {
                return -2;
            }

            vf->bittrack += og.header_len * 8;

            if (vf->ready_state == 4) {
                if (vf->current_serialno != fn_801EC354(&og)) {
                    if (!spanp) return -2;

                    fn_801F909C(vf);

                    if (!vf->seekable) {
                        fn_80200F7C(vf->vi);
                        fn_80200E64(vf->vc);
                    }
                }
            }
        }

        if (vf->ready_state != 4) {
            long link;

            if (vf->ready_state < 3) {
                if (vf->seekable) {
                    vf->current_serialno = fn_801EC354(&og);

                    for (link = 0; link < vf->links; link++)
                        if (vf->serialnos[link] == vf->current_serialno) break;
                    if (link == vf->links) return -137;

                    vf->current_link = link;

                    fn_801ED050(vf->os, vf->current_serialno);
                    vf->ready_state = 3;

                } else {
                    long ret = fn_801F8950(vf, vf->vi, vf->vc, &vf->current_serialno, &og);
                    if (ret) return ret;
                    vf->current_link++;
                    link = 0;
                }
            }

            {
                long ret = fn_801F8E84(vf);
                if (ret < 0) return ret;
            }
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

// NONMATCHING: 99.8% logic verified; original is "vf->callbacks = callbacks" (by-value struct, 4 loads then 4 stores);
// a struct copy here gives an out-of-line __as__ (dont_inline) or paired copies; the locals match the loads and
// registers, only the order of the 4 callback stores differs (the scheduler hoists the tell_func store)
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
        void *tl, *cl, *sk, *rd;
        rd = (void*)cb->read_func;
        sk = (void*)cb->seek_func;
        cl = (void*)cb->close_func;
        tl = (void*)cb->tell_func;
        vf->datasource = f;
        vf->seek_func = (long (*)(void*, long long, long))sk;
        vf->close_func = (long (*)(void*))cl;
        vf->read_func = (long (*)(void*, unsigned long, unsigned long, void*))rd;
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

