#include <common.h>

extern "C" {

extern u8 *lbl_805ae9fc;
extern void evtStopID(s32 id);
extern void func_801aaca4(u8 *npc);
extern void mobjDelete(u8 *name);
extern void __memFree(s32 heap, void *ptr);

s32 func_801ef7d0(u8 *evt, s32 isFirstCall);

s32 func_801ef7d0(u8 *evt, s32 isFirstCall)
{
    u8 *p;
    u8 *wp = lbl_805ae9fc;
    s32 i;

    (void)evt;
    (void)isFirstCall;
    if (wp != NULL)
    {
        p = wp + 8;
        for (i = 0; i < *(s32 *)(wp + 4); p += 0x20, i++)
        {
            u8 *mobj = *(u8 **)(p + 0x18);
            u8 *npc = *(u8 **)(p + 0x1c);
            if (npc != NULL)
            {
                *(s32 *)(npc + 0x398) = 0;
                evtStopID(*(s32 *)(npc + 0x394));
                func_801aaca4(npc);
            }
            *(u8 **)(p + 0x1c) = NULL;
            if (mobj + 8 != NULL)
            {
                mobjDelete(mobj + 8);
            }
            *(u8 **)(p + 0x18) = NULL;
        }
        __memFree(1, wp);
        lbl_805ae9fc = NULL;
    }
    return 2;
}

} // extern "C"
