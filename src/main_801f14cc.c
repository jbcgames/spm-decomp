#include <common.h>

extern "C" {

extern u32 wpadGetButtonsPressed(s32 chan);

s32 func_801f14cc(u8 *evt, s32 isFirstCall);

s32 func_801f14cc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32 *)(evt + 0x74) = 0.0f;
    }
    *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
    if (*(f32 *)(evt + 0x74) >= 4.5f) {
        return 2;
    }
    return (wpadGetButtonsPressed(0) != 0) ? 2 : 0;
}

} // extern "C"
