#include <common.h>
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXRotRad
#undef PSMTXConcat

extern "C" {

typedef struct TimerDispParam {
    f32 time;
    f32 x;
    f32 y;
    f32 z;
} TimerDispParam;

typedef struct IconIds8 {
    u16 id[8];
} IconIds8;

typedef struct SpMarioSmall {
    u8 pad_00[0x8];
    s32 f08;
} SpMarioSmall;

extern GXColor lbl_80cf45fc;
extern GXColor lbl_80cf4600;
extern IconIds8 lbl_80cf4608;
extern const f32 lbl_80cf49c0[];
extern SpMarioSmall * gp;

void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
void iconDispGxCol(Mtx34 mtx, s32 flags, u16 iconId, GXColor col);
void iconNumberDispGx(Mtx34 mtx, s32 num, s32 unk1, s32 unk2, GXColor col, s32 flags);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);

void func_80ca43a8(s32 camId, void * param);

void func_80ca43a8(s32 camId, void * param) {
    TimerDispParam * p = (TimerDispParam *)param;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 mtx3;
    Mtx34 mtx4;
    IconIds8 icons;
    GXColor col1 = lbl_80cf45fc;
    GXColor col2 = lbl_80cf4600;
    f32 time;
    s32 num;
    f32 scale;

    (void)camId;

    PSMTXTrans(mtx1, p->x, p->y, p->z);
    iconDispGxCol(mtx1, 0x10, 0x194, col1);
    iconDispGxCol(mtx1, 0x10, 0x195, col2);

    icons = lbl_80cf4608;
    PSMTXTrans(
        mtx1,
        p->x - lbl_80cf49c0[0x50 / 4],
        lbl_80cf49c0[0x38 / 4] + p->y,
        lbl_80cf49c0[0x3c / 4] + p->z
    );
    PSMTXRotRad(mtx3, 'z', lbl_80cf49c0[0x44 / 4]);
    PSMTXConcat(mtx1, mtx3, mtx4);
    iconDispGxCol(mtx4, 0x10, icons.id[gp->f08], col1);

    time = p->time;
    num = (s32)(lbl_80cf49c0[0x60 / 4] + time);
    if (time >= lbl_80cf49c0[0x64 / 4]) {
        scale = lbl_80cf49c0[0x24 / 4];
    } else {
        scale = intplGetValue(
            1,
            (s32)(lbl_80cf49c0[0x28 / 4] * (time - (f32)(s32)time)),
            0x400,
            lbl_80cf49c0[0x24 / 4],
            lbl_80cf49c0[0x68 / 4]
        );
        intplGetValue(
            1,
            (s32)(lbl_80cf49c0[0x28 / 4] * (time - (f32)(s32)time)),
            0x400,
            lbl_80cf49c0[0x6c / 4],
            lbl_80cf49c0[0x0c / 4]
        );
    }

    if (num < 10) {
        PSMTXTrans(
            mtx1,
            p->x,
            lbl_80cf49c0[0x4c / 4] + p->y,
            lbl_80cf49c0[0x3c / 4] + p->z
        );
    } else {
        PSMTXTrans(
            mtx1,
            lbl_80cf49c0[0x4c / 4] + p->x,
            lbl_80cf49c0[0x4c / 4] + p->y,
            lbl_80cf49c0[0x3c / 4] + p->z
        );
    }

    PSMTXScale(mtx2, scale, scale, scale);
    PSMTXConcat(mtx1, mtx2, mtx1);

    if (time >= lbl_80cf49c0[0x64 / 4]) {
        iconNumberDispGx(mtx1, num, 2, 0, col1, 0x20000);
    } else {
        iconNumberDispGx(mtx1, num, 2, 0, col1, 0x10000);
    }
}

}
