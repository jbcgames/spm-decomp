#include <common.h>

extern "C" {

extern void func_801ca3e0(u8 *p);

s32 func_8022792c(u8 *evt, s32 isFirstCall);

s32 func_8022792c(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_801ca3e0(*(u8 **)(evt + 0x168) + 0x44);
    return 2;
}

} // extern "C"
