#include <common.h>

extern "C" {

extern char lbl_8033ed98[];
extern void *marioGetPtr(void);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern u32 *camGetPtr(s32 id);
extern void func_80143330(void);
extern void marioChgPose(const char *pose);
extern void spsndSFXOn_3D(const char *sfx, void *pos);

void func_801f3f58(u8 *npc);

void func_801f3f58(u8 *npc)
{
    marioGetPtr();
    if (*(s32 *)(npc + 0x510) != 0 && *(s32 *)(npc + 0x520) == 0)
    {
        *(s32 *)(npc + 0x520) = 1;
        marioKeyOff();
        marioCtrlOff();
        *(s32 *)(npc + 0x6e4) = 1;
        *camGetPtr(11) |= 0x4000U;
        func_80143330();
        marioChgPose(lbl_8033ed98 + 0x25);
        spsndSFXOn_3D(lbl_8033ed98 + 0x29, npc + 0x2a0);
    }
}

} // extern "C"
