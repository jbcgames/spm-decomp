#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Work801D5EFC {
    Vec3 base;      // 0x00
    Vec3 p0;        // 0x0c
    Vec3 p1;        // 0x18
    Vec3 p2;        // 0x24
    Vec3 p3;        // 0x30
    f32 height;     // 0x3c
    f32 width;      // 0x40
    f32 interp;     // 0x44
    s32 state;      // 0x48
    s32 unk_4c;     // 0x4c
    s32 is3D;       // 0x50
} Work801D5EFC;

typedef struct Npc801D5EFC {
    u8 pad_00[0x44c];
    f32 timer;      // 0x44c
    u8 pad_450[0xc];
    f32 duration;   // 0x45c
    u8 pad_460[0x51c - 0x460];
    Work801D5EFC * work; // 0x51c
} Npc801D5EFC;

typedef struct Evt801D5EFC {
    u8 pad_00[0x168];
    Npc801D5EFC * npc;
} Evt801D5EFC;

extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_801d5efc(Evt801D5EFC * evt);

s32 func_801d5efc(Evt801D5EFC * evt) {
    Npc801D5EFC * npc = evt->npc;
    Work801D5EFC * wp = npc->work;

    if (wp->state == 0) {
        wp->state = 10;
    }

    if (wp->state == 10) {
        wp->p0.x = wp->base.x;
        wp->p0.y = wp->base.y;
        wp->p0.z = wp->base.z;
        if (wp->is3D == 0) {
            wp->p0.x -= wp->width / 2.0f;
        } else {
            wp->p0.z -= wp->width / 2.0f;
        }
        wp->p0.y += wp->height / 2.0f;

        wp->p1.x = wp->p0.x;
        wp->p1.y = wp->p0.y;
        wp->p1.z = wp->p0.z;

        wp->p2.x = wp->p0.x;
        wp->p2.y = wp->p0.y;
        wp->p2.z = wp->p0.z;

        wp->p3.x = wp->p0.x;
        wp->p3.y = wp->p0.y;
        wp->p3.z = wp->p0.z;

        npc->duration = 0.3f;
        npc->timer = 0.0f;
        wp->state = 11;
    }

    if (wp->state == 11) {
        wp->interp = intplGetValue(0, (s32)(1000.0f * npc->timer), (s32)(1000.0f * npc->duration), 0.0f, 1.0f);
        if (wp->is3D == 0) {
            wp->p1.x = wp->p0.x + wp->width * wp->interp;
            wp->p3.x = wp->p1.x;
        } else {
            wp->p1.z = wp->p0.z + wp->width * wp->interp;
            wp->p3.z = wp->p1.z;
        }
        wp->p2.y = wp->p0.y - wp->height * wp->interp;
        wp->p3.y = wp->p2.y;

        if (npc->duration <= npc->timer) {
            wp->state = 20;
        }
    }

    if (wp->state == 20) {
        npc->duration = 1.5f;
        npc->timer = 0.0f;
        wp->state = 21;
    }

    if (wp->state == 21) {
        if (npc->duration <= npc->timer) {
            wp->state = 30;
        }
    }

    if (wp->state == 30) {
        npc->duration = 0.3f;
        npc->timer = 0.0f;
        wp->state = 31;
    }

    if (wp->state == 31) {
        wp->interp = intplGetValue(0, (s32)(1000.0f * npc->timer), (s32)(1000.0f * npc->duration), 1.0f, 0.0f);
        if (wp->is3D == 0) {
            wp->p0.x = wp->base.x - (wp->width / 2.0f) * wp->interp;
            wp->p2.x = wp->p0.x;
            wp->p1.x = wp->base.x + (wp->width / 2.0f) * wp->interp;
            wp->p3.x = wp->p1.x;
        } else {
            wp->p0.z = wp->base.z - (wp->width / 2.0f) * wp->interp;
            wp->p2.z = wp->p0.z;
            wp->p1.z = wp->base.z + (wp->width / 2.0f) * wp->interp;
            wp->p3.z = wp->p1.z;
        }

        if (npc->duration <= npc->timer) {
            wp->state = 40;
        }
    }

    return 0;
}

}
