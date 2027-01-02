#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

s32 evtGetValue(void *evt, s32 expr);
void evtSetValue(void *evt, s32 expr, s32 val);
u8 *marioGetPtr(void);
void PSVECNormalize(const Vec *src, Vec *dst);
void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
f32 PSVecMag(const Vec *v);
s32 func_801c9874(u8 *npc);

s32 func_8022fbcc(u8 *evt);

s32 func_8022fbcc(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 outVar = args[0];
    s32 param = evtGetValue(evt, args[1]);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    Vec pos;
    Vec dir;
    f32 dist;
    f32 diff;
    s32 sign;

    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4);
    pos.z = *(f32 *)(npc + 0x2a8);

    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (*(s32 *)(npc + 0x508) > 0) {
            dir = (Vec){1.0f, 0.0f, 0.0f};
            sign = 1;
        } else {
            dir = (Vec){-1.0f, 0.0f, 0.0f};
            sign = -1;
        }
        diff = *(f32 *)(mario + 0x5c) - *(f32 *)(npc + 0x2a0);
    } else {
        if (*(s32 *)(npc + 0x508) > 0) {
            dir = (Vec){0.0f, 0.0f, 1.0f};
            sign = 1;
        } else {
            dir = (Vec){0.0f, 0.0f, -1.0f};
            sign = -1;
        }
        diff = *(f32 *)(mario + 0x64) - *(f32 *)(npc + 0x2a8);
    }

    dist = 40.0f;
    PSVECNormalize(&dir, &dir);
    evtSetValue(evt, outVar, 0);

    if (*(s32 *)(npc + 0x53c) != 0) {
        return 2;
    }
    if (*(s32 *)(npc + 0x40c) == 0) {
        return 2;
    }
    if (sign > 0 && diff < 0.0f) {
        return 2;
    }
    if (sign < 0 && diff >= 0.0f) {
        return 2;
    }
    if (func_801c9874(npc) == 0) {
        return 2;
    }
    if (*(s32 *)(npc + 0x408) == 0) {
        Vec d;
        PSVECSubtract((Vec *)(npc + 0x2a0), (Vec *)(npc + 0x2c8), &d);
        d.y = 0.0f;
        if (PSVecMag(&d) <= 0.0f) {
            return 2;
        }
    }
    if (*(s32 *)(npc + 0x408) != 0) {
        evtSetValue(evt, outVar, 1);
        return 2;
    }
    if (param > 0) {
        return 2;
    }
    evtSetValue(evt, outVar, 1);
    return 2;
}

}
