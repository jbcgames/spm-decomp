#include <common.h>

s32 func_80230848(u8 *evt);
s32 func_80230848(u8 *evt) { u8 *n = *(u8 **)(evt + 0x168); *(f32 *)(n + 0x51c) = *(f32 *)(n + 0x2a0); *(f32 *)(n + 0x520) = *(f32 *)(n + 0x2a8); return 2; }

