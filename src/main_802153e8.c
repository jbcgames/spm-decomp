#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern u64 animTimeGetTime(s32 id);
extern void sincosf(f32 x, f32 *s, f32 *c);
extern f32 lbl_804ac800[];

void func_802153e8(u8 *npc, s32 unused, u8 *arg2);

void func_802153e8(u8 *npc, s32 unused, u8 *arg2) {
    (void)unused;
    u8 *part = npcGetPartById(npc, 2);
    if (*(s32 *)(arg2 + 0xc8) != 0x1d) {
        *(u32 *)(part + 0x2c) |= 1;
        return;
    }
    u8 *pose = animPoseGetAnimPosePtr(*(s32 *)(arg2 + 0));
    u64 diff = animTimeGetTime(*(s32 *)(pose + 0xc)) - *(u64 *)(pose + 0x18);
    s32 idx = (s32)((f32)diff * 0.001f * 60.0f) + 1;
    if (idx < 0) {
        idx = 0;
    }
    if (idx > 9) {
        idx = 9;
    }
    f32 s, c;
    sincosf(lbl_804ac800[idx], &s, &c);
    *(f32 *)(part + 0x20) = 2.0f;
    *(f32 *)(part + 0x24) = 23.0f;
    *(f32 *)(part + 0x28) = 0.0f;
    *(f32 *)(part + 0x20) += 29.0f * s;
    *(f32 *)(part + 0x24) += -29.0f * c;
    *(u32 *)(part + 0x2c) &= ~1;
}

} // extern "C"
