#include <common.h>

extern "C" {

extern void PSVECAdd(u8 *a, u8 *b, u8 *out);

void func_801fca28(u8 *part);

void func_801fca28(u8 *part)
{
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *p = *(u8 **)(npc + 0x518);
    if (p != NULL && *(s32 *)(npc + 0x514) != 1) {
        if (*(s32 *)(p + 0x36d8) != 0 || *(f32 *)(npc + 0x668) > 0.0f) {
            *(f32 *)(p + 0x36a8) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(p + 0x36ac) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(p + 0x36b0) = *(f32 *)(npc + 0x2a8);
        }
        PSVECAdd(p + 0x36a8, p + 0x36b4, npc + 0x2a0);
        *(f32 *)(p + 0x36e8) += 1.0f;
    }
}

} // extern "C"
