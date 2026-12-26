#include <common.h>
#include <spm/camdrv.h>
#define dispEntry _hdr_dispEntry
#include <spm/dispdrv.h>
#undef dispEntry
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam);

typedef struct
{
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 alpha;
    /* 0x18 */ s32 frame;
    /* 0x1C */ s32 maxFrame;
    /* 0x20 */ void * animA;
    /* 0x24 */ void * animB;
    /* 0x28 */ void * animC;
    /* 0x2C */ void * animD;
} EffSpmGetWork;

typedef struct
{
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s16 type;
    /* 0x0E */ s16 frame;
    /* 0x10 */ s16 maxFrame;
    /* 0x12 */ s16 scissorNo;
    /* 0x14 */ s16 rotC[4];
    /* 0x1C */ s16 rotD[4];
    /* 0x24 */ s16 rotB[3];
    /* 0x2A */ s16 pad_2a;
    /* 0x2C */ s32 cameraId;
} EffSpmHitWork;

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005f9e8(s32 param_1, GXColor col1, GXColor col2, f32 param_4);
extern void func_8005fab0(GXColor col);
extern void func_8005fb68(s32 param_1);
extern s32 func_800e11d0(void);

static const char * lbl_80409200[17] = {
    "A",
    "B1_100",
    "B2_100",
    "B1_80",
    "B2_80",
    "B1_60",
    "B2_60",
    "C_100",
    "C_80",
    "C_60",
    "C_120",
    "D_100",
    "D_80",
    "D_60",
    "D_40",
    "E",
    "F",
};

static void * lbl_8050c850[17];

EffEntry * func_800939e0(s32 type, f32 x, f32 y, f32 z, f32 rotZ);
void func_80093b28(EffEntry * entry);
void func_80093c34(s32 cameraId, void * param);
EffEntry * func_80094020(s32 type, f32 x, f32 y, f32 z);
void func_800941a4(EffEntry * entry, s32 cameraId);
void func_800941b0(EffEntry * entry);
void func_80094274(s32 cameraId, void * param);

EffEntry * func_800939e0(s32 type, f32 x, f32 y, f32 z, f32 rotZ)
{
    EffEntry * entry = effEntry();
    *(const char **) entry->unknown_0x14 = "spm_get";
    EffSpmGetWork * wp = (EffSpmGetWork *) __memAlloc(HEAP_EFFECT, sizeof(EffSpmGetWork));
    entry->userWork = wp;
    entry->mainFunc = func_80093b28;
    entry->flags |= 2;
    wp->type = type;
    wp->animA = func_8005fc64("get", "A");
    wp->animB = func_8005fc64("get", "B");
    wp->animC = func_8005fc64("get", "C");
    wp->animD = func_8005fc64("get", "D");
    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotZ = rotZ;
    wp->alpha = 1.0f;
    wp->maxFrame = func_8005fe84((u32) wp->animA | 0xFFFF);
    return entry;
}

void func_80093b28(EffEntry * entry)
{
    EffSpmGetWork * wp = (EffSpmGetWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        wp->alpha = 0.98f;
    }

    if (wp->alpha < 1.0f)
    {
        wp->alpha -= 0.05f;
    }

    if (wp->alpha < 0.0f)
    {
        effDelete(entry);
        return;
    }

    wp->frame++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    s32 camId;
    switch (wp->type)
    {
        case 2:
        case 3:
        case 4:
        case 5:
            camId = 5;
            break;
        default:
            camId = 7;
            break;
    }
    if (func_800e11d0() != 0)
    {
        camId = 7;
    }
    dispEntry(camId, 13, ((f32 (*)(Vec3 *)) dispCalcZ)(&pos2), func_80093c34, entry);
}

void func_80093c34(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EffSpmGetWork * wp = (EffSpmGetWork *) entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    static const f32 scales[6] = {
        1.0f, 0.8f, 0.5f, 0.5f, 0.3f, 0.3f,
    };
    static const GXColor cols[12] = {
        { 0xF0, 0xC8, 0x5D, 0xFF }, { 0xE1, 0x78, 0x00, 0xFF },
        { 0xBD, 0xE1, 0x7C, 0xFF }, { 0x63, 0xD1, 0x3E, 0xFF },
        { 0xFF, 0xB4, 0xBF, 0xFF }, { 0xFC, 0x48, 0x62, 0xFF },
        { 0xCB, 0xA9, 0xDE, 0xFF }, { 0xAC, 0x5D, 0xD8, 0xFF },
        { 0x78, 0xD2, 0xE6, 0xFF }, { 0x00, 0xA3, 0xE0, 0xFF },
        { 0xF1, 0xB8, 0xD8, 0xFF }, { 0xF2, 0x68, 0xB7, 0xFF },
    };

    ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
        rotMtx, 'y', (f32) DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, rotMtx, mtx1);

    if (camCheck3d(5) != 0)
    {
        PSMTXTrans(mtx2, 0.0f, 0.0f, 5.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);
        PSMTXScale(mtx2, scales[wp->type], scales[wp->type], 0.2f);
    }
    else
    {
        PSMTXScale(mtx2, scales[wp->type], scales[wp->type], 1.0f);
    }
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);

    ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(mtx2, 'z', (f32) DEG_TO_RAD(wp->rotZ));
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);

    static const GXColor colE1 = { 0xE1, 0xE1, 0xE1, 0xFF };
    u8 alpha = (u8) (255.0f * wp->alpha);
    GXColor col1 = { 0xFF, 0xFF, 0xFF, alpha };
    s32 idx = wp->type * 2 + 1;
    GXColor col2 = cols[idx];
    col2.a = alpha;
    func_8005fab0(col1);

    func_8005f9e8(0x11, colE1, cols[wp->type * 2], 3.0f);
    func_8005f82c(wp->animA, mtx1, (f32) (wp->frame - 1));
    if ((u32) wp->type <= 2)
    {
        func_8005f82c(wp->animC, mtx1, (f32) (wp->frame - 1));
    }
    func_8005f9e8(-1, colE1, colE1, 1.0f);

    func_8005fab0(col2);
    func_8005f82c(wp->animB, mtx1, (f32) (wp->frame - 1));

    if (wp->type == 0)
    {
        func_8005fab0(col1);
        func_8005f9e8(0x11, cols[wp->type * 2], colE1, 3.0f);
        func_8005f82c(wp->animD, mtx1, (f32) (wp->frame - 1));
        func_8005f9e8(-1, colE1, colE1, 1.0f);
    }

    func_8005fab0(colE1);
}

EffEntry * func_80094020(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = effEntryType(1);
    if (entry == NULL)
    {
        return NULL;
    }

    static const struct
    {
        char name[8];
        char group[4];
    } hitStrs = { "spm_hit", "hit" };

    *(const char **) entry->unknown_0x14 = hitStrs.name;
    EffSpmHitWork * wp = (EffSpmHitWork *) __memAlloc(HEAP_EFFECT, sizeof(EffSpmHitWork));
    entry->userWork = wp;
    entry->mainFunc = func_800941b0;
    entry->flags |= 2;
    wp->scissorNo = -1;
    wp->type = (s16) type;

    s32 i;
    for (i = 0; i < 17; i++)
    {
        lbl_8050c850[i] = func_8005fc64(hitStrs.group, lbl_80409200[i]);
    }

    wp->frame = 0;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->maxFrame = (s16) func_8005fe84((u32) lbl_8050c850[0] | 0xFFFF);

    for (i = 0; i < 3; i++)
    {
        wp->rotB[i] = (s16) irand(360);
    }
    for (i = 0; i < 4; i++)
    {
        wp->rotC[i] = (s16) irand(360);
    }
    for (i = 0; i < 4; i++)
    {
        wp->rotD[i] = (s16) irand(360);
    }
    wp->cameraId = 9;
    return entry;
}

void func_800941a4(EffEntry * entry, s32 cameraId)
{
    EffSpmHitWork * wp = (EffSpmHitWork *) entry->userWork;
    wp->cameraId = cameraId;
}

void func_800941b0(EffEntry * entry)
{
    EffSpmHitWork * wp = (EffSpmHitWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > wp->maxFrame)
    {
        effDelete(entry);
        return;
    }

    wp->frame++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    if (wp->scissorNo >= 0)
    {
        dispSetCurScissor(wp->scissorNo);
    }
    dispEntry(wp->cameraId, 13, ((f32 (*)(Vec3 *)) dispCalcZ)(&pos2), func_80094274, entry);
}

void func_80094274(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EffSpmHitWork * wp = (EffSpmHitWork *) entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;
    s32 i;

    static const GXColor hitCols[16] = {
        { 0xFF, 0xDE, 0xDE, 0xFF },
        { 0xFF, 0x9D, 0x9D, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xDE, 0xDE, 0xFF },
        { 0xFF, 0x6C, 0x00, 0xFF },
        { 0x68, 0x15, 0x09, 0xFF },
        { 0xFF, 0xD2, 0x00, 0xFF },
        { 0xFF, 0x6C, 0x00, 0xFF },
        { 0xFF, 0xFF, 0x00, 0xFF },
        { 0x7C, 0x55, 0x08, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x00, 0xFF },
        { 0x98, 0xE7, 0xFF, 0xFF },
        { 0x05, 0x6D, 0x99, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0x98, 0xE7, 0xFF, 0xFF },
    };

    ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(
        rotMtx, 'y', (f32) DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, rotMtx, mtx1);

    PSMTXTrans(mtx2, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx1);

    s32 idx = wp->frame - 1;
    if (idx >= 4)
    {
        idx = 3;
    }
    func_8005fab0(hitCols[(wp->type & 3) * 4 + idx]);
    func_8005fb68(0);

    func_8005f82c(lbl_8050c850[0], mtx1, (f32) (wp->frame - 1));
    func_8005f82c(lbl_8050c850[15], mtx1, (f32) (wp->frame - 1));
    if (wp->type >= 4)
    {
        func_8005f82c(lbl_8050c850[16], mtx1, (f32) (wp->frame - 1));
    }

    for (i = 0; i < 3; i++)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(mtx2, 'z', (f32) DEG_TO_RAD((f32) wp->rotB[i]));
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx2);
        s32 j = i * 2;
        func_8005f82c(lbl_8050c850[j + 1], mtx2, (f32) (wp->frame - 1));
        func_8005f82c(lbl_8050c850[j + 2], mtx2, (f32) (wp->frame - 1));
    }

    for (i = 0; i < 4; i++)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(mtx2, 'z', (f32) DEG_TO_RAD((f32) wp->rotC[i]));
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx2);
        func_8005f82c(lbl_8050c850[7 + i], mtx2, (f32) (wp->frame - 1));
    }

    for (i = 0; i < 4; i++)
    {
        ((void (*)(Mtx34, char, f32)) PSMTXRotRad)(mtx2, 'z', (f32) DEG_TO_RAD((f32) wp->rotD[i]));
        ((void (*)(Mtx34, Mtx34, Mtx34)) PSMTXConcat)(mtx1, mtx2, mtx2);
        func_8005f82c(lbl_8050c850[11 + i], mtx2, (f32) (wp->frame - 1));
    }

    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    func_8005fab0(white);
    func_8005fb68(-1);
}

}
