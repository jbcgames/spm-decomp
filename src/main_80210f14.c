#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 evtCheckID(s32 id);
extern void evtDeleteID(s32 id);
extern u8 *evtEntry(void *script, s32 priority, u32 flags);
extern u8 lbl_804a3544[];

s32 func_80210f14(u8 *npc, s32 type);

s32 func_80210f14(u8 *npc, s32 type)
{
    u8 *part;
    u8 *evt;

    marioGetPtr();
    if (*(s32 *)(npc + 0x4f0) <= 0)
    {
        return *(s32 *)(npc + 0x364);
    }

    part = npcGetPartById(npc, 1);
    if (part != NULL && *(s32 *)(part + 0x2dc) != 0)
    {
        return *(s32 *)(npc + 0x364);
    }

    switch (type)
    {
        case 11:
        case 12:
        case 13:
        case 14:
            if (*(s32 *)(npc + 0x4f4) > 0)
            {
                part = npcGetPartById(npc, 1);
                if (part != NULL)
                {
                    if (*(s32 *)(part + 0x2d8) != 0)
                    {
                        if (evtCheckID(*(s32 *)(part + 0x2d8)) != 0)
                        {
                            evtDeleteID(*(s32 *)(part + 0x2d8));
                        }
                        *(s32 *)(part + 0x2d8) = 0;
                    }
                    evt = evtEntry(lbl_804a3544, 0, 0x20);
                    *(u8 **)(evt + 0x168) = npc;
                    *(s32 *)(part + 0x2d8) = *(s32 *)(evt + 0x158);
                }
            }
            return *(s32 *)(npc + 0x364);

        case 6:
        case 18:
        case 19:
        case 20:
        case 21:
        case 27:
        case 28:
        case 30:
        case 33:
        case 34:
        case 35:
        default:
            return *(s32 *)(npc + 0x364);

        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 15:
        case 16:
        case 17:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 29:
        case 31:
        case 32:
        case 36:
            if (*(s32 *)(npc + 0x4f4) > 0)
            {
                part = npcGetPartById(npc, 1);
                if (part != NULL)
                {
                    if (*(s32 *)(part + 0x2d8) != 0)
                    {
                        if (evtCheckID(*(s32 *)(part + 0x2d8)) != 0)
                        {
                            evtDeleteID(*(s32 *)(part + 0x2d8));
                        }
                        *(s32 *)(part + 0x2d8) = 0;
                    }
                    evt = evtEntry(lbl_804a3544, 0, 0x20);
                    *(u8 **)(evt + 0x168) = npc;
                    *(s32 *)(part + 0x2d8) = *(s32 *)(evt + 0x158);
                }
                *(s32 *)(npc + 0x14) = 0;
            }
            return 0;
    }
}

} // extern "C"
