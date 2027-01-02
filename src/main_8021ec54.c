#include <common.h>

extern "C" {

extern s32 irand(s32 max);
extern u8 *npcIdToPtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_8021ec54(u8 *npc, u8 *part, u8 **outNpc, u8 **outPart);

s32 func_8021ec54(u8 *npc, u8 *part, u8 **outNpc, u8 **outPart) {
    *outNpc = npc;
    *outPart = part;
    if (*(s32 *)(npc + 0x2f8) != 1) {
        return 2;
    }
    if (*(s32 *)(npc + 0x620) != 0 && *(f32 *)(npc + 0x624) > 0.0f) {
        return 2;
    }
    if (irand(99) > 25) {
        return 2;
    }
    u8 *npc2 = npcIdToPtr(*(s32 *)(npc + 0x534));
    if (npc2 != 0) {
        u8 *part2 = npcGetPartById(npc2, 1);
        *(u32 *)(npc + 0x398) |= 1;
        *(s32 *)(npc + 0x53c) = 1;
        *(f32 *)(npc2 + 0x2a0) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc2 + 0x2a4) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc2 + 0x2a8) = *(f32 *)(npc + 0x2a8);
        *(s32 *)(npc2 + 0x518) = 1;
        *(s32 *)(npc2 + 0x514) = 1;
        *(s32 *)(npc2 + 0x524) = 1;
        *(s32 *)(npc2 + 0x2ec) = *(s32 *)(npc + 0x2ec);
        *(u32 *)(npc2 + 0x88) &= ~0x80;
        *(u32 *)(part2 + 0x2c) &= ~6;
        *outNpc = npc2;
        *outPart = part2;
    }
    return 2;
}

} // extern "C"
