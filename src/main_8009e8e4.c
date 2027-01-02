#include <common.h>

extern "C" {

extern f32 frand(f32 max);

void func_8009e8e4(u8 *data, s32 idx);

void func_8009e8e4(u8 *data, s32 idx) {
    u8 *p = data + idx * 0x20;
    *(f32 *)(p + 0x3e8) *= 0.995f;
    *(f32 *)(p + 0x3ec) *= 0.995f;
    *(f32 *)(p + 0x3f0) *= 0.995f;
    *(f32 *)(p + 0x3ec) *= (0.9f + frand(0.07f));
    if (*(f32 *)(p + 0x3dc) > 270.0f) {
        *(f32 *)(p + 0x3dc) += 0.2f * (270.0f - *(f32 *)(p + 0x3dc));
        *(f32 *)(p + 0x3ec) = *(f32 *)(p + 0x3ec) * 0.9f - 0.2f;
    } else if (*(f32 *)(p + 0x3dc) < 30.0f) {
        *(f32 *)(p + 0x3dc) += 0.2f * (30.0f - *(f32 *)(p + 0x3dc));
        *(f32 *)(p + 0x3ec) = *(f32 *)(p + 0x3ec) * 0.9f + 0.2f;
    } else {
        *(f32 *)(p + 0x3ec) += 0.1f;
    }
    u8 *q = data + idx * 0x20;
    *(f32 *)(q + 0x3ec) += 0.1f;
    *(f32 *)(q + 0x3d8) += *(f32 *)(p + 0x3e8);
    *(f32 *)(p + 0x3dc) += *(f32 *)(q + 0x3ec);
    *(f32 *)(q + 0x3e0) += *(f32 *)(p + 0x3f0);
    *(u8 *)(q + 0x3d5) += 1;
}

} // extern "C"
