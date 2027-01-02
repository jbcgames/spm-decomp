#include <common.h>

extern void func_802097d8(void *, s32, s32, s32);

void func_802097c8(void *a, s32 b, s32 c);
void func_802097c8(void *a, s32 b, s32 c) { func_802097d8(a, b, c, 0x0); }

void func_802097d0(void *a, s32 b, s32 c);
void func_802097d0(void *a, s32 b, s32 c) { func_802097d8(a, b, c, 0x1); }

