#include <common.h>

extern void func_801cc644(u8 *);
extern void func_801cc8d0(void);

void func_801d9d14(u8 *p);
void func_801d9d14(u8 *p) { *(s32 *)(p + 0x530) = 10; func_801cc644(p); }

void func_801d9d20(void);
void func_801d9d20(void) { func_801cc8d0(); }

