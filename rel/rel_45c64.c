#define PSMTXConcat _unused_PSMTXConcat
#define gxsubDrawLineSquareMtx _unused_gxsubDrawLineSquareMtx
#include <common.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/gxsub.h>
#undef PSMTXConcat
#undef gxsubDrawLineSquareMtx

extern "C" {

void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void gxsubDrawLineSquareMtx(Mtx34 mtx, s32 thickness, GXColor col, f32 w, f32 h);

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    u8 pad18[0x24];
} Rel45c64Tbl; // size 0x3c

typedef struct {
    u8 pad00[0x20];
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    u8 pad30[0xc];  // 0x30
    s32 f3c;        // 0x3c
    u8 pad40[4];    // 0x40
    f32 f44;        // 0x44
    f32 f48;        // 0x48
    u8 pad4c[0xc];  // 0x4c
    Mtx34 mtx58;    // 0x58
    u8 pad88[4];    // 0x88
    f32 f8c;        // 0x8c
    f32 f90;        // 0x90
    f32 f94;        // 0x94
    f32 f98;        // 0x98
    u8 pad9c[0xc];  // 0x9c
    f32 fa8;        // 0xa8
} Rel45c64Obj;

extern Rel45c64Tbl lbl_80e56fc0[];
extern const f32 lbl_80cf17b8[];
extern const u8 lbl_80cf1434[];

void func_80c8b560(s32 camId, Rel45c64Obj *obj);

void func_80c8b560(s32 camId, Rel45c64Obj *obj) {
    Mtx34 mtx;
    Vec3 p1, p2, p3, p4, p5;

    if (obj->f3c == 0) {
        return;
    }

    p5 = obj->pos;
    p5.y += lbl_80cf17b8[0x24 / 4] * (lbl_80e56fc0[obj->f20].f14 * obj->fa8);

    p1 = p5;
    p2 = p5;
    p1.x += obj->f8c;
    p2.x += obj->f90;
    p1.y += obj->f94;
    p2.y += obj->f98;

    p3 = p1;
    p4 = p2;

    f32 dx = p4.x - p3.x;
    f32 dy = p4.y - p3.y;
    f32 ax = __fabsf(lbl_80cf17b8[0x38 / 4] * (p3.x - p1.x) + dx);
    f32 w = __fabsf(dx);
    f32 ay = __fabsf(dy + (p4.y - p2.y));
    f32 h = __fabsf(dy);
    f32 inv = lbl_80cf17b8[0x30 / 4] - obj->f48;

    PSMTXTrans(
        mtx,
        lbl_80cf17b8[0xac / 4] * (ax * inv),
        ay * lbl_80cf17b8[0x24 / 4] + (ay * lbl_80cf17b8[0x24 / 4]) * inv,
        lbl_80cf17b8[0]
    );
    PSMTXConcat(obj->mtx58, mtx, mtx);
    gxsubInit_Cam(camGetPtr(camId));

    {
        GXColor col;
        col.r = lbl_80cf1434[0];
        col.g = lbl_80cf1434[1];
        col.b = lbl_80cf1434[2];
        col.a = (u8)(s32)(lbl_80cf17b8[0xb0 / 4] * obj->f44);
        gxsubDrawLineSquareMtx(mtx, 10, col, w * obj->f48, h * obj->f48);
    }
}

}
