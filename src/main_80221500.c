#include <common.h>

void func_80221500(u8 *p);
void func_80221500(u8 *p) {
    u8 *q = *(u8 **)(p + 0x38c);
    *(f32 *)(p + 8) = *(f32 *)(q + 8);
    *(f32 *)(p + 0xc) = *(f32 *)(q + 0xc);
    *(f32 *)(p + 0x10) = *(f32 *)(q + 0x10);
    *(f32 *)(p + 0xc) += *(f32 *)(q + 0x40);
}
