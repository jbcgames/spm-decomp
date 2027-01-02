#include <common.h>

extern "C" {

extern char lbl_803428e0[];
extern u8 *marioGetPtr(void);
extern s32 func_80221714(u8 *npc, u8 *part, s32 flags, s32 dmg);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

void func_80221854(u8 *npc, u8 *part);

void func_80221854(u8 *npc, u8 *part)
{
    s32 dmg = *(s32 *)(part + 0x378);
    s32 flags = 0;
    if (*(f32 *)(marioGetPtr() + 0x48)) {
        dmg = 0;
        flags |= 0xc;
    }
    if (func_80221714(npc, part, flags, dmg) != 0) {
        *(s32 *)(npc + 0x510) = 1;
        spsndSFXOn_3D(lbl_803428e0 + 0x1b, npc + 0x2a0);
    }
}

} // extern "C"
