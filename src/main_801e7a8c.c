#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern void *marioGetPtr(void);
extern s32 pouchGetCurPixl(void);
extern s32 irand(s32 max);

s32 func_801e7a8c(u8 *evt, s32 isFirstCall);

s32 func_801e7a8c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 val = evtGetValue(evt, args[0]);
    s32 out1 = args[1];
    s32 out2 = args[2];
    s32 pixl;

    (void)isFirstCall;
    marioGetPtr();
    pixl = pouchGetCurPixl();
    if (val >= 2 && pixl == 0)
    {
        evtSetValue(evt, out1, 0);
        evtSetValue(evt, out2, 0);
        return 2;
    }
    if (irand(99) < 50 && pixl == 0)
    {
        pixl = 0;
    }
    evtSetValue(evt, out1, pixl);
    return 2;
}

} // extern "C"
