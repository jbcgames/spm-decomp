#include <common.h>
#include <msl/math.h>
#include <msl/string.h>

#define PSMTXConcat PSMTXConcat_unused
#include <wii/mtx.h>
#undef PSMTXConcat

#define GXSetArray GXSetArray_unused
#define GXSetTexCoordGen2 GXSetTexCoordGen2_unused
#define GXTexModeSync GXTexModeSync_unused
#define GXGetTexObjWidth GXGetTexObjWidth_unused
#define GXGetTexObjHeight GXGetTexObjHeight_unused
#define GXGetTexObjFmt GXGetTexObjFmt_unused
#define GXLoadTexObjPreLoaded GXLoadTexObjPreLoaded_unused
#define GXInitTexPreLoadRegion GXInitTexPreLoadRegion_unused
#define GXInvalidateTexAll GXInvalidateTexAll_unused
#define GXPreLoadEntireTexture GXPreLoadEntireTexture_unused
#define GXSetTevColorIn GXSetTevColorIn_unused
#define GXSetTevAlphaIn GXSetTevAlphaIn_unused
#define GXSetTevColorOp GXSetTevColorOp_unused
#define GXSetTevAlphaOp GXSetTevAlphaOp_unused
#define GXBeginDisplayList GXBeginDisplayList_unused
#define GXEndDisplayList GXEndDisplayList_unused
#define GXCallDisplayList GXCallDisplayList_unused
#define GXGetTexBufferSize GXGetTexBufferSize_unused
#define GXSetFog GXSetFog_unused
#include <wii/gx.h>
#undef GXSetArray
#undef GXSetTexCoordGen2
#undef GXTexModeSync
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXGetTexObjFmt
#undef GXLoadTexObjPreLoaded
#undef GXInitTexPreLoadRegion
#undef GXInvalidateTexAll
#undef GXPreLoadEntireTexture
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXBeginDisplayList
#undef GXEndDisplayList
#undef GXCallDisplayList
#undef GXGetTexBufferSize
#undef GXSetFog

#define DCInvalidateRange DCInvalidateRange_unused
#include <wii/os.h>
#undef DCInvalidateRange

#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>

#define extInit extInit_unused
#define extEntry extEntry_unused
#define extMakeTexture extMakeTexture_unused
#define extReset extReset_unused
#define compare compare_unused
#define extGetPosePtr extGetPosePtr_unused
#define func_80065848 func_80065848_unused
#define extDraw extDraw_unused
#define extLoadRenderMode extLoadRenderMode_unused
#define extLoadVertex extLoadVertex_unused
#define extLoadTexture extLoadTexture_unused
#define extLoadTextureExit extLoadTextureExit_unused
#define extLoadTev extLoadTev_unused
#include <spm/extdrv.h>
#undef extInit
#undef extEntry
#undef extMakeTexture
#undef extReset
#undef compare
#undef extGetPosePtr
#undef func_80065848
#undef extDraw
#undef extLoadRenderMode
#undef extLoadVertex
#undef extLoadTexture
#undef extLoadTextureExit
#undef extLoadTev

#define EXT_DL_SIZE 0x80

typedef struct
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 camAngle;
    /* 0x08 */ u32 unk_0x08;
    /* 0x0C */ Mtx34 * mtx;
    /* 0x10 */ s32 texId;
    /* 0x14 */ f32 curAngle;
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ f32 targetAngle;
} ExtPose;

typedef struct
{
    /* 0x00 */ SmartAllocation * sp;
    /* 0x04 */ GXTexObj texObj;
    /* 0x24 */ u8 region[0x10];
} ExtTex;

typedef struct
{
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 dist;
} ExtSort;

typedef struct
{
    /* 0x00 */ const char * name1;
    /* 0x04 */ const char * name2;
    /* 0x08 */ f32 scale;
} ExtEntryParam;

typedef struct
{
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 num2;
    /* 0x08 */ ExtPose * poses;
    /* 0x0C */ ExtTex * textures;
    /* 0x10 */ Mtx34 * matrices;
    /* 0x14 */ f32 * verts;
    /* 0x18 */ const Vec3 * normals;
    /* 0x1C */ const GXColor * colors;
    /* 0x20 */ const Vec2 * texCoords;
    /* 0x24 */ ExtSort * sortBuf;
    /* 0x28 */ u8 * dlBuf;
    /* 0x2C */ u32 * dlSize;
    /* 0x30 */ void (*cb2)(void);
    /* 0x34 */ void (*cb3)(void);
    /* 0x38 */ s32 curTexId;
    /* 0x3C */ Mtx34 mtx;
    /* 0x6C */ u32 texMemPos;
} ExtWork;

extern "C" {
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void DCInvalidateRange(void * addr, u32 nBytes);

void GXSetArray(u32 attr, const void * data, u8 stride);
void GXSetTexCoordGen2(u32 dst_coord, u32 func, u32 src_param, u32 mtx, u8 normalize, u32 postmtx);
void GXTexModeSync(void);
u16 GXGetTexObjWidth(const GXTexObj * obj);
u16 GXGetTexObjHeight(const GXTexObj * obj);
u32 GXGetTexObjFmt(const GXTexObj * obj);
void GXLoadTexObjPreLoaded(const GXTexObj * obj, const void * region, u32 id);
void GXInitTexPreLoadRegion(void * region, u32 tmem_even, u32 size_even, u32 tmem_odd, u32 size_odd);
void GXInvalidateTexAll(void);
void GXPreLoadEntireTexture(const GXTexObj * obj, const void * region);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXBeginDisplayList(void * list, u32 size);
u32 GXEndDisplayList(void);
void GXCallDisplayList(const void * list, u32 nbytes);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void GXSetFog(u8 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);

void animPoseDisp_MakeExtTexture(const char * name1, const char * name2, f32 scale, f32 param4, GXTexObj * texObj, SmartAllocation ** outSp, s32 * x0, s32 * y0, s32 * x1, s32 * y1);
double atan2(double y, double x);

extern f32 lbl_80408540[];

void extInit(void);
void extEntry(s32 count, const ExtEntryParam * param2, void (*cb1)(void), void (*cb2)(void), void (*cb3)(void));
void extMakeTexture(s32 camId, void * param);
void extReset(void);
static int compare(const void * a, const void * b);
ExtPose * extGetPosePtr(void);
s32 func_80065848(void);
void extDraw(void);
void extLoadRenderMode(void);
void extLoadVertex(void);
void extLoadTexture(void);
void extLoadTextureExit(void);
void extLoadTev(void);
}

static const Vec3 extNormals[2] = {
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -1.0f },
};

static const Vec2 extTexCoords[4] = {
    { 0.0f, 0.0f },
    { 1.0f, 0.0f },
    { 1.0f, 1.0f },
    { 0.0f, 1.0f },
};

static GXColor extColors[1] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
};

static ExtWork work;
static ExtWork * wp = &work;
static u32 anim_ext_tex_size;

void extInit(void)
{
    wp->num = 0;
    wp->poses = NULL;
}

void extEntry(s32 count, const ExtEntryParam * param2, void (*cb1)(void), void (*cb2)(void), void (*cb3)(void))
{
    const ExtEntryParam * p;
    s32 n;
    s32 i;

    if (wp->poses != NULL)
    {
        if ((const char *)"だめっす。すでにえんとりしてるみたいです。\n" != NULL)
            __assert("extdrv.c", 203, "!\"だめっす。すでにえんとりしてるみたいです。\\n\"");
    }

    p = param2;
    n = 0;
    while (p->name1 != NULL)
    {
        p++;
        n++;
    }

    wp->poses = (ExtPose *)__memAlloc(3, (u32)(count * (s32)sizeof(ExtPose)));
    wp->num = count;
    wp->cb2 = cb2;
    wp->cb3 = cb3;
    wp->textures = (ExtTex *)__memAlloc(3, (u32)(n * (s32)sizeof(ExtTex)));
    wp->num2 = n;
    wp->matrices = (Mtx34 *)__memAlloc(3, (u32)(count * (s32)sizeof(Mtx34)));
    wp->verts = (f32 *)__memAlloc(3, (u32)(n * 12) * sizeof(f32));
    wp->normals = extNormals;
    wp->colors = extColors;
    wp->texCoords = extTexCoords;
    wp->sortBuf = (ExtSort *)__memAlloc(3, (u32)(count * (s32)sizeof(ExtSort)));
    wp->dlBuf = (u8 *)__memAlloc(3, (u32)(n * EXT_DL_SIZE));
    DCInvalidateRange(wp->dlBuf, (u32)(n * EXT_DL_SIZE));
    wp->dlSize = (u32 *)__memAlloc(3, (u32)(n * (s32)sizeof(u32)));
    memset(wp->poses, 0, (u32)(wp->num * (s32)sizeof(ExtPose)));

    for (i = 0; i < count; i++)
    {
        wp->sortBuf[i].index = i;
        wp->poses[i].mtx = &wp->matrices[i];
    }

    PSMTXIdentity(wp->mtx);
    dispEntry(0, 7, 0.0f, extMakeTexture, (void *)param2);
    if (cb1 != NULL)
    {
        cb1();
    }
}

void extMakeTexture(s32 camId, void * param)
{
    const ExtEntryParam * p = (const ExtEntryParam *)param;
    ExtTex * tex = wp->textures;
    s32 i;
    s32 x0, y0, x1, y1;
    f32 param4 = 4.0f;
    f32 scale = 2.0f / param4;

    (void)camId;
    anim_ext_tex_size = 0;
    for (i = 0; i < wp->num2; i++, p++, tex++)
    {
        s32 j;
        s32 v;
        animPoseDisp_MakeExtTexture(p->name1, p->name2, p->scale, param4, &tex->texObj, &tex->sp, &x0, &y0, &x1, &y1);

        j = i * 12;
        wp->verts[j++] = (f32)x0 * scale;
        wp->verts[j++] = (f32)(-y0) * scale;
        wp->verts[j++] = 0.0f;

        wp->verts[j++] = (f32)x1 * scale;
        wp->verts[j++] = (f32)(-y0) * scale;
        wp->verts[j++] = 0.0f;

        wp->verts[j++] = (f32)x1 * scale;
        wp->verts[j++] = (f32)(-y1) * scale;
        wp->verts[j++] = 0.0f;

        wp->verts[j++] = (f32)x0 * scale;
        wp->verts[j++] = (f32)(-y1) * scale;
        wp->verts[j++] = 0.0f;

        GXBeginDisplayList(&wp->dlBuf[i * EXT_DL_SIZE], EXT_DL_SIZE);
        GXBegin(0x80, 0, 4);
        v = i * 4;
        *(volatile u16 *)0xCC008000 = (u16)v++;
        *(volatile u16 *)0xCC008000 = 0;
        *(volatile u16 *)0xCC008000 = (u16)v++;
        *(volatile u16 *)0xCC008000 = 1;
        *(volatile u16 *)0xCC008000 = (u16)v++;
        *(volatile u16 *)0xCC008000 = 2;
        *(volatile u16 *)0xCC008000 = (u16)v;
        *(volatile u16 *)0xCC008000 = 3;
        wp->dlSize[i] = GXEndDisplayList();
        if (!(wp->dlSize[i] < EXT_DL_SIZE)) __assert2("extdrv.c", 360, "wp->dl_size[i] < EXT_DL_SIZE", "ＤＬバッファオーバーフロー");
    }

    if (!((s32)anim_ext_tex_size < 1024 * 1024)) __assert2("extdrv.c", 364, "anim_ext_tex_size < 1024*1024", "EXT Texture を imgAlloc() で取り過ぎ [ %d ]", anim_ext_tex_size);
}

void extReset(void)
{
    if (wp->poses != NULL)
    {
        __memFree(3, wp->poses);
    }
    if (wp->textures != NULL)
    {
        __memFree(3, wp->textures);
    }
    if (wp->matrices != NULL)
    {
        __memFree(3, wp->matrices);
    }
    if (wp->verts != NULL)
    {
        __memFree(3, wp->verts);
    }
    if (wp->sortBuf != NULL)
    {
        __memFree(3, wp->sortBuf);
    }
    if (wp->dlBuf != NULL)
    {
        __memFree(3, wp->dlBuf);
    }
    if (wp->dlSize != NULL)
    {
        __memFree(3, wp->dlSize);
    }
    memset(wp, 0, sizeof(ExtWork));
}

void extMain(void)
{
    s32 i;
    ExtPose * pose;
    ExtSort * sort;
    f32 camAngle;

    if (spmarioGetSystemLevel() == 0 && wp->cb2 != NULL)
    {
        wp->cb2();
    }
    if (wp->cb3 != NULL)
    {
        wp->cb3();
    }

    pose = wp->poses;
    sort = wp->sortBuf;

    {
        CamEntry * cam = camGetPtr(CAM_ID_3D);
        camAngle = 57.29579f * (f32)atan2(-(cam->target.x - cam->pos.x), -(cam->target.z - cam->pos.z));
        while (camAngle >= 360.0f)
        {
            camAngle -= 360.0f;
        }
        if (camAngle < 0.0f)
        {
            camAngle += 360.0f;
        }
    }

    camGetPtr(CAM_ID_3D);
    camGetPtr(CAM_ID_3D);

    for (i = wp->num - 1; i >= 0; i--, pose++, sort++)
    {
        u32 flags = pose->flags;
        sort->index = i;
        if (flags & 1)
        {
            sort->dist = (f32)pose->texId;
        }
        if (flags & 2)
        {
            f32 diff = 90.0f + (camAngle - pose->camAngle);
            while (diff < -360.0f)
            {
                diff += 360.0f;
            }
            while (diff >= 360.0f)
            {
                diff -= 360.0f;
            }

            if ((diff > 90.0f && diff <= 270.0f) || (diff < -90.0f && diff >= -270.0f))
            {
                f32 a = 180.0f + camAngle;
                while (diff < -360.0f)
                {
                    diff += 360.0f;
                }
                while (diff >= 360.0f)
                {
                    diff -= 360.0f;
                }
                pose->targetAngle = a;
            }
            else
            {
                CamEntry * cam = camGetPtr(CAM_ID_3D);
                f32 a = 57.29579f * (f32)atan2(-(cam->target.x - cam->pos.x), -(cam->target.z - cam->pos.z));
                while (a >= 360.0f)
                {
                    a -= 360.0f;
                }
                if (a < 0.0f)
                {
                    a += 360.0f;
                }
                pose->targetAngle = a;
            }

            while (pose->targetAngle - pose->curAngle > 180.0f)
            {
                pose->curAngle += 360.0f;
            }
            while (pose->targetAngle - pose->curAngle < -180.0f)
            {
                pose->curAngle -= 360.0f;
            }

            {
                f32 angle = pose->curAngle + 0.1f * (pose->targetAngle - pose->curAngle);
                f32 s, c;
                pose->curAngle = angle;
                while (angle < 0.0f)
                {
                    angle += 360.0f;
                }
                while (angle >= 360.0f)
                {
                    angle -= 360.0f;
                }
                s = lbl_80408540[(s32)angle];
                c = lbl_80408540[(s32)angle + 90];
                (*pose->mtx)[0][0] = c;
                (*pose->mtx)[2][2] = c;
                (*pose->mtx)[0][2] = s;
                (*pose->mtx)[2][0] = -s;
            }
        }
    }

    if (wp->num != 0)
    {
        qqsort((char *)wp->sortBuf, (u32)wp->num, sizeof(ExtSort), (void *)compare);
    }
    wp->curTexId = -1;
    wp->texMemPos = 0;
}

static int compare(const void * a, const void * b)
{
    const ExtSort * lhs = (const ExtSort *)a;
    const ExtSort * rhs = (const ExtSort *)b;
    if (lhs->dist > rhs->dist)
    {
        return 1;
    }
    if (lhs->dist < rhs->dist)
    {
        return -1;
    }
    return 0;
}

ExtPose * extGetPosePtr(void)
{
    return wp->poses;
}

s32 func_80065848(void)
{
    return wp->num;
}

void extDraw(void)
{
    ExtSort * sort = wp->sortBuf;
    s32 i;
    Mtx34 mtx;

    for (i = wp->num - 1; i >= 0; i--, sort++)
    {
        ExtPose * pose = &wp->poses[sort->index];
        if (pose->flags & 1)
        {
            s32 texId = pose->texId;
            if (texId != wp->curTexId)
            {
                ExtTex * tex = &wp->textures[texId];
                GXLoadTexObjPreLoaded(smartTexObj(&tex->texObj, tex->sp), tex->region, 0);
                wp->curTexId = texId;
            }
            PSMTXConcat(camGetCurPtr()->viewMtx, *pose->mtx, mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXSetCurrentMtx(0);
            GXCallDisplayList(&wp->dlBuf[texId * EXT_DL_SIZE], wp->dlSize[texId]);
        }
    }
}

void extLoadRenderMode(void)
{
    GXSetBlendMode(0, 1, 0, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    GXSetZMode(1, 3, 1);
}

void extLoadVertex(void)
{
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetArray(9, wp->verts, 12);
    GXSetVtxDesc(13, 3);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetArray(13, wp->texCoords, 8);
    GXSetCullMode(0);
}

void extLoadTexture(void)
{
    ExtTex * tex = wp->textures;
    s32 i;
    u32 bank_adr = 0;

    GXInvalidateTexAll();
    for (i = 0; i < wp->num2; i++, tex++)
    {
        u32 size = GXGetTexBufferSize(GXGetTexObjWidth(&tex->texObj), GXGetTexObjHeight(&tex->texObj), GXGetTexObjFmt(&tex->texObj), 0, 0);
        if (!(bank_adr + size < 2 * 512 * 1024)) __assert2("extdrv.c", 839, "bank_adr+size < 2*512*1024", "プレロードテクスチャメモリ領域がいっぱいです。\n");
        if (bank_adr < 0x80000 && bank_adr + size >= 0x80000)
        {
            bank_adr = 0x80000;
        }
        GXInitTexPreLoadRegion(tex->region, bank_adr, size, 0, 0);
        GXPreLoadEntireTexture(smartTexObj(&tex->texObj, tex->sp), tex->region);
        bank_adr += size;
    }
    wp->texMemPos = bank_adr;
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
}

void extLoadTextureExit(void)
{
    GXTexModeSync();
}

void extLoadTev(void)
{
    GXColor col = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, col);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}
