#include <common.h>

extern "C" {

extern char lbl_8033ed98[];
extern u8 *marioGetPtr(void);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern u32 *camGetPtr(s32 id);
extern void func_80143330(void);
extern void marioChgPose(const char *name);

void func_801f42bc(u8 *npc);

void func_801f42bc(u8 *npc)
{
    marioGetPtr();
    if (*(s32 *)(npc + 0x510) == 0)
    {
        *(s32 *)(npc + 0x510) = 1;
        marioKeyOff();
        marioCtrlOff();
        *camGetPtr(0xb) |= 0x4000U;
        *(s32 *)(npc + 0x6e4) = 1;
        func_80143330();
        marioChgPose(lbl_8033ed98 + 0x25);
    }
}

} // extern "C"
