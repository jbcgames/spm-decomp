#include <common.h>

typedef struct { f32 x, y, z; } Vec;

void func_800c0b54(u8 *p, Vec *v);
void func_800c0b54(u8 *p, Vec *v) {
    u8 *d = *(u8 **)(p + 0xc);
    *(Vec *)(d + 0x14) = *v;
}

void func_800c0b74(u8 *p, u8 v);
void func_800c0b74(u8 *p, u8 v) {
    *(u8 *)(*(u8 **)(p + 0xc) + 0x20) = v;
}
