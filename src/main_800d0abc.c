#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 pad[8];
} GXTexObj;

typedef struct {
    /* 0x000 */ u8 pad00[0x54];
    /* 0x054 */ Mtx34 viewMtx;
    /* 0x084 */ u8 pad84[0xFC];
    /* 0x180 */ f32 rotY;
} Cam800d0abc;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 scaleX;
    /* 0x18 */ f32 scaleY;
    /* 0x1C */ s32 alpha;
    /* 0x20 */ u32 unk20;
    /* 0x24 */ s32 hidden;
} Work800d0abc;

typedef struct {
    /* 0x00 */ u8 pad00[0x8];
    /* 0x08 */ s32 count;
    /* 0x0C */ Work800d0abc *work;
} Entry800d0abc;

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

extern "C" {
Cam800d0abc *camGetPtr(s32 id);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
void GXSetNumTexGens(u8 num);
void GXSetTexCoordGen2(s32 dst, s32 type, s32 src, u32 mtx, s32 norm, u32 postMtx);
void GXSetNumTevStages(u8 num);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevOp(s32 stage, s32 mode);
void PSMTXTrans(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 dest, char axis, f32 rad);
void PSMTXScale(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXSetChanMatColor(s32 chan, GXColor color);
void effGetTexObj(s32 id, GXTexObj *obj);
void GXLoadTexObj(const GXTexObj *obj, s32 id);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetCurrentMtx(u32 id);
u16 GXGetTexObjWidth(const GXTexObj *obj);
u16 GXGetTexObjHeight(const GXTexObj *obj);
void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
void func_800d0abc(s32 camId, Entry800d0abc *entry);
}

void func_800d0abc(s32 camId, Entry800d0abc *entry) {
    Work800d0abc *wp = entry->work;
    Cam800d0abc *cam = camGetPtr(camId);
    Mtx34 baseMtx;
    Mtx34 mtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    GXTexObj texObj;
    s32 i;

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);

    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * -camGetPtr(camId)->rotY);
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXScale(scaleMtx, wp->scaleX, wp->scaleY, 1.0f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    PSMTXConcat(cam->viewMtx, mtx, baseMtx);

    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    wp++;
    for (i = 1; i < entry->count; i++, wp++) {
        if (wp->hidden == 0) {
            f32 w;
            f32 h;
            GXSetChanMatColor(4, (GXColor){0xFF, 0xFF, 0xFF, (u8)wp->alpha});

            effGetTexObj(wp->type % 10 + 0x23, &texObj);
            GXLoadTexObj(&texObj, 0);

            PSMTXTrans(mtx, wp->x, wp->y, wp->z);
            PSMTXRotRad(rotMtx, 'z', 0.017453292f * wp->rotZ);
            PSMTXConcat(mtx, rotMtx, mtx);
            PSMTXScale(scaleMtx, wp->scaleX, wp->scaleY, 1.0f);
            PSMTXConcat(mtx, scaleMtx, mtx);
            PSMTXConcat(baseMtx, mtx, mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXSetCurrentMtx(0);

            w = (f32)GXGetTexObjWidth(&texObj);
            h = (f32)GXGetTexObjHeight(&texObj);

            if (wp->type != 1) {
                GXBegin(0x80, 0, 4);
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
            } else {
                GXBegin(0x80, 0, 4);
                GX_FIFO_F32 = -w / 2.0f;
                GX_FIFO_F32 = h;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 0.0f;

                GX_FIFO_F32 = w / 2.0f;
                GX_FIFO_F32 = h;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 1.0f;
                GX_FIFO_F32 = 0.0f;

                GX_FIFO_F32 = w / 2.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 1.0f;
                GX_FIFO_F32 = 1.0f;

                GX_FIFO_F32 = -w / 2.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 0.0f;
                GX_FIFO_F32 = 1.0f;
            }
        }
    }
}
