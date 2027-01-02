#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void func_8005f9e8(s32 mode, GXColor c1, GXColor c2, f32 weight);
void func_8005f82c(void *obj, Mtx34 mtx, f32 frame);

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    void *unk_4;
    void *unk_8;
    u8 pad_c[8];
    s32 unk_14;
    f32 unk_18;
    f32 unk_1c;
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[4];
    f32 unk_2c;
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3c;
    f32 unk_40;
} Eff800b32f0Work;

void func_800b32f0(s32 camId, EffEntry *entry);

void func_800b32f0(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    Eff800b32f0Work *wp = (Eff800b32f0Work *)entry->userWork;
    CamEntry *cam = camGetPtr(camId);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(camRot, 'y', 0.017453292f * -*(f32 *)((u8 *)cam + 0x180));

    PSMTXTrans(mtx, wp->unk_2c, wp->unk_30, wp->unk_34);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->unk_20);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);

    PSMTXTrans(tmp, wp->unk_38, wp->unk_3c, wp->unk_40 + wp->unk_1c);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->unk_18, wp->unk_18, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->unk_24);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    if (wp->unk_0 != 0) {
        GXColor c1 = { 0xFF, 0xFF, 0xFF, 0xFF };
        GXColor c2 = { 0xFF, 0xE8, 0x05, 0xFF };
        func_8005f9e8(17, c1, c2, 1.0f);
    }

    func_8005f82c(wp->unk_4, mtx, (f32)(wp->unk_14 - 1));

    if (wp->unk_8 != NULL) {
        if (wp->unk_0 != 0) {
            GXColor c1 = { 0xFF, 0xE8, 0x05, 0xFF };
            GXColor c2 = { 0xFF, 0xFF, 0xFF, 0xFF };
            func_8005f9e8(17, c1, c2, 1.0f);
        }
        func_8005f82c(wp->unk_8, mtx, (f32)(wp->unk_14 - 1));
    }

    if (wp->unk_0 != 0) {
        GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
        func_8005f9e8(-1, white, white, 1.0f);
    }
}

}
