#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part, void *b);
extern s32 func_8021fce4(u8 *npc);
extern s32 func_8021fe30(u8 *npc);
extern s32 func_8021ff7c(u8 *npc);

void func_802204bc(u8 *part, void *b);

void func_802204bc(u8 *part, void *b)
{
    u8 *npc0 = *(u8 **)(part + 0x388);
    u8 *npc;
    s32 res;
    func_801c2558(part, b);
    npc = *(u8 **)(part + 0x388);
    res = func_8021fce4(npc);
    *(s32 *)(npc + 0x6f4) = res;
    *(s32 *)(part + 0x4c) = res;
    if (*(u32 *)(npc + 0x10) & 1U) {
        res = func_8021fe30(npc);
        *(s32 *)(npc + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    } else if (*(u32 *)(npc + 0x10) & 2U) {
        res = func_8021ff7c(npc);
        *(s32 *)(npc + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    } else if (*(s32 *)(npc + 0x548) != 0) {
        res = func_8021fe30(npc);
        *(s32 *)(npc + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    }
    *(u32 *)(part + 0x98) |= 0x80U;
    if (*(s32 *)(npc0 + 0x10c) != 0x19) {
        *(f32 *)(part + 0x40) = 36.0f;
        *(u32 *)(part + 0x2c) |= 0x10000006U;
    } else {
        *(f32 *)(part + 0x40) = 28.0f;
        *(u32 *)(part + 0x2c) &= ~0x10000006U;
    }
}

} // extern "C"
