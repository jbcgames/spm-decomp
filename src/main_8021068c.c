#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern void func_800a6aa4(u8 *eff, f32 x, f32 y, f32 z);
extern void func_800a6ab8(u8 *eff, f32 x, f32 y, f32 z);
extern u8 *lbl_805aea00;

void func_8021068c(u8 *npc, u8 *eff, Vec *vecs, s32 which);

void func_8021068c(u8 *npc, u8 *eff, Vec *vecs, s32 which) {
    marioGetPtr();
    u8 *p1 = npcGetPartById(npc, 1);
    if (which == 0) {
        npcGetPartById(npc, 6);
    } else {
        npcGetPartById(npc, 7);
    }
    u8 *pose = animPoseGetAnimPosePtr(*(s32 *)(p1 + 0x54));
    Vec *arr = **(Vec ***)(pose + 0x174);
    if (which == 0) {
        vecs[0] = arr[*(s32 *)(lbl_805aea00 + 0x18)];
    } else {
        vecs[0] = arr[*(s32 *)(lbl_805aea00 + 0x1c)];
    }
    Vec tmp = vecs[0];
    tmp.x -= 1000.0f;
    vecs[1] = tmp;
    vecs[2] = tmp;
    vecs[3] = tmp;
    vecs[2].z += 1.0f;
    vecs[3].z += -1.0f;
    func_800a6aa4(eff, vecs[0].x, vecs[0].y, vecs[0].z);
    func_800a6ab8(eff, vecs[1].x, vecs[1].y, vecs[1].z);
}

} // extern "C"
