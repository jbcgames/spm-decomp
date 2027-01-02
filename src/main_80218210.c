#include <common.h>

s32 func_80218210(u8 *evt);
s32 func_80218210(u8 *evt) { *(u32 *)(*(u8 **)(evt + 0x168) + 0x398) |= 0x10000U; return 0; }

