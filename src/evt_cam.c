#include <common.h>
#define PSVECDistance _hdr_PSVECDistance
#define PSVECScale _hdr_PSVECScale
#define PSVECAdd _hdr_PSVECAdd
#include <wii/mtx.h>
#undef PSVECDistance
#undef PSVECScale
#undef PSVECAdd
#include <spm/camdrv.h>
#include <spm/evt_cam.h>
#include <spm/evt_door.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {
f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
void PSVECScale(const Vec3 * src, Vec3 * dst, f32 scale);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void func_800531a0(void);
void func_80053214(void);
void func_800532a8(void);
void func_8005333c(void);
void func_80053384(void);
void func_800533cc(s32, Vec3 *, Vec3 *, Vec3 *);
void func_800547a0(void);
f32 func_80150688(f32);
void spsndSFXOn(const char * name);

typedef struct
{
    u8 pad[0x18];
    f32 unk18;
    f32 unk1c;
} UnkCam80407d88;
extern UnkCam80407d88 lbl_80407d88[2];
}

#define CAM_KEEP_VAL (-270000000)

s32 evt_cam_flag_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    s32 camId = evtGetValue(entry, args[1]);
    u32 flag = (u32) args[2];
    if (on != 0)
    {
        camGetPtr(camId)->flag |= flag;
    }
    else
    {
        camGetPtr(camId)->flag &= ~flag;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_cam_get_at(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    CamEntry * cp = camGetPtr(evtGetValue(entry, args[0]));
    evtSetFloat(entry, args[1], cp->target.x);
    evtSetFloat(entry, args[2], cp->target.y);
    evtSetFloat(entry, args[3], cp->target.z);
    return EVT_RET_CONTINUE;
}

s32 evt_cam_get_pos(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    CamEntry * cp = camGetPtr(evtGetValue(entry, args[0]));
    evtSetFloat(entry, args[1], cp->pos.x);
    evtSetFloat(entry, args[2], cp->pos.y);
    evtSetFloat(entry, args[3], cp->pos.z);
    return EVT_RET_CONTINUE;
}

s32 evt_cam_shake(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 camId = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    s32 frames = evtGetValue(entry, args[4]);
    s32 type = evtGetValue(entry, args[5]);

    if (isFirstCall)
    {
        if (type == 0)
        {
            ((void (*)(s32, f32, f32, f32, s32)) func_80058700)(camId, x, y, z, frames);
        }
        else
        {
            ((void (*)(s32, f32, f32, f32, s32)) func_800587a0)(camId, x, y, z, frames);
        }
    }

    if (((bool (*)(s32)) func_80058800)(camId))
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_cam3d_evt_zoom_in(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 projType = args[0];
    EvtVar arg1 = args[1];
    f32 p1 = evtGetFloat(entry, arg1);
    EvtVar arg2 = args[2];
    f32 p2 = evtGetFloat(entry, arg2);
    EvtVar arg3 = args[3];
    f32 p3 = evtGetFloat(entry, arg3);
    EvtVar arg4 = args[4];
    f32 p4 = evtGetFloat(entry, arg4);
    EvtVar arg5 = args[5];
    f32 p5 = evtGetFloat(entry, arg5);
    EvtVar arg6 = args[6];
    f32 p6 = evtGetFloat(entry, arg6);
    s32 v7 = evtGetValue(entry, args[7]);
    s32 v8 = evtGetValue(entry, args[8]);

    CamEntry * cp = camGetPtr(CAM_ID_3D);
    cp->zoomStartPos = cp->pos;
    cp->zoomStartTarget = cp->target;
    cp->zoomDestPos = cp->pos;
    cp->zoomDestTarget = cp->target;

    if (arg1 != CAM_KEEP_VAL)
    {
        cp->zoomDestPos.x = p1;
    }
    if (arg2 != CAM_KEEP_VAL)
    {
        cp->zoomDestPos.y = p2;
    }
    if (arg3 != CAM_KEEP_VAL)
    {
        cp->zoomDestPos.z = p3;
    }
    if (arg4 != CAM_KEEP_VAL)
    {
        cp->zoomDestTarget.x = p4;
    }
    if (arg5 != CAM_KEEP_VAL)
    {
        cp->zoomDestTarget.y = p5;
    }
    if (arg6 != CAM_KEEP_VAL)
    {
        cp->zoomDestTarget.z = p6;
    }

    cp->zoomStartTime = gp->time;
    *(s32 *) ((u8 *) cp + 0x248) = v7;
    *(s32 *) ((u8 *) cp + 0x24c) = v8;
    *(s32 *) ((u8 *) cp + 0xe4) = 0;
    cp->cameraMode = 2;
    *(s32 *) ((u8 *) cp + 0x250) = 0;
    if (projType == -1)
    {
        *(s32 *) ((u8 *) cp + 0x208) = cp->projectionType;
    }
    else
    {
        *(s32 *) ((u8 *) cp + 0x208) = projType;
    }

    if ((camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) && arg6 != CAM_KEEP_VAL && arg3 != CAM_KEEP_VAL &&
        !(cp->flag & 0x20000000) && !(((s32 (*)(void)) func_800e1040)() & 1))
    {
        f32 dist = PSVECDistance(&cp->zoomDestPos, &cp->zoomDestTarget);
        Vec3 dir;
        PSVECSubtract(&cp->zoomDestPos, &cp->zoomDestTarget, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 0.84f * dist);
        PSVECAdd(&cp->zoomDestTarget, &dir, &cp->zoomDestPos);
    }

    return EVT_RET_CONTINUE;
}

s32 func_800e01f8(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    CamEntry * cp = camGetPtr(CAM_ID_3D);
    cp->zoomStartPos = cp->pos;
    cp->zoomStartTarget = cp->target;
    cp->zoomDestPos = cp->pos;
    cp->zoomDestTarget = cp->target;
    cp->zoomStartTime = gp->time;
    *(s32 *) ((u8 *) cp + 0x248) = 0;
    *(s32 *) ((u8 *) cp + 0x24c) = 11;
    *(s32 *) ((u8 *) cp + 0xe4) = 0;
    cp->cameraMode = 2;
    *(s32 *) ((u8 *) cp + 0x250) = 0;
    *(s32 *) ((u8 *) cp + 0x208) = cp->projectionType;
    return EVT_RET_CONTINUE;
}

s32 func_800e02bc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 v0 = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    CamEntry * cp = camGetPtr(CAM_ID_3D);
    Vec3 out2;
    Vec3 out1;
    Vec3 in = { x, y, z };
    func_800533cc(v0, &in, &out1, &out2);
    cp->zoomStartPos = out1;
    cp->zoomStartTarget = out2;
    cp->zoomDestPos = out1;
    cp->zoomDestTarget = out2;
    cp->zoomStartTime = gp->time;
    *(s32 *) ((u8 *) cp + 0x248) = 0;
    *(s32 *) ((u8 *) cp + 0x24c) = 11;
    *(s32 *) ((u8 *) cp + 0xe4) = 0;
    cp->cameraMode = 2;
    *(s32 *) ((u8 *) cp + 0x250) = 0;
    *(s32 *) ((u8 *) cp + 0x208) = cp->projectionType;
    return EVT_RET_CONTINUE;
}

s32 evt_cam_zoom_to_coords(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 v0 = evtGetValue(entry, args[0]);
    s32 v1 = evtGetValue(entry, args[1]);
    CamEntry * cp = camGetPtr(CAM_ID_3D);
    if (cp->cameraMode == 2)
    {
        cp->zoomStartPos = cp->pos;
        cp->zoomStartTarget = cp->target;
        cp->zoomStartTime = gp->time;
        *(s32 *) ((u8 *) cp + 0x248) = v0;
        *(s32 *) ((u8 *) cp + 0x24c) = v1;
        *(s32 *) ((u8 *) cp + 0xe4) = 0;
        cp->cameraMode = 2;
        *(s32 *) ((u8 *) cp + 0x250) = 1;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_cam_look_at_door(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    MarioWork * mp = marioGetPtr();
    CamEntry * cp = camGetPtr(CAM_ID_3D);
    s32 wait = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);

    if (isFirstCall)
    {
        entry->tempS[0] = 0;
        if (!camCheck3d(mp->camId))
        {
            if (on != 0)
            {
                ((void (*)(s32, s32)) func_80058404)(mp->camId, 0);
            }
            else
            {
                return EVT_RET_CONTINUE;
            }
        }
        else if (on == 0)
        {
            if ((mp->dispFlags & 0x80000000) && strcmp(gp->mapName, "mac_03") != 0)
            {
                if (evtDoorGetActiveDoorDesc() == NULL)
                {
                    Vec3 v = *(Vec3 *) &camGetPtr(mp->camId)->viewMtx[2][0];
                    if (v.x > 0.0f)
                    {
                        entry->tempS[0] = 2;
                    }
                    else
                    {
                        entry->tempS[0] = 1;
                    }
                }
                else
                {
                    Vec3 v = *(Vec3 *) &camGetPtr(mp->camId)->viewMtx[2][0];
                    if (v.z > 0.0f)
                    {
                        entry->tempS[0] = 2;
                    }
                    else
                    {
                        entry->tempS[0] = 1;
                    }
                }
            }
            ((void (*)(s32, s32)) func_80058404)(mp->camId, 1);
        }
        else
        {
            return EVT_RET_CONTINUE;
        }

        if (on != 0)
        {
            spsndSFXOn("SFX_SYS_3D1");
        }
        else
        {
            spsndSFXOn("SFX_SYS_2D1");
        }
    }

    if (wait == 0 || *(s32 *) ((u8 *) cp + 0xe4) >= *(s32 *) ((u8 *) cp + 0xe0))
    {
        if (entry->tempS[0] == 1)
        {
            *(f32 *) ((u8 *) mp + 0x184) = 180.0f;
            mp->directionView = func_80150688(180.0f);
            mp->directionWorld = mp->directionView;
        }
        else if (entry->tempS[0] == 2)
        {
            *(f32 *) ((u8 *) mp + 0x184) = 0.0f;
            mp->directionView = func_80150688(0.0f);
            mp->directionWorld = mp->directionView;
        }

        return EVT_RET_CONTINUE;
    }

    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e0720(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    CamEntry * cp = camGetPtr(CAM_ID_3D);
    if (type == 0)
    {
        if (*(f32 *) ((u8 *) cp + 0xec) > val)
        {
            return EVT_RET_CONTINUE;
        }
    }
    else
    {
        if (*(f32 *) ((u8 *) cp + 0xe8) > val)
        {
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800e07bc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    CamEntry * cp = camGetPtr(marioGetPtr()->camId);
    cp->flag |= 0x10;
    *(Vec3 *) ((u8 *) cp + 0x100) = (Vec3) { x, y, z };
    *(f32 *) ((u8 *) cp + 0x10c) = y;
    return EVT_RET_CONTINUE;
}

s32 func_800e0890(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 camId = evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    *(s32 *) ((u8 *) camGetPtr(camId) + 0x25c) = val;
    return EVT_RET_CONTINUE;
}

s32 func_800e08f8(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    if (((bool (*)(void)) func_800583b4)())
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e092c(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    CamEntry * cp = camGetPtr(mp->camId);
    func_800531a0();
    func_800547a0();
    *(f32 *) ((u8 *) cp + 0x100) = mp->position.x;
    f32 y = mp->position.y;
    *(f32 *) ((u8 *) cp + 0x104) = y;
    *(f32 *) ((u8 *) cp + 0x108) = mp->position.z;
    *(f32 *) ((u8 *) cp + 0x10c) = y;
    return EVT_RET_CONTINUE;
}

s32 evt_cam_check_dimension(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0)
    {
        evtSetValue(entry, args[1], camCheck3d(CAM_ID_3D));
    }
    else
    {
        evtSetValue(entry, args[1], !camCheck3d(CAM_ID_3D));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0a14(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
    {
        evtSetValue(entry, args[0], 1);
    }
    else
    {
        evtSetValue(entry, args[0], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0a84(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 no = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    SPM_ASSERT_(0x1c3, no == 0 || no == 1, "おかしい");
    lbl_80407d88[no].unk18 = x;
    lbl_80407d88[no].unk1c = y;
    return EVT_RET_CONTINUE;
}

s32 func_800e0b58(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    if (((bool (*)(void)) func_8005881c)())
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0b8c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    ((void (*)(f32)) func_80058840)(evtGetFloat(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e0bbc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 v0 = evtGetValue(entry, args[0]);
    s32 v1 = evtGetValue(entry, args[1]);
    if (v1 != 0)
    {
        if (v0 != 0)
        {
            func_80053214();
        }
        else
        {
            func_800532a8();
        }
    }
    else
    {
        if (v0 != 0)
        {
            func_8005333c();
        }
        else
        {
            func_80053384();
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e0c40(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    CamEntry * cp = camGetPtr(marioGetPtr()->camId);
    if (seqGetSeq() != SEQ_GAME)
    {
        return EVT_RET_CONTINUE;
    }
    if (cp->projectionType != 1)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}
