#include <common.h>

extern "C" {

extern char lbl_8033fb78[];
extern s32 pouchCheckPixlSelected(s32 id);
extern void spsndSFXOn_3D(const char *name, void *pos);
extern void npcSfxOn(u8 *npc, const char *name, void *pos);
extern void func_801d1d7c(u8 *npc, s32 b, s32 c, void *pos);

void func_80201840(u8 *npc, s32 b, s32 c, void *pos);

void func_80201840(u8 *npc, s32 b, s32 c, void *pos)
{
    if (c == 5)
    {
        if (pouchCheckPixlSelected(0xe5))
        {
            spsndSFXOn_3D(lbl_8033fb78, pos);
        }
        else
        {
            npcSfxOn(npc, lbl_8033fb78 + 0x18, pos);
        }
    }
    else
    {
        func_801d1d7c(npc, b, c, pos);
    }
}

} // extern "C"
