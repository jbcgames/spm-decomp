#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_801fbaec(u8 *evt, s32 isFirstCall);

s32 func_801fbaec(u8 *evt, s32 isFirstCall)
{
    u8 *o = npcIdToPtr(*(s32 *)(*(u8 **)(evt + 0x168) + 0x514));
    (void)isFirstCall;
    if (o != NULL) {
        *(s32 *)(o + 0x51c) = 0;
        *(s32 *)(o + 0x524) = 1;
    }
    return 2;
}

} // extern "C"
