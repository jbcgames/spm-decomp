#include <common.h>

extern "C" {

extern char lbl_80341c84[];
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseGetGroupIdx(s32 id, const char *name);
extern void __assert2(const char *file, s32 line, const char *func, const char *msg, ...);
extern void spsndSetSfxPlayerPos(u32 id, void *pos);
extern void spsndSFX_pit(u32 id, s16 pitch);

s32 func_802147ac(u8 *evt, s32 isFirstCall);

s32 func_802147ac(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 poseId = *(s32 *)(npc + 0x44);
    u8 *part = npcGetPartById(npc, 1);
    u8 *pose = animPoseGetAnimPosePtr(poseId);
    u8 *grpPos = *(u8 **)(*(u8 **)(pose + 0x174));
    s32 idx = animPoseGetGroupIdx(poseId, lbl_80341c84 + 0x42);
    (void)isFirstCall;
    if (idx == -1) {
        __assert2(lbl_80341c84 + 0x4c, 0x226, lbl_80341c84 + 0x59, lbl_80341c84 + 0x63);
    }
    if (*(u32 *)(part + 0x2b0) != 0xFFFFFFFFU) {
        spsndSetSfxPlayerPos(*(u32 *)(part + 0x2b0), grpPos + idx * 0xc);
        spsndSFX_pit(*(u32 *)(part + 0x2b0), (s16)(16384.0f * (*(f32 *)(grpPos + idx * 0xc + 4) / 200.0f) - 8192.0f));
    }
    return 2;
}

} // extern "C"
