#include <common.h>

s32 func_80207a0c(u8 *evt);
s32 func_80207a0c(u8 *evt) { *(u32 *)(*(u8 **)(evt + 0x168) + 0x3e4) |= 1U; return 2; }

