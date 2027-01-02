#include <common.h>

extern void func_800631b8(void *);

void func_800b3a60(u8 *p);
void func_800b3a60(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x5c); }

void func_800b3a6c(u8 *p, s32 v);
void func_800b3a6c(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x28) = v + 1; }

