#include <common.h>

extern "C" {

extern u8 *func_80130e80(s32 a);
extern void func_80164038(u8 *p);

s32 func_801f0a10(u8 *evt, s32 isFirstCall);

s32 func_801f0a10(u8 *evt, s32 isFirstCall)
{
    u8 *p = func_80130e80(0);
    (void)evt;
    (void)isFirstCall;
    if (p == NULL) {
        return 2;
    }
    if (*(u16 *)p & 0x10U) {
        return 2;
    }
    func_80164038(p);
    return 2;
}

} // extern "C"
