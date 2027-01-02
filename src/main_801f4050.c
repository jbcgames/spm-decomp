#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern void func_8009c60c(void *p, s32 v);

s32 func_801f4050(u8 *evt, s32 isFirstCall);

s32 func_801f4050(u8 *evt, s32 isFirstCall)
{
    s32 v = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    (void)isFirstCall;
    func_8009c60c(*(void **)(*(u8 **)(evt + 0x168) + 0x524), v);
    return 2;
}

} // extern "C"
