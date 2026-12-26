#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evt_msg.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/msgdrv.h>
#include <spm/pausewin.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <msl/math.h>
#include <msl/stdio.h>

typedef struct LevelUpWindowWork {
    u16 unk_0;
    u16 unk_2;
    EffEntry * eff;
    s32 state;
    s32 pausewinId;
    s32 hpGain;
    s32 atkGain;
    s32 alpha;
    s32 sfxId;
} LevelUpWindowWork;

extern LevelUpWindowWork * lbl_805ae0d8;
static s32 lbl_805ae928;

extern "C" {

s32 animPoseGetFlagF0(s32 animPoseId);
void func_800abf3c(void);
s32 func_800abfe4(EffEntry * entry);
void func_801528d4(void);
void func_80152900(s32);
s32 func_80182a74(void);

void func_80180cd0(void);
void func_80180cf0(PausewinEntry * win);
void func_80180e2c(PausewinEntry * win);
void func_80180f6c(s32 cameraId, void * param);
void func_80181248(void);
s32 func_801817b8(void);
f32 func_801818e8(void);

void func_80180cd0(void) {
    lbl_805ae0d8->state = 0;
    lbl_805ae0d8->unk_0 = 0;
    lbl_805ae0d8->alpha = 0;
}

void func_80180cf0(PausewinEntry * win) {
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    char buf[256];
    f32 width;
    f32 maxWidth;

    sprintf(buf, msgSearch("level_up_00"), lbl_805ae0d8->hpGain);
    ((void (*)(char *, s32))evtMsgFmtInt)(buf, lbl_805ae0d8->hpGain);
    width = (f32)FontGetMessageWidth(buf);
    maxWidth = win->width - 10.0f;
    if (width > maxWidth) {
        PSMTXScale(scaleMtx, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(transMtx, (win->width - width) / 2.0f + win->pos.x, win->pos.y - 2.0f, 0.0f);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)win->alpha);
    FontDrawMessageMtx(transMtx, buf);
}

void func_80180e2c(PausewinEntry * win) {
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    char buf[256];
    f32 width;
    f32 maxWidth;

    sprintf(buf, msgSearch("level_up_01"), lbl_805ae0d8->atkGain);
    ((void (*)(char *, s32))evtMsgFmtInt)(buf, lbl_805ae0d8->atkGain);
    width = (f32)FontGetMessageWidth(buf);
    maxWidth = win->width - 10.0f;
    if (width > maxWidth) {
        PSMTXScale(scaleMtx, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(transMtx, (win->width - width) / 2.0f + win->pos.x, win->pos.y - 2.0f, 0.0f);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)win->alpha);
    FontDrawMessageMtx(transMtx, buf);
}

void func_80180f6c(s32 cameraId, void * param) {
    (void)param;
    Mtx34 mtx;
    GXColor colors[5];
    s32 flags[5];
    Vec3 savedPos;
    MarioWork * mario;
    CamEntry * cam2d;
    f32 w;
    f32 h;
    s32 i;

    mario = marioGetPtr();
    PSMTXIdentity(mtx);
    cam2d = camGetPtr(CAM_ID_2D);
    h = (f32)gp->framebufferHeight;
    w = h * cam2d->aspect;
    GXSetProjection(cam2d->projMtx, cam2d->projectionType);
    gxsubInit_Cam(cam2d);

    {
        GXColor col = (GXColor){ 0xFF, 0xFF, 0xFF, (u8)lbl_805ae0d8->alpha };
        gxsubDrawQuadMtx(mtx, w, h, &col);
    }

    if (!(mario->dispFlags & 0x01000000)) {
        CamEntry * cam = camGetPtr(cameraId);
        GXSetProjection(cam->projMtx, cam->projectionType);

        for (i = 0; i < 5; i++) {
            if (mario->animPoseIds[i] != -1) {
                colors[i] = animPoseGetMaterialEvtColor(mario->animPoseIds[i]);
                flags[i] = animPoseGetFlagF0(mario->animPoseIds[i]);
                animPoseSetMaterialEvtColor(mario->animPoseIds[i],
                    (GXColor){ 0, 0, 0, (u8)((lbl_805ae0d8->alpha * 80) / 255) });
                ((void (*)(s32, s32))animPoseSetFlagF0On)(mario->animPoseIds[i], 0x2000);
            }
        }

        Vec3 * pos = (Vec3 *)(mario->unknown_0x68 + (0x8c - 0x68));
        f32 rad = 0.017453292f * *(f32 *)(mario->unknown_0x16c + (0x170 - 0x16c));
        savedPos = *pos;

        pos->x += 3.0f * (f32)cos(rad);
        pos->y += -3.0f;
        pos->z += 3.0f * (f32)sin(0.017453292f * *(f32 *)(mario->unknown_0x16c + (0x170 - 0x16c)));
        ((void (*)(MarioWork *))func_801289bc)(mario);
        *pos = savedPos;

        for (i = 0; i < 5; i++) {
            if (mario->animPoseIds[i] != -1) {
                animPoseSetMaterialEvtColor(mario->animPoseIds[i], colors[i]);
                ((void (*)(s32, s32))animPoseSetFlagF0Off)(mario->animPoseIds[i], 0x2000);
                ((void (*)(s32, s32))animPoseSetFlagF0On)(mario->animPoseIds[i], flags[i]);
            }
        }
    }
}

void func_80181248(void) {
    MarioWork * mario = marioGetPtr();
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i;

    switch (lbl_805ae0d8->state) {
        case 0:
            if (!fadeIsFinish()) {
                break;
            }
            if (seqGetSeq() != SEQ_GAME) {
                break;
            }
            if (marioKeyOffChk() || marioCtrlOffChk()) {
                break;
            }
            if (acIsRunning()) {
                break;
            }
            if (mario->motionId == 0x49 || mario->motionId == 0x48 || mario->motionId == 0x47 ||
                mario->motionId == 0x2c || mario->motionId == 0x2d || mario->motionId == 0x23 ||
                mario->motionId == 0x26 || mario->motionId == 0x19 || mario->motionId == 0x18 ||
                mario->motionId == 0x1e) {
                break;
            }
            if (func_80182a74()) {
                break;
            }
            if (pouchGetLevel() >= 99) {
                break;
            }
            if (pouch->xp < pouchGetNextLevelXp()) {
                break;
            }

            spmarioSystemLevel(2);
            marioKeyOff();
            marioCtrlOff();
            camGetPtr(mario->camId)->flag |= 0x800;
            camGetPtr(CAM_ID_2D)->flag |= 0x4000;
            if (!(mario->dispFlags & 0x01000000)) {
                func_80152900(9);
            }
            spsndBGMOn(2, "BGM_FF_LEVELUP1");
            ((void (*)(s32, s32))func_8023cc98)(0, 0xfa);
            ((void (*)(s32, s32))func_8023cc98)(1, 0xfa);
            ((void (*)(s32, s32))func_8023b680)(0, 0xfa);
            ((void (*)(u16))spsndSetFlag)(0x80);
            lbl_805ae928 = 0xb4;
            lbl_805ae0d8->eff = ((EffEntry * (*)(s32, f32, f32))func_800abf3c)(0, 0.0f, 0.0f);
            for (i = 0; i < 4; i++) {
                wpadRumbleOff(i);
            }
            lbl_805ae0d8->alpha = 0;
            lbl_805ae0d8->state++;
            break;

        case 1:
            lbl_805ae0d8->alpha += 12;
            if (lbl_805ae0d8->alpha >= 255) {
                lbl_805ae0d8->alpha = 255;
                if (func_800abfe4(lbl_805ae0d8->eff)) {
                    s32 prevMaxHp;
                    s32 prevAtk;
                    lbl_805ae0d8->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_SYS_LEVELUP_FIREWORKS1_2");
                    lbl_805ae0d8->hpGain = 0;
                    lbl_805ae0d8->atkGain = 0;
                    pouchSetLevel(pouchGetLevel() + 1);
                    if (pouchGetLevel() & 1) {
                        lbl_805ae0d8->hpGain = 0;
                        lbl_805ae0d8->atkGain = 1;
                    } else {
                        lbl_805ae0d8->hpGain = 5;
                        lbl_805ae0d8->atkGain = 0;
                    }
                    prevMaxHp = pouchGetMaxHp();
                    prevAtk = pouchGetAttack();
                    pouchSetMaxHp(lbl_805ae0d8->hpGain + pouchGetMaxHp());
                    pouchAddAttack(lbl_805ae0d8->atkGain);
                    pouchSetHp(pouchGetMaxHp());
                    if (prevMaxHp != pouchGetMaxHp()) {
                        lbl_805ae0d8->pausewinId = pausewinEntry(-200.0f, 0.0f, 400.0f, 32.0f, 1, 0, 0, NULL, NULL, func_80180cf0, NULL, NULL);
                        pausewinAppear(lbl_805ae0d8->pausewinId);
                    } else if (prevAtk != pouchGetAttack()) {
                        lbl_805ae0d8->pausewinId = pausewinEntry(-200.0f, 0.0f, 400.0f, 32.0f, 1, 0, 0, NULL, NULL, func_80180e2c, NULL, NULL);
                        pausewinAppear(lbl_805ae0d8->pausewinId);
                    } else {
                        lbl_805ae0d8->pausewinId = -1;
                    }
                    lbl_805ae0d8->state++;
                }
            }
            break;

        case 2:
            if (--lbl_805ae928 == 0) {
                spsndBGMOff_f_d_alt(2, 500);
                ((void (*)(s32, s32))func_8023ce1c)(0, 1000);
                ((void (*)(s32, s32))func_8023ce1c)(1, 1000);
                lbl_805ae928 = -1;
            }
            if (lbl_805ae0d8->pausewinId != -1) {
                if (!((s32 (*)(s32))pausewinCheckVisible)(lbl_805ae0d8->pausewinId)) {
                    break;
                }
                if (!(wpadGetButtonsPressed(0) & 0x300)) {
                    break;
                }
                pausewinDelete(lbl_805ae0d8->pausewinId);
            } else {
                if (!(wpadGetButtonsPressed(0) & 0x300)) {
                    break;
                }
            }
            effSoftDelete(lbl_805ae0d8->eff);
            spsndSFXOff(lbl_805ae0d8->sfxId);
            if (lbl_805ae928 >= 0) {
                spsndBGMOff_f_d_alt(2, 500);
                ((void (*)(s32, s32))func_8023ce1c)(0, 1000);
                ((void (*)(s32, s32))func_8023ce1c)(1, 1000);
            }
            ((void (*)(s32))func_8023b77c)(1000);
            spsndClearFlag(0x80);
            lbl_805ae0d8->state++;
            break;

        case 3:
            lbl_805ae0d8->alpha -= 12;
            if (lbl_805ae0d8->alpha <= 0) {
                lbl_805ae0d8->alpha = 0;
                if (!(mario->dispFlags & 0x01000000)) {
                    func_801528d4();
                }
                spmarioSystemLevel(0);
                marioKeyOn();
                marioCtrlOn();
                camGetPtr(mario->camId)->flag &= ~0x800;
                camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                pouch->killsBeforeNextCharm++;
                lbl_805ae0d8->state = 0;
            }
            break;
    }

    if (lbl_805ae0d8->state > 0) {
        dispEntry(7, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&mario->position), func_80180f6c, NULL);
    }
}

s32 func_801817b8(void) {
    MarioWork * mario;

    if (lbl_805ae0d8->state > 0) {
        return 1;
    }
    if (pouchGetLevel() >= 99) {
        return 0;
    }
    if (pouchGetXp() >= pouchGetNextLevelXp()) {
        mario = marioGetPtr();
        if (seqGetSeq() != SEQ_GAME) {
            return 0;
        }
        if (marioKeyOffChk() || marioCtrlOffChk()) {
            return 0;
        }
        if (acIsRunning()) {
            return 0;
        }
        if (mario->motionId == 0x49 || mario->motionId == 0x48 || mario->motionId == 0x47) {
            return 0;
        }
        if (mario->motionId == 0x2c || mario->motionId == 0x2d || mario->motionId == 0x23 || mario->motionId == 0x26) {
            return 0;
        }
        if (mario->motionId == 0x19 || mario->motionId == 0x18 || mario->motionId == 0x1e) {
            return 0;
        }
        return !func_80182a74();
    }
    return 0;
}

f32 func_801818e8(void) {
    return (f32)lbl_805ae0d8->alpha / 255.0f;
}

}
