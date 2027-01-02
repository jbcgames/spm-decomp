#include <common.h>

extern "C" {

extern u8 *func_801c2480(u8 *npc, s32 a);

void func_8021669c(u8 *npc);

void func_8021669c(u8 *npc)
{
    u8 *p = func_801c2480(npc, 0);
    if (p != NULL) {
        *(f32 *)(p + 0xc8) = 0.0f;
    }
}

} // extern "C"
