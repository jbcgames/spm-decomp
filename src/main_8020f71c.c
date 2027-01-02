#include <common.h>

extern void func_801ca3b8(u8 *);

void func_8020f71c(u8 *p);
void func_8020f71c(u8 *p) { *(u32 *)(p + 8) &= ~0x800U; func_801ca3b8(p + 0x44); }

