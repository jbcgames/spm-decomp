#include <common.h>
#include <spm/mario.h>

extern "C" {

extern void marioChgMot(s32 nextMotionId);
extern void marioSetJumpPara(void);
extern void func_80176918(void);
extern void func_80131488(void);
extern f32 func_80118f80(void);
extern s32 func_801513a4(void);
extern f32 marioGameGetSpeedScale(void);
extern void func_80144bbc(f32, f32, f32, f32);
extern void func_801502bc(void);

#define MARIO_VEC_AT(mp, off) (*(Vec3 *)((u8 *)(mp) + (off)))

void func_80175bcc(MarioWork * mp);
void func_80175f00(MarioWork * mp);

void _mot_hit_rodata_dummy(void);
void _mot_hit_rodata_dummy(void) { marioChgPose("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"); }

void func_80175bcc(MarioWork * mp)
{
    MarioWork * mw;

    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags |= 0x80000;
        func_80176918();
        mp->unknown_0x44 = 2.0f;
        mp->subMotionId = 0;
        mp->unknown_0x368 = 0.0f;

        mw = marioGetPtr();
        mw->flags &= ~0x20000;
        mw->flags |= 0x10000;
        mw->miscFlags &= ~1;
        mw->airTimer = 0.0f;
        mw->jumpPeakAirTime = 0.0f;
        mw->hitObjs1[3] = mw->hitObjs1[2];
        func_80131488();
        marioSetJumpPara();
        MARIO_VEC_AT(mw, 0xf8) = mw->position;
        mw->lastGroundSpeed = mw->xzSpeed;
        if (mw->motionId == MOT_CROUCH)
        {
            mw->lastGroundSpeed = func_80118f80();
        }

        if (mp->dispDirectionCurrent >= 90.0f && mp->dispDirectionCurrent <= 270.0f)
        {
            mp->dispDirectionCurrent = 180.0f;
            mp->dispDirectionTarget = 180.0f;
        }
        else
        {
            mp->dispDirectionCurrent = 0.0f;
            mp->dispDirectionTarget = 0.0f;
        }

        if (mp->trigFlags & 0x40000)
        {
            marioChgPose("D_3");
        }
        else
        {
            marioChgPose("D_2");
        }

        mp->trigFlags &= ~0x40000;
        if (mp->airTimer == 0.0f)
        {
            MARIO_VEC_AT(mp, 0xd4) = mp->position;
        }

        mp->miscFlags |= 0x10000000;
        mp->trigFlags &= ~0x10000;
        mp->dispFlags |= 0x100;
        mp->flags |= 0x80;
        mp->miscFlags |= 0x20000000;
    }

    if (func_801513a4() != 0 && mp->unknown_0x368 < 60.0f)
    {
        mp->unknown_0x368 += marioGameGetSpeedScale();
        if (mp->unknown_0x368 >= 60.0f)
        {
            mp->miscFlags &= ~0x10000000;
        }
    }

    switch (mp->subMotionId)
    {
        case 0:
            mp->unknown_0x44 -= marioGameGetSpeedScale();
            if (mp->unknown_0x44 <= 0.0f)
            {
                mp->subMotionId = 10;
            }
            break;

        case 10:
            mp->airTimer += marioGameGetSpeedScale();
            if (mp->hitObjs1[2] != NULL)
            {
                mp->hitObjs1[3] = mp->hitObjs1[2];
                mp->airTimer = 0.0f;
                mp->xzSpeed /= 2.0f;
                mp->hitObjs1[2] = NULL;
                func_80144bbc(2.0f, -0.21f, 0.0f, 0.0f);
                mp->flags &= ~0x20000;
                mp->flags |= 0x10000;
                mp->subMotionId = 20;
                mp->flags |= 0x80;
            }
            break;

        case 20:
            mp->airTimer += marioGameGetSpeedScale();
            if (mp->hitObjs1[2] != NULL)
            {
                mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = 0.0f;
                mp->airTimer = 0.0f;
                if (!(mp->miscFlags & 0x40000))
                {
                    func_8012b018(2, 75.0f);
                }
                mp->miscFlags &= ~0x40000;
                if (mp->invincibilityTimer > 0.0f)
                {
                    mp->dispFlags |= 0x4000;
                }
                marioChgMot(MOT_STAY);
            }
            break;
    }
}

void func_80175f00(MarioWork * mp)
{
    mp->miscFlags &= ~0x30000000;
    mp->dispFlags &= ~0x100;
    func_801502bc();
    mp->flags &= ~0x80;
    mp->trigFlags &= ~0x10000;
    mp->miscFlags &= ~0x40000;
}

}
