#include <common.h>

extern void func_801cc644(u8 *p);
extern void func_801cc8d0(void);

void func_801d7b10(u8 *p);
void func_801d7b10(u8 *p) { *(s32 *)(p + 0x514) = 1; func_801cc644(p); }

void func_801d7b1c(void);
void func_801d7b1c(void) { func_801cc8d0(); }

void func_801d7b20(u8 *p);
void func_801d7b20(u8 *p) { *(s32 *)(p + 0x514) = 10; }

void func_801d7b2c(void);
void func_801d7b2c(void) {}
