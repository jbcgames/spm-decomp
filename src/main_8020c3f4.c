#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *lbl_805aea00;
extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *, s32);
extern u8 *animPoseGetAnimPosePtr(s32);
extern s32 func_80176a10(void);
extern void PSVECSubtract(const Vec *, const Vec *, Vec *);
extern void PSVECNormalize(const Vec *, Vec *);
extern void PSVECScale(const Vec *, Vec *, f32);
extern void func_800a6aa4(void *, f32, f32, f32);
extern void func_800a6ab8(void *, f32, f32, f32);

void func_8020c3f4(u8 *npc, void *arg1, Vec *out, s32 side, f32 t);

void func_8020c3f4(u8 *npc, void *arg1, Vec *out, s32 side, f32 t) {
    u8 *mario = marioGetPtr();
    u8 *part1 = npcGetPartById(npc, 1);
    u8 *part2;
    f32 *px, *py, *pz, *pspd, *pprev;
    s32 *pinit;

    if (side == 0) {
        px = (f32 *)(part1 + 0x2ac);
        py = (f32 *)(part1 + 0x2b0);
        pz = (f32 *)(part1 + 0x2b4);
        pspd = (f32 *)(part1 + 0x2b8);
        pprev = (f32 *)(part1 + 0x2bc);
        pinit = (s32 *)(part1 + 0x2a8);
        part2 = npcGetPartById(npc, 6);
    } else {
        px = (f32 *)(part1 + 0x2c4);
        py = (f32 *)(part1 + 0x2c8);
        pz = (f32 *)(part1 + 0x2cc);
        pspd = (f32 *)(part1 + 0x2d0);
        pprev = (f32 *)(part1 + 0x2d4);
        pinit = (s32 *)(part1 + 0x2c0);
        part2 = npcGetPartById(npc, 7);
    }

    u8 *pose = animPoseGetAnimPosePtr(*(s32 *)(part1 + 0x54));
    Vec *verts = *(Vec **)(*(u8 **)(pose + 0x174));
    if (side == 0) {
        s32 idx = *(s32 *)(lbl_805aea00 + 0x18);
        out[0] = verts[idx];
    } else {
        s32 idx = *(s32 *)(lbl_805aea00 + 0x1c);
        out[0] = verts[idx];
    }

    if (*pinit != 0) {
        *pinit = 0;
        *px = out[0].x;
        *py = 0.0f;
        *pz = out[0].z;
        *pspd = 120.0f;
        *pprev = t;
    }

    Vec mpos;
    mpos.x = *(f32 *)(mario + 0x5c);
    mpos.y = *(f32 *)(mario + 0x60);
    mpos.z = *(f32 *)(mario + 0x64);

    Vec tpos;
    tpos.x = *px;
    tpos.y = *py;
    tpos.z = *pz;

    if (*pprev != t) {
        Vec dir;
        *pprev = t;
        mpos.y = *py;
        if (func_80176a10() == 0) {
            PSVECSubtract(&mpos, &tpos, &dir);
        } else {
            dir.x = *(f32 *)(part2 + 0x2a8);
            dir.y = *(f32 *)(part2 + 0x2ac);
            dir.z = *(f32 *)(part2 + 0x2b0);
        }
        if (dir.x != 0.0f || dir.z != 0.0f) {
            PSVECNormalize(&dir, &dir);
            *(f32 *)(part2 + 0x2a8) = dir.x;
            *(f32 *)(part2 + 0x2ac) = dir.y;
            *(f32 *)(part2 + 0x2b0) = dir.z;
            PSVECScale(&dir, &dir, *pspd * *(f32 *)(npc + 0x444));
            tpos.x += dir.x;
            *px = tpos.x;
            tpos.y += dir.y;
            *py = tpos.y;
            tpos.z += dir.z;
            *pz = tpos.z;
            if (*(s32 *)(npc + 0x508) >= 0) {
                if (tpos.x < out[0].x) {
                    tpos.x = out[0].x;
                    *px = tpos.x;
                }
            } else {
                if (tpos.x > out[0].x) {
                    tpos.x = out[0].x;
                    *px = tpos.x;
                }
            }
        }
    }

    out[1].x = tpos.x;
    out[1].y = tpos.y;
    out[1].z = tpos.z;
    out[2].x = tpos.x;
    out[2].y = tpos.y;
    out[2].z = tpos.z;
    out[2].z = tpos.z + 1.0f;
    out[3].x = tpos.x;
    out[3].y = tpos.y;
    out[3].z = tpos.z + -1.0f;

    func_800a6aa4(arg1, out[0].x, out[0].y, out[0].z);
    func_800a6ab8(arg1, out[1].x, out[1].y, out[1].z);
}

}
