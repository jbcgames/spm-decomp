#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/filemgr.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/tpl.h>

extern "C" {

#define MAX_ICONOBJ_NAME 16

typedef struct
{
/* 0x0 */ u16 texId;
/* 0x2 */ u16 frames;
} WiconEntryStage;
SIZE_ASSERT(WiconEntryStage, 0x4)

typedef struct
{
/* 0x0 */ u16 flags;
/* 0x2 */ u16 width;
/* 0x4 */ u16 height;
/* 0x6 */ u16 stageCount;
/* 0x8 */ WiconEntryStage stages[1];
} WiconBinEntry;

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ Vec3 rotation;
/* 0x20 */ GXColor colour;
/* 0x24 */ char name[MAX_ICONOBJ_NAME];
/* 0x34 */ s16 iconId;
/* 0x36 */ u8 unknown_0x36[0x38 - 0x36];
/* 0x38 */ s32 offscreenId;
/* 0x3C */ u8 unknown_0x3c[0x3f - 0x3c];
/* 0x3F */ u8 alpha;
/* 0x40 */ u16 texWidth;
/* 0x42 */ u16 texHeight;
/* 0x44 */ u16 stageCount;
/* 0x46 */ u16 curStageId;
/* 0x48 */ WiconEntryStage curStage;
} IconEntry;
SIZE_ASSERT(IconEntry, 0x4c)

typedef struct
{
/* 0x00 */ s32 num;
/* 0x04 */ IconEntry * entries;
/* 0x08 */ FileEntry * wiconTpl;
/* 0x0C */ FileEntry * wiconBin;
} IconWork;
SIZE_ASSERT(IconWork, 0x10)

extern u8 lbl_805ae840[];

static IconWork work;
static IconWork * wp = &work;

void iconInit(void);
void iconReInit(void);

void iconEntry(const char * name, s32 iconId);
void iconEntry2D(const char * name, s32 iconId);
void iconDelete(const char * name);
void iconDisp(s32 camId, IconEntry * entry);
void func_80072da0(s32 camId, IconEntry * entry);
void iconDispGxAlpha(f32 scale, const Vec3 * position, u32 flags, u16 iconId, u8 alpha);
void iconDispGx(f32 scale, const Vec3 * position, u32 flags, u16 iconId);
void iconDispGxCol(Mtx34 mtx, u32 flags, u16 iconId, const GXColor * color);
void iconDispGx2(Mtx34 mtx, u32 flags, u16 iconId);
void iconGetTexObj(GXTexObj * dest, s32 iconId);
void iconGetTexObj2(GXTexObj * dest, s32 iconId, u32 wrapS, u32 wrapT);
void iconGetWidthHight(u16 * width, u16 * height, s32 iconId);
void iconGX(Mtx34 mtx, IconEntry * entry);
IconEntry * iconNameToPtr(const char * name);
void iconSetPos(const char * name, f32 x, f32 y, f32 z);
void iconFlagOn(const char * name, u32 flag);
void iconFlagOff(const char * name, u32 flag);
void iconSetScale(const char * name, f32 scale);
void iconSetAlpha(const char * name, u8 alpha);
void func_80074f80(const char * name);
void func_80074fe8(const char * name);

static WiconBinEntry * getBinEntry(s32 iconId)
{
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
    {
        return NULL;
    }
    s32 maxId = (wp->wiconBin != NULL) ? (s32)*(u16 *)wp->wiconBin->sp->data : 0;
    if (iconId >= maxId)
    {
        iconId = 0;
    }
    u8 * base = (u8 *)wp->wiconBin->sp->data;
    u16 off = *(u16 *)(base + ((u16)iconId) * 2 + 2);
    return (WiconBinEntry *)(base + off);
}

#line 1 "icondrv.c"

void iconInit(void)
{
    memset(wp, 0, sizeof(IconWork));
    wp->num = 0x100;
    wp->entries = (IconEntry *)__memAlloc(0, (u32)(wp->num * (s32)sizeof(IconEntry)));
}

void iconReInit(void)
{
    memset(wp->entries, 0, (u32)(wp->num * (s32)sizeof(IconEntry)));
}

extern const u16 lbl_80408e60[];
extern const u16 lbl_80408e74[];
extern void shadowEntry(f32, f32, f32, f32);
extern u8 *marioGetPtr(void);
extern void func_8007ecc4(u8 *, u8 *, u8 *, f32, f32);

static inline WiconBinEntry * _iconGetBinEntry(u16 iconId);
void iconMain(void);
void iconMain(void) {
    s32 i;
    IconEntry *entry;
    if (wp->wiconTpl == NULL) {
        if (fileAsyncf(4, 0, "%s/wicon.tpl", getSpmarioDVDRoot()) != 0) {
            wp->wiconTpl = fileAllocf(4, "%s/wicon.tpl", getSpmarioDVDRoot());
        }
    }
    if (wp->wiconBin == NULL) {
        if (fileAsyncf(0, 0, "%s/wicon.bin", getSpmarioDVDRoot()) != 0) {
            wp->wiconBin = fileAllocf(0, "%s/wicon.bin", getSpmarioDVDRoot());
        }
    }
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL) {
        return;
    }
    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++) {
        if (!(entry->flags & 1U)) {
            continue;
        }
        if (entry->flags & 0x2000U) {
            WiconBinEntry *bin;
            entry->flags &= ~0x2000U;
            bin = _iconGetBinEntry((u16)entry->iconId);
            entry->texWidth = bin->width;
            entry->texHeight = bin->height;
            entry->stageCount = bin->stageCount;
            entry->curStageId = 0;
            entry->curStage.texId = bin->stages[0].texId;
            entry->curStage.frames = bin->stages[0].frames;
            if (bin->flags & 1U) {
                entry->flags |= 0x1000U;
            }
        }
        if (entry->flags & 0x1000U) {
            if (entry->curStage.frames != 0) {
                entry->curStage.frames--;
            }
            if (entry->curStage.frames == 0) {
                WiconBinEntry *bin;
                entry->curStageId++;
                if (entry->curStageId >= entry->stageCount) {
                    entry->curStageId = 0;
                }
                bin = _iconGetBinEntry((u16)entry->iconId);
                entry->curStage.texId = bin->stages[entry->curStageId].texId;
                entry->curStage.frames = bin->stages[entry->curStageId].frames;
            }
        }
        if (entry->flags & 2U) {
            continue;
        }
        if (entry->flags & 0x10U) {
            ((void (*)(s32, s32, void *, void *, f32))dispEntry)(11, 7, (void *)iconDisp, entry, 200.0f);
        } else if (entry->flags & 0x100U) {
            shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
            ((void (*)(s32, s32, void *, void *, f32))dispEntry)(7, 7, (void *)iconDisp, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
        } else if (entry->flags & 0x200U) {
            shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
            ((void (*)(s32, s32, void *, void *, f32))dispEntry)(9, 7, (void *)iconDisp, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
        } else {
            CamEntry *cam = camGetPtr(5);
            Vec3 v;
            ((void (*)(const void *, const void *, void *))PSMTXMultVec)(cam->viewMtx, &entry->position, &v);
            ((void (*)(const void *, const void *, void *))PSMTX44MultVec)((u8 *)cam + 0x94, &v, &v);
            if (__fabsf(v.x) > 1.5f || __fabsf(v.y) > 1.5f || v.z >= 0.0f || v.z < -1.0f) {
                continue;
            }
            func_8007ecc4(&entry->unknown_0x3c[0], &entry->unknown_0x3c[1], &entry->unknown_0x3c[2],
                          entry->position.x, *(f32 *)(marioGetPtr() + 0x5c));
            if (!(entry->position.x > *(f32 *)(marioGetPtr() + 0x5c))) {
                entry->unknown_0x3c[0] = 0xff;
                entry->unknown_0x3c[1] = 0;
                entry->unknown_0x3c[2] = 0;
            }
            entry->colour.a = (u8)(((s32)entry->unknown_0x3c[0] * (s32)entry->alpha) / 255);
            if (entry->colour.a != 0xff) {
                ((void (*)(s32, s32, void *, void *, f32))dispEntry)(5, 10, (void *)iconDisp, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
            } else {
                ((void (*)(s32, s32, void *, void *, f32))dispEntry)(5, 7, (void *)iconDisp, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
            }
            if (entry->offscreenId != -1) {
                if (entry->colour.a != 0xff) {
                    ((void (*)(s32, s32, void *, void *, f32))dispEntry)(1, 10, (void *)func_80072da0, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
                } else {
                    ((void (*)(s32, s32, void *, void *, f32))dispEntry)(1, 7, (void *)func_80072da0, entry, ((f32 (*)(const Vec3 *))dispCalcZ)(&entry->position));
                }
            }
        }
    }
}

s32 iconNumberDispGx(Mtx34 mtx, s32 num, s32 maxDigits, s32 mode, const GXColor *col, u32 flags);
s32 iconNumberDispGx(Mtx34 mtx, s32 num, s32 maxDigits, s32 mode, const GXColor *col, u32 flags) {
    s32 isLarge = (mode & 1) == 0;
    f32 width = isLarge ? 20.0f : 16.0f;
    s32 totalWidth = 0;
    s32 digits[8];
    s32 d8;
    s32 count;
    f32 step;
    s32 i;
    if (maxDigits > 8) {
        __assert2("%s/wicon.tpl" + 0x1a, 0x470, "%s/wicon.tpl" + 0xb9, "%s/wicon.tpl" + 0xc3);
    }
    step = width * 1.2000000476837158f;
    d8 = num / 100000000;
    num %= 100000000;
    digits[7] = num / 10000000;
    num %= 10000000;
    digits[6] = num / 1000000;
    num %= 1000000;
    digits[5] = num / 100000;
    num %= 100000;
    digits[4] = num / 10000;
    num %= 10000;
    digits[3] = num / 1000;
    num %= 1000;
    digits[2] = num / 100;
    num %= 100;
    digits[1] = num / 10;
    num %= 10;
    digits[0] = num;

    if (mode & 2U) {
        count = 8;
    } else if (d8 != 0) {
        count = 8;
    } else if (digits[7] != 0) {
        count = 8;
    } else if (digits[6] != 0) {
        count = 7;
    } else if (digits[5] != 0) {
        count = 6;
    } else if (digits[4] != 0) {
        count = 5;
    } else if (digits[3] != 0) {
        count = 4;
    } else if (digits[2] != 0) {
        count = 3;
    } else if (digits[1] != 0) {
        count = 2;
    } else {
        count = 1;
    }
    if (count > maxDigits) {
        count = maxDigits;
    }
    if (!(mode & 8)) {
        i = 0;
        if (count > 0) {
            for (; i < count; i++) {
                Mtx34 m;
                GXColor c;
                ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(m, (f32)(-i) * step, 0.0f, 0.0f);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, m, m);
                c = *col;
                iconDispGxCol(m, flags | (!(mode & 4) ? 0x10 : 0), isLarge ? lbl_80408e60[digits[i]] : lbl_80408e74[digits[i]], &c);
                totalWidth = (s32)((f32)totalWidth + step);
            }
        }
    } else {
        i = 0;
        if (count > 0) {
            for (; i < count; i++) {
                Mtx34 m;
                GXColor c;
                ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(m, (f32)i * step, 0.0f, 0.0f);
                ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, m, m);
                c = *col;
                iconDispGxCol(m, flags | (!(mode & 4) ? 0x10 : 0), isLarge ? lbl_80408e60[digits[count - 1 - i]] : lbl_80408e74[digits[count - 1 - i]], &c);
                totalWidth = (s32)((f32)totalWidth + step);
            }
        }
    }
    return totalWidth;
}


extern u32 lbl_805ae860;
extern void mapSetMaterialLight(s32 chan, Vec3 pos);
extern void * mapGetWork(void);
extern void mapGetBlend(GXColor * out);
extern void mapSetMaterialFog(void);
extern void func_802498f4(void * work, s32 param);

#define ICON_GX_POS3F(x, y, z) do { *(volatile f32 *)0xcc008000 = (x); *(volatile f32 *)0xcc008000 = (y); *(volatile f32 *)0xcc008000 = (z); } while (0)
#define ICON_GX_CLR4U8(r, g, b, a) do { *(volatile u8 *)0xcc008000 = (r); *(volatile u8 *)0xcc008000 = (g); *(volatile u8 *)0xcc008000 = (b); *(volatile u8 *)0xcc008000 = (a); } while (0)
#define ICON_GX_TEX2F(s, t) do { *(volatile f32 *)0xcc008000 = (s); *(volatile f32 *)0xcc008000 = (t); } while (0)


void iconEntry(const char * name, s32 iconId)
{
    IconEntry * ip = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, ip++)
    {
        if ((ip->flags & 1) && strcmp(ip->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(303, i >= wp->num, "名前が一緒 [ name = %s ]\n", name);

    ip = wp->entries;
    for (i = 0; i < wp->num; i++, ip++)
    {
        if (!(ip->flags & 1))
        {
            break;
        }
    }
    SPM_ASSERT_(310, i < wp->num, "これ以上登録できません [ name = %s ]\n", name);

    memset(ip, 0, sizeof(IconEntry));
    {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        ip->position = zero;
    }
    ip->scale = 1.0f;
    {
        GXColor col = { 0xff, 0xff, 0xff, 0xff };
        ip->colour = col;
    }
    SPM_ASSERT_(317, strlen(name) < MAX_ICONOBJ_NAME, "名前がながい [ name = %s ]\n", name);
    strcpy(ip->name, name);
    ip->offscreenId = -1;
    ip->iconId = (s16)iconId;
    ip->alpha = 0xff;

    WiconBinEntry * bin = getBinEntry(iconId);
    if (bin != NULL)
    {
        ip->texWidth = bin->width;
        ip->texHeight = bin->height;
        ip->stageCount = bin->stageCount;
        ip->curStageId = 0;
        ip->curStage.texId = bin->stages[0].texId;
        ip->curStage.frames = bin->stages[0].frames;
        if (bin->flags & 1)
        {
            ip->flags |= 0x1000;
        }
    }
    else
    {
        ip->flags |= 0x2000;
    }
    ip->flags |= 1;
}

void iconEntry2D(const char * name, s32 iconId)
{
    IconEntry * ip = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, ip++)
    {
        if ((ip->flags & 1) && strcmp(ip->name, name) == 0)
        {
            break;
        }
    }
    SPM_ASSERT_(370, i >= wp->num, "名前が一緒 [ name = %s ]\n", name);

    ip = wp->entries;
    for (i = 0; i < wp->num; i++, ip++)
    {
        if (!(ip->flags & 1))
        {
            break;
        }
    }
    SPM_ASSERT_(377, i < wp->num, "これ以上登録できません [ name = %s ]\n", name);

    memset(ip, 0, sizeof(IconEntry));
    {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        ip->position = zero;
    }
    ip->scale = 1.0f;
    {
        GXColor col = { 0xff, 0xff, 0xff, 0xff };
        ip->colour = col;
    }
    SPM_ASSERT_(384, strlen(name) < MAX_ICONOBJ_NAME, "名前がながい [ name = %s ]\n", name);
    strcpy(ip->name, name);
    ip->offscreenId = -1;
    ip->iconId = (s16)iconId;
    ip->alpha = 0xff;

    WiconBinEntry * bin = getBinEntry(iconId);
    if (bin != NULL)
    {
        ip->texWidth = bin->width;
        ip->texHeight = bin->height;
        ip->stageCount = bin->stageCount;
        ip->curStageId = 0;
        ip->curStage.texId = bin->stages[0].texId;
        ip->curStage.frames = bin->stages[0].frames;
        if (bin->flags & 1)
        {
            ip->flags |= 0x1000;
        }
    }
    else
    {
        ip->flags |= 0x2000;
    }
    ip->flags |= 0x11;
}

void iconDelete(const char * name)
{
    s32 n;
    IconEntry * ip = wp->entries;
    s32 i;
    n = wp->num;
    for (i = 0; i < n; i++, ip++)
    {
        if ((ip->flags & 1) && strcmp(ip->name, name) == 0)
        {
            ip->flags &= ~1U;
            return;
        }
    }
}

void iconDisp(s32 camId, IconEntry * entry)
{
    Mtx34 trans, scale, rot, mv;
    CamEntry * cam = camGetPtr(camId);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, entry->position.x, entry->position.y, entry->position.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, entry->scale, entry->scale, entry->scale);
    if (!(entry->flags & 0x400))
    {
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rot, 'y', 0.017453292f * -*(f32 *)((u8 *)cam + 0x180));
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, rot, trans);
    }
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, scale, trans);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, trans, mv);
    iconGX(mv, entry);
}

void func_80072da0(s32 camId, IconEntry * entry)
{
    Mtx34 trans, scale, rot, mv;
    CamEntry * cam = camGetPtr(camId);
    if (entry->offscreenId == -1)
    {
        return;
    }

    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, entry->position.x, entry->position.y, entry->position.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, entry->scale, entry->scale, entry->scale);
    if (!(entry->flags & 0x400))
    {
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rot, 'y', 0.017453292f * -*(f32 *)((u8 *)cam + 0x180));
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, rot, trans);
    }
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, scale, trans);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, trans, mv);

    sysWaitDrawSync();
    ((void (*)(void))GXClearBoundingBox)();
    iconGX(mv, entry);
    sysWaitDrawSync();
    u16 x0, x1, y0, y1;
    ((void (*)(u16 *, u16 *, u16 *, u16 *))GXReadBoundingBox)(&x0, &x1, &y0, &y1);
    ((void (*)(s32, u16, u16, u16, u16))offscreenAddBoundingBox)(entry->offscreenId, x0, x1, y0, y1);
}

void iconDispGx(f32 scale, const Vec3 * position, u32 flags, u16 iconId)
{
    iconDispGxAlpha(scale, position, flags, iconId, 0xff);
}

void iconGetTexObj(GXTexObj * dest, s32 iconId)
{
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
    {
        GXInitTexObj(dest, lbl_805ae840, 1, 1, 0, 0, 0, 0);
        return;
    }

    WiconBinEntry * bin = getBinEntry(iconId);
    u16 texId = bin->stages[0].texId;
    if (bin->stageCount > 1)
    {
        s32 total = 0;
        s32 i;
        for (i = 0; i < bin->stageCount; i++)
        {
            total += bin->stages[i].frames;
        }
        s32 rem = *(s32 *)((u8 *)gp + 0x14) % total;
        for (i = 0; i < bin->stageCount; i++)
        {
            if (rem < bin->stages[i].frames)
            {
                texId = bin->stages[i].texId;
                break;
            }
            rem -= bin->stages[i].frames;
        }
    }
    TPLGetGXTexObjFromPalette((TPLHeader *)wp->wiconTpl->sp->data, dest, texId);
    ((void (*)(GXTexObj *, s32, s32, f32, f32, f32, u8, u8, s32))GXInitTexObjLOD)(dest, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

void iconGetTexObj2(GXTexObj * dest, s32 iconId, u32 wrapS, u32 wrapT)
{
    iconGetTexObj(dest, iconId);
    ((void (*)(GXTexObj *, u32, u32))GXInitTexObjWrapMode)(dest, wrapS, wrapT);
}

void iconGetWidthHight(u16 * width, u16 * height, s32 iconId)
{
    WiconBinEntry * bin = getBinEntry(iconId);
    *width = bin->width;
    *height = bin->height;
    if (*width == 0 && *height == 0)
    {
        u16 ** desc = (u16 **)((void * (*)(TPLHeader *, u32))TPLGet)((TPLHeader *)wp->wiconTpl->sp->data, bin->stages[0].texId);
        *width = desc[0][1];
        *height = desc[0][0];
    }
}

IconEntry * iconNameToPtr(const char * name)
{
    s32 n;
    IconEntry * ip = wp->entries;
    n = wp->num;
    s32 i;
    for (i = 0; i < n; i++, ip++)
    {
        if ((ip->flags & 1) && strcmp(ip->name, name) == 0)
        {
            return ip;
        }
    }
    return NULL;
}

void iconSetPos(const char * name, f32 x, f32 y, f32 z)
{
    IconEntry * ip = iconNameToPtr(name);
    if (ip != NULL)
    {
        Vec3 pos = { x, y, z };
        ip->position = pos;
    }
}

void iconFlagOn(const char * name, u32 flag)
{
    IconEntry * ip = iconNameToPtr(name);
    if (ip != NULL)
    {
        ip->flags |= flag;
    }
}

void iconFlagOff(const char * name, u32 flag)
{
    IconEntry * ip = iconNameToPtr(name);
    if (ip != NULL)
    {
        ip->flags &= ~flag;
    }
}

void iconSetScale(const char * name, f32 scale)
{
    IconEntry * ip = iconNameToPtr(name);
    if (ip != NULL)
    {
        ip->scale = scale;
    }
}

void iconSetAlpha(const char * name, u8 alpha)
{
    IconEntry * ip = iconNameToPtr(name);
    if (ip != NULL)
    {
        ip->alpha = alpha;
    }
}

void func_80074f80(const char * name)
{
    IconEntry * ip = wp->entries;
    s32 id = ((s32 (*)(const char *))offscreenNameToId)(name);
    s32 i;
    for (i = 0; i < wp->num; i++, ip++)
    {
        if ((ip->flags & 1) && !(ip->flags & 0x10))
        {
            ip->offscreenId = id;
        }
    }
}

void func_80074fe8(const char * name)
{
    s32 i;
    IconEntry * ip = wp->entries;
    s32 id = ((s32 (*)(const char *))offscreenNameToId)(name);
    for (i = 0; i < wp->num; i++, ip++)
    {
        if ((ip->flags & 1) && !(ip->flags & 0x10))
        {
            if (ip->offscreenId != -1)
            {
                extern const char lbl_80328750[];
                if (!(ip->offscreenId == id)) {
                    __assert2(lbl_80328750 + 0x1a, 0x4dc, lbl_80328750 + 0xce, lbl_80328750 + 0xe4);
                }
                ip->offscreenId = -1;
            }
        }
    }
}


static inline WiconBinEntry * _iconGetBinEntry(u16 iconId)
{
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return NULL;
    s32 count = (wp->wiconBin != NULL) ? ((u16 *)wp->wiconBin->sp->data)[0] : 0;
    if ((s32)iconId >= count)
        iconId = 0;
    u16 * bin = (u16 *)wp->wiconBin->sp->data;
    return (WiconBinEntry *)((u8 *)bin + ((u16 *)((u8 *)bin + 2))[iconId]);
}

void iconDispGxCol(Mtx34 mtx, u32 flags, u16 iconId, const GXColor * color)
{
    CamEntry * cam = camGetCurPtr();
    IconEntry entry;
    IconEntry * ep = &entry;
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;
    if (iconId == 0x1b6)
        return;

    ep->flags = flags;
    ep->colour = *color;
    ep->iconId = (s16)iconId;
    ep->rotation.x = 0.0f;
    ep->rotation.y = 0.0f;
    ep->rotation.z = 0.0f;

    WiconBinEntry * binEntry = _iconGetBinEntry(iconId);
    ep->texWidth = binEntry->width;
    ep->texHeight = binEntry->height;
    ep->curStage.texId = binEntry->stages[0].texId;
    ep->curStage.frames = binEntry->stages[0].frames;
    if (binEntry->stageCount > 1)
    {
        s32 total = 0;
        for (s32 i = 0; i < binEntry->stageCount; i++)
        {
            total += binEntry->stages[i].frames;
        }
        s32 frame = *(s32 *)((u8 *)gp + 0x14) % total;
        for (s32 i = 0; i < binEntry->stageCount; i++)
        {
            if (frame < binEntry->stages[i].frames)
            {
                ep->curStage.texId = binEntry->stages[i].texId;
                break;
            }
            frame -= binEntry->stages[i].frames;
        }
    }

    Mtx34 mv;
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, mtx, mv);
    iconGX(mv, ep);
}

void iconDispGx2(Mtx34 mtx, u32 flags, u16 iconId)
{
    CamEntry * cam = camGetCurPtr();
    IconEntry entry;
    IconEntry * ep = &entry;
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;
    if (iconId == 0x1b6)
        return;

    GXColor col = { 255, 255, 255, 255 };
    ep->flags = flags;
    ep->colour = col;
    ep->iconId = (s16)iconId;
    ep->rotation.x = 0.0f;
    ep->rotation.y = 0.0f;
    ep->rotation.z = 0.0f;

    WiconBinEntry * binEntry = _iconGetBinEntry(iconId);
    ep->texWidth = binEntry->width;
    ep->texHeight = binEntry->height;
    ep->curStage.texId = binEntry->stages[0].texId;
    ep->curStage.frames = binEntry->stages[0].frames;
    if (binEntry->stageCount > 1)
    {
        s32 total = 0;
        for (s32 i = 0; i < binEntry->stageCount; i++)
        {
            total += binEntry->stages[i].frames;
        }
        s32 frame = *(s32 *)((u8 *)gp + 0x14) % total;
        for (s32 i = 0; i < binEntry->stageCount; i++)
        {
            if (frame < binEntry->stages[i].frames)
            {
                ep->curStage.texId = binEntry->stages[i].texId;
                break;
            }
            frame -= binEntry->stages[i].frames;
        }
    }

    Mtx34 mv;
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, mtx, mv);
    iconGX(mv, ep);
}


void iconDispGxAlpha(f32 scale, const Vec3 * position, u32 flags, u16 iconId, u8 alpha)
{
    CamEntry * cam = camGetCurPtr();
    IconEntry entry;
    IconEntry * ep = &entry;
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;
    if (iconId == 0x1b6)
        return;

    Mtx34 trans, scaleMtx, rot, mv;
    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, position->x, position->y, position->z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, scale, scale, scale);
    if (!(ep->flags & 0x400))
    {
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rot, 'y', 0.017453292f * -*(f32 *)((u8 *)cam + 0x180));
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, rot, trans);
    }
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, scaleMtx, trans);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, trans, mv);

    GXColor col = { 255, 255, 255, alpha };
    ep->flags = flags;
    ep->colour = col;
    ep->iconId = (s16)iconId;
    ep->rotation.x = 0.0f;
    ep->rotation.y = 0.0f;
    ep->rotation.z = 0.0f;

    WiconBinEntry * binEntry = _iconGetBinEntry(iconId);
    ep->texWidth = binEntry->width;
    ep->texHeight = binEntry->height;
    ep->curStage.texId = binEntry->stages[0].texId;
    ep->curStage.frames = binEntry->stages[0].frames;
    if (binEntry->stageCount > 1)
    {
        s32 i;
        s32 total = 0;
        for (i = 0; i < binEntry->stageCount; i++)
        {
            total += binEntry->stages[i].frames;
        }
        s32 frame = *(s32 *)((u8 *)gp + 0x14) % total;
        for (i = 0; i < binEntry->stageCount; i++)
        {
            if (frame < binEntry->stages[i].frames)
            {
                ep->curStage.texId = binEntry->stages[i].texId;
                break;
            }
            frame -= binEntry->stages[i].frames;
        }
    }

    iconGX(mv, ep);
}


void iconGX(Mtx34 mtx, IconEntry * entry);
void iconGX(Mtx34 mtx, IconEntry * entry) {
    Mtx34 scaleMtx;
    Mtx34 rotMtx;
    Mtx34 drawMtx;
    GXTexObj texObj;
    Vec3 pos;
    f32 x, negH, w, h;
    s32 stage;
    f32 sy, sx;

    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];

    if (entry->flags & 8) {
        sy = -1.0f;
    } else {
        sy = 1.0f;
    }
    if (entry->flags & 4) {
        sx = -1.0f;
    } else {
        sx = 1.0f;
    }
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, sx, sy, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, scaleMtx, drawMtx);

    if (camGetCurPtr() != camGetPtr(11) && camGetCurPtr() != camGetPtr(4) && (entry->flags & 0x10)) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scaleMtx, 1.0f, -1.0f, 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, scaleMtx, drawMtx);
    }

    ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotMtx, 'z', 0.01745329238474369f * entry->rotation.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, rotMtx, drawMtx);
    ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotMtx, 'y', 0.01745329238474369f * entry->rotation.y);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, rotMtx, drawMtx);
    ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotMtx, 'x', 0.01745329238474369f * entry->rotation.x);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(drawMtx, rotMtx, drawMtx);

    ((void (*)(Mtx34, u32))GXLoadPosMtxImm)(drawMtx, 0);
    ((void (*)(u32))GXSetCurrentMtx)(0);

    if (wp->wiconTpl == NULL || wp->wiconBin == NULL) {
        ((void (*)(GXTexObj *, void *, u16, u16, s32, s32, s32, u8))GXInitTexObj)(&texObj, &lbl_805ae860, 1, 1, 0, 0, 0, 0);
    } else {
        TPLGetGXTexObjFromPalette((TPLHeader *)wp->wiconTpl->sp->data, &texObj, entry->curStage.texId);
        GXInitTexObjLOD(0.0f, 0.0f, 0.0f, &texObj, 1, 1, 0, 0, 0);
        if (*(u16 *)&entry->iconId == 0x6a) {
            GXInitTexObjLOD(0.0f, 0.0f, 0.0f, &texObj, 0, 0, 0, 0, 0);
        }
    }
    ((void (*)(GXTexObj *, s32))GXLoadTexObj)(&texObj, 0);

    if (!(entry->flags & 0x10)) {
        mapSetMaterialLight(4, pos);
    } else {
        ((void (*)(u8))GXSetNumChans)(1);
        {
            GXColor white = { 255, 255, 255, 255 };
            ((void (*)(s32, GXColor))GXSetChanMatColor)(4, white);
        }
        GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    }

    ((void (*)(s32, s32))GXSetTevOp)(0, 0);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(0, 0, 0, 4);
    ((void (*)(s32, s32, s32))GXSetTevSwapMode)(0, 0, 0);

    if (!(entry->flags & 0x10) && 0.0f != entry->rotation.y) {
        f32 rot = entry->rotation.y;
        GXColor col = entry->colour;
        u8 shade;
        if (rot >= 270.0f) {
            rot = 360.0f - rot;
        } else if (rot >= 180.0f) {
            rot = rot - 180.0f;
        } else if (rot >= 90.0f) {
            rot = 180.0f - rot;
        }
        shade = (u8)(s32)((255.0f - rot) - rot);
        col.r = (u8)((col.r * shade) / 255);
        col.g = (u8)((col.g * shade) / 255);
        col.b = (u8)((col.b * shade) / 255);
        ((void (*)(s32, GXColor))GXSetTevColor)(1, col);
    } else {
        ((void (*)(s32, GXColor))GXSetTevColor)(1, entry->colour);
    }

    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(1, 0xff, 0xff, 0xff);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(1, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(1, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(1, 0xf, 2, 0, 0xf);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(1, 7, 1, 0, 7);

    if (entry->flags & 0x800) {
        switch ((*(u32 *)((u8 *)gp + 0x14) / 5) % 3) {
            case 0:
                ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(1, 0xf, 0xf, 0xf, 0xc);
                break;
            case 1:
                ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(1, 0xf, 0xf, 0xf, 0xf);
                break;
            case 2:
                break;
        }
    }

    stage = 2;
    if (!(entry->flags & 0x10) && !(entry->flags & 0x40) && !(entry->flags & 0x80) && (*(u16 *)((u8 *)mapGetWork() + 4) & 2)) {
        GXColor blend;
        mapGetBlend(&blend);
        ((void (*)(s32, GXColor))GXSetTevColor)(2, blend);
        ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(2, 0xff, 0xff, 0xff);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(2, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(2, 0, 0, 0, 1, 0);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(2, 0xf, 0, 4, 0xf);
        ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(2, 7, 0, 2, 7);
        stage = 3;
    }

    if (entry->flags & 0x100000) {
        struct {
            u8 pad0[0x10];
            s32 stage;
            u8 pad1[0xc];
        } tmp;
        tmp.stage = stage;
        func_802498f4(&tmp, 0);
        stage = tmp.stage;
    }

    ((void (*)(u8))GXSetNumTevStages)((u8)stage);
    ((void (*)(u8))GXSetNumTexGens)(1);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTexCoordGen2)(0, 1, 4, 0x3c, 0, 0x7d);

    if (!(entry->flags & 0x10) && !(entry->flags & 0x300) && !(entry->flags & 0x20)) {
        mapSetMaterialFog();
    } else {
        GXColor fogCol = { 255, 255, 255, 255 };
        ((void (*)(s32, f32, f32, f32, f32, GXColor))GXSetFog)(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    }

    if (entry->colour.a < 255 || (entry->flags & 0x10)) {
        GXSetBlendMode(1, 4, 5, 0);
        ((void (*)(u8))GXSetZCompLoc)(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(1, 3, 0);
    } else {
        GXSetBlendMode(0, 4, 5, 0);
        ((void (*)(u8))GXSetZCompLoc)(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 1);
    }

    if (entry->flags & 0x8010) {
        GXSetZMode(0, 3, 0);
    }

    ((void (*)(s32))GXSetCullMode)(0);
    ((void (*)(void))GXClearVtxDesc)();
    ((void (*)(s32, s32))GXSetVtxDesc)(9, 1);
    ((void (*)(s32, s32))GXSetVtxDesc)(11, 1);
    ((void (*)(s32, s32))GXSetVtxDesc)(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    if (entry->texWidth == 0 && entry->texHeight == 0) {
        w = (f32)((u16 (*)(GXTexObj *))GXGetTexObjWidth)(&texObj);
        h = (f32)((u16 (*)(GXTexObj *))GXGetTexObjHeight)(&texObj);
    } else {
        w = (f32)entry->texWidth;
        h = (f32)entry->texHeight;
    }

    x = -w / 2.0f;
    negH = -h;
    if (!(entry->flags & 0x10)) {
        x *= 0.6f;
        h *= 0.6f;
        w *= 0.6f;
        negH *= 0.6f;
        if (*(u16 *)&entry->iconId == 0x97) {
            x *= 0.4f;
            h *= 0.4f;
            w *= 0.4f;
            negH *= 0.4f;
        }
    }

    {
        GXColor grad[5][2] = {
            { { 255, 255, 255, 255 }, { 255, 255, 255, 255 } },
            { { 255, 128, 0, 255 }, { 255, 255, 0, 255 } },
            { { 59, 179, 76, 255 }, { 255, 255, 0, 255 } },
            { { 192, 73, 232, 255 }, { 255, 164, 157, 255 } },
            { { 85, 228, 239, 255 }, { 255, 217, 232, 255 } },
        };
        u32 idx = (entry->flags >> 16) & 0xf;
        if (entry->flags & 0x4000) {
            ((void (*)(u8, u8, u16))GXBegin)(0x80, 0, 4);
            ICON_GX_POS3F(-w / 2.0f, -negH / 2.0f, 0.0f);
            ICON_GX_CLR4U8(grad[idx][0].r, grad[idx][0].g, grad[idx][0].b, grad[idx][0].a);
            ICON_GX_TEX2F(0.0f, 0.0f);
            ICON_GX_POS3F(w / 2.0f, -negH / 2.0f, 0.0f);
            ICON_GX_CLR4U8(grad[idx][0].r, grad[idx][0].g, grad[idx][0].b, grad[idx][0].a);
            ICON_GX_TEX2F(1.0f, 0.0f);
            ICON_GX_POS3F(w / 2.0f, negH / 2.0f, 0.0f);
            ICON_GX_CLR4U8(grad[idx][1].r, grad[idx][1].g, grad[idx][1].b, grad[idx][1].a);
            ICON_GX_TEX2F(1.0f, 1.0f);
            ICON_GX_POS3F(-w / 2.0f, negH / 2.0f, 0.0f);
            ICON_GX_CLR4U8(grad[idx][1].r, grad[idx][1].g, grad[idx][1].b, grad[idx][1].a);
            ICON_GX_TEX2F(0.0f, 1.0f);
        } else {
            ((void (*)(u8, u8, u16))GXBegin)(0x80, 0, 4);
            ICON_GX_POS3F(x, h, 0.0f);
            ICON_GX_CLR4U8(grad[idx][0].r, grad[idx][0].g, grad[idx][0].b, grad[idx][0].a);
            ICON_GX_TEX2F(0.0f, 0.0f);
            ICON_GX_POS3F(x + w, h, 0.0f);
            ICON_GX_CLR4U8(grad[idx][0].r, grad[idx][0].g, grad[idx][0].b, grad[idx][0].a);
            ICON_GX_TEX2F(1.0f, 0.0f);
            ICON_GX_POS3F(x + w, h + negH, 0.0f);
            ICON_GX_CLR4U8(grad[idx][1].r, grad[idx][1].g, grad[idx][1].b, grad[idx][1].a);
            ICON_GX_TEX2F(1.0f, 1.0f);
            ICON_GX_POS3F(x, h + negH, 0.0f);
            ICON_GX_CLR4U8(grad[idx][1].r, grad[idx][1].g, grad[idx][1].b, grad[idx][1].a);
            ICON_GX_TEX2F(0.0f, 1.0f);
        }
    }
}
}
