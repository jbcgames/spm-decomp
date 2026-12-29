#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/item_data.h>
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

typedef struct CharmWindowWork {
    /* 0x00 */ s32 state;
    /* 0x04 */ EvtEntry * evtEntry;
    /* 0x08 */ s32 evtId;
    /* 0x0C */ s32 rouletteState;
    /* 0x10 */ s32 dispState;
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s32 selectedIdx;
    /* 0x20 */ s16 iconAlpha;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ f32 selectedY;
    /* 0x28 */ s32 sfxId;
    /* 0x2C */ s32 pausewinId;
    /* 0x30 */ s32 alpha;
} CharmWindowWork;

typedef struct CharmRouletteItem {
    s32 itemId;
    s32 weight;
} CharmRouletteItem;

extern const char lbl_803368e4[];
extern CharmWindowWork * lbl_805ae0e0;

extern "C" {

void func_801528d4(void);
void func_80152900(s32);
s32 func_801817b8(void);
s32 func_8024f9f8(s32);
void func_8024fb10(s32, f32, f32, f32, f32, f32, f32);
s32 func_800d4994(EvtEntry * entry, bool isFirstCall);
s32 func_80102f5c(EvtEntry * entry, bool isFirstCall);
s32 animPoseGetFlagF0(s32 animPoseId);

static CharmRouletteItem lbl_80428b48[8] = {
    { 0x41, 20 },
    { 0x45, 20 },
    { 0x4A, 30 },
    { 0x4C, 30 },
    { 0x4D, 20 },
    { 0x50, 30 },
    { 0x51, 30 },
    { 0x54, 20 },
};

static EvtScriptCode lbl_80428c58[] = {
    0x0002005C, (EvtScriptCode)func_800d4994, (EvtScriptCode)"n_sundale2",
    0x0004005C, (EvtScriptCode)func_80102f5c, (EvtScriptCode)"sandale__", (EvtScriptCode)"n_sundale2",
    0x00000000,
};

void func_80181924(void);
void func_80181934(s32 cameraId, void * param);
void func_80181c00(PausewinEntry * win);
void func_80181d28(s32 cameraId, void * param);
s32 func_801822c8(EvtEntry * entry, bool isFirstCall);
s32 func_8018261c(void);
s32 func_80182644(EvtEntry * entry, bool isFirstCall);
void func_80182704(void);
s32 func_80182a74(void);
f32 func_80182ba0(void);

void func_80181924(void) {
    lbl_805ae0e0->state = 0;
}

void func_80181934(s32 cameraId, void * param) {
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
        GXColor white = { 0xFF, 0xFF, 0xFF, (u8)lbl_805ae0e0->alpha };
        GXColor col = white;
        gxsubDrawQuadMtx(mtx, w, h, &col);
    }

    if (!(mario->dispFlags & 0x01000000)) {
        CamEntry * cam = camGetPtr(cameraId);
        GXSetProjection(cam->projMtx, cam->projectionType);

        for (i = 0; i < 5; i++) {
            if (mario->animPoseIds[i] != -1) {
                GXColor c = animPoseGetMaterialEvtColor(mario->animPoseIds[i]);
                colors[i] = c;
                flags[i] = animPoseGetFlagF0(mario->animPoseIds[i]);
                GXColor newCol = { 0, 0, 0, 0 };
                newCol.a = (u8)((lbl_805ae0e0->alpha * 80) / 255);
                animPoseSetMaterialEvtColor(mario->animPoseIds[i], newCol);
                ((void (*)(s32, s32))animPoseSetFlagF0On)(mario->animPoseIds[i], 0x2000);
            }
        }

        Vec3 * pos = (Vec3 *)(mario->unknown_0x68 + (0x8c - 0x68));
        savedPos = *pos;

        pos->x = 3.0f * (f32)cos(0.017453292f * *(f32 *)(mario->unknown_0x16c + (0x170 - 0x16c)));
        pos->y = -3.0f;
        pos->z = 3.0f * (f32)sin(0.017453292f * *(f32 *)(mario->unknown_0x16c + (0x170 - 0x16c)));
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

void func_80181c00(PausewinEntry * win) {
    Mtx34 transMtx;
    Mtx34 scaleMtx;
    const char * msg = msgSearch("majinai_roulette_02");
    f32 width = (f32)FontGetMessageWidth(msg);
    f32 maxWidth = win->width - 20.0f;

    if (width > maxWidth) {
        PSMTXScale(scaleMtx, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }

    PSMTXTrans(transMtx, (win->width - width) / 2.0f + win->pos.x, win->pos.y - (win->height - 24.0f) / 2.0f, 0.0f);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)lbl_805ae0e0->iconAlpha);
    FontDrawMessageMtx(transMtx, msg);
}

void func_80181d28(s32 cameraId, void * param) {
    (void)param;
    Mtx34 transMtx;
    Mtx34 rotMtx;
    Vec3 pos;
    s32 i;

    marioGetPtr();
    camGetPtr(cameraId);

    switch (lbl_805ae0e0->dispState) {
        case 0:
            lbl_805ae0e0->iconAlpha = 0;
            lbl_805ae0e0->dispState++;
            break;

        case 1:
            lbl_805ae0e0->iconAlpha += 10;
            if (lbl_805ae0e0->iconAlpha > 255) {
                lbl_805ae0e0->iconAlpha = 255;
                lbl_805ae0e0->dispState++;
            }
            break;

        case 10:
            lbl_805ae0e0->speed = 0.0f;
            lbl_805ae0e0->dispState++;
            lbl_805ae0e0->sfxId = ((s32 (*)(const char *))spsndSFXOn)("SFX_I_MAJINAI_HATUDOU1");
            break;

        case 11:
            lbl_805ae0e0->speed += 0.05235988f;
            lbl_805ae0e0->angle += lbl_805ae0e0->speed;
            if (lbl_805ae0e0->speed >= 0.41887903f) {
                lbl_805ae0e0->speed = 0.41887903f;
                lbl_805ae0e0->dispState++;
            }
            break;

        case 12:
            lbl_805ae0e0->angle += lbl_805ae0e0->speed;
            break;

        case 20:
            lbl_805ae0e0->speed -= 0.0031415927f;
            if (lbl_805ae0e0->speed < 0.4f) {
                f32 diff;
                if (lbl_805ae0e0->angle >= 0.7853982f * (f32)lbl_805ae0e0->selectedIdx) {
                    diff = (0.7853982f * (f32)lbl_805ae0e0->selectedIdx + 6.2831855f) - lbl_805ae0e0->angle;
                } else {
                    diff = 0.7853982f * (f32)lbl_805ae0e0->selectedIdx - lbl_805ae0e0->angle;
                }
                if (diff >= 5.6548667f) {
                    lbl_805ae0e0->dispState++;
                }
            }
            lbl_805ae0e0->angle += lbl_805ae0e0->speed;
            break;

        case 21: {
            f32 diff;
            if (lbl_805ae0e0->angle < 0.7853982f * (f32)lbl_805ae0e0->selectedIdx) {
                diff = 0.7853982f * (f32)lbl_805ae0e0->selectedIdx - lbl_805ae0e0->angle;
            } else {
                diff = (0.7853982f * (f32)lbl_805ae0e0->selectedIdx + 6.2831855f) - lbl_805ae0e0->angle;
            }
            lbl_805ae0e0->angle += diff / 30.0f;
            if (fabs(diff) < 0.01) {
                lbl_805ae0e0->dispState++;
            }
            break;
        }

        case 30:
            lbl_805ae0e0->iconAlpha = 255;
            lbl_805ae0e0->selectedY = 100.0f;
            lbl_805ae0e0->dispState++;
            break;

        case 31:
            lbl_805ae0e0->iconAlpha -= 10;
            if (lbl_805ae0e0->iconAlpha < 0) {
                lbl_805ae0e0->iconAlpha = 0;
            }
            lbl_805ae0e0->selectedY -= 3.3333333f;
            if (lbl_805ae0e0->selectedY <= 1.0f) {
                lbl_805ae0e0->dispState++;
            }
            break;
    }

    if (lbl_805ae0e0->angle > 6.2831855f) {
        lbl_805ae0e0->angle -= 6.2831855f;
    }

    {
        f32 a = lbl_805ae0e0->angle;
        for (i = 0; i < 8; i++) {
            pos.x = 100.0f * (f32)sin(a);
            pos.y = 100.0f * (f32)cos(a);
            pos.z = 0.0f;
            if (lbl_805ae0e0->dispState < 30) {
                iconDispGxAlpha(1.0f, &pos, 0x10, (u16)itemDataTable[lbl_80428b48[i].itemId].iconId, (u8)lbl_805ae0e0->iconAlpha);
            } else if (lbl_805ae0e0->dispState < 40) {
                if (i == (8 - lbl_805ae0e0->selectedIdx) % 8) {
                    pos.y = lbl_805ae0e0->selectedY;
                    iconDispGxAlpha(1.0f, &pos, 0x10, (u16)itemDataTable[lbl_80428b48[i].itemId].iconId, 0xFF);
                } else {
                    iconDispGxAlpha(1.0f, &pos, 0x10, (u16)itemDataTable[lbl_80428b48[i].itemId].iconId, (u8)lbl_805ae0e0->iconAlpha);
                }
            }
            a += 0.7853982f;
        }
    }

    {
        GXColor col = { 0xFF, 0xFF, 0xFF, 0x00 };
        col.a = (u8)lbl_805ae0e0->iconAlpha;
        for (i = 0; i < 4; i++) {
            PSMTXTrans(transMtx, 0.0f, 120.0f, 0.0f);
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotMtx, 'z', 0.017453292f * (f32)(i * 90));
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, transMtx);
            PSMTXTrans(rotMtx, -20.0f, 20.0f, 0.0f);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(transMtx, rotMtx, transMtx);
            iconDispGxCol(transMtx, 0x4010, 0x146, col);
        }
    }
}

s32 func_801822c8(EvtEntry * entry, bool isFirstCall) {
    EvtScriptCode * args = entry->pCurData;
    MarioWork * mario = marioGetPtr();

    if (isFirstCall) {
        lbl_805ae0e0->rouletteState = 0;
        lbl_805ae0e0->dispState = 0;
    }

    switch (lbl_805ae0e0->rouletteState) {
        case 0: {
            s32 totalWeight;
            s32 r;
            s32 sum;
            s32 idx;
            s32 i;
            lbl_805ae0e0->angle = 0.0f;
            lbl_805ae0e0->rouletteState++;
            lbl_805ae0e0->iconAlpha = 0;

            totalWeight = 0;
            for (i = 0; i < 8; i++) {
                totalWeight += lbl_80428b48[i].weight;
            }
            r = irand(totalWeight - 1);
            sum = 0;
            for (idx = 0; idx < 8; idx++) {
                sum += lbl_80428b48[idx].weight;
                if (r < sum) {
                    break;
                }
            }
            lbl_805ae0e0->selectedIdx = (8 - idx) % 8;
            lbl_805ae0e0->pausewinId = pausewinEntry(-200.0f, -110.0f, 400.0f, 38.0f, 1, 0, 0, NULL, NULL, func_80181c00, NULL, NULL);
            pausewinAppear(lbl_805ae0e0->pausewinId);
            break;
        }

        case 1:
            if (lbl_805ae0e0->dispState >= 2) {
                lbl_805ae0e0->dispState = 10;
                lbl_805ae0e0->rouletteState++;
            }
            break;

        case 2:
            if (lbl_805ae0e0->dispState >= 12) {
                lbl_805ae0e0->rouletteState++;
            }
            break;

        case 3:
            if (wpadGetButtonsPressed(0) & 0x100) {
                lbl_805ae0e0->dispState = 20;
                lbl_805ae0e0->rouletteState++;
                spsndSFXOff(lbl_805ae0e0->sfxId);
                spsndSFXOn(lbl_803368e4 + 0x2b);
                pausewinDelete(lbl_805ae0e0->pausewinId);
            }
            break;

        case 4:
            if (lbl_805ae0e0->dispState >= 22) {
                lbl_805ae0e0->dispState = 30;
                lbl_805ae0e0->rouletteState++;
            }
            break;

        case 5:
            if (lbl_805ae0e0->dispState >= 32) {
                evtSetValue(entry, args[0], lbl_80428b48[(8 - lbl_805ae0e0->selectedIdx) % 8].itemId);
                return EVT_RET_CONTINUE;
            }
            break;
    }

    dispEntry(CAM_ID_2D, 4, ((f32 (*)(Vec3 *))dispCalcZ)(&mario->position), func_80181d28, NULL);
    return 0;
}

s32 func_8018261c(void) {
    return (lbl_805ae0e0->dispState < 22) ? 0 : 2;
}

s32 func_80182644(EvtEntry * entry, bool isFirstCall) {
    ItemEntry * item;
    s32 eff;

    if (isFirstCall) {
        entry->tempS[0] = func_8024f9f8(0);
        entry->tempS[1] = 120;
    }

    eff = entry->tempS[0];
    item = itemNameToPtr(lbl_803368e4 + 0x42);
    if (item == NULL) {
        effSoftDelete((EffEntry *)eff);
        return EVT_RET_CONTINUE;
    }
    if (--entry->tempS[1] < 0) {
        effSoftDelete((EffEntry *)eff);
        return EVT_RET_CONTINUE;
    }
    func_8024fb10(eff, item->position.x, item->position.y, item->position.z, 20.0f, 20.0f, 20.0f);
    return 0;
}

void func_80182704(void) {
    MarioWork * mario = marioGetPtr();
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i;

    switch (lbl_805ae0e0->state) {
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
            if (func_801817b8()) {
                break;
            }
            if (pouch->charmsRemaining == 0 || pouch->killsBeforeNextCharm != 0) {
                break;
            }

            pouch->charmsRemaining--;
            pouch->killsBeforeNextCharm = irand(50) + 20;
            spmarioSystemLevel(1);
            marioKeyOff();
            marioCtrlOff();
            camGetPtr(mario->camId)->flag |= 0x800;
            camGetPtr(CAM_ID_2D)->flag |= 0x4000;
            if (!(mario->dispFlags & 0x01000000)) {
                func_80152900(9);
            }
            ((void (*)(s32, s32))func_8023cc98)(0, 1000);
            ((void (*)(s32, s32))func_8023cc98)(1, 1000);
            ((void (*)(s32, s32))func_8023b680)(0, 1000);
            ((void (*)(u16))spsndSetFlag)(0x80);
            for (i = 0; i < 4; i++) {
                wpadRumbleOff(i);
            }
            lbl_805ae0e0->alpha = 0;
            lbl_805ae0e0->state++;
            break;

        case 1:
            lbl_805ae0e0->alpha += 12;
            if (lbl_805ae0e0->alpha >= 255) {
                lbl_805ae0e0->alpha = 255;
                lbl_805ae0e0->evtEntry = evtEntryType(lbl_80428c58, 0, 0, 0);
                lbl_805ae0e0->evtId = lbl_805ae0e0->evtEntry->id;
                lbl_805ae0e0->state++;
            }
            break;

        case 2:
            if (!evtCheckID(lbl_805ae0e0->evtId)) {
                lbl_805ae0e0->state++;
            }
            break;

        case 3:
            lbl_805ae0e0->state++;
            break;

        case 4:
            ((void (*)(s32, s32))func_8023ce1c)(0, 1000);
            ((void (*)(s32, s32))func_8023ce1c)(1, 1000);
            ((void (*)(s32))func_8023b77c)(1000);
            spsndClearFlag(0x80);
            lbl_805ae0e0->state++;
            break;

        case 5:
            lbl_805ae0e0->alpha -= 12;
            if (lbl_805ae0e0->alpha <= 0) {
                lbl_805ae0e0->alpha = 0;
                if (!(mario->dispFlags & 0x01000000)) {
                    func_801528d4();
                }
                spmarioSystemLevel(0);
                marioKeyOn();
                marioCtrlOn();
                camGetPtr(mario->camId)->flag &= ~0x800;
                camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                lbl_805ae0e0->state = 0;
            }
            break;
    }

    if (lbl_805ae0e0->state > 0) {
        dispEntry(7, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&mario->position), func_80181934, NULL);
    }
}

s32 func_80182a74(void) {
    MarioPouchWork * pouch = pouchGetPtr();
    MarioWork * mario;

    if (lbl_805ae0e0->state > 0) {
        return 1;
    }
    if (pouch->charmsRemaining == 0) {
        return 0;
    }
    if (pouch->killsBeforeNextCharm != 0) {
        return 0;
    }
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
    return !func_801817b8();
}

f32 func_80182ba0(void) {
    return (f32)lbl_805ae0e0->alpha / 255.0f;
}

}
