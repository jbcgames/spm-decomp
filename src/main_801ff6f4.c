#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_801ff6f4(u8 *npc);

s32 func_801ff6f4(u8 *npc)
{
    u8 *m = marioGetPtr();
    if (*(s32 *)(npc + 0x2ec) == 0) {
        f32 dy;
        if (__fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(m + 0x5c)) >= 250.0f) {
            return 0;
        }
        dy = *(f32 *)(m + 0x60) - *(f32 *)(npc + 0x2a4);
        if (dy >= 100.0f) {
            return 0;
        }
        if (dy <= -175.0f) {
            return 0;
        }
    } else {
        f32 dy = *(f32 *)(m + 0x60) - *(f32 *)(npc + 0x2a4);
        if (dy >= 100.0f) {
            return 0;
        }
        if (dy <= -175.0f) {
            return 0;
        }
        if (distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(m + 0x5c), *(f32 *)(m + 0x64)) > 250.0f) {
            return 0;
        }
    }
    return 1;
}

} // extern "C"
