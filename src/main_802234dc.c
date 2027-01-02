#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *, s32);
extern s32 irand(s32);
extern f32 angleABf(f32, f32, f32, f32);
extern void func_800af68c(u8 *, s32, void *);
extern void spsndSFXOff(s32);
extern void func_800af698(u8 *, s32);
extern f32 intplGetValue(s32, f32, f32, s32, s32);
extern double sin(double);
extern double cos(double);

s32 func_802234dc(u8 *evt);

s32 func_802234dc(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    u8 *work = *(u8 **)(npc + 0x510);
    u8 *part = npcGetPartById(npc, 1);

    if (*(s32 *)(npc + 0x528) == 0) {
        *(f32 *)(npc + 0x534) = 0.0f;
        *(f32 *)(npc + 0x530) = 0.0f;
        *(f32 *)(npc + 0x52c) = 0.0f;
        *(f32 *)(npc + 0x538) = 240.0f + (f32)irand(10);

        f32 ang;
        if (*(s32 *)(npc + 0x2ec) == 0) {
            ang = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(mario + 0x5c), 20.0f + *(f32 *)(mario + 0x60));
        } else {
            ang = angleABf(*(f32 *)(npc + 0x2a8), *(f32 *)(npc + 0x2a4), *(f32 *)(mario + 0x64), 20.0f + *(f32 *)(mario + 0x60));
        }
        *(f32 *)(npc + 0x53c) = ang;

        if (*(s32 *)(npc + 0x508) >= 0) {
            if (ang < 30.0f) {
                *(f32 *)(npc + 0x53c) = 30.0f;
            } else if (ang > 150.0f) {
                *(f32 *)(npc + 0x53c) = 150.0f;
            }
        } else {
            if (ang > 330.0f) {
                *(f32 *)(npc + 0x53c) = 330.0f;
            } else if (ang < 210.0f) {
                *(f32 *)(npc + 0x53c) = 210.0f;
            }
        }

        func_800af68c(work, -1, npc + 0x24);
        *(f32 *)(npc + 0x45c) = 3.2f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(s32 *)(npc + 0x528) = 1;
    }

    u16 mstate = (*(u32 *)(mario + 0xc) & 1) ? *(u16 *)(mario + 0x2e) : *(u16 *)(mario + 0x2c);
    if (mstate == 0x1b && *(s32 *)(npc + 0x520) != 0) {
        *(s32 *)(npc + 0x520) = 0;
        spsndSFXOff(*(s32 *)(npc + 0x524));
    }

    if (*(s32 *)(npc + 0x514) == 1) {
        func_800af698(work, 0);
        return 2;
    }

    if (*(f32 *)(npc + 0x44c) >= *(f32 *)(npc + 0x45c) - 1.0f && *(f32 *)(npc + 0x540) == 0.0f) {
        *(u32 *)(part + 0x2c) |= 6;
        func_800af698(work, 1);
        *(f32 *)(npc + 0x540) = 1.0f;
    }

    if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c)) {
        return 2;
    }

    f32 r = intplGetValue(0, 0.0f, *(f32 *)(npc + 0x538), (s32)(1000.0f * *(f32 *)(npc + 0x44c)), (s32)(1000.0f * *(f32 *)(npc + 0x45c)));
    f32 dx, dy, dz;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        dx = r * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x53c));
        dy = r * -(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x53c));
        dz = 0.0f;
    } else {
        dx = 0.0f;
        dy = r * -(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x53c));
        dz = r * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x53c));
    }

    *(f32 *)(npc + 0x3f0) = dx - *(f32 *)(npc + 0x52c);
    *(f32 *)(npc + 0x3f4) = dy - *(f32 *)(npc + 0x530);
    *(f32 *)(npc + 0x3f8) = dz - *(f32 *)(npc + 0x534);
    *(f32 *)(npc + 0x52c) = dx;
    *(f32 *)(npc + 0x530) = dy;
    *(f32 *)(npc + 0x534) = dz;

    return 0;
}

}
