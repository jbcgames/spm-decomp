#include <common.h>

extern "C" {

typedef struct GXColorLocal {
    u8 r, g, b, a;
} GXColorLocal;

extern u8 *animGetPtr(void);

s32 func_801f6e24(u8 *param, s32 idx);

s32 func_801f6e24(u8 *param, s32 idx)
{
    u8 *anim = animGetPtr();
    u8 *p = *(u8 **)(anim + 0x18);
    u8 *npc = *(u8 **)(param + 4);
    s32 state = *(s32 *)(npc + 0x514);

    if (idx == *(s32 *)param)
    {
        switch (state)
        {
            case 0:
                *(u32 *)(p + 0xf4) |= 0x1000U;
                *(GXColorLocal *)(p + 0x100) = (GXColorLocal){ 0xFF, 0x20, 0x2A, 0xFF };
                break;
            case 1:
                *(u32 *)(p + 0xf4) |= 0x1000U;
                *(GXColorLocal *)(p + 0x100) = (GXColorLocal){ 0x33, 0x8C, 0xFF, 0xFF };
                break;
            case 2:
                *(u32 *)(p + 0xf4) |= 0x1000U;
                *(GXColorLocal *)(p + 0x100) = (GXColorLocal){ 0xFF, 0xE9, 0x20, 0xFF };
                break;
        }
    }
    else
    {
        *(u32 *)(p + 0xf4) &= ~0x1000U;
    }

    return 0;
}

} // extern "C"
