#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void effSoftDelete(u8 *eff);

void func_8022e934(u8 *npc);

void func_8022e934(u8 *npc) {
    u8 *part = npcGetPartById(npc, 8);
    *(f32 *)(part + 0x20) = 2.5f;
    *(f32 *)(part + 0x24) = 8.0f;
    *(u32 *)(part + 0x2c) |= 6;
    part = npcGetPartById(npc, 9);
    if (part != 0) {
        *(u32 *)(part + 0x2c) |= 6;
        if (*(u8 **)(part + 0x2a8) != 0) {
            effSoftDelete(*(u8 **)(part + 0x2a8));
            *(u8 **)(part + 0x2a8) = 0;
        }
    }
    part = npcGetPartById(npc, 10);
    if (part != 0) {
        *(u32 *)(part + 0x2c) |= 6;
        if (*(u8 **)(part + 0x2a8) != 0) {
            effSoftDelete(*(u8 **)(part + 0x2a8));
            *(u8 **)(part + 0x2a8) = 0;
        }
    }
    part = npcGetPartById(npc, 1);
    if (part != 0) {
        *(u32 *)(part + 0x30) &= ~0x4000;
    }
    *(f32 *)(npc + 0x498) = 1.0f;
    *(f32 *)(npc + 0xbc) = 0.0f;
    part = npcGetPartById(npc, 7);
    if (part != 0) {
        *(f32 *)(part + 0x20) = 15.0f;
        *(f32 *)(part + 0x24) = 10.0f;
        *(f32 *)(part + 0x3c) = 18.0f;
        *(f32 *)(part + 0x40) = 20.0f;
    }
    *(u32 *)(npc + 8) &= ~0x20000000;
}

} // extern "C"
