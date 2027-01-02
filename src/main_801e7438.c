#include <common.h>

extern "C" {

extern u8 *lbl_805ae190;
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801e7438(u8 *evt, s32 isFirstCall);

s32 func_801e7438(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    s32 n = *(s32 *)(lbl_805ae190 + 0);
    u8 *p = *(u8 **)(lbl_805ae190 + 4);
    s32 found;
    s32 i;
    (void)isFirstCall;
    for (i = 0; i < n; i++, p += 0x220) {
        if (*(u16 *)(p + 2) & 1U) {
            found = 0;
            goto done;
        }
    }
    found = 1;
done:
    if (found) {
        evtSetValue(evt, var, 1);
    } else {
        evtSetValue(evt, var, 0);
    }
    return 2;
}

} // extern "C"
