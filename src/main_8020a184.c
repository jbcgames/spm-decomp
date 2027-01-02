#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);
extern void func_800a77f0(void *p, s32 a, s32 b);

s32 func_8020a184(u8 *evt, s32 isFirstCall);

s32 func_8020a184(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 v = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    (void)isFirstCall;
    if (*(void **)(npc + 0x534) != NULL) {
        func_800a77f0(*(void **)(npc + 0x534), 1, v);
    }
    return 2;
}

} // extern "C"
