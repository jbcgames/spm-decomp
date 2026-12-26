#include <common.h>
#include <spm/camdrv.h>
#include <spm/fadedrv.h>
#include <spm/homebuttondrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/nandmgr.h>
#include <spm/seq_gameover.h>
#include <spm/seq_mapchange.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>

extern "C" {

extern void VISetTimeToDimming(s32);
extern f32 func_801318f8(void);
extern void func_80067914(s32, s32);
extern MapAnimObj * mapSearchAnmObj(const char * animName);

s32 lbl_805ae098 = -1;
s32 lbl_805ae09c = -1;

void seq_gameOverInit(SeqWork * work)
{
    (void) work;

    camGetPtr(CAM_ID_3D)->flag &= ~0x20000;
    if (((const char * (*)(s32))spsndGetBgmName)(0) != NULL &&
        strcmp(((const char * (*)(s32))spsndGetBgmName)(0), "BGM_FF_MISS1") != 0)
    {
        spsndBGMOff_f_d_alt(0, 500);
    }
    spsndBGMOff_f_d_alt(1, 500);
    spsndBGMOff_f_d_alt(2, 500);
    func_8023dc90(0, 500);
    func_8023dc90(1, 500);
    func_8023dc90(2, 500);
    for (s32 i = 0; i < 0x20; i++)
    {
        func_8023b38c(i | 0xffff0000, 500);
    }
    spsndSetSFXReverbMode(0);
    spsndClearFlag(0x7f0);
    spmarioSystemLevel(1);
    gp->gameSpeed = 1.0f;
    lbl_805ae098 = gp->lastSaveLoaded;
    lbl_805ae09c = -1;
}

void seq_gameOverExit(SeqWork * work)
{
    (void) work;

    func_8023872c();
    spmarioSystemLevel(0);
    camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
    if (nandCheckSaving())
    {
        for (s32 i = 0; i < 4; i++)
        {
            nandClearSave(i);
        }
    }
    func_802421f0();
    VISetTimeToDimming(2);
}

void seq_gameOverMain(SeqWork * work)
{
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(mp->camId);

    switch (work->stage)
    {
        case 0:
            fadeEntry(8, 500, (GXColor) {0x00, 0x00, 0x00, 0xff});
            if (work->p0 != NULL)
            {
                ((void (*)(f32, f32, f32))func_80066558)(cam->pos.x, cam->pos.y, cam->pos.z);
            }
            else if (mp->framebufferPos.x > 0 && mp->framebufferPos.x < 608 &&
                     mp->framebufferPos.y > 0 && mp->framebufferPos.y < 480)
            {
                ((void (*)(f32, f32, f32))func_80066558)(
                    mp->position.x,
                    mp->position.y + func_801318f8() / 2.0f,
                    mp->position.z);
            }
            else
            {
                ((void (*)(f32, f32, f32))func_80066558)(cam->pos.x, cam->pos.y, cam->pos.z);
            }
            work->stage++;
            break;

        case 1:
            if (fadeIsFinish())
            {
                fadeSetMapChangeTransition(2, 1);
                func_80067914(300, 300);
                _unload(gp->mapName, NULL, NULL);
                strcpy(gp->gameOverMapName, gp->mapName);
                strcpy(gp->mapName, "");
                strcpy(gp->doorName, "");
                work->stage++;
            }
            break;

        case 2:
            if (gp->language == 0)
            {
                if (!((s32 (*)(const char *))mapLoad)("go1_01"))
                    break;
            }
            else if ((u32) gp->language == 5)
            {
                if (!((s32 (*)(const char *))mapLoad)("go1_03"))
                    break;
            }
            else
            {
                if (!((s32 (*)(const char *))mapLoad)("go1_02"))
                    break;
            }
            cam = camGetPtr(CAM_ID_3D);
            camGetPtr(CAM_ID_3D)->flag &= ~0x40000;
            ((void (*)(s32, f32, f32, f32))func_80057ee8)(CAM_ID_3D, 0.0f, 0.0f, 0.0f);
            cam->projectionType = (GXProjectionType) 1;
            cam->cameraMode = 0;
            *(u16 *) &cam->unknown_0xa[0] = 0;
            cam->target = (Vec3) {0.0f, 100.0f, 0.0f};
            cam->pos = (Vec3) {0.0f, 100.0f, 900.0f};
            cam->fovY = 25.0f;
            *(f32 *) &cam->unknown_0xd4[0x18] = 1.0f;
            *(f32 *) &cam->unknown_0xd4[0x14] = 0.0f;
            fadeEntry(1, 500, (GXColor) {0x00, 0x00, 0x00, 0xff});
            work->stage++;
            break;

        case 3:
            if (fadeIsFinish())
            {
                spsndBGMOn(0, "BGM_FF_GAMEOVER1");
                mapPlayAnimationLv("GameOver", 0, 0);
                work->stage++;
            }
            break;

        case 4:
            if (mapSearchAnmObj("GameOver") == NULL)
            {
                work->stage++;
            }
            if ((wpadGetButtonsPressed(0) & 0x100) != 0)
            {
                work->stage++;
            }
            if ((mapSearchAnmObj("GameOver")->flags & 2) != 0)
            {
                work->stage++;
            }
            break;

        case 5:
            spsndBGMOff_f_d_alt(0, 500);
            fadeEntry(2, 500, (GXColor) {0x00, 0x00, 0x00, 0xff});
            work->stage++;
            break;

        case 6:
            if (fadeIsFinish())
            {
                _unload(gp->mapName, NULL, NULL);
                strcpy(gp->mapName, "");
                strcpy(gp->doorName, "");
                seqSetSeq(SEQ_TITLE, NULL, NULL);
            }
            break;
    }
}

}
