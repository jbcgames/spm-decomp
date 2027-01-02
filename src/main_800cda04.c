#include <common.h>

typedef f32 Mtx[3][4];

typedef struct {
    u32 data[8];
} GXTexObj800cda04;

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    f32 rotZ;
    s32 val;
    u32 pad20;
    u32 timer;
    u8 alpha;
} Work800cda04;

typedef struct {
    u8 pad00[0xc];
    Work800cda04 *work;
} Eff800cda04;

typedef struct {
    u8 pad00[0x54];
    Mtx viewMtx;
    u8 pad84[0xfc];
    f32 rotY;
} Cam800cda04;

extern "C" {
extern u16 lbl_8040a560[];

Cam800cda04 *camGetPtr(s32 id);
void effGetTexObj(s32 id, GXTexObj800cda04 *texObj);
void iconGetTexObj(GXTexObj800cda04 *texObj, s32 id);
void GXLoadTexObj(GXTexObj800cda04 *texObj, s32 id);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
void GXSetNumTexGens(u8 num);
void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postMtx);
void GXLoadTexMtxImm(Mtx mtx, u32 id, s32 type);
void GXSetNumTevStages(u8 num);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevOp(s32 stage, s32 mode);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXLoadPosMtxImm(Mtx mtx, u32 pnidx);
void GXSetCurrentMtx(u32 id);
void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
void PSMTXIdentity(Mtx m);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void func_800cd814(s32 a, s32 alpha, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6);

void func_800cda04(s32 camId, Eff800cda04 *eff);
}

void func_800cda04(s32 camId, Eff800cda04 *eff) {
    Mtx mtx118;
    Mtx mtxE8;
    Mtx mtxB8;
    Mtx mtx88;
    Mtx mtx58;
    Mtx mtx28;
    GXTexObj800cda04 texObj;

    Work800cda04 *work = eff->work;
    Cam800cda04 *cam = camGetPtr(camId);
    s32 val = work->val;
    s32 type = work->type;
    s32 alpha = work->alpha;

    effGetTexObj(0xe, &texObj);
    GXLoadTexObj(&texObj, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    if (val < 0) {
        PSMTXRotRad(mtxE8, 'z', 3.14159274f);
    } else {
        PSMTXIdentity(mtxE8);
    }
    GXLoadTexMtxImm(mtxE8, 0x1e, 1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);

    PSMTXTrans(mtx118, work->x, work->y, work->z);
    PSMTXRotRad(mtxE8, 'y', 0.0174532924f * -camGetPtr(camId)->rotY);
    PSMTXConcat(mtx118, mtxE8, mtx118);
    PSMTXRotRad(mtxE8, 'z', 0.0174532924f * work->rotZ);
    PSMTXConcat(mtx118, mtxE8, mtx58);
    PSMTXScale(mtxB8, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(mtx58, mtxB8, mtx28);
    PSMTXConcat(cam->viewMtx, mtx58, mtx88);
    GXLoadPosMtxImm(mtx88, 0);
    GXSetCurrentMtx(0);

    if (type == 0 || type == 2) {
        func_800cd814(1, alpha, -12.0f, 24.0f, 24.0f, 24.0f, 1.0f, 1.0f);
    } else {
        func_800cd814(2, alpha, -12.0f, 24.0f, 24.0f, 24.0f, 1.0f, 1.0f);
    }

    iconGetTexObj(&texObj, lbl_8040a560[__abs(val) % 10]);
    GXLoadTexObj(&texObj, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    if (val >= 0) {
        PSMTXTrans(mtx118, 5.0f, 0.0f, 1.0f);
    } else {
        PSMTXTrans(mtx118, 5.0f, 7.0f, 1.0f);
    }
    if (work->timer < 0xf) {
        PSMTXConcat(mtx58, mtx118, mtx88);
    } else {
        PSMTXConcat(mtx28, mtx118, mtx88);
    }
    PSMTXConcat(cam->viewMtx, mtx88, mtx88);
    GXLoadPosMtxImm(mtx88, 0);
    func_800cd814(0, alpha, -8.0f, 16.0f, 16.0f, 16.0f, 1.0f, 1.0f);

    if (val >= 0) {
        iconGetTexObj(&texObj, 0xb0);
        GXLoadTexObj(&texObj, 0);
        PSMTXTrans(mtx118, -5.0f, 0.0f, 1.0f);
    } else {
        iconGetTexObj(&texObj, 0xb1);
        GXLoadTexObj(&texObj, 0);
        PSMTXTrans(mtx118, -5.0f, 7.0f, 1.0f);
    }
    if (work->timer < 0xf) {
        PSMTXConcat(mtx58, mtx118, mtx88);
    } else {
        PSMTXConcat(mtx28, mtx118, mtx88);
    }
    PSMTXConcat(cam->viewMtx, mtx88, mtx88);
    GXLoadPosMtxImm(mtx88, 0);
    func_800cd814(0, alpha, -8.0f, 16.0f, 16.0f, 16.0f, 1.0f, 1.0f);
}
