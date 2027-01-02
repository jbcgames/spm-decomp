#include <common.h>

extern "C" {

extern u8 *lbl_805aea10;
extern void func_80228668(u8 *p);
extern void func_802297b0(void);

void func_8022a668(void);

void func_8022a668(void)
{
    u8 *p = *(u8 **)(lbl_805aea10 + 0x20);
    if (*(u32 *)(p + 8) & 1U) {
        func_80228668(p);
        func_802297b0();
    }
}

} // extern "C"
