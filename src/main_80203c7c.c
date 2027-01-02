#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 evtCheckID(s32);
extern s32 irand(s32);
extern double fabs(double);

s32 func_80203c7c(u8 *evt);

s32 func_80203c7c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    f32 diff;

    if (*(s32 *)(npc + 0x2f8) != 1) {
        return 2;
    }
    if (*(s32 *)(npc + 0x38c) != 1) {
        return 2;
    }

    if ((*(s32 *)(npc + 0x518) == 0 || evtCheckID(*(s32 *)(npc + 0x518)) == 0) && *(s32 *)(npc + 0x510) == 0) {
        if (*(s32 *)(npc + 0x2ec) == 0) {
            diff = *(f32 *)(mario + 0x5c) - *(f32 *)(npc + 0x2a0);
        } else {
            diff = *(f32 *)(mario + 0x64) - *(f32 *)(npc + 0x2a8);
        }
        if (fabs(diff) > 25.0) {
            if (diff > 0.0f) {
                *(s32 *)(npc + 0x508) = 1;
            } else {
                *(s32 *)(npc + 0x508) = -1;
            }
        }
    }

    if (*(s32 *)(npc + 0x520) != 0) {
        s32 t = (s32)((f32)*(s32 *)(npc + 0x520) - 1000.0f * *(f32 *)(npc + 0x444));
        *(s32 *)(npc + 0x520) = t;
        if (t < 0) {
            *(s32 *)(npc + 0x520) = 0;
        }
    }

    if (*(s32 *)(npc + 0x510) == 0 && *(s32 *)(npc + 0x40c) != 0) {
        if (*(s32 *)(npc + 0x518) != 0) {
            if (evtCheckID(*(s32 *)(npc + 0x518)) != 0) {
                goto skip1;
            }
            *(s32 *)(npc + 0x518) = 0;
        }
        if (*(s32 *)(npc + 0x520) == 0) {
            if (fabs(diff) >= 125.0 && fabs(diff) <= 175.0) {
                if (*(s32 *)(npc + 0x2ec) != 1 || fabs(*(f32 *)(mario + 0x5c) - *(f32 *)(npc + 0x2a0)) <= 60.0) {
                    if (irand(99) < 67) {
                        *(s32 *)(npc + 0x510) = 8;
                        *(u32 *)(npc + 0x398) |= 1;
                        return 2;
                    } else {
                        *(s32 *)(npc + 0x520) = 500;
                    }
                }
            }
        }
    }
skip1:

    if (*(s32 *)(npc + 0x510) == 0) {
        s32 t = *(s32 *)(npc + 0x524) - (s32)(1000.0f * *(f32 *)(npc + 0x444));
        *(s32 *)(npc + 0x524) = t;
        if (t <= 0) {
            *(s32 *)(npc + 0x524) = 0;
            if (fabs(diff) > 50.0 && fabs(diff) < 175.0) {
                *(s32 *)(npc + 0x524) = irand(1000) + 500;
                if (irand(99) < 45 && *(s32 *)(npc + 0x40c) != 0) {
                    *(s32 *)(npc + 0x510) = 3;
                    *(u32 *)(npc + 0x398) |= 1;
                    return 2;
                }
            }
        }
    }

    s32 kind = *(s32 *)(npc + 0x49c);
    if ((kind == 0x13c || kind == 0x14d) && *(s32 *)(npc + 0x510) == 0) {
        if (*(f32 *)(npc + 0x450) >= *(f32 *)(npc + 0x460)) {
            *(f32 *)(npc + 0x450) = 0.0f;
            *(f32 *)(npc + 0x460) = 0.001f * (f32)(irand(1000) + 4500);
            if (irand(99) < 30) {
                *(s32 *)(npc + 0x510) = 9;
                *(u32 *)(npc + 0x398) |= 1;
                return 2;
            }
        }
    }

    return 2;
}

}
