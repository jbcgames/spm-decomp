#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);

s32 func_8020fd0c(u8 *evt, s32 isFirstCall);

s32 func_8020fd0c(u8 *evt, s32 isFirstCall)
{
    u8 *wp = npcGetWorkPtr();
    s32 n = *(s32 *)(wp + 4);
    u8 *p = *(u8 **)(wp + 8);
    s32 i;
    (void)evt;
    (void)isFirstCall;
    for (i = 0; i < n; i++, p += 0x748) {
        if ((*(u32 *)(p + 8) & 1U) && *(s32 *)(p + 0x49c) == 0x12b && *(s32 *)(p + 0x2f8) == 1) {
            return 0;
        }
    }
    return 2;
}

} // extern "C"
