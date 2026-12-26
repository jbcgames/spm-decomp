#include <common.h>
#include <msl/string.h>
#define func_801468c8 _hdr_func_801468c8
#define func_801513a4 _hdr_func_801513a4
#define func_80148c28 _hdr_func_80148c28
#define func_80121e18 _hdr_func_80121e18
#define func_80144bbc _hdr_func_80144bbc
#define func_80152000 _hdr_func_80152000
#define func_801522f4 _hdr_func_801522f4
#define marioSetFallPara _hdr_marioSetFallPara
#include <spm/mario.h>
#undef func_801468c8
#undef func_801513a4
#undef func_80148c28
#undef func_80121e18
#undef func_80144bbc
#undef func_80152000
#undef func_801522f4
#undef marioSetFallPara
#include <spm/mario_pouch.h>
#include <spm/system.h>
#define spsndSFXOn_3D _hdr_spsndSFXOn_3D
#include <spm/spmario_snd.h>
#undef spsndSFXOn_3D

extern "C" {

s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
void marioChgMot(s32 nextMotionId);
f32 marioGameGetSpeedScale(void);
void marioSetFallPara(void);
s32 func_801468c8(void);
s32 func_801513a4(void);
void func_80148c28(MarioWork * mp, s32 param_2, s32 param_3);
s32 func_80121e18(void * hitObj);
void func_80144bbc(f32 a, f32 b, f32 c, f32 d);
s32 func_80152000(void);
void func_801522f4(void);

#define MARIO_F32(mp, off) (*(f32 *) ((u8 *) (mp) + (off)))
#define MARIO_PTR(mp, off) (*(void **) ((u8 *) (mp) + (off)))
#define MARIO_VEC(mp, off) (*(Vec3 *) ((u8 *) (mp) + (off)))

static const char * lbl_80428518[4] = {
    "SFX_P_V_PEACH_KASA1",
    "SFX_P_V_PEACH_KASA2",
    "SFX_P_V_PEACH_KASA3",
    "SFX_P_V_PEACH_KASA4",
};

void func_80175f68(void);
void func_80176008(MarioWork * mp);
void func_80176394(MarioWork * mp);
void func_801763d0(void);

#pragma dont_inline on
void func_80175f68(void)
{
    MarioWork * mp = marioGetPtr();
    s32 r = irand(10000);
    if (!pouchCheckPixlSelected(0xE5))
    {
        s32 idx;
        if (r < 2500)
        {
            idx = 0;
        }
        else if (r < 5000)
        {
            idx = 1;
        }
        else
        {
            idx = (r < 7500) ? 2 : 3;
        }
        spsndSFXOn_3D(lbl_80428518[idx], &mp->position);
    }
}
#pragma dont_inline reset

void _mot_peach_float_rodata_dummy(void);
void _mot_peach_float_rodata_dummy(void) { marioChgPose("BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB"); }

void func_80176008(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        Vec3 zero1 = { 0.0f, 0.0f, 0.0f };
        Vec3 zero2 = { 0.0f, 0.0f, 0.0f };
        MARIO_VEC(mp, 0xB0) = zero1;
        MARIO_VEC(mp, 0xA4) = zero2;
        mp->subMotionId = 0;
        MARIO_F32(mp, 0x50) = 0.0f;
        MARIO_F32(mp, 0x37C) = 0.0f;
        mp->unknown_0x44 = 6.0f;
        if (mp->posLockTimer <= 0.0f)
        {
            marioChgPose("J_2A");
            spsndSFXOn_3D("SFX_P_PEACH_FLOAT1", &mp->position);
        }
        mp->miscFlags |= 0x20000000;
        return;
    }

    if (mp->posLockTimer > 0.0f)
    {
        return;
    }

    if (func_801468c8() != 0)
    {
        return;
    }

    if (marioChkKey() != 0 && marioCtrlOnChk() != 0 && (mp->flags & 0x10) == 0)
    {
        func_80148c28(mp, (func_801513a4() != 0) ? 2 : 1, 1);
    }

    if (mp->subMotionId < 30 && MARIO_PTR(mp, 0x1C4) != NULL)
    {
        if (strcmp((const char *) MARIO_PTR(mp, 0x1C), "J_2C") == 0)
        {
            mp->subMotionId = 31;
        }
        else
        {
            mp->subMotionId = 30;
        }
    }

    if (MARIO_PTR(mp, 0x1C4) != NULL && func_80121e18(MARIO_PTR(mp, 0x1C4)) == 2)
    {
        marioChgMot(0x19);
        return;
    }

    switch (mp->subMotionId)
    {
        case 0:
            mp->unknown_0x44 -= marioGameGetSpeedScale();
            if (mp->unknown_0x44 > 0.0f)
            {
                break;
            }
            func_80175f68();
            mp->flags &= ~0xF0000;
            mp->miscFlags &= ~1;
            func_80144bbc(-0.02f, -0.013f, 0.0f, 0.0f);
            mp->flags |= 0x20000;
            marioChgPose("J_2B");
            mp->subMotionId = 10;
            mp->unknown_0x44 = 0.0f;
            break;

        case 10:
        {
            f32 prev = mp->unknown_0x44;
            mp->unknown_0x44 += marioGameGetSpeedScale();
            if (mp->unknown_0x44 >= 80.0f)
            {
                mp->unknown_0x44 -= 80.0f;
            }
            if ((prev < 1.0f && mp->unknown_0x44 >= 1.0f) ||
                (prev < 41.0f && mp->unknown_0x44 >= 41.0f))
            {
                spsndSFXOn_3D("SFX_P_PEACH_FLOAT2", &mp->position);
            }
            if (func_80152000() == 0)
            {
                marioChgPose("J_2C");
                mp->subMotionId = 20;
            }
            break;
        }

        case 20:
            if (marioIsAnimFinished() != 0)
            {
                marioChgMot(0xA);
                marioSetFallPara();
            }
            break;

        case 30:
            marioChgPose("J_2D");
            mp->subMotionId++;
            break;

        case 31:
            if (marioIsAnimFinished() != 0)
            {
                if (MARIO_F32(mp, 0x3D0) <= 0.0f)
                {
                    marioChgMot(0);
                }
                else
                {
                    marioChgMot(1);
                }
            }
            break;
    }
}

void func_80176394(MarioWork * mp)
{
    if (MARIO_PTR(mp, 0x1C4) == NULL)
    {
        MARIO_F32(mp, 0x148C) = 12.0f;
    }
    mp->miscFlags &= ~0x20000000;
    MARIO_F32(mp, 0x90) = 0.0f;
    if (mp->subMotionId < 20)
    {
        func_801522f4();
    }
}

void func_801763d0(void)
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == 0x4A && (mp->trigFlags & 1) == 0)
    {
        if (mp->subMotionId <= 10)
        {
            if (mp->subMotionId == 0)
            {
                mp->flags &= ~0xF0000;
                mp->miscFlags &= ~1;
                func_80144bbc(-0.02f, -0.013f, 0.0f, 0.0f);
                mp->flags |= 0x20000;
            }
            marioChgPose("J_2B");
            mp->subMotionId = 10;
            mp->unknown_0x44 = 0.0f;
        }
        else if (mp->subMotionId == 20)
        {
            marioChgMot(0xA);
            marioSetFallPara();
        }
        else
        {
            marioChgMot(0);
        }
    }
}

}
