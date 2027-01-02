#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 marioCheck3d(void);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern s32 func_8014abf8(void);
extern s32 camCheck3d(s32 id);
extern u8 *camGetPtr(s32 id);
extern f32 compAngle(f32 a, f32 b);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern f32 reviseAngle(f32 a);
extern f32 func_80150350(void);
extern f64 fabs(f64 x);

s32 func_8022f404(u8 *evt);

s32 func_8022f404(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 outVar = args[0];
    u8 *mario = marioGetPtr();
    evtSetValue(evt, outVar, 0);
    if (*(s32 *)(npc + 0x40c) == 0) {
        return 2;
    }
    f32 d;
    if (marioCheck3d() != 0) {
        d = distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64));
    } else {
        d = (f32)fabs(*(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c));
    }
    if (func_8014abf8() != 0 && d < 220.0f) {
        f32 a1, a2;
        if (camCheck3d(*(s32 *)(mario + 0x120)) == 0) {
            if (fabs(compAngle(90.0f, *(f32 *)(camGetPtr(*(s32 *)(mario + 0x120)) + 0x180))) < 40.0 ||
                fabs(compAngle(270.0f, *(f32 *)(camGetPtr(*(s32 *)(mario + 0x120)) + 0x180))) < 40.0) {
                a1 = reviseAngle(angleABf(0.0f, *(f32 *)(mario + 0x64), 0.0f, *(f32 *)(npc + 0x2a8)));
            } else {
                a1 = reviseAngle(angleABf(*(f32 *)(mario + 0x5c), 0.0f, *(f32 *)(npc + 0x2a0), 0.0f));
            }
            a2 = reviseAngle(func_80150350());
        } else {
            a1 = reviseAngle(angleABf(*(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8)));
            a2 = reviseAngle(func_80150350());
        }
        if ((f32)fabs(compAngle(a1, a2)) < 45.0f) {
            evtSetValue(evt, outVar, 2);
            return 2;
        }
    }
    return 2;
}

} // extern "C"
