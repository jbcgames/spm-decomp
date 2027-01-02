#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void npcDropFromCatch(u32 id);

s32 func_801d6d00(u8 *evt, s32 isFirstCall);

s32 func_801d6d00(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    u8 *c = *(u8 **)(m + 0x3a4);
    (void)evt;
    (void)isFirstCall;
    if (c != NULL && *(s32 *)(m + 0x3a8) == 1 && (*(u32 *)(c + 8) & 1U)) {
        npcDropFromCatch(*(u32 *)(m + 0x18));
    }
    return 2;
}

} // extern "C"
