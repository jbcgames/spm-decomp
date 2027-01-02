#include <common.h>

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef f32 Mtx[3][4];

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x54];
    Mtx viewMtx;
} CamWork;

typedef struct {
    u8 pad0[0x8];
    Vec pos;
    Vec scale;
    u8 unk20;
    u8 pad21[3];
    f32 unk24;
} EffWork800c115c;

typedef struct {
    u8 pad0[0xc];
    EffWork800c115c *wp;
} EffEntry800c115c;

typedef struct {
    u8 pad0[0x14];
    u32 frameCount;
} GlobalWork;

extern GlobalWork *gp;

#ifdef __cplusplus
extern "C" {
#endif
CamWork *camGetPtr(s32 id);
void GXSetCullMode(s32 mode);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevOp(s32 id, s32 mode);
void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
void GXSetNumTexGens(u8 nTexGens);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
double sin(double x);
void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
void func_800c115c(s32 camId, EffEntry800c115c *entry);
#ifdef __cplusplus
}
#endif

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)
#define GX_FIFO_U8  (*(volatile u8 *)0xCC008000)

static inline void gxPos3f32(f32 x, f32 y, f32 z) {
    GX_FIFO_F32 = x;
    GX_FIFO_F32 = y;
    GX_FIFO_F32 = z;
}

static inline void gxColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GX_FIFO_U8 = r;
    GX_FIFO_U8 = g;
    GX_FIFO_U8 = b;
    GX_FIFO_U8 = a;
}

void func_800c115c(s32 camId, EffEntry800c115c *entry) {
    EffWork800c115c *wp = entry->wp;
    CamWork *cam = camGetPtr(camId);

    if (!wp->unk20) {
        return;
    }

    GXSetCullMode(0);
    {
        GXColor fogColor = { 0xFF, 0xFF, 0xFF, 0xFF };
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    }
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetTevSwapMode(0, 0, 0);
    GXSetNumTexGens(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);

    {
        Mtx m1, m2;
        PSMTXTrans(m1, wp->pos.x, wp->pos.y, wp->pos.z);
        PSMTXScale(m2, wp->scale.x, wp->scale.y, wp->scale.z);
        PSMTXConcat(m1, m2, m1);
        PSMTXConcat(cam->viewMtx, m1, m1);
        GXLoadPosMtxImm(m1, 0);
        GXSetCurrentMtx(0);
    }

    {
        Vec v0 = { -0.5f, 0.0f, -0.5f };
        Vec v1 = { 0.5f, 1.0f, 0.5f };
        s32 a0 = (s32)(100.0f * (f32)sin(3.141592f * (f32)(gp->frameCount * 4) / 180.0f)) + 100;
        s32 a1 = (s32)(100.0f * (f32)sin(3.141592f * (f32)(gp->frameCount * 5) / 180.0f)) + 100;
        s32 a2 = (s32)(100.0f * (f32)sin(3.141592f * (f32)(gp->frameCount * 6) / 180.0f)) + 100;

        if (wp->unk24 != 1.0f) {
            a0 = (u8)((f32)a0 * wp->unk24);
            a1 = (u8)((f32)a1 * wp->unk24);
            a2 = (u8)((f32)a2 * wp->unk24);
        }

        GXBegin(0x80, 0, 4);
        gxPos3f32(v0.x, v0.y, v0.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v0.x, v1.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v0.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v0.x, v0.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);

        GXBegin(0x80, 0, 4);
        gxPos3f32(v1.x, v0.y, v0.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v1.x, v1.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v1.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v1.x, v0.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);

        GXBegin(0x80, 0, 4);
        gxPos3f32(v0.x, v0.y, v0.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v1.x, v0.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v1.x, v0.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v0.x, v0.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);

        GXBegin(0x80, 0, 4);
        gxPos3f32(v0.x, v1.y, v0.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v1.x, v1.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v1.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v0.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);

        GXBegin(0x80, 0, 4);
        gxPos3f32(v0.x, v0.y, v0.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v0.x, v1.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v1.x, v1.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v1.x, v0.y, v0.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);

        GXBegin(0x80, 0, 4);
        gxPos3f32(v0.x, v0.y, v1.z);
        gxColor4u8(0xf0, 0xf0, 0x64, (u8)a0);
        gxPos3f32(v0.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
        gxPos3f32(v1.x, v1.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a2);
        gxPos3f32(v1.x, v0.y, v1.z);
        gxColor4u8(0xff, 0xff, 0xff, (u8)a1);
    }
}
