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

extern void *hitCheckVecFilter(HitQuery *, void *);
extern s32 func_801bcc8c(void *, void *);

s32 func_80217bb4(u8 *evt, s32 isFirst);

s32 func_80217bb4(u8 *evt, s32 isFirst) {
    u8 *npc = PTR(evt, 0x168);
    Vec base;
    HitQuery hit;

    base.x = F32(npc, 0x2a0);
    base.y = F32(npc, 0x2a4);
    base.z = F32(npc, 0x2a8);

    if (isFirst) {
        S32(evt, 0x74) = 0;
        S32(evt, 0x78) = 0;
        S32(evt, 0x7c) = 0;
    }

    S32(evt, 0x80) = 0;
    do {
        if (S32(evt, 0x7c) == 0) {
            hit.pos.x = base.x;
            hit.pos.y = base.y + 1.0f;
            hit.pos.z = base.z;
            if (S32(npc, 0x2ec) == 0) {
                hit.pos.x -= (f32)(S32(evt, 0x74) * 10);
            } else {
                hit.pos.z -= (f32)(S32(evt, 0x74) * 10);
            }
            hit.dir.x = 0.0f;
            hit.dir.y = -1.0f;
            hit.dir.z = 0.0f;
            hit.dist = 5.0f;
            hit.user = npc;
            if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) == NULL) {
                S32(evt, 0x7c) = 1;
            } else {
                S32(evt, 0x74)++;
                if (S32(evt, 0x74) >= 11) {
                    S32(evt, 0x7c) = 1;
                } else {
                    if (S32(npc, 0x2ec) == 0) {
                        hit.dir.x = -1.0f;
                        hit.dir.y = 0.0f;
                        hit.dir.z = 0.0f;
                    } else {
                        hit.dir.x = 0.0f;
                        hit.dir.y = 0.0f;
                        hit.dir.z = -1.0f;
                    }
                    hit.dist = 10.0f;
                    hit.user = npc;
                    if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
                        S32(evt, 0x7c) = 1;
                    }
                }
            }
        } else if (S32(evt, 0x7c) == 1) {
            hit.pos.x = base.x;
            hit.pos.y = base.y + 1.0f;
            hit.pos.z = base.z;
            if (S32(npc, 0x2ec) == 0) {
                hit.pos.x += (f32)(S32(evt, 0x78) * 10);
            } else {
                hit.pos.z += (f32)(S32(evt, 0x78) * 10);
            }
            hit.dir.x = 0.0f;
            hit.dir.y = -1.0f;
            hit.dir.z = 0.0f;
            hit.dist = 5.0f;
            hit.user = npc;
            if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) == NULL) {
                S32(evt, 0x7c) = 2;
            } else {
                S32(evt, 0x78)++;
                if (S32(evt, 0x78) >= 11) {
                    S32(evt, 0x7c) = 2;
                } else {
                    if (S32(npc, 0x2ec) == 0) {
                        hit.dir.x = 1.0f;
                        hit.dir.y = 0.0f;
                        hit.dir.z = 0.0f;
                    } else {
                        hit.dir.x = 0.0f;
                        hit.dir.y = 0.0f;
                        hit.dir.z = 1.0f;
                    }
                    hit.dist = 10.0f;
                    hit.user = npc;
                    if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL) {
                        S32(evt, 0x7c) = 1;
                    }
                }
            }
        }
        S32(evt, 0x80)++;
    } while (S32(evt, 0x80) < 5 && S32(evt, 0x7c) != 2);

    if (S32(evt, 0x7c) == 2) {
        S32(npc, 0x544) = ((S32(evt, 0x74) + S32(evt, 0x78) - 2) * 10 <= 80) ? 1 : 0;
        return 2;
    }

    return 0;
}
