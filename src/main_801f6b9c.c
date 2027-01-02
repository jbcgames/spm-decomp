#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801b2574(u8 *npc);

s32 func_801f6b9c(u8 *npc);

s32 func_801f6b9c(u8 *npc)
{
    if (*(s32 *)(npc + 0x514) == 0) {
        u8 *m = marioGetPtr();
        if (0.0f == *(f32 *)(m + 0x154)) {
            return 0;
        }
        if (*(u16 *)(m + 0x2c) == 1U && (s32)*(u8 *)(m + 0x38) != 2) {
            return 0;
        }
        if (*(u16 *)(m + 0x2c) == 0x12U) {
            return 0;
        }
        if (*(u16 *)(m + 0x2c) == 0x4aU) {
            return 0;
        }
        if (*(u32 *)(m + 4) & 0x800000U) {
            return 0;
        }
        if (*(u32 *)(m + 4) & 0x4000U) {
            return 0;
        }
    }
    return func_801b2574(npc);
}

} // extern "C"
