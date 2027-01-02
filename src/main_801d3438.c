#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *npcGetPartById(u8 *, s32);
extern f32 PSVECDistance(const Vec *, const Vec *);

void func_801d3438(u8 *part);

void func_801d3438(u8 *part) {
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *p9 = npcGetPartById(npc, 9);
    if (p1 == NULL || p9 == NULL) {
        return;
    }

    if (*(s32 *)(npc + 0x52c) == 0) {
        for (s32 i = 2; i < 8; i++) {
            p1 = npcGetPartById(npc, i);
            *(f32 *)(p1 + 8) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(p1 + 0xc) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(p1 + 0x10) = *(f32 *)(npc + 0x2a8);
        }
        *(s32 *)(npc + 0x52c) = 1;
    }

    f32 seg = PSVECDistance((const Vec *)(p1 + 8), (const Vec *)(p9 + 8)) / 7.0f;
    if (seg < 15.0f) {
        seg = 15.0f;
    }
    f32 sag = 0.0f;
    if (*(s32 *)(npc + 0x518) == 0) {
        sag = 300.0f / (seg * seg);
    }

    u8 *pA = npcGetPartById(npc, 1);
    u8 *pB = npcGetPartById(npc, 2);
    *(f32 *)(pB + 8) = *(f32 *)(pA + 8);
    *(f32 *)(pB + 0xc) = *(f32 *)(pA + 0xc);
    *(f32 *)(pB + 0x10) = *(f32 *)(pA + 0x10);
    *(f32 *)(pB + 0xc) += 10.0f;

    for (s32 i = 2; i < 8; i++) {
        u8 *cur = npcGetPartById(npc, i);
        u8 *nxt = npcGetPartById(npc, i + 1);
        Vec v1, v2;
        v1.x = *(f32 *)(cur + 8);
        v1.y = *(f32 *)(cur + 0xc);
        v1.z = *(f32 *)(cur + 0x10);
        v2.x = *(f32 *)(nxt + 8);
        v2.y = *(f32 *)(nxt + 0xc);
        v2.z = *(f32 *)(nxt + 0x10);
        v2.y -= sag;
        f32 dist = PSVECDistance(&v1, &v2);
        f32 t;
        if (dist > 0.0f) {
            t = 1.0f - seg / dist;
        } else {
            t = 1.0f;
        }
        v2.x = v2.x + t * (v1.x - v2.x);
        v2.y = v2.y + t * (v1.y - v2.y);
        v2.z = v2.z + t * (v1.z - v2.z);
        if (v2.y < *(f32 *)(npc + 0x2e4)) {
            v2.y = *(f32 *)(npc + 0x2e4);
        }
        *(f32 *)(nxt + 8) = v2.x;
        *(f32 *)(nxt + 0xc) = v2.y;
        *(f32 *)(nxt + 0x10) = v2.z;
    }

    for (s32 i = 9; i > 3; i--) {
        u8 *cur = npcGetPartById(npc, i);
        u8 *prv = npcGetPartById(npc, i - 1);
        Vec v1, v2;
        v1.x = *(f32 *)(cur + 8);
        v1.y = *(f32 *)(cur + 0xc);
        v1.z = *(f32 *)(cur + 0x10);
        v2.x = *(f32 *)(prv + 8);
        v2.y = *(f32 *)(prv + 0xc);
        v2.z = *(f32 *)(prv + 0x10);
        v2.y -= sag;
        f32 dist = PSVECDistance(&v1, &v2);
        f32 t;
        if (dist > 0.0f) {
            t = 1.0f - seg / dist;
        } else {
            t = 1.0f;
        }
        v2.x = v2.x + t * (v1.x - v2.x);
        v2.y = v2.y + t * (v1.y - v2.y);
        v2.z = v2.z + t * (v1.z - v2.z);
        if (v2.y < *(f32 *)(npc + 0x2e4)) {
            v2.y = *(f32 *)(npc + 0x2e4);
        }
        *(f32 *)(prv + 8) = v2.x;
        *(f32 *)(prv + 0xc) = v2.y;
        *(f32 *)(prv + 0x10) = v2.z;
    }
}

}
