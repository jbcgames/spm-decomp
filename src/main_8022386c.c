#include <common.h>

extern "C" {

extern char lbl_80342d18[];
extern s32 pouchCheckPixlSelected(s32 id);
extern void spsndSFXOn_3D(const char *name, void *pos);
extern void npcSfxOn(u8 *npc, const char *name, void *pos);
extern void func_801d1d7c(u8 *npc, s32 a, s32 b, void *pos, s32 mode);

void func_8022386c(u8 *npc, s32 a, s32 b, void *pos, s32 mode);

void func_8022386c(u8 *npc, s32 a, s32 b, void *pos, s32 mode)
{
    switch (b)
    {
        case 5:
            if (pouchCheckPixlSelected(0xe5))
            {
                spsndSFXOn_3D(lbl_80342d18, pos);
            }
            else if (mode == 2)
            {
                npcSfxOn(npc, lbl_80342d18 + 0x18, pos);
            }
            else
            {
                npcSfxOn(npc, lbl_80342d18 + 0x2b, pos);
            }
            break;
        default:
            func_801d1d7c(npc, a, b, pos, mode);
            break;
    }
}

} // extern "C"
