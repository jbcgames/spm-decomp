#include <common.h>

extern void func_800631ac(void *);
extern void func_800631b8(void *);

void func_800a3150(u8 *p);
void func_800a3150(u8 *p) { func_800631ac(*(u8 **)(p + 0xc) + 0x40); }

void func_800a315c(u8 *p);
void func_800a315c(u8 *p) { func_800631b8(*(u8 **)(p + 0xc) + 0x40); }

void func_800a3168(u8 *p, s32 v);
void func_800a3168(u8 *p, s32 v) { *(s32 *)(*(u8 **)(p + 0xc) + 0x5c) = v; }
