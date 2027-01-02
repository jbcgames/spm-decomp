#include <common.h>

extern "C" {

typedef struct Entry802133f4 {
    s32 unk0;
    s32 id;
    u8 pad[0x1c];
} Entry802133f4;

extern Entry802133f4 *lbl_805aea08;
extern u8 *npcIdToPtr(s32 id);

s32 func_802133f4(u8 *evt, s32 isFirstCall);

s32 func_802133f4(u8 *evt, s32 isFirstCall)
{
    s32 i;

    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < 8; i++)
    {
        s32 id = lbl_805aea08[i].id;
        if (id != 0)
        {
            u8 *npc = npcIdToPtr(id);
            if (npc != NULL && *(s32 *)(npc + 0x518) == 2)
            {
                *(s32 *)(npc + 0x518) = 0;
            }
        }
    }
    return 2;
}

} // extern "C"
