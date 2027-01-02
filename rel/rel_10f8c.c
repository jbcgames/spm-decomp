#define marioGetPtr _unused_marioGetPtr
#define __memAlloc _unused___memAlloc
#define __memFree _unused___memFree
#define mapObjGetPos _unused_mapObjGetPos
#define effSoftDelete _unused_effSoftDelete
#define PSVECSubtract _unused_PSVECSubtract
#define PSVECNormalize _unused_PSVECNormalize
#define PSVECScale _unused_PSVECScale
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define spsndSFX_delay _unused_spsndSFX_delay
#define camCheck3d _unused_camCheck3d
#define distABf _unused_distABf
#define marioTakeDamage _unused_marioTakeDamage
#define mapCheckAnimation _unused_mapCheckAnimation
#define mapPlayAnimationLv _unused_mapPlayAnimationLv

#include <common.h>
#include <spm/evtmgr.h>

#undef marioGetPtr
#undef __memAlloc
#undef __memFree
#undef mapObjGetPos
#undef effSoftDelete
#undef PSVECSubtract
#undef PSVECNormalize
#undef PSVECScale
#undef spsndSFXOn_3D
#undef spsndSFX_delay
#undef camCheck3d
#undef distABf
#undef marioTakeDamage
#undef mapCheckAnimation
#undef mapPlayAnimationLv

extern "C" {

typedef struct CatEyeWork {
    void * effL;
    f32 lx;
    f32 lz;
    void * effR;
    f32 rx;
    f32 rz;
    s32 timer;
    s32 dmgTimer;
    f32 eyeDist;
    s32 sfxTimer;
    s32 startDelay;
} CatEyeWork;

extern void mapCheckAnimation(const char *, s32 *, s32 *);
extern void mapPlayAnimationLv(const char *, s32, s32);
extern u8 * marioGetPtr(void);
extern void * __memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void * ptr);
extern void mapObjGetPos(const char * name, Vec3 * pos);
extern void * func_800a6880(s32 unk, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);
extern void effSoftDelete(void * eff);
extern void PSVECSubtract(Vec3 * a, Vec3 * b, Vec3 * ab);
extern void PSVECNormalize(Vec3 * src, Vec3 * dst);
extern void PSVECScale(Vec3 * src, Vec3 * dst, f32 scale);
extern void func_800a6ab8(void * eff, f32 x, f32 y, f32 z);
extern void func_800987a4(s32 unk, f32 x, f32 y, f32 z, f32 scale);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void spsndSFX_delay(s32 sfx, s32 delay);
extern s32 camCheck3d(s32 id);
extern f32 func_801317a0(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 func_8012b090(void);
extern void marioTakeDamage(Vec3 * pos, s32 dmg, s32 flags);

void func_80c56888(s32 arg0);
void func_80c568e8(s32 arg0);
void func_80c5694c(s32 arg0);
s32 func_80c569b0(EvtEntry * entry, bool isFirstCall);

void func_80c56888(s32 arg0)
{
    s32 a, b;
    switch (arg0)
    {
        case 5:
            mapCheckAnimation("anm_cat_1", &a, &b);
            if (a != 0)
            {
                mapPlayAnimationLv("anm_cat_1", 0, 0);
            }
            break;
    }
}

void func_80c568e8(s32 arg0)
{
    s32 a, b;
    switch (arg0)
    {
        case 5:
            mapCheckAnimation("anm_cat_3", &a, &b);
            if (a != 0)
            {
                mapPlayAnimationLv("anm_cat_3", 0, 0);
            }
            break;
    }
}

void func_80c5694c(s32 arg0)
{
    s32 a, b;
    switch (arg0)
    {
        case 5:
            mapCheckAnimation("anm_cat_2", &a, &b);
            if (a != 0)
            {
                mapPlayAnimationLv("anm_cat_2", 0, 0);
            }
            break;
    }
}

s32 func_80c569b0(EvtEntry * entry, bool isFirstCall)
{
    u8 * mario = marioGetPtr();
    if (isFirstCall)
    {
        CatEyeWork * wp = (CatEyeWork *)__memAlloc(1, sizeof(CatEyeWork));
        *(CatEyeWork **)((u8 *)entry + 0x74) = wp;

        Vec3 pos;
        mapObjGetPos("me_L", &pos);
        wp->effL = func_800a6880(1, pos.x, pos.y, -145.0f, pos.x, 0.0f, 0.0f);
        wp->lx = pos.x;
        wp->lz = 0.0f;

        mapObjGetPos("me_R", &pos);
        wp->effR = func_800a6880(1, pos.x, pos.y, -145.0f, pos.x, 0.0f, 0.0f);
        wp->rx = pos.x;
        wp->rz = 0.0f;

        wp->timer = 0;
        wp->dmgTimer = 0;
        wp->sfxTimer = 0;
        wp->eyeDist = wp->rx - wp->lx;
        wp->startDelay = 120;
    }

    CatEyeWork * wp = *(CatEyeWork **)((u8 *)entry + 0x74);
    wp->timer++;
    if (wp->timer > 600)
    {
        effSoftDelete(wp->effL);
        effSoftDelete(wp->effR);
        __memFree(1, wp);
        return 2;
    }

    if (wp->startDelay > 0)
    {
        wp->startDelay--;
    }

    if (*(u16 *)(mario + 0x2c) != 0x12 && !(*(f32 *)(mario + 0x48)) && wp->startDelay == 0)
    {
        Vec3 diff;
        Vec3 v1 = { 0.0f, 0.0f, 0.0f };
        v1.x = wp->lx;
        v1.z = wp->lz;
        diff = v1;
        PSVECSubtract((Vec3 *)(mario + 0x5c), &diff, &diff);
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, 2.0f);
        wp->lx += diff.x;
        wp->lz += diff.z;

        Vec3 v2 = { 0.0f, 0.0f, 0.0f };
        v2.x = wp->rx;
        v2.z = wp->rz;
        diff = v2;
        PSVECSubtract((Vec3 *)(mario + 0x5c), &diff, &diff);
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, 2.0f);
        wp->rx += diff.x;
        wp->rz += diff.z;

        if (*(f32 *)(mario + 0x5c) > 0.0f)
        {
            wp->rx = wp->lx + wp->eyeDist;
        }
        else
        {
            wp->lx = wp->rx - wp->eyeDist;
        }
    }

    if (wp->lx < -600.0f)
    {
        wp->lx = -600.0f;
        wp->rx = -600.0f + wp->eyeDist;
    }
    else if (wp->rx > 600.0f)
    {
        wp->rx = 600.0f;
        wp->lx = 600.0f - wp->eyeDist;
    }

    func_800a6ab8(wp->effL, wp->lx, 0.0f, wp->lz);
    func_800a6ab8(wp->effR, wp->rx, 0.0f, wp->rz);

    wp->sfxTimer++;
    if (wp->sfxTimer > 30)
    {
        wp->sfxTimer = 0;
        func_800987a4(1, wp->lx, 0.0f, wp->lz, 1.0f);
        func_800987a4(1, wp->rx, 0.0f, wp->rz, 1.0f);
        Vec3 sfxPos1 = { 0.0f, 0.0f, 0.0f };
        sfxPos1.x = wp->lx;
        sfxPos1.z = wp->lz;
        spsndSFXOn_3D("SFX_MAP_CATDOOR_FAULT2", &sfxPos1);
        Vec3 sfxPos2 = { 0.0f, 0.0f, 0.0f };
        sfxPos2.x = wp->rx;
        sfxPos2.z = wp->rz;
        s32 sfx = spsndSFXOn_3D("SFX_MAP_CATDOOR_FAULT2", &sfxPos2);
        spsndSFX_delay(sfx, 200);
    }

    if (wp->dmgTimer == 0)
    {
        s32 hitL = 0;
        s32 hitR = 0;
        if (camCheck3d(5) == 0)
        {
            if (*(f32 *)(mario + 0x60) < 30.0f)
            {
                f32 half = func_801317a0() / 2.0f;
                if (distABf(*(f32 *)(mario + 0x5c), 0.0f, wp->lx, 0.0f) < half)
                {
                    hitL = 1;
                }
                half = func_801317a0() / 2.0f;
                if (distABf(*(f32 *)(mario + 0x5c), 0.0f, wp->rx, 0.0f) < half)
                {
                    hitR = 1;
                }
            }
            if (hitL && func_8012b090() != 0)
            {
                wp->dmgTimer = 60;
                Vec3 dp = { 0.0f, 0.0f, 0.0f };
                dp.x = wp->lx;
                marioTakeDamage(&dp, 0, 1);
            }
            if (hitR && func_8012b090() != 0)
            {
                wp->dmgTimer = 60;
                Vec3 dp = { 0.0f, 0.0f, 0.0f };
                dp.x = wp->rx;
                marioTakeDamage(&dp, 0, 1);
            }
        }
        else
        {
            if (*(f32 *)(mario + 0x60) < 30.0f)
            {
                f32 half = func_801317a0() / 2.0f;
                if (distABf(*(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64), wp->lx, wp->lz) < half)
                {
                    hitL = 1;
                }
                half = func_801317a0() / 2.0f;
                if (distABf(*(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64), wp->rx, wp->rz) < half)
                {
                    hitR = 1;
                }
            }
            if (hitL && func_8012b090() != 0)
            {
                wp->dmgTimer = 60;
                Vec3 dp = { 0.0f, 0.0f, 0.0f };
                dp.x = wp->lx;
                dp.z = wp->lz;
                marioTakeDamage(&dp, 0, 1);
            }
            if (hitR && func_8012b090() != 0)
            {
                wp->dmgTimer = 60;
                Vec3 dp = { 0.0f, 0.0f, 0.0f };
                dp.x = wp->rx;
                dp.z = wp->rz;
                marioTakeDamage(&dp, 0, 1);
            }
        }
    }
    else
    {
        if (!(*(f32 *)(mario + 0x48) > 0.0f))
        {
            wp->dmgTimer--;
        }
    }

    return 0;
}

}
