#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

u8 *marioGetPtr(void);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
s32 irand(s32 max);
f32 reviseAngle(f32 angle);
f64 sin(f64 x);
f64 cos(f64 x);
void func_801e4540(Vec *a, Vec *b, f32 *outA, f32 *outB);
f32 PSVECDistance(const Vec *a, const Vec *b);
void evtSetFloat(void *evt, s32 expr, f32 val);
void evtSetValue(void *evt, s32 expr, s32 val);

s32 func_801d4820(u8 *evt);

s32 func_801d4820(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    f32 *pAngle = (f32 *)(evt + 0x74);
    f32 *pPitch = (f32 *)(evt + 0x78);
    Vec basePos;
    Vec targetPos;
    Vec dstPos;

    basePos.x = *(f32 *)(npc + 0x2e0);
    basePos.y = *(f32 *)(npc + 0x2e4);
    basePos.z = *(f32 *)(npc + 0x2e8);

    targetPos.x = *(f32 *)(mario + 0x5c);
    targetPos.y = *(f32 *)(mario + 0x60);
    targetPos.z = *(f32 *)(mario + 0x64);
    if (targetPos.y < *(f32 *)(npc + 0x2e4)) {
        targetPos.y = *(f32 *)(npc + 0x2e4);
    }

    if (*(s32 *)(npc + 0x2ec) == 0) {
        f32 ang = angleABf(basePos.x, basePos.y, targetPos.x, targetPos.y);
        *pAngle = ang;
        if (ang < 360.0f && ang > 180.0f) {
            *pAngle = reviseAngle(*pAngle - (f32)(irand(3) * 10));
        } else {
            *pAngle = reviseAngle(*pAngle + (f32)(irand(3) * 10));
        }
        dstPos.x = *(f32 *)(npc + 0x2e0) + 100.0f * (f32)sin(0.017453292f * *pAngle);
        dstPos.y = *(f32 *)(npc + 0x2e4) + 100.0f * -(f32)cos(0.017453292f * *pAngle);
        dstPos.z = *(f32 *)(npc + 0x2e8);
    } else {
        func_801e4540(&basePos, &targetPos, pPitch, pAngle);
        *pAngle = reviseAngle(*pAngle + 10.0f * (f32)(irand(6) - 3));
        f32 sa = (f32)sin(0.017453292f * *pAngle);
        f32 sp = (f32)sin(0.017453292f * *pPitch);
        dstPos.x = *(f32 *)(npc + 0x2e0) + (100.0f * sp) * sa;
        f32 ca = (f32)cos(0.017453292f * *pAngle);
        f32 sp2 = (f32)sin(0.017453292f * *pPitch);
        dstPos.y = *(f32 *)(npc + 0x2e4) + (100.0f * sp2) * -ca;
        dstPos.z = *(f32 *)(npc + 0x2e8) + 100.0f * (f32)cos(0.017453292f * *pPitch);
    }

    f32 d = PSVECDistance(&dstPos, (Vec *)(npc + 0x2a0));
    f32 frames = 100.0f * (d / 100.0f);
    evtSetFloat(evt, args[0], dstPos.x);
    evtSetFloat(evt, args[1], dstPos.y);
    evtSetFloat(evt, args[2], dstPos.z);
    evtSetValue(evt, args[3], (s32)frames);
    return 2;
}

}
