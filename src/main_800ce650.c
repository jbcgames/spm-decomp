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
    u8 pad84[0xfc];
    f32 unk180;
} CamWork;

typedef struct {
    s32 active;
    f32 scale;
    f32 thickness;
    s32 delay;
} Ring800ce650;

typedef struct {
    s32 active;      // 0x00 (0x50)
    Vec pos;         // 0x04 (0x54)
    u8 pad10[0xc];   // 0x10
    f32 scale;       // 0x1c (0x6c)
    u8 pad20[0x14];  // 0x20
    s32 delay;       // 0x34 (0x84)
    s32 type;        // 0x38 (0x88)
    s32 quadActive;  // 0x3c (0x8c)
    f32 quadX;       // 0x40 (0x90)
    f32 quadY;       // 0x44 (0x94)
} Item800ce650;

typedef struct {
    s32 mode;               // 0x00
    Vec pos;                // 0x04
    u8 pad10[0x8];          // 0x10
    s32 poseId0;            // 0x18
    s32 poseId1;            // 0x1c
    Ring800ce650 rings[3];  // 0x20 (size 0x30)
    Item800ce650 items[24]; // 0x50 (stride 0x48)
} EffWork800ce650;

typedef struct {
    u8 pad0[0xc];
    EffWork800ce650 *wp;
} EffEntry800ce650;

#ifdef __cplusplus
extern "C" {
#endif
CamWork *camGetPtr(s32 id);
void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXSetNumTexGens(u8 nTexGens);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOp(s32 id, s32 mode);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
double sin(double x);
double cos(double x);
void gxsubInit(void);
void gxsubDrawQuad(f32 x, f32 y, f32 w, f32 h, GXColor color);
void animPoseDrawMtx(s32 id, Mtx mtx, s32 xluStage, f32 rotY, f32 scale);
void func_800ce650(s32 camId, EffEntry800ce650 *entry);
#ifdef __cplusplus
}
#endif

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

static inline void gxPos3f32(f32 x, f32 y, f32 z) {
    GX_FIFO_F32 = x;
    GX_FIFO_F32 = y;
    GX_FIFO_F32 = z;
}

void func_800ce650(s32 camId, EffEntry800ce650 *entry) {
    EffWork800ce650 *wp = entry->wp;
    CamWork *cam = camGetPtr(camId);
    Mtx mtxBase;
    Mtx mtxTrans;
    Mtx mtxScale;
    Mtx mtxRot;
    u32 u;
    s32 i, j;

    GXSetBlendMode(0, 1, 0, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    {
        GXColor col = { 0xE6, 0xE6, 0xE6, 0xFF };
        GXSetChanMatColor(4, col);
    }
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xff, 0xff, 4);

    PSMTXTrans(mtxTrans, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXRotRad(mtxRot, 'y', 0.017453292f * -camGetPtr(camId)->unk180);
    PSMTXConcat(mtxTrans, mtxRot, mtxBase);

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    for (i = 0; i < 3; i++) {
        if (wp->rings[i].active != 0 && wp->rings[i].delay <= 0) {
            PSMTXScale(mtxScale, wp->rings[i].scale, wp->rings[i].scale, wp->rings[i].scale);
            PSMTXConcat(mtxBase, mtxScale, mtxTrans);
            PSMTXConcat(cam->viewMtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, 0);
            GXSetCurrentMtx(0);

            GXBegin(0x98, 0, 0x40);
            for (j = 0; j < 0x20; j++) {
                f32 s;
                f32 angle = (6.2831855f * (f32)j) / 31.0f;
                s = (f32)sin(angle);
                f32 c = (f32)cos(angle);
                f32 inner = 1.0f - wp->rings[i].thickness;
                gxPos3f32(s, c, 0.0f);
                gxPos3f32(inner * s, inner * c, 0.0f);
            }
        }
    }

    gxsubInit();
    for (u = 0; u < 24; u++) {
        if (wp->items[u].quadActive != 0) {
            f32 h = -60.0f * wp->items[u].scale;
            f32 x = wp->items[u].quadX;
            f32 y = wp->items[u].quadY;
            f32 w = wp->items[u].pos.x - x;
            if (wp->mode == 1) {
                x *= -1.0f;
                w *= -1.0f;
            }
            if (y < -180.0f) {
                y = -180.0f;
            }
            if (y - h > 180.0f) {
                h = y - 180.0f;
            }
            {
                GXColor col = { 0, 0, 0, 0xFF };
                gxsubDrawQuad(x, y, w, h, col);
            }
        }
    }

    for (u = 0; u < 24; u++) {
        f32 rotY = 180.0f;
        if (wp->items[u].active != 0 && wp->items[u].delay <= 0) {
            if (wp->mode != 1) {
                PSMTXTrans(mtxTrans, wp->items[u].pos.x, wp->items[u].pos.y, wp->items[u].pos.z);
            } else {
                PSMTXTrans(mtxTrans, -wp->items[u].pos.x, wp->items[u].pos.y, wp->items[u].pos.z);
                PSMTXScale(mtxScale, 0.1f, 0.1f, 0.0f);
                PSMTXConcat(mtxTrans, mtxScale, mtxTrans);
                rotY = 0.0f;
            }
            if (wp->items[u].type == 0) {
                animPoseDrawMtx(wp->poseId1, mtxTrans, 2, rotY, 10.0f * wp->items[u].scale);
            } else {
                animPoseDrawMtx(wp->poseId0, mtxTrans, 2, rotY, 10.0f * wp->items[u].scale);
            }
        }
    }
}
