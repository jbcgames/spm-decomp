#include <common.h>

extern "C" {

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);

s32 func_8020505c(u8 *evt, s32 isFirstCall);

s32 func_8020505c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *p;
    (void)isFirstCall;
    p = __memAlloc(1, 0x14);
    *(void **)(npc + 0x534) = p;
    memset(p, 0, 0x14);
    return 2;
}

} // extern "C"
