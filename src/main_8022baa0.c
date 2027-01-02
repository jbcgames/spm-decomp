#include <common.h>

s32 func_8022baa0(u8 *evt);
s32 func_8022baa0(u8 *evt) { u8 *n = *(u8 **)(evt + 0x168); *(s32 *)(n + 0x18) = *(s32 *)(n + 0x1c); return 2; }

