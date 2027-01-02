#include <common.h>

void func_801d8660(u8 *p);
void func_801d8660(u8 *p) { *(u32 *)(p + 8) &= ~0x800U; *(s32 *)(p + 0x520) = 1; }
