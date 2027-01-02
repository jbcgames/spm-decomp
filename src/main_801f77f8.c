#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

void func_801f77f8(u8 *npc);

void func_801f77f8(u8 *npc)
{
    s32 *work = *(s32 **)(npc + 0x510);
    u8 *parent = npcIdToPtr(*(s32 *)(npc + 0x518));
    s32 count = (parent != NULL) ? (*(s32 **)(parent + 0x510))[1] : 0;

    if (count != 0)
    {
        if (*(s32 *)(npc + 0x51c) == 0)
        {
            s32 i;
            s32 timer = 0;
            for (i = 0; i < count; i++)
            {
                u8 *child = npcIdToPtr(work[i + 2]);
                if (child != NULL)
                {
                    timer += 150;
                    *(s32 *)(child + 0x544) = timer;
                }
            }
        }
        else if (npcIdToPtr(*(s32 *)(npc + 0x518)) != NULL)
        {
            work[0]--;
        }
    }
}

} // extern "C"
