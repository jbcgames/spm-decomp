#include <common.h>

s32 func_80230b68(u8 *evt);
s32 func_80230b68(u8 *evt) { *(f32 *)(*(u8 **)(evt + 0x168) + 0x530) = -1000.0f; return 2; }

