#include <common.h>

extern "C" {

extern u8 lbl_8032a2d8[];
extern void func_800aba20(u8 *eff);
extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, s32 size);

u8 *func_800ab978(s32 arg);

u8 *func_800ab978(s32 arg)
{
    u8 *eff = effEntry();
    u8 *wp;

    *(void **)(eff + 0x14) = lbl_8032a2d8;
    wp = (u8 *)__memAlloc(4, 0x28);
    *(u8 **)(eff + 0xc) = wp;
    *(void **)(eff + 0x10) = (void *)func_800aba20;
    *(u16 *)(eff + 0) |= 2U;
    *(s32 *)(wp + 0x20) = 0;
    *(s32 *)(wp + 8) = arg;
    *(u8 *)(wp + 0x24) = 0;
    return eff;
}

} // extern "C"
