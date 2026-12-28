#include <common.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name)
#include <spm/envdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name) void name(void);
#include <msl/math.h>
#include <msl/string.h>

#ifndef GX_TF_RGBA8
#define GX_FALSE 0
#define GX_TRUE 1
#define GX_MTX3x4 0
#define GX_MTX2x4 1
#define GX_TEVSTAGE0 0
typedef u32 GXTexMtx;
#define GX_TF_I8 1
#define GX_TF_IA8 3
#define GX_TF_RGB565 4
#define GX_TF_RGBA8 6
#define GX_TG_MTX3x4 0
#define GX_TG_MTX2x4 1
#define GX_TG_POS 0
#define GX_TG_TEX0 4
#define GX_TEXMTX0 30
#define GX_TEXMTX1 33
#define GX_TEXMTX2 36
#define GX_TEXMTX3 39
#define GX_TEXMTX4 42
#define GX_TEXMTX5 45
#define GX_TEXMTX6 48
#define GX_TEXMTX7 51
#define GX_TEXMTX8 54
#define GX_TEXMTX9 57
#define GX_IDENTITY 60
#define GX_PTIDENTITY 125
#define GX_TEV_ADD 0
#define GX_TB_ZERO 0
#define GX_CS_SCALE_1 0
#define GX_TEVPREV 0
#define GX_TEVREG0 1
#define GX_CC_A0 3
#define GX_CC_TEXC 8
#define GX_CC_ZERO 15
#define GX_CA_APREV 0
#define GX_CA_C0 1
#define GX_CA_TEXA 4
#define GX_CA_KONST 6
#define GX_CA_ZERO 7
#define GX_TEV_SWAP0 0
#define GX_TEV_KCSEL_K0 12
#define GX_TEV_KASEL_1 0
#define GX_TEV_KASEL_K0_A 28
#define GX_KCOLOR0 0
#define GX_ITM_0 1
#define GX_INDTEXSTAGE0 0
#define GX_ITS_1 0
#define GX_MIRROR 2
#define GX_CLAMP 0
#define GX_REPEAT 1
#define GX_NEAR 0
#define GX_LINEAR 1
#define GX_ANISO_1 0
#define GX_TEXMAP0 0
#define GX_TEXMAP1 1
#define GX_TEXCOORD0 0
#define GX_TEXCOORD1 1
#define GX_PNMTX0 0
#define GX_COLOR0A0 4
#define GX_SRC_REG 0
#define GX_LIGHT_NULL 0
#define GX_DF_CLAMP 2
#define GX_AF_NONE 2
#define GX_COLOR_NULL 0xff
#define GX_BM_BLEND 1
#define GX_BL_SRCALPHA 4
#define GX_BL_INVSRCALPHA 5
#define GX_LO_CLEAR 0
#define GX_ALWAYS 7
#define GX_AOP_AND 0
#define GX_LEQUAL 3
#define GX_VA_POS 9
#define GX_VA_TEX0 13
#define GX_DIRECT 1
#define GX_VTXFMT0 0
#define GX_POS_XYZ 1
#define GX_F32 4
#define GX_TEX_ST 1
#define GX_QUADS 0x80
#define GX_CULL_NONE 0
#ifndef TARGET_PC
#define GXWGFifo_f32 (*(volatile f32 *)0xCC008000)
#define GXPosition3f32(x, y, z) do { GXWGFifo_f32 = (x); GXWGFifo_f32 = (y); GXWGFifo_f32 = (z); } while (0)
#define GXTexCoord2f32(s, t) do { GXWGFifo_f32 = (s); GXWGFifo_f32 = (t); } while (0)
#else
extern "C" {
void GXPosition3f32(f32 x, f32 y, f32 z);
void GXTexCoord2f32(f32 s, f32 t);
}
#endif
#endif

extern "C" {

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ SmartAllocation * alloc_0x4;
    /* 0x08 */ SmartAllocation * alloc_0x8;
    /* 0x0C */ GXTexObj texObj_0xc;
    /* 0x2C */ GXTexObj texObj_0x2c;
    /* 0x4C */ void * blurBuf;
    /* 0x50 */ GXTexObj blurTexObj;
    /* 0x70 */ u8 unk_0x70[0x18];
    /* 0x88 */ u16 blurFlags;
    /* 0x8A */ u8 unk_0x8a[6];
    /* 0x90 */ s64 blurTime;
    /* 0x98 */ s32 blurDuration;
    /* 0x9C */ s32 blur_0x9c;
    /* 0xA0 */ u8 unk_0xa0[0x40];
    /* 0xE0 */ SmartAllocation * alloc_0xe0;
    /* 0xE4 */ SmartAllocation * alloc_0xe4;
    /* 0xE8 */ u8 tevAlpha;
    /* 0xE9 */ u8 unk_0xe9[3];
    /* 0xEC */ s32 alpha_0xec;
} EnvWork;

typedef struct {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ Mtx34 * mtx;
    /* 0x0C */ u8 unk_0xc[4];
    /* 0x10 */ s32 stage;
    /* 0x14 */ s32 texMapId;
    /* 0x18 */ s32 texCoordId;
    /* 0x1C */ s32 indStage;
} EnvUnkStruct;

static EnvWork work;
static EnvWork * wp = &work;

extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap);
extern u32 GXGetTexBufferSize(u16 width, u16 height, s32 format, u8 mipmap, u8 max_lod);
extern void GXCopyTex(void * dest, u8 clear);
extern void GXPixModeSync(void);
extern void GXGetViewportv(f32 * vp);
extern void GXGetProjectionv(f32 * p);
extern void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
extern void GXSetProjectionv(const f32 * p);
extern void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void GXSetTevKColor(s32 id, GXColor color);
extern void GXSetTevColor(s32 id, GXColor color);
extern void GXLoadTexObj(const GXTexObj * obj, s32 id);
extern void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
extern void GXSetIndTexMtx(s32 mtx_id, const f32 offset[2][3], s8 scale_exp);
extern void GXSetIndTexOrder(s32 ind_stage, s32 tex_coord, s32 tex_map);
extern void GXSetIndTexCoordScale(s32 ind_stage, s32 scale_s, s32 scale_t);
extern void GXSetTevIndWarp(s32 stage, s32 ind_stage, u8 signed_offset, u8 replace_mode, s32 matrix_sel);
extern void GXSetNumIndStages(u8 nIndStages);
extern void GXSetTevDirect(s32 stage);
extern void PSMTXScale(Mtx34 m, f32 xS, f32 yS, f32 zS);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern void C_MTXLightOrtho(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void C_MTXLightPerspective(Mtx34 m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);

#define GXInitTexObjLOD(...) ((void (*)(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32))GXInitTexObjLOD)(__VA_ARGS__)

void envReInit(void);
void envCapture(void);
void envCapture2(void);
void envDisp(void);
void func_80063aa4(void);
void func_80063f20(s32 flag, s32 duration);
s32 func_80064004(void);
void func_80064014(void);
void func_800646b8(void);
void func_800646d8(EnvUnkStruct * p);
void func_80064a58(EnvUnkStruct * p);
void func_80064a5c(u8 alpha);
void func_80064a68(void);
void func_80064af8(void);

void envInit(void) {
    memset(wp, 0, sizeof(EnvWork));
}

void envReInit(void) {
    memset(wp, 0, sizeof(EnvWork));
}

void envCapture(void) {
    u16 fbH, fbW;
    fbW = gp->framebufferWidth;
    fbH = gp->framebufferHeight;
    u16 halfW = (u16)(fbW / 2);
    u16 halfH = (u16)(fbH / 2);

    if (wp->flags & 1) {
        GXSetTexCopySrc(0, 0, fbW, fbH);
        GXSetTexCopyDst(halfW, halfH, GX_TF_RGBA8, GX_TRUE);
        wp->alloc_0x4 = smartAlloc(GXGetTexBufferSize(halfW, halfH, GX_TF_RGBA8, GX_FALSE, 0), 3);
        GXCopyTex(wp->alloc_0x4->data, GX_FALSE);
        GXPixModeSync();
        GXInitTexObj(&wp->texObj_0xc, wp->alloc_0x4->data, halfW, halfH, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&wp->texObj_0xc, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }

    if (wp->flags & 2) {
        GXSetTexCopySrc(0, 0, fbW, fbH);
        GXSetTexCopyDst(halfW, halfH, 0x39, GX_TRUE);
        wp->alloc_0x8 = smartAlloc(GXGetTexBufferSize(halfW, halfH, 0x39, GX_FALSE, 0), 3);
        GXCopyTex(wp->alloc_0x8->data, GX_FALSE);
        GXPixModeSync();
        GXInitTexObj(&wp->texObj_0x2c, wp->alloc_0x8->data, halfW, halfH, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&wp->texObj_0x2c, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}

void envCapture2(void) {
    u16 halfW = (u16)(gp->framebufferWidth / 2);
    u16 halfH = (u16)(gp->framebufferHeight / 2);

    if (wp->flags & 4) {
        GXSetTexCopySrc(0, 0, gp->framebufferWidth, gp->framebufferHeight);
        GXSetTexCopyDst(halfW, halfH, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(wp->blurBuf, GX_FALSE);
        GXPixModeSync();
        DCFlushRange(wp->blurBuf, GXGetTexBufferSize(halfW, halfH, GX_TF_RGB565, GX_FALSE, 0));
        GXInitTexObj(&wp->blurTexObj, wp->blurBuf, halfW, halfH, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&wp->blurTexObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }

    if (wp->flags & 0x10000000) {
        if ((wp->blurFlags & 1) && (wp->flags & 8)) {
            wp->flags &= ~4;
        }
        wp->flags |= 8;
    }
}

void envDisp(void) {
    f32 viewport[6];
    f32 proj[7];

    GXGetViewportv(viewport);
    GXGetProjectionv(proj);
    func_80063aa4();
    func_80064014();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(proj);
}

void envMain(void) {
    dispEntry(5, 14, 20.0f, (DispCallback *)envCapture, NULL);
    dispEntry(5, 14, 10.0f, (DispCallback *)envDisp, NULL);
    dispEntry(5, 14, 0.0f, (DispCallback *)envCapture2, NULL);
    wp->flags |= 0x02000000;

    if (wp->flags & 0x01000000) {
        u8 * buf = (u8 *)wp->alloc_0xe4->data;
        s32 y, x;
        for (y = 0; y < 32; y++) {
            u8 * row = buf + (y / 4) * 32;
            s32 ly = y % 4;
            for (x = 0; x < 32; x++) {
                s32 bx = x / 4;
                s32 lx = x % 4;
                f32 dx = (f32)x * 0.03125f - 0.5f;
                f32 dy = (f32)y * 0.03125f - 0.5f;
                f32 d;
                f32 s;
                u8 * dst;
                if (0.0f != dx || 0.0f != dy) {
                    d = (f32)sqrt(dx * dx + dy * dy);
                    f32 inv = 1.0f / d;
                    dx *= inv;
                    dy *= inv;
                } else {
                    d = 0.0f;
                }
                s = (f32)sin(0.1f * (f32)gp->frameCounter + 8.0f * d);
                dst = row + bx * 256 + (ly + lx * 4) * 2;
                dst[0] = (u8)(127.0f * (0.05f * (dx * s)) + 128.0f);
                dst[1] = (u8)(127.0f * (0.05f * (dy * s)) + 128.0f);
            }
        }
        DCFlushRange(buf, 0x800);
    }
}

void func_80063aa4(void) {
    s32 done = 0;
    EnvWork * w = wp;
    CamEntry * cam;
    f32 halfW, halfH;

    if ((w->flags & 0x10000000) && (w->flags & 8)) {

    cam = camGetPtr(11);
    GXSetProjection(camGetPtr(11)->projMtx, cam->projectionType);
    GXLoadPosMtxImm(camGetPtr(11)->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);

    if (w->blurDuration != 0) {
        f32 t = (f32)OSTicksToMilliseconds((u64)(gp->time - w->blurTime)) / (f32)w->blurDuration;
        u8 alpha;
        if (t > 1.0f) {
            t = 1.0f;
            done = 1;
        }
        if (w->blurFlags & 1) {
            alpha = (u8)(255.0f * (1.0f - t));
        } else {
            alpha = (u8)(120.0f * (1.0f - t) + 128.0f);
        }
        GXColor kcol = { 255, 255, 255, 255 };
        kcol.a = alpha;
        GXSetTevKColor(GX_KCOLOR0, kcol);
    } else {
        GXColor c = { 255, 255, 255, 160 };
        GXSetTevKColor(GX_KCOLOR0, c);
    }

    GXLoadTexObj(&wp->blurTexObj, GX_TEXMAP0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    halfH = (f32)gp->framebufferHeight * 0.5f;
    halfW = (f32)gp->framebufferWidth * 0.5f;
    halfW = halfH * camGetPtr(11)->aspect;

    GXPosition3f32(-halfW, halfH, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(halfW, halfH, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(halfW, -halfH, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-halfW, -halfH, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);

    if (done) {
        wp->flags &= ~4;
        wp->flags &= ~0x10000000;
        __memFree(HEAP_MAP, wp->blurBuf);
    }
    }
}

void func_80063f20(s32 flag, s32 duration) {
    struct EnvBlur {
        u16 flags;
        u8 unk_0x2[6];
        s64 time;
        s32 duration;
        s32 unk_0x14;
    } * p;
    p = (struct EnvBlur *)&wp->blurFlags;
    wp->flags |= 0x10000000;
    wp->flags |= 0x00000004;
    wp->flags &= ~0x00000008;
    memset(p, 0, 0x18);
    p->time = gp->time;
    p->duration = duration;
    if (flag != 0) {
        p->flags |= 1;
    }
    wp->blurBuf = __memAlloc(HEAP_MAP, GXGetTexBufferSize((u16)(gp->framebufferWidth / 2), (u16)(gp->framebufferHeight / 2), GX_TF_RGB565, GX_FALSE, 0));
}

s32 func_80064004(void) {
    return (s32)((wp->flags >> 28) & 1);
}

void func_80064014(void) {
    GXTexObj texObj;
    Mtx34 scaleMtx;
    GXColor kcol;
    u8 * buf;
    s32 y, x;
    CamEntry * cam;
    f32 h, w;

    if (!(wp->flags & 0x20000000)) {
        return;
    }

    buf = (u8 *)smartAlloc(GXGetTexBufferSize(0x260, 0x1e0, GX_TF_RGBA8, GX_FALSE, 0), 4)->data;
    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
    GXSetTexCopyDst(0x260, 0x1e0, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(buf, GX_FALSE);
    GXPixModeSync();
    GXInitTexObj(&texObj, buf, 0x260, 0x1e0, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    PSMTXScale(scaleMtx, 4.0f, 4.0f, 4.0f);
    GXLoadTexMtxImm(scaleMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_C0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);

    wp->alpha_0xec += 3;
    if (wp->alpha_0xec > 255) {
        wp->alpha_0xec = 255;
    }
    kcol.r = 0;
    kcol.g = 0;
    kcol.b = 0;
    kcol.a = (u8)wp->alpha_0xec;
    GXSetTevColor(GX_TEVREG0, kcol);

    buf = (u8 *)smartAlloc(GXGetTexBufferSize(32, 32, GX_TF_IA8, GX_FALSE, 0), 4)->data;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {
            f32 dx = (f32)x * 0.03125f - 0.5f;
            f32 dy = (f32)y * 0.03125f - 0.5f;
            f32 d = 0.0f;
            f32 s;
            s32 offset;
            if (0.0f != dx || 0.0f != dy) {
                f32 dist = (f32)sqrt(dx * dx + dy * dy);
                f32 inv = 1.0f / dist;
                dx *= inv;
                dy *= inv;
                d = dist;
            }
            s = (f32)sin(0.1f * (f32)gp->frameCounter + 3.0f * d);
            offset = ((y >> 2) << 8) + ((x >> 2) << 5) + ((y & 3) << 3) + ((x & 3) << 1);
            buf[offset] = (u8)(127.0f * (0.1f * (dx * s)) + 128.0f);
            buf[offset + 1] = (u8)(127.0f * (0.1f * (dy * s)) + 128.0f);
        }
    }
    DCFlushRange(buf, 0x800);
    GXInitTexObj(&texObj, buf, 32, 32, GX_TF_IA8, GX_MIRROR, GX_MIRROR, GX_FALSE);
    GXLoadTexObj(&texObj, GX_TEXMAP1);

    {
        static const f32 indMtx[2][3] = {
            { 0.5f, 0.0f, 0.0f },
            { 0.0f, 0.5f, 0.0f },
        };
        GXSetIndTexMtx(GX_ITM_0, (f32 (*)[3])indMtx, 1);
    }
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetNumIndStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);

    cam = camGetPtr(11);
    GXSetProjection(cam->projMtx, cam->projectionType);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    h = (f32)gp->framebufferHeight;
    w = h * cam->aspect;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w * 0.5f, h * 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-w * 0.5f, -h * 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(w * 0.5f, -h * 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(w * 0.5f, h * 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);

    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

void func_800646b8(void) {
    wp->alpha_0xec = 0;
    wp->flags |= 0x20000000;
}

void func_800646d8(EnvUnkStruct * p) {
    static const GXTexMtx texMtxTable[10] = {
        GX_TEXMTX0, GX_TEXMTX1, GX_TEXMTX2, GX_TEXMTX3, GX_TEXMTX4,
        GX_TEXMTX5, GX_TEXMTX6, GX_TEXMTX7, GX_TEXMTX8, GX_TEXMTX9
    };
    s32 stage = p->stage;
    s32 texMapId = p->texMapId;
    s32 texCoordId = p->texCoordId;
    s32 indStage = p->indStage;
    CamEntry * cam = camGetCurPtr();
    u16 fbW = gp->framebufferWidth;
    u16 fbH = gp->framebufferHeight;
    u16 halfW = (u16)(fbW / 2);
    u16 halfH = (u16)(fbH / 2);
    GXTexObj texObj;
    Mtx34 lightMtx;
    f32 indMtx[2][3];
    GXTexMtx texMtx;

    if ((wp->flags & 0x01000000) && wp->alloc_0xe0 != NULL && wp->alloc_0xe4 != NULL) {
        if (wp->flags & 0x02000000) {
        wp->flags &= ~0x02000000;
        void * data = wp->alloc_0xe0->data;
        GXSetTexCopySrc(0, 0, fbW, fbH);
        GXSetTexCopyDst(halfW, halfH, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(data, GX_FALSE);
        GXPixModeSync();
    }

    GXInitTexObj(&texObj, wp->alloc_0xe0->data, halfW, halfH, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, texMapId);

    GXInitTexObj(&texObj, wp->alloc_0xe4->data, 32, 32, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, texMapId + 1);

    if (cam->projectionType == 1) {
        C_MTXLightOrtho(lightMtx, cam->bottom, cam->top, cam->left, cam->right, 0.5f, 0.5f, 0.5f, 0.5f);
        PSMTXConcat(lightMtx, cam->viewMtx, lightMtx);
    } else {
        C_MTXLightPerspective(lightMtx, cam->fovY, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
        PSMTXConcat(lightMtx, cam->viewMtx, lightMtx);
    }
    PSMTXConcat(lightMtx, *p->mtx, lightMtx);

    texMtx = texMtxTable[texMapId];
    GXSetTexCoordGen2(texCoordId, GX_TG_MTX3x4, GX_TG_POS, texMtx, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexMtxImm(lightMtx, texMtx, GX_MTX3x4);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(stage, texCoordId, texMapId, GX_COLOR_NULL);
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(stage, 0, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);

    {
        GXColor kcol = {0, 0, 0, 0};
        kcol.a = wp->tevAlpha;
        GXSetTevColor(GX_TEVREG0, kcol);
    }

    indMtx[0][0] = 0.5f;
    indMtx[0][1] = 0.0f;
    indMtx[0][2] = 0.0f;
    indMtx[1][0] = 0.0f;
    indMtx[1][1] = 0.5f;
    indMtx[1][2] = 0.0f;
    GXSetIndTexMtx(GX_ITM_0, indMtx, 0);
    GXSetIndTexOrder(indStage, texCoordId, texMapId + 1);
    GXSetIndTexCoordScale(indStage, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(stage, indStage, GX_TRUE, GX_FALSE, GX_ITM_0);

    p->stage = stage + 1;
    p->texCoordId = texCoordId + 1;
    p->indStage = indStage + 1;
    p->texMapId = texMapId + 2;
    }
}

void func_80064a58(EnvUnkStruct * p) {
    func_800646d8(p);
}

void func_80064a5c(u8 alpha) {
    wp->tevAlpha = alpha;
}

void func_80064a68(void) {
    u16 halfW = (u16)(gp->framebufferWidth / 2);
    u16 halfH = (u16)(gp->framebufferHeight / 2);
    if (!(wp->flags & 0x01000000)) {
        wp->flags |= 0x01000000;
        wp->alloc_0xe0 = smartAlloc(GXGetTexBufferSize(halfW, halfH, GX_TF_RGB565, GX_FALSE, 0), 1);
        wp->alloc_0xe4 = smartAlloc(GXGetTexBufferSize(32, 32, GX_TF_IA8, GX_FALSE, 0), 1);
    }
}

void func_80064af8(void) {
    if (wp->flags & 0x01000000) {
        wp->flags &= ~0x01000000;
        smartFree(wp->alloc_0xe0);
        smartFree(wp->alloc_0xe4);
        wp->alloc_0xe0 = NULL;
        wp->alloc_0xe4 = NULL;
    }
}

}
