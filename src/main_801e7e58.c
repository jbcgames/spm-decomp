#include <common.h>

extern "C" {

extern void func_8012ce4c(u8 *evt);

s32 func_801e7e58(u8 *evt, s32 isFirstCall);

s32 func_801e7e58(u8 *evt, s32 isFirstCall)
{
    (void)isFirstCall;
    func_8012ce4c(evt);
    return 2;
}

} // extern "C"
