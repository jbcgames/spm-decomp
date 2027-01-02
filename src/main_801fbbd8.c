#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void evtDeleteID(s32 id);

void func_801fbbd8(u8 *npc);

void func_801fbbd8(u8 *npc)
{
    u8 *sub = *(u8 **)(npc + 0x518);
    s32 i;
    for (i = *(s32 *)(sub + 0) + 1; i < *(s32 *)(sub + 4); i++) {
        if (*(s32 *)(sub + i * 4 + 0x3544) != 0) {
            u8 *part = npcGetPartById(npc, i);
            func_800c7944(0, *(f32 *)(part + 8), 5.0f + *(f32 *)(part + 0xc), *(f32 *)(part + 0x10) - 1.0f, 0.7f);
        }
    }
    if (*(s32 *)(npc + 0x51c) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x51c));
        *(s32 *)(npc + 0x51c) = 0;
    }
    if (*(s32 *)(npc + 0x520) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x520));
        *(s32 *)(npc + 0x520) = 0;
    }
}

} // extern "C"
