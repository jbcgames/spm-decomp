#include <common.h>

s32 func_801e3e74(u8 *evt);
s32 func_801e3e74(u8 *evt) { u8 *n = *(u8 **)(evt + 0x168); *(u32 *)(n + 0x46c) |= 0x80U; *(s32 *)(n + 0x398) = 0; return 2; }

