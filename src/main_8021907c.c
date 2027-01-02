#include <common.h>

extern "C" {

extern u8 *__memAlloc(s32 heap, s32 size);
extern void *memset(void *s, s32 c, u32 n);
extern void func_80219044(void);
extern void func_80219048(void);

s32 func_8021907c(u8 *evt, s32 isFirstCall);

s32 func_8021907c(u8 *evt, s32 isFirstCall)
{
    u8 *wp;
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    wp = __memAlloc(1, 0xf0);
    *(u8 **)(npc + 0x510) = wp;
    memset(wp, 0, 0xf0);
    *(f32 *)(wp + 0x20) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(wp + 0x24) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(wp + 0x28) = *(f32 *)(npc + 0x2a8);
    *(s32 *)(wp + 0xc) = 1000;
    *(f32 *)(wp + 0x14) = 22.0f;
    *(f32 *)(wp + 0x18) = 22.0f;
    *(f32 *)(wp + 0x1c) = 22.0f;
    *(void **)(npc + 0x69c) = (void *)func_80219044;
    *(void **)(npc + 0x6a0) = (void *)func_80219048;
    return 2;
}

} // extern "C"
