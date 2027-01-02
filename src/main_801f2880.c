#include <common.h>

extern "C" {

extern const char lbl_8033e674[];

extern u8 * marioGetPtr(void);
extern s32 func_8016bba4(void);
extern s32 func_80158930(void);
extern s32 func_801a96a4(void);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern u8 * camGetPtr(s32 id);
extern void func_80143330(void);
extern void marioChgPose(const char * pose);
extern void spsndSFXOn_3D(const char * name, void * pos);
extern void func_801cc150(u8 * npc, u8 * part, void * pos, s32 a, s32 b, s32 c);

void func_801f2880(u8 * npc, u8 * part);

void func_801f2880(u8 * npc, u8 * part)
{
    u8 * mario = marioGetPtr();
    s32 action = 0;

    switch (*(s32 *)(npc + 0x514))
    {
        case 1:
            if (*(u16 *)(part + 0x00) == 1)
            {
                if (func_8016bba4() != 0 || func_80158930() != 0 || func_801a96a4() != 0 || (*(u32 *)(mario + 0x10) & 0x80) != 0)
                {
                    action = 0;
                }
                else
                {
                    action = 1;
                }
            }
            break;
        case 2:
            if (*(u16 *)(part + 0x00) == 3 || *(u16 *)(part + 0x00) == 4)
            {
                if (func_8016bba4() != 0 || func_80158930() != 0 || func_801a96a4() != 0 || (*(u32 *)(mario + 0x10) & 0x80) != 0)
                {
                    action = 0;
                }
                else
                {
                    action = 2;
                }
            }
            break;
        case 3:
            if (*(u16 *)(part + 0x00) == 1)
            {
                action = 3;
            }
            break;
        case 6:
        {
            u8 * p6 = npcGetPartById(npc, 6);
            if (p6 != NULL && *(s32 *)(p6 + 0x2b8) != 0)
            {
                *(s32 *)(p6 + 0x2bc) = 1;
            }
            break;
        }
    }

    switch (action)
    {
        case 1:
            if ((*(u32 *)(npc + 0x398) & 0x8000000a) == 0)
            {
                *(s32 *)(npc + 0x518) = 1;
                marioKeyOff();
                marioCtrlOff();
                *(u32 *)(camGetPtr(11) + 0x00) |= 0x4000;
                *(s32 *)(npc + 0x6e4) = 1;
                func_80143330();
                marioChgPose(lbl_8033e674 + 0x49);
                spsndSFXOn_3D(lbl_8033e674 + 0x4d, mario + 0x5c);
            }
            break;
        case 2:
            if ((*(u32 *)(npc + 0x398) & 0x8000000a) == 0)
            {
                *(s32 *)(npc + 0x518) = 1;
                func_80143330();
                marioKeyOff();
                marioCtrlOff();
                *(s32 *)(npc + 0x6e4) = 1;
                *(u32 *)(camGetPtr(11) + 0x00) |= 0x4000;
                marioChgPose(lbl_8033e674 + 0x60);
            }
            break;
        case 3:
            *(s32 *)(npc + 0x518) = 1;
            func_801cc150(npc, part, part + 0x08, 1, *(s32 *)(part + 0x378), 0);
            break;
        default:
            func_801cc150(npc, part, part + 0x08, 1, *(s32 *)(part + 0x378), 0);
            break;
    }
}

} // extern "C"
