#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

extern u8 *lbl_805aea10;
extern u8 *npcIdToPtr(s32);
extern f32 PSVECDistance(const Vec *, const Vec *);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSVECSubtract(const Vec *, const Vec *, Vec *);
extern void PSVECScale(const Vec *, Vec *, f32);
extern void PSVECAdd(const Vec *, const Vec *, Vec *);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void animPoseDrawMtx(s32, Mtx, s32, f32, f32);

void func_802297b0(void);

void func_802297b0(void) {
    for (s32 i = 0; i < 3; i++) {
        s32 id = 0x10000000 | (i + 10);
        u8 *npc = npcIdToPtr(id);
        u8 *g = lbl_805aea10;
        u16 flags = *(u16 *)(g + 0);
        u8 *entry = g + i * 0x120 + 0x2e4;

        if (!(flags & 0x10) || npc == 0 || *(s32 *)(npc + 0x510) != 2 || (flags & (1 << (i + 1)))) {
            continue;
        }

        Vec *pts = (Vec *)(entry + 0x10);
        Mtx rotMtx, transMtx;
        for (s32 j = 0; j < *(s32 *)(entry + 0xc); j++) {
            f32 dist = PSVECDistance(&pts[j + 1], &pts[j]);
            f32 ang = (pts[j + 1].x == pts[j].x) ? 0.0f : 90.0f;
            PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * ang);
            for (f32 d = 0.0f; d < dist; d += 20.0f) {
                Vec v;
                PSVECSubtract(&pts[j + 1], &pts[j], &v);
                PSVECScale(&v, &v, d / dist);
                PSVECAdd(&pts[j], &v, &v);
                PSMTXTrans(transMtx, v.x, v.y, v.z);
                PSMTXConcat(transMtx, rotMtx, transMtx);
                animPoseDrawMtx(*(s32 *)(lbl_805aea10 + 8), transMtx, 2, 0.0f, 2.0f);
            }
        }

        Vec cur;
        s32 idx = *(s32 *)(entry + 0xc);
        cur.x = pts[idx].x + *(f32 *)(entry + 8) * (pts[idx + 1].x - pts[idx].x);
        idx = *(s32 *)(entry + 0xc);
        cur.y = pts[idx].y + *(f32 *)(entry + 8) * (pts[idx + 1].y - pts[idx].y);
        idx = *(s32 *)(entry + 0xc);
        cur.z = pts[idx].z + *(f32 *)(entry + 8) * (pts[idx + 1].z - pts[idx].z);

        u8 *npc2 = npcIdToPtr(id);
        *(f32 *)(npc2 + 0x2a0) = cur.x;
        *(f32 *)(npc2 + 0x2a4) = cur.y;
        *(f32 *)(npc2 + 0x2a8) = cur.z;

        f32 dist = PSVECDistance(&pts[*(s32 *)(entry + 0xc)], &cur);
        f32 ang = (cur.x == pts[*(s32 *)(entry + 0xc)].x) ? 0.0f : 90.0f;
        PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * ang);
        for (f32 d = 0.0f; d < dist; d += 20.0f) {
            Vec v;
            PSVECSubtract(&cur, &pts[*(s32 *)(entry + 0xc)], &v);
            PSVECScale(&v, &v, d / dist);
            PSVECAdd(&pts[*(s32 *)(entry + 0xc)], &v, &v);
            PSMTXTrans(transMtx, v.x, v.y, v.z);
            PSMTXConcat(transMtx, rotMtx, transMtx);
            animPoseDrawMtx(*(s32 *)(lbl_805aea10 + 8), transMtx, 2, 0.0f, 2.0f);
        }
    }
}

}
