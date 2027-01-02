#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

s32 evtGetValue(void *evt, s32 expr);
u8 *func_80130e80(s32 id);
void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
f32 PSVecMag(const Vec *v);
void PSVECNormalize(const Vec *src, Vec *dst);
void PSVECScale(const Vec *src, Vec *dst, f32 scale);

s32 func_801f072c(u8 *evt, s32 isFirstCall);

s32 func_801f072c(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    evtGetValue(evt, args[0]);
    s32 duration = evtGetValue(evt, args[1]);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *obj = func_80130e80(0);
    f32 speed;
    Vec target;
    Vec cur;

    if (isFirstCall != 0) {
        Vec diff;
        target.x = *(f32 *)(npc + 0x2a0);
        target.y = *(f32 *)(npc + 0x2a4);
        target.z = *(f32 *)(npc + 0x2a8);
        if (*(s32 *)(npc + 0x2ec) == 0) {
            target.z += 2.0f;
            target.x += (f32)(*(s32 *)(npc + 0x508) * 8);
            *(f32 *)(obj + 0x3c) = target.z;
        } else {
            target.x -= 2.0f;
            target.z += (f32)(*(s32 *)(npc + 0x508) * 8);
        }
        cur.x = *(f32 *)(obj + 0x34);
        cur.y = *(f32 *)(obj + 0x38);
        cur.z = *(f32 *)(obj + 0x3c);
        PSVECSubtract(&target, &cur, &diff);
        speed = (1000.0f / (f32)duration) * PSVecMag(&diff);
        *(f32 *)(evt + 0x74) = speed;
    } else {
        speed = *(f32 *)(evt + 0x74);
    }

    cur.x = *(f32 *)(obj + 0x34);
    cur.y = *(f32 *)(obj + 0x38);
    cur.z = *(f32 *)(obj + 0x3c);
    target.x = *(f32 *)(npc + 0x2a0);
    target.y = *(f32 *)(npc + 0x2a4);
    target.z = *(f32 *)(npc + 0x2a8);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        target.z += 2.0f;
        target.x += (f32)(*(s32 *)(npc + 0x508) * 8);
    } else {
        target.x -= 2.0f;
        target.z += (f32)(*(s32 *)(npc + 0x508) * 8);
    }

    Vec step;
    PSVECSubtract(&target, &cur, &step);
    f32 rem = PSVecMag(&step);
    PSVECNormalize(&step, &step);
    PSVECScale(&step, &step, speed * *(f32 *)(npc + 0x444));
    if (PSVecMag(&step) >= rem) {
        *(f32 *)(obj + 0x34) = target.x;
        *(f32 *)(obj + 0x38) = target.y;
        *(f32 *)(obj + 0x3c) = target.z;
        return 2;
    }

    *(f32 *)(obj + 0x34) += step.x;
    *(f32 *)(obj + 0x38) += step.y;
    *(f32 *)(obj + 0x3c) += step.z;
    return 0;
}

}
