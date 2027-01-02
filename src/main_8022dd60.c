#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);

s32 func_8022dd60(u8 *evt, s32 isFirstCall);

s32 func_8022dd60(u8 *evt, s32 isFirstCall)
{
    s32 val = (*(s32 **)(evt + 0x14))[0];
    u8 *o = npcIdToPtr(*(s32 *)(*(u8 **)(evt + 0x168) + 0x514));
    (void)isFirstCall;
    if (o != NULL) {
        *(s32 *)(o + 0x510) = val;
    }
    return 2;
}

} // extern "C"
