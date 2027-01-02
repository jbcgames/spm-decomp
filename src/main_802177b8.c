#include <common.h>

void func_802177b8(u8 *p);
void func_802177b8(u8 *p) {
    *(u32 *)(p + 8) &= ~0x800U;
    *(s32 *)(p + 0x534) = 0;
}

void func_802177d0(u8 *p);
void func_802177d0(u8 *p) {
    *(s32 *)(p + 0x528) = 1;
}
