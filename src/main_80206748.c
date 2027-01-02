#include <common.h>

extern "C" {

extern f32 lbl_80340420[3];
extern void func_801ca198(u8 *npc);
extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *m, u8 *npc);
extern u8 *func_801c2480(u8 *npc, s32 id);

void func_80206748(u8 *npc);

void func_80206748(u8 *npc)
{
    u8 *part;
    f32 x, y, z;
    func_801ca198(npc);
    *(u32 *)(npc + 8) &= ~0x800U;
    x = lbl_80340420[0];
    y = lbl_80340420[1];
    z = lbl_80340420[2];
    *(f32 *)(npc + 0xe4) = x;
    *(f32 *)(npc + 0xe8) = y;
    *(f32 *)(npc + 0xec) = z;
    part = func_801c2480(npc, func_801be14c(marioGetPtr(), npc));
    *(f32 *)(part + 0xf4) = lbl_80340420[0];
    *(f32 *)(part + 0xf8) = lbl_80340420[1];
    *(f32 *)(part + 0xfc) = lbl_80340420[2];
}

} // extern "C"
