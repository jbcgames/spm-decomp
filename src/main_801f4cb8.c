#include <common.h>

extern "C" {

extern void npcSfxOn(u8 *npc, const char *sfx, u8 *pos);
extern s32 pouchCheckPixlSelected(s32 id);
extern void spsndSFXOn_3D(const char *sfx, u8 *pos);

void func_801f4cb8(u8 *npc, u16 *part, s32 type, u8 *pos, s32 param5);

void func_801f4cb8(u8 *npc, u16 *part, s32 type, u8 *pos, s32 param5)
{
    if (*part == 2)
    {
        npcSfxOn(npc, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0x6f, pos);
        return;
    }

    switch (type)
    {
        case 4:
            npcSfxOn(npc, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0x84, pos);
            break;
        case 5:
            if (pouchCheckPixlSelected(0xe5) != 0)
            {
                spsndSFXOn_3D("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0x99, pos);
            }
            else if (param5 == 2)
            {
                npcSfxOn(npc, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0xb1, pos);
            }
            else
            {
                npcSfxOn(npc, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0x84, pos);
            }
            break;
        default:
            if (*(s32 *)(npc + 0x4f4) > 0)
            {
                npcSfxOn(npc, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0bbbbbbbbbbbbbbbbbbbb\0cccccccccccccccccccc\0ddddddddddddddddddddddd\0eeeeeeeeee" + 0x84, pos);
            }
            break;
    }
}

} // extern "C"
