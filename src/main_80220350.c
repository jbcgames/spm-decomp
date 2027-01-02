#include <common.h>

extern "C" {

extern void func_801c2558(u8 *part);
extern void *func_8021fce4(u8 *npc);
extern void *func_8021fe30(u8 *npc);
extern void *func_8021ff7c(u8 *npc);

void func_80220350(u8 *part);

void func_80220350(u8 *part)
{
    u8 *npc;
    void *anim;

    func_801c2558(part);
    npc = *(u8 **)(part + 0x388);
    anim = func_8021fce4(npc);
    *(void **)(npc + 0x6f4) = anim;
    *(void **)(part + 0x4c) = anim;

    if (*(u32 *)(npc + 0x10) & 1U)
    {
        anim = func_8021fe30(npc);
        *(void **)(npc + 0x6f4) = anim;
        *(void **)(part + 0x4c) = anim;
    }
    else if (*(u32 *)(npc + 0x10) & 2U)
    {
        anim = func_8021ff7c(npc);
        *(void **)(npc + 0x6f4) = anim;
        *(void **)(part + 0x4c) = anim;
    }
    else if (*(s32 *)(npc + 0x548) != 0)
    {
        anim = func_8021fe30(npc);
        *(void **)(npc + 0x6f4) = anim;
        *(void **)(part + 0x4c) = anim;
    }
}

} // extern "C"
