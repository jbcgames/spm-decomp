#ifndef GX_INTERNAL_H
#define GX_INTERNAL_H

#include <common.h>

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

typedef struct GXLightObj {
    u32 reserved[3];
    u32 Color;
    f32 a[3];
    f32 k[3];
    f32 lpos[3];
    f32 ldir[3];
} GXLightObj;

typedef struct GXRenderModeObj {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXRenderModeObj;

typedef struct GXFifoObj {
    u8 pad[128];
} GXFifoObj;

typedef struct __GXFifoObj {
    u8 *base;
    u8 *top;
    u32 size;
    u32 hiWatermark;
    u32 loWatermark;
    void *rdPtr;
    void *wrPtr;
    s32 count;
    u8 wrap;
    u8 bind_cpu;
    u8 bind_gp;
} __GXFifoObj;

typedef struct GXFogAdjTable {
    u16 r[10];
} GXFogAdjTable;

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct __GXTexObjInt {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    void *userData;
    u32 fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} __GXTexObjInt;

typedef struct GXTlutObj {
    u32 dummy[3];
} GXTlutObj;

typedef struct __GXTlutObjInt {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
    u16 pad;
} __GXTlutObjInt;

typedef struct GXTexRegion {
    u32 dummy[4];
} GXTexRegion;

typedef struct __GXTexRegionInt {
    u32 image1;
    u32 image2;
    u16 sizeEven;
    u16 sizeOdd;
    u8 is32bMipmap;
    u8 isCached;
    u16 pad;
} __GXTexRegionInt;

typedef struct GXTlutRegion {
    u32 dummy[4];
} GXTlutRegion;

typedef struct __GXTlutRegionInt {
    u32 loadTlut1;
    __GXTlutObjInt tlutObj;
} __GXTlutRegionInt;

typedef struct GXVtxDescList {
    s32 attr;
    s32 type;
} GXVtxDescList;

typedef struct GXVtxAttrFmtList {
    s32 attr;
    s32 cnt;
    s32 type;
    u8 frac;
} GXVtxAttrFmtList;

typedef GXTexRegion *(*GXTexRegionCallback)(const GXTexObj *t_obj, s32 id);
typedef GXTlutRegion *(*GXTlutRegionCallback)(u32 idx);

typedef union WGPipe {
    volatile s8 s8;
    volatile s16 s16;
    volatile s32 s32;
    volatile u8 u8;
    volatile u16 u16;
    volatile u32 u32;
    volatile f32 f32;
} WGPipe;

#define GXWGFifo (*(volatile WGPipe *)0xCC008000)

#define GX_WRITE_U8(ub) (GXWGFifo.u8 = (u8)(ub))
#define GX_WRITE_U16(us) (GXWGFifo.u16 = (u16)(us))
#define GX_WRITE_U32(ui) (GXWGFifo.u32 = (u32)(ui))
#define GX_WRITE_F32(f) (GXWGFifo.f32 = (f32)(f))

#define GX_WRITE_RAS_REG(value) \
    do {                        \
        GX_WRITE_U8(0x61);      \
        GX_WRITE_U32(value);    \
    } while (0)

#define GX_WRITE_XF_REG(addr, value) \
    do {                             \
        GX_WRITE_U8(0x10);           \
        GX_WRITE_U32(0x1000 + (addr)); \
        GX_WRITE_U32(value);         \
    } while (0)

#define SET_REG_FIELD(reg, size, shift, val) \
    do {                                     \
        (reg) = ((u32)(reg) & ~(((1U << (size)) - 1) << (shift))) | (((u32)(val) & ((1U << (size)) - 1)) << (shift)); \
    } while (0)

#define FAST_FLAG_SET(regObj, newFlag, shift, size) \
    do {                                            \
        (regObj) = (u32)__rlwimi((int)(regObj), (int)(newFlag), (shift), (32 - (shift) - (size)), (31 - (shift))); \
    } while (0)

typedef struct GXData {
    u16 vNumNot;             // 0x000
    u16 bpSentNot;           // 0x002
    u16 vNum;                // 0x004
    u16 vLim;                // 0x006
    u32 cpEnable;            // 0x008
    u32 cpStatus;            // 0x00C
    u32 cpClr;               // 0x010
    u32 vcdLo;               // 0x014
    u32 vcdHi;               // 0x018
    u32 vatA[8];             // 0x01C
    u32 vatB[8];             // 0x03C
    u32 vatC[8];             // 0x05C
    u32 lpSize;              // 0x07C
    u32 matIdxA;             // 0x080
    u32 matIdxB;             // 0x084
    u32 indexBase[4];        // 0x088
    u32 indexStride[4];      // 0x098
    u32 ambColor[2];         // 0x0A8
    u32 matColor[2];         // 0x0B0
    u32 chanCtrl[4];         // 0x0B8
    u32 texGen[8];           // 0x0C8
    u32 dualTexGen[8];       // 0x0E8
    u32 suTs0[8];            // 0x108
    u32 suTs1[8];            // 0x128
    u32 suScis0;             // 0x148
    u32 suScis1;             // 0x14C
    u32 tref[8];             // 0x150
    u32 iref;                // 0x170
    u32 bpMask;              // 0x174
    u32 IndTexScale0;        // 0x178
    u32 IndTexScale1;        // 0x17C
    u32 tevc[16];            // 0x180
    u32 teva[16];            // 0x1C0
    u32 tevKsel[8];          // 0x200
    u32 cmode0;              // 0x220
    u32 cmode1;              // 0x224
    u32 zmode;               // 0x228
    u32 peCtrl;              // 0x22C
    u32 cpDispSrc;           // 0x230
    u32 cpDispSize;          // 0x234
    u32 cpDispStride;        // 0x238
    u32 cpDisp;              // 0x23C
    u32 cpTexSrc;            // 0x240
    u32 cpTexSize;           // 0x244
    u32 cpTexStride;         // 0x248
    u32 cpTex;               // 0x24C
    u8 cpTexZ;               // 0x250
    u8 pad251[3];
    u32 genMode;             // 0x254
    GXTexRegion TexRegions0[8];   // 0x258
    GXTexRegion TexRegions1[8];   // 0x2D8
    GXTexRegion TexRegions2[8];   // 0x358
    GXTlutRegion TlutRegions[20]; // 0x3D8
    GXTexRegionCallback texRegionCallback;   // 0x518
    GXTlutRegionCallback tlutRegionCallback; // 0x51C
    u32 nrmType;             // 0x520
    u8 hasNrms;              // 0x524
    u8 hasBiNrms;            // 0x525
    u8 pad526[2];            // 0x526
    u32 projType;            // 0x528
    f32 projMtx[6];          // 0x52C
    f32 vpLeft;              // 0x544
    f32 vpTop;               // 0x548
    f32 vpWd;                // 0x54C
    f32 vpHt;                // 0x550
    f32 vpNearz;             // 0x554
    f32 vpFarz;              // 0x558
    f32 zOffset;             // 0x55C
    f32 zScale;              // 0x560
    u32 tImage0[8];          // 0x564
    u32 tMode0[8];           // 0x584
    u32 tMap[16];            // 0x5A4
    u32 tTexCoordManually;   // 0x5E4
    u32 tTexMapEnabled;      // 0x5E8
    u32 perf0;               // 0x5EC
    u32 perf1;               // 0x5F0
    u32 perfSel;             // 0x5F4
    u8 inDispList;           // 0x5F8
    u8 dlSaveContext;        // 0x5F9
    u8 enableAbort;          // 0x5FA
    u8 dirtyVAT;             // 0x5FB
    u32 dirtyState;          // 0x5FC
} GXData;

extern GXData *const __GXData;
#define gx __GXData

extern volatile u16 *__peReg;
extern volatile u16 *__cpReg;
extern volatile u16 *__memReg;
extern volatile u32 *__piReg;

void __GXSetDirtyState(void);
void __GXSendFlushPrim(void);
void __GXFlushTextureState(void);
void __GXSetSUTexRegs(void);
void __GXUpdateBPMask(void);
void __GXSetVCD(void);
void __GXSetVAT(void);
void __GXCalculateVLim(void);
void __GXSetMatrixIndex(s32 matIdx);
void __GXSetViewport(void);
void __GXSetProjection(void);
u8 __GXIsGPFifoReady(void);
void __GXCleanGPFifo(void);
void __GXInitRevisionBits(void);
void __GetImageTileCount(s32 fmt, u16 wd, u16 ht, u32 *rowTiles, u32 *colTiles, u32 *cmpTiles);

#endif
