#include <common.h>

typedef f32 Mtx34[3][4];

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 unk0c;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1c;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
} Work8024ec28;

typedef struct {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ Work8024ec28 *work;
} Entry8024ec28;

typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ s32 unk04;
} Unk805aea38;

extern "C" {
extern Unk805aea38 *lbl_805aea38;
void PSMTXTrans(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx34 dest, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void func_8005f82c(s32, Mtx34, f32);
void func_8005fc48(s32, f32, f32);
s32 func_8005fc64(const char *, s32);
void func_8024ec28(s32 arg0, Entry8024ec28 *entry);
}

void func_8024ec28(s32 arg0, Entry8024ec28 *entry) {
    Mtx34 mtx;
    Mtx34 scale;
    Work8024ec28 *wp = entry->work;

    (void)arg0;

    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    func_8005f82c(wp->unk18, mtx, (f32)(wp->unk0c - 1));

    if (wp->unk14 < 10) {
        s32 digit = wp->unk14;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        func_8005f82c(wp->unk1c, mtx, (f32)(wp->unk0c - 1));
    } else if (wp->unk14 < 100) {
        s32 digit = (wp->unk14 / 10) % 10;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        func_8005f82c(wp->unk1c, mtx, (f32)(wp->unk0c - 1));

        digit = wp->unk14 % 10;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        func_8005f82c(wp->unk20, mtx, (f32)(wp->unk0c - 1));
    } else {
        s32 digit = (wp->unk14 / 100) % 10;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        wp->unk1c = func_8005fc64("mini_roundstart", lbl_805aea38->unk04);
        func_8005f82c(wp->unk1c, mtx, (f32)(wp->unk0c - 1));

        digit = (wp->unk14 / 10) % 10;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        func_8005f82c(wp->unk20, mtx, (f32)(wp->unk0c - 1));

        digit = wp->unk14 % 10;
        func_8005fc48(1, 0.2f * (f32)(digit % 5), 0.5f * -(f32)(digit / 5));
        func_8005f82c(wp->unk24, mtx, (f32)(wp->unk0c - 1));
    }

    func_8005fc48(0, 0.0f, 0.0f);
}
