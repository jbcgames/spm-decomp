#include <common.h>

extern "C" {

extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 a, u32 b, s32 c);
extern void func_802554f8(void *work, s32 arg);
extern void func_801aaca4(u8 *npc);

void func_8024b798(u8 *npc, u8 *part);

void func_8024b798(u8 *npc, u8 *part)
{
    switch (*(s32 *)(npc + 0x49c))
    {
        case 0x1bd:
        case 0x1c0:
            func_801cc150(npc, part, part + 8, 0x2000, *(u32 *)(part + 0x378), 4);
            break;
        case 0x1bb:
        case 0x1c1:
            func_801cc150(npc, part, part + 8, 0x10000, *(u32 *)(part + 0x378), 4);
            break;
        default:
            func_801cc150(npc, part, part + 8, 0x4000, *(u32 *)(part + 0x378), 4);
            break;
    }

    if (*(void **)(npc + 0x510) != NULL)
    {
        func_802554f8(*(void **)(npc + 0x510), 0);
        *(void **)(npc + 0x510) = NULL;
    }
    func_801aaca4(npc);
}

} // extern "C"
