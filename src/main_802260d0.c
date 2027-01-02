#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_802260d0(u8 *npc);

s32 func_802260d0(u8 *npc)
{
    u8 *work = *(u8 **)(npc + 0x514);
    s32 f0, f1, f2;
    u8 *p;

    s32 a = *(s32 *)(work + 0);
    s32 b = *(s32 *)(work + 4);
    if (a == 1 && b == 1 && *(s32 *)(work + 8) == 1)
    {
        return 2;
    }

    f2 = 1;
    f1 = 1;
    f0 = 1;

    p = NULL;
    if (*(s32 *)(work + 0) == 0 && *(s32 *)(work + 0x18) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x24));
    }
    if (p != NULL && *(s32 *)(p + 0x514) < 200)
    {
        f0 = 0;
    }

    work = *(u8 **)(npc + 0x514);
    p = NULL;
    if (*(s32 *)(work + 4) == 0 && *(s32 *)(work + 0x1c) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x28));
    }
    if (p != NULL && *(s32 *)(p + 0x514) < 200)
    {
        f1 = 0;
    }

    work = *(u8 **)(npc + 0x514);
    p = NULL;
    if (*(s32 *)(work + 8) == 0 && *(s32 *)(work + 0x20) == 1)
    {
        p = npcIdToPtr(*(s32 *)(work + 0x2c));
    }
    if (p != NULL && *(s32 *)(p + 0x514) < 200)
    {
        f2 = 0;
    }

    if (f0 == 1 && f1 == 1 && f2 == 1)
    {
        return 1;
    }
    return 0;
}

} // extern "C"
