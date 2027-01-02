#include <common.h>

extern void func_801bcc00(u8 *, s32);

void func_8020614c(u8 *p);
void func_8020614c(u8 *p) { if (++*(s32 *)(p + 0x324) >= 3) { func_801bcc00(p, 4); } }

