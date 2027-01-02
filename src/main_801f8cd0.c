#include <common.h>

extern "C" {

#define FLOAT(x) ((s32)(1024.0f * (x)) - 240000000)
#define UNFLOAT(v) ((f32)((v) + 240000000) * 0.0009765625f)

extern u8 *gp;
extern f32 evtGetFloat(u8 *, s32);
extern f32 reviseAngle(f32);
extern s32 func_801f9050(u8 *, f32, f32);
extern void func_801f8bc0(u8 *);
extern void srand(u32);
extern s32 rand(void);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_801f8cd0(u8 *evt, s32 isFirst);

s32 func_801f8cd0(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    f32 h = 45.0f;
    f32 targetY = 60.0f;
    f32 period = 1500.0f;
    f32 jumpDur = 450.0f;

    f32 ang = evtGetFloat(evt, args[0]);
    if (isFirst) {
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(npc + 0x488) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x48c) = targetY;
        *(f32 *)(npc + 0x490) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(npc + 0x494) = period / 1000.0f;
        *(f32 *)(npc + 0x3b4) = ang;
        *(f32 *)(npc + 0x3b8) = 40.0f;
        *(s32 *)(npc + 0x514) = -240000000;
        *(s32 *)(npc + 0x510) = -240000000;
    }

    f32 curMs = 1000.0f * *(f32 *)(npc + 0x440);
    f32 prevMs = curMs - 1000.0f * *(f32 *)(npc + 0x444);

    if (*(f32 *)(npc + 0x494) < *(f32 *)(npc + 0x440)) {
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
    }

    if (func_801f9050(npc, *(f32 *)(npc + 0x3b4), *(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444))) {
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    }

    f32 step = 0.0f;
    if (*(s32 *)(npc + 0x518) == 0) {
        step = *(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444);
        func_801f8bc0(npc);
    }

    if (*(s32 *)(npc + 0x514) == -240000000) {
        srand(*(u32 *)(gp + 0xfc) & 0xffff);
        f32 r = (f32)(s32)(10.0f * ((f32)rand() / 32768.0f));
        if (9.0f == r) {
            f32 v0 = (4.0f * h) / jumpDur;
            f32 acc = (8.0f * -h) / (jumpDur * jumpDur);
            *(s32 *)(npc + 0x510) = FLOAT(v0);
            *(s32 *)(npc + 0x514) = FLOAT(acc);
        }
    } else if ((*(u32 *)(npc + 0x46c) & 1) == 0) {
        *(s32 *)(npc + 0x514) = -240000000;
        *(s32 *)(npc + 0x510) = -240000000;
    }

    f32 dy;
    if (*(s32 *)(npc + 0x514) != -240000000) {
        f32 acc = UNFLOAT(*(s32 *)(npc + 0x514));
        f32 v0 = UNFLOAT(*(s32 *)(npc + 0x510));
        dy = v0 * (curMs - prevMs) + (acc * 0.5f) * (curMs * curMs - prevMs * prevMs);
    } else {
        dy = 0.0f;
    }

    *(f32 *)(npc + 0x3f0) += step * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x3b4));
    *(f32 *)(npc + 0x3f4) += dy;
    *(f32 *)(npc + 0x3f8) += step * -(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x3b4));
    return 0;
}

}
