#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

typedef struct {
    u8 active; // 0x00
    u8 pad_01[3];
    f32 x; // 0x04
    f32 y; // 0x08
    s32 timer; // 0x0C
} Part1_800A3D24;

typedef struct {
    u8 active; // 0x00
    u8 pad_01[3];
    f32 x; // 0x04
    f32 y; // 0x08
    f32 vx; // 0x0C
    f32 vy; // 0x10
    s32 timer; // 0x14
} Part2_800A3D24;

typedef struct {
    s32 unk_00; // 0x00
    f32 x; // 0x04
    f32 y; // 0x08
    f32 z; // 0x0C
    u8 pad_10[0x0C];
    f32 pos2d_x; // 0x1C
    f32 pos2d_y; // 0x20
    f32 vel2d_x; // 0x24
    f32 vel2d_y; // 0x28
    s32 timer; // 0x2C
    s32 maxTime; // 0x30
    s32 unk_34; // 0x34
    s32 p1MaxTime; // 0x38
    Part1_800A3D24 p1[30]; // 0x3C .. 0x21B
    s32 spawnTimer1; // 0x21C
    s32 unk_220; // 0x220
    s32 p2MaxTime; // 0x224
    Part2_800A3D24 p2[30]; // 0x228 .. 0x4F7
    s32 spawnTimer2; // 0x4F8
} Work800A3D24;

extern "C" {
f32 frand(f32 max);
void func_800a4164(s32 camId, void * param);
void func_800a3d24(EffEntry * entry);
}

void func_800a3d24(EffEntry * entry) {
    Work800A3D24 * wp = (Work800A3D24 *)entry->userWork;
    s32 i;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (wp->timer > wp->maxTime) {
        effDelete(entry);
        return;
    }

    wp->pos2d_x += wp->vel2d_x;
    wp->pos2d_y += wp->vel2d_y;
    wp->timer++;

    if (--wp->spawnTimer1 < 0) {
        wp->spawnTimer1 = 2;
        for (i = 0; i < 30; i++) {
            if (wp->p1[i].active == 0) {
                wp->p1[i].active = 1;
                wp->p1[i].timer = 0;
                wp->p1[i].x = wp->pos2d_x + (frand(30.0f) - 15.0f);
                wp->p1[i].y = wp->pos2d_y + (frand(30.0f) - 15.0f);
                break;
            }
        }
    }

    for (i = 0; i < 30; i++) {
        if (wp->p1[i].active != 0) {
            if (wp->p1[i].timer > wp->p1MaxTime) {
                wp->p1[i].active = 0;
            } else {
                wp->p1[i].timer++;
            }
        }
    }

    if (--wp->spawnTimer2 < 0) {
        wp->spawnTimer2 = 2;
        for (i = 0; i < 30; i++) {
            if (wp->p2[i].active == 0) {
                wp->p2[i].active = 1;
                wp->p2[i].timer = 0;
                wp->p2[i].x = wp->pos2d_x + (frand(20.0f) - 10.0f);
                wp->p2[i].y = wp->pos2d_y + (frand(20.0f) - 10.0f);
                wp->p2[i].vx = 0.2f * wp->vel2d_x;
                wp->p2[i].vy = 0.2f * wp->vel2d_y;
                break;
            }
        }
    }

    for (i = 0; i < 30; i++) {
        if (wp->p2[i].active != 0) {
            if (wp->p2[i].timer > wp->p2MaxTime) {
                wp->p2[i].active = 0;
            } else {
                wp->p2[i].x += wp->p2[i].vx;
                wp->p2[i].y += wp->p2[i].vy;
                wp->p2[i].timer++;
            }
        }
    }

    Vec3 pos;
    pos = (Vec3){ wp->x, wp->y, wp->z };
    f32 z = ((f32 (*)(Vec3 *))dispCalcZ)(&pos);
    ((void (*)(s32, s32, f32, void *, void *))dispEntry)(5, 13, z, (void *)func_800a4164, entry);
}
