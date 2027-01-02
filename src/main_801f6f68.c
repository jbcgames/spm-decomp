#include <common.h>

extern "C" {

typedef struct DispWork801f6f68 {
    s32 groupIdx;
    u8 *npc;
} DispWork801f6f68;

extern char lbl_8033f0c4[];
extern void func_801f6e24(void);
extern void *__memAlloc(s32 heap, s32 size);
extern s32 animPoseGetGroupIdx(s32 poseId, const char *name);
extern void animPoseSetDispCallback(s32 poseId, void (*cb)(void), void *param);

s32 func_801f6f68(u8 *evt, s32 isFirstCall);

s32 func_801f6f68(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    DispWork801f6f68 *wp = (DispWork801f6f68 *)__memAlloc(1, sizeof(DispWork801f6f68));

    (void)isFirstCall;
    wp->groupIdx = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8033f0c4);
    wp->npc = npc;
    animPoseSetDispCallback(*(s32 *)(npc + 0x44), func_801f6e24, wp);
    return 2;
}

} // extern "C"
