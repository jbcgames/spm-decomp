#include <common.h>

s32 func_801f576c(u8 *evt, s32 isFirstCall);
s32 func_801f576c(u8 *evt, s32 isFirstCall) { u8 *n = *(u8 **)(evt + 0x168); (void)isFirstCall; *(s32 *)(*(u8 **)(n + 0x510) + 0x75c) = 0; *(s32 *)(*(u8 **)(n + 0x510) + 0x758) = 1; return 2; }
