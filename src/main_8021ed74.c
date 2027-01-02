#include <common.h>

extern void func_801e46a4(void);

s32 func_8021ed74(u8 *evt, s32 isFirstCall);
s32 func_8021ed74(u8 *evt, s32 isFirstCall) { (void)isFirstCall; *(void **)(*(u8 **)(evt + 0x168) + 0x6d4) = (void *)func_801e46a4; return 2; }
