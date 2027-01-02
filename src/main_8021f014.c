#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

typedef struct HitQuery {
    u32 unk0[3];
    Vec pos;
    Vec dir;
    Vec hitPos;
    Vec hitNorm;
    f32 dist;
    void *user;
} HitQuery;

extern s32 irand(s32);
extern void *hitCheckVecFilter(HitQuery *, void *);
extern s32 func_801bcc8c(void *, void *);

s32 func_8021f014(u8 *evt);

s32 func_8021f014(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    f32 d1 = (f32)(irand(0x46) + 0x50);
    f32 d2 = (f32)irand(0x3c);
    HitQuery hit;
    s32 tries = 0;

    if (S32(npc, 0x2ec) == 0) {
        if (irand(1) != 0) {
            hit.dir.x = 1.0f;
            hit.dir.y = 0.0f;
            hit.dir.z = 0.0f;
        } else {
            hit.dir.x = -1.0f;
            hit.dir.y = 0.0f;
            hit.dir.z = 0.0f;
        }
    } else {
        if (irand(1) != 0) {
            hit.dir.x = 0.0f;
            hit.dir.y = 0.0f;
            hit.dir.z = 1.0f;
        } else {
            hit.dir.x = 0.0f;
            hit.dir.y = 0.0f;
            hit.dir.z = -1.0f;
        }
    }

    while (1) {
        hit.pos.x = F32(npc, 0x2a0) + 10.0f * hit.dir.x;
        hit.pos.y = F32(npc, 0x2a4);
        hit.pos.z = F32(npc, 0x2a8) + 10.0f * hit.dir.z;
        hit.dist = d1;
        hit.user = npc;
        if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
            if (tries == 0) {
                tries++;
                hit.dir.x *= -1.0f;
                hit.dir.z *= -1.0f;
                continue;
            }
            F32(npc, 0x2a0) = hit.hitPos.x;
            F32(npc, 0x2a4) = hit.hitPos.y;
            F32(npc, 0x2a8) = hit.hitPos.z;
            return 2;
        }

        hit.pos.x = F32(npc, 0x2a0) + 10.0f * hit.dir.x;
        hit.pos.y = F32(npc, 0x2a4) + 10.0f;
        hit.pos.z = F32(npc, 0x2a8) + 10.0f * hit.dir.z;
        hit.dist = d1;
        hit.user = npc;
        if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
            if (tries == 0) {
                tries++;
                hit.dir.x *= -1.0f;
                hit.dir.z *= -1.0f;
                continue;
            }
            F32(npc, 0x2a0) = hit.hitPos.x;
            F32(npc, 0x2a4) = hit.hitPos.y;
            F32(npc, 0x2a8) = hit.hitPos.z;
            return 2;
        }
        break;
    }

    F32(npc, 0x2a0) += hit.dir.x * hit.dist;
    F32(npc, 0x2a8) += hit.dir.z * hit.dist;

    hit.pos.x = F32(npc, 0x2a0);
    hit.pos.y = F32(npc, 0x2a4);
    hit.pos.z = F32(npc, 0x2a8);
    if (S32(npc, 0x2ec) == 0) {
        hit.pos.x += 5.0f;
    } else {
        hit.pos.z += 5.0f;
    }
    hit.dir.x = 0.0f;
    hit.dir.y = 1.0f;
    hit.dir.z = 0.0f;
    hit.pos.y += 35.0f * hit.dir.y;
    hit.dist = d2;
    hit.user = npc;
    if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
        F32(npc, 0x2a0) = hit.hitPos.x;
        F32(npc, 0x2a4) = hit.hitPos.y;
        F32(npc, 0x2a8) = hit.hitPos.z;
        return 2;
    }

    hit.pos.x = F32(npc, 0x2a0);
    hit.pos.y = F32(npc, 0x2a4);
    hit.pos.z = F32(npc, 0x2a8);
    if (S32(npc, 0x2ec) == 0) {
        hit.pos.x -= 5.0f;
    } else {
        hit.pos.z -= 5.0f;
    }
    hit.dir.x = 0.0f;
    hit.dir.y = 1.0f;
    hit.dir.z = 0.0f;
    hit.pos.y += 35.0f * hit.dir.y;
    hit.dist = d2;
    hit.user = npc;
    if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
        F32(npc, 0x2a0) = hit.hitPos.x;
        F32(npc, 0x2a4) = hit.hitPos.y;
        F32(npc, 0x2a8) = hit.hitPos.z;
        return 2;
    }

    F32(npc, 0x2a4) += hit.dir.y * hit.dist;
    return 2;
}
