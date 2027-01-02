#include <common.h>

extern void func_801ccce0(u8 *p);
extern void func_801ccf74(u8 *p);

void func_801e53c0(u8 *p);
void func_801e53c0(u8 *p) {
    *(s32 *)(p + 0x540) = 1;
    *(f32 *)(p + 0x514) = -*(f32 *)(p + 0x514);
    func_801ccce0(p);
}

void func_801e53d8(u8 *p);
void func_801e53d8(u8 *p) {
    *(s32 *)(p + 0x540) = 1;
    *(f32 *)(p + 0x514) = -*(f32 *)(p + 0x514);
    func_801ccf74(p);
}
