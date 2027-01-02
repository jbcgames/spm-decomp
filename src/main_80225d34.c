#include <common.h>

extern "C" {

typedef struct Work80225d34 {
    s32 a[3];
    s32 b[3];
    s32 c[3];
    s32 ids[3];
} Work80225d34;

extern u8 *npcIdToPtr(s32 id);
extern void func_801aaca4(u8 *npc);

void func_80225d34(u8 *npc, s32 idx);

void func_80225d34(u8 *npc, s32 idx)
{
    Work80225d34 *w = *(Work80225d34 **)(npc + 0x514);
    u8 *other = npcIdToPtr(w->ids[idx]);

    if (w->c[idx] == 1)
    {
        if (other == NULL)
        {
            w->b[idx] = 0;
        }
        else
        {
            s32 st = *(s32 *)(other + 0x514);
            if ((st >= 1 && st < 10) || (st >= 10 && st < 100))
            {
                w->b[idx] = 0;
                func_801aaca4(other);
                w->ids[idx] = 0;
            }
            else
            {
                w->b[idx] = 0;
            }
        }
    }
}

} // extern "C"
