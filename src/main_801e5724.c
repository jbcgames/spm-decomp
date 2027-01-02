#include <common.h>

extern "C" {

extern void func_801e82dc(u8 *arg);

s32 func_801e5724(u8 *arg);

s32 func_801e5724(u8 *arg)
{
    func_801e82dc(arg);
    return 0;
}

} // extern "C"
