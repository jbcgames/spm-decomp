#include <common.h>

extern "C" {

extern void func_801bcc00(u8 *p, s32 a);

s32 func_80206de4(u8 *a, u8 *b);

s32 func_80206de4(u8 *a, u8 *b)
{
    u8 *p = *(u8 **)(b + 0x388);
    (void)a;
    if (*(s32 *)(p + 0x2f8) != 0xc) {
        return 2;
    }
    func_801bcc00(p, 0);
    return 3;
}

} // extern "C"
