#include <common.h>

extern "C" {

extern char lbl_8033b270[];
extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void func_801e3a1c(u8 *npc, s32 a, s32 b);

s32 func_801e3dfc(u8 *evt, s32 isFirstCall);

s32 func_801e3dfc(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a = evtGetValue(evt, args[0]);
    s32 b = evtGetValue(evt, args[1]);

    (void)isFirstCall;
    func_801e3a1c(evtNpcNameToPtr(evt, lbl_8033b270), a, b);
    return 2;
}

} // extern "C"
