#include <common.h>
#include <evt_cmd.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/bgdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/effdrv.h>
#include <spm/evt_door.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/extdrv.h>
#include <spm/fadedrv.h>
#include <spm/fairy.h>
#include <spm/filemgr.h>
#include <spm/framedrv.h>
#include <spm/hud.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/item_event_data.h>
#include <spm/itemdrv.h>
#include <spm/map_data.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/pausewin.h>
#include <spm/relmgr.h>
#include <spm/seq_mapchange.h>
#include <spm/seqdrv.h>
#include <spm/setup_data.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <spm/winmgr.h>
#include <spm/wpadmgr.h>
#include <wii/dvd.h>
#include <wii/gx.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

extern s32 func_800678d0(void);
extern s32 func_800678fc(void);
extern void func_800cbf18(s32);
extern void func_8019c234(void);
extern void func_800ae3dc(s32);
extern void func_800b606c(s32);
extern EvtScriptCode lbl_8040b1f0[];
extern void func_802438ac(void);
extern void func_800531a0(void);
extern void func_800547a0(void);
extern void func_80052734(CamEntry *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void mapUnLoad(void);
extern void func_8004e0d4(void);
extern void func_8005bed8(void);
extern void msgUnload(s32);
extern s32 lbl_805ae014;
extern s32 lbl_805ae920;
extern s32 lbl_805ae924;

#define SETUPOBJ_FORMAT_VERSION 20051201

static SeqMapChangeWork work;
static SeqMapChangeWork * wp = &work;

static const char * msgLoadTbl[60] = {
    "machi", "mac", "dan", NULL,
    "stg1", "he1", "he2", "he3", "he4", "aa1", "aa2", "aa3", NULL,
    "stg2", "mi1", "mi2", "mi3", "mi4", NULL,
    "stg3", "ta1", "ta2", "ta3", "ta4", "bos", NULL,
    "stg4", "sp1", "sp2", "sp3", "sp4", "tst", NULL,
    "stg5", "gn1", "gn2", "gn3", "gn4", "bos", NULL,
    "stg6", "wa1", "wa2", "wa3", "wa4", NULL,
    "stg7", "an1", "an2", "an3", "an4", NULL,
    "stg8", "ls1", "ls2", "ls3", "ls4", "bos", "aa4", NULL
};

void seq_mapChangeInit(SeqWork * p)
{
    memset(wp, 0, sizeof(SeqMapChangeWork));
    if (p->p0 != NULL)
    {
        SPM_ASSERT_(92, strlen((const char *)p->p0) < 32, "マップ名が長すぎ");
        strncpy(wp->areaName, p->p0, 3);
        strncpy(wp->mapName, p->p0, 32);
    }
    if (p->p1 != NULL)
    {
        SPM_ASSERT_(97, strlen((const char *)p->p1) < 32, "ドア名が長すぎ");
        strncpy(wp->beroName, p->p1, 32);
    }
    func_8023dc90(0, 1000);
    func_8023dc90(1, 1000);
    func_8023dc90(2, 1000);
    u32 flag = camGetPtr(CAM_ID_2D)->flag;
    if ((flag & 0x1000) != 0 && (flag & 0x4000) == 0)
    {
        wp->unknown_0x68[8] = 1;
    }
}

void seq_mapChangeExit(SeqWork * p)
{
    (void) p;

    GXResetOverflowCount();
}

static void setMapName(const char * mapName, const char * beroName)
{
    strcpy(gp->prevMapName, gp->mapName);
    strcpy(gp->mapName, mapName);
    strcpy(gp->doorName, beroName);
}

void seq_mapChangeMain(SeqWork * p)
{
    FileEntry * file;

    switch (p->stage)
    {
        case 0:
            if (strstr(gp->mapName, "mg1") == NULL &&
                strstr(gp->mapName, "mg2") == NULL &&
                strstr(gp->mapName, "mg3") == NULL &&
                strstr(gp->mapName, "mg4") == NULL)
            {
                fadeEntry(func_800678d0(), func_800678fc(), (GXColor) {0x00, 0x00, 0x00, 0xff});
            }
            ((void (*)(s32))func_80238868)(1000);
            p->stage++;
            break;

        case 1:
            ((void (*)(s32))func_80238868)(1000);
            if (fadeIsFinish())
            {
                _unload(gp->mapName, wp->mapName, wp->beroName);
                p->stage++;
            }
            break;

        case 2:
            if (strcmp(wp->mapName, "title") == 0)
            {
                strcpy(gp->gameOverMapName, gp->mapName);
                strcpy(gp->mapName, "");
                seqSetSeq(SEQ_TITLE, NULL, NULL);
            }
            else
            {
                camGetPtr(CAM_ID_3D)->flag |= 0x40000;
                p->stage++;
            }
            break;

        case 3:
            *(s32 *) &wp->unknown_0x68[0] = 0;
            p->stage++;
            break;

        case 4:
        {
            char msgNames[8][16];
            u32 idx = 0;
            const char * msgFile = NULL;
            s32 msgCount = 0;
            while (idx < 60)
            {
                if (msgFile == NULL)
                {
                    msgFile = msgLoadTbl[idx++];
                }
                while (msgLoadTbl[idx] != NULL)
                {
                    if (strcmp(msgLoadTbl[idx], wp->areaName) == 0)
                    {
                        strcpy(msgNames[msgCount++], msgFile);
                    }
                    idx++;
                }
                msgFile = NULL;
                idx++;
            }
            if (msgCount > 0)
            {
                if (msgLoad(msgNames[*(s32 *) &wp->unknown_0x68[0]], *(s32 *) &wp->unknown_0x68[0] + 1))
                {
                    (*(s32 *) &wp->unknown_0x68[0])++;
                    if (*(s32 *) &wp->unknown_0x68[0] >= msgCount)
                    {
                        p->stage++;
                    }
                }
            }
            else
            {
                p->stage++;
            }
            break;
        }

        case 5:
            if (marioPoseInit())
            {
                p->stage++;
            }
            break;

        case 6:
        {
            const char * name = wp->mapName;
            MapData * md = mapDataPtr(name);
            if (md != NULL)
            {
                name = md->filename;
            }
            if (((s32 (*)(const char *))mapLoad)(name))
            {
                p->stage++;
                char path[256];
                sprintf(path, "%s/%s.bin", getMapdataDvdRoot(), name);
                if (DVDConvertPathToEntrynum(path) != -1)
                {
                    p->stage = 9;
                }
            }
            break;
        }

        case 7:
        {
            const char * name = wp->mapName;
            MapData * md = mapDataPtr(name);
            if (md != NULL)
            {
                name = md->filename;
            }
            if (camLoadRoadAsync(name))
            {
                *(s32 *) &wp->unknown_0x68[4] = 0;
                p->stage++;
            }
            break;
        }

        case 8:
        {
            const char * name = wp->mapName;
            MapData * md = mapDataPtr(name);
            if (md != NULL)
            {
                name = md->filename;
            }
            char bgName[256];
            sprintf(bgName, "%s_%02d", name, *(s32 *) &wp->unknown_0x68[4]);
            if (((s32 (*)(const char *, s32))func_8004e10c)(bgName, *(s32 *) &wp->unknown_0x68[4]))
            {
                (*(s32 *) &wp->unknown_0x68[4])++;
                if (*(s32 *) &wp->unknown_0x68[4] >= 18)
                {
                    p->stage++;
                }
            }
            break;
        }

        case 9:
        {
            setMapName(wp->mapName, wp->beroName);
            MarioWork * mp = marioGetPtr();
            Vec3 zero = {0.0f, 0.0f, 0.0f};
            mp->position = zero;
            mp->camId = CAM_ID_3D;
            mp = marioGetPtr();
            ((void (*)(s32, s32, s32))func_800550f8)(1, 0, 1);
            ((void (*)(s32, s32, s32))func_800550f8)(3, 0, 1);
            ((void (*)(s32, s32, s32))func_800550f8)(5, 0, 1);
            ((void (*)(s32, f32, f32, f32))func_80057ee8)(CAM_ID_3D, mp->position.x, mp->position.y, mp->position.z);
            p->stage++;
            break;
        }

        case 10:
            if ((gp->flags & SPMARIO_FLAG_8) == 0)
            {
                SetupItem * itemsBuf;
                s32 ret = (s32) fileAsyncf(0, NULL, "%s/setup/%s.dat", getSpmarioDVDRoot(), wp->mapName);
                if (ret == 0)
                    break;

                if (ret == -1)
                {
                    file = NULL;
                }
                else
                {
                    file = fileAllocf(0, "%s/setup/%s.dat", getSpmarioDVDRoot(), wp->mapName);
                    if ((s32) file == -1)
                    {
                        file = NULL;
                    }
                }

                s32 count = 0x200;
                itemsBuf = (SetupItem *) __memAlloc(HEAP_MAP, count * sizeof(SetupItem));
                memset(itemsBuf, 0, count * sizeof(SetupItem));
                if (file != NULL)
                {
                    s32 ver;
                    SetupItem * data;
                    setupReadItemInfo(file->sp->data, &count, &ver, &data);
                    if (count > 0)
                    {
                        SPM_ASSERT_(355, ver == SETUPOBJ_FORMAT_VERSION, "ver が違います %d %d", ver, count);
                        memcpy(itemsBuf, data, count * sizeof(SetupItem));
                    }
                    else
                    {
                        count = 0;
                    }
                    fileFree(file);
                }
                else
                {
                    count = 0;
                }

                if (count > 0)
                {
                    setupSpawnItems(count, itemsBuf);
                }
                __memFree(HEAP_MAP, itemsBuf);
            }
            p->stage++;
            break;

        case 11:
            if (strcmp(gp->mapName, "aa4_01") != 0)
            {
                if (!((s32 (*)(void))func_80061a44)())
                    break;
            }
            if (isRelLoaded())
            {
                p->stage++;
            }
            break;

        case 12:
        {
            func_80238804();
            if (strstr(gp->mapName, "mac") == NULL &&
                strstr(gp->mapName, "mg1") == NULL &&
                strstr(gp->mapName, "mg2") == NULL &&
                strstr(gp->mapName, "mg3") == NULL &&
                strstr(gp->mapName, "mg4") == NULL)
            {
                evtSetValue(NULL, GSWF(16), 0);
                evtSetValue(NULL, GSWF(455), 0);
            }
            evtSetValue(NULL, GSWF(19), 0);
            evtSetValue(NULL, GSWF(255), 0);
            marioOnMapChange(0.0f, 0.0f, 0.0f);
            marioCtrlOff();
            if ((gp->flags & SPMARIO_FLAG_2) != 0)
            {
                switch (lbl_805ae920)
                {
                    case 0:
                        marioRemoveTamara();
                        break;
                    case 1:
                        marioAddTamara();
                        break;
                    case 2:
                        marioAddTamara();
                        fairyEnterRunMode(fairyGetExtra(), 2);
                        break;
                }
                switch (lbl_805ae924)
                {
                    case 0:
                        marioRemoveAngeko();
                        break;
                    case 1:
                        marioAddAngeko();
                        break;
                }
                gp->flags &= ~SPMARIO_FLAG_2;
            }
            EvtScriptCode * initScript = mapDataEvtPtr(wp->mapName);
            wp->initEvtEntry = NULL;
            if (initScript != NULL)
            {
                wp->initEvtEntry = evtEntry(initScript, 0, 0);
                wp->initEvtEntryId = wp->initEvtEntry->id;
            }
            if ((gp->flags & SPMARIO_FLAG_8) != 0)
            {
                evtSetValue(NULL, GSW(0), 423);
            }
            p->stage++;
            break;
        }

        case 13:
            if (wp->initEvtEntry != NULL && evtCheckID(wp->initEvtEntryId))
                break;
            p->stage++;
            break;

        case 14:
            p->stage++;
            break;

        case 15:
            p->stage++;
            break;

        case 16:
        {
            seqSetSeq(SEQ_GAME, NULL, NULL);
            gp->flags &= ~SPMARIO_FLAG_4;
            if (strcmp(gp->mapName, "aa4_01") != 0 && strcmp(gp->mapName, "ls4_12") != 0)
            {
                const char * langNames[] = {"jp", "us", "uk", "ge", "fr", "sp", "it", "du"};
                fileAsyncf(4, NULL, "%s/win/%s/pause.tpl", getSpmarioDVDRoot(), langNames[gp->language]);
                animGroupBaseAsync("p_dot_mario", 2, NULL);
                animGroupBaseAsync("p_dot_peach", 2, NULL);
                animGroupBaseAsync("p_dot_kuppa", 2, NULL);
                animGroupBaseAsync("p_dot_luigi", 2, NULL);
                animGroupBaseAsync("p_jyabara", 2, NULL);
                animGroupBaseAsync("p_slit", 2, NULL);
                animGroupBaseAsync("OFF_rot", 2, NULL);
                func_800cbf18(2);
            }
            func_8002ea54();
            func_8019c234();
            if (strcmp(gp->mapName, "aa4_01") != 0)
            {
                func_800ae3dc(0);
                func_800b606c(0);
            }
            evtEntryType(lbl_8040b1f0, 0, 0, 0);
            func_802438ac();
            marioCtrlOn();
            func_800531a0();
            func_800547a0();
            MarioWork * mp = marioGetPtr();
            CamEntry * cam = camGetPtr(mp->camId);
            if ((cam->flag & 0x10) == 0)
            {
                *(f32 *) &cam->unknown_0x100[0x00] = mp->position.x;
                f32 y = mp->position.y;
                *(f32 *) &cam->unknown_0x100[0x04] = y;
                *(f32 *) &cam->unknown_0x100[0x08] = mp->position.z;
                *(f32 *) &cam->unknown_0x100[0x0C] = y;
                cam->flag |= 0x20;
            }
            u32 camFlag = cam->flag;
            cam->flag = camFlag & ~0x10;
            if ((camFlag & 1) != 0)
            {
                u8 buf[0x28];
                func_80052734(
                    cam, buf,
                    *(f32 *) &cam->unknown_0x100[0x00],
                    *(f32 *) &cam->unknown_0x100[0x04],
                    *(f32 *) &cam->unknown_0x100[0x08],
                    *(f32 *) &cam->unknown_0x100[0x00],
                    *(f32 *) &cam->unknown_0x100[0x04],
                    *(f32 *) &cam->unknown_0x100[0x08],
                    0.0f);
                cam->flag |= 0x40;
            }
            camGetPtr(CAM_ID_3D)->flag &= ~0x40000;
            if (wp->unknown_0x68[8] != 0)
            {
                camGetPtr(CAM_ID_2D)->flag |= 0x3000;
            }
            break;
        }
    }
}

void _unload(const char * curMapName, const char * nextMapName, const char * doorName)
{
    (void) doorName;

    marioReInit();
    mapUnLoad();
    camUnloadRoad();
    ((void (*)(s32))func_8004e608)(-1);
    func_8004e0d4();
    extReset();
    ((void (*)(s32))mobjReset)(0);
    ((void (*)(s32))offscreenReset)(0);
    ((void (*)(s32))func_80076bb4)(0);
    effAutoRelease(0);
    animPoseAutoRelease(0);
    func_8005bed8();
    evtSetValue(NULL, GSWF(422), 0);
    for (s32 i = 1; i < 9; i++)
    {
        msgUnload(i);
    }
    evtmgrReInit();
    caseReInit();
    itemReInit();
    iconReInit();
    npcReset();
    hudReInit();
    pausewinReInit();
    windowReInit();
    frameReInit();
    winmgrReInit();
    acReInit();
    ((void (*)(s32))func_8006783c)(1);
    evtDoorInit();
    lbl_805ae014 = -1;
    itemEventDataExit();
    for (s32 i = 0; i < 4; i++)
    {
        wpadRumbleOff(i);
    }
    if (curMapName != NULL && nextMapName != NULL &&
        strncmp(curMapName, nextMapName, 3) != 0 &&
        strncmp(curMapName, "bos", 3) != 0 &&
        strncmp(nextMapName, "bos", 3) != 0)
    {
        swReInit();
    }
    swResetCoinId();
    swResetGameCoinId();
    memClear(HEAP_MAP);
    memClear(HEAP_EXT);
    smartAutoFree(1);
    spmarioSystemLevel(0);
}

}
