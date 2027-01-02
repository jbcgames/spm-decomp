#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern void func_801c2558(u8 * part, s32 arg2);

void func_801d67f4(u8 * part, s32 arg2);

void func_801d67f4(u8 * part, s32 arg2)
{
    u8 * npc = *(u8 **)(part + 0x388);
    s32 flag = 0;
    s32 dir;

    if (*(u16 *)(part + 0x00) != 1)
    {
        flag = 1;
    }

    if (*(s32 *)(npc + 0x510) > 0)
    {
        dir = *(s32 *)(npc + 0x508);
    }
    else
    {
        dir = -*(s32 *)(npc + 0x508);
    }

    if (*(s32 *)(npc + 0x2f8) == 4 && (*(u32 *)(npc + 0x46c) & 4) == 0)
    {
        if (flag == 0)
        {
            *(Vec3Local *)(part + 0x3c) = (Vec3Local){ 18.0f, 40.0f, 20.0f };
            *(Vec3Local *)(part + 0x20) = (Vec3Local){ 0.0f, -20.0f, 0.0f };
        }
        else
        {
            *(Vec3Local *)(part + 0x3c) = (Vec3Local){ 45.0f, 45.0f, 45.0f };
            Vec3Local off = { 0.0f, -45.0f, 0.0f };
            off.x = (f32)(dir * -20);
            *(Vec3Local *)(part + 0x20) = off;
        }
    }
    else
    {
        if (flag == 0)
        {
            *(Vec3Local *)(part + 0x3c) = (Vec3Local){ 40.0f, 18.0f, 20.0f };
            *(Vec3Local *)(part + 0x20) = (Vec3Local){ 0.0f, 0.0f, 0.0f };
        }
        else
        {
            *(Vec3Local *)(part + 0x3c) = (Vec3Local){ 45.0f, 45.0f, 45.0f };
            Vec3Local off = { 0.0f, 20.0f, 0.0f };
            off.x = (f32)(dir * 40);
            *(Vec3Local *)(part + 0x20) = off;
        }
    }

    func_801c2558(part, arg2);
}

} // extern "C"
