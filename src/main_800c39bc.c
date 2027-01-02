#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>

extern "C" {

void *marioGetPtr(void);
void *guideGetWork(void);

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1c;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 pad_2c[0x18];
    s32 unk_44;
} Eff800c39bcWork;

void func_800c39bc(Eff800c39bcWork *wp, s32 idx);

void func_800c39bc(Eff800c39bcWork *wp, s32 idx) {
    Mtx34 mtx;
    CamEntry *cam = camGetPtr(5);
    Vec3 axis = { 0.0f, 0.0f, 0.0f };
    s32 angleStep;
    s32 target;
    axis.x = (f32)sin(0.017453292f * *(f32 *)((u8 *)cam + 0x180));
    axis.z = -(f32)cos(0.017453292f * *(f32 *)((u8 *)cam + 0x180));

    angleStep = idx * 20;
    ((void (*)(Mtx34, Vec3 *, f32))PSMTXRotAxisRad)(
        mtx, &axis, 0.017453292f * -((wp->unk_1c - 20.0f) + (f32)angleStep)
    );

    target = wp->unk_44;
    if (target == -1) {
        u8 *mario = (u8 *)marioGetPtr();
        f32 dist = 16.0f + wp->unk_20;
        wp->x = mtx[0][1] * dist + (*(f32 *)(mario + 0x5c) + wp->unk_10);
        wp->y = mtx[1][1] * dist + (*(f32 *)(mario + 0x60) + wp->unk_14);
        wp->z = mtx[2][1] * dist + (*(f32 *)(mario + 0x64) + wp->unk_18);
    } else if (target == -2) {
        u8 *guide = (u8 *)guideGetWork();
        f32 dist = 4.0f + wp->unk_20;
        wp->x = mtx[0][1] * dist + (*(f32 *)(guide + 0x40) + wp->unk_10);
        wp->y = mtx[1][1] * dist + (*(f32 *)(guide + 0x44) + wp->unk_14);
        wp->z = mtx[2][1] * dist + (*(f32 *)(guide + 0x48) + wp->unk_18);
    } else if (target != 0) {
        u8 *npc = (u8 *)target;
        f32 dist = 16.0f + wp->unk_20;
        wp->x = mtx[0][1] * dist + (*(f32 *)(npc + 0x2a0) + wp->unk_10);
        wp->y = mtx[1][1] * dist + (*(f32 *)(npc + 0x2a4) + wp->unk_14);
        wp->z = mtx[2][1] * dist + (*(f32 *)(npc + 0x2a8) + wp->unk_18);
    } else {
        f32 dist = 16.0f + wp->unk_20;
        wp->x = mtx[0][1] * dist + wp->unk_10;
        wp->y = mtx[1][1] * dist + wp->unk_14;
        wp->z = mtx[2][1] * dist + wp->unk_18;
    }

    wp->unk_28 = (wp->unk_1c - 20.0f) + (f32)angleStep;
}

}
