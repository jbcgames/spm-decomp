#include <common.h>

extern "C" {

void func_80253838(u8 * obj, s32 val);

void func_80253838(u8 * obj, s32 val)
{
    u8 * work = *(u8 **)(obj + 0x0c);
    s32 i;
    s32 v = val;

    for (i = 6; i >= 0; i--)
    {
        *(s32 *)(work + 0x5c + i * 4) = v % 10;
        v /= 10;
    }

    if (1000000.0f == *(f32 *)(work + 0x88))
    {
        for (i = 0; i < 6; i++)
        {
            if (*(s32 *)(work + 0x5c + i * 4) != 0)
            {
                break;
            }
        }
        *(f32 *)(work + 0x88) = (f32)(-i * 8);
    }
}

} // extern "C"
