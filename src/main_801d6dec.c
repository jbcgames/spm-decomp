#include <common.h>

void func_801d6dec(u8 *p);
void func_801d6dec(u8 *p) { *(u32 *)(p + 8) &= ~0x800U; }

void func_801d6dfc(u8 *p);
void func_801d6dfc(u8 *p) { *(u32 *)(p + 0x88) &= ~0x80U; }
