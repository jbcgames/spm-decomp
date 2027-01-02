#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);
extern void *func_8021fce4(u8 *npc);
extern void *func_8021fe30(u8 *npc);
extern void *func_8021ff7c(u8 *npc);

void func_802203f0(u8 *part);

void func_802203f0(u8 *part)
{
    u8 *npc0 = *(u8 **)(part + 0x388);
    u8 *npc;
    void *res;
    func_801c2558(part);
    npc = *(u8 **)(part + 0x388);
    res = func_8021fce4(npc);
    *(void **)(npc + 0x6f4) = res;
    *(void **)(part + 0x4c) = res;
    if (*(u32 *)(npc + 0x10) & 1U) {
        res = func_8021fe30(npc);
        *(void **)(npc + 0x6f4) = res;
        *(void **)(part + 0x4c) = res;
    } else if (*(u32 *)(npc + 0x10) & 2U) {
        res = func_8021ff7c(npc);
        *(void **)(npc + 0x6f4) = res;
        *(void **)(part + 0x4c) = res;
    } else if (*(s32 *)(npc + 0x548) != 0) {
        res = func_8021fe30(npc);
        *(void **)(npc + 0x6f4) = res;
        *(void **)(part + 0x4c) = res;
    }
    if (*(s32 *)(npc0 + 0x10c) != 0x19) {
        *(f32 *)(part + 0x40) = 36.0f;
    } else {
        *(f32 *)(part + 0x40) = 28.0f;
    }
}

} // extern "C"
