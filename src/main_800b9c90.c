#include <common.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

s32 func_80060c58(const char *name);
void func_8005fab0(GXColor color);
void func_8005fa44(s32 mode, f32 x, f32 y, f32 z);
void func_8005f82c(void *obj, Mtx34 mtx, f32 frame);
void func_8005fc48(s32 mode, f32 u, f32 v);

typedef struct {
    s32 frame;
    u8 pad_4[4];
    s32 unk_8;
    s32 unk_c;
    void *unk_10;
    void *unk_14;
    void *unk_18;
    void *unk_1c;
    u8 pad_20[4];
    s32 unk_24;
    u8 pad_28[8];
    f32 alpha;
} Eff800b9c90Work;

void func_800b9c90(s32 camId, EffEntry *entry);

void func_800b9c90(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Eff800b9c90Work *wp = (Eff800b9c90Work *)entry->userWork;
    s32 d;

    (void)camId;
    if (func_80060c58("stage_start\0effdata_sub_stage_start" + 12) == 0) {
        return;
    }

    func_8005fab0((GXColor){ 0xFF, 0xFF, 0xFF, (u8)(s32)(255.0f * wp->alpha) });

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(mtx, 2.0f, 2.0f, 1.0f);
    func_8005fa44(wp->unk_24, 50.0f, 0.01f * (f32)(-wp->frame), 0.0f);
    func_8005f82c(wp->unk_10, mtx, (f32)(wp->frame - 1));

    d = wp->unk_8 % 10;
    func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
    func_8005f82c(wp->unk_14, mtx, (f32)(wp->frame - 1));

    d = wp->unk_c % 10;
    func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
    func_8005f82c(wp->unk_18, mtx, (f32)(wp->frame - 1));

    func_8005fa44(0, 0.0f, 0.0f, 0.0f);
    func_8005fc48(0, 0.0f, 0.0f);
    func_8005f82c(wp->unk_1c, mtx, (f32)(wp->frame - 1));

    func_8005fab0((GXColor){ 0xFF, 0xFF, 0xFF, 0xFF });
}

}
