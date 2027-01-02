#include <common.h>

extern "C" {

extern f64 cos(f64 x);
extern void func_801c2558(u8 *part, void *b);

void func_802092f4(u8 *part, void *b);

void func_802092f4(u8 *part, void *b)
{
    u8 *npc = *(u8 **)(part + 0x388);
    f32 c = (f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x104));
    switch (*(u16 *)(part + 0)) {
    case 10:
        *(f32 *)(part + 0x20) = -25.0f * c;
        break;
    case 11:
        *(f32 *)(part + 0x20) = 25.0f * c;
        break;
    case 8: {
        f32 t = 0.5f * (1.0f + c);
        *(f32 *)(part + 0x20) = -50.0f * t + 85.0f * (1.0f - t);
        break;
    }
    case 9: {
        f32 t = 0.5f * (1.0f + c);
        *(f32 *)(part + 0x20) = 85.0f * t + -50.0f * (1.0f - t);
        break;
    }
    }
    func_801c2558(part, b);
}

} // extern "C"
