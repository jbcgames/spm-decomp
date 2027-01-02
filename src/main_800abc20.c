#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

extern "C" {

s32 func_80060c58(const char *name);
void func_8005f82c(void *obj, Mtx34 mtx, f32 frame);
void func_8005fc48(s32 mode, f32 u, f32 v);

typedef struct {
    s32 frame;
    u8 pad_4[4];
    s32 num;
    void *unk_c;
    void *unk_10;
    void *unk_14;
    void *unk_18;
    void *unk_1c;
} Eff800abc20Work;

void func_800abc20(s32 camId, EffEntry *entry);

void func_800abc20(s32 camId, EffEntry *entry) {
    Mtx34 mtx;
    Eff800abc20Work *wp = (Eff800abc20Work *)entry->userWork;
    s32 d;

    (void)camId;
    if (func_80060c58("smra_fight\0effdata_sub_samurai" + 11) == 0) {
        return;
    }

    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(mtx, 2.0f, 2.0f, 1.0f);
    func_8005f82c(wp->unk_c, mtx, (f32)(wp->frame - 1));
    func_8005f82c(wp->unk_10, mtx, (f32)(wp->frame - 1));

    d = wp->num % 10;
    func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
    func_8005f82c(wp->unk_14, mtx, (f32)(wp->frame - 1));

    if (wp->num >= 10) {
        d = (wp->num / 10) % 10;
        func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
        func_8005f82c(wp->unk_18, mtx, (f32)(wp->frame - 1));
    }

    if (wp->num >= 100) {
        d = (wp->num / 100) % 10;
        func_8005fc48(1, 0.2f * (f32)(d % 5), 0.5f * -(f32)(d / 5));
        func_8005f82c(wp->unk_1c, mtx, (f32)(wp->frame - 1));
    }

    func_8005fc48(0, 0.0f, 0.0f);
}

}
