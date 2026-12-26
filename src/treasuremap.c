#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/itemdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/parse.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/cx.h>

extern "C" {

#define TREASUREMAP_MAX 72

typedef struct
{
/* 0x00 */ char mapName[8];
/* 0x08 */ Vec3 camAt;
/* 0x14 */ Vec3 camPt;
/* 0x20 */ Vec3 pos;
/* 0x2C */ s32 itemId;
} TreasureMapEntry;
SIZE_ASSERT(TreasureMapEntry, 0x30)

typedef struct
{
/* 0x00 */ TreasureMapEntry * entries;
/* 0x04 */ s32 num;
/* 0x08 */ u32 foundFlags[3];
} TreasureMapWork;
SIZE_ASSERT(TreasureMapWork, 0x14)

typedef struct
{
/* 0x00 */ Vec3 pos;
/* 0x0C */ EvtScriptCode * script;
/* 0x10 */ s32 param;
/* 0x14 */ u8 unknown_0x14[0x4];
} MarioFleepSpot;
SIZE_ASSERT(MarioFleepSpot, 0x18)

extern u8 treasureMapText[];
void func_800bd378(s32, f32, f32, f32);

void func_8019beb4(void);
s32 func_8019c01c(EvtEntry * entry, bool firstRun);
void func_8019c234(void);
void func_8019c33c(s32 id, Vec3 * camAt, Vec3 * camPt, Vec3 * pos);

static TreasureMapWork work;
static TreasureMapWork * wp = &work;

static EVT_BEGIN(treasuremap_evt)
    USER_FUNC(func_8019c01c)
    RETURN()
EVT_END()

void func_8019beb4(void)
{
    wp->num = 0;
    wp->entries = (TreasureMapEntry *)__memAlloc(HEAP_MAIN, TREASUREMAP_MAX * sizeof(TreasureMapEntry));

    TreasureMapEntry * entry = wp->entries;
    CXParsedHeader header = CXGetCompressionHeader(treasureMapText);
    char * buf = (char *)__memAlloc(HEAP_MAIN, header.decompSize);
    CXUncompressLZ(treasureMapText, buf);
    parseInit(buf, header.decompSize);

    while (parsePush("<Tizu>"))
    {
        char itemName[64];

        parseTagGet1("<name>", PARSE_VALUE_TYPE_STRING, entry->mapName);
        parseTagGet1("<camAt>", PARSE_VALUE_TYPE_VEC3, &entry->camAt);
        parseTagGet1("<camPt>", PARSE_VALUE_TYPE_VEC3, &entry->camPt);
        parseTagGet1("<pos>", PARSE_VALUE_TYPE_VEC3, &entry->pos);
        parseTagGet1("<item>", PARSE_VALUE_TYPE_STRING, itemName);
        entry->itemId = itemTypeNameToId(itemName);
        parsePopNext();

        entry++;
        wp->num++;
        SPM_ASSERT_(66, wp->num < TREASUREMAP_MAX, "地図データが溢れました");
    }

    parsePop();
    __memFree(HEAP_MAIN, buf);
}

s32 func_8019c01c(EvtEntry * entry, bool firstRun)
{
    s32 itemId;
    s32 id;
    s32 wordIdx;
    s32 bitIdx;
    f32 x, y, z;

    marioGetPtr();
    evtGetFloat(entry, LW(0));
    evtGetFloat(entry, LW(1));

    id = entry->lw[3] & 0xff;
    itemId = entry->lw[3] >> 8;
    wordIdx = id / 32;
    bitIdx = id % 32;

    if (firstRun)
    {
        entry->tempS[0] = 0;
        entry->tempS[1] = 0;
    }

    if (!pouchCheckHaveItem(id + 0xea))
    {
        return EVT_RET_CONTINUE;
    }

    x = wp->entries[id].pos.x;
    y = wp->entries[id].pos.y;
    z = wp->entries[id].pos.z;

    if (strcmp(gp->mapName, "mac_03") == 0)
    {
        z = 60.0f;
    }

    switch (entry->tempS[0])
    {
        case 0:
            if (!(wp->foundFlags[wordIdx] & (1 << bitIdx)))
            {
                func_800bd378(0, x, y, z);
            }
            entry->tempS[0]++;
            break;

        case 1:
            if (++entry->tempS[1] >= 30)
            {
                if (!(wp->foundFlags[wordIdx] & (1 << bitIdx)))
                {
                    wp->foundFlags[wordIdx] |= (1 << bitIdx);
                    Vec3 pos;
                    pos.x = x;
                    pos.y = y;
                    pos.z = z;
                    spsndSFXOn_3D("SFX_I_MAP_APPEAR1", &pos);
                    ItemEntry * item = itemEntry(NULL, itemId, 1, x, y, z, NULL, GSWF(190) + id);
                    if (item != NULL)
                    {
                        item->flags &= ~0x200;
                    }
                }
                return EVT_RET_CONTINUE;
            }
            break;
    }

    return EVT_RET_BLOCK_WEAK;
}

typedef struct
{
/* 0x0000 */ u8 unknown_0x0[0x1388];
/* 0x1388 */ MarioFleepSpot fleepSpots[10];
} MarioWorkFleepOverlay;

static void addSpot(MarioWorkFleepOverlay * mp, Vec3 * pos, EvtScriptCode * script, s32 param)
{
    for (s32 j = 0; j < 10; j++)
    {
        if (mp->fleepSpots[j].script == NULL)
        {
            mp->fleepSpots[j].pos = *pos;
            mp->fleepSpots[j].script = script;
            mp->fleepSpots[j].param = param;
            break;
        }
    }
}
void func_8019c234(void)
{
    MarioWorkFleepOverlay * mp = (MarioWorkFleepOverlay *)marioGetPtr();
    s32 i, j;
    TreasureMapEntry * entry;
    memset(wp->foundFlags, 0, sizeof(wp->foundFlags));
    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (strcmp(entry->mapName, gp->mapName) == 0 && evtGetValue(NULL, GSWF(190) + i) == 0)
        {
            for (j = 0; j < 10; j++)
            {
                if (mp->fleepSpots[j].script == NULL)
                {
                    mp->fleepSpots[j].pos = entry->pos;
                    mp->fleepSpots[j].script = treasuremap_evt;
                    mp->fleepSpots[j].param = (entry->itemId << 8) | i;
                    break;
                }
            }
        }
    }
}

void func_8019c33c(s32 id, Vec3 * camAt, Vec3 * camPt, Vec3 * pos)
{
    *camAt = wp->entries[id].camAt;
    *camPt = wp->entries[id].camPt;
    *pos = wp->entries[id].pos;
}

}
