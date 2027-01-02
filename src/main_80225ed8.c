#include <common.h>

extern "C" {

typedef struct Work80225ed8 {
    s32 a[3];
    s32 b[3];
    s32 c[3];
    s32 ids[3];
} Work80225ed8;

extern u8 *npcIdToPtr(s32 id);

s32 func_80225ed8(u8 *evt, s32 isFirstCall);

s32 func_80225ed8(u8 *evt, s32 isFirstCall)
{
    s32 i;
    u8 *npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    for (i = 0; i <= 2; i++)
    {
        Work80225ed8 *w = *(Work80225ed8 **)(npc + 0x514);
        u8 *other = NULL;
        if (w->a[i] == 0 && w->c[i] == 1)
        {
            other = npcIdToPtr(w->ids[i]);
        }
        if (other != NULL && *(s32 *)(other + 0x514) < 200)
        {
            *(s32 *)(other + 0x2ec) = *(s32 *)(npc + 0x2ec);
        }
    }
    return 2;
}

} // extern "C"
