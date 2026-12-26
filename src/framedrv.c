#include <common.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>

#define animPaperPoseEntry _hdr_animPaperPoseEntry
#define animPaperPoseGetId _hdr_animPaperPoseGetId
#define animPaperPoseRelease _hdr_animPaperPoseRelease
#define animPoseEntry _hdr_animPoseEntry
#define animPoseGetAnimPosePtr _hdr_animPoseGetAnimPosePtr
#define animPoseGetGroupIdxSubname _hdr_animPoseGetGroupIdxSubname
#define animPoseRelease _hdr_animPoseRelease
#define animPoseSetFlagF0On _hdr_animPoseSetFlagF0On
#define animPoseSetGXFunc _hdr_animPoseSetGXFunc
#define animPoseSetLocalTimeRate _hdr_animPoseSetLocalTimeRate
#define animPoseWorldPositionEvalOn _hdr_animPoseWorldPositionEvalOn
#define animTimeGetTime _hdr_animTimeGetTime
#define func_8003521c _hdr_func_8003521c
#define func_80076c8c _hdr_func_80076c8c
#define func_8007706c _hdr_func_8007706c
#define func_8007711c _hdr_func_8007711c
#define func_80077188 _hdr_func_80077188
#define offscreenNameToId _hdr_offscreenNameToId
#define dispCalcZ _hdr_dispCalcZ
#define dispEntry _hdr_dispEntry
#define GXSetLineWidth _hdr_GXSetLineWidth
#define GXSetZScaleOffset _hdr_GXSetZScaleOffset
#define PSMTXConcat _hdr_PSMTXConcat
#define PSMTXMultVec _hdr_PSMTXMultVec
#define PSMTXRotRad _hdr_PSMTXRotRad
#define PSVECDistance _hdr_PSVECDistance
#define C_MTXLookAt _hdr_C_MTXLookAt
#define FrameEntry _hdr_FrameEntry
#define FrameWork _hdr_FrameWork
#define frameDispCb _hdr_frameDispCb
#define framedrv_wp _hdr_framedrv_wp

#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evt_img.h>
#include <spm/evtmgr.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>

#undef animPaperPoseEntry
#undef animPaperPoseGetId
#undef animPaperPoseRelease
#undef animPoseEntry
#undef animPoseGetAnimPosePtr
#undef animPoseGetGroupIdxSubname
#undef animPoseRelease
#undef animPoseSetFlagF0On
#undef animPoseSetGXFunc
#undef animPoseSetLocalTimeRate
#undef animPoseWorldPositionEvalOn
#undef animTimeGetTime
#undef func_8003521c
#undef func_80076c8c
#undef func_8007706c
#undef func_8007711c
#undef func_80077188
#undef offscreenNameToId
#undef dispCalcZ
#undef dispEntry
#undef GXSetLineWidth
#undef GXSetZScaleOffset
#undef PSMTXConcat
#undef PSMTXMultVec
#undef PSMTXRotRad
#undef PSVECDistance
#undef C_MTXLookAt
#undef FrameEntry
#undef FrameWork
#undef frameDispCb
#undef framedrv_wp

#define FRAME_NAME_LENGTH 16
#define FRAME_MAX 64

#define GX_LINES 0xA8
#define GX_LINESTRIP 0xB0
#define GX_QUADS 0x80
#define GX_VTXFMT0 0
#define GX_VA_POS 9
#define GX_DIRECT 1
#define GX_POS_XYZ 1
#define GX_F32 4
#define GX_COLOR0A0 4
#define GX_SRC_REG 0
#define GX_DF_NONE 0
#define GX_AF_NONE 2
#define GX_PASSCLR 4
#define GX_TEXCOORD_NULL 0xFF
#define GX_TEXMAP_NULL 0xFF
#define GX_BM_NONE 0
#define GX_BM_BLEND 1
#define GX_BL_ONE 1
#define GX_BL_ZERO 0
#define GX_BL_SRCALPHA 4
#define GX_BL_INVSRCALPHA 5
#define GX_LO_COPY 3
#define GX_LO_SET 7
#define GX_LO_CLEAR 0
#define GX_ALWAYS 7
#define GX_AOP_AND 0
#define GX_LEQUAL 3
#define GX_CULL_NONE 0
#define GX_PNMTX0 0

extern "C" {

enum FrameType
{
    FRAME_TYPE_OFFSCREEN = 0,
    FRAME_TYPE_WIRE = 1,
    FRAME_TYPE_LINE = 2,
    FRAME_TYPE_EVT = 3
};

typedef struct
{
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 pad_0x02;
    /* 0x04 */ f32 progress;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 curIdx;
    /* 0x10 */ Vec3 ** points;
} WireGroup;
SIZE_ASSERT(WireGroup, 0x14)

typedef void (*FrameOffscreenCb)(const char * name, s32 state);

typedef struct
{
    /* 0x000 */ u16 flags;
    /* 0x002 */ u16 type;
    /* 0x004 */ char name[FRAME_NAME_LENGTH];
    /* 0x014 */ s32 animPoseId;
    /* 0x018 */ char animPoseName[32];
    /* 0x038 */ char animName[32];
    /* 0x058 */ f32 x;
    /* 0x05C */ f32 y;
    /* 0x060 */ f32 length;
    /* 0x064 */ f32 height;
    /* 0x068 */ f32 targetX;
    /* 0x06C */ f32 targetY;
    /* 0x070 */ f32 targetLength;
    /* 0x074 */ f32 targetHeight;
    /* 0x078 */ s32 startX;
    /* 0x07C */ s32 startY;
    /* 0x080 */ s32 destX;
    /* 0x084 */ s32 destY;
    /* 0x088 */ s32 state;
    /* 0x08C */ s32 timer;
    /* 0x090 */ s32 field_0x90;
    /* 0x094 */ GXColor color;
    /* 0x098 */ s32 alpha;
    /* 0x09C */ s32 lineWidth;
    /* 0x0A0 */ s32 offscreenId;
    /* 0x0A4 */ char offscreenName[FRAME_NAME_LENGTH];
    /* 0x0B4 */ FrameOffscreenCb cb;
    /* 0x0B8 */ Vec3 rot;
    /* 0x0C4 */ Vec3 pos;
    /* 0x0D0 */ Vec3 wirePos;
    /* 0x0DC */ f32 wireScale;
    /* 0x0E0 */ s32 wireLineWidth;
    /* 0x0E4 */ GXColor wireColor;
    /* 0x0E8 */ f32 speed;
    /* 0x0EC */ Vec3 wireRot;
    /* 0x0F8 */ s32 camId;
    /* 0x0FC */ WireGroup * wireGroups;
    /* 0x100 */ s32 wireGroupCount;
} FrameEntry;
SIZE_ASSERT(FrameEntry, 0x104)

typedef struct
{
    /* 0x0 */ s32 num;
    /* 0x4 */ FrameEntry * entries;
} FrameWork;
SIZE_ASSERT(FrameWork, 0x8)

typedef struct
{
    /* 0x000 */ u8 unknown_0x000[0x0CC];
    /* 0x0CC */ u32 flags;
    /* 0x0D0 */ u8 unknown_0x0D0[0x0E8 - 0x0D0];
    /* 0x0E8 */ f32 posX;
    /* 0x0EC */ f32 posY;
    /* 0x0F0 */ u8 unknown_0x0F0[0x0FC - 0x0F0];
    /* 0x0FC */ f32 field_0xfc;
    /* 0x100 */ u8 unknown_0x100[0x104 - 0x100];
    /* 0x104 */ s32 paperPoseId;
    /* 0x108 */ const char * paperAnim;
    /* 0x10C */ u8 unknown_0x10C[0x110 - 0x10C];
    /* 0x110 */ OSTime animStartTime;
    /* 0x118 */ f32 animProgress;
} ImgEntry;

typedef struct
{
    /* 0x000 */ u8 unknown_0x000[0x174];
    /* 0x174 */ Vec3 ** groupPositions;
    /* 0x178 */ s32 groupCount;
} AnimPoseInternal;

typedef struct
{
    /* 0x000 */ u8 unknown_0x000[0x0E0];
    /* 0x0E0 */ s32 field_0xe0;
} AnimWorkInternal;

s32 animPaperPoseEntry(const char * filename, s32 releaseType);
s32 animPaperPoseGetId(const char * filename, s32 releaseType);
s32 animPaperPoseRelease(s32 id);
s32 animPoseEntry(const char * filename, s32 releaseType);
AnimPoseInternal * animPoseGetAnimPosePtr(s32 id);
s32 animPoseGetGroupIdxSubname(s32 id, const char * name);
s32 animPoseRelease(s32 id);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseSetGXFunc(s32 id, void (*func)(s32), s32 param);
void animPoseSetLocalTimeRate(s32 id, f32 rate);
void animPoseWorldPositionEvalOn(s32 id);
OSTime animTimeGetTime(s32 type);

s32 offscreenNameToId(const char * name);
s32 func_8003521c(const char * name);
void func_80076c8c(const char * name, s32 type);
ImgEntry * func_8007706c(const char * name, s32 type);
void func_8007711c(ImgEntry * img, s32 type);
void func_80077188(ImgEntry * img, s32 type);

s32 func_801817b8(void);
f32 func_801818e8(void);
s32 func_80182a74(void);
f32 func_80182ba0(void);

f32 dispCalcZ(Vec3 * pos);
void dispEntry(s32 cameraId, s8 renderMode, f32 z, DispCallback * callback, void * callbackParam);
f64 tan(f64 x);
void GXSetLineWidth(u8 width, u32 texOffsets);
void GXSetZScaleOffset(f32 scale, f32 offset);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXMultVec(const Mtx34 m, const Vec3 * src, Vec3 * dst);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
f32 PSVECDistance(const Vec3 * a, const Vec3 * b);
void C_MTXLookAt(Mtx34 m, const Vec3 * camPos, const Vec3 * camUp, const Vec3 * target);

FrameWork framedrv_work;
FrameWork * framedrv_wp = &framedrv_work;

#define WGPIPE (*(volatile f32 *) 0xCC008000)

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    WGPIPE = x;
    WGPIPE = y;
    WGPIPE = z;
}

static inline void callAllocCapture(const char * name, s32 idx, const char * offscreenName,
                                    s32 flag, s32 x, s32 y, s32 w, s32 h)
{
    EvtEntry evt;
    EvtScriptCode args[10];
    evt.pCurData = args;
    args[0] = (EvtScriptCode) name;
    args[1] = idx;
    args[2] = (EvtScriptCode) offscreenName;
    args[3] = flag;
    args[4] = x;
    args[5] = y;
    args[6] = w;
    args[7] = h;
    evt_img_alloc_capture(&evt, true);
}

void frameInit(void);
void frameReInit(void);
void frameMain(void);
void func_80067c94(FrameEntry * fp);
void func_800680a4(FrameEntry * fp);
FrameEntry * func_80068254(const char * name);
void func_800682d8(s32 param);
FrameEntry * func_80068358(const char * name, const char * animPoseName, const char * animName,
                           f32 x, f32 y, f32 w, f32 h);
FrameEntry * func_80068708(const char * name, const char * animPoseName, const char * animName,
                           Vec3 * pos, f32 scale);
FrameEntry * func_80068b84(const char * name, f32 x, f32 y, f32 w, f32 h);
void func_80068e34(const char * name, f32 x, f32 y, f32 w, f32 h);
FrameEntry * func_80068e60(const char * name, Vec3 * pos, f32 w, f32 h);
void func_80069050(const char * name, f32 x, f32 y);
void func_800691c0(const char * name, const char * offscreenName);
void func_80069284(const char * name, FrameOffscreenCb cb);
void func_80069334(const char * name, const char * animName);
void func_80069420(const char * name);
s32 func_8006958c(const char * name);
s32 func_8006966c(const char * name);
s32 func_8006972c(const char * name);
s32 func_800697ec(const char * name);
void func_800698ac(const char * name);
f32 func_80069a48(Vec3 * pos);
void func_80069b8c(s32 camId, void * param);
void func_8006a1b0(s32 camId, void * param);
void func_8006a3ac(s32 camId, void * param);
void func_8006ad9c(const char * name, const char * groupName, Vec3 * out);

void frameInit(void)
{
    memset(framedrv_wp, 0, sizeof(FrameWork));
    framedrv_wp->num = FRAME_MAX;
    framedrv_wp->entries = (FrameEntry *) __memAlloc(HEAP_MAIN, framedrv_wp->num * sizeof(FrameEntry));
}

void frameReInit(void)
{
    memset(framedrv_wp->entries, 0, framedrv_wp->num * sizeof(FrameEntry));
}

void frameMain(void)
{
    s32 i = 0;
    FrameEntry * fp = framedrv_wp->entries;
    for (; i < framedrv_wp->num; i++, fp++)
    {
        if (!(fp->flags & 1))
        {
            continue;
        }
        switch (fp->type)
        {
        case FRAME_TYPE_OFFSCREEN:
            func_80067c94(fp);
            break;
        case FRAME_TYPE_WIRE:
            if (fp->wireColor.a != 0xFF)
            {
                dispEntry(fp->camId, 10, dispCalcZ(&fp->wirePos), func_8006a3ac, fp);
            }
            else
            {
                dispEntry(fp->camId, 4, dispCalcZ(&fp->wirePos), func_8006a3ac, fp);
            }
            break;
        case FRAME_TYPE_LINE:
            func_800680a4(fp);
            break;
        case FRAME_TYPE_EVT:
            if ((gp->frameCounter & 0xF) >= 10 && (fp->flags & 0x20))
            {
                break;
            }
            if (camCheck3d(CAM_ID_3D))
            {
                dispEntry(CAM_ID_3D, 7, dispCalcZ(&fp->pos), func_80069b8c, fp);
            }
            else
            {
                dispEntry(CAM_ID_10, 7, dispCalcZ(&fp->pos), func_80069b8c, fp);
            }
            break;
        }
    }
}

void func_80067c94(FrameEntry * fp)
{
    ImgEntry * ip = func_8007706c(fp->name, 0);
    switch (fp->state)
    {
    case 0:
        if (fp->flags & 0x200)
        {
            fp->flags &= ~0x200;
            fp->flags &= ~0x4;
            fp->timer = 30;
        }
        if (fp->timer < 30)
        {
            fp->timer++;
            fp->length = intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, fp->targetLength, fp->timer, 30);
            fp->height = intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, fp->targetHeight, fp->timer, 30);
        }
        else
        {
            fp->length = fp->targetLength;
            fp->height = fp->targetHeight;
            fp->flags |= 0x88;
            if (!(fp->flags & 0x40))
            {
                fp->flags &= ~0x80;
                fp->timer = 0;
                fp->state++;
                if (func_8003521c(fp->offscreenName) && fp->cb != NULL)
                {
                    fp->cb(fp->offscreenName, 1);
                }
            }
        }
        break;
    case 1:
    {
        FrameEntry * target = func_80068254(fp->name);
        ImgEntry * targetIp = func_8007706c(target->name, 0);
        if (target->type != FRAME_TYPE_OFFSCREEN)
        {
            __assert2("framedrv.c", 0x2C9, "fp->type == FRAME_TYPE_OFFSCREEN",
                      "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
        }
        strcpy(target->animName, fp->animName);
        targetIp->paperAnim = target->animName;
        targetIp->animStartTime = animTimeGetTime(0);
        targetIp->flags &= ~2;

        fp->targetX = fp->x;
        fp->targetY = fp->y;
        ip->posX = 0.0f;
        ip->posY = 0.0f;

        callAllocCapture(fp->name, 0, NULL, 1, (s32) fp->x + 304, 240 - (s32) fp->y, (s32) fp->length, (s32) fp->height);

        if (func_8003521c(fp->offscreenName))
        {
            callAllocCapture(fp->name, 1, fp->offscreenName, 1, (s32) fp->x + 304, 240 - (s32) fp->y, (s32) fp->length, (s32) fp->height);
        }
        fp->state++;
        break;
    }
    case 2:
        if (func_8003521c(fp->offscreenName) && fp->cb != NULL)
        {
            fp->cb(fp->offscreenName, 0);
        }
        fp->flags |= 0x1000;
        fp->state++;
        break;
    case 3:
        break;
    }

    if (!(fp->flags & 0x800))
    {
        if ((gp->frameCounter & 0xF) < 10 || !(fp->flags & 0x20))
        {
            dispEntry(CAM_ID_2D, 4, 1000.0f, func_80069b8c, fp);
        }
        if (fp->flags & 0x8)
        {
            fp->alpha -= 16;
            if (fp->alpha < 0)
            {
                fp->flags &= ~0xC;
            }
        }
        dispEntry(CAM_ID_2D, 4, 1000.0f, func_8006a1b0, fp);
    }
}

void func_800680a4(FrameEntry * fp)
{
    s32 baseTime = 30;
    s32 maxTime = (s32) ((f32) baseTime / fp->speed);
    switch (fp->state)
    {
    case 0:
        if (fp->timer < maxTime)
        {
            fp->timer++;
            fp->length = intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, fp->targetLength, fp->timer, maxTime);
            fp->height = intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, fp->targetHeight, fp->timer, maxTime);
        }
        else
        {
            fp->flags |= 0x100;
        }
        break;
    case 1:
        break;
    case 10:
        if (fp->timer < maxTime)
        {
            fp->timer++;
            fp->length = intplGetValue(INTPL_MODE_COS_IN_OUT, fp->targetLength, 0.0f, fp->timer, maxTime);
            fp->height = intplGetValue(INTPL_MODE_COS_IN_OUT, fp->targetHeight, 0.0f, fp->timer, maxTime);
            fp->x = fp->targetX + (fp->targetLength - fp->length);
            fp->y = fp->targetY - (fp->targetHeight - fp->height);
        }
        else
        {
            fp->flags |= 0x100;
        }
        break;
    }

    if ((gp->frameCounter & 0xF) < 10 || !(fp->flags & 0x20))
    {
        dispEntry(CAM_ID_2D, 4, 1000.0f, func_80069b8c, fp);
    }
}

FrameEntry * func_80068254(const char * name)
{
    s32 i;
    FrameEntry * fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if ((fp->flags & 1) && strcmp(name, fp->name) == 0)
        {
            break;
        }
    }
    if (i < framedrv_wp->num)
    {
        return fp;
    }
    return NULL;
}

void func_800682d8(s32 param)
{
    AnimWorkInternal * awp = (AnimWorkInternal *) animGetPtr();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(0, GX_LEQUAL, 0);
    awp->field_0xe0 = param;
}

FrameEntry * func_80068358(const char * name, const char * animPoseName, const char * animName,
                           f32 x, f32 y, f32 w, f32 h)
{
    s32 i;
    FrameEntry * fp;
    ImgEntry * ip;

    if (strlen(name) >= FRAME_NAME_LENGTH)
    {
        __assert2("framedrv.c", 0x132, "strlen(name) < FRAME_NAME_LENGTH",
                  "\x96\xbc\x91O\x82\xaa\x92\xb7\x82\xb7\x82\xac [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if ((fp->flags & 1) && strcmp(name, fp->name) == 0)
        {
            break;
        }
    }
    if (i < framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x139, "i >= wp->num",
                  "\x96\xbc\x91O\x82\xaa\x8f" "d\x95\xa1\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7 [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if (!(fp->flags & 1))
        {
            break;
        }
    }
    if (i >= framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x140, "i < wp->num",
                  "\x93o\x98^\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
    }

    memset(fp, 0, sizeof(FrameEntry));
    strcpy(fp->name, name);
    fp->flags |= 1;
    fp->type = FRAME_TYPE_OFFSCREEN;

    x -= (f32) fmod(x, 4.0);
    y -= (f32) fmod(y, 4.0);
    w -= (f32) fmod(w, 4.0);
    h -= (f32) fmod(h, 4.0);

    if (x < 0.0f)
    {
        x = 0.0f;
    }
    if (y < 0.0f)
    {
        y = 0.0f;
    }
    if (x + w > 608.0f)
    {
        w = 608.0f - x;
    }
    if (y + h > 480.0f)
    {
        h = 480.0f - y;
    }

    x -= 304.0f;
    y = 240.0f - y;

    fp->targetX = x;
    fp->targetY = y;
    fp->targetLength = w;
    fp->targetHeight = h;
    fp->x = x;
    fp->y = y;
    fp->length = 0.0f;
    fp->height = 0.0f;
    fp->state = 0;
    fp->timer = 0;

    {
        GXColor col = { 0, 0, 0, 0xFF };
        fp->color = col;
    }
    fp->lineWidth = 10;
    fp->rot.x = 0.0f;
    fp->rot.y = 0.0f;
    fp->rot.z = 0.0f;

    fp->animPoseId = animPaperPoseEntry(animPoseName, 0);
    func_80076c8c(fp->name, 0);
    ip = func_8007706c(fp->name, 0);
    ip->paperPoseId = animPaperPoseGetId(animPoseName, 0);
    ip->animStartTime = animTimeGetTime(0);
    ip->field_0xfc = (f32) i;
    ip->flags |= 2;

    animPoseSetGXFunc(fp->animPoseId, func_800682d8, 0);
    animPoseSetLocalTimeRate(fp->animPoseId, 2.0f);
    animPoseSetFlagF0On(fp->animPoseId, 0x60000000);
    fp->offscreenId = -1;
    strcpy(fp->animPoseName, animPoseName);
    strcpy(fp->animName, animName);
    fp->flags |= 4;
    fp->alpha = 0xFF;
    return fp;
}

FrameEntry * func_80068708(const char * name, const char * animPoseName, const char * animName,
                           Vec3 * pos, f32 scale)
{
    s32 i;
    FrameEntry * fp;
    s32 j;
    AnimPoseInternal * ap;
    Vec3 * pts;
    char buf[32];

    if (strlen(name) >= FRAME_NAME_LENGTH)
    {
        __assert2("framedrv.c", 0x19C, "strlen(name) < FRAME_NAME_LENGTH",
                  "\x96\xbc\x91O\x82\xaa\x92\xb7\x82\xb7\x82\xac [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if ((fp->flags & 1) && strcmp(name, fp->name) == 0)
        {
            break;
        }
    }
    if (i < framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x1A3, "i >= wp->num",
                  "\x96\xbc\x91O\x82\xaa\x8f" "d\x95\xa1\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7 [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if (!(fp->flags & 1))
        {
            break;
        }
    }
    if (i >= framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x1AA, "i < wp->num",
                  "\x93o\x98^\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
    }

    memset(fp, 0, sizeof(FrameEntry));
    strcpy(fp->name, name);
    fp->flags |= 1;
    fp->type = FRAME_TYPE_WIRE;
    fp->state = 0;
    fp->timer = 0;

    {
        GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
        fp->color = col;
    }

    fp->animPoseId = animPoseEntry(animPoseName, 0);
    animPoseWorldPositionEvalOn(fp->animPoseId);
    animPoseSetAnim(fp->animPoseId, animName, true);
    ap = animPoseGetAnimPosePtr(fp->animPoseId);
    pts = *ap->groupPositions;
    {
        s32 cnt = ap->groupCount;
        for (i = 0; i < cnt; i++)
        {
            Vec3 zero = { 0.0f, 0.0f, 0.0f };
            pts[i] = zero;
        }
    }

    fp->wireGroupCount = 0;
    for (i = 0; i < 26; i++)
    {
        sprintf(buf, "%c0", i + 'A');
        if (animPoseGetGroupIdxSubname(fp->animPoseId, buf) != -1)
        {
            fp->wireGroupCount++;
        }
    }

    fp->wireGroups = (WireGroup *) __memAlloc(HEAP_MAP, fp->wireGroupCount * sizeof(WireGroup));
    memset(fp->wireGroups, 0, fp->wireGroupCount * sizeof(WireGroup));

    for (i = 0; i < fp->wireGroupCount; i++)
    {
        WireGroup * wg = &fp->wireGroups[i];
        wg->flags = 0;
        wg->progress = 0.0f;
        wg->count = 0;
        wg->curIdx = 0;
        if (i == 0)
        {
            wg->flags |= 1;
        }
        for (j = 0; j < 1000; j++)
        {
            sprintf(buf, "%c%d", i + 'A', j);
            if (animPoseGetGroupIdxSubname(fp->animPoseId, buf) == -1)
            {
                break;
            }
            wg->count++;
        }
        wg->points = (Vec3 **) __memAlloc(HEAP_MAP, wg->count * sizeof(Vec3 *));
    }

    {
        f32 x = pos->x;
        f32 y = pos->y;
        f32 z = pos->z;
        fp->wirePos.x = x;
        fp->wirePos.y = y;
        fp->wirePos.z = z;
    }
    fp->wireScale = scale;
    fp->wireLineWidth = 6;
    {
        GXColor wcol = { 0, 0, 0, 0xFF };
        fp->wireColor = wcol;
    }
    fp->speed = 1.0f;
    fp->wireRot.x = 0.0f;
    fp->wireRot.y = 0.0f;
    fp->wireRot.z = 0.0f;
    fp->camId = CAM_ID_3D;
    strcpy(fp->animPoseName, animPoseName);
    strcpy(fp->animName, animName);
    return fp;
}

FrameEntry * func_80068b84(const char * name, f32 x, f32 y, f32 w, f32 h)
{
    s32 i;
    FrameEntry * fp;

    if (strlen(name) >= FRAME_NAME_LENGTH)
    {
        __assert2("framedrv.c", 0x204, "strlen(name) < FRAME_NAME_LENGTH",
                  "\x96\xbc\x91O\x82\xaa\x92\xb7\x82\xb7\x82\xac [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if ((fp->flags & 1) && strcmp(name, fp->name) == 0)
        {
            break;
        }
    }
    if (i < framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x20B, "i >= wp->num",
                  "\x96\xbc\x91O\x82\xaa\x8f" "d\x95\xa1\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7 [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if (!(fp->flags & 1))
        {
            break;
        }
    }
    if (i >= framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x212, "i < wp->num",
                  "\x93o\x98^\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
    }

    memset(fp, 0, sizeof(FrameEntry));
    strcpy(fp->name, name);
    fp->flags |= 1;
    fp->type = FRAME_TYPE_LINE;

    if (x < 0.0f)
    {
        x = 0.0f;
    }
    if (y < 0.0f)
    {
        y = 0.0f;
    }
    if (x + w > 608.0f)
    {
        w = 608.0f - x;
    }
    if (y + h > 480.0f)
    {
        h = 480.0f - y;
    }

    fp->startX = (s32) (u32) x;
    fp->startY = (s32) (u32) y;
    fp->destX = (s32) (u32) w;
    fp->destY = (s32) (u32) h;

    x -= 304.0f;
    y = 240.0f - y;

    fp->targetX = x;
    fp->targetY = y;
    fp->targetLength = w;
    fp->targetHeight = h;
    fp->x = x;
    fp->y = y;
    fp->length = 0.0f;
    fp->height = 0.0f;
    fp->state = 0;
    fp->timer = 0;

    {
        GXColor col = { 0, 0, 0, 0xFF };
        fp->color = col;
    }
    fp->lineWidth = 10;
    fp->rot.x = 0.0f;
    fp->rot.y = 0.0f;
    fp->rot.z = 0.0f;
    fp->speed = 1.0f;
    return fp;
}

void func_80068e34(const char * name, f32 x, f32 y, f32 w, f32 h)
{
    FrameEntry * fp = func_80068b84(name, x, y, w, h);
    fp->flags |= 2;
}

FrameEntry * func_80068e60(const char * name, Vec3 * pos, f32 w, f32 h)
{
    s32 i;
    FrameEntry * fp;

    if (strlen(name) >= FRAME_NAME_LENGTH)
    {
        __assert2("framedrv.c", 0x25C, "strlen(name) < FRAME_NAME_LENGTH",
                  "\x96\xbc\x91O\x82\xaa\x92\xb7\x82\xb7\x82\xac [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if ((fp->flags & 1) && strcmp(name, fp->name) == 0)
        {
            break;
        }
    }
    if (i < framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x263, "i >= wp->num",
                  "\x96\xbc\x91O\x82\xaa\x8f" "d\x95\xa1\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7 [ %s ]", name);
    }

    fp = framedrv_wp->entries;
    for (i = 0; i < framedrv_wp->num; i++, fp++)
    {
        if (!(fp->flags & 1))
        {
            break;
        }
    }
    if (i >= framedrv_wp->num)
    {
        __assert2("framedrv.c", 0x26A, "i < wp->num",
                  "\x93o\x98^\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
    }

    memset(fp, 0, sizeof(FrameEntry));
    strcpy(fp->name, name);
    fp->flags |= 1;
    fp->type = FRAME_TYPE_EVT;
    {
        f32 pz = pos->z;
        f32 py = pos->y;
        f32 px = pos->x;
        fp->pos.x = px;
        fp->pos.y = py;
        fp->pos.z = pz;
    }
    fp->length = w;
    fp->height = h;

    {
        GXColor col = { 0, 0, 0, 0xFF };
        fp->color = col;
    }
    fp->lineWidth = 10;
    fp->rot.x = 0.0f;
    fp->rot.y = 0.0f;
    fp->rot.z = 0.0f;
    return fp;
}

void func_80069050(const char * name, f32 x, f32 y)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x287, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }

    if (x < 0.0f)
    {
        x = 0.0f;
    }
    if (y < 0.0f)
    {
        y = 0.0f;
    }
    if (x + fp->length > 608.0f)
    {
        x = 608.0f - fp->length;
    }
    if (y + fp->height > 480.0f)
    {
        y = 480.0f - fp->height;
    }

    x -= 304.0f;
    y = 240.0f - y;

    if (!(fp->flags & 0x40))
    {
        ImgEntry * ip = func_8007706c(fp->name, 0);
        ip->posX = x - fp->targetX;
        ip->posY = fp->targetY - y;
    }

    fp->x = x;
    fp->y = y;
}

void func_800691c0(const char * name, const char * offscreenName)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2AB, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    strcpy(fp->offscreenName, offscreenName);
    fp->offscreenId = offscreenNameToId(offscreenName);
}

void func_80069284(const char * name, FrameOffscreenCb cb)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2BA, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    fp->cb = cb;
}

void func_80069334(const char * name, const char * animName)
{
    FrameEntry * fp = func_80068254(name);
    ImgEntry * ip = func_8007706c(fp->name, 0);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2C9, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    strcpy(fp->animName, animName);
    ip->paperAnim = fp->animName;
    ip->animStartTime = animTimeGetTime(0);
    ip->flags &= ~2;
}

void func_80069420(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    ImgEntry * ip = func_8007706c(fp->name, 0);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2DB, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    func_8007711c(ip, 0);
    callAllocCapture(fp->name, 0, NULL, 0, (s32) fp->x + 304, 240 - (s32) fp->y, (s32) fp->length, (s32) fp->height);
    fp->targetX = fp->x;
    fp->targetY = fp->y;
    ip->posX = 0.0f;
    ip->posY = 0.0f;
}

s32 func_8006958c(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    ImgEntry * ip = func_8007706c(fp->name, 0);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2EE, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    if (ip->animProgress >= 1.0f)
    {
        return 1;
    }
    return 0;
}

s32 func_8006966c(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_OFFSCREEN)
    {
        __assert2("framedrv.c", 0x2FC, "fp->type == FRAME_TYPE_OFFSCREEN",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    if (!(fp->flags & 0x40))
    {
        return 0;
    }
    return (fp->flags & 0x80) ? 1 : 0;
}

s32 func_8006972c(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_WIRE)
    {
        __assert2("framedrv.c", 0x30F, "fp->type == FRAME_TYPE_WIRE",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    if (fp->flags & 0x10)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

s32 func_800697ec(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type != FRAME_TYPE_LINE)
    {
        __assert2("framedrv.c", 0x31E, "fp->type == FRAME_TYPE_LINE",
                  "\x83t\x83\x8c\x81[\x83\x80\x82\xcc\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7");
    }
    if (fp->flags & 0x100)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void func_800698ac(const char * name)
{
    FrameEntry * fp = func_80068254(name);
    if (fp->type == FRAME_TYPE_OFFSCREEN)
    {
        func_80077188(func_8007706c(fp->name, 0), 0);
        animPaperPoseRelease(fp->animPoseId);
        fp->flags &= ~1;
        if (!(fp->flags & 0x1000))
        {
            if (func_8003521c(fp->offscreenName) && fp->cb != NULL)
            {
                fp->cb(fp->offscreenName, 0);
            }
        }
    }
    else if (fp->type == FRAME_TYPE_WIRE)
    {
        s32 i;
        animPoseRelease(fp->animPoseId);
        for (i = 0; i < fp->wireGroupCount; i++)
        {
            __memFree(HEAP_MAP, fp->wireGroups[i].points);
        }
        __memFree(HEAP_MAP, fp->wireGroups);
        fp->flags &= ~1;
    }
    else if (fp->type == FRAME_TYPE_LINE)
    {
        fp->flags &= ~1;
    }
    else if (fp->type == FRAME_TYPE_EVT)
    {
        fp->flags &= ~1;
    }
    else
    {
        __assert2("framedrv.c", 0x35D, "0",
                  "\x82\xa8\x82\xa9\x82\xb5\x82\xa2 [ %s ]", name);
    }
}

f32 func_80069a48(Vec3 * pos)
{
    CamEntry * cp;
    Vec3 view;
    f32 w;
    f32 z;
    f32 z10;
    f32 z5;

    if (camGetPtr(CAM_ID_3D)->projectionType == GX_PERSPECTIVE)
    {
        return 1.0f;
    }

    {
        f32 proj[7];
        cp = camGetPtr(CAM_ID_10);
        PSMTXMultVec(cp->viewMtx, pos, &view);
        w = -view.z;
        proj[0] = cp->projMtx[0][0];
        proj[1] = cp->projMtx[0][2];
        proj[2] = cp->projMtx[1][1];
        proj[3] = cp->projMtx[1][2];
        proj[4] = cp->projMtx[2][2];
        proj[5] = cp->projMtx[2][3];
        z = proj[4] * view.z + proj[5];
        z10 = (cp->viewport[5] - cp->viewport[4]) * ((1.0f / w) * z) + cp->viewport[5];
        cp = camGetPtr(CAM_ID_3D);
        PSMTXMultVec(cp->viewMtx, pos, &view);
        w = 1.0f;
        proj[0] = cp->projMtx[0][0];
        proj[1] = cp->projMtx[0][3];
        proj[2] = cp->projMtx[1][1];
        proj[3] = cp->projMtx[1][3];
        proj[4] = cp->projMtx[2][2];
        proj[5] = cp->projMtx[2][3];
        z = proj[4] * view.z + proj[5];
        z5 = (cp->viewport[5] - cp->viewport[4]) * ((1.0f / w) * z) + cp->viewport[5];
    }

    return z5 / z10;
}

void func_80069b8c(s32 camId, void * param)
{
    FrameEntry * fp = (FrameEntry *) param;
    CamEntry * cp = camGetPtr(camId);
    f32 x = fp->x;
    f32 y = fp->y;
    f32 length = fp->length;
    f32 height = fp->height;
    f32 targetLength = fp->targetLength;
    f32 targetHeight = fp->targetHeight;
    Mtx34 mtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    GXColor col;

    if (fp->type != FRAME_TYPE_EVT && (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9))
    {
        x *= 4.0f / 3.0f;
        length *= 4.0f / 3.0f;
        targetLength *= 4.0f / 3.0f;
    }

    if (fp->type == FRAME_TYPE_EVT)
    {
        PSMTXTrans(mtx, fp->pos.x, fp->pos.y, fp->pos.z);
    }
    else if (!(fp->flags & 2))
    {
        PSMTXTrans(mtx, x + length / 2.0f, y - height / 2.0f, 0.0f);
    }
    else
    {
        PSMTXTrans(mtx, x + targetLength / 2.0f, y - targetHeight / 2.0f, 0.0f);
    }

    PSMTXRotRad(rotMtx, 'x', DEG_TO_RAD(fp->rot.x));
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXRotRad(rotMtx, 'y', DEG_TO_RAD(fp->rot.y));
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXRotRad(rotMtx, 'z', DEG_TO_RAD(fp->rot.z));
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXScale(scaleMtx, length, height, 1.0f);
    PSMTXConcat(mtx, scaleMtx, mtx);

    if (camId == CAM_ID_10)
    {
        CamEntry * cam3d = camGetPtr(CAM_ID_3D);
        f32 h = fabsf(cam3d->top - cam3d->bottom);
        Vec3 target;
        Vec3 camPos;
        Vec3 up;
        Mtx34 view;
        if (h < 1.0f)
        {
            h = 1.0f;
        }
        target = cam3d->target;
        target.z = fp->pos.z;
        camPos = target;
        camPos.z += (h / 2.0f) / (f32) tan((f64) (f32) (12.5 * 0.017453292519943295));
        {
            Vec3 upInit = { 0.0f, 1.0f, 0.0f };
            up = upInit;
        }
        C_MTXLookAt(view, &camPos, &up, &target);
        PSMTXConcat(view, mtx, mtx);
    }
    else
    {
        PSMTXConcat(cp->viewMtx, mtx, mtx);
    }

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, GX_PASSCLR);
    GXSetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);

    if (camId == CAM_ID_2D)
    {
        GXSetZMode(0, GX_ALWAYS, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    }
    else if (camId == CAM_ID_10)
    {
        Vec3 p = fp->pos;
        GXSetZScaleOffset(func_80069a48(&p), 0.0f);
    }

    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    col = fp->color;
    if ((strncmp(gp->mapName, "ls", 2) == 0 && strcmp(gp->mapName, "ls4_12") != 0) ||
        strcmp(gp->mapName, "sp4_17") == 0)
    {
        col.b = 0xFF;
        col.g = 0xFF;
        col.r = 0xFF;
    }

    if ((func_801817b8() || func_80182a74()) && (camId == CAM_ID_10 || camId == CAM_ID_2D))
    {
        if (func_801817b8())
        {
            col.a = (u8) (col.a * (1.0f - func_801818e8()));
        }
        if (func_80182a74())
        {
            col.a = (u8) (col.a * (1.0f - func_80182ba0()));
        }
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        GXSetZMode(0, GX_ALWAYS, 0);
    }

    GXSetLineWidth((u8) fp->lineWidth, 0);
    {
        GXColor matCol = col;
        GXSetChanMatColor(GX_COLOR0A0, &matCol);
    }
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXEnd();
    GXSetZScaleOffset(1.0f, 0.0f);
}

void func_8006a1b0(s32 camId, void * param)
{
    FrameEntry * fp = (FrameEntry *) param;
    Mtx34 mtx;
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    f32 x;
    f32 y;
    f32 length;
    f32 height;

    camGetPtr(camId);
    if (!(fp->flags & 0x4))
    {
        return;
    }

    x = fp->x;
    y = fp->y;
    length = fp->length;
    height = fp->height;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
    {
        x *= 4.0f / 3.0f;
        length *= 4.0f / 3.0f;
    }

    PSMTXTrans(mtx, 3.0f + (x + (20.0f + length)), y - (20.0f + height) - 5.0f, 0.0f);
    PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
    PSMTXRotRad(rotMtx, 'z', 0.7853981852531433f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    PSMTXConcat(mtx, rotMtx, mtx);
    iconDispGxCol(mtx, 0x10, 0x145, (GXColor) { 0, 0, 0, (u8) (fp->alpha / 3) });

    PSMTXTrans(mtx, x + (20.0f + length), y - (20.0f + height), 0.0f);
    PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
    PSMTXRotRad(rotMtx, 'z', 0.7853981852531433f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    PSMTXConcat(mtx, rotMtx, mtx);
    iconDispGxCol(mtx, 0x10, 0x145, (GXColor) { 0xFF, 0xFF, 0xFF, (u8) fp->alpha });
}

void func_8006a3ac(s32 camId, void * param)
{
    FrameEntry * fp = (FrameEntry *) param;
    CamEntry * cp = camGetPtr(camId);
    AnimPoseInternal * ap = animPoseGetAnimPosePtr(fp->animPoseId);
    Mtx34 mtx;
    Mtx34 scaleMtx;
    Mtx34 rotXMtx;
    Mtx34 rotYMtx;
    Mtx34 rotZMtx;
    s32 i;
    s32 j;
    f32 half;
    char buf[32];
    Vec3 * pts = *ap->groupPositions;

    PSMTXTrans(mtx, fp->wirePos.x, fp->wirePos.y - 2000.0f, fp->wirePos.z);
    PSMTXScale(scaleMtx, fp->wireScale, fp->wireScale, fp->wireScale);
    PSMTXRotRad(rotXMtx, 'x', DEG_TO_RAD(fp->wireRot.x));
    PSMTXRotRad(rotYMtx, 'y', DEG_TO_RAD((fp->wireRot.y - camGetPtr(camId)->targetAngle)));
    PSMTXRotRad(rotZMtx, 'z', DEG_TO_RAD(fp->wireRot.z));
    PSMTXConcat(mtx, rotYMtx, mtx);
    PSMTXConcat(mtx, rotXMtx, mtx);
    PSMTXConcat(mtx, rotZMtx, mtx);
    PSMTXConcat(mtx, scaleMtx, mtx);

    animPoseMain(fp->animPoseId);
    animPoseDrawMtx(fp->animPoseId, mtx, 1, 0.0f, 2.0f);
    animPoseDrawMtx(fp->animPoseId, mtx, 2, 0.0f, 2.0f);
    animPoseDrawMtx(fp->animPoseId, mtx, 3, 0.0f, 2.0f);

    for (i = 0; i < fp->wireGroupCount; i++)
    {
        WireGroup * wg = &fp->wireGroups[i];
        for (j = 0; j < wg->count; j++)
        {
            sprintf(buf, "%c%d", i + 'A', j);
            wg->points[j] = &pts[animPoseGetGroupIdxSubname(fp->animPoseId, buf)];
        }
    }

    if (fp->wireColor.a == 0xFF)
    {
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(1, GX_LEQUAL, 1);
    }
    else
    {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(1, GX_LEQUAL, 0);
    }

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    {
        GXColor col = fp->wireColor;
        GXSetChanMatColor(GX_COLOR0A0, &col);
    }
    if (strncmp(gp->mapName, "ls", 2) == 0 || strcmp(gp->mapName, "sp4_17") == 0)
    {
        GXColor col = (GXColor) { 0xFF, 0xFF, 0xFF, fp->color.a };
        GXSetChanMatColor(GX_COLOR0A0, &col);
    }

    GXSetNumTevStages(1);
    GXSetTevOp(0, GX_PASSCLR);
    GXSetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetNumTexGens(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetLineWidth((u8) fp->wireLineWidth, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXLoadPosMtxImm(cp->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    for (i = 0; i < fp->wireGroupCount; i++)
    {
        WireGroup * wg = &fp->wireGroups[i];
        f32 step = 0.0f;
        if (!(wg->flags & 1))
        {
            continue;
        }
        for (j = 0; j < wg->curIdx; j++)
        {
            Vec3 * p0 = wg->points[j];
            Vec3 * p1 = wg->points[j + 1];
            f32 dist = PSVECDistance(p0, p1);
            Vec3 v0;
            Vec3 v1;
            if (dist == 0.0f)
            {
                continue;
            }
            step = fp->speed * ((1.0f / dist) * fp->wireScale);
            if (j < wg->curIdx - 1)
            {
                Vec3 a = { p0->x, p0->y + 2000.0f, p0->z };
                v0 = a;
                {
                    Vec3 b = { p1->x, p1->y + 2000.0f, p1->z };
                    v1 = b;
                }
            }
            else
            {
                Vec3 a = { p0->x, p0->y + 2000.0f, p0->z };
                v0 = a;
                {
                    Vec3 b = { p0->x + (p1->x - p0->x) * wg->progress,
                               (p0->y + (p1->y - p0->y) * wg->progress) + 2000.0f,
                               p0->z + (p1->z - p0->z) * wg->progress };
                    v1 = b;
                }
            }

            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            GXPosition3f32(v0.x, v0.y, v0.z);
            GXPosition3f32(v1.x, v1.y, v1.z);
            GXEnd();

            if ((fp->flags & 0x400) && i == 0 && j < 2)
            {
                if (!camCheck3d(camId))
                {
                    half = (0.5f * (60.0f - cp->targetDistance)) / 60.0f;
                    if (half > 0.5f)
                    {
                        half = 0.5f;
                    }
                    if (half < 0.0f)
                    {
                        half = 0.0001f;
                    }
                }
                else
                {
                    half = (3.0f * (320.0f - cp->targetDistance)) / 320.0f;
                    if (half > 3.0f)
                    {
                        half = 3.0f;
                    }
                    if (half < 0.0f)
                    {
                        half = 0.0001f;
                    }
                }

                if (v0.x == v1.x)
                {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(v0.x - half, v0.y, v0.z);
                    GXPosition3f32(v1.x - half, v1.y, v1.z);
                    GXPosition3f32(v1.x + half, v1.y, v1.z);
                    GXPosition3f32(v0.x + half, v0.y, v0.z);
                    GXEnd();
                }
                else if (v0.y == v1.y)
                {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(v0.x, v0.y - half, v0.z);
                    GXPosition3f32(v1.x, v1.y - half, v1.z);
                    GXPosition3f32(v1.x, v1.y + half, v1.z);
                    GXPosition3f32(v0.x, v0.y + half, v0.z);
                    GXEnd();
                }
                else if (v0.z == v1.z)
                {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(v0.x, v0.y, v0.z - half);
                    GXPosition3f32(v1.x, v1.y, v1.z - half);
                    GXPosition3f32(v1.x, v1.y, v1.z + half);
                    GXPosition3f32(v0.x, v0.y, v0.z + half);
                    GXEnd();
                }
                else
                {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(v0.x - half, v0.y - half, v0.z - half);
                    GXPosition3f32(v1.x - half, v1.y - half, v1.z - half);
                    GXPosition3f32(v1.x + half, v1.y + half, v1.z + half);
                    GXPosition3f32(v0.x + half, v0.y + half, v0.z + half);
                    GXEnd();
                }
            }
        }

        if (!(wg->flags & 2) && !(fp->flags & 0x40))
        {
            if (step <= 0.0f)
            {
                step = 0.5f;
            }
            if (fp->speed == 0.0f)
            {
                step = 0.0f;
            }
            wg->progress += step;
            if (wg->progress > 1.0f)
            {
                wg->curIdx++;
                if (wg->curIdx < wg->count)
                {
                    wg->progress = 0.0f;
                }
                else
                {
                    wg->progress = 1.0f;
                    wg->curIdx = wg->count - 1;
                    wg->flags |= 2;
                }
            }
        }
    }

    if (fp->wireGroups[0].flags & 2)
    {
        s32 active = 0;
        for (i = 0; i < fp->wireGroupCount; i++)
        {
            if ((fp->wireGroups[i].flags & 1) && !(fp->wireGroups[i].flags & 2))
            {
                active++;
            }
        }
        if (active < 4)
        {
            for (i = 0; i < fp->wireGroupCount; i++)
            {
                if (!(fp->wireGroups[i].flags & 1))
                {
                    fp->wireGroups[i].flags |= 1;
                    active++;
                    if (active >= 4)
                    {
                        break;
                    }
                }
            }
        }
    }

    for (i = 0; i < fp->wireGroupCount; i++)
    {
        if (!(fp->wireGroups[i].flags & 2))
        {
            break;
        }
    }
    if (i >= fp->wireGroupCount)
    {
        fp->flags |= 0x10;
    }
}

void func_8006ad9c(const char * name, const char * groupName, Vec3 * out)
{
    FrameEntry * fp = func_80068254(name);
    AnimPoseInternal * ap;
    Vec3 * pts;
    s32 idx;

    if (fp == NULL)
    {
        __assert2("framedrv.c", 0x57C, "fp",
                  "\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1 %s", name);
    }
    if (fp->type != FRAME_TYPE_WIRE)
    {
        __assert2("framedrv.c", 0x57D, "fp->type == FRAME_TYPE_WIRE",
                  "\x83^\x83" "C\x83v\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7 %s", name);
    }

    ap = animPoseGetAnimPosePtr(fp->animPoseId);
    pts = *ap->groupPositions;
    idx = animPoseGetGroupIdxSubname(fp->animPoseId, groupName);
    *out = pts[idx];
    out->y += 2000.0f;
}

}
