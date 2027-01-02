#include <common.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern GXColor lbl_804094b8[];
void func_8005fab0(GXColor color);
void func_8005f82c(void *obj, Mtx34 mtx, f32 frame);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 rotY;
    s32 type;
    u8 pad_18[0x10];
    u8 unk_28;
    u8 pad_29[3];
    void *unk_2c;
    s32 unk_30;
    u8 pad_34[4];
    u8 unk_38;
    u8 pad_39[3];
    void *unk_3c;
    void *unk_40;
    s32 unk_44;
    u8 pad_48[4];
    u8 unk_4c;
    u8 pad_4d[3];
    void *unk_50;
    void *unk_54;
    s32 unk_58;
} Eff800b0610Work;

void func_800b0610(s32 camId, EffEntry *entry);

void func_800b0610(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Mtx34 tmp;
    Eff800b0610Work *wp = (Eff800b0610Work *)entry->userWork;

    (void)camId;
    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'y', 0.017453292f * wp->rotY);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (wp->unk_28 != 0) {
        func_8005fab0(lbl_804094b8[wp->type]);
        func_8005f82c(wp->unk_2c, mtx, (f32)(wp->unk_30 - 1));
        func_8005fab0((GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
    }

    if (wp->unk_38 != 0) {
        func_8005fab0(lbl_804094b8[wp->type]);
        func_8005f82c(wp->unk_3c, mtx, (f32)(wp->unk_44 - 1));
        func_8005fab0((GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
        func_8005f82c(wp->unk_40, mtx, (f32)(wp->unk_44 - 1));
    }

    if (wp->unk_4c != 0) {
        func_8005fab0(lbl_804094b8[wp->type]);
        func_8005f82c(wp->unk_50, mtx, (f32)(wp->unk_58 - 1));
        func_8005fab0((GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
        func_8005f82c(wp->unk_54, mtx, (f32)(wp->unk_58 - 1));
    }
}

}
