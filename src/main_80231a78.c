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

extern u8 *marioGetPtr(void);
extern void *hitCheckVecFilter(HitQuery *, void *);
extern s32 func_801bcc8c(void *, void *);
extern s32 animGroupBaseAsync(const char *, s32, s32);
extern u8 *npcGetPartById(u8 *, s32);
extern void func_801b4fcc(u8 *, Vec *);
extern u8 *npcGetWorkPtr(void);
extern s32 camCheck3d(s32);
extern s32 irand(s32);
extern f64 fabs(f64);

s32 func_80231a78(u8 *evt);

s32 func_80231a78(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();

    if (S32(npc, 0x524) == 0) {
        s32 dir = (F32(npc, 0x2a0) < F32(mario, 0x5c)) ? 1 : -1;
        if (S32(npc, 0x508) != dir) {
            S32(npc, 0x524) = 5;
            return 2;
        }
    }

    if (S32(npc, 0x520) == 0) {
        HitQuery hit;
        hit.pos.x = F32(npc, 0x2a0);
        hit.pos.y = F32(npc, 0x2a4) + 5.0f;
        hit.pos.z = F32(npc, 0x2a8);
        hit.dist = 120.0f;
        if (U16(mario, 0x2c) == 0x21) {
            if (S32(npc, 0x53c) < 0xfa0) {
                S32(npc, 0x53c) = 0xfa0;
            }
        } else if (S32(npc, 0x53c) > 0) {
            S32(npc, 0x53c) -= (s32)(1000.0f * F32(npc, 0x444));
            if (S32(npc, 0x53c) <= 0) {
                S32(npc, 0x53c) = 0;
            }
        } else {
            if (S32(npc, 0x508) == -1) {
                hit.dir.x = 1.0f;
                hit.dir.y = 0.0f;
                hit.dir.z = 0.0f;
            } else {
                hit.dir.x = -1.0f;
                hit.dir.y = 0.0f;
                hit.dir.z = 0.0f;
            }
            hit.user = npc;
            if (hitCheckVecFilter(&hit, (void *)func_801bcc8c) != NULL &&
                U16(mario, 0x2c) != 0x21 &&
                animGroupBaseAsync("e_shinigami_ice", 0, 0) != 0) {
                S32(npc, 0x520) = 2;
                return 2;
            }
        }
    }

    if (S32(npc, 0x51c) == 0 && animGroupBaseAsync("MOBJ_turara", 0, 0) != 0) {
        Vec partPos;
        u8 *work;
        u8 *other;
        s32 i;
        s32 cnt = 0;
        s32 cnt2 = 0;

        func_801b4fcc(npcGetPartById(npc, 2), &partPos);
        work = npcGetWorkPtr();
        other = PTR(work, 8);
        for (i = 0; i < S32(work, 4); i++, other += 0x748) {
            if ((U32(other, 8) & 1) && S32(other, 0x49c) == 0x149 && S32(other, 0x518) == 0) {
                if (fabs((f64)(F32(mario, 0x5c) - F32(other, 0x2a0))) <= 80.0) {
                    if (!camCheck3d(5) || fabs((f64)(F32(mario, 0x64) - F32(other, 0x2a8))) <= 60.0) {
                        if (F32(npcGetPartById(other, 1), 0xf8) >= 1.0f &&
                            fabs((f64)(F32(other, 0x2a0) - partPos.x)) >= 80.0) {
                            cnt++;
                        }
                    }
                }
            }
        }
        if (cnt >= 3) {
            S32(npc, 0x51c) = 4;
            return 2;
        }

        work = npcGetWorkPtr();
        other = PTR(work, 8);
        for (i = 0; i < S32(work, 4); i++, other += 0x748) {
            if ((U32(other, 8) & 1) && S32(other, 0x49c) == 0x149) {
                cnt2++;
            }
        }
        if (cnt2 < 6) {
            S32(npc, 0x51c) = 3;
            return 2;
        }
    }

    if (S32(npc, 0x51c) == 0 && animGroupBaseAsync("e_shinigami_ice", 0, 0) != 0) {
        if (U16(mario, 0x2c) == 0x21) {
            if (S32(npc, 0x53c) < 0xfa0) {
                S32(npc, 0x53c) = 0xfa0;
            }
        } else if (S32(npc, 0x53c) > 0) {
            S32(npc, 0x53c) -= (s32)(1000.0f * F32(npc, 0x444));
            if (S32(npc, 0x53c) <= 0) {
                S32(npc, 0x53c) = 0;
            }
        } else {
            S32(npc, 0x53c) = irand(0x1388) + 0x7d0;
            if (irand(0x63) < 0x28 && fabs((f64)(F32(npc, 0x2a0) - F32(mario, 0x5c))) < 250.0) {
                S32(npc, 0x51c) = 6;
            } else if (S32(npc, 0x540) <= 0) {
                S32(npc, 0x540) = irand(4) + 2;
                S32(npc, 0x51c) = 2;
            } else {
                S32(npc, 0x540)--;
                S32(npc, 0x51c) = 1;
            }
            return 2;
        }
    }

    return 2;
}
