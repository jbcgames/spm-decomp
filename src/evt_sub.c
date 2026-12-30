#include <common.h>
#define PSMTXConcat _hdr_PSMTXConcat
#define GXProject _hdr_GXProject
#define GXSetTevColorIn _hdr_GXSetTevColorIn
#define GXSetTevAlphaIn _hdr_GXSetTevAlphaIn
#define GXSetTevColorOp _hdr_GXSetTevColorOp
#define GXSetTevAlphaOp _hdr_GXSetTevAlphaOp
#define GXSetTevColor _hdr_GXSetTevColor
#define GXSetTevColorS10 _hdr_GXSetTevColorS10
#define GXSetTexCoordGen2 _hdr_GXSetTexCoordGen2
#define GXLoadTexMtxImm _hdr_GXLoadTexMtxImm
#define GXInitTexObjLOD _hdr_GXInitTexObjLOD
#define GXLoadTexObj _hdr_GXLoadTexObj
#define GXGetTexObjWidth _hdr_GXGetTexObjWidth
#define GXGetTexObjHeight _hdr_GXGetTexObjHeight
#define GXSetProjectionv _hdr_GXSetProjectionv
#define GXGetProjectionv _hdr_GXGetProjectionv
#include <wii/cx.h>
#include <wii/mtx.h>
#include <wii/gx.h>
#undef PSMTXConcat
#undef GXProject
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColor
#undef GXSetTevColorS10
#undef GXSetTexCoordGen2
#undef GXLoadTexMtxImm
#undef GXInitTexObjLOD
#undef GXLoadTexObj
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXSetProjectionv
#undef GXGetProjectionv
#define func_800586c8 _hdr_func_800586c8
#define hitCheckFilter _hdr_hitCheckFilter
#define spline_maketable _hdr_spline_maketable
#define spline_getvalue _hdr_spline_getvalue
#define animPoseSetFlagF0On _hdr_animPoseSetFlagF0On
#define spsndSFXOn _hdr_spsndSFXOn
#define spsndSFX_flagOn _hdr_spsndSFX_flagOn
#define spsndSetSfxPlayerPos _hdr_spsndSetSfxPlayerPos
#define spsndSFX_getIdPlayingName _hdr_spsndSFX_getIdPlayingName
#define winMgrAction _hdr_winMgrAction
#define winMgrSetParam _hdr_winMgrSetParam
#include <spm/animdrv.h>
#undef animPoseSetFlagF0On
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/item_data_ids.h>
#include <spm/lz_embedded.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/parse.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/winmgr.h>
#include <spm/wpadmgr.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <wii/tpl.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#undef func_800586c8
#undef hitCheckFilter
#undef spline_maketable
#undef spline_getvalue
#undef spsndSFXOn
#undef spsndSFX_flagOn
#undef spsndSetSfxPlayerPos
#undef spsndSFX_getIdPlayingName
#undef winMgrAction
#undef winMgrSetParam

extern "C" {

void animPoseSetFlagF0On(s32 id, u32 flag);
void GXProject(f32 x, f32 y, f32 z, Mtx34 mtx, f32 * pm, f32 * vp, f32 * sx, f32 * sy, f32 * sz);
void GXGetProjectionv(f32 * p);
void GXSetProjectionv(const f32 * p);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
s32 rand(void);
void loadMapdataBin(const char * name);
s32 hitCheckFilter(s32 (*filter)(void *, void *), f32 * hx, f32 * hy, f32 * hz, f32 * dist, f32 * nx, f32 * ny, f32 * nz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
void hudUnhideAlt(void);
void hudHide(void);
void hudUnhide(void);
void func_80199c74(void);
void func_80199c88(void);
void func_80199b0c(void);
void func_80199b5c(void);
s32 func_80199cf8(void);
void func_80193860(s32);
void func_80193874(s32);
s32 func_800b99f4(s32, s32);
s32 func_800b9a90(s32);
void func_800b9ab8(s32, s32);
void func_800611d8(s32);
void func_80095244(EffEntry * eff, f32 x, f32 y, f32 z);
void func_80095258(EffEntry * eff, f32 * x, f32 * y, f32 * z);
void func_80095278(EffEntry * eff, s32 * out);
void func_800952d8(EffEntry * eff, s32 val);
void func_800ad9a0(s32, f32 x, f32 y, f32 z, f32 scale);
s32 func_800acc54(s32);
s32 func_800accd4(s32);
s32 func_800af230(s32);
s32 func_800af2b0(s32);
s32 spsndSFXOn(const char * name);
void spsndSFX_flagOn(s32 sfxId, u32 flag);
void spsndSetSfxPlayerPos(s32 id, Vec3 * pos);
s32 spsndSFX_getIdPlayingName(const char * name);
void GXGetProjectionv(f32 * p);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void GXSetTevColor(s32 reg, const GXColor * color);
void GXSetTevColorS10(s32 reg, const GXColorS10 * color);
void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, s32 normalize, u32 postMtx);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
void GXInitTexObjLOD(GXTexObj * obj, s32 minFilt, s32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 doEdgeLod, s32 maxAniso);
void GXLoadTexObj(GXTexObj * obj, s32 id);
u16 GXGetTexObjWidth(const GXTexObj * obj);
u16 GXGetTexObjHeight(const GXTexObj * obj);
const char * pausewinNumberToString(s32 num, s32 digits);
s32 func_80166ae0(void);
s32 func_8014701c(void);
s32 func_8003bc78(s32, s32, s32);
void func_800586c8(s32, Vec3 *, f32, f32, f32);
s32 func_8003c8a8(s32);
s32 func_8003c9d0(s32);
void func_8003c90c(s32);
void marioChgMot(s32);
s32 winMgrAction(s32 id);
void winMgrSetParam(s32 id, void * param);
void func_80182be8(void);
s32 func_80182cc8(void);
void func_80182cbc(void);
s32 func_80182bdc(void);

typedef struct
{
    /* 0x00 */ const char * mapName;
    /* 0x04 */ const char * msgName;
} RoomNameEntry;

typedef struct
{
    /* 0x00 */ const char * mapName;
    /* 0x04 */ const char * doorName;
    /* 0x08 */ s32 msgIdx;
} RoomNameDoorEntry;

typedef struct
{
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 subMode;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 alpha;
    /* 0x10 */ OSTime time;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 boxW;
    /* 0x20 */ f32 boxH;
    /* 0x24 */ u8 pad24[4];
} RoomNameWork;

typedef struct
{
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ s32 maxLen;
    /* 0x08 */ s32 done;
    /* 0x0C */ s32 winIds[2];
    /* 0x14 */ s32 curX;
    /* 0x18 */ s32 curY;
    /* 0x1C */ s32 len;
    /* 0x20 */ char text[32];
    /* 0x40 */ s32 cols;
    /* 0x44 */ s32 rows;
    /* 0x48 */ const char ** keys;
    /* 0x4C */ s32 keyCount;
} PasswordWork;

extern struct
{
    /* 0x0000 */ u8 pad0[0x4aa8];
    /* 0x4AA8 */ RoomNameEntry rooms[32];
    /* 0x4BA8 */ const char * msgs[24];
    /* 0x4C08 */ RoomNameDoorEntry doorRooms[28];
} lbl_8040b410;

typedef struct
{
    /* 0x000 */ const char * jpKeys[112];
    /* 0x1C0 */ u8 pad1c0[0x1f8 - 0x1c0];
    /* 0x1F8 */ const char * enKeys[112];
    /* 0x3B8 */ u8 pad3b8[0x3f0 - 0x3b8];
    /* 0x3F0 */ const char * jpNumKeys[12];
    /* 0x420 */ const char * enNumKeys[12];
    /* 0x450 */ WindowDesc winDescs[2];
} PasswordTable;
extern PasswordTable lbl_80410168;

static char lbl_8050c970[32];

typedef struct
{
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ OSTime unk8;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1c;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24[0x28 - 0x24];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ void * unk2c;
    /* 0x30 */ s32 unk30;
} Unk805ae010;

typedef struct
{
    s32 item;
    s32 weight;
} CookingMistakeEntry;

extern Unk805ae010 * lbl_805ae010;
extern s32 lbl_805ae014;
extern CookingMistakeEntry lbl_8040e44c[];
extern const char * lbl_8040bd08[32];
extern u8 lbl_8032c1b8[];
extern u8 lbl_8032ead0[];

typedef struct
{
    /* 0x00 */ u8 unk0[0xc];
    /* 0x0C */ s32 err;
    /* 0x10 */ u8 unk10[0x18 - 0x10];
} WPADInfo;

s32 WPADGetInfoAsync(s32 chan, WPADInfo * info, void (*callback)(s32, s32));

static WPADInfo lbl_8050c8b8[4];
static char lbl_8050c918[88];
static u8 lbl_805ae8d0[4];

EVT_DECLARE_USER_FUNC(func_800d378c, -1)
EVT_DECLARE_USER_FUNC(evt_sub_intpl_msec_init, -1)
EVT_DECLARE_USER_FUNC(evt_sub_intpl_msec_get_value, -1)
EVT_DECLARE_USER_FUNC(evt_sub_intpl_msec_get_value_para, -1)
EVT_DECLARE_USER_FUNC(evt_sub_spline_init, -1)
EVT_DECLARE_USER_FUNC(evt_sub_spline_get_value, -1)
EVT_DECLARE_USER_FUNC(evt_sub_spline_get_value_manual, -1)
EVT_DECLARE_USER_FUNC(evt_sub_spline_free, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_sincos, -1)
EVT_DECLARE_USER_FUNC(evt_sub_rumble_onoff, -1)
EVT_DECLARE_USER_FUNC(evt_sub_random, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_stopwatch, -1)
EVT_DECLARE_USER_FUNC(func_800d41a8, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_dist, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_dir, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_system_flag, -1)
EVT_DECLARE_USER_FUNC(func_800d4460, -1)
EVT_DECLARE_USER_FUNC(evt_key_get_button, -1)
EVT_DECLARE_USER_FUNC(evt_key_get_buttonrep, -1)
EVT_DECLARE_USER_FUNC(evt_key_get_buttontrg, -1)
void func_800d45ac(s32 chan, s32 result);
EVT_DECLARE_USER_FUNC(func_800d45dc, -1)
EVT_DECLARE_USER_FUNC(func_800d46a4, -1)
EVT_DECLARE_USER_FUNC(func_800d46d8, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_mapname, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_entername, -1)
EVT_DECLARE_USER_FUNC(evt_sub_set_entername, -1)
EVT_DECLARE_USER_FUNC(func_800d47e4, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_language, -1)
EVT_DECLARE_USER_FUNC(evt_sub_animgroup_async, -1)
EVT_DECLARE_USER_FUNC(evt_sub_file_async, -1)
EVT_DECLARE_USER_FUNC(evt_sub_load_mapdata_bin, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_fps, -1)
EVT_DECLARE_USER_FUNC(evt_sub_fmt_str_int, -1)
s32 func_800d4b4c(void * unk, void * obj);
EVT_DECLARE_USER_FUNC(func_800d4b60, -1)
EVT_DECLARE_USER_FUNC(evt_sub_hud_configure, -1)
EVT_DECLARE_USER_FUNC(func_800d4db0, -1)
EVT_DECLARE_USER_FUNC(func_800d4de4, -1)
EVT_DECLARE_USER_FUNC(func_800d4e48, -1)
void func_800d5004(s32 cameraId, void * param);
void func_800d52a8(s32 cameraId, void * param);
EVT_DECLARE_USER_FUNC(func_800d5588, -1)
EVT_DECLARE_USER_FUNC(func_800d59ac, -1)
EVT_DECLARE_USER_FUNC(func_800d59f0, -1)
EVT_DECLARE_USER_FUNC(func_800d5a24, -1)
EVT_DECLARE_USER_FUNC(func_800d5a60, -1)
EVT_DECLARE_USER_FUNC(func_800d5a94, -1)
EVT_DECLARE_USER_FUNC(func_800d5acc, -1)
EVT_DECLARE_USER_FUNC(func_800d5e80, -1)
EVT_DECLARE_USER_FUNC(func_800d6148, -1)
EVT_DECLARE_USER_FUNC(func_800d61ac, -1)
EVT_DECLARE_USER_FUNC(func_800d6230, -1)
EVT_DECLARE_USER_FUNC(func_800d6298, -1)
EVT_DECLARE_USER_FUNC(func_800d6308, -1)
EVT_DECLARE_USER_FUNC(func_800d6644, -1)
void func_800d6674(s32 cameraId, void * param);
EVT_DECLARE_USER_FUNC(evt_sub_display_room_name, -1)
EVT_DECLARE_USER_FUNC(func_800d776c, -1)
EVT_DECLARE_USER_FUNC(func_800d7858, -1)
EVT_DECLARE_USER_FUNC(evt_sub_get_save_name, -1)
EVT_DECLARE_USER_FUNC(evt_sub_zero_vector, -1)
EVT_DECLARE_USER_FUNC(evt_sub_item_select_menu, -1)
void func_800d7b9c(WinmgrEntry * entry);
void func_800d7e70(WinmgrEntry * entry);
void func_800d815c(WinmgrEntry * entry);
EVT_DECLARE_USER_FUNC(func_800d8498, -1)
EVT_DECLARE_USER_FUNC(func_800d8700, -1)

s32 func_800b6754(void);
void spline_maketable(s32 count, void * unk8, void * unk4, void * unkc);
void spline_getvalue(Vec3 * out, s32 count, void * unk8, void * unk4, void * unkc, f32 t);

typedef struct
{
    /* 0x00 */ s32 count;
    /* 0x04 */ void * unk4;
    /* 0x08 */ void * unk8;
    /* 0x0C */ void * unkc;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1c;
    /* 0x20 */ OSTime startTime;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2c[4];
} EvtSplineWork;

s32 func_800d378c(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], func_800b6754());
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_init(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    s32 min = evtGetValue(entry, args[1]);
    s32 max = evtGetValue(entry, args[2]);
    s32 msec = evtGetValue(entry, args[3]);
    entry->lw[11] = mode;
    entry->lw[12] = min;
    entry->lw[13] = max;
    entry->lw[15] = msec;
    *(OSTime *) &entry->unknown_0x18c[4] = entry->lifetime;
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_get_value(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    OSTime startTime = *(OSTime *) &entry->unknown_0x18c[4];
    s32 msec = (s32) OSTicksToMilliseconds((u64) (s64) ((s32) entry->lifetime - (s32) startTime));
    if (msec < entry->lw[15])
    {
        entry->lw[0] = (s32) intplGetValue(entry->lw[11], entry->lw[12], entry->lw[13], msec, entry->lw[15]);
        entry->lw[1] = 1;
    }
    else
    {
        entry->lw[0] = entry->lw[13];
        entry->lw[1] = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_get_value_para(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    OSTime startTime = *(OSTime *) &entry->unknown_0x18c[4];
    s32 msec = (s32) OSTicksToMilliseconds((u64) (s64) ((s32) entry->lifetime - (s32) startTime));
    if (msec < entry->lw[15])
    {
        evtSetFloat(entry, args[0], intplGetValue(entry->lw[11], entry->lw[12], entry->lw[13], msec, entry->lw[15]));
        evtSetValue(entry, args[1], 1);
    }
    else
    {
        evtSetFloat(entry, args[0], entry->lw[13]);
        evtSetValue(entry, args[1], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_init(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 arg0 = evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    void * arg2 = (void *) evtGetValue(entry, args[2]);
    s32 count = evtGetValue(entry, args[3]);
    s32 arg4 = evtGetValue(entry, args[4]);
    s32 arg5 = evtGetValue(entry, args[5]);

    EvtSplineWork * work = (EvtSplineWork *) __memAlloc(1, sizeof(EvtSplineWork));
    entry->lw[15] = (s32) work;
    work->count = count;
    work->unk4 = __memAlloc(1, (u32) (count * 4));
    work->unk8 = arg2;
    work->unkc = __memAlloc(1, (u32) (count * 12));
    spline_maketable(count, work->unk8, work->unk4, work->unkc);
    work->unk28 = arg0;
    work->unk18 = arg1;
    work->unk10 = 0;
    work->unk14 = arg4;
    work->unk1c = arg5;
    work->startTime = entry->lifetime;
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_get_value(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    EvtSplineWork * work = (EvtSplineWork *) entry->lw[15];
    f32 t;
    f32 msec;
    if (work->unk28 == 0)
    {
        t = intplGetValue(work->unk18, 0.0f, 1.0f, work->unk10, work->unk14);
    }
    else
    {
        msec = (f32) (u64) OSTicksToMilliseconds((u64) (entry->lifetime - work->startTime));
        t = intplGetValue(work->unk18, 0.0f, 1.0f, (s32) msec, work->unk1c);
    }

    Vec3 pos;
    spline_getvalue(&pos, work->count, work->unk8, work->unk4, work->unkc, t);
    evtSetValue(entry, args[0], (s32) (1024.0f * pos.x) - EVTDAT_FLOAT_BASE);
    evtSetValue(entry, args[1], (s32) (1024.0f * pos.y) - EVTDAT_FLOAT_BASE);
    evtSetValue(entry, args[2], (s32) (1024.0f * pos.z) - EVTDAT_FLOAT_BASE);
    work->unk10++;
    if (work->unk28 == 0)
    {
        if (work->unk10 <= work->unk14)
        {
            evtSetValue(entry, args[3], 1);
            return EVT_RET_CONTINUE;
        }
    }
    else
    {
        if (msec <= (f32) work->unk1c)
        {
            evtSetValue(entry, args[3], 1);
            return EVT_RET_CONTINUE;
        }
    }

    __memFree(1, work->unk4);
    __memFree(1, work->unkc);
    __memFree(1, work);
    evtSetValue(entry, args[3], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_get_value_manual(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    EvtSplineWork * work = (EvtSplineWork *) entry->lw[15];
    f32 val = (f32) evtGetValue(entry, args[0]);
    f32 denom = work->unk28 != 0 ? (f32) work->unk1c : (f32) work->unk14;
    Vec3 pos;
    spline_getvalue(&pos, work->count, work->unk8, work->unk4, work->unkc, val / denom);
    evtSetValue(entry, args[1], (s32) (1024.0f * pos.x) - EVTDAT_FLOAT_BASE);
    evtSetValue(entry, args[2], (s32) (1024.0f * pos.y) - EVTDAT_FLOAT_BASE);
    evtSetValue(entry, args[3], (s32) (1024.0f * pos.z) - EVTDAT_FLOAT_BASE);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_free(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtSplineWork * work = (EvtSplineWork *) entry->lw[15];
    __memFree(1, work->unk4);
    __memFree(1, work->unkc);
    __memFree(1, work);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_sincos(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    f32 angle = evtGetFloat(entry, args[0]);
    f32 s = (f32) sin(3.141592f * angle / 180.0f);
    evtSetValue(entry, args[1], (s32) (1024.0f * s) - EVTDAT_FLOAT_BASE);
    f32 c = (f32) cos(3.141592f * angle / 180.0f);
    evtSetValue(entry, args[2], (s32) (1024.0f * c) - EVTDAT_FLOAT_BASE);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_rumble_onoff(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    s32 controller = evtGetValue(entry, args[1]);
    switch (on)
    {
        case 0:
            wpadRumbleOn(controller);
            break;
        case 1:
            wpadRumbleOff(controller);
            break;
        case 2:
            wpadRumbleOff(controller);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_random(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 max = evtGetValue(entry, args[0]);
    evtSetValue(entry, args[1], rand() % (max + 1));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_stopwatch(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    EvtEntry * target = evtGetPtrID(evtGetValue(entry, args[0]));
    s32 msec = (s32) OSTicksToMilliseconds(target->lifetime);
    if (msec > 600000)
    {
        msec = 600000;
    }
    evtSetValue(entry, args[1], msec);
    return EVT_RET_CONTINUE;
}

s32 func_800d41a8(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[1], sysMsec2Frame(evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_dist(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    f32 x1 = evtGetValue(entry, args[0]);
    f32 z1 = evtGetValue(entry, args[1]);
    f32 x2 = evtGetValue(entry, args[2]);
    f32 z2 = evtGetValue(entry, args[3]);
    evtSetFloat(entry, args[4], distABf(x1, z1, x2, z2));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_dir(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    f32 x1 = evtGetValue(entry, args[0]);
    f32 z1 = evtGetValue(entry, args[1]);
    f32 x2 = evtGetValue(entry, args[2]);
    f32 z2 = evtGetValue(entry, args[3]);
    evtSetFloat(entry, args[4], angleABf(x1, z1, x2, z2));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_system_flag(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], (s32) gp->flags);
    return EVT_RET_CONTINUE;
}

s32 func_800d4460(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtGetValue(entry, args[0]);
    evtSetValue(entry, args[1], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_key_get_button(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[1], (s32) wpadGetButtonsHeld(evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

s32 evt_key_get_buttonrep(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[1], (s32) wpadGetButtonsHeldRepeat(evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

s32 evt_key_get_buttontrg(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[1], (s32) wpadGetButtonsPressed(evtGetValue(entry, args[0])));
    return EVT_RET_CONTINUE;
}

void func_800d45ac(s32 chan, s32 result)
{
    if (result != 0)
    {
        lbl_8050c8b8[chan].err = 0;
    }
    lbl_805ae8d0[chan] = 1;
}

s32 func_800d45dc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 chan = evtGetValue(entry, args[0]);
    if (firstRun)
    {
        entry->tempS[0] = 0;
        lbl_805ae8d0[chan] = 0;
        WPADGetInfoAsync(chan, &lbl_8050c8b8[chan], func_800d45ac);
    }
    if (lbl_805ae8d0[chan] == 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    evtSetValue(entry, args[1], lbl_8050c8b8[chan].err != 0);
    return EVT_RET_CONTINUE;
}

s32 func_800d46a4(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetFloat(entry, args[0], gp->gameSpeed);
    return EVT_RET_CONTINUE;
}

s32 func_800d46d8(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    gp->gameSpeed = evtGetFloat(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_mapname(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    const char * mapName = evtGetValue(entry, args[0]) == 0 ? gp->mapName : gp->prevMapName;
    evtSetValue(entry, args[1], (s32) mapName);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_entername(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], (s32) gp->doorName);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_set_entername(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    strcpy(gp->doorName, (const char *) evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800d47e4(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 sx, sy, sz;
    GXProject(x, y, z, cam->viewMtx, cam->projection, cam->viewport, &sx, &sy, &sz);
    if (mode != 0)
    {
        sx -= 304.0f;
        sy = 240.0f - sy;
        sx *= ((f32) gp->framebufferHeight * cam->aspect) / (f32) gp->framebufferWidth;
    }
    evtSetFloat(entry, args[4], sx);
    evtSetFloat(entry, args[5], sy);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_language(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], gp->language);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_animgroup_async(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    return animGroupBaseAsync((const char *) evtGetValue(entry, args[0]), 0, 0) != 0;
}

s32 evt_sub_file_async(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 fileType = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    return fileAsyncf(fileType, 0, "%s/%s", getSpmarioDVDRoot(), name) != 0;
}

s32 evt_sub_load_mapdata_bin(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    loadMapdataBin((const char *) evtGetValue(entry, args[0]));
    return 1;
}

s32 evt_sub_get_fps(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], gp->fps);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_fmt_str_int(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    const char * str = (const char *) evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    sprintf(lbl_8050c918, "%s_%d", str, val);
    evtSetValue(entry, args[2], (s32) lbl_8050c918);
    return EVT_RET_CONTINUE;
}

s32 func_800d4b4c(void * unk, void * obj)
{
    (void) unk;
    return !(((u32 *) obj)[1] & 0x80000000U) ? 1 : 0;
}

s32 func_800d4b60(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    f32 dx = evtGetFloat(entry, args[3]);
    f32 dy = evtGetFloat(entry, args[4]);
    f32 dz = evtGetFloat(entry, args[5]);
    f32 hx, hy, hz;
    f32 dist = evtGetFloat(entry, args[6]);
    f32 nx, ny, nz;
    if (hitCheckFilter(func_800d4b4c, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y, z, dx, dy, dz) != 0)
    {
        evtSetFloat(entry, args[7], hx);
        evtSetFloat(entry, args[8], hy);
        evtSetFloat(entry, args[9], hz);
        evtSetFloat(entry, args[10], dist);
    }
    else
    {
        evtSetFloat(entry, args[7], 0.0f);
        evtSetFloat(entry, args[8], 0.0f);
        evtSetFloat(entry, args[9], 0.0f);
        evtSetFloat(entry, args[10], -1.0f);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_hud_configure(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    switch (evtGetValue(entry, args[0]))
    {
        case 0:
            hudUnhideAlt();
            break;
        case 1:
            hudHide();
            break;
        case 2:
            hudUnhide();
            break;
        case 3:
            func_80199c74();
            break;
        case 4:
            func_80199c88();
            break;
        case 5:
            func_80199b0c();
            break;
        case 6:
            func_80199b5c();
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800d4db0(EvtEntry * entry, bool firstRun)
{
    (void) entry;
    (void) firstRun;
    return func_80199cf8() != 0 ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 func_800d4de4(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 a = evtGetValue(entry, args[0]);
    s32 b = evtGetValue(entry, args[1]);
    if (a != 0)
    {
        func_80193874(b);
    }
    else
    {
        func_80193860(b);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800d4e48(EvtEntry * entry, bool firstRun)
{
    (void) entry;
    if (firstRun)
    {
        lbl_805ae010->unk0 = 0;
        lbl_805ae010->unk4 = 0;
        lbl_805ae010->unk10 = 0;
        lbl_805ae010->unk28 = 0;
        lbl_805ae010->unk20 = -1;
        s32 i;
        for (i = 0; i < 32; i++)
        {
            if (strcmp(gp->mapName, lbl_8040bd08[i]) == 0)
            {
                break;
            }
        }
        if (i < 32)
        {
            lbl_805ae010->unk14 = i / 4 + 1;
            lbl_805ae010->unk18 = i % 4 + 1;
        }
        else
        {
            lbl_805ae010->unk14 = 6;
            lbl_805ae010->unk18 = 1;
        }
        lbl_805ae010->unk2c = __memAlloc(1, CXGetUncompressedSize(lbl_8032c1b8));
        CXUncompressLZ(lbl_8032c1b8, lbl_805ae010->unk2c);
        TPLBind((TPLHeader *) lbl_805ae010->unk2c);
        lbl_805ae010->unk30 = 0;
    }
    char buf[64];
    sprintf(buf, "etc_opening%d", lbl_805ae010->unk14);
    if (animGroupBaseAsync(buf, 0, 0) == 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    lbl_805ae010->unk20 = animPoseEntry(buf, 0);
    animPoseSetAnim(lbl_805ae010->unk20, "S_1", 1);
    animPoseMain(lbl_805ae010->unk20);
    return EVT_RET_CONTINUE;
}

void func_800d5004(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_805ae010->unk10 == 0)
    {
        return;
    }
    if ((lbl_805ae010->unk4 & 1) != 0)
    {
        return;
    }
    if (lbl_805ae010->unk20 == -1)
    {
        return;
    }
    char buf[64];
    Mtx34 mtx;
    Mtx34 scaleMtx;
    const f32 offsets[8] = { 128.0f, 128.0f, 128.0f, 128.0f, 144.0f, 128.0f, 128.0f, 176.0f };
    PSMTXTrans(mtx, 0.0f, 75.0f + (-240.0f + offsets[(u32)(lbl_805ae010->unk14 - 1)] / 2.0f), 0.0f);
    animPoseMain(lbl_805ae010->unk20);
    animPoseSetFlagF0On(lbl_805ae010->unk20, 0x2000);
    animPoseSetMaterialEvtColor(lbl_805ae010->unk20, (GXColor){ 0xff, 0xff, 0xff, (u8) (lbl_805ae010->unk10 / 2) });
    animPoseDrawMtx(lbl_805ae010->unk20, mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(lbl_805ae010->unk20, mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(lbl_805ae010->unk20, mtx, 3, 0.0f, 1.0f);
    sprintf(buf, "sub_title_stg%d_%d", lbl_805ae010->unk14, lbl_805ae010->unk18);
    const char * msg = msgSearch(buf);
    f32 width = (u16) FontGetMessageWidth(msg);
    f32 maxWidth = 400.0f;
    if (width > maxWidth)
    {
        PSMTXTrans(mtx, -maxWidth / 2.0f, -130.0f, 0.0f);
        PSMTXScale(scaleMtx, maxWidth / width, 1.0f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);
    }
    else
    {
        PSMTXTrans(mtx, -width / 2.0f, -130.0f, 0.0f);
    }
    FontDrawStart_alpha((u8) lbl_805ae010->unk28);
    GXColor textColor = { 0xff, 0xff, 0xff, 0xff };
    FontDrawColor(&textColor);
    FontDrawEdge();
    FontDrawStringMtx(mtx, msg);
}

void func_800d52a8(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (!(camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9))
    {
        return;
    }
    if (lbl_805ae010->unk30 == 0)
    {
        return;
    }
    if ((lbl_805ae010->unk4 & 1) != 0)
    {
        return;
    }
    if (strcmp(gp->mapName, "ls1_01") == 0)
    {
        return;
    }
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    f32 projv[7];
    GXGetProjectionv(projv);
    GXSetProjection(cam->projMtx, cam->projectionType);
    f32 fbH = (f32) gp->framebufferHeight;
    f32 fbW = (f32) gp->framebufferWidth;
    f32 h = fbH * 1.2f;
    f32 w = cam->aspect * fbH;
    f32 border = (w - fbW) / 2.0f;
    GXColor color = { 0x00, 0x00, 0x00, 0xff };
    color.a = (u8) lbl_805ae010->unk30;
    gxsubInit();
    {
        GXColor c = color;
        gxsubDrawQuad(-w / 2.0f, h / 2.0f, border / 2.0f, h, &c);
    }
    {
        GXColor c = color;
        gxsubDrawQuad(w / 2.0f, h / 2.0f, -border / 2.0f, h, &c);
    }
    w -= border;
    gxsubInit_Tpl((TPLHeader *) lbl_805ae010->unk2c);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xa);
    f32 tw = gxsubGetTexWidth(0);
    f32 th = gxsubGetTexHeight(0);
    gxsubEnableTexAlpha();
    {
        GXColor c = color;
        gxsubDrawTexture(0, -w / 2.0f, h / 2.0f, w - tw, h - th, &c);
    }
    gxsubEnableTexAlpha();
    {
        GXColor c = color;
        gxsubDrawTexture(0, w / 2.0f, h / 2.0f, -tw, h - th, &c);
    }
    gxsubEnableTexAlpha();
    {
        GXColor c = color;
        gxsubDrawTexture(0, -w / 2.0f, -h / 2.0f, w - tw, -th, &c);
    }
    gxsubEnableTexAlpha();
    {
        GXColor c = color;
        gxsubDrawTexture(0, w / 2.0f, -h / 2.0f, -tw, -th, &c);
    }
    GXSetProjectionv(projv);
    if (lbl_805ae010->unk30 != 0xff)
    {
        lbl_805ae010->unk30 -= 3;
        if (lbl_805ae010->unk30 < 0)
        {
            lbl_805ae010->unk30 = 0;
        }
    }
}

s32 func_800d5588(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    switch (lbl_805ae010->unk0)
    {
        case 0:
            break;
        case 1:
            lbl_805ae010->unk1c = func_800b99f4(lbl_805ae010->unk14, lbl_805ae010->unk18);
            spsndSFXOn("SFX_EVT_AREA_START_MOJI1");
            lbl_805ae010->unk0++;
            break;
        case 2:
            if (func_800b9a90(lbl_805ae010->unk1c) != 0)
            {
                lbl_805ae010->unk8 = entry->lifetime;
                lbl_805ae010->unk0++;
            }
            break;
        case 3:
            if (OSTicksToMilliseconds((u32) entry->lifetime - (u32) lbl_805ae010->unk8) >= 3000)
            {
                lbl_805ae010->unk8 = entry->lifetime;
                lbl_805ae010->unk0++;
            }
            break;
        case 4:
            if (val == 0)
            {
                u32 ms = OSTicksToMilliseconds((u32) entry->lifetime - (u32) lbl_805ae010->unk8);
                if (ms > 1500)
                {
                    ms = 1500;
                }
                if (ms < 1000)
                {
                    lbl_805ae010->unk10 = (s32) intplGetValue(11, 0.0f, 255.0f, (s32) ms, 1000);
                }
                else
                {
                    lbl_805ae010->unk10 = 0xff;
                }
                if (ms > 500)
                {
                    lbl_805ae010->unk28 = (s32) intplGetValue(11, 0.0f, 255.0f, (s32) (ms - 500), 1000);
                }
                if (ms >= 1500)
                {
                    lbl_805ae010->unk8 = entry->lifetime;
                    lbl_805ae010->unk0++;
                }
            }
            else
            {
                lbl_805ae010->unk8 = entry->lifetime;
                lbl_805ae010->unk0++;
            }
            break;
        case 5:
            if (OSTicksToMilliseconds((u32) entry->lifetime - (u32) lbl_805ae010->unk8) > 6700 ||
                (wpadGetButtonsPressed(0) & 0x300))
            {
                if (strcmp(gp->mapName, "he1_01") == 0 || strcmp(gp->mapName, "mi1_01") == 0 ||
                    strcmp(gp->mapName, "ta1_01") == 0 || strcmp(gp->mapName, "sp1_01") == 0 ||
                    strcmp(gp->mapName, "gn1_01") == 0 || strcmp(gp->mapName, "wa1_01") == 0 ||
                    strcmp(gp->mapName, "an1_01") == 0 || strcmp(gp->mapName, "ls1_01") == 0)
                {
                    func_800b9ab8(lbl_805ae010->unk1c, 0);
                    lbl_805ae010->unk1c = 0;
                }
                lbl_805ae010->unk0++;
            }
            break;
        case 6:
            break;
        case 50:
            if (lbl_805ae010->unk1c != 0)
            {
                func_800b9ab8(lbl_805ae010->unk1c, 1);
            }
            animPoseRelease(lbl_805ae010->unk20);
            lbl_805ae010->unk20 = -1;
            lbl_805ae010->unk10 = 0;
            lbl_805ae010->unk0++;
            break;
        case 100:
            __memFree(1, lbl_805ae010->unk2c);
            return EVT_RET_CONTINUE;
    }
    dispEntry(CAM_ID_2D, 4, 0.0f, func_800d5004, 0);
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
    {
        dispEntry(CAM_ID_12, 14, 0.0f, func_800d52a8, 0);
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800d59ac(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 state = evtGetValue(entry, args[0]);
    if (state == lbl_805ae010->unk0)
    {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800d59f0(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    lbl_805ae010->unk0 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800d5a24(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    lbl_805ae010->unk4 |= evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800d5a60(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    lbl_805ae010->unk30 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

s32 func_800d5a94(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    func_800611d8(evtGetValue(entry, args[0]) == 0);
    return EVT_RET_CONTINUE;
}

s32 func_800d5acc(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    s32 item1 = evtGetValue(entry, args[1]);
    s32 item2 = evtGetValue(entry, args[2]);
    s32 result = 0xaf;

    if (item1 == 0x56 || item2 == 0x56)
    {
        s32 total = 0;
        s32 i = 0;
        while (lbl_8040e44c[i].item != -1)
        {
            total += lbl_8040e44c[i].weight;
            i++;
        }
        s32 r = irand(total - 1);
        i = 0;
        s32 sum = lbl_8040e44c[0].weight;
        while (sum <= r)
        {
            i++;
            sum += lbl_8040e44c[i].weight;
        }
        evtSetValue(entry, args[3], lbl_8040e44c[i].item);
        return EVT_RET_CONTINUE;
    }

    CXParsedHeader header = CXGetCompressionHeader(cookingText);
    SmartAllocation * alloc = smartAlloc(header.decompSize, 1);
    CXUncompressLZ(cookingText, alloc->data);
    parseInit((const char *) alloc->data, header.decompSize);

    if (type == 0)
    {
        while (parsePush("<cooking_x1>"))
        {
            char name[128];
            parseTagGet1("<item>", 0, name);
            s32 item = itemTypeNameToId(name);
            SPM_ASSERT_(3286, item >= ITEM_ID_USE_START && item < ITEM_ID_USE_MAX, "そんなアイテムはありません [%s][%d]", name, item);
            parseTagGet1("<cook>", 0, name);
            s32 cook = itemTypeNameToId(name);
            SPM_ASSERT_(3290, cook >= ITEM_ID_USE_START && cook < ITEM_ID_USE_MAX, "そんなアイテムはありません [%s][%d]", name, cook);
            if (item == item1)
            {
                result = cook;
                break;
            }
            parsePopNext();
        }
    }
    else
    {
        while (parsePush("<cooking_x2>"))
        {
            char name[128];
            parseTagGet1("<item>", 0, name);
            s32 item = itemTypeNameToId(name);
            SPM_ASSERT_(3309, item >= ITEM_ID_USE_START && item < ITEM_ID_USE_MAX, "そんなアイテムはありません [%s][%d]", name, item);
            parseTagGet1("<item2>", 0, name);
            s32 itemB = itemTypeNameToId(name);
            SPM_ASSERT_(3313, itemB >= ITEM_ID_USE_START && itemB < ITEM_ID_USE_MAX, "そんなアイテムはありません [%s][%d]", name, itemB);
            parseTagGet1("<cook>", 0, name);
            s32 cook = itemTypeNameToId(name);
            SPM_ASSERT_(3317, cook >= ITEM_ID_USE_START && cook < ITEM_ID_USE_MAX, "そんなアイテムはありません [%s][%d]", name, cook);
            if (item == item1 && itemB == item2)
            {
                result = cook;
                break;
            }
            if (itemB == item1 && item == item2)
            {
                result = cook;
                break;
            }
            parsePopNext();
        }
    }

    parsePop();
    smartFree(alloc);
    evtSetValue(entry, args[3], result);
    return EVT_RET_CONTINUE;
}

s32 func_800d5e80(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    EffEntry * eff = effNameToPtr(name);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    f32 h = evtGetFloat(entry, args[4]);
    s32 time = evtGetValue(entry, args[5]);
    f32 * sx = (f32 *) &entry->unknown_0x80[0];
    f32 * sy = (f32 *) &entry->unknown_0x80[4];
    f32 * sz = (f32 *) &entry->unknown_0x80[8];
    MobjEntry * mobj = NULL;
    if (evtGetValue(entry, LF(1)) != 0)
    {
        mobj = mobjNameToPtr(name);
    }
    if (firstRun)
    {
        if (mobj == NULL)
        {
            func_80095258(eff, sx, sy, sz);
        }
        else
        {
            *sx = mobj->pos.x;
            *sy = mobj->pos.y;
            *sz = mobj->pos.z;
        }
        f32 a = -4.0f * h;
        f32 b = (y - *sy) - a;
        *(OSTime *) &entry->unknown_0x18c[4] = entry->lifetime;
        *(f32 *) &entry->tempS[1] = a;
        *(f32 *) &entry->tempS[2] = b;
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) entry->lifetime - (u32) *(OSTime *) &entry->unknown_0x18c[4]);
    if (elapsed < time)
    {
        f32 t = (f32) elapsed / (f32) time;
        f32 curX, curY, curZ;
        curX = *sx * (1.0f - t) + x * t;
        curZ = *sz * (1.0f - t) + z * t;
        curY = *sy + t * (*(f32 *) &entry->tempS[1] * t + *(f32 *) &entry->tempS[2]);
        if (mobj == NULL)
        {
            func_80095244(eff, curX, curY, curZ);
        }
        else
        {
            Vec3 pos = { curX, curY, curZ };
            mobj->pos = pos;
        }
        Vec3 sfxPos = { curX, curY, curZ };
        spsndSetSfxPlayerPos(spsndSFX_getIdPlayingName("SFX_EVT_PUREHEART1"), &sfxPos);
        return EVT_RET_BLOCK_WEAK;
    }

    if (mobj == NULL)
    {
        func_80095244(eff, x, y, z);
    }
    else
    {
        Vec3 pos = { x, y, z };
        mobj->pos = pos;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800d6148(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    func_800952d8(effNameToPtr(name), val);
    return EVT_RET_CONTINUE;
}

s32 func_800d61ac(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    EffEntry * eff = effNameToPtr((const char *) evtGetValue(entry, args[0]));
    s32 type;
    func_80095278(eff, &type);
    f32 x, y, z;
    func_80095258(eff, &x, &y, &z);
    func_800ad9a0(type % 8, x, y, z, 1.0f);
    return EVT_RET_CONTINUE;
}

s32 func_800d6230(EvtEntry * entry, bool firstRun)
{
    if (firstRun)
    {
        entry->tempS[0] = func_800acc54(0);
        spsndSFXOn("SFX_EVT_PUREHEART_GET_MOJI1");
    }
    if (func_800accd4(entry->tempS[0]) == 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800d6298(EvtEntry * entry, bool firstRun)
{
    if (firstRun)
    {
        entry->tempS[0] = func_800af230(0);
    }
    if (func_800af2b0(entry->tempS[0]) == 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    spsndSFX_flagOn(spsndSFXOn("SFX_EVT_MAP_CLEAR_MOJI1"), 0x204);
    return EVT_RET_CONTINUE;
}

s32 func_800d6308(EvtEntry * entry, bool firstRun)
{
    if (firstRun)
    {
        entry->tempS[0] = 0;
    }
    switch (entry->tempS[0])
    {
        case 0:
            fileAsyncf(0, 0, "%s/ls4_12.bin", getMapdataDvdRoot());
            break;
        case 10:
            animGroupBaseAsync("e_jigen", 0, 0);
            break;
        case 20:
            animGroupBaseAsync("e_2D_manera2", 0, 0);
            break;
        case 30:
            animGroupBaseAsync("e_2D_manera3", 0, 0);
            break;
        case 40:
            animGroupBaseAsync("e_2D_manera4", 0, 0);
            break;
        case 50:
            animGroupBaseAsync("e_2D_manera5", 0, 0);
            break;
        case 60:
            animGroupBaseAsync("e_2D_manera6", 0, 0);
            break;
        case 70:
            animGroupBaseAsync("e_2D_manera7", 0, 0);
            break;
        case 80:
            animGroupBaseAsync("e_2D_manera8", 0, 0);
            break;
        case 90:
            animGroupBaseAsync("e_2D_manera9", 0, 0);
            break;
        case 100:
            animGroupBaseAsync("e_2D_manera10", 0, 0);
            break;
        case 110:
            animGroupBaseAsync("e_ddtas", 0, 0);
            break;
        case 120:
            animGroupBaseAsync("p_wii_luigi_e", 0, 0);
            break;
        case 130:
            animGroupBaseAsync("p_wii_kuppa_e", 0, 0);
            break;
        case 140:
            animGroupBaseAsync("p_wii_peach_e", 0, 0);
            break;
        case 150:
            animGroupBaseAsync("n_yogen", 0, 0);
            break;
        case 160:
            animGroupBaseAsync("n_nasta", 0, 0);
            break;
        case 170:
            animGroupBaseAsync("e_dmen", 0, 0);
            break;
        case 180:
            return EVT_RET_CONTINUE;
    }
    entry->tempS[0]++;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800d6644(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    lbl_805ae014 = evtGetValue(entry, args[0]);
    return EVT_RET_CONTINUE;
}

void func_800d6674(s32 cameraId, void * param)
{
    (void) cameraId;
    RoomNameWork * work = (RoomNameWork *) param;
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    const char * fallback = gp->language != 0 ? "???" : "\x81\x48\x81\x48\x81\x48";
    const char * msg = NULL;
    f32 x = 0.0f;
    f32 y = 0.0f;

    switch (work->mode)
    {
        case 0:
        {
            x = -310.0f;
            y = -105.0f;
            work->boxW = 312.0f;
            work->boxH = 120.0f;
            s32 i;
            for (i = 0; i < 32; i++)
            {
                if (strcmp(gp->mapName, lbl_8040b410.rooms[i].mapName) == 0)
                {
                    break;
                }
            }
            if (i < 32)
            {
                msg = msgSearch(lbl_8040b410.rooms[i].msgName);
            }
            else
            {
                msg = fallback;
            }
            break;
        }
        case 1:
        {
            x = -300.0f;
            y = -145.0f;
            work->boxW = 288.0f;
            work->boxH = 72.0f;
            if (work->subMode == 23)
            {
                u32 i;
                for (i = 0; i < 28; i++)
                {
                    if (lbl_8040b410.doorRooms[i].doorName != NULL &&
                        strcmp(gp->mapName, lbl_8040b410.doorRooms[i].mapName) == 0 &&
                        strcmp(gp->doorName, lbl_8040b410.doorRooms[i].doorName) == 0)
                    {
                        break;
                    }
                }
                if (i < 28)
                {
                    msg = msgSearch(lbl_8040b410.msgs[lbl_8040b410.doorRooms[i].msgIdx]);
                }
                else
                {
                    for (i = 0; i < 28; i++)
                    {
                        if (lbl_8040b410.doorRooms[i].doorName == NULL &&
                            strcmp(gp->mapName, lbl_8040b410.doorRooms[i].mapName) == 0)
                        {
                            break;
                        }
                    }
                    if (i < 28)
                    {
                        msg = msgSearch(lbl_8040b410.msgs[lbl_8040b410.doorRooms[i].msgIdx]);
                    }
                    else
                    {
                        msg = NULL;
                    }
                }
            }
            else if (work->subMode == 6)
            {
                s32 floor = evtGetValue(NULL, GSW(1));
                if (floor > 100)
                {
                    floor -= 100;
                }
                char buf[256];
                sprintf(buf, msgSearch("mac"), pausewinNumberToString(floor, 3));
                msg = buf;
            }
            else
            {
                msg = msgSearch(lbl_8040b410.msgs[work->subMode]);
            }
            break;
        }
    }

    if (msg == NULL)
    {
        return;
    }

    if (cam->flag & CAMFLAG_16_9)
    {
        x *= ((f32) gp->framebufferHeight * cam->aspect) / 608.0f;
    }

    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 7);
    GXSetZMode(0, 7, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);

    f32 rndY = (f32) (rand() % 256) / work->boxH;
    f32 rndX = (f32) (rand() % 64) / work->boxW;
    Mtx34 texMtx, scaleMtx;
    PSMTXTrans(texMtx, rndY, rndX, 0.0f);
    PSMTXScale(scaleMtx, 0.2f, 0.2f, 1.0f);
    PSMTXConcat(texMtx, scaleMtx, texMtx);
    GXLoadTexMtxImm(texMtx, 0x21, 1);

    GXSetNumTevStages(3);
    GXSetTevOrder(0, 1, 1, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xf);
    GXSetTevAlphaIn(0, 4, 7, 7, 1);

    GXSetTevOrder(1, 0, 0, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xf, 0xf, 0xf, 8);
    GXSetTevAlphaIn(1, 7, 0, 4, 7);

    GXSetTevOrder(2, 0xff, 0xff, 0xff);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevColorIn(2, 0xf, 0, 4, 0xf);
    GXSetTevAlphaIn(2, 7, 0, 2, 7);

    GXColorS10 tevColorS10 = { 0, 0, 0, (s16) work->alpha };
    GXSetTevColorS10(1, &tevColorS10);

    GXTexObj texObj;
    iconGetTexObj2(&texObj, 0x16e, 1, 1);
    GXInitTexObjLOD(&texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&texObj, 1);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    if (work->mode == 0)
    {
        f32 bx = x + 5.0f;
        f32 by = y - 5.0f;
        PSMTXIdentity(texMtx);
        GXLoadTexMtxImm(texMtx, 0x1e, 1);
        for (s32 pass = 1; pass >= 0; pass--)
        {
            f32 off = (f32) (pass * 5);
            for (s32 i = 0; i < 2; i++)
            {
                if (i == 0)
                {
                    iconGetTexObj(&texObj, 0x172);
                    GXLoadTexObj(&texObj, 0);
                }
                else
                {
                    iconGetTexObj(&texObj, 0x171);
                    GXLoadTexObj(&texObj, 0);
                }
                if (i == 0)
                {
                    if (pass != 0)
                    {
                        GXColor c = { 0x00, 0x00, 0x00, 0x30 };
                        GXSetTevColor(2, &c);
                    }
                    else
                    {
                        GXColor c = { 0xff, 0xff, 0xff, 0x7f };
                        GXSetTevColor(2, &c);
                    }
                }
                else
                {
                    if (pass != 0)
                    {
                        GXColor c = { 0x00, 0x00, 0x00, 0x60 };
                        GXSetTevColor(2, &c);
                    }
                    else
                    {
                        GXColor c = { 0xff, 0xff, 0xff, 0xff };
                        GXSetTevColor(2, &c);
                    }
                }
                PSMTXTrans(texMtx, bx + off, by - off, 0.0f);
                PSMTXConcat(cam->viewMtx, texMtx, texMtx);
                GXLoadPosMtxImm(texMtx, 0);
                GXSetCurrentMtx(0);
                GXBegin(0x80, 0, 4);
#ifdef TARGET_PC
                extern void GXPosition3f32(f32 x, f32 y, f32 z);
                extern void GXTexCoord2f32(f32 s, f32 t);
                extern void GXEnd(void);
                GXPosition3f32(0.0f, 0.0f, 0.0f); GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(work->boxW, 0.0f, 0.0f); GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(work->boxW, -work->boxH, 0.0f); GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(0.0f, -work->boxH, 0.0f); GXTexCoord2f32(0.0f, 1.0f);
                GXEnd();
#else
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = work->boxW;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = work->boxW;
                *(volatile f32 *) 0xCC008000 = -work->boxH;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = -work->boxH;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
#endif
            }
        }
    }
    else
    {
        f32 bx = x + 5.0f;
        f32 by = y - 5.0f;
        for (s32 pass = 1; pass >= 0; pass--)
        {
            if (pass != 0)
            {
                GXColor c = { 0x00, 0x00, 0x00, 0x30 };
                GXSetTevColor(2, &c);
            }
            else
            {
                GXColor c = { 0xff, 0xff, 0xff, 0x7f };
                GXSetTevColor(2, &c);
            }
            f32 off = (f32) (pass * 5);
            PSMTXTrans(texMtx, bx + off, by - off, 0.0f);
            PSMTXConcat(cam->viewMtx, texMtx, texMtx);
            GXLoadPosMtxImm(texMtx, 0);
            GXSetCurrentMtx(0);
            f32 curX = 0.0f;
            f32 curY = 0.0f;
            for (s32 piece = 0; piece < 3; piece++)
            {
                f32 pw, ph;
                if (piece == 0)
                {
                    iconGetTexObj2(&texObj, 0x16f, 2, 0);
                    GXLoadTexObj(&texObj, 0);
                    pw = (f32) (u16) GXGetTexObjWidth(&texObj);
                    ph = (f32) (u16) GXGetTexObjHeight(&texObj);
                    PSMTXScale(texMtx, pw / pw, ph / ph, 1.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                }
                else if (piece == 1)
                {
                    iconGetTexObj2(&texObj, 0x170, 0, 0);
                    GXLoadTexObj(&texObj, 0);
                    f32 tw = (f32) (u16) GXGetTexObjWidth(&texObj);
                    pw = work->boxW - 32.0f;
                    ph = (f32) (u16) GXGetTexObjHeight(&texObj);
                    PSMTXScale(texMtx, pw / tw, ph / ph, 1.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                }
                else
                {
                    iconGetTexObj2(&texObj, 0x16f, 2, 0);
                    GXLoadTexObj(&texObj, 0);
                    pw = (f32) (u16) GXGetTexObjWidth(&texObj);
                    ph = (f32) (u16) GXGetTexObjHeight(&texObj);
                    PSMTXTrans(texMtx, -1.0f, 0.0f, 0.0f);
                    PSMTXScale(scaleMtx, -pw / pw, ph / ph, 1.0f);
                    PSMTXConcat(texMtx, scaleMtx, texMtx);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                }
                GXBegin(0x80, 0, 4);
#ifdef TARGET_PC
                extern void GXPosition3f32(f32 x, f32 y, f32 z);
                extern void GXTexCoord2f32(f32 s, f32 t);
                extern void GXEnd(void);
                GXPosition3f32(curX, curY, 0.0f); GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(curX + pw, curY, 0.0f); GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(curX + pw, -(curY + ph), 0.0f); GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(curX, -(curY + ph), 0.0f); GXTexCoord2f32(0.0f, 1.0f);
                GXEnd();
#else
                *(volatile f32 *) 0xCC008000 = curX;
                *(volatile f32 *) 0xCC008000 = curY;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = curX + pw;
                *(volatile f32 *) 0xCC008000 = curY;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = curX + pw;
                *(volatile f32 *) 0xCC008000 = -(curY + ph);
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
                *(volatile f32 *) 0xCC008000 = curX;
                *(volatile f32 *) 0xCC008000 = -(curY + ph);
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 0.0f;
                *(volatile f32 *) 0xCC008000 = 1.0f;
#endif
                curX += pw;
            }
        }
    }

    f32 msgW = (f32) (u16) FontGetMessageWidth(msg);
    f32 maxW = work->boxW - 90.0f;
    Mtx34 strMtx, strScaleMtx;
    if (msgW > maxW)
    {
        PSMTXScale(strScaleMtx, maxW / msgW, 1.0f, 1.0f);
        msgW = maxW;
    }
    else
    {
        PSMTXScale(strScaleMtx, 1.0f, 1.0f, 1.0f);
    }
    if (work->mode == 0)
    {
        PSMTXTrans(strMtx, (x + work->boxW * 0.5f) - msgW * 0.5f, (y - (work->boxH - 20.0f) * 0.5f) - 9.0f, 0.0f);
    }
    else
    {
        PSMTXTrans(strMtx, (x + work->boxW * 0.5f) - msgW * 0.5f, y - (work->boxH - 20.0f) * 0.5f, 0.0f);
    }
    PSMTXConcat(strMtx, strScaleMtx, strMtx);

    s32 alpha = work->alpha;
    if (alpha < 0)
    {
        alpha = 0;
    }
    else if (alpha > 255)
    {
        alpha = 255;
    }
    FontDrawStart_alpha((u8) alpha);
    FontDrawStringMtx(strMtx, msg);
}

s32 evt_sub_display_room_name(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    s32 subMode = evtGetValue(entry, args[1]);
    if (firstRun)
    {
        RoomNameWork * work = (RoomNameWork *) __memAlloc(1, sizeof(RoomNameWork));
        memset(work, 0, sizeof(RoomNameWork));
        work->state = 0;
        work->mode = mode;
        work->subMode = subMode;
        if (lbl_805ae014 != -1)
        {
            work->subMode = lbl_805ae014;
        }
        lbl_805ae014 = -1;
        entry->tempS[0] = (s32) work;
        evtSetValue(NULL, GSWF(422), 1);
    }

    RoomNameWork * work = (RoomNameWork *) entry->tempS[0];
    switch (work->state)
    {
        case 0:
            work->time = entry->lifetime;
            work->state++;
            break;
        case 1:
        {
            u32 ms = OSTicksToMilliseconds((u32) entry->lifetime - (u32) work->time);
            if (ms < 1000)
            {
                work->alpha = (s32) intplGetValue(11, -256.0f, 256.0f, (s32) ms, 1000);
            }
            else
            {
                work->time = entry->lifetime;
                work->state++;
            }
            dispEntry(CAM_ID_2D, 4, 300.0f, func_800d6674, work);
            break;
        }
        case 2:
            if (OSTicksToMilliseconds((u32) entry->lifetime - (u32) work->time) > 2000)
            {
                work->time = entry->lifetime;
                work->state++;
            }
            dispEntry(CAM_ID_2D, 4, 300.0f, func_800d6674, work);
            break;
        case 3:
        {
            u32 ms = OSTicksToMilliseconds((u32) entry->lifetime - (u32) work->time);
            if (ms < 1000)
            {
                work->alpha = (s32) intplGetValue(11, 256.0f, -256.0f, (s32) ms, 1000);
            }
            else
            {
                work->state++;
            }
            dispEntry(CAM_ID_2D, 4, 300.0f, func_800d6674, work);
            break;
        }
        case 4:
            __memFree(1, work);
            evtSetValue(NULL, GSWF(422), 0);
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800d776c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 frames = evtGetValue(entry, args[0]);
    MarioWork * mp = marioGetPtr();
    if (firstRun)
    {
        entry->tempS[0] = frames;
        entry->tempS[1] = 0;
    }
    if (mp->motionId == 0x49 || mp->motionId == 0x47 || mp->motionId == 0x48 || func_80166ae0() != 0)
    {
        entry->tempS[1] = 1;
        entry->flags |= EVT_FLAG_STOP_TIME;
        return EVT_RET_BLOCK_WEAK;
    }
    if (entry->tempS[1] != 0)
    {
        entry->tempS[1] = 0;
        entry->flags &= ~EVT_FLAG_STOP_TIME;
    }
    if (entry->tempS[0] == 0)
    {
        return EVT_RET_CONTINUE;
    }
    return --entry->tempS[0] == 0;
}

s32 func_800d7858(EvtEntry * entry, bool firstRun)
{
    (void) entry;
    (void) firstRun;
    return func_8014701c() != 0 ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 evt_sub_get_save_name(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    evtSetValue(entry, args[0], (s32) gp->saveName);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_zero_vector(EvtEntry * entry, bool firstRun)
{
    (void) firstRun;
    EvtVar * args = entry->pCurData;
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    evtSetFloat(entry, args[0], v.x);
    evtSetFloat(entry, args[1], v.y);
    evtSetFloat(entry, args[2], v.z);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_item_select_menu(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    MarioWork * mp = marioGetPtr();
    if (firstRun)
    {
        entry->tempS[0] = func_8003bc78(arg1, 0, 1);
        *(f32 *) &entry->tempS[1] = 0.0f;
        entry->tempS[2] = 0;
        *(s32 *) &entry->unknown_0x80[0] = mp->motionId;
        spsndSFXOn((const char *)lbl_8032c1b8);
        marioKeyOff();
        if (!(mp->miscFlags & 0x400000))
        {
            marioChgPose((const char *)(lbl_8032c1b8 + 0x13));
        }
        mp->dispFlags |= 2;
    }

    s32 menuId = entry->tempS[0];
    Vec3 camPos;
    camPos.x = mp->position.x;
    camPos.y = mp->position.y;
    camPos.z = mp->position.z;
    camPos.x += 50.0f * (f32) cos(57.29578f * camGetPtr(mp->camId)->targetAngle);
    camPos.z += 50.0f * -(f32) sin(57.29578f * camGetPtr(mp->camId)->targetAngle);

    switch (entry->tempS[2])
    {
        case 0:
            *(f32 *) &entry->tempS[1] += 0.05f;
            if (*(f32 *) &entry->tempS[1] > 1.0f)
            {
                *(f32 *) &entry->tempS[1] = 1.0f;
            }
            func_800586c8(5, &camPos, 2.0f, *(f32 *) &entry->tempS[1], 0.2f);
            if (func_8003c8a8(menuId) != 0)
            {
                entry->tempS[2]++;
            }
            break;
        case 1:
            *(f32 *) &entry->tempS[1] -= 0.05f;
            if (*(f32 *) &entry->tempS[1] < 0.0f)
            {
                *(f32 *) &entry->tempS[1] = 0.0f;
                entry->tempS[2]++;
            }
            func_800586c8(5, &camPos, 2.0f, *(f32 *) &entry->tempS[1], 0.2f);
            break;
        case 2:
        {
            s32 sel = func_8003c8a8(menuId);
            s32 count = func_8003c9d0(menuId);
            func_8003c90c(menuId);
            marioKeyOn();
            mp->dispFlags &= ~2;
            marioChgMot(*(s32 *) &entry->unknown_0x80[0]);
            evtSetValue(entry, args[2], sel);
            if (type != 0)
            {
                evtSetValue(entry, args[3], count);
            }
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

void func_800d7b9c(WinmgrEntry * entry)
{
    PasswordWork * work = (PasswordWork *) entry->param;
    GXColor c1 = { 0x00, 0x00, 0x00, 0x30 };
    GXColor c3 = { 0x00, 0x00, 0x00, 0x60 };
    GXColor c2 = { 0xff, 0xff, 0xff, 0x7f };
    if (winMgrAction(work->winIds[0]) != 0)
    {
        return;
    }

    const char * title = msgSearch("password_01");
    u16 titleW = FontGetMessageWidth(title);
    u16 titleX = (u16) ((entry->scale.x - titleW) / 2);
    FontDrawStart();
    {
        GXColor c = c1;
        FontDrawColor(&c);
    }
    FontDrawMessage(entry->pos.x + titleX, entry->pos.y + 14, title);

    s32 xOff = 0;
    for (s32 i = 0; i < work->maxLen; i++)
    {
        if (i != work->len || (gp->frameCounter % 20) >= 10)
        {
            if (i == work->len)
            {
                GXColor c = c2;
                FontDrawColor(&c);
            }
            else
            {
                GXColor c = c3;
                FontDrawColor(&c);
            }
            const char * ch = gp->language == 0 ? "\x81\x7c" : "-";
            FontDrawMessage(entry->pos.x + ((entry->scale.x - work->maxLen * 24) / 2 + xOff), entry->pos.y - 42, ch);
        }
        xOff += 24;
    }

    {
        GXColor c = c3;
        FontDrawColor(&c);
    }
    s32 charOff = 0;
    s32 jpOff = 0;
    for (s32 i = 0; i < work->len; i++)
    {
        if (work->flags & 1)
        {
            FontDrawMessage(entry->pos.x + ((entry->scale.x - work->maxLen * 24) / 2 + charOff) + 4, entry->pos.y - 36, "*");
        }
        else
        {
            char buf[16];
            memset(buf, 0, sizeof(buf));
            if (gp->language == 0)
            {
                strncpy(buf, &work->text[jpOff], 2);
            }
            else
            {
                strncpy(buf, &work->text[i], 1);
            }
            FontDrawMessage(entry->pos.x + ((entry->scale.x - work->maxLen * 24) / 2 + charOff), entry->pos.y - 22, buf);
        }
        charOff += 24;
        jpOff += 2;
    }
}

void func_800d7e70(WinmgrEntry * entry)
{
    PasswordWork * work = (PasswordWork *) entry->param;
    u32 heldRep = wpadGetButtonsHeldRepeat(0);
    u32 pressed = wpadGetButtonsPressed(0);
    if (winMgrAction(work->winIds[1]) != 0 || work->len < 0 || work->len >= work->maxLen || work->done != 0)
    {
        return;
    }

    s32 prevX = work->curX;
    s32 prevY = work->curY;
    if (heldRep & 8)
    {
        work->curX--;
    }
    if (heldRep & 4)
    {
        work->curX++;
    }
    if (heldRep & 2)
    {
        work->curY--;
    }
    if (heldRep & 1)
    {
        work->curY++;
    }

    if (work->curX < 0)
    {
        work->curX = work->cols - 1;
    }
    if (work->curX > work->cols - 1)
    {
        work->curX = 0;
    }
    if (work->curY < 0)
    {
        work->curY = work->rows - 1;
    }
    if (work->curY > work->rows - 1)
    {
        work->curY = 0;
    }

    if (prevX != work->curX || prevY != work->curY)
    {
        spsndSFXOn((const char *)(lbl_8032c1b8 + 0x2a));
    }

    if (pressed & 0x100)
    {
        s32 idx = work->curX + work->curY * work->cols;
        const char * key = work->keys[idx];
        if (work->keyCount - 1 == idx)
        {
            key = msgSearch(key);
        }
        if (key != NULL)
        {
            strcat(work->text, key);
        }
        else
        {
            strcat(work->text, gp->language == 0 ? (const char *)(lbl_8032c1b8 + 0x44) : (const char *)(lbl_8032c1b8 + 0x47));
        }
        spsndSFXOn((const char *)(lbl_8032c1b8 + 0x49));
        work->len++;
        if ((work->flags & 2) && key != NULL)
        {
            s32 last = work->keyCount - 1;
            if (strcmp(key, msgSearch(work->keys[last])) == 0)
            {
                work->len--;
                work->done = 1;
            }
        }
    }
    else if (pressed & 0x200)
    {
        work->len--;
        if (work->len >= 0)
        {
            if (gp->language == 0)
            {
                work->text[work->len * 2] = '\0';
                work->text[work->len * 2 + 1] = '\0';
            }
            else
            {
                work->text[work->len] = '\0';
            }
        }
        spsndSFXOn((const char *)(lbl_8032c1b8 + 0x60));
        if ((work->flags & 4) && work->len < 0)
        {
            work->len = 0;
        }
    }
}

void func_800d815c(WinmgrEntry * entry)
{
    PasswordWork * work = (PasswordWork *) entry->param;
    GXColor c1 = { 0x00, 0x00, 0x00, 0xff };
    s32 stepX = 32;
    s32 stepY = 23;
    if (winMgrAction(work->winIds[1]) != 0)
    {
        return;
    }

    if (work->flags & 8)
    {
        stepX = 64;
        stepY = 46;
    }

    FontDrawStart();
    {
        GXColor c = c1;
        FontDrawColor(&c);
    }
    Mtx34 mtx, scaleMtx;
    f32 maxW = 30.0f;
    for (s32 row = 0; row < work->cols; row++)
    {
        for (s32 col = 0; col < work->rows; col++)
        {
            const char * key = work->keys[col * work->cols + row];
            if (key == NULL)
            {
                continue;
            }
            if (row == work->cols - 1 && col == work->rows - 1)
            {
                key = msgSearch(key);
            }
            f32 w = (f32) (u16) FontGetMessageWidth(key);
            if (w > maxW)
            {
                PSMTXScale(scaleMtx, maxW / w, 1.0f, 1.0f);
                w = maxW;
            }
            else
            {
                PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
            }
            PSMTXTrans(mtx, 40.0f + ((f32) (entry->pos.x + row * stepX) - w / 2.0f), (f32) (entry->pos.y - col * stepY - 13), 0.0f);
            PSMTXConcat(mtx, scaleMtx, mtx);
            FontDrawMessageMtx(mtx, key);
        }
    }

    const char * cursor = gp->language == 0 ? "\x81\x40" : " ";
    f32 cursorW = (f32) (u16) FontGetMessageWidth(cursor);
    FontDrawStart();
    {
        GXColor c2 = { 0xff, 0x00, 0x00, 0xff };
        FontDrawColor(&c2);
    }
    PSMTXTrans(mtx, 40.0f + ((f32) (entry->pos.x + work->curX * stepX) - cursorW / 2.0f),
               (f32) (entry->pos.y - work->curY * stepY - 25), 0.0f);
    FontDrawMessageMtx(mtx, cursor);
}

s32 func_800d8498(EvtEntry * entry, bool firstRun)
{
    PasswordTable * table = &lbl_80410168;
    EvtVar * args = entry->pCurData;
    s32 flags = evtGetValue(entry, args[0]);
    s32 maxLen = evtGetValue(entry, args[1]);
    if (firstRun)
    {
        PasswordWork * work = (PasswordWork *) __memAlloc(1, sizeof(PasswordWork));
        memset(work, 0, sizeof(PasswordWork));
        work->flags = (u16) flags;
        work->maxLen = maxLen;
        work->done = 0;
        for (u32 i = 0; i < 2; i++)
        {
            s32 id = winMgrEntry(&table->winDescs[i]);
            work->winIds[i] = id;
            winMgrSetParam(id, work);
            winMgrOpen(work->winIds[i]);
        }
        if (!(work->flags & 8))
        {
            work->cols = 14;
            work->rows = 8;
            const char ** keys = table->enKeys;
            if (gp->language == 0)
            {
                keys = table->jpKeys;
            }
            work->keys = keys;
            work->keyCount = 126;
            winMgrSetSize(work->winIds[1], -250, 50, 500, 230);
        }
        else
        {
            work->cols = 3;
            work->rows = 4;
            const char ** keys = table->enNumKeys;
            if (gp->language == 0)
            {
                keys = table->jpNumKeys;
            }
            work->keys = keys;
            work->keyCount = 12;
            winMgrSetSize(work->winIds[1], -110, 50, 220, 190);
        }
        spsndSFXOn((const char *)(lbl_8032ead0 + 0x7a));
        entry->tempS[0] = (s32) work;
    }

    PasswordWork * work = (PasswordWork *) entry->tempS[0];
    if (work->len >= work->maxLen || work->done != 0)
    {
        strcpy(lbl_8050c970, work->text);
        for (u32 i = 0; i < 2; i++)
        {
            winMgrCloseAutoDelete(work->winIds[i]);
        }
        __memFree(1, work);
        evtSetValue(entry, args[2], 1);
        evtSetValue(entry, args[3], (s32) lbl_8050c970);
        return EVT_RET_CONTINUE;
    }
    if (work->len < 0)
    {
        for (u32 i = 0; i < 2; i++)
        {
            winMgrCloseAutoDelete(work->winIds[i]);
        }
        __memFree(1, work);
        evtSetValue(entry, args[2], 0);
        evtSetValue(entry, args[3], 0);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800d8700(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    if (firstRun)
    {
        func_80182be8();
        entry->tempS[0] = 0;
    }
    switch (entry->tempS[0])
    {
        case 0:
            switch (func_80182cc8())
            {
                case 0:
                    break;
                case 1:
                    func_80182cbc();
                    entry->tempS[0] = 10;
                    break;
                case -1:
                default:
                    func_80182cbc();
                    entry->tempS[0] = 20;
                    break;
            }
            break;
        case 10:
            evtSetValue(entry, args[0], func_80182bdc());
            return EVT_RET_CONTINUE;
        case 20:
            evtSetValue(entry, args[0], 0);
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
