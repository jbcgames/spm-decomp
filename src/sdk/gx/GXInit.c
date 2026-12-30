#include <gx_internal.h>

typedef struct OSShutdownFunctionInfo {
    s32 (*func)(s32 final, u32 event);
    u32 priority;
    struct OSShutdownFunctionInfo *next;
    struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

extern void OSRegisterVersion(const char *id);
extern s64 OSGetTime(void);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);
extern void PPCSync(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 val);
extern void PPCMtwpar(u32 val);
extern u32 VIGetTvFormat(void);

extern void GXSetMisc(s32 token, u32 val);
extern void __GXFifoInit(void);
extern void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);
extern void GXSetCPUFifo(GXFifoObj *fifo);
extern void GXSetGPFifo(GXFifoObj *fifo);
extern void __GXPEInit(void);
extern void __GXAbort(void);
extern void __GXSetIndirectMask(u32 mask);
extern void __GXSetTmemConfig(u32 config);
extern void GXSetBreakPtCallback(void (*cb)(void));
extern void GXSetDrawSyncCallback(void (*cb)(u16));
extern void GXSetDrawDoneCallback(void (*cb)(void));
extern s32 GXGetTexObjFmt(const GXTexObj *obj);
extern u8 GXGetTexObjMipMap(const GXTexObj *obj);
extern void GXInitTexCacheRegion(GXTexRegion *region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd, s32 size_odd);
extern void GXInitTlutRegion(GXTlutRegion *region, u32 tmem_addr, s32 tlut_size);
extern void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
extern void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXClearVtxDesc(void);
extern void GXInvalidateVtxCache(void);
extern void GXSetArray(s32 attr, const void *base_ptr, u8 stride);
extern void GXSetVtxAttrFmtv(s32 vtxfmt, const GXVtxAttrFmtList *list);
extern void GXSetLineWidth(u8 width, s32 texOffsets);
extern void GXSetPointSize(u8 pointSize, s32 texOffsets);
extern void GXEnableTexOffsets(s32 coord, u8 line_enable, u8 point_enable);
extern void GXLoadPosMtxImm(f32 mtx[3][4], u32 id);
extern void GXLoadNrmMtxImm(f32 mtx[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXLoadTexMtxImm(f32 mtx[][4], u32 id, s32 type);
extern void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
extern void GXSetProjectionv(const f32 *ptr);
extern void GXSetCoPlanar(u8 enable);
extern void GXSetCullMode(s32 mode);
extern void GXSetClipMode(s32 mode);
extern void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
extern void GXSetScissorBoxOffset(s32 x_off, s32 y_off);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
extern void GXSetChanAmbColor(s32 chan, GXColor amb_color);
extern void GXSetChanMatColor(s32 chan, GXColor mat_color);
extern void GXInvalidateTexAll(void);
extern GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f);
extern GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f);
extern void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
extern void GXLoadTexObj(const GXTexObj *obj, s32 id);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOp(s32 id, s32 mode);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZTexture(s32 op, s32 fmt, u32 bias);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
extern void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha);
extern void GXSetTevDirect(s32 stage);
extern void GXSetNumIndStages(u8 nIndStages);
extern void GXSetIndTexCoordScale(s32 ind_state, s32 scale_s, s32 scale_t);
extern void GXSetFog(s32 type, GXColor color, f32 startz, f32 endz, f32 nearz, f32 farz);
extern void GXSetFogRangeAdj(u8 enable, u16 center, const GXFogAdjTable *table);
extern void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
extern void GXSetColorUpdate(u8 update_enable);
extern void GXSetAlphaUpdate(u8 update_enable);
extern void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetDither(u8 dither);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void GXSetPixelFmt(s32 pix_fmt, s32 z_fmt);
extern void GXSetFieldMask(u8 odd_mask, u8 even_mask);
extern void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio);
extern void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetDispCopyDst(u16 wd, u16 ht);
extern u32 GXSetDispCopyYScale(f32 vscale);
extern void GXSetCopyClamp(s32 clamp);
extern void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]);
extern void GXSetDispCopyGamma(s32 gamma);
extern void GXSetDispCopyFrame2Field(s32 mode);
extern void GXClearBoundingBox(void);
extern void GXPokeColorUpdate(u8 update_enable);
extern void GXPokeAlphaUpdate(u8 update_enable);
extern void GXPokeDither(u8 dither);
extern void GXPokeBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
extern void GXPokeAlphaMode(s32 func, u8 threshold);
extern void GXPokeAlphaRead(s32 mode);
extern void GXPokeDstAlpha(u8 enable, u8 alpha);
extern void GXPokeZMode(u8 compare_enable, s32 func, u8 update_enable);
extern void GXSetGPMetric(s32 perf0, s32 perf1);
extern void GXClearGPMetric(void);

extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXMpal480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;

void __GXInitGX(void);
s32 __GXShutdown(s32 final, u32 event);

static const char *__GXVersion = "<< RVL_SDK - GX \trelease build: Dec 11 2006 16:08:25 (0x4199_60831) >>";

static GXFifoObj FifoObj;
static GXData gxData;
GXData *const __GXData = &gxData;

volatile u16 *__peReg;
volatile u16 *__cpReg;
volatile u16 *__memReg;
volatile u32 *__piReg;

static u32 peCount;
static s64 time;
static u32 calledOnce;

static u32 GXTexRegionAddrTable[48] = {
    0x00000, 0x10000, 0x20000, 0x30000, 0x40000, 0x50000, 0x60000, 0x70000,
    0x08000, 0x18000, 0x28000, 0x38000, 0x48000, 0x58000, 0x68000, 0x78000,
    0x00000, 0x90000, 0x20000, 0xB0000, 0x40000, 0x98000, 0x60000, 0xB8000,
    0x80000, 0x10000, 0xA0000, 0x30000, 0x88000, 0x50000, 0xA8000, 0x70000,
    0x00000, 0x90000, 0x20000, 0xB0000, 0x40000, 0x90000, 0x60000, 0xB0000,
    0x80000, 0x10000, 0xA0000, 0x30000, 0x80000, 0x50000, 0xA0000, 0x70000,
};

static OSShutdownFunctionInfo GXShutdownFuncInfo = {
    __GXShutdown,
    127,
    NULL,
    NULL,
};

/* Forward prototypes */
GXTexRegion *__GXDefaultTexRegionCallback(const GXTexObj *t_obj, s32 id);
GXTlutRegion *__GXDefaultTlutRegionCallback(u32 idx);
void __GXInitRevisionBits(void);
GXFifoObj *GXInit(void *base, u32 size);

GXTexRegion *__GXDefaultTexRegionCallback(const GXTexObj *t_obj, s32 id) {
    s32 fmt = GXGetTexObjFmt(t_obj);
    u8 mipmap = GXGetTexObjMipMap(t_obj);
    id = id % 8;

    switch (fmt) {
        case 6:
            if (mipmap) {
                return &gx->TexRegions2[id];
            } else {
                return &gx->TexRegions1[id];
            }
        case 8:
        case 9:
        case 10:
            return &gx->TexRegions0[id];
        default:
            if (mipmap) {
                return &gx->TexRegions1[id];
            } else {
                return &gx->TexRegions0[id];
            }
    }
}

GXTlutRegion *__GXDefaultTlutRegionCallback(u32 idx) {
    if (idx >= 20) {
        return NULL;
    }
    return &gx->TlutRegions[idx];
}

s32 __GXShutdown(s32 final, u32 event) {
    u32 reg;
    u32 count;
    u16 hi;
    u16 lo;
    s64 now;

    (void)event;

    if (!final) {
        if (!calledOnce) {
            hi = __memReg[0x27];
            do {
                reg = hi;
                lo = __memReg[0x28];
                hi = __memReg[0x27];
            } while (hi != reg);
            peCount = ((u32)hi << 16) | lo;
            time = OSGetTime();
            calledOnce = 1;
            return 0;
        }

        now = OSGetTime();
        hi = __memReg[0x27];
        do {
            reg = hi;
            lo = __memReg[0x28];
            hi = __memReg[0x27];
        } while (hi != reg);
        count = ((u32)hi << 16) | lo;

        if (now - time < 10) {
            return 0;
        }

        if (count != peCount) {
            peCount = count;
            time = now;
            return 0;
        }
    } else {
        GXSetBreakPtCallback(NULL);
        GXSetDrawSyncCallback(NULL);
        GXSetDrawDoneCallback(NULL);

        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);

        PPCSync();

        __cpReg[1] = 0;
        __cpReg[2] = 3;
        gx->enableAbort = 1;
        __GXAbort();
    }

    return 1;
}

void __GXInitRevisionBits(void) {
    u32 i;

    for (i = 0; i < 8; i++) {
        FAST_FLAG_SET(gx->vatA[i], 1, 30, 1);
        FAST_FLAG_SET(gx->vatB[i], 1, 31, 1);
        GX_WRITE_U8(8);
        GX_WRITE_U8(0x80 | i);
        GX_WRITE_U32(gx->vatB[i]);
    }

    {
        u32 reg1 = 0;
        u32 reg2 = 0;

        FAST_FLAG_SET(reg1, 1, 0, 1);
        FAST_FLAG_SET(reg1, 1, 1, 1);
        FAST_FLAG_SET(reg1, 1, 2, 1);
        FAST_FLAG_SET(reg1, 1, 3, 1);
        FAST_FLAG_SET(reg1, 1, 4, 1);
        FAST_FLAG_SET(reg1, 1, 5, 1);
        GX_WRITE_XF_REG(0x0000, reg1);

        FAST_FLAG_SET(reg2, 1, 0, 1);
        GX_WRITE_XF_REG(0x0012, reg2);
    }

    {
        u32 reg = 0;

        FAST_FLAG_SET(reg, 1, 0, 1);
        FAST_FLAG_SET(reg, 1, 1, 1);
        FAST_FLAG_SET(reg, 1, 2, 1);
        FAST_FLAG_SET(reg, 1, 3, 1);
        FAST_FLAG_SET(reg, 0x58, 24, 8);
        GX_WRITE_RAS_REG(reg);
    }
}

GXFifoObj *GXInit(void *base, u32 size) {
    static u32 shutdownFuncRegistered = 0;
    u32 i;
    u32 reg;
    u32 freqBase;

    OSRegisterVersion(__GXVersion);

    gx->inDispList = 0;
    gx->dlSaveContext = 1;
    gx->enableAbort = 1;
    gx->tTexCoordManually = 0;
    gx->tTexMapEnabled = 0;
    GXSetMisc(1, 0);

    __piReg = (volatile u32 *)0xCC003000;
    __cpReg = (volatile u16 *)0xCC000000;
    __peReg = (volatile u16 *)0xCC001000;
    __memReg = (volatile u16 *)0xCC004000;

    __GXFifoInit();
    GXInitFifoBase(&FifoObj, base, size);
    GXSetCPUFifo(&FifoObj);
    GXSetGPFifo(&FifoObj);

    if (!shutdownFuncRegistered) {
        OSRegisterShutdownFunction(&GXShutdownFuncInfo);
        shutdownFuncRegistered = 1;
    }

    __GXPEInit();

    {
        u32 hid2 = PPCMfhid2();
        PPCMtwpar(0x0C008000);
        PPCMthid2(hid2 | 0x40000000);
    }

    gx->genMode = 0;
    FAST_FLAG_SET(gx->genMode, 0, 24, 8);
    gx->bpMask = 0xFF;
    FAST_FLAG_SET(gx->bpMask, 0x0F, 24, 8);
    gx->lpSize = 0;
    FAST_FLAG_SET(gx->lpSize, 0x22, 24, 8);

    for (i = 0; i < 16; i++) {
        gx->tevc[i] = 0;
        gx->teva[i] = 0;
        gx->tref[i / 2] = 0;
        gx->tMap[i] = 0xFF;
        FAST_FLAG_SET(gx->tevc[i], 0xC0 + i * 2, 24, 8);
        FAST_FLAG_SET(gx->teva[i], 0xC1 + i * 2, 24, 8);
        FAST_FLAG_SET(gx->tevKsel[i / 2], 0xF6 + i / 2, 24, 8);
        FAST_FLAG_SET(gx->tref[i / 2], 0x28 + i / 2, 24, 8);
    }

    gx->iref = 0;
    FAST_FLAG_SET(gx->iref, 0x27, 24, 8);

    for (i = 0; i < 8; i++) {
        gx->suTs0[i] = 0;
        gx->suTs1[i] = 0;
        FAST_FLAG_SET(gx->suTs0[i], 0x30 + i * 2, 24, 8);
        FAST_FLAG_SET(gx->suTs1[i], 0x31 + i * 2, 24, 8);
    }

    FAST_FLAG_SET(gx->suScis0, 0x20, 24, 8);
    FAST_FLAG_SET(gx->suScis1, 0x21, 24, 8);
    FAST_FLAG_SET(gx->cmode0, 0x41, 24, 8);
    FAST_FLAG_SET(gx->cmode1, 0x42, 24, 8);
    FAST_FLAG_SET(gx->zmode, 0x40, 24, 8);
    FAST_FLAG_SET(gx->peCtrl, 0x43, 24, 8);
    FAST_FLAG_SET(gx->cpTex, 0, 7, 2);

    gx->zScale = 16777216.0f;
    gx->zOffset = 0.0f;
    gx->dirtyState = 0;
    gx->dirtyVAT = 0;

    freqBase = *(u32 *)0x800000F8 / 500;
    __GXFlushTextureState();
    reg = (freqBase >> 11) | 0x400 | 0x69000000;
    GX_WRITE_RAS_REG(reg);

    __GXFlushTextureState();
    reg = (freqBase / 4224) | 0x200 | 0x46000000;
    GX_WRITE_RAS_REG(reg);

    __GXInitRevisionBits();

    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(&gx->TexRegions0[i], 0, GXTexRegionAddrTable[i], 0, GXTexRegionAddrTable[i + 8], 0);
        GXInitTexCacheRegion(&gx->TexRegions1[i], 0, GXTexRegionAddrTable[i + 16], 0, GXTexRegionAddrTable[i + 24], 0);
        GXInitTexCacheRegion(&gx->TexRegions2[i], 1, GXTexRegionAddrTable[i + 32], 0, GXTexRegionAddrTable[i + 40], 0);
    }

    for (i = 0; i < 16; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i], 0xC0000 + i * 0x2000, 16);
    }

    for (i = 0; i < 4; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i + 16], 0xE0000 + i * 0x8000, 64);
    }

    __cpReg[3] = 0;
    FAST_FLAG_SET(gx->perfSel, 0, 4, 4);
    GX_WRITE_U8(8);
    GX_WRITE_U8(0x20);
    GX_WRITE_U32(gx->perfSel);

    GX_WRITE_XF_REG(0x0006, 0);
    GX_WRITE_RAS_REG(0x23000000);
    GX_WRITE_RAS_REG(0x24000000);
    GX_WRITE_RAS_REG(0x67000000);

    __GXSetIndirectMask(0);
    __GXSetTmemConfig(2);
    __GXInitGX();

    return &FifoObj;
}

static u8 DefaultTexData[32] = { 0 };

static GXVtxAttrFmtList DefaultVtxAttrFmtList[] = {
    { 9, 1, 4, 0 },
    { 10, 0, 4, 0 },
    { 11, 1, 5, 0 },
    { 12, 1, 5, 0 },
    { 13, 1, 4, 0 },
    { 14, 1, 4, 0 },
    { 15, 1, 4, 0 },
    { 16, 1, 4, 0 },
    { 17, 1, 4, 0 },
    { 18, 1, 4, 0 },
    { 19, 1, 4, 0 },
    { 20, 1, 4, 0 },
    { 255, 0, 0, 0 },
};

static f32 DefaultProj[7] = {
    1.0f, 0.0f, 1.0f, 0.0f, -1.0f, -2.0f, 0.0f
};

void __GXInitGX(void) {
    GXRenderModeObj *rmode;
    f32 identity_mtx[3][4];
    GXColor clear = { 64, 64, 64, 255 };
    GXColor black = { 0, 0, 0, 0 };
    GXColor white = { 255, 255, 255, 255 };
    u32 i;
    GXTexObj texObj;

    switch (VIGetTvFormat()) {
        case 0:
            rmode = &GXNtsc480IntDf;
            break;
        case 1:
            rmode = &GXPal528IntDf;
            break;
        case 5:
            rmode = &GXEurgb60Hz480IntDf;
            break;
        case 2:
            rmode = &GXMpal480IntDf;
            break;
        default:
            rmode = &GXNtsc480IntDf;
            break;
    }

    GXSetCopyClear(clear, 0x00FFFFFF);

    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTexCoordGen2(1, 1, 5, 60, 0, 125);
    GXSetTexCoordGen2(2, 1, 6, 60, 0, 125);
    GXSetTexCoordGen2(3, 1, 7, 60, 0, 125);
    GXSetTexCoordGen2(4, 1, 8, 60, 0, 125);
    GXSetTexCoordGen2(5, 1, 9, 60, 0, 125);
    GXSetTexCoordGen2(6, 1, 10, 60, 0, 125);
    GXSetTexCoordGen2(7, 1, 11, 60, 0, 125);

    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();

    for (i = 9; i <= 24; i++) {
        GXSetArray((s32)i, gx, 0);
    }

    for (i = 0; i < 8; i++) {
        GXSetVtxAttrFmtv((s32)i, DefaultVtxAttrFmtList);
    }

    GXSetLineWidth(6, 0);
    GXSetPointSize(6, 0);

    GXEnableTexOffsets(0, 0, 0);
    GXEnableTexOffsets(1, 0, 0);
    GXEnableTexOffsets(2, 0, 0);
    GXEnableTexOffsets(3, 0, 0);
    GXEnableTexOffsets(4, 0, 0);
    GXEnableTexOffsets(5, 0, 0);
    GXEnableTexOffsets(6, 0, 0);
    GXEnableTexOffsets(7, 0, 0);

    identity_mtx[0][0] = 1.0f; identity_mtx[0][1] = 0.0f; identity_mtx[0][2] = 0.0f; identity_mtx[0][3] = 0.0f;
    identity_mtx[1][0] = 0.0f; identity_mtx[1][1] = 1.0f; identity_mtx[1][2] = 0.0f; identity_mtx[1][3] = 0.0f;
    identity_mtx[2][0] = 0.0f; identity_mtx[2][1] = 0.0f; identity_mtx[2][2] = 1.0f; identity_mtx[2][3] = 0.0f;

    GXLoadPosMtxImm(identity_mtx, 0);
    GXLoadNrmMtxImm(identity_mtx, 0);
    GXSetCurrentMtx(0);
    GXLoadTexMtxImm(identity_mtx, 60, 0);
    GXLoadTexMtxImm(identity_mtx, 125, 0);

    GXSetViewport(0.0f, 0.0f, (f32)rmode->fbWidth, (f32)rmode->xfbHeight, 0.0f, 1.0f);
    GXSetProjectionv(DefaultProj);
    GXSetCoPlanar(0);
    GXSetCullMode(2);
    GXSetClipMode(0);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetScissorBoxOffset(0, 0);

    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanAmbColor(4, black);
    GXSetChanMatColor(4, white);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetChanAmbColor(5, black);
    GXSetChanMatColor(5, white);

    GXInvalidateTexAll();
    GXSetTexRegionCallback(__GXDefaultTexRegionCallback);
    GXSetTlutRegionCallback(__GXDefaultTlutRegionCallback);

    GXInitTexObj(&texObj, DefaultTexData, 4, 4, 3, 0, 0, 0);
    GXLoadTexObj(&texObj, 0);
    GXLoadTexObj(&texObj, 1);
    GXLoadTexObj(&texObj, 2);
    GXLoadTexObj(&texObj, 3);
    GXLoadTexObj(&texObj, 4);
    GXLoadTexObj(&texObj, 5);
    GXLoadTexObj(&texObj, 6);
    GXLoadTexObj(&texObj, 7);

    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    GXSetTevOrder(3, 3, 3, 4);
    GXSetTevOrder(4, 4, 4, 4);
    GXSetTevOrder(5, 5, 5, 4);
    GXSetTevOrder(6, 6, 6, 4);
    GXSetTevOrder(7, 7, 7, 4);
    GXSetTevOrder(8, 255, 255, 255);
    GXSetTevOrder(9, 255, 255, 255);
    GXSetTevOrder(10, 255, 255, 255);
    GXSetTevOrder(11, 255, 255, 255);
    GXSetTevOrder(12, 255, 255, 255);
    GXSetTevOrder(13, 255, 255, 255);
    GXSetTevOrder(14, 255, 255, 255);
    GXSetTevOrder(15, 255, 255, 255);

    GXSetNumTevStages(1);
    GXSetTevOp(0, 3);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZTexture(0, 17, 0);

    for (i = 0; i < 16; i++) {
        GXSetTevKColorSel((s32)i, 6);
        GXSetTevKAlphaSel((s32)i, 0);
        GXSetTevSwapMode((s32)i, 0, 0);
    }

    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);

    for (i = 0; i < 16; i++) {
        GXSetTevDirect((s32)i);
    }

    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetIndTexCoordScale(1, 0, 0);
    GXSetIndTexCoordScale(2, 0, 0);
    GXSetIndTexCoordScale(3, 0, 0);

    GXSetFog(0, black, 0.0f, 1.0f, 0.1f, 1.0f);
    GXSetFogRangeAdj(0, 0, NULL);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0);
    GXSetFieldMask(1, 1);
    GXSetFieldMode(rmode->field_rendering, (u8)((rmode->viHeight == 2 * rmode->xfbHeight) ? 1 : 0));

    GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyDst(rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyYScale((f32)rmode->xfbHeight / (f32)rmode->efbHeight);
    GXSetCopyClamp(3);
    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, 1, rmode->vfilter);
    GXSetDispCopyGamma(0);
    GXSetDispCopyFrame2Field(0);
    GXClearBoundingBox();

    GXPokeColorUpdate(1);
    GXPokeAlphaUpdate(1);
    GXPokeDither(0);
    GXPokeBlendMode(0, 0, 1, 15);
    GXPokeAlphaMode(7, 0);
    GXPokeAlphaRead(1);
    GXPokeDstAlpha(0, 0);
    GXPokeZMode(1, 7, 1);

    GXSetGPMetric(35, 22);
    GXClearGPMetric();
}
