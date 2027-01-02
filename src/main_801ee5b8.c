#include <common.h>

extern s32 *lbl_805ae9fc;

s32 func_801ee5b8(void *evt, s32 isFirstCall);
s32 func_801ee5b8(void *evt, s32 isFirstCall) {
    s32 *w = lbl_805ae9fc;
    (void)evt;
    if (isFirstCall != 0) {
        *w = 6;
    }
    if (*w == 5) {
        return 2;
    }
    return 0;
}
