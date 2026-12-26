#include <common.h>
#define PSMTXConcat _hdr_PSMTXConcat
#define PSMTXCopy _hdr_PSMTXCopy
#define PSMTXRotRad _hdr_PSMTXRotRad
#define PSMTXScale _hdr_PSMTXScale
#define PSMTXTrans _hdr_PSMTXTrans
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSMTXCopy
#undef PSMTXRotRad
#undef PSMTXScale
#undef PSMTXTrans
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_frame.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/framedrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXCopy(const Mtx34 src, Mtx34 dst);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXScale(Mtx34 m, f32 xS, f32 yS, f32 zS);
void PSMTXTrans(Mtx34 m, f32 xT, f32 yT, f32 zT);

void func_801299f8(void);
void func_801502bc(void);
void func_801528d4(void);
void func_80152900(s32);
f32 reviseAngle(f32 angle);

s32 func_800e8b48(EvtEntry * entry, bool isFirstCall);
s32 func_800e8be8(EvtEntry * entry, bool isFirstCall);
s32 func_800e8cd0(EvtEntry * entry, bool isFirstCall);
s32 func_800e8d0c(EvtEntry * entry, bool isFirstCall);
s32 func_800e8d98(EvtEntry * entry, bool isFirstCall);
s32 func_800e8e2c(EvtEntry * entry, bool isFirstCall);
s32 func_800e8e94(EvtEntry * entry, bool isFirstCall);
s32 func_800e8f4c(EvtEntry * entry, bool isFirstCall);
s32 func_800e902c(EvtEntry * entry, bool isFirstCall);
s32 func_800e90e4(EvtEntry * entry, bool isFirstCall);
s32 func_800e9178(EvtEntry * entry, bool isFirstCall);
}

typedef struct
{
    /* 0x00 */ s32 segmentIdx;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 axis;
    /* 0x0C */ s32 dir;
    /* 0x10 */ f32 targetAngle;
    /* 0x14 */ f32 offsetX;
    /* 0x18 */ f32 offsetY;
    /* 0x1C */ s32 rotCountX;
    /* 0x20 */ s32 rotCountY;
    /* 0x24 */ f32 savedMarioZ;
    /* 0x28 */ s32 cooldown;
    /* 0x2C */ s32 animPoseId;
    /* 0x30 */ s32 soundDelay;
} SpinDeviceWork;

s32 evt_frame_offscreen_draw_flag_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    if (on != 0)
    {
        ((FrameEntry * (*)(const char *)) func_80068254)(name)->flags |= 0x40;
    }
    else
    {
        ((FrameEntry * (*)(const char *)) func_80068254)(name)->flags &= ~0x40;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_frame_offscreen_entry(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    const char * animPoseName = (const char *) evtGetValue(entry, args[1]);
    const char * animDef = (const char *) evtGetValue(entry, args[2]);
    s32 x = evtGetValue(entry, args[3]);
    s32 y = evtGetValue(entry, args[4]);
    s32 w = evtGetValue(entry, args[5]);
    s32 h = evtGetValue(entry, args[6]);
    ((void (*)(const char *, const char *, const char *, f32, f32, f32, f32)) func_80068358)(
        instanceName, animPoseName, animDef, (f32) x, (f32) y, (f32) w, (f32) h);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_bind_offscreen(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    const char * offsName = (const char *) evtGetValue(entry, args[1]);
    void * cb = (void *) evtGetValue(entry, args[2]);
    ((void (*)(const char *, const char *)) func_800691c0)(instanceName, offsName);
    ((void (*)(const char *, void *)) func_80069284)(instanceName, cb);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_img_anim(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    const char * animDef = (const char *) evtGetValue(entry, args[1]);
    ((void (*)(const char *, const char *)) func_80069334)(instanceName, animDef);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_color(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    s32 r = evtGetValue(entry, args[1]);
    s32 g = evtGetValue(entry, args[2]);
    s32 b = evtGetValue(entry, args[3]);
    s32 a = evtGetValue(entry, args[4]);
    FrameEntry * frame = ((FrameEntry * (*)(const char *)) func_80068254)(instanceName);
    frame->color.r = (u8) r;
    frame->color.g = (u8) g;
    frame->color.b = (u8) b;
    frame->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 func_800e8b48(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    const char * instanceName = (const char *) evtGetValue(entry, args[1]);
    s32 flags = evtGetValue(entry, args[2]);
    FrameEntry * frame = ((FrameEntry * (*)(const char *)) func_80068254)(instanceName);
    if (on != 0)
    {
        frame->flags |= flags;
    }
    else
    {
        frame->flags &= ~flags;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e8be8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    const char * animPoseName = (const char *) evtGetValue(entry, args[1]);
    const char * animDef = (const char *) evtGetValue(entry, args[2]);
    f32 x = evtGetFloat(entry, args[3]);
    f32 y = evtGetFloat(entry, args[4]);
    f32 z = evtGetFloat(entry, args[5]);
    f32 scale = evtGetFloat(entry, args[6]);
    ((void (*)(const char *, const char *, const char *, Vec3, f32)) func_80068708)(
        instanceName, animPoseName, animDef, (Vec3) { x, y, z }, scale);
    return EVT_RET_CONTINUE;
}

s32 func_800e8cd0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    if (((bool (*)(const char *)) func_8006972c)(instanceName))
    {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e8d0c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    s32 speed = evtGetValue(entry, args[1]);
    f32 fspeed = (f32) speed;
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xe8) = fspeed;
    return EVT_RET_CONTINUE;
}

s32 func_800e8d98(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    s32 r = evtGetValue(entry, args[1]);
    s32 g = evtGetValue(entry, args[2]);
    s32 b = evtGetValue(entry, args[3]);
    s32 a = evtGetValue(entry, args[4]);
    u8 * p = (u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName);
    p[0xe4] = (u8) r;
    p[0xe5] = (u8) g;
    p[0xe6] = (u8) b;
    p[0xe7] = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 func_800e8e2c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    u32 lineWidth = (u32) evtGetValue(entry, args[1]);
    *(u32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xe0) = lineWidth;
    return EVT_RET_CONTINUE;
}

s32 func_800e8e94(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    f32 rx = evtGetFloat(entry, args[1]);
    f32 ry = evtGetFloat(entry, args[2]);
    f32 rz = evtGetFloat(entry, args[3]);
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xec) = rx;
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xf0) = ry;
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xf4) = rz;
    return EVT_RET_CONTINUE;
}

s32 func_800e8f4c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    f32 w = evtGetFloat(entry, args[4]);
    f32 h = evtGetFloat(entry, args[5]);
    ((void (*)(const char *, Vec3, f32, f32)) func_80068e60)(instanceName, (Vec3) { x, y, z }, w, h);
    return EVT_RET_CONTINUE;
}

s32 func_800e902c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    f32 rx = evtGetFloat(entry, args[1]);
    f32 ry = evtGetFloat(entry, args[2]);
    f32 rz = evtGetFloat(entry, args[3]);
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xb8) = rx;
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xbc) = ry;
    *(f32 *) ((u8 *) ((FrameEntry * (*)(const char *)) func_80068254)(instanceName) + 0xc0) = rz;
    return EVT_RET_CONTINUE;
}

s32 func_800e90e4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * instanceName = (const char *) evtGetValue(entry, args[0]);
    s32 r = evtGetValue(entry, args[1]);
    s32 g = evtGetValue(entry, args[2]);
    s32 b = evtGetValue(entry, args[3]);
    s32 a = evtGetValue(entry, args[4]);
    FrameEntry * frame = ((FrameEntry * (*)(const char *)) func_80068254)(instanceName);
    frame->color.r = (u8) r;
    frame->color.g = (u8) g;
    frame->color.b = (u8) b;
    frame->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 func_800e9178(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 arg0 = evtGetValue(entry, args[0]);
    const char * startSeg = (const char *) evtGetValue(entry, args[1]);
    const char ** segArray = (const char **) evtGetValue(entry, args[2]);

    if (isFirstCall)
    {
        SpinDeviceWork * wp = (SpinDeviceWork *) __memAlloc(1, sizeof(SpinDeviceWork));
        entry->tempS[0] = (s32) wp;
        memset(wp, 0, sizeof(SpinDeviceWork));
        wp->animPoseId = animPoseEntry("p_b_st", 0);
    }

    SpinDeviceWork * wp = (SpinDeviceWork *) entry->tempS[0];
    MarioWork * mp = marioGetPtr();
    FrameEntry * startFrame = ((FrameEntry * (*)(const char *)) func_80068254)(startSeg);
    FrameEntry * frame = ((FrameEntry * (*)(const char *)) func_80068254)(segArray[wp->segmentIdx]);

    switch (wp->state)
    {
        case 0:
            wp->segmentIdx = 0;
            wp->rotCountX = 0;
            wp->rotCountY = 0;
            wp->axis = (frame->length > frame->height);
            wp->state = 1;
            break;

        case 1:
        {
            if (mp->dispFlags & 0x40)
            {
                wp->cooldown = 5;
            }
            if (camCheck3d(mp->camId) || !((bool (*)(void)) func_8014701c)() ||
                (*(u32 *) ((u8 *) mp + 4) & 0x00800000))
            {
                break;
            }
            if (mp->motionId != 0 && mp->motionId != 1 && mp->motionId != 2)
            {
                break;
            }
            if (wp->cooldown != 0)
            {
                wp->cooldown--;
                break;
            }
            if (arg0 != 0 && evtGetValue(entry, 0xf5de0180) < 0x20)
            {
                break;
            }
            if (fabsf(mp->position.x - *(f32 *) ((u8 *) startFrame + 0xc4)) < startFrame->length / 2.0f)
            {
                if (fabsf((*(f32 *) ((u8 *) mp + 0x198) / 2.0f + mp->position.y) -
                          *(f32 *) ((u8 *) startFrame + 0xc8)) < startFrame->height / 2.0f)
                {
                if (wp->axis == 0)
                {
                    f32 rot = fabsf((f32) fmod(*(f32 *) ((u8 *) frame + 0xb8), 360.0));
                    if (rot < 5.0f || rot > 355.0f)
                    {
                        wp->state = 2;
                        wp->dir = 0;
                    }
                    else if (rot > 175.0f && rot < 185.0f)
                    {
                        wp->state = 2;
                        wp->dir = 1;
                    }
                }
                else
                {
                    f32 rot = fabsf((f32) fmod(*(f32 *) ((u8 *) frame + 0xbc), 360.0));
                    if (rot < 5.0f || rot > 355.0f)
                    {
                        wp->state = 2;
                        wp->dir = 0;
                    }
                    else if (rot > 175.0f && rot < 185.0f)
                    {
                        wp->state = 2;
                        wp->dir = 1;
                    }
                }

                if (wp->state == 2 && marioCtrlOnChk())
                {
                    marioDropCatch();
                    marioCtrlOff();
                    marioChgMot(MOT_STAY);
                    func_801299f8();
                    marioPaperOn("p_b_st");
                    marioChgPaper("PM_Y_1A");
                    marioPaperLightOff();
                    func_801502bc();
                    mp->dispFlags |= 1;
                    func_80152900(10);
                    mp->dispFlags |= 0x2000;
                    camGetPtr(CAM_ID_2D)->flag |= 0x4000;
                    wp->savedMarioZ = mp->position.z;
                    mp->position.z = *(f32 *) ((u8 *) startFrame + 0xcc);
                }
            }
            }
            break;
        }

        case 2:
        {
            wp->offsetX = mp->position.x - *(f32 *) ((u8 *) frame + 0xc4);
            wp->offsetY = mp->position.y - *(f32 *) ((u8 *) frame + 0xc8);
            wp->targetAngle = (wp->axis == 0) ? *(f32 *) ((u8 *) frame + 0xb8) : *(f32 *) ((u8 *) frame + 0xbc);
            wp->soundDelay = 10;
            wp->state = 3;

            if (wp->offsetY > 0.0f)
            {
                f32 a = 25.0f * (((s32) wp->offsetY + 24) / 25);
                f32 b = 25.0f * ((s32) wp->offsetY / 25);
                if (fabs(wp->offsetY - a) < fabs(wp->offsetY - b))
                {
                    wp->offsetY = a;
                }
                else
                {
                    wp->offsetY = b;
                }
            }
            else
            {
                f32 a = 25.0f * (((s32) wp->offsetY - 24) / 25);
                f32 b = 25.0f * ((s32) wp->offsetY / 25);
                if (fabs(wp->offsetY - a) < fabs(wp->offsetY - b))
                {
                    wp->offsetY = a;
                }
                else
                {
                    wp->offsetY = b;
                }
            }

            if (wp->targetAngle > 0.0f)
            {
                f32 a = 180.0f * (((s32) wp->targetAngle + 179) / 180);
                f32 b = 180.0f * ((s32) wp->targetAngle / 180);
                if (fabs(wp->targetAngle - a) < fabs(wp->targetAngle - b))
                {
                    wp->targetAngle = a;
                }
                else
                {
                    wp->targetAngle = b;
                }
            }
            else
            {
                f32 a = 180.0f * (((s32) wp->targetAngle - 179) / 180);
                f32 b = 180.0f * ((s32) wp->targetAngle / 180);
                if (fabs(wp->targetAngle - a) < fabs(wp->targetAngle - b))
                {
                    wp->targetAngle = a;
                }
                else
                {
                    wp->targetAngle = b;
                }
            }

            spsndSFXOn_3D("SFX_EVT_LIFT1", &mp->position);
            // fallthrough
        }

        case 3:
        {
            Mtx34 m2;
            Mtx34 m1;
            Mtx34 m3;
            PSMTXTrans(m2, *(f32 *) ((u8 *) frame + 0xc4), *(f32 *) ((u8 *) frame + 0xc8), *(f32 *) ((u8 *) frame + 0xcc));

            f32 addX = (wp->axis == 0 && wp->dir == 1) ? 180.0f : 0.0f;
            PSMTXRotRad(m1, 'x', 0.01745329238474369f * (*(f32 *) ((u8 *) frame + 0xb8) + addX));
            PSMTXConcat(m2, m1, m2);

            f32 addY = (wp->axis != 0 && wp->dir == 1) ? 180.0f : 0.0f;
            PSMTXRotRad(m1, 'y', 0.01745329238474369f * (*(f32 *) ((u8 *) frame + 0xbc) + addY));
            PSMTXConcat(m2, m1, m2);

            PSMTXTrans(m1, wp->offsetX, wp->offsetY, 0.0f);
            PSMTXConcat(m2, m1, m2);

            if (wp->rotCountX % 2 != 0)
            {
                PSMTXRotRad(m1, 'x', 0.01745329238474369f * (180.0f * wp->rotCountX));
                PSMTXConcat(m2, m1, m2);
            }
            if (wp->rotCountY % 2 != 0)
            {
                PSMTXRotRad(m1, 'y', 0.01745329238474369f * (180.0f * wp->rotCountY));
                PSMTXConcat(m2, m1, m2);
            }

            PSMTXRotRad(m1, 'y', 0.01745329238474369f * *(f32 *) ((u8 *) mp + 0x184));
            PSMTXConcat(m2, m1, m2);

            f32 sc = marioGetScale();
            PSMTXScale(m3, mp->scale.x * sc, mp->scale.y * sc, mp->scale.z * sc);
            PSMTXConcat(m2, m3, m2);

            mp->dispFlags |= 0x40;
            PSMTXCopy(m2, *(Mtx34 *) ((u8 *) mp + 0x130c));
            mp->position.x = m2[0][3];
            mp->position.y = m2[1][3];
            mp->position.z = m2[2][3];

            if (wp->soundDelay != 0)
            {
                wp->soundDelay--;
                break;
            }

            f32 cur = (wp->axis == 0) ? *(f32 *) ((u8 *) frame + 0xb8) : *(f32 *) ((u8 *) frame + 0xbc);
            f32 curAbs = fabsf(cur);
            f32 tgtAbs = fabsf(wp->targetAngle);
            while (curAbs < tgtAbs)
            {
                curAbs += 360.0f;
            }
            if (fabsf(curAbs - tgtAbs) >= 180.0f)
            {
                if (wp->axis == 0)
                {
                    wp->rotCountX++;
                }
                else
                {
                    wp->rotCountY++;
                }
                if (segArray[++wp->segmentIdx] == NULL)
                {
                    if (!marioCtrlOnChk())
                    {
                        marioCtrlOn();
                        marioPaperOff();
                        mp->dispFlags &= ~1;
                        func_801528d4();
                        mp->dispFlags &= ~0x2000;
                        camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                        mp->position.z = wp->savedMarioZ;
                    }
                    if (wp->rotCountY & 1)
                    {
                        mp->dispDirectionCurrent = reviseAngle(180.0f + mp->dispDirectionCurrent);
                        func_801502bc();
                    }
                    mp->dispFlags &= ~0x40;
                    wp->state = 0;
                    wp->segmentIdx = 0;
                }
                else
                {
                    FrameEntry * nextFrame = ((FrameEntry * (*)(const char *)) func_80068254)(segArray[wp->segmentIdx]);
                    wp->axis = (nextFrame->length > nextFrame->height);
                    wp->dir = 1 - wp->dir;
                    wp->state = 2;
                }
            }
            break;
        }
    }

    return EVT_RET_BLOCK_WEAK;
}
