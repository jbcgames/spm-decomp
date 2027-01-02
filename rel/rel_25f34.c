#define marioGetPtr _unused_marioGetPtr
#define pouchGetPtr _unused_pouchGetPtr
#define mapObjGetPos _unused_mapObjGetPos
#define hitCheckFilter _unused_hitCheckFilter
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define hitGetName _unused_hitGetName
#define strcmp _unused_strcmp
#define marioChgPose _unused_marioChgPose
#define camCheck3d _unused_camCheck3d
#define angleABf _unused_angleABf
#define cos _unused_cos
#define sin _unused_sin
#define spsndSetSfxPlayerPos _unused_spsndSetSfxPlayerPos
#define spsndSFXOff _unused_spsndSFXOff
#define mapObjTranslate _unused_mapObjTranslate
#define hitBindMapObj _unused_hitBindMapObj
#define hitBindUpdate _unused_hitBindUpdate

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef pouchGetPtr
#undef mapObjGetPos
#undef hitCheckFilter
#undef spsndSFXOn_3D
#undef hitGetName
#undef strcmp
#undef marioChgPose
#undef camCheck3d
#undef angleABf
#undef cos
#undef sin
#undef spsndSetSfxPlayerPos
#undef spsndSFXOff
#undef mapObjTranslate
#undef hitBindMapObj
#undef hitBindUpdate

extern "C" {

extern u8 * marioGetPtr(void);
extern u8 * pouchGetPtr(void);
extern void mapObjGetPos(const char * name, Vec3 * pos);
extern s32 func_80c6b800(void * hit, s32 attr);
extern void * hitCheckFilter(
    s32 (*filter)(void *, s32),
    f32 * xOut, f32 * yOut, f32 * zOut,
    f32 * len, f32 * nxOut, f32 * nyOut, f32 * nzOut,
    f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz
);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void func_80058700(s32 camId, f32 a, f32 b, f32 c, s32 frames);
extern const char * hitGetName(void * hit);
extern s32 strcmp(const char * a, const char * b);
extern void marioChgPose(const char * pose);
extern s32 camCheck3d(s32 id);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern void spsndSetSfxPlayerPos(s32 sfx, Vec3 * pos);
extern void spsndSFXOff(s32 sfx);
extern s32 func_801265a0(void);
extern void func_801299f8(void);
extern void mapObjTranslate(const char * name, f32 x, f32 y, f32 z);
extern void hitBindMapObj(const char * hitName, const char * mapObjName);
extern void hitBindUpdate(const char * hitName);

typedef struct StoneEntry {
    u8 pad[0x74];
    f32 x;
    f32 y;
    f32 z;
    s32 sfx;
    s32 falling;
    f32 fallSpd;
    f32 initY;
    s32 timer;
} StoneEntry;

s32 func_80c6b830(EvtEntry * entry, bool isFirstCall);
void func_80c6bf18(void);

s32 func_80c6b830(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);
    const char * mapObjName = (const char *)evtGetValue(entry, args[1]);
    const char * hitName1 = (const char *)evtGetValue(entry, args[2]);
    const char * hitName2 = (const char *)evtGetValue(entry, args[3]);
    u8 * mario = marioGetPtr();
    u8 * pouch = pouchGetPtr();
    Vec3 objPos;
    f32 hitX, hitY, hitZ, hitLen, nx, ny, nz;

    if (isFirstCall)
    {
        Vec3 * saved = (Vec3 *)(pouch + 0x350) + idx;
        *(f32 *)&entry->tempS[0] = saved->x;
        *(f32 *)&entry->tempS[1] = saved->y;
        *(f32 *)&entry->tempS[2] = saved->z;
        ((StoneEntry *)entry)->sfx = -1;
        ((StoneEntry *)entry)->falling = 0;
        ((StoneEntry *)entry)->fallSpd = 0.0f;
        mapObjGetPos(mapObjName, &objPos);
        ((StoneEntry *)entry)->initY = objPos.y;
        ((StoneEntry *)entry)->timer = 120;
    }

    if (((StoneEntry *)entry)->timer > 0)
    {
        ((StoneEntry *)entry)->timer -= 1;
    }

    mapObjGetPos(mapObjName, &objPos);

    s32 i;
    for (i = 0; i < 9; i++)
    {
        hitLen = 1.0f + (25.0f + __fabsf(((StoneEntry *)entry)->fallSpd));
        if (hitCheckFilter(
                func_80c6b800,
                &hitX, &hitY, &hitZ, &hitLen, &nx, &ny, &nz,
                24.9f * (f32)((i % 3) - 1) + objPos.x,
                objPos.y,
                24.9f * (f32)((i / 3) - 1) + objPos.z,
                0.0f, -1.0f, 0.0f) != NULL)
        {
            break;
        }
    }

    if (i >= 9)
    {
        *(f32 *)&entry->tempS[1] = *(f32 *)&entry->tempS[1] - ((StoneEntry *)entry)->fallSpd;
        ((StoneEntry *)entry)->fallSpd += 0.39200002f;
        if (((StoneEntry *)entry)->timer == 0 && ((StoneEntry *)entry)->falling == 0)
        {
            ((StoneEntry *)entry)->falling = 1;
        }
    }
    else
    {
        if (((StoneEntry *)entry)->falling != 0)
        {
            spsndSFXOn_3D("SFX_MAP_STONE_FALL1", &objPos);
            func_80058700(5, 1.5f, 1.5f, 0.0f, 300);
            evtSetValue(entry, idx - 129998717, 1);
        }
        ((StoneEntry *)entry)->falling = 0;
        ((StoneEntry *)entry)->fallSpd = 0.0f;
        *(f32 *)&entry->tempS[1] = (0.1f + (25.0f + hitY)) - ((StoneEntry *)entry)->initY;
    }

    if (*(void **)(mario + 0x1d0) != NULL &&
        ((StoneEntry *)entry)->falling == 0 &&
        *(s32 *)(mario + 0x1c4) != 0 &&
        evtGetValue(entry, idx - 129998717) == 0 &&
        *(u16 *)(mario + 0x2c) != 4)
    {
        if (strcmp(hitGetName(*(void **)(mario + 0x1d0)), hitName1) == 0 ||
            strcmp(hitGetName(*(void **)(mario + 0x1d0)), hitName2) == 0)
        {
            if (*(s32 *)(mario + 0x1c4) != 0)
            {
                marioChgPose("O_1");
            }
            if (((StoneEntry *)entry)->sfx == -1)
            {
                ((StoneEntry *)entry)->sfx = spsndSFXOn_3D("SFX_MAP_STONE_MOVE1", &objPos);
            }

            f32 ang;
            if (camCheck3d(5) != 0)
            {
                ang = angleABf(*(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64), objPos.x, objPos.z);
            }
            else
            {
                ang = angleABf(*(f32 *)(mario + 0x5c), 0.0f, objPos.x, 0.0f);
            }

            f32 snapped = ang;
            if ((ang > 0.0f && ang <= 45.0f) || (ang > 315.0f && ang <= 360.0f))
            {
                snapped = 0.0f;
            }
            else if (ang > 45.0f && ang <= 135.0f)
            {
                snapped = 90.0f;
            }
            else if (ang > 135.0f && ang <= 225.0f)
            {
                snapped = 180.0f;
            }
            else if (ang > 225.0f && ang <= 315.0f)
            {
                snapped = 270.0f;
            }

            s32 j;
            for (j = 0; j < 3; j++)
            {
                hitLen = 26.0f;
                f32 dz = (f32)cos(0.017453292f * snapped);
                f32 dx = (f32)sin(0.017453292f * snapped);
                if (hitCheckFilter(
                        func_80c6b800,
                        &hitX, &hitY, &hitZ, &hitLen, &nx, &ny, &nz,
                        objPos.x,
                        25.0f * (f32)(j - 1) + objPos.y,
                        objPos.z,
                        dx, 0.0f, -dz) != NULL)
                {
                    break;
                }
            }

            if (j >= 3)
            {
                *(f32 *)&entry->tempS[0] += (f32)sin(0.017453292f * snapped);
                *(f32 *)&entry->tempS[2] += -(f32)cos(0.017453292f * snapped);
                if (((StoneEntry *)entry)->sfx != -1)
                {
                    mapObjGetPos(mapObjName, &objPos);
                    spsndSetSfxPlayerPos(((StoneEntry *)entry)->sfx, &objPos);
                }
            }
            else
            {
                if (((StoneEntry *)entry)->sfx != -1)
                {
                    spsndSFXOff(((StoneEntry *)entry)->sfx);
                    ((StoneEntry *)entry)->sfx = -1;
                }
            }
        }
    }
    else
    {
        if (func_801265a0() != 0 && evtGetValue(entry, idx - 129998717) == 0)
        {
            if (*(u16 *)(mario + 0x2c) == 4)
            {
                marioChgPose("S_2");
            }
            else
            {
                func_801299f8();
            }
        }
        if (((StoneEntry *)entry)->sfx != -1)
        {
            spsndSFXOff(((StoneEntry *)entry)->sfx);
            ((StoneEntry *)entry)->sfx = -1;
        }
    }

    mapObjTranslate(mapObjName, *(f32 *)&entry->tempS[0], *(f32 *)&entry->tempS[1], *(f32 *)&entry->tempS[2]);
    hitBindMapObj(hitName1, mapObjName);
    hitBindMapObj(hitName2, mapObjName);
    hitBindUpdate(hitName1);
    hitBindUpdate(hitName2);

    Vec3 * saved = (Vec3 *)(pouch + 0x350) + idx;
    saved->x = *(f32 *)&entry->tempS[0];
    saved->y = *(f32 *)&entry->tempS[1];
    saved->z = *(f32 *)&entry->tempS[2];

    return 0;
}

void func_80c6bf18(void)
{
    u8 * mario = marioGetPtr();
    f32 z = *(f32 *)(mario + 0x64);
    if (z < -100.0f)
    {
        *(f32 *)(mario + 0x64) = -500.0f;
        *(f32 *)(mario + 0xe8) = -500.0f;
    }
    else if (z < 400.0f)
    {
        *(f32 *)(mario + 0x64) = 0.0f;
        *(f32 *)(mario + 0xe8) = 0.0f;
    }
    else
    {
        *(f32 *)(mario + 0x64) = 450.0f;
        *(f32 *)(mario + 0xe8) = 450.0f;
    }
}

}
