#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 func_801cc150(u8 *npc, u8 *part, u8 *a2, u32 flags, s32 a4, s32 a5);
extern s32 marioCheck3d(void);
extern u8 *marioGetPtr(void);
extern void marioKeyOff(void);
extern void marioChgPose(const char *name);
extern char lbl_803428e0[];

s32 func_80221714(u8 *npc, u8 *part, u32 flags, s32 a3);

s32 func_80221714(u8 *npc, u8 *part, u32 flags, s32 a3) {
    u8 *part2 = npcGetPartById(npc, 2);
    s32 dmg = 0;
    if (*(s32 *)(npc + 0x2f8) == 4) {
        dmg = 7;
    }
    switch (*(s32 *)(npc + 0x518)) {
        case 0:
            flags |= 0x200;
            break;
        case 1:
            if (func_801cc150(npc, part, part + 8, flags, a3, dmg) != 0) {
                *(s32 *)(npc + 0x520) = 1;
                *(s32 *)(npc + 0x524) = 0;
                if (marioCheck3d() == 0) {
                    *(f32 *)(npc + 0x98) = 100.0f;
                    *(f32 *)(part2 + 0xa8) = 100.0f;
                }
                u8 *mario = marioGetPtr();
                marioKeyOff();
                marioChgPose(lbl_803428e0 + 0x17);
                *(u32 *)(mario + 8) |= 2;
                return 1;
            }
            return 0;
        case 2:
            flags |= 0x400;
            break;
        case 3:
            flags |= 0x100;
            break;
        case 4:
            flags |= 0x800;
            break;
    }
    return func_801cc150(npc, part, part + 8, flags, a3, dmg);
}

} // extern "C"
