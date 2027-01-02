#include <common.h>

extern "C" {

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef f32 Mtx34[3][4];
typedef f32 Mtx44[4][4];

typedef struct MarioWorkMin {
    /* 0x00 */ u8 unk_00[0x5C];
    /* 0x5C */ Vec3 pos;
    /* 0x68 */ u8 unk_68[0x3C];
    /* 0xA4 */ Vec3 unk_a4;
    /* 0xB0 */ Vec3 unk_b0;
} MarioWorkMin;

typedef struct NpcEntryMin {
    /* 0x000 */ u8 unk_000[0x2A0];
    /* 0x2A0 */ Vec3 pos;
    /* 0x2AC */ u8 unk_2ac[0x198];
    /* 0x444 */ f32 unk_444;
    /* 0x448 */ u8 unk_448[0xD8];
    /* 0x520 */ f32 unk_520;
    /* 0x524 */ f32 unk_524;
    /* 0x528 */ s32 unk_528;
    /* 0x52C */ u8 unk_52c[0x124];
    /* 0x650 */ f32 unk_650;
} NpcEntryMin;

typedef struct EvtEntryMin {
    /* 0x000 */ u8 unk_000[0xD];
    /* 0x00D */ u8 unk_0d;
    /* 0x00E */ u8 unk_0e[0x6];
    /* 0x014 */ s32 * pCurData;
    /* 0x018 */ u8 unk_018[0x150];
    /* 0x168 */ NpcEntryMin * ownerNpc;
} EvtEntryMin;

typedef struct HitCheckMin {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ Vec3 startPos;
    /* 0x18 */ Vec3 dir;
    /* 0x24 */ Vec3 hitPos;
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ f32 dist;
    /* 0x40 */ u8 unk_40[0x4];
} HitCheckMin;

typedef struct CamEntryMin {
    /* 0x000 */ u8 unk_000[0x8];
    /* 0x008 */ u16 cameraMode;
    /* 0x00A */ u8 unk_00a[0x1E];
    /* 0x028 */ f32 vpW;
    /* 0x02C */ f32 vpH;
    /* 0x030 */ u8 unk_030[0x24];
    /* 0x054 */ Mtx34 viewMtx;
    /* 0x084 */ u8 unk_084[0x10];
    /* 0x094 */ Mtx44 projMtx;
    /* 0x0D4 */ u8 unk_0d4[0x10];
    /* 0x0E4 */ s32 unk_e4;
    /* 0x0E8 */ u8 unk_0e8[0x74];
    /* 0x15C */ Vec3 pos;
    /* 0x168 */ Vec3 target;
    /* 0x174 */ u8 unk_174[0x98];
    /* 0x20C */ Vec3 zoomStartPos;
    /* 0x218 */ Vec3 zoomStartTarget;
    /* 0x224 */ u8 unk_224[0x1C];
    /* 0x240 */ s64 zoomStartTime;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24c;
    /* 0x250 */ s32 unk_250;
} CamEntryMin;

typedef struct SpmGlobalsMin {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ s64 unk_f8;
} SpmGlobalsMin;

extern SpmGlobalsMin * gp;
extern u8 lbl_80465820[];
extern u8 lbl_80465848[];

MarioWorkMin * marioGetPtr(void);
s32 marioCheck3d(void);
void PSVECNormalize(const Vec3 * src, Vec3 * dst);
f32 func_801318bc(void);
f32 func_801317a0(void);
s32 hitCheckVecFilter(HitCheckMin * hc, s32 arg1);
void evtEntry(void * script, s32 arg1, s32 arg2);
void spsndSFXOn_3D(const char * name, Vec3 * pos);
void evtSetValue(EvtEntryMin * entry, s32 var, s32 val);
CamEntryMin * camGetPtr(s32 id);
void PSMTXMultVec(Mtx34 m, const Vec3 * src, Vec3 * dst);
void PSMTX44MultVec(Mtx44 m, const Vec3 * src, Vec3 * dst);

#define SFX_POOL "012345678901234567890123456789\0SFX_BS_DDN_PC_BOUND2\0SFX_BS_DDN_PC_BOUND1"
#define SFX_BOUND2 (SFX_POOL + 0x1f)
#define SFX_BOUND1 (SFX_POOL + 0x34)

s32 func_801f1880(EvtEntryMin * entry, s32 isFirstCall);

s32 func_801f1880(EvtEntryMin * entry, s32 isFirstCall) {
    s32 * args = entry->pCurData;
    NpcEntryMin * npc = entry->ownerNpc;
    MarioWorkMin * mario = marioGetPtr();
    HitCheckMin hc;
    Vec3 move;
    Vec3 screenPos;

    if (isFirstCall != 0) {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        move = z;
        mario->unk_b0.y = 0.0f;
        mario->unk_b0.z = 0.0f;
        move.y = mario->pos.y - npc->pos.y;
        if (marioCheck3d()) { move.x = mario->pos.z - npc->pos.z; } else { move.x = mario->pos.x - npc->pos.x; }
        move.x = (f32)(2.5 * move.x);
        PSVECNormalize(&move, &move);
        npc->unk_520 = move.x;
        npc->unk_524 = move.y;
        npc->unk_528 = 0;
        entry->unk_0d = 10;
    }

    {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        move = z;
        move.y = npc->unk_524 * (800.0f * npc->unk_444 / npc->unk_650);
        if (!marioCheck3d()) {
            move.x = npc->unk_520 * (800.0f * npc->unk_444 / npc->unk_650);
        } else {
            move.z = npc->unk_520 * (800.0f * npc->unk_444 / npc->unk_650);
        }
    }

    mario->pos.x += move.x;
    mario->pos.y += move.y;
    mario->pos.z += move.z;
    {
        Vec3 v = { 0.0f, 20.0f, 0.0f };
        mario->unk_a4 = v;
    }
    mario->unk_b0.z += 1080.0f * npc->unk_444 / npc->unk_650;

    s32 hit1 = 0;
    {
        f32 h = 0.8f * func_801318bc();
        hc.dist = h + (f32)__fabs(move.y);
        hc.startPos = mario->pos;
        hc.startPos.y += h;
        {
            Vec3 d = { 0.0f, -1.0f, 0.0f };
            hc.dir = d;
        }
        PSVECNormalize(&hc.dir, &hc.dir);
        if (hitCheckVecFilter(&hc, 0) != 0) {
            hit1 = 1;
        } else {
            hc.startPos.x = 0.45f * func_801317a0() + mario->pos.x;
            if (hitCheckVecFilter(&hc, 0) != 0) {
                hit1 = 1;
            } else {
                hc.startPos.x = mario->pos.x - 0.45f * func_801317a0();
                if (hitCheckVecFilter(&hc, 0) != 0) {
                    hit1 = 1;
                }
            }
        }
        if (hit1 != 0) {
            s32 bounced = 0;
            mario->pos.y = hc.hitPos.y;
            npc->unk_528++;
            if (npc->unk_524 < 0.0f) {
                npc->unk_524 = -1.0f * npc->unk_524;
                bounced = 1;
            }
            if (npc->unk_528 >= 12) {
                Vec3 z1 = { 0.0f, 0.0f, 0.0f };
                mario->unk_a4 = z1;
                Vec3 z2 = { 0.0f, 0.0f, 0.0f };
                mario->unk_b0 = z2;
                if (bounced != 0) {
                    evtEntry(lbl_80465820, 0, 0x20);
                    spsndSFXOn_3D(SFX_BOUND2, &mario->pos);
                }
                evtSetValue(entry, args[0], (s32)move.x);
                evtSetValue(entry, args[1], (s32)move.z);
                return 2;
            }
            if (bounced != 0) {
                evtEntry(lbl_80465848, 0, 0x20);
                spsndSFXOn_3D(SFX_BOUND1, &mario->pos);
            }
        }
    }

    {
        CamEntryMin * cam = camGetPtr(5);
        PSMTXMultVec(cam->viewMtx, &mario->pos, &screenPos);
        PSMTX44MultVec(cam->projMtx, &screenPos, &screenPos);
        screenPos.x *= cam->vpW / 2.0f;
        screenPos.y *= cam->vpH / 2.0f;
        screenPos.x += 304.0f - cam->vpW / 2.0f;
        screenPos.y += 240.0f - cam->vpH / 2.0f;
    }

    if (screenPos.y < -240.0f && npc->unk_524 < 0.0f) {
        if (npc->unk_528 >= 11) {
            if ((s32)entry->unk_0d == 10) {
                CamEntryMin * cam = camGetPtr(5);
                cam->zoomStartPos = cam->pos;
                cam->zoomStartTarget = cam->target;
                cam->zoomStartTime = gp->unk_f8;
                cam->unk_248 = 500;
                cam->unk_24c = 11;
                cam->unk_e4 = 0;
                cam->cameraMode = 2;
                cam->unk_250 = 1;
                entry->unk_0d = 99;
                npc->unk_528++;
            }
        } else {
            npc->unk_524 = -1.0f * npc->unk_524;
            npc->unk_528++;
            evtEntry(lbl_80465848, 0, 0x20);
            spsndSFXOn_3D(SFX_BOUND1, &mario->pos);
        }
    }

    s32 hit2 = 0;
    if (npc->unk_524 > 0.0f) {
        if (screenPos.y > 240.0f) {
            hit2 = 1;
        } else {
            f32 h = 0.8f * func_801318bc();
            hc.dist = h + (f32)__fabs(move.y);
            hc.startPos = mario->pos;
            {
                Vec3 d = { 0.0f, 1.0f, 0.0f };
                hc.dir = d;
            }
            PSVECNormalize(&hc.dir, &hc.dir);
            if (hitCheckVecFilter(&hc, 0) != 0) {
                hit2 = 1;
            } else {
                hc.startPos.x = 0.45f * func_801317a0() + mario->pos.x;
                if (hitCheckVecFilter(&hc, 0) != 0) {
                    hit2 = 1;
                } else {
                    hc.startPos.x = mario->pos.x - 0.45f * func_801317a0();
                    if (hitCheckVecFilter(&hc, 0) != 0) {
                        hit2 = 1;
                    }
                }
            }
        }
    }
    if (hit2 != 0) {
        npc->unk_524 = -1.0f * npc->unk_524;
        npc->unk_528++;
        evtEntry(lbl_80465848, 0, 0x20);
        spsndSFXOn_3D(SFX_BOUND1, &mario->pos);
    }

    s32 hit3 = 0;
    if (npc->unk_520 < 0.0f) {
        if (screenPos.x < -294.0f) {
            hit3 = 1;
        } else {
            f32 w = 0.45f * func_801317a0();
            hc.dist = w + (f32)__fabs(move.x + move.z);
            hc.startPos = mario->pos;
            if (!marioCheck3d()) {
                Vec3 d = { -1.0f, 0.0f, 0.0f };
                hc.dir = d;
            } else {
                Vec3 d = { 0.0f, 0.0f, -1.0f };
                hc.dir = d;
            }
            PSVECNormalize(&hc.dir, &hc.dir);
            hc.startPos.y += 2.0f;
            if (hitCheckVecFilter(&hc, 0) != 0) {
                hit3 = 1;
            } else {
                hc.startPos.y = 0.45f * func_801318bc() + mario->pos.y;
                if (hitCheckVecFilter(&hc, 0) != 0) {
                    hit3 = 1;
                } else {
                    hc.startPos.y = 0.8f * func_801318bc() + mario->pos.y;
                    if (hitCheckVecFilter(&hc, 0) != 0) {
                        hit3 = 1;
                    }
                }
            }
        }
    }
    if (hit3 != 0) {
        npc->unk_520 = -1.0f * npc->unk_520;
        npc->unk_528++;
        evtEntry(lbl_80465848, 0, 0x20);
        spsndSFXOn_3D(SFX_BOUND1, &mario->pos);
    }

    s32 hit4 = 0;
    if (npc->unk_520 > 0.0f) {
        if (screenPos.x > 294.0f) {
            hit4 = 1;
        } else {
            f32 w = 0.45f * func_801317a0();
            hc.dist = w + (f32)__fabs(move.x + move.z);
            hc.startPos = mario->pos;
            if (!marioCheck3d()) {
                Vec3 d = { 1.0f, 0.0f, 0.0f };
                hc.dir = d;
            } else {
                Vec3 d = { 0.0f, 0.0f, 1.0f };
                hc.dir = d;
            }
            PSVECNormalize(&hc.dir, &hc.dir);
            hc.startPos.y += 2.0f;
            if (hitCheckVecFilter(&hc, 0) != 0) {
                hit4 = 1;
            } else {
                hc.startPos.y = 0.45f * func_801318bc() + mario->pos.y;
                if (hitCheckVecFilter(&hc, 0) != 0) {
                    hit4 = 1;
                } else {
                    hc.startPos.y = 0.8f * func_801318bc() + mario->pos.y;
                    if (hitCheckVecFilter(&hc, 0) != 0) {
                        hit4 = 1;
                    }
                }
            }
        }
    }
    if (hit4 != 0) {
        npc->unk_520 = -1.0f * npc->unk_520;
        npc->unk_528++;
        evtEntry(lbl_80465848, 0, 0x20);
        spsndSFXOn_3D(SFX_BOUND1, &mario->pos);
    }

    return 0;
}

}
