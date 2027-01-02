#include <common.h>

extern "C" {

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);

s32 func_80211d74(u8 *evt, s32 isFirstCall);

s32 func_80211d74(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    void *p;
    (void)isFirstCall;
    p = __memAlloc(1, 0x180);
    *(void **)(npc + 0x510) = p;
    memset(p, 0, 0x180);
    *(u32 *)(npc + 0x3e4) |= 1U;
    return 2;
}

} // extern "C"
