#include <common.h>

extern "C" {

extern void func_801b4fcc(void *b, f32 *pos);
extern void *itemEntry(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z);

s32 func_80208f58(u8 *npc, void *b, void **outA, void **outB);

s32 func_80208f58(u8 *npc, void *b, void **outA, void **outB)
{
    s32 state;
    f32 pos[3];
    *outA = npc;
    *outB = b;
    state = *(s32 *)(npc + 0x524);
    if (state != 0xd && state != 0xe) {
        return 2;
    }
    if (*(f32 *)(npc + 0x4d8) > 0.0f) {
        return 2;
    }
    if ((u32)(*(s32 *)(npc + 0x10c) - 0xc) <= 1U) {
        return 2;
    }
    func_801b4fcc(b, pos);
    *outA = itemEntry(0, 0x50, 0xa, 0, 0, pos[0], pos[1], pos[2]);
    *outB = NULL;
    *(s32 *)(npc + 0x524) = 0xf;
    *(s32 *)(npc + 0x538) -= 1;
    return 3;
}

} // extern "C"
