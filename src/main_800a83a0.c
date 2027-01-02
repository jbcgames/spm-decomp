#include <common.h>

extern void func_800631ac(void *);
extern void func_800631b8(void *);

void func_800a83a0(u8 *p);
void func_800a83a0(u8 *p) { func_800631ac(*(void **)(p + 0xc)); }

void func_800a83a8(u8 *p);
void func_800a83a8(u8 *p) { func_800631b8(*(void **)(p + 0xc)); }

void func_800a83b0(u8 *p, s32 v);
void func_800a83b0(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x64) = v; }

