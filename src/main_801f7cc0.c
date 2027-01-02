#include <common.h>

extern "C" {

extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);
extern void func_801f7b38(void);
extern void animPoseSetDispCallback(s32 id, void *cb, u8 *npc);

s32 func_801f7cc0(u8 *evt, s32 isFirstCall);

s32 func_801f7cc0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x49c) == 0x9f) {
        *(s32 *)(npc + 0x514) = 0;
    } else if (*(s32 *)(npc + 0x49c) == 0xa0) {
        *(s32 *)(npc + 0x514) = 1;
    } else {
        *(s32 *)(npc + 0x514) = 2;
    }
    if (*(s32 *)(npc + 0x51c) == 0) {
        u8 *wp = __memAlloc(1, 0x44);
        *(u8 **)(npc + 0x510) = wp;
        *(s32 *)(npc + 0x518) = *(s32 *)(npc + 0);
        memset(wp, 0, 0x44);
        animPoseSetDispCallback(*(s32 *)(npc + 0x44), (void *)func_801f7b38, npc);
        *(s32 *)(wp + 4) = 0xf;
    }
    *(s32 *)(npc + 0x548) = (s32)*(f32 *)(npc + 0x2a4);
    return 2;
}

} // extern "C"
