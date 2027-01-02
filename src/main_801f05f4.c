#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern u8 *func_80130e80(s32 arg);
extern void func_80163f44(u8 *p);

s32 func_801f05f4(u8 *evt, s32 isFirstCall);

s32 func_801f05f4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 outVar;
    u8 *p;

    (void)isFirstCall;
    evtGetValue(evt, args[0]);
    outVar = args[1];
    p = func_80130e80(0);
    evtSetValue(evt, outVar, 0);
    if (p == NULL)
    {
        return 2;
    }
    if (*(u16 *)p & 0x30U)
    {
        return 2;
    }
    func_80163f44(p);
    evtSetValue(evt, outVar, 1);
    return 2;
}

} // extern "C"
