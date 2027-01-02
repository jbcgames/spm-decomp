#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffEntry800A2164 {
    u16 flags;
    u16 unk_02;
    u8 pad_04[0x8];
    void * userWork;
} EffEntry800A2164;

typedef struct Particle800A2164 {
    f32 x;
    f32 y;
    f32 vx;
    f32 vy;
    s32 timer;
} Particle800A2164;

typedef struct EffWork800A2164 {
    s32 unk_00;
    f32 x;
    f32 y;
    f32 z;
    s32 unk_10;
    s32 unk_14;
    s32 maxTime1;
    Particle800A2164 p1[3];
    s32 unk_58;
    s32 maxTime2;
    Particle800A2164 p2[3];
    s32 unk_9c;
    s32 maxTime3;
    Particle800A2164 p3[2];
    s32 scissor;
} EffWork800A2164;

extern void effDelete(EffEntry800A2164 * entry);
extern void dispSetCurScissor(s32 scissor);
extern f32 dispCalcZ(Vec3 * pos);
extern void dispEntry(s32 cameraId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);
extern void func_800a2484(s32 cameraId, void * param);

void func_800a2164(EffEntry800A2164 * entry);

void func_800a2164(EffEntry800A2164 * entry) {
    EffWork800A2164 * wp = (EffWork800A2164 *)entry->userWork;
    s32 activeCount = 0;
    s32 i;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    for (i = 0; i < 3; i++) {
        if (wp->p1[i].timer <= wp->maxTime1) {
            if (++wp->p1[i].timer > 0) {
                activeCount++;
                wp->p1[i].x += wp->p1[i].vx;
                wp->p1[i].y += wp->p1[i].vy;
                wp->p1[i].vy -= 0.05f;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        if (wp->p2[i].timer <= wp->maxTime2) {
            if (++wp->p2[i].timer > 0) {
                activeCount++;
                wp->p2[i].x += wp->p2[i].vx;
                wp->p2[i].y += wp->p2[i].vy;
                wp->p2[i].vy -= 0.05f;
            }
        }
    }

    for (i = 0; i < 2; i++) {
        if (wp->p3[i].timer <= wp->maxTime3) {
            if (++wp->p3[i].timer > 0) {
                activeCount++;
                wp->p3[i].x += wp->p3[i].vx;
                wp->p3[i].y += wp->p3[i].vy;
                wp->p3[i].vy -= 0.05f;
            }
        }
    }

    if (activeCount == 0) {
        effDelete(entry);
        return;
    }

    Vec3 pos;
    pos = (Vec3){ wp->x, wp->y, wp->z };
    if (wp->scissor >= 0) {
        dispSetCurScissor(wp->scissor);
    }
    dispEntry(5, 13, dispCalcZ(&pos), func_800a2484, entry);
}

}
