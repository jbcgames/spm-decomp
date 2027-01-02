#include <common.h>

typedef f32 Mtx[3][4];

typedef struct {
    u8 r, g, b, a;
} GXColor80098024;

typedef struct {
    u8 pad000[0x180];
    f32 f180;
} Cam80098024;

typedef struct {
    s32 i00;
    f32 f04;
    f32 f08;
    u8 pad0c[0x8];
    s32 i14;
    s32 i18;
} SubA80098024;

typedef struct {
    s32 i00;
    f32 f04;
    f32 f08;
    u8 pad0c[0x8];
    s32 i14;
} SubB80098024;

typedef struct {
    s32 i00;
    u8 pad04[0x8];
    f32 x;
    f32 y;
    f32 z;
    void *p18;
    void *p1c;
    void *p20;
    void *p24;
    u8 pad28[0x4];
    u8 b2c;
    u8 pad2d[0x3];
    SubA80098024 a[6];
    s32 id8;
    s16 sdc;
    u8 padde[0x2];
    s16 se0;
    s16 se2;
    f32 fe4;
    SubB80098024 b[6];
} Work80098024;

typedef struct {
    u8 pad00[0xc];
    Work80098024 *wp;
} Param80098024;

extern "C" {
extern GXColor80098024 lbl_80409298[];

Cam80098024 *camGetPtr(s32 id);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void func_8005fbe4(s32 a);
void func_8005fc3c(s32 a);
void func_8005fab0(GXColor80098024 col);
void func_8005f82c(void *p, Mtx m, f32 frame);
GXColor80098024 HSV2RGB(GXColor80098024 hsv);
void func_8005f9e8(s32 a, GXColor80098024 c1, GXColor80098024 c2, f32 f);

void func_80098024(s32 camId, Param80098024 *param);
}

void func_80098024(s32 camId, Param80098024 *param) {
    Work80098024 *wp = param->wp;
    Mtx mtx0, mtx1, mtx2, mtx3;
    s32 i;

    PSMTXRotRad(mtx3, 'y', 0.0174532924f * -camGetPtr(camId)->f180);
    PSMTXTrans(mtx0, wp->x, wp->y, wp->z);
    PSMTXConcat(mtx0, mtx3, mtx0);

    func_8005fbe4(1);
    func_8005fc3c(4);

    for (i = 0; i < 6; i++) {
        if (wp->a[i].i00 != 0 && wp->a[i].i14 > 0) {
            func_8005fab0(lbl_80409298[wp->a[i].i18]);
            PSMTXTrans(mtx1, wp->a[i].f04, wp->a[i].f08, 0.0f);
            PSMTXConcat(mtx0, mtx1, mtx1);
            func_8005f82c(wp->p18, mtx1, (f32)(wp->a[i].i14 - 1));
        }
    }

    func_8005fab0(lbl_80409298[wp->i00]);
    if (wp->id8 != 0) {
        func_8005f82c(wp->p1c, mtx0, (f32)(wp->sdc - 1));
    }

    func_8005fbe4(0);
    func_8005fab0((GXColor80098024){0xff, 0xff, 0xff, (u8)(255.0f * wp->fe4)});

    if (wp->se0 != 0) {
        GXColor80098024 white = {0xff, 0xff, 0xff, 0xff};
        GXColor80098024 rgb = HSV2RGB((GXColor80098024){wp->b2c, 0x7f, 0xff, 0xff});
        func_8005f9e8(0x11, white, rgb, 3.0f);
        func_8005f82c(wp->p20, mtx0, (f32)(wp->se2 - 1));
        func_8005f9e8(-1, white, white, 1.0f);
    }

    func_8005fab0((GXColor80098024){0xff, 0xff, 0xff, 0xff});

    for (i = 0; i < 6; i++) {
        if (wp->b[i].i00 != 0 && wp->b[i].i14 > 0) {
            PSMTXRotRad(mtx1, 'y', 0.0174532924f * wp->b[i].f08);
            PSMTXConcat(mtx0, mtx1, mtx2);
            PSMTXRotRad(mtx1, 'x', 0.0174532924f * wp->b[i].f04);
            PSMTXConcat(mtx2, mtx1, mtx1);
            func_8005f82c(wp->p24, mtx1, (f32)(wp->b[i].i14 - 1));
        }
    }
}
