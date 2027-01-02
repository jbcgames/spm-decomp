#include <common.h>

extern "C" {

extern char lbl_803428e0[];
extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *m, u8 *npc);
extern u8 *func_801c2480(u8 *npc, s32 id);
extern void npcDropFromCatch(s32 a);
extern s32 func_80221714(u8 *npc, u8 *part, u32 flags, s32 dmg);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

s32 func_802218f4(u8 *npc, s32 type);

s32 func_802218f4(u8 *npc, s32 type)
{
    u8 *part = func_801c2480(npc, func_801be14c(marioGetPtr(), npc));
    if (part == NULL) {
        return 0;
    }
    switch (type) {
    case 1:
    case 2: {
        s32 dmg;
        u32 flags;
        npcDropFromCatch(0);
        dmg = *(s32 *)(part + 0x378);
        flags = 0;
        if (*(f32 *)(marioGetPtr() + 0x48) != 0.0f) {
            dmg = 0;
            flags |= 0xcU;
        }
        if (func_80221714(npc, part, flags, dmg) != 0) {
            *(s32 *)(npc + 0x510) = 1;
            spsndSFXOn_3D(lbl_803428e0 + 0x1b, npc + 0x2a0);
        }
        return 0;
    }
    default:
        return 1;
    }
}

} // extern "C"
