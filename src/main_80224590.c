#include <common.h>

s32 func_80224590(u8 *evt);
s32 func_80224590(u8 *evt) { return (*(s32 *)(*(u8 **)(evt + 0x168) + 0x71c) != 0) ? 0 : 2; }
