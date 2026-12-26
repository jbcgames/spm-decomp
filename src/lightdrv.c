#include <common.h>
#define PSVECDistance PSVECDistance_unused
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSVECDistance
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

f32 PSVECDistance(const Vec3 * a, const Vec3 * b);

#define MAX_LIGHTOBJ 32
#define MAX_LIGHTOBJ_NAME 32

typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ char name[32];
/* 0x22 */ u8 pad_0x22[2];
/* 0x24 */ Vec3 pos;
/* 0x30 */ Vec3 dir;
/* 0x3C */ Vec3 pos2;
/* 0x48 */ GXColor color;
/* 0x4C */ f32 spotAngle;
/* 0x50 */ f32 unk_0x50;
/* 0x54 */ f32 attn[3];
} LightObj;

typedef struct
{
/* 0x0 */ s32 num;
/* 0x4 */ LightObj * objects;
} LightWork;

typedef struct
{
/* 0x0 */ LightObj * obj;
/* 0x4 */ f32 dist;
} LightSortEntry;

static LightWork work;
static LightWork * wp = &work;

static LightObj paperLight;
static LightObj paperLightI;

void lightInit(void);
void lightReInit(void);
void lightMain(void);
s32 lightEntry(const char * name, s32 type, Vec3 * pos, Vec3 * dir, GXColor * color,
               s32 attnType, s32 flags, f32 spotAngle, f32 param9);
LightObj * lightNameToPtr(const char * name);
static s32 _sort(const void * a, const void * b);
s32 lightGetNearObj(Vec3 * pos, LightObj ** outObjs, s32 maxObjs, u32 mask);
LightObj * lightGetAmbient(void);
LightObj * lightGetCharaAmbient(void);
BOOL lightCheckCharaLight(void);
LightObj * lightGetPaper(void);

void lightInit(void)
{
    wp->num = MAX_LIGHTOBJ;
    wp->objects = (LightObj *)__memAlloc(0, (u32)(wp->num * (s32)sizeof(LightObj)));

    paperLight.flags = 0x1040;
    strcpy(paperLight.name, "PAPER");
    {
        Vec3 pos1 = { 0.0f, 0.0f, 0.0f };
        Vec3 dir1 = { 0.0f, 0.0f, 0.0f };
        paperLight.pos = pos1;
        paperLight.dir = dir1;
    }
    {
        GXColor color1 = { 0xFF, 0xFF, 0xFF, 0xFF };
        paperLight.color = color1;
    }
    paperLight.spotAngle = 0.0f;
    paperLight.unk_0x50 = 1.0f;

    paperLightI.flags = 0x1040;
    strcpy(paperLightI.name, "PAPERI");
    {
        Vec3 pos2 = { 0.0f, 0.0f, 1048576.0f };
        Vec3 dir2 = { 0.0f, 0.0f, 0.0f };
        paperLightI.pos = pos2;
        paperLightI.dir = dir2;
    }
    {
        GXColor color2 = { 0xFF, 0xFF, 0xFF, 0xFF };
        paperLightI.color = color2;
    }
    paperLightI.spotAngle = 0.0f;
    paperLightI.unk_0x50 = 1.0f;
}

void lightReInit(void)
{
    memset(wp->objects, 0, (u32)(wp->num * (s32)sizeof(LightObj)));
}

void lightMain(void)
{
    Vec3 vec = { 1.0f, 1.0f, 1.0f };
    Vec3 row0;
    Vec3 row1;
    Vec3 row2;
    Vec3 dir;
    Vec3 lightDir;
    CamEntry * cam;

    cam = camGetPtr(CAM_ID_3D);

    row1 = *(Vec3 *)&cam->viewMtx[1][0];
    row0 = *(Vec3 *)&cam->viewMtx[0][0];
    row2 = *(Vec3 *)&cam->viewMtx[2][0];

    dir.x = row1.x * vec.y + row0.x * vec.x + row2.x * vec.z;
    dir.y = row1.y * vec.y + row0.y * vec.x + row2.y * vec.z;
    dir.z = row1.z * vec.y + row0.z * vec.x + row2.z * vec.z;

    PSVECNormalize(&dir, &dir);

    paperLight.pos.x = 1048576.0f * dir.x;
    paperLight.pos.y = 1048576.0f * dir.y;
    paperLight.pos.z = 1048576.0f * dir.z;
    lightDir = paperLight.pos;
}

s32 lightEntry(const char * name, s32 type, Vec3 * pos, Vec3 * dir, GXColor * color,
               s32 attnType, s32 flags, f32 spotAngle, f32 param9)
{
    static const f32 distAttn[12] = {
        1.0f, 0.0f, 0.0f,
        0.0f, 0.1f, 0.0f,
        0.0f, 0.0f, 0.01f,
        0.0f, 0.0f, 0.01f,
    };

    char nameBuf[256];
    LightObj * obj;
    s32 i;
    s32 index;

    obj = wp->objects;
    for (i = 0; i < wp->num; i++, obj++)
    {
        if ((obj->flags & 1) && strcmp(obj->name, name) == 0)
        {
            break;
        }
    }

    if (i < MAX_LIGHTOBJ)
    {
        index = 0;
        while (1)
        {
            sprintf(nameBuf, "%s_%04d", name, index);
            name = nameBuf;
            obj = wp->objects;
            for (i = 0; i < wp->num; i++, obj++)
            {
                if ((obj->flags & 1) && strcmp(obj->name, name) == 0)
                {
                    break;
                }
            }
            if (i >= MAX_LIGHTOBJ)
            {
                break;
            }
            index++;
            SPM_ASSERT_(181, index < 100, "さすがにこれはないとはおもう");
        }
    }

    obj = wp->objects;
    for (i = 0; i < wp->num; i++, obj++)
    {
        if (!(obj->flags & 1))
        {
            break;
        }
    }
    SPM_ASSERT_(190, i < MAX_LIGHTOBJ, "これ以上登録できません\n");

    memset(obj, 0, sizeof(LightObj));
    SPM_ASSERT_(193, strlen(name) < MAX_LIGHTOBJ_NAME, "名前が長い\n");
    strcpy(obj->name, name);

    {
        u8 r, g, b, a;
        obj->pos = *pos;
        r = color->r;
        g = color->g;
        b = color->b;
        a = color->a;
        obj->dir = *dir;
        obj->pos2 = *pos;
        obj->color.r = r;
        obj->color.g = g;
        obj->color.b = b;
        obj->color.a = a;
    }
    obj->spotAngle = spotAngle;
    obj->unk_0x50 = param9;
    {
        s32 i0 = attnType * 3;
        s32 i1 = i0 + 1;
        s32 i2 = i0 + 2;
        obj->attn[0] = distAttn[i0];
        obj->attn[1] = distAttn[i1];
        obj->attn[2] = distAttn[i2];
    }
    obj->flags |= 1;

    switch (type)
    {
        case 0:
            obj->flags |= 0x8000;
            break;
        case 1:
            obj->flags |= 0x1000;
            break;
        case 2:
            obj->flags |= 0x2000;
            break;
        case 3:
            obj->flags |= 0x4000;
            break;
    }

    if (flags & 2)
    {
        obj->flags |= 0x80;
    }

    return i;
}

LightObj * lightNameToPtr(const char * name)
{
    LightObj * obj = wp->objects;
    s32 i;

    for (i = 0; i < wp->num; i++, obj++)
    {
        if ((obj->flags & 1) && strcmp(name, obj->name) == 0)
        {
            return obj;
        }
    }
    return NULL;
}

static s32 _sort(const void * a, const void * b)
{
    const LightSortEntry * ea = (const LightSortEntry *)a;
    const LightSortEntry * eb = (const LightSortEntry *)b;

    if (ea->dist > eb->dist)
    {
        return 1;
    }
    if (ea->dist < eb->dist)
    {
        return -1;
    }
    return 0;
}

s32 lightGetNearObj(Vec3 * pos, LightObj ** outObjs, s32 maxObjs, u32 mask)
{
    LightSortEntry entries[32];
    s32 i;
    LightSortEntry * e;
    s32 activeCount = 0;
    LightObj * obj;
    u32 count;
    s32 outCount;
    LightObj ** out;
    LightWork * lwp = wp;

    obj = lwp->objects;
    {
        LightObj * p = obj;
        for (i = 0; i < lwp->num; i++, p++)
        {
            if (p->flags & 1)
            {
                activeCount++;
            }
        }
    }

    if (activeCount > 8)
    {
        e = entries;
        count = 0;
        for (i = 0; i < wp->num; i++, obj++)
        {
            if (obj->flags & 1)
            {
                e->obj = obj;
                e->dist = PSVECDistance(pos, &obj->pos);
                e++;
                count++;
            }
        }
        qqsort((char *)entries, count, sizeof(LightSortEntry), (void *)_sort);
    }
    else
    {
        e = entries;
        count = 0;
        for (i = 0; i < lwp->num; i++, obj++)
        {
            if (obj->flags & 1)
            {
                e->obj = obj;
                e++;
                count++;
            }
        }
    }

    out = outObjs;
    outCount = 0;
    {
        LightSortEntry * e = entries;
        for (i = 0; (u32)i < count; i++, e++)
        {
            LightObj * cur = e->obj;
            u16 f = cur->flags;
            if (!(f & 0x8000))
            {
                if (mask == 0 || (mask & f))
                {
                    outCount++;
                    *out++ = cur;
                    if (outCount >= maxObjs)
                    {
                        break;
                    }
                }
            }
        }
    }

    for (i = outCount; i < maxObjs; i++)
    {
        outObjs[i] = NULL;
    }

    return outCount;
}

LightObj * lightGetAmbient(void)
{
    LightObj * obj = wp->objects;
    s32 num = wp->num;
    s32 i;

    for (i = 0; i < num; i++, obj++)
    {
        u16 f = obj->flags;
        if ((f & 1) && !(f & 0x80) && (f & 0x8000))
        {
            return obj;
        }
    }
    return NULL;
}

LightObj * lightGetCharaAmbient(void)
{
    LightObj * obj = wp->objects;
    s32 num = wp->num;
    s32 i;

    for (i = 0; i < num; i++, obj++)
    {
        u16 f = obj->flags;
        if ((f & 1) && (f & 0x80) && (f & 0x8000))
        {
            return obj;
        }
    }
    return NULL;
}

BOOL lightCheckCharaLight(void)
{
    s32 num = wp->num;
    LightObj * obj = wp->objects;
    s32 i;

    for (i = 0; i < num; i++, obj++)
    {
        if ((obj->flags & 1) && (obj->flags & 0x80))
        {
            return 1;
        }
    }
    return 0;
}

LightObj * lightGetPaper(void)
{
    if (camGetCurNo() == CAM_ID_3D)
    {
        return &paperLight;
    }
    return &paperLightI;
}

}
