/* The Graphics Synthesizer (Sony's libgraph). */
#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "types.h"

/* Pixel formats. */
enum
{
    SCE_GS_PSMCT32 = 0,
    SCE_GS_PSMCT24 = 1,
    SCE_GS_PSMCT16 = 2,
    SCE_GS_PSMCT16S = 10,
    SCE_GS_PSMT8 = 19,
    SCE_GS_PSMT4 = 20,
    SCE_GS_PSMT8H = 27,
    SCE_GS_PSMT4HL = 36,
    SCE_GS_PSMT4HH = 44,
    SCE_GS_PSMZ32 = 48,
    SCE_GS_PSMZ24 = 49,
    SCE_GS_PSMZ16 = 50,
    SCE_GS_PSMZ16S = 58
};

/* The video modes of sceGsResetGraph(). */
enum
{
    SCE_GS_NOINTERLACE = 0,
    SCE_GS_INTERLACE = 1
};
enum
{
    SCE_GS_NTSC = 2,
    SCE_GS_PAL = 3
};
enum
{
    SCE_GS_FIELD = 0,
    SCE_GS_FRAME = 1
};

/* The upper left corner of the screen in GS coordinates: 512 x 224 pixels around 2048, 2048. */
#define SCREEN_LEFT 1792
#define SCREEN_TOP 1936
#define SCREEN_WIDTH 512
#define SCREEN_HEIGHT 224

/* GS register numbers, as used in GIF packets. */
enum
{
    SCE_GS_PRIM = 0x00,
    SCE_GS_RGBAQ = 0x01,
    SCE_GS_UV = 0x03,
    SCE_GS_XYZ2 = 0x05,  /* a vertex that completes a primitive */
    SCE_GS_XYZ3 = 0x0D,  /* a vertex that does not draw */
    SCE_GS_XYOFFSET_2 = 0x19,
    SCE_GS_TEXA = 0x3B,
    SCE_GS_SCISSOR_2 = 0x41,
    SCE_GS_COLCLAMP = 0x46,
    SCE_GS_FRAME_2 = 0x4D,
    SCE_GS_CLAMP_1 = 0x08,
    SCE_GS_CLAMP_2 = 0x09,
    SCE_GS_TEX0_1 = 0x06,
    SCE_GS_TEX1_1 = 0x14,
    SCE_GS_TEXCLUT = 0x1C,
    SCE_GS_ALPHA_1 = 0x42,
    SCE_GS_TEST_1 = 0x47,
    SCE_GS_ZBUF_1 = 0x4E,
    SCE_GS_TEX0_2 = 0x07,
    SCE_GS_TEX1_2 = 0x15,
    SCE_GS_FOGCOL = 0x3D,
    SCE_GS_TEXFLUSH = 0x3F,
    SCE_GS_ALPHA_2 = 0x43,
    SCE_GS_TEST_2 = 0x48,
    SCE_GS_ZBUF_2 = 0x4F,
    SCE_GS_BITBLTBUF = 0x50,
    SCE_GS_TRXPOS = 0x51,
    SCE_GS_TRXREG = 0x52,
    SCE_GS_TRXDIR = 0x53
};

/* The GS registers TEX0 and TEX1. */
typedef struct sceGsTex0
{
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
} sceGsTex0;

typedef struct sceGsTex1
{
    u64 LCM : 1;
    u64 pad01 : 1;
    u64 MXL : 3;
    u64 MMAG : 1;
    u64 MMIN : 3;
    u64 MTBA : 1;
    u64 pad10 : 9;
    u64 L : 2;
    u64 pad21 : 11;
    u64 K : 12;
    u64 pad44 : 20;
} sceGsTex1;

/* A register number and its value in a GIF packet (address + data). */
typedef struct sceGifPackAd
{
    u64 DATA;
    u64 ADDR;
} sceGifPackAd;

/* The register descriptors of a GIF tag, one hexadecimal digit each; the first one is the lowest. */
enum
{
    SCE_GIF_REG_PRIM = 0x0,
    SCE_GIF_REG_RGBAQ = 0x1,
    SCE_GIF_REG_ST = 0x2,
    SCE_GIF_REG_UV = 0x3,
    SCE_GIF_REG_XYZF2 = 0x4,
    SCE_GIF_REG_XYZ2 = 0x5,
    SCE_GIF_REG_TEX0_2 = 0x7,
    SCE_GIF_REG_AD = 0xE
};

/* The type of the primitive: the field PRIM of the register PRIM. */
enum
{
    SCE_GS_PRIM_POINT = 0,
    SCE_GS_PRIM_LINE = 1,
    SCE_GS_PRIM_LINESTRIP = 2,
    SCE_GS_PRIM_TRISTRIP = 4,
    SCE_GS_PRIM_TRIFAN = 5,
    SCE_GS_PRIM_SPRITE = 6
};

/* The fields A to D of the register ALPHA: colour = (A - B) * C + D. */
enum
{
    SCE_GS_ALPHA_CS = 0, /* A, B, D: the source colour, the colour in the frame buffer, or 0 */
    SCE_GS_ALPHA_CD = 1,
    SCE_GS_ALPHA_ZERO = 2,
    SCE_GS_ALPHA_AS = 0, /* C: the source alpha, the alpha in the frame buffer, or the field FIX (0x80 = 1) */
    SCE_GS_ALPHA_AD = 1,
    SCE_GS_ALPHA_FIX = 2
};

/* The fields ATST and ZTST of the register TEST: the alpha test and the depth test. */
enum
{
    SCE_GS_ALPHA_NEVER = 0,
    SCE_GS_ALPHA_GEQUAL = 5,
    SCE_GS_ALPHA_GREATER = 6
};
enum
{
    SCE_GS_DEPTH_NEVER = 0,
    SCE_GS_DEPTH_ALWAYS = 1,
    SCE_GS_DEPTH_GEQUAL = 2,
    SCE_GS_DEPTH_GREATER = 3
};

/* The fields WMS and WMT of the register CLAMP: what happens outside of the texture. */
enum
{
    SCE_GS_REPEAT = 0,
    SCE_GS_CLAMP = 1,
    SCE_GS_REGION_CLAMP = 2,
    SCE_GS_REGION_REPEAT = 3
};

/* The fields MMAG and MMIN of the register TEX1. */
enum
{
    SCE_GS_NEAREST = 0,
    SCE_GS_LINEAR = 1,
    SCE_GS_LINEAR_MIPMAP_NEAREST = 4, /* only MMIN: from the nearest one of the smaller copies of the texture, */
    SCE_GS_LINEAR_MIPMAP_LINEAR = 5   /* or from the two nearest ones, mixed */
};

/* The field TFX of the register TEX0: the texture multiplied by the vertex colour, or the texture alone. */
enum
{
    SCE_GS_MODULATE = 0,
    SCE_GS_DECAL = 1
};

/* Values of the registers. */
/* The second half of a GIF tag: the registers of one loop, SCE_GIF_REG_.., four bits each, starting with the lowest bits. */
#define GIF_REGS_AD2 0xEE
#define GIF_REGS_AD3 0xEEE
#define GIF_REGS_AD4 0xEEEE
#define GIF_REGS_AD7 0xEEEEEEE
#define GIF_REGS_AD8 0xEEEEEEEE
#define GIF_REGS_F1 0x41 /* vertices in one colour: colour, position */
#define GIF_REGS_F2 0x4141
#define GIF_REGS_F3 0x414141
#define GIF_REGS_F4 0x41414141
#define GIF_REGS_FT2 0x412412           /* two textured vertices: s and t, colour, position */
#define GIF_REGS_FT4 0x412412412412L    /* four textured vertices: s and t, colour, position */
#define GIF_REGS_FT4_UV 0x413413413413L /* the same with texture coordinates in pixels */
#define GIF_REGS_FT_FAN6 0x42424242412412L /* a textured fan of six vertices; the last four keep the colour */
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg)                                                        \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | ((u64)(flg) << 58) | \
     ((u64)(nreg) << 60))
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                       \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) |            \
     ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv)                                             \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | ((u64)(minv) << 24) | \
     ((u64)(maxv) << 34))
/* The field CLD of TEX0: when the palette is loaded. */
enum
{
    CLD_LOAD = 1, /* always */
    CLD_CBP0 = 4, /* when its address is not the one in the register CBP0 */
    CLD_CBP1 = 5
};

#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                    \
    ((u64)(ate) | ((u64)(atst) << 1) | ((u64)(aref) << 4) | ((u64)(afail) << 12) | ((u64)(date) << 14) | \
     ((u64)(datm) << 15) | ((u64)(zte) << 16) | ((u64)(ztst) << 17))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k)                                               \
    ((u64)(lcm) | ((u64)(mxl) << 2) | ((u64)(mmag) << 5) | ((u64)(mmin) << 6) | ((u64)(mtba) << 9) | \
     ((u64)(l) << 19) | ((u64)(k) << 32))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))
#define SCE_GS_SET_TEXCLUT(cbw, cou, cov) ((u64)(cbw) | ((u64)(cou) << 6) | ((u64)(cov) << 12))
#define SCE_GS_SET_FOGCOL(fcr, fcg, fcb) ((u64)(fcr) | ((u64)(fcg) << 8) | ((u64)(fcb) << 16))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmask) << 32))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                             \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | ((u64)(th) << 30) |        \
     ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | \
     ((u64)(csa) << 56) | ((u64)(cld) << 61))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define SCE_GS_SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    ((u64)(fbp) | ((u64)(fbw) << 9) | ((u64)(psm) << 15) | ((u64)(dbx) << 32) | ((u64)(dby) << 43))
#define SCE_GS_SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(magv) << 27) | ((u64)(dw) << 32) | ((u64)(dh) << 44))
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
#define SCE_GS_SET_UV(u, v) ((u64)(u) | ((u64)(v) << 16))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u64)(ofx) | ((u64)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | ((u64)(aem) << 15) | ((u64)(ta1) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u64)(rrw) | ((u64)(rrh) << 32))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u64)(ssax) | ((u64)(ssay) << 16) | ((u64)(dsax) << 32) | ((u64)(dsay) << 48) | ((u64)(dir) << 59))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

typedef struct sceGifTag
{
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS;
} __attribute__((aligned(16))) sceGifTag;

typedef struct sceGsRgbaq
{
    u8 R;
    u8 G;
    u8 B;
    u8 A;
    f32 Q;
} sceGsRgbaq;

/* The display settings of the GS. */
typedef struct sceGsPmode
{
    u64 EN1 : 1;
    u64 EN2 : 1;
    u64 CRTMD : 3;
    u64 MMOD : 1;
    u64 AMOD : 1;
    u64 SLBG : 1;
    u64 ALP : 8;
    u64 pad16 : 48;
} sceGsPmode;

typedef struct sceGsSmode2
{
    u64 INT : 1;
    u64 FFMD : 1;
    u64 DPMS : 2;
    u64 pad04 : 60;
} sceGsSmode2;

typedef struct sceGsDispfb
{
    u64 FBP : 9;
    u64 FBW : 6;
    u64 PSM : 5;
    u64 pad20 : 12;
    u64 DBX : 11;
    u64 DBY : 11;
    u64 pad54 : 10;
} sceGsDispfb;

typedef struct sceGsDisplay
{
    u64 DX : 12;
    u64 DY : 11;
    u64 MAGH : 4;
    u64 MAGV : 2;
    u64 pad29 : 3;
    u64 DW : 12;
    u64 DH : 11;
    u64 pad55 : 9;
} sceGsDisplay;

typedef struct sceGsBgcolor
{
    u64 R : 8;
    u64 G : 8;
    u64 B : 8;
    u64 pad24 : 40;
} sceGsBgcolor;

typedef struct sceGsDispEnv
{
    sceGsPmode pmode;     /* 0x00 */
    sceGsSmode2 smode2;   /* 0x08 */
    sceGsDispfb dispfb;   /* 0x10 */
    sceGsDisplay display; /* 0x18 */
    sceGsBgcolor bgcolor; /* 0x20 */
} sceGsDispEnv;

/* The drawing environment: registers with their numbers, in the layout of a packet. */
typedef struct sceGsFrame
{
    u64 FBP : 9;
    u64 pad09 : 7;
    u64 FBW : 6;
    u64 pad22 : 2;
    u64 PSM : 6;
    u64 pad30 : 2;
    u64 FBMSK : 32;
} sceGsFrame;

typedef struct sceGsZbuf
{
    u64 ZBP : 9;
    u64 pad09 : 15;
    u64 PSM : 4;
    u64 pad28 : 4;
    u64 ZMSK : 1;
    u64 pad33 : 31;
} sceGsZbuf;

typedef struct sceGsDrawEnv1
{
    sceGsFrame frame1; /* 0x00 */
    u64 frame1addr;    /* 0x08 */
    sceGsZbuf zbuf1;   /* 0x10 */
    u64 zbuf1addr;     /* 0x18 */
    u64 xyoffset1;     /* 0x20 */
    u64 xyoffset1addr; /* 0x28 */
    u64 scissor1;      /* 0x30 */
    u64 scissor1addr;  /* 0x38 */
    u64 prmodecont;    /* 0x40 */
    u64 prmodecontaddr; /* 0x48 */
    u64 colclamp;      /* 0x50 */
    u64 colclampaddr;  /* 0x58 */
    u64 dthe;          /* 0x60 */
    u64 dtheaddr;      /* 0x68 */
    u64 test1;         /* 0x70 */
    u64 test1addr;     /* 0x78 */
} __attribute__((aligned(16))) sceGsDrawEnv1;

/* The same for the second drawing context. */
typedef struct sceGsDrawEnv2
{
    sceGsFrame frame2; /* 0x00 */
    u64 frame2addr;    /* 0x08 */
    sceGsZbuf zbuf2;   /* 0x10 */
    u64 zbuf2addr;     /* 0x18 */
    u64 xyoffset2;     /* 0x20 */
    u64 xyoffset2addr; /* 0x28 */
    u64 scissor2;      /* 0x30 */
    u64 scissor2addr;  /* 0x38 */
    u64 prmodecont;    /* 0x40 */
    u64 prmodecontaddr; /* 0x48 */
    u64 colclamp;      /* 0x50 */
    u64 colclampaddr;  /* 0x58 */
    u64 dthe;          /* 0x60 */
    u64 dtheaddr;      /* 0x68 */
    u64 test2;         /* 0x70 */
    u64 test2addr;     /* 0x78 */
} __attribute__((aligned(16))) sceGsDrawEnv2;

/* Clears the frame: a rectangle over the whole frame buffer. */
typedef struct sceGsClear
{
    u64 testa;        /* 0x00 */
    u64 testaaddr;    /* 0x08 */
    u64 prim;         /* 0x10 */
    u64 primaddr;     /* 0x18 */
    sceGsRgbaq rgbaq; /* 0x20 */
    u64 rgbaqaddr;    /* 0x28 */
    u64 xyz2a;        /* 0x30 */
    u64 xyz2aaddr;    /* 0x38 */
    u64 xyz2b;        /* 0x40 */
    u64 xyz2baddr;    /* 0x48 */
    u64 testb;        /* 0x50 */
    u64 testbaddr;    /* 0x58 */
} __attribute__((aligned(16))) sceGsClear;

/* Double buffering: one frame is drawn while the other is shown. */
typedef struct sceGsDBuffDc
{
    sceGsDispEnv disp[2]; /* 0x000 */
    sceGifTag giftag0;    /* 0x050 */
    sceGsDrawEnv1 draw01; /* 0x060 */
    sceGsDrawEnv2 draw02; /* 0x0E0 */
    sceGsClear clear0;    /* 0x160 */
    sceGifTag giftag1;    /* 0x1C0 */
    sceGsDrawEnv1 draw11; /* 0x1D0 */
    sceGsDrawEnv2 draw12; /* 0x250 */
    sceGsClear clear1;    /* 0x2D0 */
} __attribute__((aligned(16))) sceGsDBuffDc;

/* The packets that transfer an image to the GS and back. */
typedef struct sceGsLoadImage
{
    u32 packet[24];
} __attribute__((aligned(16))) sceGsLoadImage;

typedef struct sceGsStoreImage
{
    u32 packet[28];
} __attribute__((aligned(16))) sceGsStoreImage;

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSyncPath(int mode, u32 timeout);
int sceGsSetDefLoadImage(sceGsLoadImage *image, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *image, void *from);
int sceGsSetDefStoreImage(sceGsStoreImage *image, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecStoreImage(sceGsStoreImage *image, void *to);
int sceGsSyncV(int mode);
int *sceGsSyncVCallback(int (*handler)(int));
void sceGsResetPath(void);
void sceGsResetGraph(short mode, short interlace, short format, short ffmode);
void sceGsSetDefDBuffDc(sceGsDBuffDc *dbuff, short psm, short w, short h, short ztest, short zpsm, short clear);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short x, short y, short half);
void sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short x, short y, short half);
#ifdef __cplusplus
}
#endif

#endif
