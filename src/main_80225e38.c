#include <common.h>

extern "C" {

typedef struct Work80225e38 {
    s32 a[3];
    s32 b[3];
    s32 c[3];
    s32 ids[3];
} Work80225e38;

extern u8 *npcIdToPtr(s32 id);

s32 func_80225e38(u8 *evt, s32 isFirstCall);

s32 func_80225e38(u8 *evt, s32 isFirstCall)
{
    Work80225e38 *w = *(Work80225e38 **)(*(u8 **)(evt + 0x168) + 0x514);
    s32 i;

    (void)isFirstCall;
    for (i = 0; i < 3; i++)
    {
        u8 *other = npcIdToPtr(w->ids[i]);
        if (w->c[i] == 1 && other != NULL)
        {
            if (*(s32 *)(other + 0x514) == 110)
            {
                *(s32 *)(other + 0x514) = 1;
            }
            else if (*(s32 *)(other + 0x514) == 120)
            {
                *(s32 *)(other + 0x514) = 0;
            }
        }
    }
    return 2;
}

} // extern "C"
