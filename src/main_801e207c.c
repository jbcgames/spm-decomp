#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f0;
extern void evtDeleteID(s32 id);

s32 func_801e207c(u8 *evt, s32 isFirstCall);

s32 func_801e207c(u8 *evt, s32 isFirstCall)
{
    (void)evt;
    (void)isFirstCall;
    if (*(s32 *)(lbl_805ae9f0 + 0x80) != 0) {
        evtDeleteID(*(s32 *)(lbl_805ae9f0 + 0x80));
        *(s32 *)(lbl_805ae9f0 + 0x80) = 0;
    }
    return 2;
}

} // extern "C"
