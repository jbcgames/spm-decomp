#include <common.h>

extern "C" {

extern void func_80164038(s32 v);

s32 func_8020b31c(u8 *evt, s32 isFirstCall);

s32 func_8020b31c(u8 *evt, s32 isFirstCall)
{
    s32 v = *(s32 *)(*(u8 **)(evt + 0x168) + 0x54c);
    (void)isFirstCall;
    if (v != -1) {
        func_80164038(v);
    }
    return 2;
}

} // extern "C"
