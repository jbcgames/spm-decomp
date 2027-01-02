#include <common.h>

extern "C" {

extern void func_801c2558(u8 *npc);
extern u8 *marioGetPtr(void);

void func_80216a20(u8 *npc);

void func_80216a20(u8 *npc)
{
    u8 *p;
    func_801c2558(npc);
    p = *(u8 **)(npc + 0x388);
    marioGetPtr();
    *(f32 *)(p + 0x4a4) = 0.0f;
}

} // extern "C"
