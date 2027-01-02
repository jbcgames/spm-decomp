#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *gp;
extern void effDelete(u8 *);
extern void marioGetGravUnitDown(Vec *);
extern s32 guideCanSearch(void);
extern u8 *guideGetWork(void);
extern f32 func_80121948(void);
extern u8 *marioGetPtr(void);
extern f32 func_801318f8(void);
extern s32 func_80131d28(void);
extern s32 marioGetGravity(void);
extern void PSVECScale(const Vec *, Vec *, f32);
extern f32 dispCalcZ(const Vec *);
extern void dispEntry(s32, s32, void (*)(s32, u8 *), u8 *, f32);
extern void func_800c9cf4(s32, u8 *);
extern double sin(double);
extern double cos(double);

void func_800c99a8(u8 *eff);

void func_800c99a8(u8 *eff) {
    u8 *work = *(u8 **)(eff + 0xc);
    u16 flags = *(u16 *)eff;
    if (flags & 4) {
        *(u16 *)eff = (u16)(flags & ~4);
        *(s32 *)(work + 0x24) = 8;
    }

    s32 timer = *(s32 *)(work + 0x24);
    if (timer < 1000) {
        timer--;
        *(s32 *)(work + 0x24) = timer;
        *(s32 *)(work + 0x28) = timer * 32;
        if (timer < 0) {
            effDelete(eff);
            return;
        }
    } else {
        *(f32 *)(work + 0x18) += (1.0f - *(f32 *)(work + 0x18)) / 3.0f;
    }

    u8 *target = *(u8 **)(work + 0x1c);
    if (target == 0) {
        Vec down;
        marioGetGravUnitDown(&down);
        if (*(s32 *)(work + 0) >= 10 && guideCanSearch() != 0) {
            u8 *gw = guideGetWork();
            PSVECScale(&down, &down, -(5.0f + func_80121948()));
            *(f32 *)(work + 4) = *(f32 *)(gw + 0x40) + down.x;
            *(f32 *)(work + 8) = *(f32 *)(gw + 0x44) + down.y;
            *(f32 *)(work + 0xc) = *(f32 *)(gw + 0x48) + down.z;
        } else {
            u8 *mario = marioGetPtr();
            PSVECScale(&down, &down, -(10.0f + func_801318f8()));
            *(f32 *)(work + 4) = *(f32 *)(mario + 0x5c) + down.x;
            *(f32 *)(work + 8) = *(f32 *)(mario + 0x60) + down.y;
            *(f32 *)(work + 0xc) = *(f32 *)(mario + 0x64) + down.z;
            if (*(u8 *)(mario + 0x38) == 2 && func_80131d28() == 0) {
                s32 grav = marioGetGravity();
                if (grav >= 0 && grav < 2) {
                    *(f32 *)(work + 4) += 15.0f * -(f32)cos(0.01745329238474369f * (*(f32 *)(mario + 0x180) - *(f32 *)(mario + 0x170)));
                    *(f32 *)(work + 0xc) += 15.0f * (f32)sin(0.01745329238474369f * (*(f32 *)(mario + 0x180) - *(f32 *)(mario + 0x170)));
                } else if (grav >= 2 && grav < 4) {
                    *(f32 *)(work + 8) += 15.0f * -(f32)cos(0.01745329238474369f * (*(f32 *)(mario + 0x180) - *(f32 *)(mario + 0x170)));
                    *(f32 *)(work + 0xc) += 15.0f * (f32)sin(0.01745329238474369f * (*(f32 *)(mario + 0x180) - *(f32 *)(mario + 0x170)));
                }
            }
        }
    } else {
        Vec down;
        marioGetGravUnitDown(&down);
        PSVECScale(&down, &down, -(10.0f + *(f32 *)(target + 0x39c)));
        *(f32 *)(work + 4) = *(f32 *)(target + 0x2a0) + down.x;
        *(f32 *)(work + 8) = *(f32 *)(target + 0x2a4) + down.y;
        *(f32 *)(work + 0xc) = *(f32 *)(target + 0x2a8) + down.z;
    }

    s32 kind = *(s32 *)(work + 0);
    if (kind == 4 || kind == 14) {
        if (*(u32 *)(gp + 0x14) % 21U < 6U) {
            return;
        }
    }

    Vec pos;
    pos.x = *(f32 *)(work + 4);
    pos.y = *(f32 *)(work + 8);
    pos.z = *(f32 *)(work + 0xc);
    f32 z = dispCalcZ(&pos);
    dispEntry(*(s32 *)(work + 0x20), 0xd, func_800c9cf4, eff, z);
}

}
