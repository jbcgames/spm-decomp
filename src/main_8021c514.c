#include <common.h>

extern "C" {

extern s32 func_802197b4(u8 * npc, u8 * buf, s32 flag);
extern s32 func_8021a35c(u8 * npc, u8 * buf, s32 flag);
extern s32 func_8021af44(u8 * npc, u8 * buf, s32 flag);
extern s32 func_8021ba18(u8 * npc, u8 * buf, s32 flag);

void func_8021c514(u8 * npc);

void func_8021c514(u8 * npc)
{
    u8 buf[0x50];
    u8 * work = *(u8 **)(npc + 0x510);
    s32 found;
    s32 i;
    s32 dir;

    if (*(s32 *)(npc + 0x2ec) == 0)
    {
        if (0.0f == *(f32 *)(work + 0x10))
        {
            dir = 0;
        }
        else if (180.0f == *(f32 *)(work + 0x10))
        {
            dir = 1;
        }
        else if (270.0f == *(f32 *)(work + 0x10))
        {
            dir = 2;
        }
        else
        {
            dir = 3;
        }
    }
    else
    {
        if (0.0f == *(f32 *)(work + 0x10))
        {
            dir = 0;
        }
        else if (180.0f == *(f32 *)(work + 0x10))
        {
            dir = 1;
        }
        else if (270.0f == *(f32 *)(work + 0x10))
        {
            dir = 0;
        }
        else
        {
            dir = 1;
        }
    }

    for (i = 0; i < 4; i++)
    {
        found = 0;
        switch (dir)
        {
            case 0:
                if (func_802197b4(npc, buf, 0) != 0)
                {
                    *(s32 *)(work + 0xc) = 0;
                    found = 1;
                }
                break;
            case 1:
                if (func_8021a35c(npc, buf, 0) != 0)
                {
                    *(s32 *)(work + 0xc) = 1;
                    found = 1;
                }
                break;
            case 2:
                if (func_8021af44(npc, buf, 0) != 0)
                {
                    *(s32 *)(work + 0xc) = 2;
                    found = 1;
                }
                break;
            case 3:
                if (func_8021ba18(npc, buf, 0) != 0)
                {
                    *(s32 *)(work + 0xc) = 3;
                    found = 1;
                }
                break;
        }

        if (found == 1)
        {
            return;
        }

        dir++;
        if (dir == 4)
        {
            dir = 0;
        }
    }

    *(s32 *)(work + 0xc) = 1000;
}

} // extern "C"
