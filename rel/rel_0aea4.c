#define marioGetPtr _unused_marioGetPtr
#define spsndSFXOnVol _unused_spsndSFXOnVol
#define distABf _unused_distABf
#define hitObjGetPos _unused_hitObjGetPos
#define angleABf _unused_angleABf
#define compAngle _unused_compAngle
#define cos _unused_cos
#define sin _unused_sin
#define mapObjRotate _unused_mapObjRotate
#define spsndSFX_vol _unused_spsndSFX_vol
#define spsndSFXOn _unused_spsndSFXOn
#define mapPlayAnimationLv _unused_mapPlayAnimationLv
#define mapCheckAnimation _unused_mapCheckAnimation
#define mapSetPlayRate _unused_mapSetPlayRate
#define mapGrpFlagOff _unused_mapGrpFlagOff
#define mapGrpFlagOn _unused_mapGrpFlagOn
#define irand _unused_irand

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef spsndSFXOnVol
#undef distABf
#undef hitObjGetPos
#undef angleABf
#undef compAngle
#undef cos
#undef sin
#undef mapObjRotate
#undef spsndSFX_vol
#undef spsndSFXOn
#undef mapPlayAnimationLv
#undef mapCheckAnimation
#undef mapSetPlayRate
#undef mapGrpFlagOff
#undef mapGrpFlagOn
#undef irand

extern "C" {

extern u8 * gp;
extern const char * lbl_80d56e10[];
extern const char * lbl_80d56df0[];

extern u8 * marioGetPtr(void);
extern s32 spsndSFXOnVol(const char * name, s32 vol);
extern void func_80090270(const char * name, Vec3 * vMin, Vec3 * vMax);
extern f32 func_801318f8(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void hitObjGetPos(const char * name, Vec3 * pos);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 compAngle(f32 a, f32 b);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern void mapObjRotate(const char * name, f32 x, f32 y, f32 z);
extern void spsndSFX_vol(s32 sfx, s8 vol);
extern s32 func_80176a10(void);
extern void spsndSFXOn(const char * name);
extern void mapPlayAnimationLv(const char * name, s32 lv, s32 flag);
extern void mapCheckAnimation(const char * name, s32 * a, s32 * b);
extern void mapSetPlayRate(const char * name, f32 rate);
extern void mapGrpFlagOff(s32 group, const char * name, s32 flag);
extern void mapGrpFlagOn(s32 group, const char * name, s32 flag);
extern void func_8009738c(s32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_800974e4(void);
extern s32 irand(s32 max);

s32 func_80c507a0(EvtEntry * entry, bool isFirstCall);

static inline bool isMarioInWheel(void)
{
    u8 * mario = marioGetPtr();
    if (*(s32 *)(mario + 0x1c4) != 0)
    {
        Vec3 pos;
        Vec3 center = { 280.0f, 155.0f, 0.0f };
        pos.x = center.x;
        pos.y = center.y;
        pos.z = center.z;
        if (distABf(pos.x, pos.y, *(f32 *)(mario + 0x5c), func_801318f8() / 2.0f + *(f32 *)(mario + 0x60)) < 65.0f)
        {
            return true;
        }
    }
    return false;
}

s32 func_80c507a0(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * hitName = (const char *)evtGetValue(entry, args[0]);
    const char * mapObjName = (const char *)evtGetValue(entry, args[1]);
    u8 * mario = marioGetPtr();
    f32 dir = (*(f32 *)(mario + 0x180) > 90.0f) ? 1.0f : -1.0f;

    Vec3 hitPos;
    if (isFirstCall)
    {
        *(s32 *)((u8 *)entry + 0x80) = 0;
        *(f32 *)&entry->tempS[0] = 0.0f;
        *(f32 *)&entry->tempS[1] = 0.0f;
        *(s32 *)((u8 *)entry + 0x84) = 0;
        *(s32 *)((u8 *)entry + 0x88) = spsndSFXOnVol("SFX_MAP_PULLEY_ROTATE1", 0);

        Vec3 vMin, vMax;
        func_80090270(mapObjName, &vMin, &vMax);
        vMin.z = 0.0f;
        vMax.z = 0.0f;
        *(f32 *)&entry->tempS[2] = __fabsf(vMin.x - vMax.x) / 2.0f;
        *(f32 *)&entry->tempS[2] += 5.0f;
    }

    if (isMarioInWheel())
    {
        *(f32 *)&entry->tempS[0] = *(f32 *)&entry->tempS[0] + 0.1f * (*(f32 *)(mario + 0x148) - *(f32 *)&entry->tempS[0]);
    }
    else
    {
        *(f32 *)&entry->tempS[0] = *(f32 *)&entry->tempS[0] + 0.1f * -*(f32 *)&entry->tempS[0];
    }

    if (evtGetValue(entry, -90000000) != 0)
    {
        *(f32 *)&entry->tempS[0] = 0.0f;
    }

    hitObjGetPos(hitName, &hitPos);
    f32 dist = distABf(hitPos.x, hitPos.y, *(f32 *)(mario + 0x5c), func_801318f8() / 2.0f + *(f32 *)(mario + 0x60));
    f32 ang = angleABf(hitPos.x, hitPos.y, *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x60));

    if (dist < *(f32 *)&entry->tempS[2] && evtGetValue(entry, -89999989) == 0)
    {
        f32 rad = 0.017453292f * compAngle(0.0f, ang);
        *(f32 *)(mario + 0x134) = (60.0f * (*(f32 *)&entry->tempS[0] * -(f32)cos(rad))) / (f32)*(s32 *)(gp + 4);
        *(f32 *)(mario + 0x138) = (60.0f * (*(f32 *)&entry->tempS[0] * -(f32)sin(rad))) / (f32)*(s32 *)(gp + 4);
        *(f32 *)(mario + 0x134) *= dir;

        f32 dAng = dir * (2.0f * ((360.0f * *(f32 *)&entry->tempS[0]) / (6.2831855f * *(f32 *)&entry->tempS[2])));
        *(f32 *)&entry->tempS[1] += dAng;
        if (*(f32 *)&entry->tempS[1] > 360.0f)
        {
            *(f32 *)&entry->tempS[1] -= 360.0f;
        }
        if (*(f32 *)&entry->tempS[1] < 0.0f)
        {
            *(f32 *)&entry->tempS[1] += 360.0f;
        }

        mapObjRotate(mapObjName, 0.0f, 0.0f, -*(f32 *)&entry->tempS[1]);

        if (dAng < 0.0f)
        {
            dAng = -dAng;
        }
        f32 vol = (127.0f * dAng) / 4.0f;
        if (vol > 127.0f)
        {
            vol = 127.0f;
        }
        spsndSFX_vol(*(s32 *)((u8 *)entry + 0x88), (s8)vol);
    }
    else
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }

    if (evtGetValue(entry, -89999990) != 0)
    {
        if (*(f32 *)&entry->tempS[1] > 180.0)
        {
            *(f32 *)&entry->tempS[1] += 0.1f * (360.0f - *(f32 *)&entry->tempS[1]);
            if (__fabsf(*(f32 *)&entry->tempS[1] - 360.0f) < 1.0f)
            {
                evtSetValue(entry, -89999990, 0);
            }
        }
        else
        {
            *(f32 *)&entry->tempS[1] += 0.1f * -*(f32 *)&entry->tempS[1];
            if (__fabsf(*(f32 *)&entry->tempS[1]) < 1.0f)
            {
                evtSetValue(entry, -89999990, 0);
            }
        }
        mapObjRotate(mapObjName, 0.0f, 0.0f, -*(f32 *)&entry->tempS[1]);
    }

    u16 status = *(u16 *)(mario + 0x2c);
    if (status == 3 || status == 10 || status == 11)
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }
    if (*(u16 *)(mario + 0x2c) == 74 || *(u16 *)(mario + 0x2c) == 75)
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }
    if (*(u16 *)(mario + 0x2c) == 71 || *(u16 *)(mario + 0x2c) == 72)
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }
    if (func_80176a10() != 0)
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }
    if (*(s32 *)(mario + 0x1c4) == 0)
    {
        *(f32 *)(mario + 0x138) = 0.0f;
        *(f32 *)(mario + 0x134) = 0.0f;
    }

    if (evtGetValue(entry, -89999989) == 0)
    {
        s32 lv = (s32)(7.0f * (*(f32 *)&entry->tempS[0] / 3.4f));
        if (lv > 6)
        {
            lv = 6;
        }
        if (*(s32 *)((u8 *)entry + 0x80) != lv)
        {
            spsndSFXOn(lbl_80d56e10[lv]);
            mapPlayAnimationLv(lbl_80d56df0[lv], 2, 0);
            *(s32 *)((u8 *)entry + 0x80) = lv;
        }

        if (*(f32 *)&entry->tempS[0] > 0.1f)
        {
            s32 a, b;
            mapCheckAnimation("hakoou_C", &a, &b);
            if (a == 1)
            {
                mapPlayAnimationLv("hakoou_C", 0, 0);
                spsndSFXOn("SFX_MAP_ELECTRO_BORN1");
            }
            else
            {
                mapSetPlayRate("hakoou_C", 1.5f * ((0.5f + *(f32 *)&entry->tempS[0]) / 3.4f));
            }
        }

        if (*(s32 *)((u8 *)entry + 0x80) > 0)
        {
            mapGrpFlagOff(0, "gaueg_before", 1);
            mapGrpFlagOn(0, "gaueg_after", 1);
        }
        else
        {
            mapGrpFlagOn(0, "gaueg_before", 1);
            mapGrpFlagOff(0, "gaueg_after", 1);
        }
    }

    if (*(f32 *)&entry->tempS[0] > 0.1f)
    {
        if (*(s32 *)((u8 *)entry + 0x84) == 0)
        {
            func_8009738c(0, 0.0f, 0.0f, 0.0f, 1.0f);
            func_800974e4();
            *(s32 *)((u8 *)entry + 0x84) = irand(100) + 30;
        }
        else
        {
            *(s32 *)((u8 *)entry + 0x84) -= 1;
        }
    }

    if (*(f32 *)&entry->tempS[0] > 0.1f)
    {
        evtSetValue(entry, -89999999, 1);
    }
    else
    {
        evtSetValue(entry, -89999999, 0);
    }

    return 0;
}

}
