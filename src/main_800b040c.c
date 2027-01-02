#include <common.h>

extern void func_800631b8(void *);

void func_800b040c(u8 *p);
void func_800b040c(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x60); }

void func_800b0418(u8 *p, s32 v);
void func_800b0418(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x24) = v + 1; }

