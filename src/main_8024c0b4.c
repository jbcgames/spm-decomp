#include <common.h>

extern "C" {

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);

void func_8024c0b4(u8 *arg);

void func_8024c0b4(u8 *arg)
{
    u8 *wp;
    *(s32 *)(arg + 8) = 0;
    wp = (u8 *)__memAlloc(1, 0x24);
    *(u8 **)(arg + 0xc) = wp;
    memset(wp, 0, 0x24);
    *(s32 *)(wp + 0x18) = -1;
    *(s32 *)(wp + 0x1c) = -1;
}

} // extern "C"
