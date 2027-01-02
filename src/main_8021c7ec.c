#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 func_801b2460(u8 *m);
extern f32 reviseAngle(f32 angle);
extern s32 func_8021c6d4(u8 *npc);

s32 func_8021c7ec(u8 *npc);

s32 func_8021c7ec(u8 *npc)
{
    u8 *wp = *(u8 **)(npc + 0x510);
    f32 ang = reviseAngle(*(f32 *)(wp + 0x68) + func_801b2460(marioGetPtr()));
    s32 dir = func_8021c6d4(npc);
    if (180.0f == ang) {
        return 0;
    }
    if (0.0f == ang) {
        return 0;
    }
    if (90.0f == ang) {
        if (dir == 0) {
            return 1;
        }
    } else if (dir == 1) {
        return 1;
    }
    return 0;
}

} // extern "C"
