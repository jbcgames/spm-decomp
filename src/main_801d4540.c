#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

s32 func_801d4540(u8 *npc);

s32 func_801d4540(u8 *npc)
{
    u8 *m = marioGetPtr();
    f32 minX = *(f32 *)(npc + 0x2e0) - *(f32 *)(npc + 0x550);
    f32 maxX = *(f32 *)(npc + 0x2e0) + *(f32 *)(npc + 0x550);
    f32 minY = *(f32 *)(npc + 0x2e4) - *(f32 *)(npc + 0x554);
    f32 maxY = *(f32 *)(npc + 0x2e4) + *(f32 *)(npc + 0x554);
    f32 minZ = *(f32 *)(npc + 0x2e8) - *(f32 *)(npc + 0x558);
    f32 maxZ = *(f32 *)(npc + 0x2e8) + *(f32 *)(npc + 0x558);
    if (*(f32 *)(m + 0x5c) < minX || *(f32 *)(m + 0x5c) > maxX) {
        return 0;
    }
    if (*(f32 *)(m + 0x60) < minY || *(f32 *)(m + 0x60) > maxY) {
        return 0;
    }
    if (*(s32 *)(npc + 0x2ec) == 1) {
        if (*(f32 *)(m + 0x64) < minZ || *(f32 *)(m + 0x64) > maxZ) {
            return 0;
        }
    }
    return 1;
}

} // extern "C"
