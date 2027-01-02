#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 animPoseEntry(const char *name, s32 a1);
extern void animPoseSetAnim(s32 id, const char *name, s32 flag);
extern void animPoseMain(s32 id);
extern f32 dispCalcZ(Vec *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 z, void *cb, void *param);
extern void func_8022cdf8(s32 camId, void *param);
extern char lbl_803431c0[];

s32 func_8022ccb4(u8 *evt, s32 isFirst);

s32 func_8022ccb4(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirst) {
        *(s32 *)(npc + 0x528) = 0;
        *(f32 *)(npc + 0x52c) = 0.0f;
        switch (*(s32 *)(npc + 0x510)) {
            case 2:
                *(s32 *)(npc + 0x520) = animPoseEntry(lbl_803431c0 + 0x90, 0);
                break;
            case 3:
                *(s32 *)(npc + 0x520) = animPoseEntry(lbl_803431c0 + 0x9b, 0);
                break;
            case 4:
                *(s32 *)(npc + 0x520) = animPoseEntry(lbl_803431c0 + 0xa6, 0);
                break;
        }
        animPoseSetAnim(*(s32 *)(npc + 0x520), lbl_803431c0 + 0x7e, 1);
    }
    if (*(f32 *)(npc + 0x444) > 0.0f) {
        animPoseMain(*(s32 *)(npc + 0x520));
    }
    if (*(s32 *)(npc + 0x528) == 0) {
        *(f32 *)(npc + 0x52c) += *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x52c) >= 1.0f) {
            *(f32 *)(npc + 0x52c) = 1.0f;
            *(s32 *)(npc + 0x528) = 1;
        }
    }
    dispEntry(5, 4, dispCalcZ((Vec *)(npc + 0x2a0)), (void *)func_8022cdf8, npc);
    return 0;
}

} // extern "C"
