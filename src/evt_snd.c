#include <common.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>

extern "C" {

typedef struct {
    const char * name;
    s16 brsarIdx;
    u16 fileParam1;
    u8 volume;
    u8 pan;
    u8 flags;
    u8 otoyaId;
} BgmEntry;
SIZE_ASSERT(BgmEntry, 0xc)

typedef struct {
    BgmEntry * bgmEntry;
    u8 unknown_0x4[0x24];
} BgmPlayer;
SIZE_ASSERT(BgmPlayer, 0x28)

extern BgmPlayer spsndBgmPlayers[3];

void spsndBGMOn(s32 flags, const char * name);
void spsndBGMOn_f_d_alt(s32 flags, const char * name, s32 fadeMsec);
void spsndBGMOff(s32 player);
void spsndBGMOff_f_d_alt(s32 player, s32 fadeMsec);
void func_8023cc90(s32 player);
void func_8023cc98(s32 player, s32 fadeMsec);
void func_8023ce1c(s32 player, s32 fadeMsec);
void func_8023ce20(s32 player, s32 param_2, s32 param_3);
void func_8023cf14(s32 player, s32 param_2);
void func_8023cfe8(s32 player, s32 param_2, s32 param_3);
void func_8023d0dc(s32 player, s32 param_2);
s32 spsndCheckBgmPlaying(s32 player);
const char * spsndGetBgmName(s32 player);

s32 spsndSFXOn(const char * name);
s32 spsndSFXOn_UnkEffect(const char * name, s32 param_2);
s32 spsndSFXOn_3D(const char * name, Vec3 * position);
s32 _spsndSFXOn(const char * name, Vec3 * position, s32 param_3);
void spsndSFXOff(s32 id);
void func_8023b38c(s32 id, s32 param_2);
void func_80238868(s32 param_1);
void spsndSetSfxPlayerPos(s32 id, Vec3 * position);
void spsndSFX_vol(s32 id, s8 vol);
void spsndSFX_delay(s32 id, s32 delay);
void func_8023b680(s32 id, s32 param_2);
void func_8023b77c(s32 id);
void func_8023b858(s32 id, s32 param_2, s32 param_3);
void func_8023b974(s32 id, s32 param_2);
s32 spsndSFX_chk(s32 id);
s32 spsndSFX_chkName(const char * name);
void spsndSFX_flagOn(s32 id, s32 flags);
void spsndSFX_flagOff(s32 id, s32 flags);
s32 spsndSFX_getIdPlayingName(const char * name);

void spsndENVOn(s32 flags, s32 name, s32 fadeMsec);
void func_8023dc88(s32 player);
void func_8023dc90(s32 player, s32 fadeMsec);
void func_8023dc94(s32 player, s32 param_2, s32 param_3);
void func_8023dda4(s32 player, s32 param_2);
void func_8023de90(s32 player, s32 param_2, s32 param_3);
void func_8023dfa0(s32 player, s32 param_2);
void func_8023e08c(s32 player, s32 param_2, s32 param_3);

void spsndSetSFXReverbMode(s32 mode);
void spsndSetFlag(u16 flags);
void spsndClearFlag(u16 flags);

NPCEntry * evtNpcNameToPtr(EvtEntry * entry, const char * name);

s32 evt_snd_bgmon(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_bgmon_f_d(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_bgmoff(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_bgmoff_f_d(EvtEntry * entry, bool isFirstCall);
s32 func_800d2268(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_channel_fadeout(EvtEntry * entry, bool isFirstCall);
s32 func_800d22d8(EvtEntry * entry, bool isFirstCall);
s32 func_800d231c(EvtEntry * entry, bool isFirstCall);
s32 func_800d2388(EvtEntry * entry, bool isFirstCall);
s32 func_800d23cc(EvtEntry * entry, bool isFirstCall);
s32 func_800d2438(EvtEntry * entry, bool isFirstCall);
s32 func_800d247c(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_get_bgm_wait_time(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_get_bgm_name(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon(EvtEntry * entry, bool isFirstCall);
s32 func_800d2834(EvtEntry * entry, bool isFirstCall);
s32 func_800d2894(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_character(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_3d(EvtEntry * entry, bool isFirstCall);
s32 func_800d2a58(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_npc(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_npc_delay(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_3d_player(EvtEntry * entry, bool isFirstCall);
s32 func_800d2c58(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxon_3d_player_character(EvtEntry * entry, bool isFirstCall);
s32 func_800d2db8(EvtEntry * entry, bool isFirstCall);
s32 func_800d2ed0(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfxoff(EvtEntry * entry, bool isFirstCall);
s32 func_800d2fa4(EvtEntry * entry, bool isFirstCall);
s32 func_800d3000(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_get_last_sfx_id(EvtEntry * entry, bool isFirstCall);
s32 func_800d3060(EvtEntry * entry, bool isFirstCall);
s32 func_800d30e8(EvtEntry * entry, bool isFirstCall);
s32 func_800d3144(EvtEntry * entry, bool isFirstCall);
s32 func_800d31a0(EvtEntry * entry, bool isFirstCall);
s32 func_800d31d0(EvtEntry * entry, bool isFirstCall);
s32 func_800d3248(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfx_wait(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfx_wait_name(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfx_flag_on(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_sfx_flag_off(EvtEntry * entry, bool isFirstCall);
s32 func_800d33dc(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_envon(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_envon_f(EvtEntry * entry, bool isFirstCall);
s32 func_800d34b8(EvtEntry * entry, bool isFirstCall);
s32 func_800d34e4(EvtEntry * entry, bool isFirstCall);
s32 func_800d3528(EvtEntry * entry, bool isFirstCall);
s32 func_800d3594(EvtEntry * entry, bool isFirstCall);
s32 func_800d35d8(EvtEntry * entry, bool isFirstCall);
s32 func_800d3644(EvtEntry * entry, bool isFirstCall);
s32 func_800d3688(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_set_sfx_reverb_mode(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_flag_on(EvtEntry * entry, bool isFirstCall);
s32 evt_snd_flag_off(EvtEntry * entry, bool isFirstCall);

static s32 lastSfxId;

s32 evt_snd_bgmon(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 flags = args[0];
    const char * name = (const char *) evtGetValue(entry, args[1]);
    spsndBGMOn(flags, name);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmon_f_d(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 flags = args[0];
    const char * name = (const char *) evtGetValue(entry, args[1]);
    s32 fadeMsec = evtGetValue(entry, args[2]);
    spsndBGMOn_f_d_alt(flags, name, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    spsndBGMOff(args[0]);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmoff_f_d(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(entry, args[1]);
    spsndBGMOff_f_d_alt(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 func_800d2268(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    func_8023cc90(args[0]);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_channel_fadeout(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(entry, args[1]);
    func_8023cc98(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 func_800d22d8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(entry, args[1]);
    func_8023ce1c(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 func_800d231c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023ce20(player, a, b);
    return EVT_RET_CONTINUE;
}

s32 func_800d2388(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    func_8023cf14(player, a);
    return EVT_RET_CONTINUE;
}

s32 func_800d23cc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023cfe8(player, a, b);
    return EVT_RET_CONTINUE;
}

s32 func_800d2438(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    func_8023d0dc(player, a);
    return EVT_RET_CONTINUE;
}

s32 func_800d247c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    return spsndCheckBgmPlaying(args[0]) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_snd_get_bgm_wait_time(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    BgmEntry * bgm;
    EvtVar * args = entry->pCurData;
    s32 id = *args++;
    bgm = spsndBgmPlayers[id].bgmEntry;
    if (bgm == NULL)
    {
        evtSetValue(entry, *args, 1000);
        return EVT_RET_CONTINUE;
    }

    if (strcmp(bgm->name, "BGM_FF_CORRECT1") == 0)
    {
        evtSetValue(entry, *args++, 3000);
    }
    if (strcmp(bgm->name, "BGM_FF_CORRECT2") == 0)
    {
        evtSetValue(entry, *args++, 1500);
    }
    if (strcmp(bgm->name, "BGM_FF_UMAI1") == 0)
    {
        evtSetValue(entry, *args++, 3500);
    }
    if (strcmp(bgm->name, "BGM_EVT_YADO1") == 0)
    {
        evtSetValue(entry, *args++, 4500);
    }
    if (strcmp(bgm->name, "BGM_FF_FAULT1") == 0)
    {
        evtSetValue(entry, *args++, 1500);
    }
    if (strcmp(bgm->name, "BGM_FF_AREA_START1") == 0)
    {
        evtSetValue(entry, *args++, 6000);
    }
    if (strcmp(bgm->name, "BGM_FF_HIROSHI1") == 0)
    {
        evtSetValue(entry, *args++, 3300);
    }
    if (strcmp(bgm->name, "BGM_FF_AREA_CLEAR1") == 0)
    {
        evtSetValue(entry, *args++, 8800);
    }
    if (strcmp(bgm->name, "BGM_FF_FAIRLIN_GET1") == 0)
    {
        evtSetValue(entry, *args++, 1500);
    }
    if (strcmp(bgm->name, "BGM_FF_COMPANION1") == 0)
    {
        evtSetValue(entry, *args++, 6000);
    }
    if (strcmp(bgm->name, "BGM_FF_ZIGENWAZA_GET1") == 0)
    {
        evtSetValue(entry, *args++, 4000);
    }
    if (strcmp(bgm->name, "BGM_FF_PURE_HEART_GET1_S") == 0)
    {
        evtSetValue(entry, *args++, 9000);
    }
    if (strcmp(bgm->name, "BGM_FF_PURE_HEART_GET1_S2") == 0)
    {
        evtSetValue(entry, *args++, 8000);
    }

    return EVT_RET_CONTINUE;
}

s32 evt_snd_get_bgm_name(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = spsndGetBgmName(args[0]);
    if (name == NULL)
    {
        evtSetValue(entry, args[1], 0);
    }
    else
    {
        evtSetValue(entry, args[1], (s32) name);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    lastSfxId = spsndSFXOn(name);
    return EVT_RET_CONTINUE;
}

s32 func_800d2834(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 param = evtGetValue(entry, args[1]);
    lastSfxId = spsndSFXOn_UnkEffect(name, param);
    return EVT_RET_CONTINUE;
}

s32 func_800d2894(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 delay = evtGetValue(entry, args[1]);
    lastSfxId = spsndSFXOn(name);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_character(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name;
    switch (marioGetPtr()->character)
    {
        case 0:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
        case 1:
            name = (const char *) evtGetValue(entry, args[1]);
            break;
        case 2:
            name = (const char *) evtGetValue(entry, args[2]);
            break;
        case 3:
            name = (const char *) evtGetValue(entry, args[3]);
            break;
        default:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
    }
    if (name == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    lastSfxId = spsndSFXOn(name);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(entry, args[1]);
    pos.y = evtGetFloat(entry, args[2]);
    pos.z = evtGetFloat(entry, args[3]);
    lastSfxId = spsndSFXOn_3D(name, &pos);
    return EVT_RET_CONTINUE;
}

s32 func_800d2a58(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(entry, args[1]);
    pos.y = evtGetFloat(entry, args[2]);
    pos.z = evtGetFloat(entry, args[3]);
    s32 param = evtGetValue(entry, args[4]);
    lastSfxId = _spsndSFXOn(name, &pos, param);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_npc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    const char * npcName = (const char *) evtGetValue(entry, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(entry, npcName);
    lastSfxId = spsndSFXOn_3D(name, &npc->position);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_npc_delay(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    const char * npcName = (const char *) evtGetValue(entry, args[1]);
    s32 delay = evtGetValue(entry, args[2]);
    NPCEntry * npc = evtNpcNameToPtr(entry, npcName);
    lastSfxId = spsndSFXOn_3D(name, &npc->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d_player(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = (const char *) evtGetValue(entry, args[0]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    return EVT_RET_CONTINUE;
}

s32 func_800d2c58(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 delay = evtGetValue(entry, args[1]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d_player_character(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name;
    switch (mp->character)
    {
        case 0:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
        case 1:
            name = (const char *) evtGetValue(entry, args[1]);
            break;
        case 2:
            name = (const char *) evtGetValue(entry, args[2]);
            break;
        case 3:
            name = (const char *) evtGetValue(entry, args[3]);
            break;
        default:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
    }
    if (name == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    return EVT_RET_CONTINUE;
}

s32 func_800d2db8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name;
    switch (mp->character)
    {
        case 0:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
        case 1:
            name = (const char *) evtGetValue(entry, args[1]);
            break;
        case 2:
            name = (const char *) evtGetValue(entry, args[2]);
            break;
        case 3:
            name = (const char *) evtGetValue(entry, args[3]);
            break;
        default:
            name = (const char *) evtGetValue(entry, args[0]);
            break;
    }
    if (name == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    s32 delay = evtGetValue(entry, args[4]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 func_800d2ed0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(entry, args[1]);
    pos.y = evtGetFloat(entry, args[2]);
    pos.z = evtGetFloat(entry, args[3]);
    s32 delay = evtGetValue(entry, args[4]);
    lastSfxId = spsndSFXOn_3D(name, &pos);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    spsndSFXOff(id);
    return EVT_RET_CONTINUE;
}

s32 func_800d2fa4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 param = evtGetValue(entry, args[1]);
    func_8023b38c(id, param);
    return EVT_RET_CONTINUE;
}

s32 func_800d3000(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 param = evtGetValue(entry, args[0]);
    func_80238868(param);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_get_last_sfx_id(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], lastSfxId);
    return EVT_RET_CONTINUE;
}

s32 func_800d3060(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(entry, args[1]);
    pos.y = evtGetFloat(entry, args[2]);
    pos.z = evtGetFloat(entry, args[3]);
    spsndSetSfxPlayerPos(id, &pos);
    return EVT_RET_CONTINUE;
}

s32 func_800d30e8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s8 vol = (s8) evtGetValue(entry, args[1]);
    spsndSFX_vol(id, vol);
    return EVT_RET_CONTINUE;
}

s32 func_800d3144(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 param = evtGetValue(entry, args[1]);
    func_8023b680(id, param);
    return EVT_RET_CONTINUE;
}

s32 func_800d31a0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    func_8023b77c(id);
    return EVT_RET_CONTINUE;
}

s32 func_800d31d0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023b858(id, a, b);
    return EVT_RET_CONTINUE;
}

s32 func_800d3248(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 param = evtGetValue(entry, args[1]);
    func_8023b974(id, param);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_wait(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    return spsndSFX_chk(id) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_wait_name(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    return spsndSFX_chkName(name) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_flag_on(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 flags = evtGetValue(entry, args[1]);
    spsndSFX_flagOn(id, flags);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_flag_off(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    s32 flags = evtGetValue(entry, args[1]);
    spsndSFX_flagOff(id, flags);
    return EVT_RET_CONTINUE;
}

s32 func_800d33dc(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 id = spsndSFX_getIdPlayingName(name);
    evtSetValue(entry, args[1], id);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_envon(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    spsndENVOn(args[0], args[1], 1000);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_envon_f(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 flags = args[0];
    s32 name = args[1];
    s32 fadeMsec = evtGetValue(entry, args[2]);
    spsndENVOn(flags, name, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 func_800d34b8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    func_8023dc88(args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800d34e4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(entry, args[1]);
    func_8023dc90(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 func_800d3528(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023dc94(player, a, b);
    return EVT_RET_CONTINUE;
}

s32 func_800d3594(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    func_8023dda4(player, a);
    return EVT_RET_CONTINUE;
}

s32 func_800d35d8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023de90(player, a, b);
    return EVT_RET_CONTINUE;
}

s32 func_800d3644(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    func_8023dfa0(player, a);
    return EVT_RET_CONTINUE;
}

s32 func_800d3688(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 player = args[0];
    s32 a = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    func_8023e08c(player, a, b);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_set_sfx_reverb_mode(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    spsndSetSFXReverbMode(mode);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_flag_on(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    u16 flags = (u16) evtGetValue(entry, args[0]);
    spsndSetFlag(flags);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_flag_off(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    u16 flags = (u16) evtGetValue(entry, args[0]);
    spsndClearFlag(flags);
    return EVT_RET_CONTINUE;
}

}
