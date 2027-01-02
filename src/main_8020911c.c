#include <common.h>

extern "C" {

extern void effSoftDelete(void *eff);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtDeleteID(s32 id);
extern s32 evtCheckID(s32 id);

void func_8020911c(u8 *npc);

void func_8020911c(u8 *npc)
{
    u8 *part;

    if (*(void **)(npc + 0x534) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x534));
        *(void **)(npc + 0x534) = NULL;
    }
    if (*(void **)(npc + 0x538) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x538));
        *(void **)(npc + 0x538) = NULL;
    }
    if (*(void **)(npc + 0x53c) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x53c));
        *(void **)(npc + 0x53c) = NULL;
    }
    if (*(void **)(npc + 0x540) != NULL)
    {
        effSoftDelete(*(void **)(npc + 0x540));
        *(void **)(npc + 0x540) = NULL;
    }

    part = npcGetPartById(npc, 2);
    if (*(s32 *)(part + 0x2b0) != 0)
    {
        evtDeleteID(*(s32 *)(part + 0x2b0));
    }

    part = npcGetPartById(npc, 1);
    if (part != NULL && *(s32 *)(part + 0x2d8) != 0)
    {
        if (evtCheckID(*(s32 *)(part + 0x2d8)) != 0)
        {
            evtDeleteID(*(s32 *)(part + 0x2d8));
        }
        *(s32 *)(part + 0x2d8) = 0;
    }
}

} // extern "C"
