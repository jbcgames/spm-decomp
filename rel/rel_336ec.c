#include <common.h>
#include <wii/mtx.h>
#define func_800583b4 func_800583b4_unused
#include <spm/camdrv.h>
#undef func_800583b4
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {
double sqrt(double);

typedef struct {
    u8 pad_00[0x4];
    u32 flags_04;
    u8 pad_08[0x24];
    u16 motionId;
    u8 pad_2e[0x2e];
    Vec3 pos;
    u8 pad_68[0x15c];
    s32 unk_1c4;
    u8 pad_1c8[0x1388];
    s32 unk_1550;
} MarioWork336ec;

typedef struct {
    u8 pad_00[0x34];
    Vec3 pos;
} Obj336ec;

typedef struct {
    u16 flags;
    u16 pad_02;
    Vec3 pos;
    Vec3 vel;
    s16 cellIdx;
    u16 pad_1e;
    f32 angle;
    f32 rotZ;
} BugEntry;

typedef struct {
    u16 flags;
    u16 pad_02;
    s32 count;
    BugEntry *entries;
    u8 *gridBitset;
} BugWork;

typedef struct {
    u32 flags;
    f32 rotZ;
    u32 unk_08;
    Mtx34 *mtx;
    u32 frame;
    u8 pad_14[0xc];
} ExtPose336ec;

extern BugWork *lbl_80e2a880;
extern const f32 lbl_80ce97d4[];
typedef struct { f32 v[8]; } Offsets8;
extern const Offsets8 lbl_80ce9710;
extern const char lbl_80ce97bc[];
extern u8 lbl_80f657f0;

MarioWork336ec *marioGetPtr(void);
s32 marioKeyOffChk(void);
s32 marioCtrlOffChk(void);
s32 func_801707a8(void);
s32 func_8016bba4(void);
Obj336ec *func_80164320(void);
s32 marioGetPaneForPos(Vec3 *pos);
ExtPose336ec *extGetPosePtr(void);
void sincosf(f32 angle, f32 *sinOut, f32 *cosOut);
s32 func_800583b4(void);
f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
f32 compAngle(f32 a, f32 b);
f32 reviseAngle(f32 a);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);

#define F(off) (lbl_80ce97d4[(off) / 4])

static inline u16 checkBounds(f32 x, f32 z) {
    u16 f = 0;
    if (z < F(0x24)) f |= 0x40;
    if (z > F(0x28)) f |= 0x80;
    if (x < F(0x00)) f |= 0x10;
    if (x > F(0x20)) f |= 0x20;
    return f;
}

static inline s32 getCellIdx(f32 x, f32 z) {
    if (x < F(0x00) || x > F(0x20) || z < F(0x24) || z > F(0x28)) {
        return 0;
    }
    return (s32)((x - F(0x00)) / F(0x2c)) * 12 + (s32)((z - F(0x24)) / F(0x2c));
}

void func_80c78fe8(void);
void func_80c78fe8(void) {
    ExtPose336ec *pose;
    BugEntry *entry;
    s32 i;
    MarioWork336ec *mario = marioGetPtr();
    s32 hitActive = 0;
    u16 motion = mario->motionId;
    if ((u16)(motion + 0xffb9U) <= 2 ||
        motion == 0x2c || motion == 0x2d || motion == 0x23) {
        return;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return;
    }

    lbl_80e2a880->flags &= ~1;

    f32 s, c;
    Vec3 hitPos;
    if (mario->unk_1550 == 0) {
        if (func_801707a8()) {
            hitActive = 1;
            hitPos = mario->pos;
        }
        if (mario->motionId == 0x10) {
            hitActive = 1;
            hitPos = mario->pos;
        }
        if (func_8016bba4()) {
            hitActive = 1;
            hitPos = mario->pos;
        }
    }

    Obj336ec *obj = func_80164320();
    if (obj != NULL && !marioGetPaneForPos(&obj->pos)) {
        hitActive = 1;
        hitPos = obj->pos;
    }

    extGetPosePtr();
    BugEntry *e1 = lbl_80e2a880->entries;
    for (s32 i1 = 0; i1 < lbl_80e2a880->count; i1++, e1++) {
        if (!(e1->flags & 1)) {
            e1->flags &= ~0xf0;
            sincosf(e1->angle, &s, &c);
            f32 nx = e1->pos.x + s;
            f32 nz = e1->pos.z + c;
            u16 wf = 0;
            if (nz < F(0x24)) wf |= 0x40;
            if (nz > F(0x28)) wf |= 0x80;
            if (nx < F(0x00)) wf |= 0x10;
            if (nx > F(0x20)) wf |= 0x20;
            e1->flags |= wf;
        }
    }

    if (!hitActive) {
        lbl_80f657f0 = 0;
    }

    pose = extGetPosePtr();
    entry = lbl_80e2a880->entries;
    for (i = 0; i < lbl_80e2a880->count; i++, entry++, pose++) {
        if (entry->flags & 1) {
            continue;
        }
        if (entry->flags & 2) {
            if (!func_800583b4()) {
                if (mario->pos.z < F(0x30)) {
                    entry->flags &= ~2;
                    pose->flags |= 2;
                }
                continue;
            }
        }
        if (entry->flags & 4) {
            entry->pos.x += entry->vel.x;
            entry->pos.y += entry->vel.y;
            entry->pos.z += entry->vel.z;
            entry->vel.y -= F(0x34);
            if (i & 1) {
                entry->rotZ += F(0x38);
            } else {
                entry->rotZ -= F(0x38);
            }
            if (entry->pos.y < F(0x3c)) {
                entry->flags |= 1;
            }
            continue;
        }
        if (hitActive &&
            ((!camCheck3d(5) && __fabs(hitPos.x - entry->pos.x) < F(0x40) && __fabs(hitPos.y - entry->pos.y) < F(0x44)) ||
             (camCheck3d(5) && distABf(hitPos.x, hitPos.z, entry->pos.x, entry->pos.z) < F(0x48) && __fabs(hitPos.y - entry->pos.y) < F(0x44)))) {
            f32 dist;
            f32 dx = entry->pos.x - hitPos.x;
            f32 dz = entry->pos.z - hitPos.z;
            dist = (f32)sqrt(dx * dx + dz * dz);
            entry->vel.x = F(0x4c) * (dx / dist);
            f32 vy = F(0x10) + frand(F(0x10));
            u8 played = *(volatile u8 *)&lbl_80f657f0;
            entry->vel.y = vy;
            entry->vel.z = F(0x4c) * (dz / dist);
            entry->flags |= 4;
            if (!played) {
                spsndSFXOn_3D(lbl_80ce97bc, &mario->pos);
                lbl_80f657f0 = 1;
            }
            lbl_80e2a880->gridBitset[entry->cellIdx >> 3] &= ~(1 << (entry->cellIdx & 7));
            continue;
        }

        entry->pos.y += F(0x50) * -entry->pos.y;
        if (entry->flags & 0xf0) {
            if (entry->flags & 0x10) {
                f32 r = F(0x5c) + frand(F(0x40));
                f32 a = F(0x54) - compAngle(F(0x58), entry->angle);
                entry->angle = reviseAngle(a + r);
            } else if (entry->flags & 0x20) {
                f32 r = F(0x5c) + frand(F(0x40));
                f32 a = F(0x58) - compAngle(F(0x54), entry->angle);
                entry->angle = reviseAngle(a + r);
            }
            if (entry->flags & 0x40) {
                f32 r = F(0x5c) + frand(F(0x40));
                f32 a = -compAngle(F(0x60), entry->angle);
                entry->angle = reviseAngle(a + r);
            } else if (entry->flags & 0x80) {
                f32 r = F(0x5c) + frand(F(0x40));
                f32 a = F(0x60) - compAngle(F(0x1c), entry->angle);
                entry->angle = reviseAngle(a + r);
            }
        } else {
            sincosf(entry->angle, &s, &c);
            f32 nx = entry->pos.x + s;
            f32 nz = entry->pos.z + c;
            s32 cell = getCellIdx(nx, nz);
            u8 bits = lbl_80e2a880->gridBitset[cell >> 3];
            if (!(bits & (1 << (cell & 7))) || entry->cellIdx == cell) {
                entry->pos.x = nx;
                entry->pos.z = nz;
                lbl_80e2a880->gridBitset[entry->cellIdx >> 3] &= ~(1 << (entry->cellIdx & 7));
                lbl_80e2a880->gridBitset[cell >> 3] |= (1 << (cell & 7));
                entry->cellIdx = (s16)cell;
            } else {
                f32 ang = angleABf(entry->pos.x, entry->pos.z, mario->pos.x, mario->pos.z);
                f32 offsets[8] = { -30.0f, 30.0f, -45.0f, 45.0f, -60.0f, 60.0f, -90.0f, 90.0f };
                u32 j;
                for (j = 0; j < 8; j++) {
                    sincosf(ang + offsets[j], &s, &c);
                    f32 tx = entry->pos.x + s;
                    f32 tz = entry->pos.z + c;
                    if (checkBounds(tx, tz) == 0) {
                        s32 tcell = getCellIdx(tx, tz);
                        u8 bits = lbl_80e2a880->gridBitset[tcell >> 3];
                        if (!(bits & (1 << (tcell & 7))) || entry->cellIdx == tcell) {
                            entry->pos.x = tx;
                            entry->pos.z = tz;
                            entry->angle = reviseAngle(ang + offsets[j]);
                            lbl_80e2a880->gridBitset[entry->cellIdx >> 3] &= ~(1 << (entry->cellIdx & 7));
                            lbl_80e2a880->gridBitset[tcell >> 3] |= (1 << (tcell & 7));
                            entry->cellIdx = (s16)tcell;
                            break;
                        }
                    }
                }
                if (j == 8) {
                    f32 r = F(0x5c) + frand(F(0x40));
                    f32 a = F(0x58) + entry->angle;
                    entry->angle = reviseAngle(a + r);
                }
            }
        }

        if (mario->unk_1c4 != 0 && mario->pos.y <= F(0x64) && !(mario->flags_04 & 0x4000)) {
            if (distABf(entry->pos.x, entry->pos.z, mario->pos.x, mario->pos.z) < F(0x40)) {
                lbl_80e2a880->flags |= 1;
            }
        }
    }

    pose = extGetPosePtr();
    entry = lbl_80e2a880->entries;
    for (i = 0; i < lbl_80e2a880->count; i++, entry++, pose++) {
        if (!(entry->flags & 1)) {
            (*pose->mtx)[0][3] = entry->pos.x;
            (*pose->mtx)[1][3] = entry->pos.y;
            (*pose->mtx)[2][3] = entry->pos.z;
            pose->rotZ = entry->rotZ;
            if (!(entry->flags & 4)) {
                pose->frame = (gp->frameCounter + (u32)(i * i)) % 20;
            } else {
                pose->frame = 20;
            }
        }
    }

    if (lbl_80e2a880->flags & 1) {
        u16 m = mario->motionId;
        if (m == 0 || m == 1 || m == 2 || m == 4) {
            f32 dist;
            f32 dx = -mario->pos.x;
            f32 dz = F(0x68) - mario->pos.z;
            dist = (f32)sqrt(dx * dx + dz * dz);
            if (dist > F(0x10)) {
                f32 speed;
                switch (mario->motionId) {
                    case 1:
                        speed = F(0x4c) + frand(F(0x6c));
                        break;
                    case 2:
                        speed = F(0x70) + frand(F(0x74));
                        break;
                    default:
                        speed = F(0x78) + frand(F(0x6c));
                        break;
                }
                mario->pos.x += speed * (dx / dist);
                mario->pos.z += speed * (dz / dist);
            }
        }
    }

    entry = lbl_80e2a880->entries;
    for (i = 0; i < lbl_80e2a880->count; i++, entry++) {
        if (!(entry->flags & 1)) {
            break;
        }
    }
    if (i >= lbl_80e2a880->count) {
        if (evtGetValue(NULL, GSW(0)) < 0x18d) {
            evtSetValue(NULL, GSW(0), 0x18d);
        }
    }
}

}
