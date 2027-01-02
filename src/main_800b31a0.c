#include <common.h>

extern void func_800631ac(void *);
extern void func_800631b8(void *);

void func_800b31a0(u8 *p);
void func_800b31a0(u8 *p) { func_800631ac(*(u8 **)(p + 0xc) + 0x44); }

void func_800b31ac(u8 *p);
void func_800b31ac(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x44); }

void func_800b31b8(u8 *p, s32 v);
void func_800b31b8(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x10) = v; }
