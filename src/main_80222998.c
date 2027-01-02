#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_80222998(u8 *evt, s32 isFirstCall);

s32 func_80222998(u8 *evt, s32 isFirstCall)
{
    u8 *o = npcIdToPtr(*(s32 *)(*(u8 **)(evt + 0x168) + 0x530));
    (void)isFirstCall;
    if (o != NULL) {
        *(u32 *)(o + 8) |= 0x80000000U;
    }
    return 2;
}

} // extern "C"
