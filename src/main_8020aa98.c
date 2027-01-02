#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *func_80130e80(s32 arg);
extern void func_80163fe0(void);
extern void func_80164028(u8 *p);

s32 func_8020aa98(u8 *evt, s32 isFirstCall);

s32 func_8020aa98(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *p;

    (void)isFirstCall;
    evtGetValue(evt, args[0]);
    p = func_80130e80(0);
    if (p == NULL)
    {
        return 2;
    }
    if (*(u16 *)(p + 0) & 0x10U)
    {
        return 2;
    }
    func_80163fe0();
    func_80164028(p);
    *(s32 *)(npc + 0x54c) = -1;
    return 2;
}

} // extern "C"
