#include <common.h>

extern "C" {

extern u8 * gp;
extern const char lbl_8033aedc[];
extern u8 * animGetPtr(void);
extern u8 * dispGetCurWork(void);
extern s32 strcmp(const char * a, const char * b);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_801da3f0(void * arg1, s32 idx);

s32 func_801da3f0(void * arg1, s32 idx)
{
    u8 * anim = animGetPtr();
    u8 * file = *(u8 **)(anim + 0x20);
    u8 * wp = *(u8 **)(anim + 0x18);
    u8 * mesh = *(u8 **)(file + 0x1a8) + idx * 0x58;
    u8 * mat = *(u8 **)(file + 0x14c) + *(s32 *)(mesh + 0x48) * 0xa8;

    (void)arg1;
    *(u32 *)(wp + 0xf0) &= ~0x2000;
    *(u8 *)(wp + 0xff) = 0xff;

    switch (*(u8 *)(dispGetCurWork() + 1))
    {
        case 4:
        case 7:
            if (strcmp((const char *)mesh, lbl_8033aedc) == 0)
            {
                *(u32 *)(wp + 0xf0) |= 0x2000;
                *(u8 *)(wp + 0xfc) = (u8)(s32)intplGetValue(0xb, *(s32 *)(gp + 0x14), 10, 190.0f, 46.0f);
                *(u8 *)(wp + 0xfd) = (u8)(s32)intplGetValue(0xb, *(s32 *)(gp + 0x14), 10, 255.0f, 61.0f);
                *(u8 *)(wp + 0xfe) = (u8)(s32)intplGetValue(0xb, *(s32 *)(gp + 0x14), 10, 0.0f, 5.0f);
                *(u8 *)(wp + 0xff) = 0xff;
            }
            break;
        case 10:
            if (*(s32 *)(mat + 0xa0) != 3)
            {
                return 1;
            }
            *(u32 *)(wp + 0xf0) |= 0x2000;
            *(u8 *)(wp + 0xfc) = 0xff;
            *(u8 *)(wp + 0xfd) = 0xff;
            *(u8 *)(wp + 0xfe) = 0xff;
            *(u8 *)(wp + 0xff) = (u8)(s32)intplGetValue(0xb, *(s32 *)(gp + 0x14), 60, 0.0f, 255.0f);
            break;
    }

    return 0;
}

} // extern "C"
