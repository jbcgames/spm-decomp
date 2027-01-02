#include <common.h>

void func_801e8f30(s32 a0);

extern u8 *lbl_805ae9f8;

void func_801e8f30(s32 a0) {
    switch (a0) {
        case 37:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x404) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 1.0f;
            break;
        case 9:
        case 12:
        case 13:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x404) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 1.0f;
            break;
        case 14:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = *(f32 *)(lbl_805ae9f8 + 0x404);
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 30.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 0.5f;
            break;
        case 44:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = *(f32 *)(lbl_805ae9f8 + 0x404);
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 360.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 0.5f;
            break;
        case 45:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 360.0f;
            *(f32 *)(lbl_805ae9f8 + 0x404) = 360.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 1.0f;
            break;
        case 46:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = *(f32 *)(lbl_805ae9f8 + 0x404);
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 60.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 0.5f;
            break;
        default:
            *(f32 *)(lbl_805ae9f8 + 0x3f8) = *(f32 *)(lbl_805ae9f8 + 0x404);
            *(f32 *)(lbl_805ae9f8 + 0x3fc) = 60.0f;
            *(f32 *)(lbl_805ae9f8 + 0x400) = 0.0f;
            *(f32 *)(lbl_805ae9f8 + 0x3f4) = 1.0f;
            break;
    }
}
