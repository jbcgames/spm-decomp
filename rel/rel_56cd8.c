#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXRotRad
#undef PSMTXConcat

extern "C" {

typedef struct Rel56cd8Card {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u8 pad_10[0x24];
    s32 type;
    u8 pad_38[0x08];
    f32 angle;
    u8 pad_44[0x04];
    f32 ox;
    f32 oy;
    f32 oz;
    u32 flags;
} Rel56cd8Card;

typedef struct Rel56cd8Item {
    u32 f00;
    s32 type;
    u32 f08;
    f32 x;
    f32 y;
    f32 z;
    u32 f18;
    f32 angle;
    u8 pad_20[0x10];
    f32 ox;
    f32 oy;
    f32 oz;
} Rel56cd8Item;

extern u8 * lbl_80f65bcc;
extern const u32 lbl_80e58998[];
extern const f32 lbl_80cf2810[];
extern const GXColor lbl_80cf2594;
extern const GXColor lbl_80cf2598;
extern const GXColor lbl_80cf259c;

void PSMTXRotRad(Mtx34 mtx, char axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
f32 reviseAngle(f32 angle);
void iconDispGxCol(Mtx34 mtx, u16 flags, u16 iconId, GXColor col);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80c9cb40(s32 camId, void * param);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
s32 func_80ca8058(void * param1);
u32 wpadGetButtonsPressed(s32 chan);

void func_80c9c5d4(s32 camId, Rel56cd8Card * card);
void func_80c9c758(s32 camId, Rel56cd8Item * item);
void func_80c9c8d8(s32 camId, void * param);
void func_80c9c958(void);
s32 func_80c9c95c(void);

void func_80c9c5d4(s32 camId, Rel56cd8Card * card) {
    Mtx34 mOut;
    Mtx34 mPos;
    Mtx34 mOff;
    Mtx34 mRot;
    u16 flags = 0;
    u32 iconId = lbl_80e58998[card->type];
    f32 angle;
    (void)camId;

    if (*(s32 *)(lbl_80f65bcc + 0x8fc) == card->id) {
        flags |= 0x800;
    }
    if (card->flags & 2) {
        flags |= 0x800;
    }

    angle = reviseAngle(card->angle);
    if (angle >= lbl_80cf2810[0x90 / 4] && angle <= lbl_80cf2810[0xc4 / 4]) {
        iconId = 0x1a0;
        angle -= lbl_80cf2810[0x34 / 4];
    }

    PSMTXTrans(mOff, card->ox, card->oy, card->oz);
    PSMTXTrans(mPos, card->x, card->y, card->z);
    PSMTXRotRad(mRot, 'y', lbl_80cf2810[0x94 / 4] * angle);
    PSMTXIdentity(mOut);
    PSMTXConcat(mRot, mOut, mOut);
    PSMTXConcat(mOff, mOut, mOut);
    PSMTXConcat(mPos, mOut, mOut);
    iconDispGxCol(mOut, flags, (u16)iconId, lbl_80cf2594);
}

void func_80c9c758(s32 camId, Rel56cd8Item * item) {
    Mtx34 mOut;
    Mtx34 mPos;
    Mtx34 mOff;
    Mtx34 mRot1;
    Mtx34 mRot2;
    f32 extraRot = lbl_80cf2810[0x10 / 4];
    u16 iconId = 0x6a;
    f32 angle;
    (void)camId;

    if (item->type == 0) {
        iconId = 0x64;
    }

    angle = reviseAngle(item->angle);
    if (angle >= lbl_80cf2810[0x90 / 4] && angle <= lbl_80cf2810[0xc4 / 4]) {
        extraRot = lbl_80cf2810[0x34 / 4];
    }

    PSMTXTrans(mOff, item->ox, item->oy, item->oz);
    PSMTXTrans(mPos, item->x, item->y, item->z);
    PSMTXRotRad(mRot1, 'y', lbl_80cf2810[0x94 / 4] * angle);
    PSMTXRotRad(mRot2, 'y', lbl_80cf2810[0x94 / 4] * extraRot);
    PSMTXIdentity(mOut);
    PSMTXConcat(mRot2, mOut, mOut);
    PSMTXConcat(mOff, mOut, mOut);
    PSMTXConcat(mRot1, mOut, mOut);
    PSMTXConcat(mPos, mOut, mOut);
    iconDispGxCol(mOut, 0, iconId, lbl_80cf2598);
}

void func_80c9c8d8(s32 camId, void * param) {
    Mtx34 mtx;
    (void)camId;
    (void)param;

    PSMTXTrans(
        mtx,
        *(f32 *)(lbl_80f65bcc + 0x8e4),
        *(f32 *)(lbl_80f65bcc + 0x8e8) - lbl_80cf2810[0x20 / 4],
        *(f32 *)(lbl_80f65bcc + 0x8ec)
    );
    iconDispGxCol(mtx, 0x10, 0x19a, lbl_80cf259c);
}

void func_80c9c958(void) {
}

s32 func_80c9c95c(void) {
    u8 * w = lbl_80f65bcc;
    dispEntry(0xb, 4, lbl_80cf2810[0x80 / 4], (void *)func_80c9cb40, NULL);

    switch (*(s32 *)(w + 0xb3c)) {
        case 0:
            *(f32 *)(w + 0xb58) = lbl_80cf2810[0x10 / 4];
            (*(s32 *)(w + 0xb3c))++;
            *(f32 *)(w + 0xb54) = lbl_80cf2810[0x7c / 4];
        case 1:
            *(f32 *)(w + 0xb58) += *(f32 *)(lbl_80f65bcc + 0x28);
            if (*(f32 *)(w + 0xb58) >= lbl_80cf2810[0x08 / 4]) {
                *(f32 *)(w + 0xb54) = lbl_80cf2810[0x10 / 4];
                (*(s32 *)(w + 0xb3c))++;
            } else {
                *(f32 *)(w + 0xb54) = intplGetValue(
                    5, lbl_80cf2810[0x7c / 4], lbl_80cf2810[0x10 / 4],
                    (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)(w + 0xb58)), 0x200
                );
            }
            break;
        case 2:
            if (func_80ca8058(lbl_80f65bcc + 0x144c) == 0 && (wpadGetButtonsPressed(0) & 0xd00)) {
                (*(s32 *)(w + 0xb3c))++;
                *(f32 *)(w + 0xb58) = lbl_80cf2810[0x10 / 4];
                *(f32 *)(w + 0xb54) = lbl_80cf2810[0x10 / 4];
            }
            break;
        case 3:
            *(f32 *)(w + 0xb58) += *(f32 *)(lbl_80f65bcc + 0x28);
            if (*(f32 *)(w + 0xb58) >= lbl_80cf2810[0x08 / 4]) {
                *(f32 *)(w + 0xb54) = lbl_80cf2810[0x8c / 4];
                (*(s32 *)(w + 0xb3c))++;
            } else {
                *(f32 *)(w + 0xb54) = intplGetValue(
                    2, lbl_80cf2810[0x10 / 4], lbl_80cf2810[0x8c / 4],
                    (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)(w + 0xb58)), 0x200
                );
            }
            break;
        case 4:
            return 0;
    }

    return 1;
}

}
