#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);

void func_80233574(u8 *part);

void func_80233574(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);
    func_801c2558(part);
    if (*(s32 *)(npc + 0x10c) != 0x1b) {
        *(f32 *)(part + 0x3c) = 30.0f;
        *(f32 *)(part + 0x20) = 0.0f;
    } else {
        *(f32 *)(part + 0x3c) = 18.0f;
        *(f32 *)(part + 0x20) = 8.0f;
    }
}

} // extern "C"
