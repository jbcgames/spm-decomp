#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void func_80060cf4(GXColor *c1, GXColor *c2, f32 weight);
void func_8005fb00(s32 mode, GXColor c1, GXColor c2);
void func_8005f82c(void *obj, Mtx34 mtx, f32 frame);

typedef struct {
    u8 pad_0[4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_c;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1c;
    f32 unk_20;
    f32 unk_24;
    s32 unk_28;
    u8 pad_2c[4];
    void *unk_30;
    void *unk_34;
    u8 pad_38[0x1d];
    u8 unk_55;
} Eff800a8e7cWork;

void func_800a8e7c(s32 camId, EffEntry *entry);

void func_800a8e7c(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    Eff800a8e7cWork *wp = (Eff800a8e7cWork *)entry->userWork;
    CamEntry *cam = camGetPtr(camId);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(camRot, 'y', 0.017453292f * -*(f32 *)((u8 *)cam + 0x180));

    PSMTXTrans(mtx, wp->unk_4, wp->unk_8, wp->unk_c);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->unk_18);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);

    if (wp->unk_55 == 0) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, -1.0f, 1.0f, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    }

    PSMTXTrans(tmp, wp->unk_1c, wp->unk_20, 3.0f + wp->unk_24);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->unk_10, wp->unk_14, wp->unk_10);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (wp->unk_30 != NULL) {
        GXColor c1;
        GXColor c2;
        func_80060cf4(&c1, &c2, 0.0f);
        func_8005fb00(1, c1, c2);
        func_8005f82c(wp->unk_30, mtx, (f32)(wp->unk_28 - 1));
        func_8005fb00(0, (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF }, (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
    }

    if (wp->unk_34 != NULL) {
        func_8005f82c(wp->unk_34, mtx, (f32)(wp->unk_28 - 1));
    }
}

}
