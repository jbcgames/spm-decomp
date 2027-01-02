#include <common.h>

void func_80219040(void);
void func_80219040(void) {}

void func_80219044(void);
void func_80219044(void) {}

void func_80219048(void);
void func_80219048(void) {}

s32 func_8021904c(u8 *a, s32 b);
s32 func_8021904c(u8 *a, s32 b) {
    if (b == 0) {
        u8 *p = *(u8 **)(a + 0x510);
        if (p != 0 && *(s32 *)(p + 0x8c) == 0) {
            return 0;
        }
    }
    return 1;
}
