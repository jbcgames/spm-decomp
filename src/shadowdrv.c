#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/hitdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ u8 mode;
/* 0x03 */ u8 type;
/* 0x04 */ Vec3 pos;
/* 0x10 */ f32 volDecay0;
/* 0x14 */ f32 volDecay1;
/* 0x18 */ f32 height;
/* 0x1C */ s16 unk_0x1c;
/* 0x1E */ u16 size;
/* 0x20 */ Vec3 scale;
/* 0x2C */ u8 unk_0x2c;
/* 0x2D */ u8 pad_0x2d[0x33];
} ShadowEntry;
SIZE_ASSERT(ShadowEntry, 0x60)

typedef struct
{
/* 0x000 */ u32 flags;
/* 0x004 */ s32 drawCount;
/* 0x008 */ s32 configId;
/* 0x00C */ Mtx34 viewMtx;
/* 0x03C */ u8 unk_0x3c[0x40];
/* 0x07C */ Mtx34 projTexMtx;
/* 0x0AC */ Mtx34 depthMtx;
/* 0x0DC */ GXTexObj texObj;
/* 0x0FC */ SmartAllocation * texBuf;
/* 0x100 */ GXColor color;
/* 0x104 */ s32 entryCount;
/* 0x108 */ ShadowEntry * entries;
/* 0x10C */ s32 projection;
/* 0x110 */ s32 defaultMode;
/* 0x114 */ f32 defaultHeight;
/* 0x118 */ s32 defaultCollision;
} ShadowCharWork;
SIZE_ASSERT(ShadowCharWork, 0x11c)

typedef struct
{
/* 0x000 */ u32 flags;
/* 0x004 */ s32 drawCount;
/* 0x008 */ s32 configId;
/* 0x00C */ Mtx34 viewMtx;
/* 0x03C */ u8 unk_0x3c[0x40];
/* 0x07C */ Mtx34 projTexMtx;
/* 0x0AC */ Mtx34 depthMtx;
/* 0x0DC */ GXTexObj texObj;
/* 0x0FC */ SmartAllocation * texBuf;
/* 0x100 */ GXColor color;
} ShadowSubWork;
SIZE_ASSERT(ShadowSubWork, 0x104)

typedef struct
{
/* 0x00 */ u8 unk_0x00[0x28];
/* 0x28 */ f32 right;
/* 0x2C */ f32 top;
/* 0x30 */ f32 nearZ;
/* 0x34 */ f32 farZ;
/* 0x38 */ s32 isOrtho;
/* 0x3C */ u32 depthFmt;
/* 0x40 */ s32 texSizeIdx;
/* 0x44 */ f32 bias;
} ShadowConfig;
SIZE_ASSERT(ShadowConfig, 0x48)

typedef struct
{
/* 0x000 */ u8 unk_0x000[0x368];
/* 0x368 */ f32 viewport[6];
/* 0x380 */ u32 scissor[4];
/* 0x390 */ Mtx34 savedCamMtx;
} ShadowSavedState;

extern ShadowConfig lbl_80405fe0[];
extern const char lbl_8032486c[];
extern u16 lbl_80406070[];
extern f32 lbl_804060c0[];
extern void effGetTexObjN64(s32 id, GXTexObj * dest);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 right, u16 top, u16 bottom);
void polygonInit(void);
void textureInit(void);
void shadowCharShadowDisp_Polygon(s32 camNo);
void shadowCharShadowDisp_Texture(s32 camNo);


static ShadowCharWork charWork;
static ShadowCharWork * charWp = &charWork;
static ShadowSubWork projWork;
static ShadowSubWork * projWp = &projWork;
static ShadowSubWork depthWork;
static ShadowSubWork * depthWp = &depthWork;
static GXTexObj ramp8TexObj;
static GXTexObj ramp16TexObj;
static f32 savedViewport[6];
static u32 savedScissor[4];
static Mtx34 savedCamMtx;

void shadowInit(void);
void shadowMain(void);
void shadowDisp(s32 camNo, void * param);
void shadowCharShadowInit(void);
BOOL _filter(ShadowEntry * entry, HitObj * hit);
s32 shadowEntry(f32 x, f32 y, f32 z, f32 decay);
s32 shadowEntryMode(u8 mode, f32 x, f32 y, f32 z, f32 decay);
void shadowSetType(s32 id, u8 type);
void func_800375e4(s32 id, u8 val);
void func_800375fc(s32 id, f32 x, f32 y, f32 z);
void func_8003763c(s32 id, f32 sx, f32 sy, f32 sz);
void func_8003765c(s32 id);
void shadowSetVolumeDecay(s32 id, f32 v0, f32 v1);
void shadowSetSize(s32 id, u16 size);
void shadowSetCollision(s32 id, BOOL on);
void shadowFlagOff(s32 id, u16 flag);
GXTexObj * shadowGetCharShadowTexObj(void);
Mtx34 * shadowGetCharShadowProjTexMtx(void);
GXColor shadowGetCharShadowColor(void);
s32 shadowGetCharShadowProjection(void);
GXTexObj * shadowGetRamp8TexObj(void);
GXTexObj * shadowGetRamp16TexObj(void);
void shadowDepthShadowDrawCountUp(void);
GXTexObj * shadowGetDepthShadowTexObj(void);
Mtx34 * shadowGetDepthShadowDepthMtx(void);
Mtx34 * shadowGetDepthShadowProjTexMtx(void);
GXColor shadowGetDepthShadowColor(void);
ShadowConfig * shadowGetDepthShadowConfig(void);
void shadowProjShadowDrawCountUp(void);
GXTexObj * shadowGetProjShadowTexObj(void);
Mtx34 * shadowGetProjShadowProjTexMtx(void);
GXColor shadowGetProjShadowColor(void);
ShadowConfig * shadowGetProjShadowConfig(void);
void func_800378c8(ShadowConfig * cfg, Mtx34 * viewMtx, Mtx34 * depthMtx, Mtx34 * projTexMtx);
void projShadowEnd(s32 camNo, ShadowSubWork * sw);
void depthShadowEnd(s32 camNo, ShadowSubWork * sw);

GXTexObj * smartTexObj(GXTexObj * obj, SmartAllocation * alloc);

#define MAX_SHADOWOBJ 320
#line 1 "shadowdrv.c"

void shadowInit(void)
{
    shadowCharShadowInit();
    depthWp->flags = 2;
    depthWp->drawCount = 0;
    depthWp->configId = 0;
    {
        GXColor col = { 0, 0, 0, 64 };
        depthWp->color = col;
    }
    projWp->flags = 2;
    projWp->drawCount = 0;
    projWp->configId = 0;
    {
        GXColor col = { 0, 0, 0, 64 };
        projWp->color = col;
    }
}

void shadowMain(void)
{
    dispEntry(5, 9, 0.0f, (DispCallback *)shadowDisp, NULL);
    dispEntry(1, 9, 0.0f, (DispCallback *)shadowDisp, NULL);
    dispEntry(7, 9, 0.0f, (DispCallback *)shadowDisp, NULL);
    dispEntry(9, 9, 0.0f, (DispCallback *)shadowDisp, NULL);
    if (charWp->projection != 0)
    {
        dispEntry(2, 2, 0.0f, (DispCallback *)shadowDisp, NULL);
    }
    dispEntry(2, 4, 0.0f, (DispCallback *)shadowDisp, NULL);
    dispEntry(2, 10, 0.0f, (DispCallback *)shadowDisp, NULL);
    dispEntry(2, 14, 0.0f, (DispCallback *)shadowDisp, NULL);

    charWp->entryCount = 0;
    charWp->flags &= ~1U;
    charWp->drawCount = 0;
    if (strncmp(gp->mapName, "ls", 2) == 0)
    {
        charWp->color.b = 0xff;
        charWp->color.g = 0xff;
        charWp->color.r = 0xff;
    }
    else
    {
        charWp->color.b = 0;
        charWp->color.g = 0;
        charWp->color.r = 0;
    }
    projWp->flags &= ~1U;
    projWp->drawCount = 0;
    depthWp->flags &= ~1U;
    depthWp->drawCount = 0;
}

#pragma dont_inline on
void shadowCharShadowInit(void)
{
    charWp->flags = 0;
    charWp->drawCount = 0;
    charWp->configId = 1;
    {
        struct { u8 r, g, b, a; } col = { 0, 0, 0, 110 };
        charWp->color.r = col.r;
        charWp->color.g = col.g;
        charWp->color.b = col.b;
        charWp->color.a = col.a;
    }
    charWp->projection = 1;
    charWp->defaultMode = 2;
    charWp->defaultHeight = 20.0f;
    charWp->defaultCollision = 1;
    charWp->entryCount = 0;
    charWp->entries = (ShadowEntry *)__memAlloc(0, 0x7800);
    u16 size = lbl_80406070[0];
    charWp->texBuf = smartAlloc(
        ((u32 (*)(u16, u16, u32, u8, u8))GXGetTexBufferSize)(size, size, 2, 0, 0),
        0
    );
}
#pragma dont_inline off

BOOL _filter(ShadowEntry * entry, HitObj * hit)
{
    u32 attr = ((u32 (*)(HitObj *))hitGetAttr)(hit);
    if (attr & 0x80000)
    {
        return 0;
    }
    if (attr & 0x40000000)
    {
        return 0;
    }
    if (attr & 0x80000000)
    {
        u32 * p = *(u32 **)((u8 *)hit + 0x100);
        if (*p & 0x100)
        {
            return 0;
        }
        if (__fabsf(entry->pos.z - *(f32 *)((u8 *)hit + 0xf0)) > 150.0f)
        {
            return 0;
        }
    }
    return 1;
}

s32 shadowEntry(f32 x, f32 y, f32 z, f32 decay)
{
    s32 id = charWp->entryCount;
    ShadowEntry * entry = &charWp->entries[id];
    if (!(id < MAX_SHADOWOBJ)) { __assert2(lbl_8032486c + 0xb, 1723, lbl_8032486c + 0x17, lbl_8032486c + 0x2a); }

    entry->flags = 0;
    if (charWp->defaultCollision != 0)
    {
        entry->flags |= 1;
    }
    {
        Vec3 pos = { x, y, z };
        entry->pos = pos;
    }
    entry->volDecay1 = decay;
    entry->volDecay0 = decay;
    entry->height = charWp->defaultHeight;
    entry->mode = (u8)charWp->defaultMode;
    entry->type = 0;
    entry->unk_0x1c = -1;
    entry->size = 5;
    entry->scale.x = 1.0f;
    entry->scale.y = 0.2f;
    entry->scale.z = 0.4f;
    entry->unk_0x2c = 0xff;
    charWp->entryCount++;
    return id;
}

s32 shadowEntryMode(u8 mode, f32 x, f32 y, f32 z, f32 decay)
{
    s32 id = charWp->entryCount;
    ShadowEntry * entry = &charWp->entries[id];
    if (!(id < MAX_SHADOWOBJ)) { __assert2(lbl_8032486c + 0xb, 1780, lbl_8032486c + 0x17, lbl_8032486c + 0x2a); }

    entry->flags = 0;
    if (charWp->defaultCollision != 0)
    {
        entry->flags |= 1;
    }
    {
        Vec3 pos = { x, y, z };
        entry->pos = pos;
    }
    entry->volDecay1 = decay;
    entry->volDecay0 = decay;
    entry->height = charWp->defaultHeight;
    entry->mode = mode;
    entry->type = 0;
    entry->unk_0x1c = -1;
    entry->size = 5;
    entry->scale.x = 1.0f;
    entry->scale.y = 0.2f;
    entry->scale.z = 0.4f;
    entry->unk_0x2c = 0xff;
    charWp->entryCount++;
    return id;
}

void shadowSetType(s32 id, u8 type)
{
    charWp->entries[id].type = type;
}

void func_800375e4(s32 id, u8 val)
{
    charWp->entries[id].unk_0x2c = val;
}

void func_800375fc(s32 id, f32 x, f32 y, f32 z)
{
    Vec3 pos = { x, y, z };
    charWp->entries[id].pos = pos;
}

void func_8003763c(s32 id, f32 sx, f32 sy, f32 sz)
{
    ShadowEntry * entry = &charWp->entries[id];
    entry->scale.x = sx;
    entry->scale.y = sy;
    entry->scale.z = sz;
}

void func_8003765c(s32 id)
{
    ShadowEntry * entry = &charWp->entries[id];
    entry->volDecay0 = entry->volDecay1;
}

void shadowSetVolumeDecay(s32 id, f32 v0, f32 v1)
{
    ShadowEntry * entry = &charWp->entries[id];
    entry->volDecay0 = v0;
    entry->volDecay1 = v1;
}

void shadowSetSize(s32 id, u16 size)
{
    charWp->entries[id].size = size;
}

void shadowSetCollision(s32 id, BOOL on)
{
    ShadowEntry * entry = &charWp->entries[id];
    if (on)
    {
        entry->flags |= 1;
    }
    else
    {
        entry->flags &= ~1;
    }
}

void shadowFlagOff(s32 id, u16 flag)
{
    charWp->entries[id].flags &= ~flag;
}

GXTexObj * shadowGetCharShadowTexObj(void)
{
    if (charWp->flags & 1)
    {
        return smartTexObj(&charWp->texObj, charWp->texBuf);
    }
    return NULL;
}

Mtx34 * shadowGetCharShadowProjTexMtx(void)
{
    return &charWp->projTexMtx;
}

GXColor shadowGetCharShadowColor(void)
{
    return charWp->color;
}

s32 shadowGetCharShadowProjection(void)
{
    return charWp->projection;
}

GXTexObj * shadowGetRamp8TexObj(void)
{
    return &ramp8TexObj;
}

GXTexObj * shadowGetRamp16TexObj(void)
{
    return &ramp16TexObj;
}

void shadowDepthShadowDrawCountUp(void)
{
    depthWp->drawCount++;
}

GXTexObj * shadowGetDepthShadowTexObj(void)
{
    if (depthWp->flags & 1)
    {
        return smartTexObj(&depthWp->texObj, depthWp->texBuf);
    }
    return NULL;
}

Mtx34 * shadowGetDepthShadowDepthMtx(void)
{
    return &depthWp->depthMtx;
}

Mtx34 * shadowGetDepthShadowProjTexMtx(void)
{
    return &depthWp->projTexMtx;
}

GXColor shadowGetDepthShadowColor(void)
{
    GXColor col;
    col.r = (u8)(((255 - depthWp->color.r) * depthWp->color.a) / 255);
    col.g = (u8)(((255 - depthWp->color.g) * depthWp->color.a) / 255);
    col.b = (u8)(((255 - depthWp->color.b) * depthWp->color.a) / 255);
    col.a = 0;
    return col;
}

ShadowConfig * shadowGetDepthShadowConfig(void)
{
    return &lbl_80405fe0[depthWp->configId];
}

void shadowProjShadowDrawCountUp(void)
{
    projWp->drawCount++;
}

GXTexObj * shadowGetProjShadowTexObj(void)
{
    if (projWp->flags & 1)
    {
        return smartTexObj(&projWp->texObj, projWp->texBuf);
    }
    return NULL;
}

Mtx34 * shadowGetProjShadowProjTexMtx(void)
{
    return &projWp->projTexMtx;
}

GXColor shadowGetProjShadowColor(void)
{
    return projWp->color;
}

ShadowConfig * shadowGetProjShadowConfig(void)
{
    return &lbl_80405fe0[projWp->configId];
}

void func_800378c8(ShadowConfig * cfg, Mtx34 * viewMtx, Mtx34 * depthMtx, Mtx34 * projTexMtx)
{
    Mtx34 lightMtx;
    Mtx34 tmpMtx;
    s32 is16 = (cfg->depthFmt > 2);

    if (projTexMtx != NULL)
    {
        if (cfg->isOrtho == 0)
        {
            ((void (*)(Mtx34, f32, f32, f32, f32, f32, f32, f32, f32, f32))C_MTXLightFrustum)(lightMtx, -cfg->top, cfg->top, cfg->right, -cfg->right, cfg->nearZ, 0.5f, 0.5f, 0.5f, 0.5f);
        }
        else
        {
            ((void (*)(Mtx34, f32, f32, f32, f32, f32, f32, f32, f32))C_MTXLightOrtho)(lightMtx, -cfg->top, cfg->top, cfg->right, -cfg->right, 0.5f, 0.5f, 0.5f, 0.5f);
        }
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(lightMtx, *viewMtx, *projTexMtx);
    }

    if (depthMtx != NULL)
    {
        f32 nearZ = cfg->nearZ;
        f32 farZ = cfg->farZ;
        f32 diff = farZ - nearZ;
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, 0.0f, 0.0f, 0.0f);
        f32 scale = is16 ? 256.0f : 16.0f;
        if (cfg->isOrtho == 0)
        {
            f32 a = farZ / diff;
            f32 b = (farZ * nearZ) / diff;
            tmpMtx[2][2] = 1.0f;
            tmpMtx[0][2] = a;
            tmpMtx[0][3] = b;
            tmpMtx[1][2] = a * scale;
            tmpMtx[1][3] = b * scale;
            tmpMtx[2][3] = cfg->bias;
        }
        else
        {
            f32 a = -1.0f / diff;
            f32 b = -nearZ / diff;
            tmpMtx[0][2] = a;
            tmpMtx[0][3] = b;
            tmpMtx[1][2] = a * scale;
            tmpMtx[1][3] = b * scale;
            tmpMtx[2][3] = 1.0f + cfg->bias;
        }
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(tmpMtx, *viewMtx, *depthMtx);
    }
}

static void _setVp(f32 * vp) {
    ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
}
static void _setSc(u32 * sc) {
    ((void (*)(u32, u32, u32, u32))GXSetScissor)(sc[0], sc[1], sc[2], sc[3]);
}
void projShadowEnd(s32 camNo, ShadowSubWork * sw)
{
    (void)camNo;
    ((void (*)(Mtx34, Mtx34))PSMTXCopy)(savedCamMtx, camGetCurPtr()->viewMtx);
    ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(savedViewport[0], savedViewport[1], savedViewport[2], savedViewport[3], savedViewport[4], savedViewport[5]);
    ((void (*)(u32, u32, u32, u32))GXSetScissor)(savedScissor[0], savedScissor[1], savedScissor[2], savedScissor[3]);

    if (sw->drawCount == 0)
    {
        return;
    }

    ShadowConfig * cfg = &lbl_80405fe0[sw->configId];
    u16 size = lbl_80406070[cfg->texSizeIdx];
    if (sw->flags & 2)
    {
        u32 bufSize;
        if (sw->flags & 4)
        {
            bufSize = ((u32 (*)(u16, u16, u32, u8, u8))GXGetTexBufferSize)((u16)(size >> 1), (u16)(size >> 1), 2, 0, 0);
        }
        else
        {
            bufSize = ((u32 (*)(u16, u16, u32, u8, u8))GXGetTexBufferSize)(size, size, 2, 0, 0);
        }
        sw->texBuf = smartAlloc(bufSize, 3);
    }

    ((void (*)(u16, u16, u16, u16))GXSetTexCopySrc)(0, 0, size, size);
    if (sw->flags & 4)
    {
        ((void (*)(u16, u16, u32, u8))GXSetTexCopyDst)((u16)(size >> 1), (u16)(size >> 1), 2, 1);
    }
    else
    {
        ((void (*)(u16, u16, u32, u8))GXSetTexCopyDst)(size, size, 2, 0);
    }
    GXSetZMode(1, 3, 1);
    ((void (*)(void *, u8))GXCopyTex)(sw->texBuf->data, 1);
    ((void (*)(void))GXPixModeSync)();

    if (sw->flags & 4)
    {
        GXInitTexObj(&sw->texObj, sw->texBuf->data, (u16)(size >> 1), (u16)(size >> 1), 2, 0, 0, 0);
    }
    else
    {
        GXInitTexObj(&sw->texObj, sw->texBuf->data, size, size, 2, 0, 0, 0);
    }
    ((void (*)(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32))GXInitTexObjLOD)(&sw->texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    func_800378c8(&lbl_80405fe0[sw->configId], &sw->viewMtx, NULL, &sw->projTexMtx);
    sw->flags |= 1;
}

void depthShadowEnd(s32 camNo, ShadowSubWork * sw)
{
    (void)camNo;
    ((void (*)(Mtx34, Mtx34))PSMTXCopy)(savedCamMtx, camGetCurPtr()->viewMtx);
    ((void (*)(u8))GXSetColorUpdate)(1);
    ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(savedViewport[0], savedViewport[1], savedViewport[2], savedViewport[3], savedViewport[4], savedViewport[5]);
    ((void (*)(u32, u32, u32, u32))GXSetScissor)(savedScissor[0], savedScissor[1], savedScissor[2], savedScissor[3]);

    if (sw->drawCount == 0)
    {
        return;
    }

    ShadowConfig * cfg = &lbl_80405fe0[sw->configId];
    u32 texFmt;
    u32 dstFmt;
    if (cfg->depthFmt <= 2)
    {
        dstFmt = 0x11;
        texFmt = 1;
    }
    else
    {
        dstFmt = 0x13;
        texFmt = 3;
    }

    u16 size;
    if (sw->flags & 2)
    {
        size = lbl_80406070[cfg->texSizeIdx];
        sw->texBuf = smartAlloc(
            ((u32 (*)(u16, u16, u32, u8, u8))GXGetTexBufferSize)(size, size, texFmt, 0, 0),
            3
        );
    }

    ((void (*)(u16, u16, u16, u16))GXSetTexCopySrc)(0, 0, size, size);
    ((void (*)(u16, u16, u32, u8))GXSetTexCopyDst)(size, size, dstFmt, 0);
    GXSetZMode(1, 3, 1);
    ((void (*)(void *, u8))GXCopyTex)(sw->texBuf->data, 1);
    ((void (*)(void))GXPixModeSync)();
    GXInitTexObj(&sw->texObj, sw->texBuf->data, size, size, texFmt, 0, 0, 0);
    ((void (*)(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32))GXInitTexObjLOD)(&sw->texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    func_800378c8(&lbl_80405fe0[sw->configId], &sw->viewMtx, &sw->depthMtx, &sw->projTexMtx);
    sw->flags |= 1;
}


void polygonInit(void)
{
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXColor matCol = charWp->color;
    GXSetChanMatColor(4, &matCol);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    ((void (*)(u32, u32, u32, u32, u8, u32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(u32, u32, u32, u32, u8, u32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(u32, u32, u32, u32, u32))GXSetTevColorIn)(0, 0xf, 0xf, 0xf, 0xa);
    ((void (*)(u32, u32, u32, u32, u32))GXSetTevAlphaIn)(0, 7, 1, 5, 7);
    GXColor fogCol = { 0, 0, 0, 0 };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    ((void (*)(u32, void *, u8))GXSetArray)(9, lbl_804060c0, 0xc);
    ((void (*)(void))GXClearVtxDesc)();
    ((void (*)(s32, s32))GXSetVtxDesc)(9, 2);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
}

void textureInit(void)
{
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXColor matCol = charWp->color;
    GXSetChanMatColor(4, &matCol);
    GXTexObj texObj;
    effGetTexObjN64(1, &texObj);
    ((void (*)(GXTexObj *, u32))GXLoadTexObj)(&texObj, 0);
    GXSetNumTexGens(1);
    ((void (*)(u32, u32, u32, u32, u8, u32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    ((void (*)(u32, u32, u32, u32, u8, u32))GXSetTevColorOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(u32, u32, u32, u32, u8, u32))GXSetTevAlphaOp)(0, 0, 0, 0, 1, 0);
    ((void (*)(u32, u32, u32, u32, u32))GXSetTevColorIn)(0, 0xf, 0xf, 0xf, 0xa);
    ((void (*)(u32, u32, u32, u32, u32))GXSetTevAlphaIn)(0, 7, 4, 5, 7);
    GXColor fogCol = { 0, 0, 0, 0 };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    ((void (*)(void))GXClearVtxDesc)();
    ((void (*)(s32, s32))GXSetVtxDesc)(9, 1);
    ((void (*)(s32, s32))GXSetVtxDesc)(0xd, 1);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
    ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 0xd, 1, 4, 0);
}

void shadowCharShadowDisp_Polygon(s32 camNo)
{
    ShadowEntry * entry = charWp->entries;
    f32 (*viewMtx)[4] = camGetCurPtr()->viewMtx;
    polygonInit();
    for (s32 i = 0; i < charWp->entryCount; i++, entry++)
    {
        if (entry->volDecay0 && entry->volDecay1 && entry->mode == 0 && (entry->flags & 2) && (s16)entry->size == camNo)
        {
            if (camNo == 1)
            {
                sysWaitDrawSync();
                ((void (*)(void))GXClearBoundingBox)();
            }
            Mtx34 mtx;
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(viewMtx, *(Mtx34 *)((u8 *)entry + 0x30), mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXBegin(0x98, 0, 6);
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 1;
            *(volatile u8 *)0xCC008000 = 2;
            *(volatile u8 *)0xCC008000 = 3;
            *(volatile u8 *)0xCC008000 = 4;
            *(volatile u8 *)0xCC008000 = 5;
            if (camNo == 1)
            {
                sysWaitDrawSync();
                u16 left, right, top, bottom;
                ((void (*)(u16 *, u16 *, u16 *, u16 *))GXReadBoundingBox)(&left, &right, &top, &bottom);
                offscreenAddBoundingBox(entry->unk_0x1c, left, right, top, bottom);
            }
        }
    }
}

void shadowCharShadowDisp_Texture(s32 camNo)
{
    ShadowEntry * entry = charWp->entries;
    f32 (*viewMtx)[4] = camGetCurPtr()->viewMtx;
    textureInit();
    f32 size = 2.5f;
    f32 halfScale = 0.5f;
    for (s32 i = 0; i < charWp->entryCount; i++, entry++)
    {
        if (entry->volDecay0 && entry->volDecay1 && entry->mode == 1 && (entry->flags & 2) && (s16)entry->size == camNo)
        {
            if (camNo == 1)
            {
                sysWaitDrawSync();
                ((void (*)(void))GXClearBoundingBox)();
            }
            Mtx34 mtx;
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(viewMtx, *(Mtx34 *)((u8 *)entry + 0x30), mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXBegin(0x80, 0, 4);
            f32 half = size * halfScale;
            f32 negHalf = -size * halfScale;
            *(volatile f32 *)0xCC008000 = negHalf;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = half;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = half;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = half;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = half;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = negHalf;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = negHalf;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = negHalf;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            if (camNo == 1)
            {
                sysWaitDrawSync();
                u16 left, right, top, bottom;
                ((void (*)(u16 *, u16 *, u16 *, u16 *))GXReadBoundingBox)(&left, &right, &top, &bottom);
                offscreenAddBoundingBox(entry->unk_0x1c, left, right, top, bottom);
            }
        }
    }
}


typedef struct {
    u8 pad[0x0c];
    Vec3 startPos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNormal;
    f32 dist;
    s32 pad_end;
} ShadowHitQuery;

void cylinder(ShadowEntry *entry);
void shadowCharShadowDisp_Collision(void);
#pragma dont_inline on
void cylinder(ShadowEntry *entry)
{
    u8 *base = (u8 *)lbl_80405fe0;
    if (entry->flags & 4)
    {
        ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5c0, 4);
        ((void (*)(void *, u32))GXCallDisplayList)(base + 0x140, 0x40);
        ((void (*)(void *, u32))GXCallDisplayList)(base + 0x180, 0x40);
        ((void (*)(void *, u32))GXCallDisplayList)(base + 0x1c0, 0x40);
    }
    else
    {
        f32 a = ((f32)charWp->color.a * entry->scale.x) / 255.0f;
        f32 inv = 1.0f - entry->scale.z;
        f32 b = a * entry->scale.y;
        u8 alpha;
        if (inv < 0.0f)
        {
            inv = 0.0f;
        }
        else if (inv > 1.0f)
        {
            inv = 1.0f;
        }
        if (a <= 0.0f)
        {
            return;
        }
        if (a >= 1.0f)
        {
            a = 1.0f;
        }
        if (b <= 0.0f)
        {
            b = 0.0f;
        }
        if (b >= 1.0f)
        {
            b = 1.0f;
        }
        alpha = (u8)(255.0f * b);
        ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5a0, 4);
        if (inv != 0.0f)
        {
            ((void (*)(void *, u32))GXCallDisplayList)(base + 0x200, 0x40);
        }
        if (inv != 1.0f && alpha != 0)
        {
            ((void (*)(void *, u32))GXCallDisplayList)(base + 0x240, 0x40);
        }
        ((void (*)(void *, u32))GXCallDisplayList)(base + 0x180, 0x40);
        ((void (*)(void *, u32))GXCallDisplayList)(base + 0x1c0, 0x40);
    }
}

#pragma dont_inline off

void shadowCharShadowDisp_Collision(void)
{
    ShadowEntry *entry = charWp->entries;
    s32 i;
    Mtx34 *mtx;
    ShadowHitQuery q;
    ShadowHitQuery *qp;
    camGetCurPtr();
    qp = &q;
    for (i = 0; i < charWp->entryCount; i++, entry++)
    {
        mtx = (Mtx34 *)((u8 *)entry + 0x30);
        if (!entry->volDecay0 || !entry->volDecay1)
        {
            continue;
        }
        if (entry->flags & 2)
        {
            continue;
        }
        if (entry->mode != 3 && (entry->flags & 1))
        {
            q.startPos = entry->pos;
            q.startPos.y += 1.0f;
            {
                Vec3 dir = { 0.0f, -1.0f, 0.0f };
                q.dir = dir;
            }
            q.dist = 150.0f;
            if (((void *(*)(void *, void *))hitCheckVecFilter)(qp, (void *)_filter) == NULL)
            {
                continue;
            }
            {
                f32 h = entry->height;
                (*mtx)[0][3] = q.hitPos.x + q.hitNormal.x;
                (*mtx)[1][3] = q.hitPos.y + q.hitNormal.y;
                (*mtx)[2][3] = q.hitPos.z + q.hitNormal.z;
                (*mtx)[1][0] = q.hitNormal.x * entry->volDecay0;
                (*mtx)[1][1] = q.hitNormal.y * h;
            }
            (*mtx)[1][2] = q.hitNormal.z * entry->volDecay1;
            (*mtx)[2][0] = 0.0f;
            (*mtx)[2][1] = q.hitNormal.z * entry->volDecay1;
            (*mtx)[2][2] = -q.hitNormal.y * entry->volDecay1;
            (*mtx)[0][0] = entry->volDecay0 * (-q.hitNormal.y * q.hitNormal.y - q.hitNormal.z * q.hitNormal.z);
            (*mtx)[0][1] = entry->volDecay0 * (q.hitNormal.x * q.hitNormal.y);
            (*mtx)[0][2] = entry->volDecay0 * (q.hitNormal.x * q.hitNormal.z);
        }
        else
        {
            ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(*mtx, entry->pos.x, 1.5f + entry->pos.y, entry->pos.z);
            (*mtx)[0][0] = entry->volDecay0;
            (*mtx)[2][2] = entry->volDecay1;
            (*mtx)[1][1] = entry->height;
        }
        entry->flags |= 2;
    }
}


void cylinderShadowDraw(s32 camNo);
void cylinderShadowDraw(s32 camNo)
{
    u8 *base = (u8 *)lbl_80405fe0;
    ShadowEntry *entry = charWp->entries;
    Mtx34 *viewMtx = (Mtx34 *)((u8 *)camGetCurPtr() + 0x54);
    s32 i;
    for (i = 0; i < charWp->entryCount; i++, entry++)
    {
        Mtx34 mtx;
        if (!entry->volDecay0 || !entry->volDecay1)
        {
            continue;
        }
        if (entry->mode != 2)
        {
            continue;
        }
        if (!(entry->flags & 2))
        {
            continue;
        }
        if ((s16)entry->size != camNo)
        {
            continue;
        }
        if (camNo == 1)
        {
            sysWaitDrawSync();
            ((void (*)(void))GXClearBoundingBox)();
        }
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(*viewMtx, *(Mtx34 *)((u8 *)entry + 0x30), mtx);
        GXLoadPosMtxImm(mtx, 0);
        ((void (*)(s32, GXColor))GXSetTevColor)(1, (GXColor){ 0, 0, 0, entry->unk_0x2c });
        ((void (*)(s32, s32, s32))GXSetZMode)(1, 3, 0);
        ((void (*)(s32))GXSetCullMode)(2);
        ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(1, 1, 1, 0);
        ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(2, 1, 1, 7);
        ((void (*)(s32))GXSetAlphaUpdate)(1);
        ((void (*)(s32))GXSetColorUpdate)(0);
        ((void (*)(s32, s32, s32, s32, s32, s32, s32))GXSetChanCtrl)(4, 0, 0, 1, 0, 2, 2);
        switch (entry->type)
        {
            case 1:
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5e0, 4);
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5c0, 4);
                ((void (*)(void *, u32))GXCallDisplayList)(base + 0x280, 0x40);
                break;
            case 0:
            default:
                cylinder(entry);
                break;
        }
        ((void (*)(s32, s32, s32))GXSetZMode)(1, 3, 0);
        ((void (*)(s32))GXSetCullMode)(1);
        ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(0, 4, 5, 0);
        ((void (*)(s32))GXSetAlphaUpdate)(1);
        ((void (*)(s32))GXSetColorUpdate)(0);
        {
            GXColor zero = { 0, 0, 0, 0 };
            ((void (*)(s32, GXColor))GXSetChanMatColor)(4, zero);
        }
        ((void (*)(s32, s32, s32, s32, s32, s32, s32))GXSetChanCtrl)(4, 0, 0, 0, 0, 2, 2);
        switch (entry->type)
        {
            case 1:
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5e0, 4);
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5c0, 4);
                ((void (*)(void *, u32))GXCallDisplayList)(base + 0x280, 0x40);
                break;
            case 0:
            default:
                cylinder(entry);
                break;
        }
        ((void (*)(s32))GXSetCullMode)(2);
        ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(1, 6, 7, 0);
        ((void (*)(s32))GXSetAlphaUpdate)(0);
        ((void (*)(s32))GXSetColorUpdate)(1);
        ((void (*)(s32, GXColor))GXSetChanMatColor)(4, charWp->color);
        switch (entry->type)
        {
            case 1:
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5e0, 4);
                ((void (*)(s32, void *, u8))GXSetArray)(11, base + 0x5c0, 4);
                ((void (*)(void *, u32))GXCallDisplayList)(base + 0x280, 0x40);
                break;
            case 0:
            default:
                cylinder(entry);
                break;
        }
        if (camNo == 1)
        {
            u16 left, right, top, bottom;
            sysWaitDrawSync();
            ((void (*)(u16 *, u16 *, u16 *, u16 *))GXReadBoundingBox)(&left, &right, &top, &bottom);
            offscreenAddBoundingBox(entry->unk_0x1c, left, right, top, bottom);
        }
    }
}




extern void *lbl_805adf28;
static inline void sh_pos3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}
static inline void sh_col4u8(u8 r, u8 g, u8 b, u8 a) {
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}

void shadowCharShadowDisp_Projection(void);
void shadowCharShadowDisp_Projection(void) {
    u8 *wp = (u8 *)lbl_805adf28;
    u8 *param = (u8 *)&lbl_80405fe0[*(s32 *)(wp + 8)];
    u8 alpha;
    camGetCurPtr();
    alpha = ((u8 *)lbl_805adf28)[0x103];
    polygonInit();
    ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(0, 4, 5, 0);
    ((void (*)(s32, GXColor))GXSetChanMatColor)(4, (GXColor){ alpha, alpha, alpha, 0xff });
    ((void (*)(s32, s32, s32))GXSetZMode)(0, 3, 0);
    if (*(s32 *)(wp + 4) != 0) {
        f32 ortho[4][4];
        f32 lookAt[3][4];
        f32 zero, w, h, mw, mh;
        ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXOrtho)(ortho, *(f32 *)(param + 0x2c), -*(f32 *)(param + 0x2c), *(f32 *)(param + 0x28), -*(f32 *)(param + 0x28), *(f32 *)(param + 0x30), *(f32 *)(param + 0x34));
        ((void (*)(const void *, s32))GXSetProjection)(ortho, 1);
        ((void (*)(s32, s32, s32, s32))GXSetBlendMode)(1, 4, 5, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32, s32))GXSetChanCtrl)(4, 0, 0, 1, 0, 2, 2);
        ((void (*)(void))GXClearVtxDesc)();
        ((void (*)(s32, s32))GXSetVtxDesc)(9, 1);
        ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
        ((void (*)(s32, s32))GXSetVtxDesc)(11, 1);
        ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 11, 1, 5, 0);
        {
            f32 eye[3] = { 0.0f, 1000.0f, 0.0f };
            f32 up[3] = { 0.0f, 0.0f, -1.0f };
            f32 target[3] = { 0.0f, 0.0f, 0.0f };
            ((void (*)(void *, const void *, const void *, const void *))C_MTXLookAt)(lookAt, eye, up, target);
        }
        ((void (*)(const void *, u32))GXLoadPosMtxImm)(lookAt, 0);
        w = -*(f32 *)(param + 0x28);
        h = *(f32 *)(param + 0x2c);
        mh = 0.2f * h;
        mw = 0.2f * w;
        zero = 0.0f;
        ((void (*)(u8, u8, u16))GXBegin)(0x80, 0, 16);

        sh_pos3f32(zero - w, zero, zero - h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero + w, zero, zero - h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero + w, zero, (zero - h) + mh);
        sh_col4u8(0, 0, 0, 0);
        sh_pos3f32(zero - w, zero, (zero - h) + mh);
        sh_col4u8(0, 0, 0, 0);

        sh_pos3f32(zero - w, zero, zero + h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero + w, zero, zero + h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero + w, zero, (zero + h) - mh);
        sh_col4u8(0, 0, 0, 0);
        sh_pos3f32(zero - w, zero, (zero + h) - mh);
        sh_col4u8(0, 0, 0, 0);

        sh_pos3f32(zero - w, zero, zero - h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero - w, zero, zero + h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32((zero - w) + mw, zero, zero + h);
        sh_col4u8(0, 0, 0, 0);
        sh_pos3f32((zero - w) + mw, zero, zero - h);
        sh_col4u8(0, 0, 0, 0);

        sh_pos3f32(zero + w, zero, zero - h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32(zero + w, zero, zero + h);
        sh_col4u8(0, 0, 0, 0xff);
        sh_pos3f32((zero + w) - mw, zero, zero + h);
        sh_col4u8(0, 0, 0, 0);
        sh_pos3f32((zero + w) - mw, zero, zero - h);
        sh_col4u8(0, 0, 0, 0);
    }
}


extern u8 lbl_804062a0[];
extern u8 lbl_80406580[];
extern void * lbl_805adf2c;
extern void * lbl_805adf30;

void shadowDisp(s32 camNo, void * param) {
    u8 * dispWork = (u8 *)dispGetCurWork();
    if (camNo == 5 || camNo == 1 || camNo == 7 || camNo == 9) {
        if (*(s32 *)((u8 *)camGetPtr(camNo) + 0x158) == 1) {
            return;
        }
        if (strncmp((*(SpmarioGlobals * volatile *)&gp)->mapName, lbl_8032486c + 3, 3) == 0 ||
            strncmp((*(SpmarioGlobals * volatile *)&gp)->mapName, lbl_8032486c + 7, 3) == 0) {
            return;
        }
        ((void (*)(s32, void *))shadowCharShadowDisp_Polygon)(camNo, param);
        camGetCurPtr();
        polygonInit();
        GXClearVtxDesc();
        ((void (*)(s32, s32))GXSetVtxDesc)(9, 2);
        ((void (*)(s32, s32))GXSetVtxDesc)(0xb, 2);
        ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 9, 1, 4, 0);
        ((void (*)(s32, s32, s32, s32, u8))GXSetVtxAttrFmt)(0, 0xb, 1, 5, 0);
        ((void (*)(s32, void *, u8))GXSetArray)(9, lbl_804062a0, 0xc);
        ((void (*)(s32, void *, u8))GXSetArray)(0xb, lbl_80406580, 4);
        ((void (*)(s32, void *))cylinderShadowDraw)(camNo, param);
        ((void (*)(s32, void *))shadowCharShadowDisp_Texture)(camNo, param);
        return;
    }
    if (camNo == 2) {
        switch (dispWork[1]) {
            case 2: {
                u8 * cfg;
                u8 * sw;
                u16 texSize;
                Vec3 camPos;
                ((void (*)(s32, void *))shadowCharShadowDisp_Collision)(camNo, param);
                cfg = (u8 *)&lbl_80405fe0[*(s32 *)((u8 *)lbl_805adf28 + 8)];
                if (*(s32 *)cfg == 1) {
                    u8 * cam = (u8 *)camGetPtr(5);
                    *(f32 *)(cfg + 4) = *(f32 *)(cam + 0x168);
                    *(f32 *)(cfg + 8) = 1000.0f + *(f32 *)(cam + 0x16c);
                    *(f32 *)(cfg + 0xc) = *(f32 *)(cam + 0x170);
                    *(f32 *)(cfg + 0x10) = 0.0f;
                    *(f32 *)(cfg + 0x14) = 0.0f;
                    *(f32 *)(cfg + 0x18) = -1.0f;
                    *(f32 *)(cfg + 0x1c) = *(f32 *)(cam + 0x168);
                    *(f32 *)(cfg + 0x20) = *(f32 *)(cam + 0x16c);
                    *(f32 *)(cfg + 0x24) = *(f32 *)(cam + 0x170);
                }
                sw = (u8 *)lbl_805adf28;
                GXInvalidateTexAll();
                texSize = lbl_80406070[lbl_80405fe0[*(s32 *)(sw + 8)].texSizeIdx];
                ((void (*)(void *))GXGetViewportv)(savedViewport);
                ((void (*)(u32 *, u32 *, u32 *, u32 *))GXGetScissor)(&savedScissor[0], &savedScissor[1], &savedScissor[2], &savedScissor[3]);
                ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(0.0f, 0.0f, (f32)texSize, (f32)texSize, 0.0f, 1.0f);
                ((void (*)(u32, u32, u32, u32))GXSetScissor)(1, 1, (u32)(texSize - 2), (u32)(texSize - 2));
                cfg = (u8 *)&lbl_80405fe0[*(s32 *)(sw + 8)];
                camPos.x = *(f32 *)(cfg + 4);
                camPos.y = *(f32 *)(cfg + 8);
                camPos.z = *(f32 *)(cfg + 0xc);
                ((void (*)(void *, void *, void *, void *))C_MTXLookAt)((f32 (*)[4])(sw + 0xc), &camPos, (Vec3 *)(cfg + 0x10), (Vec3 *)(cfg + 0x1c));
                if (*(s32 *)(cfg + 0x38) == 0) {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXFrustum)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                                 *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                } else {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXOrtho)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                               *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                }
                ((void (*)(void *, s32))GXSetProjection)((f32 (*)[4])(sw + 0x3c), (s32)lbl_80405fe0[*(s32 *)(sw + 8)].isOrtho);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])((u8 *)camGetCurPtr() + 0x54), savedCamMtx);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])(sw + 0xc), (f32 (*)[4])((u8 *)camGetCurPtr() + 0x54));
                ((void (*)(s32, void *))shadowCharShadowDisp_Projection)(camNo, param);
                projShadowEnd(camNo, (ShadowSubWork *)lbl_805adf28);
                break;
            }
            case 4: {
                u8 * sw = (u8 *)lbl_805adf2c;
                u8 * cfg;
                u16 texSize;
                Vec3 camPos;
                GXInvalidateTexAll();
                texSize = lbl_80406070[lbl_80405fe0[*(s32 *)(sw + 8)].texSizeIdx];
                ((void (*)(void *))GXGetViewportv)(savedViewport);
                ((void (*)(u32 *, u32 *, u32 *, u32 *))GXGetScissor)(&savedScissor[0], &savedScissor[1], &savedScissor[2], &savedScissor[3]);
                ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(0.0f, 0.0f, (f32)texSize, (f32)texSize, 0.0f, 1.0f);
                ((void (*)(u32, u32, u32, u32))GXSetScissor)(1, 1, (u32)(texSize - 2), (u32)(texSize - 2));
                cfg = (u8 *)&lbl_80405fe0[*(s32 *)(sw + 8)];
                camPos.x = *(f32 *)(cfg + 4);
                camPos.y = *(f32 *)(cfg + 8);
                camPos.z = *(f32 *)(cfg + 0xc);
                ((void (*)(void *, void *, void *, void *))C_MTXLookAt)((f32 (*)[4])(sw + 0xc), &camPos, (Vec3 *)(cfg + 0x10), (Vec3 *)(cfg + 0x1c));
                if (*(s32 *)(cfg + 0x38) == 0) {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXFrustum)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                                 *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                } else {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXOrtho)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                               *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                }
                ((void (*)(void *, s32))GXSetProjection)((f32 (*)[4])(sw + 0x3c), (s32)lbl_80405fe0[*(s32 *)(sw + 8)].isOrtho);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])((u8 *)camGetCurPtr() + 0x54), savedCamMtx);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])(sw + 0xc), (f32 (*)[4])((u8 *)camGetCurPtr() + 0x54));
                break;
            }
            case 10: {
                u8 * sw;
                u8 * cfg;
                u16 texSize;
                Vec3 camPos;
                projShadowEnd(camNo, (ShadowSubWork *)lbl_805adf2c);
                sw = (u8 *)lbl_805adf30;
                GXInvalidateTexAll();
                texSize = lbl_80406070[lbl_80405fe0[*(s32 *)(sw + 8)].texSizeIdx];
                ((void (*)(u8))GXSetColorUpdate)(0);
                ((void (*)(void *))GXGetViewportv)(savedViewport);
                ((void (*)(u32 *, u32 *, u32 *, u32 *))GXGetScissor)(&savedScissor[0], &savedScissor[1], &savedScissor[2], &savedScissor[3]);
                ((void (*)(f32, f32, f32, f32, f32, f32))GXSetViewport)(0.0f, 0.0f, (f32)texSize, (f32)texSize, 0.0f, 1.0f);
                ((void (*)(u32, u32, u32, u32))GXSetScissor)(1, 1, (u32)(texSize - 2), (u32)(texSize - 2));
                cfg = (u8 *)&lbl_80405fe0[*(s32 *)(sw + 8)];
                camPos.x = *(f32 *)(cfg + 4);
                camPos.y = *(f32 *)(cfg + 8);
                camPos.z = *(f32 *)(cfg + 0xc);
                ((void (*)(void *, void *, void *, void *))C_MTXLookAt)((f32 (*)[4])(sw + 0xc), &camPos, (Vec3 *)(cfg + 0x10), (Vec3 *)(cfg + 0x1c));
                if (*(s32 *)(cfg + 0x38) == 0) {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXFrustum)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                                 *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                } else {
                    ((void (*)(void *, f32, f32, f32, f32, f32, f32))C_MTXOrtho)((f32 (*)[4])(sw + 0x3c), *(f32 *)(cfg + 0x2c), -*(f32 *)(cfg + 0x2c),
                               *(f32 *)(cfg + 0x28), -*(f32 *)(cfg + 0x28), *(f32 *)(cfg + 0x30), *(f32 *)(cfg + 0x34));
                }
                ((void (*)(void *, s32))GXSetProjection)((f32 (*)[4])(sw + 0x3c), (s32)lbl_80405fe0[*(s32 *)(sw + 8)].isOrtho);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])((u8 *)camGetCurPtr() + 0x54), savedCamMtx);
                ((void (*)(void *, void *))PSMTXCopy)((f32 (*)[4])(sw + 0xc), (f32 (*)[4])((u8 *)camGetCurPtr() + 0x54));
                break;
            }
            case 14:
                depthShadowEnd(camNo, (ShadowSubWork *)lbl_805adf30);
                break;
        }
    }
}
}
