#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern void evtDeleteID(s32 id);

void func_8022575c(u8 *npc);

void func_8022575c(u8 *npc)
{
    u8 *work = *(u8 **)(npc + 0x514);
    u8 *p;

    p = NULL;
    if (*(s32 *)(work + 0) == 0 && *(s32 *)(work + 0x18) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x24));
    }
    if (p != NULL)
    {
        *(s32 *)(p + 0x530) = 1;
        if (*(s32 *)(p + 0x514) < 200)
        {
            *(u32 *)(p + 8) |= 0x80000000U;
        }
    }

    work = *(u8 **)(npc + 0x514);
    p = NULL;
    if (*(s32 *)(work + 4) == 0 && *(s32 *)(work + 0x1c) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x28));
    }
    if (p != NULL)
    {
        *(s32 *)(p + 0x530) = 1;
        if (*(s32 *)(p + 0x514) < 200)
        {
            *(u32 *)(p + 8) |= 0x80000000U;
        }
    }

    work = *(u8 **)(npc + 0x514);
    p = NULL;
    if (*(s32 *)(work + 8) == 0 && *(s32 *)(work + 0x20) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x2c));
    }
    if (p != NULL)
    {
        *(s32 *)(p + 0x530) = 1;
        if (*(s32 *)(p + 0x514) < 200)
        {
            *(u32 *)(p + 8) |= 0x80000000U;
        }
    }

    if (*(s32 *)(npc + 0x510) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x510));
        *(s32 *)(npc + 0x510) = 0;
    }
}

} // extern "C"
