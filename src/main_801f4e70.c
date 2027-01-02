#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void evtDeleteID(s32 id);

void func_801f4e70(u8 *npc);

void func_801f4e70(u8 *npc)
{
    u8 *sub = *(u8 **)(npc + 0x510);
    s32 i;
    for (i = 0; i < 7; i++, sub += 4) {
        if (*(s32 *)(sub + 0x6bc) != 0) {
            u8 *part = npcGetPartById(npc, i + 2);
            if (part != NULL) {
                func_800c7944(0, *(f32 *)(part + 8), 10.0f + *(f32 *)(part + 0xc), *(f32 *)(part + 0x10) - 1.0f, 1.0f);
            }
        }
    }
    if (*(s32 *)(npc + 0x514) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x514));
        *(s32 *)(npc + 0x514) = 0;
    }
    if (*(s32 *)(npc + 0x518) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x518));
        *(s32 *)(npc + 0x518) = 0;
    }
}

} // extern "C"
