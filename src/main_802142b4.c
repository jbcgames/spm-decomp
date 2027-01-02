#include <common.h>

extern "C" {

extern u8 *animGetPtr(void);

s32 func_802142b4(u8 *param, s32 idx);

s32 func_802142b4(u8 *param, s32 idx)
{
    animGetPtr();
    if (*(s32 *)(param + 4) == idx && (*(u16 *)param & 1U))
    {
        return 1;
    }
    if (*(s32 *)(param + 8) == idx && (*(u16 *)param & 2U))
    {
        return 1;
    }
    if (*(s32 *)(param + 0xc) == idx && (*(u16 *)param & 4U))
    {
        return 1;
    }
    if (*(s32 *)(param + 0x10) == idx && (*(u16 *)param & 8U))
    {
        return 1;
    }
    if (*(s32 *)(param + 0x14) == idx && (*(u16 *)param & 0x10U))
    {
        return 1;
    }
    if (*(s32 *)(param + 0x18) == idx && (*(u16 *)param & 0x10U))
    {
        return 1;
    }
    return 0;
}

} // extern "C"
