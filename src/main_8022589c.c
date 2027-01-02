#include <common.h>

extern "C" {

extern void func_801ca3e0(u8 *p);
extern u8 *npcIdToPtr(s32 id);

void func_8022589c(u8 *npc);

void func_8022589c(u8 *npc)
{
    u8 *parent;

    func_801ca3e0(npc + 0x44);
    parent = npcIdToPtr(*(s32 *)(npc + 0x510));
    if (parent != NULL)
    {
        s32 st = *(s32 *)(npc + 0x514);
        s32 *w = *(s32 **)(parent + 0x514);
        s32 ok = 0;
        if (st >= 1 && st < 10)
        {
            ok = 1;
        }
        else if (st >= 10 && st < 100)
        {
            ok = 1;
        }
        if (ok)
        {
            w[*(s32 *)(npc + 0x518)] = 1;
        }
    }
}

} // extern "C"
