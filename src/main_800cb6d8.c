#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    u32 pad[8];
} GXTexObj;

typedef struct {
    u8 pad00[0x54];
    Mtx34 viewMtx;
} Cam800cb6d8;

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 unk14;
    f32 rotAngle;
    f32 axisAngle;
    u8 pad20[0x10];
} Work800cb6d8;

typedef struct {
    u8 pad00[0x8];
    s32 count;
    Work800cb6d8 *wp;
} Entry800cb6d8;

extern "C" {
Cam800cb6d8 *camGetPtr(s32 id);
void effGetTexObj(s32 id, GXTexObj *obj);
f64 cos(f64 x);
f64 sin(f64 x);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXRotAxisRad(Mtx34 m, const Vec3 *axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetNumTexGens(u8 nTexGens);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevOp(s32 stage, s32 mode);
void GXSetCullMode(s32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXLoadTexObj(const GXTexObj *obj, s32 id);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXDrawCube(void);

void func_800cb6d8(s32 camId, Entry800cb6d8 *eff);
}

void func_800cb6d8(s32 camId, Entry800cb6d8 *eff) {
    s32 type;
    Work800cb6d8 *wp;
    Cam800cb6d8 *cam;
    wp = eff->wp;
    cam = camGetPtr(camId);
    type = wp->type;
    Mtx34 mtx1;
    Mtx34 rotMtx;
    Mtx34 scaleMtx;
    Mtx34 baseMtx;
    GXTexObj texObj;

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);

    PSMTXTrans(mtx1, wp->x, wp->y, wp->z);
    PSMTXScale(scaleMtx, wp->scale, wp->scale, wp->scale);
    PSMTXConcat(mtx1, scaleMtx, mtx1);
    PSMTXConcat(cam->viewMtx, mtx1, baseMtx);

    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOp(0, 0);
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    if (type < 6) {
        effGetTexObj((type % 3) + 18, &texObj);
        GXLoadTexObj(&texObj, 0);
    } else {
        effGetTexObj(21, &texObj);
        GXLoadTexObj(&texObj, 0);
    }

    GXColor shadowCol = {0x00, 0x00, 0x00, 0x80};
    GXSetChanMatColor(4, shadowCol);
    wp = eff->wp;
    wp++;
    for (s32 i = 1; i < eff->count; i++, wp++) {
        Vec3 axis = {0.0f, 0.0f, 0.0f};
        axis.x = (f32)cos(0.0174532924f * wp->axisAngle);
        axis.z = (f32)sin(0.0174532924f * wp->axisAngle);
        PSMTXTrans(mtx1, 5.0f + wp->x, wp->y - 5.0f, wp->z);
        PSMTXScale(scaleMtx, wp->scale, wp->scale, wp->scale);
        PSMTXConcat(mtx1, scaleMtx, mtx1);
        PSMTXRotAxisRad(rotMtx, &axis, 0.0174532924f * -wp->rotAngle);
        PSMTXConcat(mtx1, rotMtx, mtx1);
        PSMTXConcat(baseMtx, mtx1, mtx1);
        GXLoadPosMtxImm(mtx1, 0);
        GXSetCurrentMtx(0);
        GXDrawCube();
    }

    GXColor mainCol = {0xff, 0xff, 0xff, 0xff};
    GXSetChanMatColor(4, mainCol);
    wp = eff->wp;
    wp++;
    for (s32 i = 1; i < eff->count; i++, wp++) {
        Vec3 axis = {0.0f, 0.0f, 0.0f};
        axis.x = (f32)cos(0.0174532924f * wp->axisAngle);
        axis.z = (f32)sin(0.0174532924f * wp->axisAngle);
        PSMTXTrans(mtx1, wp->x, wp->y, wp->z);
        PSMTXScale(scaleMtx, wp->scale, wp->scale, wp->scale);
        PSMTXConcat(mtx1, scaleMtx, mtx1);
        PSMTXRotAxisRad(rotMtx, &axis, 0.0174532924f * -wp->rotAngle);
        PSMTXConcat(mtx1, rotMtx, mtx1);
        PSMTXConcat(baseMtx, mtx1, mtx1);
        GXLoadPosMtxImm(mtx1, 0);
        GXSetCurrentMtx(0);
        GXDrawCube();
    }
}
