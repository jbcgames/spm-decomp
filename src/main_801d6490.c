#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *npcGetPartById(u8 *, s32);
extern f32 PSVECDistance(const Vec *, const Vec *);
extern s32 camCheck3d(s32);

void func_801d6490(u8 *part);

void func_801d6490(u8 *part) {
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *p15 = npcGetPartById(npc, 15);
    if (p1 == NULL || p15 == NULL) {
        return;
    }

    f32 seg = PSVECDistance((const Vec *)(p1 + 8), (const Vec *)(p15 + 8)) / 12.0f;
    if (seg < 8.0f) {
        seg = 8.0f;
    }
    f32 sag = 300.0f / (seg * seg);

    u8 *pA = npcGetPartById(npc, 1);
    u8 *pB = npcGetPartById(npc, 3);
    *(f32 *)(pB + 8) = *(f32 *)(pA + 8);
    *(f32 *)(pB + 0xc) = *(f32 *)(pA + 0xc);
    *(f32 *)(pB + 0x10) = *(f32 *)(pA + 0x10);
    if (*(s32 *)(npc + 0x510) == 0) {
        *(f32 *)(pB + 8) -= 25.0f;
        *(f32 *)(pB + 0xc) += 10.0f;
    } else {
        *(f32 *)(pB + 8) += 25.0f;
        *(f32 *)(pB + 0xc) += 10.0f;
    }

    for (s32 i = 3; i < 14; i++) {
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
        f32 t = 1.0f - seg / PSVECDistance(&v1, &v2);
        v2.x = v2.x + t * (v1.x - v2.x);
        v2.y = v2.y + t * (v1.y - v2.y);
        v2.z = v2.z + t * (v1.z - v2.z);
        if (v2.y < 0.0f) {
            v2.y = 0.0f;
        }
        *(f32 *)(nxt + 8) = v2.x;
        *(f32 *)(nxt + 0xc) = v2.y;
        *(f32 *)(nxt + 0x10) = v2.z;
    }

    for (s32 i = 15; i > 4; i--) {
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
        f32 t = 1.0f - seg / PSVECDistance(&v1, &v2);
        v2.x = v2.x + t * (v1.x - v2.x);
        v2.y = v2.y + t * (v1.y - v2.y);
        v2.z = v2.z + t * (v1.z - v2.z);
        if (v2.y < 0.0f) {
            v2.y = 0.0f;
        }
        *(f32 *)(prv + 8) = v2.x;
        *(f32 *)(prv + 0xc) = v2.y;
        *(f32 *)(prv + 0x10) = v2.z;
    }

    if (!camCheck3d(5)) {
        for (s32 i = 3; i < 14; i++) {
            u8 *cur = npcGetPartById(npc, i);
            *(f32 *)(cur + 0x10) = -145.0f;
        }
    }
}

}
