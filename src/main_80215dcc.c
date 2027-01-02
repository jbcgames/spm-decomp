#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 irand(s32 max);
extern f32 reviseAngle(f32 a);
extern f32 compAngle(f32 a, f32 b);
extern f64 fabs(f64 x);

s32 func_80215dcc(u8 *npc, f32 ang, f32 dist);

s32 func_80215dcc(u8 *npc, f32 ang, f32 dist) {
    u8 *mario = marioGetPtr();
    *(f32 *)(npc + 0x52c) -= *(f32 *)(npc + 0x444);
    if (*(f32 *)(npc + 0x52c) <= 0.0f || *(s32 *)(npc + 0x408) != 0) {
        return irand(2) + 1;
    }
    *(f32 *)(npc + 0x528) -= *(f32 *)(npc + 0x444);
    if (*(f32 *)(npc + 0x528) > 0.0f) {
        return 0;
    }
    if (*(s32 *)(mario + 0x1c4) == 0) {
        return 0;
    }
    if (*(f32 *)(mario + 0x60) > 100.0f + *(f32 *)(npc + 0x2a4)) {
        return 0;
    }
    if ((f32)fabs(compAngle(*(f32 *)(mario + 0x174), reviseAngle(180.0f + ang))) >= 60.0f &&
        *(f32 *)(mario + 0x148) >= 10.0f) {
        return 0;
    }
    if ((f32)fabs(compAngle(*(f32 *)(npc + 0x520), reviseAngle(ang))) >= 60.0f) {
        return 0;
    }
    if (dist <= 100.0f) {
        return irand(1) + 2;
    }
    if (dist <= 200.0f) {
        return 3;
    }
    return 0;
}

} // extern "C"
