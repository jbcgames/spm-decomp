#include <common.h>

extern "C" {

extern void *func_800af9d8(s32 a);
extern void func_800afae0(void *a, s32 b, u8 *c);

s32 func_80223148(u8 *evt, s32 isFirstCall);

s32 func_80223148(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x510) == 0) {
        return 2;
    }
    func_800afae0(func_800af9d8(0), -1, npc + 0x24);
    return 2;
}

} // extern "C"
