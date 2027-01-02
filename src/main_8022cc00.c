#include <common.h>

extern "C" {

extern char lbl_803431c0[];
extern s32 spsndSFXOn_3D(const char *name, void *pos);
extern void spsndSetSfxPlayerPos(s32 sfx, void *pos);

s32 func_8022cc00(u8 *evt, s32 isFirstCall);

s32 func_8022cc00(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 sfx;

    if (isFirstCall)
    {
        switch (*(s32 *)(npc + 0x510))
        {
            case 2:
                sfx = spsndSFXOn_3D(lbl_803431c0 + 0xd0, npc + 0x2a0);
                break;
            case 3:
                sfx = spsndSFXOn_3D(lbl_803431c0 + 0xea, npc + 0x2a0);
                break;
            case 4:
                sfx = spsndSFXOn_3D(lbl_803431c0 + 0x104, npc + 0x2a0);
                break;
        }
        *(s32 *)(npc + 0x534) = sfx;
    }
    else
    {
        sfx = *(s32 *)(npc + 0x534);
    }
    spsndSetSfxPlayerPos(sfx, npc + 0x2a0);
    return 0;
}

} // extern "C"
