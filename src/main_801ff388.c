#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern const Vec3Local lbl_8033f4e0;
extern const char lbl_8033f590[];
extern f32 animPoseGetLoopTimes(s32 id);
extern void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);
extern void func_801c2558(u8 * part, s32 arg2);

void func_801ff388(u8 * part, s32 arg2);

void func_801ff388(u8 * part, s32 arg2)
{
    u8 * npc = *(u8 **)(part + 0x388);
    s32 mode;

    switch (*(s32 *)(npc + 0x10c))
    {
        case 0x1a:
        {
            f32 t = animPoseGetLoopTimes(*(s32 *)(npc + 0x44));
            s32 n = (s32)(9.0f * (t - (s32)t));
            mode = (n <= 2) ? 1 : 2;
            break;
        }
        case 0x1b:
            mode = 2;
            break;
        case 0x1c:
        {
            f32 t = animPoseGetLoopTimes(*(s32 *)(npc + 0x44));
            s32 n = (s32)(9.0f * (t - (s32)t));
            mode = (n <= 3) ? 2 : 0;
            break;
        }
        default:
            mode = 0;
            break;
    }

    switch (mode)
    {
        case 0:
            *(u32 *)(part + 0x2c) |= 0x10000006;
            *(s32 *)(npc + 0x514) = 0;
            *(Vec3Local *)(part + 0x20) = lbl_8033f4e0;
            break;
        case 1:
            *(u32 *)(part + 0x2c) &= ~0x10000006;
            *(s32 *)(npc + 0x514) = 1;
            *(f32 *)(part + 0x20) = -12.0f * (f32)*(s32 *)(npc + 0x508);
            *(f32 *)(part + 0x24) = 20.0f;
            *(f32 *)(part + 0x28) = 3.0f;
            break;
        case 2:
            *(u32 *)(part + 0x2c) &= ~0x10000006;
            *(s32 *)(npc + 0x514) = 1;
            *(f32 *)(part + 0x20) = 4.0f * (f32)*(s32 *)(npc + 0x508);
            *(f32 *)(part + 0x24) = 40.0f;
            *(f32 *)(part + 0x28) = 3.0f;
            break;
        default:
            __assert2(lbl_8033f590, 0xfb, lbl_8033f590 + 0xd, lbl_8033f590 + 0xf);
            break;
    }

    func_801c2558(part, arg2);
}

} // extern "C"
