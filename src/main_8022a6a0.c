#include <common.h>

extern u8 *lbl_805aea10;
extern void func_8022a2d0(u8 *);

void func_8022a6a0(void);
void func_8022a6a0(void) { u8 *p = *(u8 **)(lbl_805aea10 + 0x20); if (*(u32 *)(p + 8) & 1) { func_8022a2d0(p); } }

