#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void animPoseWorldPositionEvalOn(s32 id);
extern s32 animPoseGetGroupIdx(s32 id, const char *name);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern char lbl_80341c84[];

s32 func_80214f78(u8 *evt, s32 isFirst);

s32 func_80214f78(u8 *evt, s32 isFirst) {
    u8 *npc = evtNpcNameToPtr(evt, lbl_80341c84);
    if (isFirst) {
        animPoseWorldPositionEvalOn(*(s32 *)(npc + 0x44));
        *(s32 *)(evt + 0x74) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x42);
    }
    if (*(s32 *)(npc + 0x44) != -1) {
        u8 *pose = animPoseGetAnimPosePtr(*(s32 *)(npc + 0x44));
        if (pose != 0) {
            Vec *arr = **(Vec ***)(pose + 0x174);
            u8 *part = npcGetPartById(npc, 1);
            if (part != 0) {
                PSVECSubtract(&arr[*(s32 *)(evt + 0x74)], (Vec *)(npc + 0x2a0), (Vec *)(part + 0x20));
                *(f32 *)(part + 0x20) *= (f32)*(s32 *)(*(u8 **)(part + 0x388) + 0x508);
                *(f32 *)(part + 0x28) *= 0.5f;
                *(f32 *)(part + 0x28) -= 12.0f * (f32)*(s32 *)(*(u8 **)(part + 0x388) + 0x508);
            }
        }
    }
    return 0;
}

} // extern "C"
