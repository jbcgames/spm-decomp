#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

void func_801e1ea8(s32 mode, u8 *p);

void func_801e1ea8(s32 mode, u8 *p)
{
    u8 *m = marioGetPtr();
    switch (mode) {
    case 0:
        *(f32 *)(p + 0x19c) = *(f32 *)(m + 0x5c);
        *(f32 *)(p + 0x1a8) = *(f32 *)(m + 0x5c);
        *(f32 *)(p + 0x1a0) = 1200.0f;
        *(f32 *)(p + 0x1ac) = 1200.0f;
        *(f32 *)(p + 0x1b0) = -25.0f;
        *(f32 *)(p + 0x1a4) = 975.0f;
        break;
    case 1:
        *(f32 *)(p + 0x1a8) = 20.0f + *(f32 *)(m + 0x5c);
        *(f32 *)(p + 0x1ac) = 1125.0f;
        *(f32 *)(p + 0x1a0) = 1250.0f;
        *(f32 *)(p + 0x19c) = *(f32 *)(m + 0x5c) - 250.0f;
        *(f32 *)(p + 0x1a4) = 0.0f;
        *(f32 *)(p + 0x1b0) = 0.0f;
        break;
    }
}

} // extern "C"
