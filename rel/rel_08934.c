#define memset _unused_memset
#define __memAlloc _unused___memAlloc
#define npcNameToPtr _unused_npcNameToPtr
#define animPoseGetAnimBaseDataPtr _unused_animPoseGetAnimBaseDataPtr
#define extGetPosePtr _unused_extGetPosePtr
#define rand _unused_rand
#define mapObjGetPos _unused_mapObjGetPos
#define frand _unused_frand
#define PSMTXTrans _unused_PSMTXTrans
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#define sqrt _unused_sqrt
#define cos _unused_cos
#define sin _unused_sin
#define PSVECSubtract _unused_PSVECSubtract
#define PSVECNormalize _unused_PSVECNormalize
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define distABf _unused_distABf
#define marioGetPtr _unused_marioGetPtr
#define camCheck3d _unused_camCheck3d
#define marioTakeDamage _unused_marioTakeDamage

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef memset
#undef __memAlloc
#undef npcNameToPtr
#undef animPoseGetAnimBaseDataPtr
#undef extGetPosePtr
#undef rand
#undef mapObjGetPos
#undef frand
#undef PSMTXTrans
#undef PSMTXRotRad
#undef PSMTXConcat
#undef sqrt
#undef cos
#undef sin
#undef PSVECSubtract
#undef PSVECNormalize
#undef spsndSFXOn_3D
#undef distABf
#undef marioGetPtr
#undef camCheck3d
#undef marioTakeDamage

extern "C" {

typedef struct KoronEntry {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ Vec3 rot;
    /* 0x1c */ f32 unk_1c;
    /* 0x20 */ f32 speed;
    /* 0x24 */ f32 dir;
    /* 0x28 */ s32 delay;
    /* 0x2c */ f32 fallSpeed;
    /* 0x30 */ f32 sfxTimer;
} KoronEntry;

typedef struct KoronWork {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 count;
    /* 0x08 */ KoronEntry * entries;
    /* 0x0c */ f32 radius;
    /* 0x10 */ s32 fallenCount;
    /* 0x14 */ s32 fallSfx;
} KoronWork;

typedef struct ExtPose {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0c */ Mtx34 * mtx;
    /* 0x10 */ u8 unk_10[0x10];
} ExtPose;

typedef struct HitCheck {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0c */ Vec3 start;
    /* 0x18 */ Vec3 dir;
    /* 0x24 */ Vec3 hitPos;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3c */ f32 len;
    /* 0x40 */ u8 unk_40[8];
} HitCheck;

extern KoronWork * lbl_80d41048;
extern const char * lbl_80d41068[];

extern void * memset(void * dst, s32 val, u32 size);
extern s32 func_80065848(void);
extern void * __memAlloc(s32 heap, u32 size);
extern u8 * npcNameToPtr(const char * name);
extern u8 * animPoseGetAnimBaseDataPtr(s32 id);
extern ExtPose * extGetPosePtr(void);
extern s32 rand(void);
extern void mapObjGetPos(const char * name, Vec3 * pos);
extern f32 frand(f32 max);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern f64 sqrt(f64 x);
extern void func_8023b38c(s32 sfx, s32 ms);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern void PSVECSubtract(Vec3 * a, Vec3 * b, Vec3 * ab);
extern void PSVECNormalize(Vec3 * src, Vec3 * dst);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern u8 * marioGetPtr(void);
extern s32 camCheck3d(s32 id);
extern s32 func_8012b090(void);
extern f32 func_801317a0(void);
extern f32 func_801318bc(void);
extern void marioTakeDamage(Vec3 * pos, s32 type, s32 dmg);

void func_80c4e230(void);
s32 func_80c4e690(HitCheck * hit);
s32 func_80c4e7d0(HitCheck * hit);
void func_80c4e900(void);

void func_80c4e230(void)
{
    memset(lbl_80d41048, 0, sizeof(KoronWork));
    lbl_80d41048->count = func_80065848();
    lbl_80d41048->entries = (KoronEntry *)__memAlloc(1, lbl_80d41048->count * sizeof(KoronEntry));
    memset(lbl_80d41048->entries, 0, lbl_80d41048->count * sizeof(KoronEntry));

    u8 * base = animPoseGetAnimBaseDataPtr(*(s32 *)(npcNameToPtr("dummy") + 0x44));
    Vec3 vMin;
    Vec3 vMax;
    vMin.x = *(f32 *)(base + 0xd0);
    vMin.y = *(f32 *)(base + 0xd4);
    vMin.z = *(f32 *)(base + 0xd8);
    vMax.x = *(f32 *)(base + 0xdc);
    vMax.y = *(f32 *)(base + 0xe0);
    vMax.z = *(f32 *)(base + 0xe4);

    lbl_80d41048->radius = (2.0f * __fabsf(vMax.y - vMin.y)) / 2.0f;
    lbl_80d41048->radius *= 0.8f;
    lbl_80d41048->state = 0;
    lbl_80d41048->fallenCount = 0;

    KoronEntry * ep;
    ExtPose * pose = extGetPosePtr();
    ep = lbl_80d41048->entries;
    for (s32 i = 0; i < lbl_80d41048->count; i++, pose++, ep++)
    {
        mapObjGetPos(lbl_80d41068[(u32)rand() % 9], &ep->pos);
        ep->pos.x += 30.0f + frand(170.0f);
        ep->pos.y -= 25.0f;
        ep->pos.z += -20.0f + frand(40.0f);
        ep->rot.x = 0.0f;
        ep->rot.y = 0.0f;
        ep->rot.z = 0.0f;
        ep->sfxTimer = frand(50.0f);

        if (evtGetValue(NULL, (s32)0xf5de0180) >= 0x31 && evtGetValue(NULL, (s32)0xf70f2e81) >= 2)
        {
            ep->flags |= 1;
            f32 maxX = 10.0f + (300.0f - lbl_80d41048->radius);
            f32 minX = (50.0f + lbl_80d41048->radius) - 10.0f;
            f32 rx = frand(maxX - minX);
            ep->pos.x = ((50.0f + lbl_80d41048->radius) - 10.0f) + rx;
            ep->pos.y = 80.0f * ((f32)lbl_80d41048->fallenCount / 500.0f) + -470.0f;
            ep->rot.y = frand(360.0f);
            lbl_80d41048->fallenCount++;
        }

        ep->speed = -1.0f * (3.0f + frand(0.0f));
        ep->dir = 0.0f;
        ep->fallSpeed = 0.0f;
        ep->delay = rand() % 500;

        pose->flags |= 5;
        Mtx34 trans;
        Mtx34 rot;
        PSMTXTrans(trans, ep->pos.x, ep->pos.y + lbl_80d41048->radius, ep->pos.z);
        PSMTXRotRad(rot, 'y', 0.017453292f * ep->rot.y);
        PSMTXConcat(trans, rot, trans);
        PSMTXRotRad(rot, 'z', 0.017453292f * ep->rot.z);
        PSMTXConcat(trans, rot, *pose->mtx);
    }
}

s32 func_80c4e690(HitCheck * hit)
{
    f32 minX;
    f32 maxX;
    switch (lbl_80d41048->state)
    {
        case 0:
        case 1:
            minX = -150.0f;
            maxX = 600.0f;
            break;
        case 2:
            if (hit->start.y < -10.0f)
            {
                minX = 50.0f;
                maxX = 300.0f;
            }
            else
            {
                minX = -150.0f;
                maxX = 600.0f;
            }
            break;
    }

    if (hit->dir.x < 0.0f)
    {
        f32 d = hit->start.x - minX;
        if ((f32)sqrt(d * d) < hit->len)
        {
            hit->hitPos.x = minX;
            hit->hitPos.y = hit->start.y;
            hit->hitPos.z = hit->start.z;
            return 1;
        }
    }
    else
    {
        f32 d = hit->start.x - maxX;
        if ((f32)sqrt(d * d) < hit->len)
        {
            hit->hitPos.x = maxX;
            hit->hitPos.y = hit->start.y;
            hit->hitPos.z = hit->start.z;
            return 1;
        }
    }
    return 0;
}

s32 func_80c4e7d0(HitCheck * hit)
{
    switch (lbl_80d41048->state)
    {
        case 0:
        case 1:
            if ((f32)sqrt(hit->start.y * hit->start.y) < hit->len)
            {
                hit->hitPos.x = hit->start.x;
                hit->hitPos.y = 0.0f;
                hit->hitPos.z = hit->start.z;
                return 1;
            }
            break;
        case 2:
        {
            bool inPit = (hit->start.x > 50.0f && hit->start.x < 300.0f);
            f32 floorY = inPit ? -950.0f : 0.0f;
            f32 d = hit->start.y - floorY;
            if ((f32)sqrt(d * d) < hit->len)
            {
                hit->hitPos.x = hit->start.x;
                hit->hitPos.y = floorY;
                hit->hitPos.z = hit->start.z;
                return 1;
            }
            break;
        }
    }
    return 0;
}

void func_80c4e900(void)
{
    HitCheck hit;
    Mtx34 trans;
    Mtx34 rot;
    ExtPose * pose;
    KoronEntry * ep;
    s32 i;
    HitCheck * pHit = &hit;

    if (lbl_80d41048->state == 0)
    {
        KoronEntry * ep;
        ExtPose * pose = extGetPosePtr();
        ep = lbl_80d41048->entries;
        for (s32 i = 0; i < lbl_80d41048->count; i++, pose++, ep++)
        {
            PSMTXTrans(trans, ep->pos.x, ep->pos.y + lbl_80d41048->radius, ep->pos.z);
            PSMTXRotRad(rot, 'y', 0.017453292f * ep->rot.y);
            PSMTXConcat(trans, rot, trans);
            PSMTXRotRad(rot, 'z', 0.017453292f * ep->rot.z);
            PSMTXConcat(trans, rot, *pose->mtx);
        }
        return;
    }

    if (lbl_80d41048->state == 2)
    {
        if (lbl_80d41048->fallenCount >= lbl_80d41048->count - 2)
        {
            if (lbl_80d41048->fallSfx != 0)
            {
                func_8023b38c(lbl_80d41048->fallSfx, 500);
                lbl_80d41048->fallSfx = 0;
            }
        }
    }

    pose = extGetPosePtr();
    ep = lbl_80d41048->entries;
    for (i = 0; i < lbl_80d41048->count; i++, pose++, ep++)
    {
        Vec3 prevPos = ep->pos;
        if (ep->delay != 0)
        {
            ep->delay--;
            continue;
        }
        if (ep->flags & 1)
        {
            continue;
        }

        if (ep->pos.y < -1000.0f)
        {
            KoronEntry * other = &lbl_80d41048->entries[rand() % lbl_80d41048->count];
            ep->pos.x = other->pos.x;
            ep->pos.y = other->pos.y;
            ep->pos.z = other->pos.z;
        }

        f32 moveDist = ((6.2831855f * lbl_80d41048->radius) * ep->speed) / 360.0f;
        ep->pos.x += moveDist * (f32)cos(0.017453292f * ep->dir);
        ep->pos.z += moveDist * -(f32)sin(0.017453292f * ep->dir);

        Vec3 moveDir;
        PSVECSubtract(&ep->pos, &prevPos, &moveDir);
        PSVECNormalize(&moveDir, &moveDir);

        if (i % 50 == 0)
        {
            ep->sfxTimer = (f32)(ep->sfxTimer + __fabs(ep->speed));
            if (ep->sfxTimer >= 100.0f)
            {
                ep->sfxTimer = 0.0f;
                spsndSFXOn_3D("SFX_EVT_KORON_MOVE1", &ep->pos);
            }
        }

        if (moveDist)
        {
            hit.start = prevPos;
            hit.start.y += lbl_80d41048->radius;
            hit.dir = moveDir;
            hit.len = lbl_80d41048->radius + __fabsf(moveDist);
            if (func_80c4e690(pHit) != 0)
            {
                ep->pos.x = hit.hitPos.x - moveDir.x * lbl_80d41048->radius;
                ep->pos.z = hit.hitPos.z - moveDir.z * lbl_80d41048->radius;
                ep->speed *= -1.0f;

                s32 sgn = (moveDist > 0.0f) ? 1 : -1;
                f32 actualDist = distABf(ep->pos.x, ep->pos.z, prevPos.x, prevPos.z);
                moveDist = (f32)sgn * actualDist;
                ep->rot.z -= (360.0f * moveDist) / (6.2831855f * lbl_80d41048->radius);
            }
            else
            {
                ep->rot.z -= ep->speed;
            }
        }

        if (ep->pos.x < 600.0f - lbl_80d41048->radius)
        {
            hit.start = ep->pos;
            f32 backOff = 0.8f * lbl_80d41048->radius;
            f32 rad = 0.017453292f * ep->dir;
            f32 c = (f32)cos(rad);
            f32 d1 = backOff * (f32)((moveDist > 0.0f) ? 1 : -1);
            hit.start.x -= d1 * c;

            f32 s = (f32)sin(0.017453292f * ep->dir);
            f32 d2 = backOff * (f32)((moveDist > 0.0f) ? 1 : -1);
            hit.start.z -= d2 * -s;
            hit.start.y += 1.0f;
            Vec3 down = { 0.0f, -1.0f, 0.0f };
            hit.dir = down;
            hit.len = 0.1f + ep->fallSpeed;

            if (func_80c4e7d0(pHit) != 0)
            {
                ep->pos.y = hit.hitPos.y;
                ep->fallSpeed = 0.0f;
                if (ep->pos.y < -900.0f)
                {
                    ep->flags |= 1;
                    f32 maxX = 10.0f + (300.0f - lbl_80d41048->radius);
                    f32 minX = (50.0f + lbl_80d41048->radius) - 10.0f;
                    f32 rx = frand(maxX - minX);
                    ep->pos.x = ((50.0f + lbl_80d41048->radius) - 10.0f) + rx;
                    ep->pos.y = 80.0f * ((f32)lbl_80d41048->fallenCount / 500.0f) + -470.0f;
                    ep->rot.y = frand(360.0f);
                    lbl_80d41048->fallenCount++;
                }
            }
            else
            {
                if (lbl_80d41048->state == 2 && lbl_80d41048->fallSfx == 0)
                {
                    Vec3 sfxPos = { 200.0f, 0.0f, 0.0f };
                    lbl_80d41048->fallSfx = spsndSFXOn_3D("SFX_EVT_KORON_FALL1", &sfxPos);
                }
                ep->pos.y -= ep->fallSpeed;
                ep->fallSpeed += 0.98f;
            }

            if (lbl_80d41048->state == 1)
            {
                u8 * mario = marioGetPtr();
                u16 st = *(u16 *)(mario + 0x2c);
                if (st != 0x1b && st != 0x18 && st != 0x1e &&
                    !*(f32 *)(mario + 0x48) &&
                    camCheck3d(*(s32 *)(mario + 0x120)) == 0 &&
                    func_8012b090() != 0)
                {
                    if (__fabsf(*(f32 *)(mario + 0x5c) - ep->pos.x) < func_801317a0() / 2.0f + lbl_80d41048->radius)
                    {
                        if ((*(f32 *)(mario + 0x60) >= ep->pos.y && *(f32 *)(mario + 0x60) <= ep->pos.y + 2.0f * lbl_80d41048->radius) ||
                            (ep->pos.y >= *(f32 *)(mario + 0x60) && ep->pos.y <= *(f32 *)(mario + 0x60) + func_801318bc()))
                        {
                            marioTakeDamage(&ep->pos, 0, 1);
                        }
                    }
                }
            }
        }

        PSMTXTrans(trans, ep->pos.x, ep->pos.y + lbl_80d41048->radius, ep->pos.z);
        PSMTXRotRad(rot, 'y', 0.017453292f * ep->rot.y);
        PSMTXConcat(trans, rot, trans);
        PSMTXRotRad(rot, 'z', 0.017453292f * ep->rot.z);
        PSMTXConcat(trans, rot, *pose->mtx);
    }
}

}
