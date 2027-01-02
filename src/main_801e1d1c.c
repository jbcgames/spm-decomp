#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *lbl_805ae9f0;
extern u8 lbl_8033aa68[];

s32 func_801e1d1c(void);

s32 func_801e1d1c(void) {
    u8 *arr = *(u8 **)(lbl_805ae9f0 + 8);
    s32 i = 0;
    while (i < *(s32 *)(lbl_805ae9f0 + 4)) {
        if (i == 0) {
            Vec v = *(Vec *)(lbl_8033aa68 + 0x2fc);
            *(f32 *)(arr + 0x18) = v.x;
            *(f32 *)(arr + 0x1c) = v.y;
            *(f32 *)(arr + 0x20) = v.z;
        } else {
            Vec v = *(Vec *)(lbl_8033aa68 + 0x308);
            v.x = 150.0f * (f32)i - 500.0f;
            *(f32 *)(arr + 0x18) = v.x;
            *(f32 *)(arr + 0x1c) = v.y;
            *(f32 *)(arr + 0x20) = v.z;
        }
        Vec v2 = *(Vec *)(lbl_8033aa68 + 0x314);
        *(f32 *)(arr + 0x48) = v2.x;
        *(f32 *)(arr + 0x4c) = v2.y;
        *(f32 *)(arr + 0x50) = v2.z;
        f32 dy;
        if (i < 8) {
            dy = 3.0f * (f32)(-i);
        } else {
            dy = -24.0f - 2.0f * (f32)(i - 8);
        }
        f32 add = 1000.0f + dy;
        *(f32 *)(arr + 0x1c) += add;
        *(f32 *)(arr + 0x28) += add;
        *(f32 *)(arr + 0x20) = 0.0f;
        *(f32 *)(arr + 0x2c) = 0.0f;
        arr += 0x130;
        i++;
    }
    return 2;
}

} // extern "C"
