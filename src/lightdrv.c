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
static LightWork * lbl_805adfe8 = &work;

static LightObj lbl_8050bb60;
static LightObj lbl_8050bbc0;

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
    lbl_805adfe8->num = MAX_LIGHTOBJ;
    lbl_805adfe8->objects = (LightObj *)__memAlloc(0, (u32)(lbl_805adfe8->num * (s32)sizeof(LightObj)));

    lbl_8050bb60.flags = 0x1040;
    strcpy(lbl_8050bb60.name, "PAPER");
    lbl_8050bb60.pos = (Vec3){ 0.0f, 0.0f, 0.0f };
    lbl_8050bb60.dir = (Vec3){ 0.0f, 0.0f, 0.0f };
    lbl_8050bb60.color = (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF };
    lbl_8050bb60.spotAngle = 0.0f;
    lbl_8050bb60.unk_0x50 = 1.0f;

    lbl_8050bbc0.flags = 0x1040;
    strcpy(lbl_8050bbc0.name, "PAPERI");
    lbl_8050bbc0.pos = (Vec3){ 0.0f, 0.0f, 1048576.0f };
    lbl_8050bbc0.dir = (Vec3){ 0.0f, 0.0f, 0.0f };
    lbl_8050bbc0.color = (GXColor){ 0xFF, 0xFF, 0xFF, 0xFF };
    lbl_8050bbc0.spotAngle = 0.0f;
    lbl_8050bbc0.unk_0x50 = 1.0f;
}

void lightReInit(void)
{
    memset(lbl_805adfe8->objects, 0, (u32)(lbl_805adfe8->num * (s32)sizeof(LightObj)));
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

    lbl_8050bb60.pos.x = 1048576.0f * dir.x;
    lbl_8050bb60.pos.y = 1048576.0f * dir.y;
    lbl_8050bb60.pos.z = 1048576.0f * dir.z;
    lightDir = lbl_8050bb60.pos;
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

    obj = lbl_805adfe8->objects;
    for (i = 0; i < lbl_805adfe8->num; i++, obj++)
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
            obj = lbl_805adfe8->objects;
            for (i = 0; i < lbl_805adfe8->num; i++, obj++)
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

    obj = lbl_805adfe8->objects;
    for (i = 0; i < lbl_805adfe8->num; i++, obj++)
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
    LightObj * obj = lbl_805adfe8->objects;
    s32 i;

    for (i = 0; i < lbl_805adfe8->num; i++, obj++)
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
    LightSortEntry * e;
    s32 i;
    s32 activeCount = 0;
    LightObj * obj;
    u32 count;
    s32 outCount;
    LightObj ** out;
    LightWork * lwp = lbl_805adfe8;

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
        s32 j;
        e = entries;
        count = 0;
        for (j = 0; j < lbl_805adfe8->num; j++, obj++)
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
        count = 0;
        for (i = 0; i < lwp->num; i++, obj++)
        {
            if (obj->flags & 1)
            {
                entries[count].obj = obj;
                count++;
            }
        }
    }

    e = entries;
    out = outObjs;
    outCount = 0;
    {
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
    LightObj * obj = lbl_805adfe8->objects;
    s32 num = lbl_805adfe8->num;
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
    LightObj * obj = lbl_805adfe8->objects;
    s32 num = lbl_805adfe8->num;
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
    s32 num = lbl_805adfe8->num;
    LightObj * obj = lbl_805adfe8->objects;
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
        return &lbl_8050bb60;
    }
    return &lbl_8050bbc0;
}

}
