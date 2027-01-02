#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern s32 irand(s32 max);

s32 func_8021de00(u8 *a0, u8 *part, s32 a2, s32 a3, s32 a4, u32 flags);

s32 func_8021de00(u8 *a0, u8 *part, s32 a2, s32 a3, s32 a4, u32 flags) {
    (void)a0;
    (void)a2;
    (void)a4;
    u8 *npc = *(u8 **)(part + 0x388);
    switch (a3) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        case 24: case 25: case 26:
        case 29: case 30:
            if (flags & 0x00e00000) {
                return 4;
            }
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                return 4;
            }
            if (*(s32 *)(npc + 0x2f8) != 1) {
                return 4;
            }
            if (*(s32 *)(npc + 0x52c) != 0) {
                return 3;
            }
            u8 *other = npcIdToPtr(*(s32 *)(npc + 0x534));
            if (other == 0) {
                return 4;
            }
            if (*(s32 *)(npc + 0x620) != 0 && *(f32 *)(npc + 0x624) > 0.0f) {
                return 4;
            }
            if (*(s32 *)(other + 0x514) != 0) {
                return 4;
            }
            if (irand(99) >= 25) {
                return 4;
            }
            *(s32 *)(npc + 0x52c) = 1;
            *(u32 *)(npc + 8) &= ~0x800;
            *(u32 *)(npc + 0x398) |= 1;
            return 1;
        default:
            return 4;
    }
}

} // extern "C"
