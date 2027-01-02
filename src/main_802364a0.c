#include <common.h>

extern "C" {

extern const char lbl_80343e60[];
extern u8 lbl_80439b70[];
extern u8 lbl_804e3700[];
extern void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);

void func_802364a0(u8 * part);

void func_802364a0(u8 * part)
{
    u8 * npc = *(u8 **)(part + 0x388);
    u8 * tbl = lbl_804e3700;
    u8 * p;

    *(f32 *)(part + 0x08) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(part + 0x0c) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(part + 0x10) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(part + 0x0c) -= *(f32 *)(part + 0x40);

    switch (*(s32 *)(npc + 0x49c))
    {
        case 0x24:
            p = tbl + 0x240;
            break;
        case 0x25:
            p = tbl + 0x2f0;
            break;
        case 0x26:
            p = tbl + 0x358;
            break;
        case 0x1d8:
            p = tbl + 0x2d8;
            break;
        default:
            __assert2(lbl_80343e60, 0x9f, lbl_80343e60 + 0xd, lbl_80343e60 + 0xf);
            p = lbl_80439b70;
            break;
    }
    *(u8 **)(npc + 0x6f4) = p;
    *(u8 **)(part + 0x4c) = p;

    if (*(u32 *)(npc + 0x10) & 1)
    {
        switch (*(s32 *)(npc + 0x49c))
        {
            case 0x24:
                p = tbl + 0x278;
                break;
            case 0x25:
                p = tbl + 0x2f0;
                break;
            case 0x26:
                p = tbl + 0x390;
                break;
            case 0x1d8:
                p = tbl + 0x2d8;
                break;
            default:
                __assert2(lbl_80343e60, 0xac, lbl_80343e60 + 0xd, lbl_80343e60 + 0xf);
                p = lbl_80439b70;
                break;
        }
        *(u8 **)(npc + 0x6f4) = p;
        *(u8 **)(part + 0x4c) = p;
    }
    else if (*(u32 *)(npc + 0x10) & 2)
    {
        switch (*(s32 *)(npc + 0x49c))
        {
            case 0x24:
                p = tbl + 0x2a8;
                break;
            case 0x25:
                p = tbl + 0x328;
                break;
            case 0x26:
                p = tbl + 0x3c0;
                break;
            case 0x1d8:
                p = tbl + 0x2d8;
                break;
            default:
                __assert2(lbl_80343e60, 0xb9, lbl_80343e60 + 0xd, lbl_80343e60 + 0xf);
                p = lbl_80439b70;
                break;
        }
        *(u8 **)(npc + 0x6f4) = p;
        *(u8 **)(part + 0x4c) = p;
    }
}

} // extern "C"
