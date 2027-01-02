#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

u8 *npcGetPartById(u8 *npc, s32 id);
void func_801fbd14(u8 *part, s32 arg);
void func_801fc078(u8 *part, s32 arg);
s32 func_80067928(f32 x, f32 y, f32 z);
f32 compAngle(f32 a, f32 b);
f32 reviseAngle(f32 angle);
void func_801fcf88(s32 id, u8 *npc, Vec *ofs, f32 angle, f32 arg);

s32 func_801fcac0(u8 *evt, s32 isFirstCall);

s32 func_801fcac0(u8 *evt, s32 isFirstCall) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *work = *(u8 **)(npc + 0x518);
    u8 *part = npcGetPartById(npc, *(s32 *)(work + 0x0));

    switch (*(s32 *)(npc + 0x514)) {
        case 1:
            func_801fbd14(part, isFirstCall);
            break;
        case 2:
            func_801fc078(part, isFirstCall);
            break;
        case 3:
            func_801fc078(part, isFirstCall);
            break;
    }

    if (*(s32 *)(npc + 0x514) == 3) {
        s32 a = func_80067928(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        s32 b = func_80067928(*(f32 *)(npc + 0x2e0), *(f32 *)(npc + 0x2e4), *(f32 *)(npc + 0x2e8));
        if (a != 0 && b != 0) {
            *(s32 *)(work + 0x36dc) = 1;
        } else {
            *(s32 *)(work + 0x36dc) = 0;
        }

        if (*(s32 *)(work + 0x36dc) == 0) {
            *(f32 *)(work + 0x36e4) -= 2.0f;
            if (*(f32 *)(work + 0x36e4) < 0.0f) {
                *(f32 *)(work + 0x36e4) = 0.0f;
            }
        } else {
            *(f32 *)(work + 0x36e4) += 2.0f;
            if (*(f32 *)(work + 0x36e4) > 255.0f) {
                *(f32 *)(work + 0x36e4) = 255.0f;
            }
        }

        if (*(s32 *)(work + 0x36d8) != 0) {
            *(f32 *)(work + 0x36e4) = 255.0f;
        }

        u8 alpha = (u8)(s32)*(f32 *)(work + 0x36e4);
        *(u8 *)(work + 0x36e0) = alpha;
        *(u8 *)(npc + 0xff) = alpha;
        if (*(u8 *)(work + 0x36e0) != 0xff) {
            *(u32 *)(part + 0x2c) |= 6;
        } else {
            *(u32 *)(part + 0x2c) &= ~6;
        }
    }

    if (*(s32 *)(evt + 0x98) == 0) {
        *(f32 *)(work + 0x3668) = *(f32 *)(work + 0x3664);
        *(s32 *)(evt + 0x98) = 1;
    }

    f32 diff = compAngle(*(f32 *)(work + 0x3664), *(f32 *)(work + 0x3668));
    if (diff > 0.0f) {
        *(f32 *)(work + 0x3668) -= 5.0f;
        if (compAngle(*(f32 *)(work + 0x3664), *(f32 *)(work + 0x3668)) < 0.0f) {
            *(f32 *)(work + 0x3668) = *(f32 *)(work + 0x3664);
        }
    } else if (diff < 0.0f) {
        *(f32 *)(work + 0x3668) += 5.0f;
        if (compAngle(*(f32 *)(work + 0x3664), *(f32 *)(work + 0x3668)) >= 0.0f) {
            *(f32 *)(work + 0x3668) = *(f32 *)(work + 0x3664);
        }
    }

    *(f32 *)(npc + 0x90) = 0.0f;
    *(f32 *)(npc + 0x94) = -10.0f;
    *(f32 *)(npc + 0x98) = 0.0f;
    *(f32 *)(npc + 0xdc) = 0.0f;
    f32 ang = reviseAngle(180.0f + *(f32 *)(work + 0x3668));

    if (*(s32 *)(work + 0x8) != 0) {
        if (*(s32 *)(npc + 0x514) == 1) {
            *(f32 *)(work + 0x3674) = reviseAngle(1.33f + *(f32 *)(work + 0x3674));
        } else {
            *(f32 *)(work + 0x3674) = reviseAngle(4.0f + *(f32 *)(work + 0x3674));
        }
    }

    func_801fcf88(0, npc, (Vec *)(npc + 0x90), *(f32 *)(work + 0x3674), 0.0f);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0xb4) = 0.0f;
        *(f32 *)(npc + 0xbc) = ang;
    } else {
        *(f32 *)(npc + 0xb4) = ang;
        *(f32 *)(npc + 0xbc) = 0.0f;
    }
    return 2;
}

}
