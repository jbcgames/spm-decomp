#include <common.h>

extern void func_801cc644(u8 *p);
extern void func_801cc8d0(void);

void func_802127a8(u8 *p);
void func_802127a8(u8 *p) { *(s32 *)(p + 0x540) = 10; func_801cc644(p); }

void func_802127b4(void);
void func_802127b4(void) { func_801cc8d0(); }

void func_802127b8(u8 *p);
void func_802127b8(u8 *p) { *(s32 *)(p + 0x540) = 100; }

void func_802127c4(void);
void func_802127c4(void) {}
