#include <common.h>

extern void func_800631b8(void *);

void func_8009c600(u8 *p);
void func_8009c600(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x1e4); }

void func_8009c60c(u8 *p, s32 v);
void func_8009c60c(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x1c) = v + 1; }

