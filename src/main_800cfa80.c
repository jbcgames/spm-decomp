#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 pad[8];
} GXTexObj;

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 pad04[0x50];
    /* 0x54 */ Mtx34 viewMtx;
} Cam800cfa80;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 rotZ;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s32 alpha;
    /* 0x30 */ s32 texId;
} Work800cfa80;

typedef struct {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ Work800cfa80 *work;
} Entry800cfa80;

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

extern "C" {
extern const s32 lbl_8040a758[];
Cam800cfa80 *camGetPtr(s32 id);
void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetZCompLoc(s32 beforeTex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZMode(s32 compareEnable, s32 func, s32 updateEnable);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
void GXSetNumTexGens(u8 num);
void GXSetTexCoordGen2(s32 dst, s32 type, s32 src, u32 mtx, s32 norm, u32 postMtx);
void GXSetNumTevStages(u8 num);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevOp(s32 stage, s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXSetCullMode(s32 mode);
void PSMTXTrans(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 dest, char axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void effGetTexObj(s32 id, GXTexObj *obj);
void GXLoadTexObj(const GXTexObj *obj, s32 id);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
u16 GXGetTexObjWidth(const GXTexObj *obj);
u16 GXGetTexObjHeight(const GXTexObj *obj);
void func_800cfa80(s32 camId, Entry800cfa80 *entry);
}

void func_800cfa80(s32 camId, Entry800cfa80 *entry) {
    Cam800cfa80 *cam = camGetPtr(camId);
    Work800cfa80 *wp = entry->work;
    Mtx34 mtx;
    Mtx34 rotMtx;
    Mtx34 baseMtx;
    GXTexObj texObj;
    f32 x;
    s32 i;
    s32 count;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetCullMode(0);

    x = wp->x;
    if (camGetPtr(11)->flags & 0x10000000) {
        x *= 4.0f / 3.0f;
    }
    PSMTXTrans(mtx, x, wp->y, wp->z);
    PSMTXConcat(cam->viewMtx, mtx, baseMtx);

    count = lbl_8040a758[wp->type];
    wp++;
    for (i = 1; i < count; i++, wp++) {
        f32 w;
        f32 h;

        effGetTexObj(wp->texId + 0x1C, &texObj);
        GXLoadTexObj(&texObj, 0);

        x = wp->x;
        if (camGetPtr(11)->flags & 0x10000000) {
            x *= 4.0f / 3.0f;
        }

        GXSetChanMatColor(4, (GXColor){0xFF, 0xFF, 0xFF, (u8)wp->alpha});

        PSMTXTrans(mtx, x, wp->y, wp->z);
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * wp->rotZ);
        PSMTXConcat(mtx, rotMtx, mtx);
        PSMTXConcat(baseMtx, mtx, mtx);
        GXLoadPosMtxImm(mtx, 0);
        GXSetCurrentMtx(0);

        GXBegin(0x80, 0, 4);
        w = (f32)GXGetTexObjWidth(&texObj) / 2.0f;
        h = (f32)GXGetTexObjHeight(&texObj) / 2.0f;
        w *= 1.5f;
        h *= 1.5f;

        GX_FIFO_F32 = -w / 2.0f;
        GX_FIFO_F32 = h / 2.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 0.0f;

        GX_FIFO_F32 = w / 2.0f;
        GX_FIFO_F32 = h / 2.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 1.0f;
        GX_FIFO_F32 = 0.0f;

        GX_FIFO_F32 = w / 2.0f;
        GX_FIFO_F32 = -h / 2.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 1.0f;
        GX_FIFO_F32 = 1.0f;

        GX_FIFO_F32 = -w / 2.0f;
        GX_FIFO_F32 = -h / 2.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 0.0f;
        GX_FIFO_F32 = 1.0f;
    }
}
