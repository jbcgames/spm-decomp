#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/icondrv.h>

extern "C" {
#undef PSMTXRotRad
#undef PSMTXConcat
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);

extern const f32 lbl_80cf17b8[];
extern const GXColor lbl_80cf1430;

typedef struct {
    u8 pad00[0x38];
    f32 f38;
} Rel45a10Tbl; // size 0x3c

extern Rel45a10Tbl lbl_80e56fc0[];

typedef struct {
    u8 pad00[0x10];
    s32 f10;        // 0x10
    u8 pad14[0xc];  // 0x14
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    f32 f30;        // 0x30
    f32 f34;        // 0x34
    f32 f38;        // 0x38
    u8 pad3c[4];    // 0x3c
    f32 f40;        // 0x40
    u8 pad44[0x14]; // 0x44
    Mtx34 mtx;      // 0x58
    u8 pad88[0x18]; // 0x88
    f32 fa0;        // 0xa0
    u8 pada4[4];    // 0xa4
    f32 fa8;        // 0xa8
} Rel45a10Obj;

void func_80c8b30c(s32 camId, void *param);
void func_80c8b384(s32 camId, Rel45a10Obj *obj);

void func_80c8b30c(s32 camId, void *param) {
    Mtx34 mtx;
    f32 *p = (f32 *)param;
    (void)camId;
    PSMTXTrans(mtx, p[4], p[5] - lbl_80cf17b8[2], p[6]);
    {
        GXColor col = lbl_80cf1430;
        iconDispGxCol(mtx, 0x10, 0x19a, col);
    }
}

void func_80c8b384(s32 camId, Rel45a10Obj *obj) {
    Mtx34 m;
    Mtx34 mt;
    Mtx34 mrx;
    Mtx34 mry;
    Mtx34 mrz;
    Mtx34 ms;
    f32 rotY = obj->f40 + (obj->f34 + obj->fa0);
    Rel45a10Tbl *tbl = &lbl_80e56fc0[obj->f20];
    f32 sc;
    (void)camId;
    PSMTXIdentity(m);
    PSMTXTrans(mt, obj->pos.x, obj->pos.y, obj->pos.z);
    PSMTXRotRad(mrx, 'x', lbl_80cf17b8[39] * obj->f30);
    PSMTXRotRad(mry, 'y', lbl_80cf17b8[39] * rotY);
    PSMTXRotRad(mrz, 'z', lbl_80cf17b8[39] * obj->f38);
    sc = tbl->f38 * obj->fa8;
    PSMTXScale(ms, sc, sc, sc);
    PSMTXConcat(ms, m, m);
    PSMTXConcat(mrz, m, m);
    if (rotY > lbl_80cf17b8[29] && rotY < lbl_80cf17b8[42]) {
        Mtx34 mflip;
        PSMTXScale(mflip, lbl_80cf17b8[12], lbl_80cf17b8[12], lbl_80cf17b8[6]);
        PSMTXConcat(mflip, m, m);
    }
    PSMTXConcat(mry, m, m);
    PSMTXConcat(mrx, m, m);
    PSMTXConcat(mt, m, m);
    PSMTXCopy(m, obj->mtx);
    animPoseDrawMtx(obj->f10, m, 1, lbl_80cf17b8[0], lbl_80cf17b8[14]);
    animPoseDrawMtx(obj->f10, m, 2, lbl_80cf17b8[0], lbl_80cf17b8[14]);
    animPoseDrawMtx(obj->f10, m, 3, lbl_80cf17b8[0], lbl_80cf17b8[14]);
}

}
