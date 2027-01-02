#include <common.h>

s32 func_80236730(u8 *evt);
s32 func_80236730(u8 *evt) { u8 *n = *(u8 **)(evt + 0x168); *(s32 *)(n + 0x514) = (*(s32 *)(n + 0x40c) != 0); return 2; }

