#include <common.h>

extern "C" {

extern char lbl_80342e40[];
extern void effSmallStar(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 d, f32 e, f32 f, f32 g);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

void func_80225524(u8 *npc);

void func_80225524(u8 *npc)
{
    s32 state = *(s32 *)(npc + 0x524);
    if (state == 8 || state == 6 || state == 10) {
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x494) = 0.0f;
        *(f32 *)(npc + 0x3bc) = 450.0f;
        *(f32 *)(npc + 0x498) = 1.0f;
        *(f32 *)(npc + 0x470) = 1.0f;
        *(s32 *)(npc + 0x524) = 5;
        effSmallStar(2, 5, 0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 0.0f, -1.0f, 0.0f, 450.0f);
        spsndSFXOn_3D(lbl_80342e40 + 0x86, npc + 0x2a0);
    }
}

} // extern "C"
