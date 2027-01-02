#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *marioGetPtr(void);
extern void func_801f4a44(u8 *ctx);
extern s32 func_80126618(void);
extern void animPoseSetDispCallBack2(s32 poseId, void *cb, void *param);
extern void func_8012cc98(void);
extern u8 *npcNameToPtr_NoAssert(const char *name);

static const char *s_pad = "01234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901";

s32 func_801f4b7c(u8 *evt, s32 isFirstCall);

s32 func_801f4b7c(u8 *evt, s32 isFirstCall)
{
    s32 flag = evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    u8 *mario = marioGetPtr();
    void *cb = flag != 0 ? (void *)func_801f4a44 : NULL;
    u8 *npc;

    (void)isFirstCall;
    (void)s_pad;
    animPoseSetDispCallBack2(*(s32 *)(mario + func_80126618() * 4 + 0x24c), cb, NULL);
    if (flag != 0)
    {
        *(u32 *)(mario + 8) |= 0x10000U;
    }
    else
    {
        *(u32 *)(mario + 8) &= ~0x10000U;
        func_8012cc98();
    }

    npc = npcNameToPtr_NoAssert("012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012\0npc00\0npc01\0npc02" + 0x5d);
    if (npc != NULL && *(s32 *)(npc + 0x44) != -1)
    {
        animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), cb, NULL);
    }

    npc = npcNameToPtr_NoAssert("012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012\0npc00\0npc01\0npc02" + 0x63);
    if (npc != NULL && *(s32 *)(npc + 0x44) != -1)
    {
        animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), cb, NULL);
    }

    npc = npcNameToPtr_NoAssert("012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012\0npc00\0npc01\0npc02" + 0x69);
    if (npc != NULL && *(s32 *)(npc + 0x44) != -1)
    {
        animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), cb, NULL);
    }

    return 2;
}

} // extern "C"
