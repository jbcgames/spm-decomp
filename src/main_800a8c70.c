#include <common.h>

extern "C" {

extern void func_800631ac(u8 *p);

void func_800a8c70(u8 *arg);

void func_800a8c70(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    func_800631ac(wp + 0x38);
    *(u8 *)(wp + 0x57) = 1;
}

} // extern "C"
