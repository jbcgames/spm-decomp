#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);

s32 func_801e868c(u8 *evt, s32 isFirstCall);

s32 func_801e868c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 ms = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    if (npc == NULL) {
        return 1;
    }
    if (isFirstCall != 0) {
        f32 mult = 1.0f;
        switch (*(s32 *)(npc + 0x49c)) {
        case 0x124:
            mult = 0.5f;
            break;
        }
        *(f32 *)(evt + 0x74) = (0.001f * (f32)ms) * mult;
    }
    *(f32 *)(evt + 0x74) -= *(f32 *)(npc + 0x444);
    if (*(f32 *)(evt + 0x74) <= 0.0f) {
        return 1;
    }
    return 0;
}

} // extern "C"
