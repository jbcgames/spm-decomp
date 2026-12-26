#include <common.h>
#define GXPixModeSync GXPixModeSync_unused
#define GXSetTexCopySrc GXSetTexCopySrc_unused
#define GXSetTexCopyDst GXSetTexCopyDst_unused
#define GXCopyTex GXCopyTex_unused
#define GXGetTexBufferSize GXGetTexBufferSize_unused
#include <wii/gx.h>
#undef GXPixModeSync
#undef GXSetTexCopySrc
#undef GXSetTexCopyDst
#undef GXCopyTex
#undef GXGetTexBufferSize
#include <wii/os.h>
#define DEMOGetRenderModeObj DEMOGetRenderModeObj_unused
#include <wii/DEMOInit.h>
#undef DEMOGetRenderModeObj
#include <spm/dispdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

#define offscreenReset offscreenReset_unused
#define offscreenEntry offscreenEntry_unused
#define offscreenDisp offscreenDisp_unused
#define offscreenAddBoundingBox offscreenAddBoundingBox_unused
#define func_800350a0 func_800350a0_unused
#define func_800350fc func_800350fc_unused
#define offscreenNameToId offscreenNameToId_unused
#define func_8003521c func_8003521c_unused
#define func_800352b4 func_800352b4_unused
#define func_800352cc func_800352cc_unused
#define func_800353c4 func_800353c4_unused
#define func_80035478 func_80035478_unused
#include <spm/offscreendrv.h>
#undef offscreenReset
#undef offscreenEntry
#undef offscreenDisp
#undef offscreenAddBoundingBox
#undef func_800350a0
#undef func_800350fc
#undef offscreenNameToId
#undef func_8003521c
#undef func_800352b4
#undef func_800352cc
#undef func_800353c4
#undef func_80035478

#define OFFSCREEN_NAME_LENGTH 16

typedef struct
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ char name[OFFSCREEN_NAME_LENGTH];
    /* 0x14 */ s32 camNo;
    /* 0x18 */ u16 minX;
    /* 0x1A */ u16 minY;
    /* 0x1C */ u16 maxX;
    /* 0x1E */ u16 maxY;
    /* 0x20 */ GXTexObj texObj;
    /* 0x40 */ u32 texFmt;
    /* 0x44 */ u32 unk_0x44;
    /* 0x48 */ SmartAllocation * buf;
    /* 0x4C */ u16 prevMinX;
    /* 0x4E */ u16 prevMinY;
    /* 0x50 */ u16 prevMaxX;
    /* 0x52 */ u16 prevMaxY;
} OffscreenEntry;

typedef struct
{
    /* 0x00 */ s32 offscreen_num;
    /* 0x04 */ OffscreenEntry * entries;
} OffscreenWork;

static OffscreenWork work;
static OffscreenWork * wp = &work;

#line 1 "offscreendrv.c"

extern "C" {
GXRenderModeObj * DEMOGetRenderModeObj(void);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
void GXCopyTex(void * dest, u8 clear);
void GXPixModeSync(void);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void offscreenReset(void);
s32 offscreenEntry(const char * name);
void offscreenDisp(s32 camNo, void * param);
void offscreenAddBoundingBox(s32 offscreenId, u16 x0, u16 y0, u16 x1, u16 y1);
BOOL func_800350a0(s32 offscreenId, u16 * x0, u16 * y0, u16 * x1, u16 * y1);
void func_800350fc(s32 offscreenId, GXTexObj ** outTex, SmartAllocation ** outAlloc);
s32 offscreenNameToId(const char * name);
BOOL func_8003521c(const char * name);
const char * func_800352b4(s32 offscreenId);
OffscreenEntry * func_800352cc(const char * name);
void func_800353c4(const char * name);
BOOL func_80035478(s32 offscreenId, u16 * x0, u16 * y0, u16 * x1, u16 * y1);
void func_800354d8(const char * name, s32 camNo);
}

void offscreenInit(void)
{
    wp->offscreen_num = 10;
    wp->entries = (OffscreenEntry *)__memAlloc(0, (u32)(wp->offscreen_num * (s32)sizeof(OffscreenEntry)));
}

void offscreenReset(void)
{
    memset(wp->entries, 0, (u32)(wp->offscreen_num * (s32)sizeof(OffscreenEntry)));
}

s32 offscreenEntry(const char * name)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    for (i = 0, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(57, i == n, "名前が重複(offscr) %s", name ? name : "no name\n");

    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if (!(entry->flags & 1))
        {
            break;
        }
    }
    SPM_ASSERT_(63, i < n, "OFFSCREENのエントリ最大数 をこえた");
    SPM_ASSERT_(65, strlen(name) < OFFSCREEN_NAME_LENGTH, "OFFSCREENの名前長い");

    entry->flags = 1;
    strcpy(entry->name, name);
    entry->minX = 0x3FC;
    entry->minY = 0x3FC;
    entry->maxX = 2;
    entry->maxY = 2;
    entry->prevMinX = 0x3FC;
    entry->prevMinY = 2;
    entry->prevMaxX = 2;
    entry->prevMaxY = 2;
    entry->texFmt = 5;
    entry->unk_0x44 = 5;
    entry->camNo = 1;
    return i;
}

void offscreenDisp(s32 camNo, void * param)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    (void)param;
    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->flags & 2) && camNo == entry->camNo)
        {
            u16 w = (u16)(entry->maxX - entry->minX);
            u16 h = (u16)(entry->maxY - entry->minY);
            GXSetTexCopySrc(entry->minX, entry->minY, w, h);
            GXSetTexCopyDst(w, h, entry->texFmt, 0);
            entry->buf = smartAlloc(GXGetTexBufferSize(w, h, entry->texFmt, 0, 0), 3);
            GXSetZMode(1, 3, 1);
            GXCopyTex(entry->buf->data, 1);
            GXPixModeSync();
            DCFlushRange(entry->buf->data, GXGetTexBufferSize(w, h, entry->texFmt, 0, 0));
            GXInitTexObj(&entry->texObj, entry->buf->data, w, h, entry->unk_0x44, 0, 0, 0);
            entry->flags |= 4;
            sysWaitDrawSync();
        }
    }
}

void offscreenMain(void)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if (entry->flags & 1)
        {
            entry->flags &= ~6U;
            entry->prevMinX = entry->minX;
            entry->prevMinY = entry->minY;
            entry->prevMaxX = entry->maxX;
            entry->prevMaxY = entry->maxY;
            entry->minX = 0x3FC;
            entry->minY = 0x3FC;
            entry->maxX = 2;
            entry->maxY = 2;
        }
    }
    dispEntry(1, 14, 0.0f, (DispCallback *)offscreenDisp, NULL);
}

void offscreenAddBoundingBox(s32 offscreenId, u16 x0, u16 y0, u16 x1, u16 y1)
{
    OffscreenEntry * entry;

    SPM_ASSERT_(219, (offscreenId >= 0 && offscreenId < wp->offscreen_num), "offscreenId が範囲外です。");
    if (x1 <= x0)
    {
        return;
    }

    entry = &wp->entries[offscreenId];
    if (!(entry->flags & 1))
    {
        return;
    }

    if (x0 >= 2)
    {
        x0 -= 2;
    }
    if (y0 >= 2)
    {
        y0 -= 2;
    }
    if (x1 <= *(u16 *)((u8 *)DEMOGetRenderModeObj() + 4) - 2)
    {
        x1 += 2;
    }
    if (y1 <= *(u16 *)((u8 *)DEMOGetRenderModeObj() + 6) - 2)
    {
        y1 += 2;
    }

    x0 -= x0 & 1;
    y0 -= y0 & 1;
    x1 += x1 & 1;
    y1 += y1 & 1;

    if (x0 < entry->minX)
    {
        entry->minX = x0;
        entry->flags |= 2;
    }
    if (y0 < entry->minY)
    {
        entry->minY = y0;
        entry->flags |= 2;
    }
    if (x1 > entry->maxX)
    {
        entry->maxX = x1;
        entry->flags |= 2;
    }
    if (y1 > entry->maxY)
    {
        entry->maxY = y1;
        entry->flags |= 2;
    }
}

BOOL func_800350a0(s32 offscreenId, u16 * x0, u16 * y0, u16 * x1, u16 * y1)
{
    OffscreenEntry * entry = &wp->entries[offscreenId];
    if (!(entry->flags & 1))
    {
        return 0;
    }
    if (!(entry->flags & 2))
    {
        return 0;
    }
    *x0 = entry->minX;
    *y0 = entry->minY;
    *x1 = entry->maxX;
    *y1 = entry->maxY;
    return 1;
}

void func_800350fc(s32 offscreenId, GXTexObj ** outTex, SmartAllocation ** outAlloc)
{
    OffscreenEntry * entry = &wp->entries[offscreenId];
    if (!(entry->flags & 1))
    {
        *outTex = NULL;
        *outAlloc = NULL;
        return;
    }
    if (!(entry->flags & 2))
    {
        *outTex = NULL;
        *outAlloc = NULL;
        return;
    }
    if (!(entry->flags & 4))
    {
        *outTex = NULL;
        *outAlloc = NULL;
        return;
    }
    *outTex = &entry->texObj;
    *outAlloc = entry->buf;
}

s32 offscreenNameToId(const char * name)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(338, i < n, "指定された名前のOFFSCREENはない\n [ %s ]", name);
    return i;
}

BOOL func_8003521c(const char * name)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    if (i >= n)
    {
        return 0;
    }
    return 1;
}

const char * func_800352b4(s32 offscreenId)
{
    return wp->entries[offscreenId].name;
}

OffscreenEntry * func_800352cc(const char * name)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(393, i < n,
        "指定された名前のOFFSCREENはない\n [ %s ]\n %d %d %d\n %X %X %X %X",
        name,
        marioGetPtr()->motionId,
        marioGetPtr()->prevMotionId,
        marioGetPtr()->subMotionId,
        marioGetPtr()->flags,
        marioGetPtr()->miscFlags,
        marioGetPtr()->dispFlags,
        marioGetPtr()->trigFlags);
    return entry;
}

void func_800353c4(const char * name)
{
    s32 i;
    s32 n;
    OffscreenEntry * entry;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(412, i != n, "リリース対象のオフスクリーン名がありません。\n[ %s ]", name);
    entry->flags = 0;
}

BOOL func_80035478(s32 offscreenId, u16 * x0, u16 * y0, u16 * x1, u16 * y1)
{
    OffscreenEntry * entry = &wp->entries[offscreenId];
    if (!(entry->flags & 1))
    {
        return 0;
    }
    if (entry->prevMinX > entry->prevMaxX)
    {
        return 0;
    }
    *x0 = entry->prevMinX;
    *y0 = entry->prevMinY;
    *x1 = entry->prevMaxX;
    *y1 = entry->prevMaxY;
    return 1;
}

void func_800354d8(const char * name, s32 camNo)
{
    OffscreenEntry * entry;
    s32 n;
    s32 i;

    n = wp->offscreen_num;
    entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(393, i < n,
        "指定された名前のOFFSCREENはない\n [ %s ]\n %d %d %d\n %X %X %X %X",
        name,
        marioGetPtr()->motionId,
        marioGetPtr()->prevMotionId,
        marioGetPtr()->subMotionId,
        marioGetPtr()->flags,
        marioGetPtr()->miscFlags,
        marioGetPtr()->dispFlags,
        marioGetPtr()->trigFlags);
    entry->camNo = camNo;
}
