#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_door.h>
#include <spm/evt_npc.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/hud.h>
#include <spm/map_data.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/seqdrv.h>
#include <spm/setup_data.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>

extern "C" {

extern s32 func_800678dc(void);
extern s32 func_80067908(void);
extern void func_80067914(s32, s32);

void seqGamePreloadScriptsSpawnedNpcs(EvtScriptCode * script);
void seqGameReadConnectedMapNames(void);
void seqGamePreloadConnectedMaps(void);
FileEntry * loadMapdataBin(const char * mapName);
void seq_gameInit(SeqWork * work);
void seq_gameMain(SeqWork * work);
void seq_gameExit(SeqWork * work);

typedef struct
{
/* 0x0000 */ char mapNames[64][8];
/* 0x0200 */ s32 mapCount;
/* 0x0204 */ s32 curIndex;
/* 0x0208 */ s32 state;
/* 0x020C */ s32 depth;
/* 0x0210 */ char animNames[64][64];
/* 0x1210 */ s32 animCount;
/* 0x1214 */ s32 unknown_0x1214;
} SeqGameWork;
SIZE_ASSERT(SeqGameWork, 0x1218)

static SeqGameWork work;
static SeqGameWork * wp = &work;

static void addAnimName(const char * animName)
{
    for (s32 i = 0; i < wp->animCount; i++)
    {
        if (strcmp(animName, wp->animNames[i]) == 0)
            return;
    }
    if (strncmp(animName, "p_wii_", strlen("p_wii_")) == 0)
        return;
    if (wp->animCount < 64)
    {
        strcpy(wp->animNames[wp->animCount++], animName);
    }
}

static void addMapName(const char * mapName)
{
    if (strcmp(mapName, gp->mapName) == 0)
        return;
    if (strncmp(mapName, gp->mapName, 3) != 0)
        return;
    for (s32 i = 0; i < wp->mapCount; i++)
    {
        if (strcmp(mapName, wp->mapNames[i]) == 0)
            return;
    }
    strcpy(wp->mapNames[wp->mapCount++], mapName);
}

void seqGamePreloadScriptsSpawnedNpcs(EvtScriptCode * script)
{
    if (script == NULL)
        return;

    while (1)
    {
        s32 opcode = *script & 0xffff;
        u32 argCount = (u32) *script >> 16;

        if (opcode == EVT_OPC_END_EVT)
            break;

        if (wp->depth < 1 && opcode == EVT_OPC_RUN_CHILD_EVT)
        {
            if (script[1] < EVTDAT_ADDR_MAX)
            {
                wp->depth++;
                seqGamePreloadScriptsSpawnedNpcs((EvtScriptCode *) script[1]);
                wp->depth--;
            }
        }

        if (opcode == EVT_OPC_USER_FUNC)
        {
            if (script[1] == (s32) evt_npc_entry)
            {
                if (script[3] < EVTDAT_ADDR_MAX)
                {
                    addAnimName((const char *) script[3]);
                }
            }
            if (script[1] == (s32) func_80102fe4)
            {
                if (script[3] < EVTDAT_ADDR_MAX)
                {
                    const char * animName = ((NPCPartDef *) script[3])->animPoseName;
                    if (animName != NULL)
                    {
                        addAnimName(animName);
                    }
                }
            }
        }

        script++;
        script += argCount;
    }
}

void seqGameReadConnectedMapNames(void)
{
    memset(wp, 0, sizeof(SeqGameWork));
    wp->mapCount = 0;

    DokanDesc * dokanDescs = ((DokanDesc * (*)(void))evt_door_get_dokan_descs)();
    for (s32 i = 0; i < ((s32 (*)(void))evt_door_get_dokan_desc_num)(); i++, dokanDescs++)
    {
        if (dokanDescs->destMapName != NULL)
        {
            addMapName(dokanDescs->destMapName);
        }
    }

    MapDoorDesc * mapDoorDescs = ((MapDoorDesc * (*)(void))evt_door_get_map_door_descs)();
    for (s32 i = 0; i < ((s32 (*)(void))evt_door_get_map_door_desc_num)(); i++, mapDoorDescs++)
    {
        if (mapDoorDescs->destMapName != NULL)
        {
            addMapName(mapDoorDescs->destMapName);
        }
    }

    wp->depth = 0;
    wp->animCount = 0;
    for (s32 i = 0; i < wp->mapCount; i++)
    {
        EvtScriptCode * script = mapDataEvtPtr(wp->mapNames[i]);
        if (script != NULL)
        {
            seqGamePreloadScriptsSpawnedNpcs(script);
        }
    }
}

void seqGamePreloadConnectedMaps(void)
{
    s32 i;

    if (!fadeIsFinish())
        return;
    if (marioKeyOffChk())
        return;
    if (marioCtrlOffChk())
        return;

    switch (wp->state)
    {
        case 0:
            wp->state++;
            wp->curIndex = 0;
            break;

        case 1:
            for (i = wp->curIndex; i < wp->mapCount; i++)
            {
                if (strcmp(gp->mapName, wp->mapNames[i]) == 0)
                {
                    wp->curIndex++;
                }
                else
                {
                    if (fileAsyncf(0, NULL, "%s/%s.bin", getMapdataDvdRoot(), wp->mapNames[i]) != NULL)
                    {
                        wp->curIndex++;
                    }
                    break;
                }
            }
            if (i >= wp->mapCount)
            {
                wp->state++;
                wp->curIndex = 0;
            }
            break;

        case 2:
            for (i = wp->curIndex; i < wp->mapCount; i++)
            {
                if (strcmp(gp->mapName, wp->mapNames[i]) == 0)
                {
                    wp->curIndex++;
                }
                else
                {
                    s32 ret = (s32) fileAsyncf(0, NULL, "%s/setup/%s.dat", getSpmarioDVDRoot(), wp->mapNames[i]);
                    if (ret == 0)
                    {
                        break;
                    }
                    if (ret == -1)
                    {
                        wp->curIndex++;
                    }
                    else
                    {
                        FileEntry * file = fileAllocf(0, "%s/setup/%s.dat", getSpmarioDVDRoot(), wp->mapNames[i]);
                        if (file == NULL)
                        {
                            break;
                        }
                        if ((s32) file == -1)
                        {
                            wp->curIndex++;
                        }
                        else
                        {
                            SetupFileV6 setupFile;
                            memcpy(&setupFile, file->sp->data, sizeof(SetupFileV6));
                            fileFree(file);
                            npcUpdateSetupFile(&setupFile);
                            for (SetupEnemyV6 * enemy = setupFile.enemies; enemy->type != 0; enemy++)
                            {
                                NPCTribe * tribe = npcGetTribe(npcEnemyTemplates[enemy->type].tribeId);
                                if (tribe->animPoseName != NULL)
                                {
                                    addAnimName(tribe->animPoseName);
                                }
                            }
                            wp->curIndex++;
                            break;
                        }
                    }
                }
            }
            if (i >= wp->mapCount)
            {
                wp->state++;
                wp->curIndex = 0;
            }
            break;

        case 3:
            for (i = wp->curIndex; i < wp->animCount; i++)
            {
                if (animGroupBaseAsync(wp->animNames[i], 0, NULL))
                {
                    wp->curIndex++;
                }
                break;
            }
            if (i >= wp->animCount)
            {
                wp->state++;
                wp->curIndex = 0;
            }
            break;

        case 4:
            break;
    }
}

FileEntry * loadMapdataBin(const char * mapName)
{
    return fileAsyncf(0, NULL, "%s/%s.bin", getMapdataDvdRoot(), mapName);
}

void seq_gameInit(SeqWork * work)
{
    (void) work;

    gp->lastButtonPressTime = gp->time;
    func_80199c74();
    seqGameReadConnectedMapNames();

    s32 disableCursor = 0;
    if (strcmp(gp->mapName, "aa4_01") == 0)
    {
        disableCursor = 1;
    }
    if (strcmp(gp->mapName, "ls4_12") == 0 && strcmp(gp->doorName, "prorogue4") == 0)
    {
        disableCursor = 1;
    }
    if (disableCursor == 0)
    {
        wpadCursorOn();
    }
}

void seq_gameMain(SeqWork * work)
{
    seqGamePreloadConnectedMaps();
    switch (work->stage)
    {
        case 0:
            func_800679d8();
            fadeEntry(func_800678dc(), func_80067908(), (GXColor) {0x00, 0x00, 0x00, 0xff});
            func_80067914(300, 300);
            work->stage++;
            break;

        case 1:
        {
            CamEntry * cam = camGetPtr(CAM_ID_3D);
            Vec3 pos;
            Vec3 target;
            pos.x = cam->pos.x;
            pos.y = cam->pos.y;
            pos.z = cam->pos.z;
            target.x = cam->target.x;
            target.y = cam->target.y;
            target.z = cam->target.z;
            ((void (*)(Vec3 *, Vec3 *, f32))spsndSetPosDirListener)(&pos, &target, camGetPtr(CAM_ID_3D)->targetAngle);
            break;
        }
    }
}

void seq_gameExit(SeqWork * work)
{
    (void) work;

    wpadCursorOff();
}

}
