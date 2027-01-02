#include <common.h>

extern "C" {

extern u8 marioGetGravity(void);

void func_800bcb38(u8 *arg);

void func_800bcb38(u8 *arg)
{
    u8 *wp = *(u8 **)(arg + 0xc);
    *(u8 *)(wp + 0x20) = marioGetGravity();
}

} // extern "C"
