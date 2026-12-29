#define PSMTXIdentity _orig_PSMTXIdentity
#define PSMTXRotRad _orig_PSMTXRotRad
#define PSMTXConcat _orig_PSMTXConcat
#define PSMTXMultVec _orig_PSMTXMultVec
#include <common.h>
#undef PSMTXMultVec
#undef PSMTXConcat
#undef PSMTXRotRad
#undef PSMTXIdentity

typedef struct Vec3 { f32 x, y, z; } Vec3;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 lightGetNearObj(const void *pos, void **out, s32 max, s32 flags);
extern void *lightNameToPtr(const char *name);
extern f32 lbl_80409100[];
s32 mapSetLight(u8 *obj, void **out);
void func_8007ee24(u8 *r, u8 *g, u8 *b, f32 val, f32 base);
void func_8007eff0(u8 *r, u8 *g, u8 *b, f32 val, f32 base);
void mapObjFlag4On(s32 isSub, const char *name, u32 flag);
void mapObjFlagOn(s32 isSub, const char *name, u32 flag);
void mapGetBoundingBox(s32 entryIdx, Vec3 *minOut, Vec3 *maxOut);

extern char * strncpy(char * dst, const char * src, u32 n);

typedef struct MapColor {
    u8 r, g, b, a;
} MapColor;

typedef struct MapFog {
    s32 enabled;
    s32 type;
    f32 startZ;
    f32 endZ;
    MapColor color;
} MapFog;

typedef struct MapAnmObj {
    u16 flags;
    u8 pad2[0x12];
    f32 playRate;
    u8 * anmData;
    u8 pad1c[0xc];
} MapAnmObj; // size 0x28

typedef struct MapObj {
    u32 flags;
    u8 pad4[0x8];
    u8 * joint;
    MapColor color;
    u8 pad14[0xd4];
    s16 offscreenId;
    u8 padEa[0xe];
    u16 bbox[4];
    u8 pad100[0x44];
} MapObj; // size 0x144

typedef struct MapEntry {
    u8 pad0[0xb0];
    u32 * dmdMatTable;
    u8 padB4[0xcc];
    s32 numObjs;
    MapObj * objs;
    u8 pad188[0x8];
    s32 numAnms;
    MapAnmObj * anms;
    void * hitData;
    void * hitWork;
    u8 pad1a0[0x4];
} MapEntry; // size 0x1a4

typedef struct MapWork {
    s32 numEntries;
    u16 flags;
    u8 pad6[0x10];
    MapColor color;
    MapColor blend;
    MapColor blend2;
    u8 pad22[0x2];
    MapFog fog[2];
    u8 pad4c[0x158];
    s32 field_1a4;
    u8 pad1a8[0x1a4];
} MapWork; // size 0x34c

typedef struct MapDrvWork {
    MapWork works[2];
    s32 activeIdx;
    u8 pad69c[0x4];
    s32 dispOff;
    s32 field_6a4;
    MapColor paperAmbColor;
} MapDrvWork;

typedef struct MapErrorEntry {
    char msg[0x20];
    char mapName[0x8];
    s32 code;
} MapErrorEntry; // size 0x2c

extern MapDrvWork * lbl_805adff0;
extern MapErrorEntry lbl_8050c2d0[];
extern s32 lbl_805ae870;
extern s32 lbl_805ae874;
extern u8 * gp;

extern void _mapDispMapObj(s32 a, void * obj);
extern void _mapDispMapObj_NoMaterial(s32 a, void * obj);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 * left, u16 * top, u16 * right, u16 * bottom);
extern s32 offscreenNameToId(const char * name);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom);
extern s32 strcmp(const char * a, const char * b);
extern s32 shadowGetCharShadowProjection(void);
extern void __memFree(s32 heap, void * ptr);

// Forward prototypes
void mapDispMapObj(s32 a, void * obj);
void mapDispOff(void);
void mapDispOn(void);
MapWork * mapGetWork(void);
s32 func_80083aa4(void);
void mapFogOn(void);
void mapFogOff(void);
void mapBlendOff(void);
void mapBlendOff2(void);
void mapSetPaperAmbColor(const MapColor * col);
void mapResetPaperAmbColor(void);
void mapSetBlend(const MapColor * col);
void mapSetBlend2(const MapColor * col);
void mapSetColor(const MapColor * col);
void mapSetFog(s32 idx, s32 type, f32 startZ, f32 endZ, const MapColor * col);
void mapPauseAnimationAll(void);
void mapReStartAnimationAll(void);
void mapDispMapObj_bbox(s32 a, MapObj * obj);
void mapGetBlend(MapColor * out);
void mapGetBlend2(MapColor * out);
void func_8008f2a4(const char * name);
void mapDispMapObj_off(s32 a, MapObj * obj);
void func_8008f324(const char * name);
void mapErrorEntry(s32 code, const char * msg);
MapAnmObj * mapSearchAnmObj(const char * name);
MapObj * mapGetMapObj(const char * name);
void * mapSearchDmdMaterial(const char * name);
f32 mapGetPlayDuration(const char * name);
void mapDeleteAnimation(const char * name);
void mapPauseAnimation(const char * name);
void mapReStartAnimation(const char * name);
void mapSetPlayRate(const char * name, f32 rate);
s32 mapTestXLU(u32 objFlags, u32 matFlags, MapColor objCol, MapColor matCol, u8 alpha, u8 unused1, u8 unused2);
void func_800808f0(s32 entryIdx);
void mapReset(void);
void mapObjSetColor(const char * name, const MapColor * col);

void mapDispMapObj(s32 a, void * obj) {
    _mapDispMapObj(a, obj);
}

void mapDispOff(void) {
    lbl_805adff0->dispOff = 1;
}

void mapDispOn(void) {
    lbl_805adff0->dispOff = 0;
}

MapWork * mapGetWork(void) {
    return &lbl_805adff0->works[lbl_805adff0->activeIdx];
}

s32 func_80083aa4(void) {
    return lbl_805adff0->works[lbl_805adff0->activeIdx].field_1a4;
}

void mapFogOn(void) {
    lbl_805adff0->works[lbl_805adff0->activeIdx].flags |= 1U;
}

void mapFogOff(void) {
    lbl_805adff0->works[lbl_805adff0->activeIdx].flags &= (u16)~1U;
}

void mapBlendOff(void) {
    lbl_805adff0->works[lbl_805adff0->activeIdx].flags &= ~2;
}

void mapBlendOff2(void) {
    lbl_805adff0->works[lbl_805adff0->activeIdx].flags &= ~4;
}

void mapSetPaperAmbColor(const MapColor * col) {
    lbl_805adff0->paperAmbColor = *col;
}

void mapResetPaperAmbColor(void) {
    MapColor col = { 112, 112, 112, 255 };
    lbl_805adff0->paperAmbColor = col;
}

void mapSetBlend(const MapColor * col) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    wp->blend = *col;
    wp->flags |= 2U;
}

void mapSetBlend2(const MapColor * col) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    wp->blend2 = *col;
    wp->flags |= 4U;
}

void mapSetColor(const MapColor * col) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    wp->color = *col;
    wp->flags |= 8U;
}

void mapSetFog(s32 idx, s32 type, f32 startZ, f32 endZ, const MapColor * col) {
    MapFog * fog = &lbl_805adff0->works[lbl_805adff0->activeIdx].fog[idx];
    fog->type = type;
    fog->startZ = startZ;
    fog->endZ = endZ;
    fog->color = *col;
    fog->enabled = 1;
}

void mapPauseAnimationAll(void) {
    u8 * entry;
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 j;
    s32 i;
    MapAnmObj * anm;
    entry = (u8 *)wp;
    for (i = 0; i < wp->numEntries; entry += 0x1a4, i++) {
        anm = *(MapAnmObj **)(entry + 0x194);
        for (j = 0; j < *(s32 *)(entry + 0x190); j++, anm++) {
            anm->flags |= 0x10U;
        }
    }
}

void mapReStartAnimationAll(void) {
    u8 * entry;
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 j;
    s32 i;
    MapAnmObj * anm;
    entry = (u8 *)wp;
    for (i = 0; i < wp->numEntries; entry += 0x1a4, i++) {
        anm = *(MapAnmObj **)(entry + 0x194);
        for (j = 0; j < *(s32 *)(entry + 0x190); j++, anm++) {
            anm->flags |= 0x20U;
        }
    }
}

void mapDispMapObj_bbox(s32 a, MapObj * obj) {
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapObj_NoMaterial(a, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&obj->bbox[0], &obj->bbox[1], &obj->bbox[2], &obj->bbox[3]);
}

void mapGetBlend(MapColor * out) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (wp->flags & 2U) {
        *out = wp->blend;
    } else {
        MapColor def = { 255, 255, 255, 255 };
        *out = def;
    }
}

void mapGetBlend2(MapColor * out) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (wp->flags & 4U) {
        *out = wp->blend2;
    } else {
        MapColor def = { 255, 255, 255, 255 };
        *out = def;
    }
}

void func_8008f2a4(const char * name) {
    s32 id = offscreenNameToId(name);
    u8 * entry;
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 i;
    s32 j;
    MapObj * obj;
    entry = (u8 *)wp;
    for (i = 0; i < wp->numEntries; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        for (j = 0; j < *(s32 *)(entry + 0x180); j++, obj++) {
            if (obj->flags & 0x00100000U) {
                obj->offscreenId = (s16)id;
            }
        }
    }
}

void mapDispMapObj_off(s32 a, MapObj * obj) {
    u16 left, top, right, bottom;
    if (obj->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        _mapDispMapObj(a, obj);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(obj->offscreenId, left, top, right, bottom);
    }
}

void func_8008f324(const char * name) {
    s32 id = offscreenNameToId(name);
    u8 * entry;
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 i;
    s32 j;
    MapObj * obj;
    entry = (u8 *)wp;
    for (i = 0; i < wp->numEntries; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        for (j = 0; j < *(s32 *)(entry + 0x180); j++, obj++) {
            if (obj->offscreenId == id) {
                obj->offscreenId = -1;
            }
        }
    }
}

void mapErrorEntry(s32 code, const char * msg) {
    lbl_8050c2d0[lbl_805ae874].code = code;
    strncpy(lbl_8050c2d0[lbl_805ae874].msg, msg, 0x1f);
    strncpy(lbl_8050c2d0[lbl_805ae874].mapName, (const char *)(gp + 0x44), 7);
    lbl_805ae870 = 1;
    lbl_805ae874 = (lbl_805ae874 + 1) % 32;
}

MapAnmObj * mapSearchAnmObj(const char * name) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    u8 * entry = (u8 *)wp;
    s32 n = wp->numEntries;
    s32 m;
    s32 j;
    s32 i;
    MapAnmObj * anm;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        anm = *(MapAnmObj **)(entry + 0x194);
        m = *(s32 *)(entry + 0x190);
        for (j = 0; j < m; j++, anm++) {
            if ((anm->flags & 1U) && strcmp(*(const char **)anm->anmData, name) == 0) {
                return anm;
            }
        }
    }
    return NULL;
}

MapObj * mapGetMapObj(const char * name) {
    s32 n;
    s32 m;
    u8 * wp = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 j;
    s32 i;
    MapObj * obj;
    if (name == NULL) {
        return NULL;
    }
    n = *(s32 *)wp;
    for (i = 0; i < n; wp += 0x1a4, i++) {
        obj = *(MapObj **)(wp + 0x184);
        m = *(s32 *)(wp + 0x180);
        for (j = 0; j < m; j++, obj++) {
            if (strcmp(*(const char **)obj->joint, name) == 0) {
                return obj;
            }
        }
    }
    return NULL;
}

void * mapSearchDmdMaterial(const char * name) {
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    s32 n = wp->numEntries;
    u8 * entry = (u8 *)wp;
    s32 i;
    for (i = 0; i < n; i++, entry += 0x1a4) {
        u32 * tbl = *(u32 **)(entry + 0xb0);
        if (tbl == NULL) {
            return NULL;
        }
        {
            s32 m = (s32)tbl[0];
            s32 j;
            for (j = 0; j < m; j++) {
                u32 * p = &tbl[j * 2];
                if (strcmp((const char *)p[1], name) == 0) {
                    return (void *)p[2];
                }
            }
        }
    }
    return NULL;
}

f32 mapGetPlayDuration(const char * name) {
    s32 n, m;
    u8 * data;
    u8 * entry;
    s32 j, i;
    MapAnmObj * anm;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        anm = *(MapAnmObj **)(entry + 0x194);
        m = *(s32 *)(entry + 0x190);
        for (j = 0; j < m; j++, anm++) {
            data = anm->anmData;
            if (strcmp(*(const char **)data, name) == 0) {
                return (*(f32 *)(data + 8) * 1000.0f) / 60.0f;
            }
        }
    }
    return 0.0f;
}

static inline MapAnmObj * _inlineSearchAnmObj(const char * name) {
    s32 m, n;
    u8 * entry;
    s32 j, i;
    MapAnmObj * anm;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        anm = *(MapAnmObj **)(entry + 0x194);
        m = *(s32 *)(entry + 0x190);
        for (j = 0; j < m; j++, anm++) {
            if ((anm->flags & 1U) && strcmp(*(const char **)anm->anmData, name) == 0) {
                return anm;
            }
        }
    }
    return NULL;
}

static inline MapObj * _inlineGetMapObjEarly(const char * name) {
    s32 m, n;
    u8 * entry;
    s32 j, i;
    MapObj * obj;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (name == NULL) {
        return NULL;
    }
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        m = *(s32 *)(entry + 0x180);
        for (j = 0; j < m; j++, obj++) {
            if (strcmp(*(const char **)obj->joint, name) == 0) {
                return obj;
            }
        }
    }
    return NULL;
}

extern char * strstr(const char *, const char *);

static inline MapObj * _inlineGetMapObjSubEarly(const char * name) {
    s32 m, n;
    u8 * entry;
    s32 j, i;
    MapObj * obj;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (name == NULL) {
        return NULL;
    }
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        m = *(s32 *)(entry + 0x180);
        for (j = 0; j < m; j++, obj++) {
            if (strstr(*(const char **)obj->joint, name) != NULL) {
                return obj;
            }
        }
    }
    return NULL;
}

static inline void _inlineMapErrorEntryEarly(s32 code, const char * msg) {
    lbl_8050c2d0[lbl_805ae874].code = code;
    strncpy(lbl_8050c2d0[lbl_805ae874].msg, msg, 0x1f);
    strncpy(lbl_8050c2d0[lbl_805ae874].mapName, (const char *)(gp + 0x44), 7);
    lbl_805ae870 = 1;
    lbl_805ae874 = (lbl_805ae874 + 1) % 32;
}

void mapDeleteAnimation(const char * name) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    if (anm != NULL) {
        anm->flags |= 2U;
    }
}

void mapPauseAnimation(const char * name) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    if (anm != NULL) {
        anm->flags |= 0x10U;
    }
}

void mapReStartAnimation(const char * name) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    if (anm != NULL) {
        anm->flags |= 0x20U;
    }
}

void mapSetPlayRate(const char * name, f32 rate) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    if (anm != NULL) {
        anm->playRate = rate;
    }
}

s32 mapTestXLU(u32 objFlags, u32 matFlags, MapColor objCol, MapColor matCol, u8 alpha, u8 unused1, u8 unused2) {
    (void)unused1;
    (void)unused2;
    if (alpha != 0xff) {
        return 1;
    }
    if ((objFlags & 0x00002000U) && objCol.a != 0xff) {
        return 1;
    }
    if ((matFlags & 0x00001000U) && matCol.a != 0xff) {
        return 1;
    }
    if (!(objFlags & 0x20000000U)) {
        MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
        if ((wp->flags & 2U) && wp->blend.a != 0xff) {
            return 1;
        }
    }
    if (!(objFlags & 0x40000000U)) {
        MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
        if ((wp->flags & 4U) && wp->blend2.a != 0xff) {
            return 1;
        }
    }
    return 0;
}

void func_800808f0(s32 entryIdx) {
    s32 i = 0;
    u8 * entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx] + entryIdx * 0x1a4;
    MapObj * obj = *(MapObj **)(entry + 0x184);
    for (; i < *(s32 *)(entry + 0x180); i++, obj++) {
        u8 * joint = obj->joint;
        s32 count = *(s32 *)(joint + 0x5c);
        if (count >= 1 && count <= 8) {
            u8 * mat = *(u8 **)(joint + 0x58);
            if (!(*(u8 *)(mat + 2) & 8U) && *(s32 *)(mat + 4) == 0) {
                if (!shadowGetCharShadowProjection() || !(obj->flags & 4U)) {
                    obj->flags |= 0x80U;
                }
            }
        }
    }
}

void mapReset(void) {
    u8 * entry;
    MapWork * wp = &lbl_805adff0->works[lbl_805adff0->activeIdx];
    entry = (u8 *)wp;
    s32 i;
    lbl_805adff0->field_6a4 = 0;
    for (i = 0; i < wp->numEntries; entry += 0x1a4, i++) {
        if (*(void **)(entry + 0x184) != NULL) {
            __memFree(1, *(void **)(entry + 0x184));
            *(s32 *)(entry + 0x180) = 0;
            *(void **)(entry + 0x184) = NULL;
        }
        if (*(void **)(entry + 0x194) != NULL) {
            __memFree(1, *(void **)(entry + 0x194));
            *(s32 *)(entry + 0x190) = 0;
            *(void **)(entry + 0x194) = NULL;
        }
        if (*(void **)(entry + 0x19c) != NULL) {
            __memFree(1, *(void **)(entry + 0x19c));
            *(void **)(entry + 0x19c) = NULL;
            *(void **)(entry + 0x198) = NULL;
        }
    }
    lbl_805adff0->dispOff = 0;
}

void mapObjSetColor(const char * name, const MapColor * col) {
    MapObj * obj = _inlineGetMapObjEarly(name);
    if (obj != NULL) {
        obj->color = *col;
        obj->flags |= 0x2000U;
    }
}


extern void * camGetPtr(s32 id);
extern void PSMTXIdentity(void * mtx);
extern void PSMTXScale(void * mtx, f32 x, f32 y, f32 z);
extern void PSMTXTrans(void * mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const void * a, const void * b, void * ab);
extern u32 PSMTXInvXpose(const void * src, void * dst);
extern void GXLoadPosMtxImm(const void * mtx, u32 id);
extern void GXLoadNrmMtxImm(const void * mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXSetCullMode(s32 mode);
extern void GXSetNumChans(u8 n);
extern void GXSetChanMatColor(s32 chan, MapColor col);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetNumTexGens(u8 n);
extern void GXSetNumTevStages(u8 n);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void mapSetPolygon(u8 * mapObj, void * poly);
extern void * memset(void * dst, s32 val, u32 n);
extern void * memcpy(void * dst, const void * src, u32 n);

void mapSetPlayProgress(const char * name, f32 progress);
void mapCheckAnimation(const char * name, s32 * outValid, f32 * outRemaining);
void mapObjScale(const char * name, f32 x, f32 y, f32 z);
void mapReCalcMatrix(u8 * obj, const void * parentMtx, s32 force);
void mapObjSetOffScreen(const char * name, const char * offscreenName);
void mapObjTranslate(const char * name, f32 x, f32 y, f32 z);
s32 Locate(u8 * header, u8 * data, u32 size);

void mapSetPlayProgress(const char * name, f32 progress) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    if (anm != NULL) {
        *(f32 *)((u8 *)anm + 0x10) = *(f32 *)(anm->anmData + 8) * progress;
        anm->flags = (u16)((anm->flags & ~2U) | 0x10U);
    }
}

void mapCheckAnimation(const char * name, s32 * outValid, f32 * outRemaining) {
    MapAnmObj * anm = _inlineSearchAnmObj(name);
    *outValid = 0;
    *outRemaining = 0.0f;
    if (anm != NULL) {
        if (anm->flags & 2U) {
            *outValid = 1;
        }
        *outRemaining = (1000.0f * (*(f32 *)(anm->anmData + 8) - *(f32 *)((u8 *)anm + 0x10))) / 60.0f / *(f32 *)((u8 *)anm + 0x14);
    } else {
        *outValid = 1;
    }
}

void mapObjScale(const char * name, f32 x, f32 y, f32 z) {
    u8 * found = (u8 *)_inlineGetMapObjEarly(name);
    if (found != NULL) {
        f32 mtx[3][4];
        if (!(*(u32 *)found & 0x100U)) {
            PSMTXIdentity(found + 0xb8);
        }
        PSMTXScale(mtx, x, y, z);
        PSMTXConcat(found + 0xb8, mtx, found + 0xb8);
        *(u32 *)found |= 0x00200100U;
    }
}

void _mapDispMapObj_NoMaterial(s32 camId, void * objPtr) {
    s32 i;
    u8 * obj = (u8 *)objPtr;
    f32 mvMtx[3][4];
    f32 nrmMtx[3][4];
    MapColor col;
    u8 * cam = (u8 *)camGetPtr(camId);
    PSMTXConcat(cam + 0x54, obj + 0x28, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    PSMTXInvXpose(mvMtx, nrmMtx);
    GXLoadNrmMtxImm(nrmMtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(3);
    GXSetNumChans(1);
    *(u32 *)&col = 0;
    GXSetChanMatColor(4, col);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); i++) {
        mapSetPolygon(obj, *(void **)(*(u8 **)(obj + 0xc) + 0x64 + i * 8));
    }
}

void mapReCalcMatrix(u8 * obj, const void * parentMtx, s32 force) {
    u32 flags = *(u32 *)obj;
    s32 dirty = 0;
    if (flags & 0x100U) {
        dirty = 1;
    }
    if (force != 0) {
        dirty = 1;
    }
    if (dirty != 0) {
        if (flags & 0x200U) {
            PSMTXConcat(parentMtx, obj + 0x88, obj + 0x28);
        } else {
            PSMTXConcat(parentMtx, obj + 0x58, obj + 0x28);
        }
        if (*(u32 *)obj & 0x00200000U) {
            PSMTXConcat(obj + 0x28, obj + 0xb8, obj + 0x28);
        }
        *(u32 *)obj &= ~0x100U;
        if (*(u8 **)(obj + 0xf0) != NULL) {
            mapReCalcMatrix(*(u8 **)(obj + 0xf0), obj + 0x28, 1);
        }
        if (*(u8 **)(obj + 0xf4) != NULL) {
            mapReCalcMatrix(*(u8 **)(obj + 0xf4), parentMtx, force);
        }
    } else {
        if (*(u8 **)(obj + 0xf0) != NULL) {
            mapReCalcMatrix(*(u8 **)(obj + 0xf0), obj + 0x28, force);
        }
        if (*(u8 **)(obj + 0xf4) != NULL) {
            mapReCalcMatrix(*(u8 **)(obj + 0xf4), parentMtx, force);
        }
    }
}

void mapObjSetOffScreen(const char * name, const char * offscreenName) {
    MapObj * obj = _inlineGetMapObjEarly(name);
    s32 id = offscreenNameToId(offscreenName);
    if (obj == NULL) {
        _inlineMapErrorEntryEarly(0, name);
        return;
    }
    obj->offscreenId = (s16)id;
}

void mapObjTranslate(const char * name, f32 x, f32 y, f32 z) {
    u8 * found = (u8 *)_inlineGetMapObjEarly(name);
    if (found != NULL) {
        f32 mtx[3][4];
        if (!(*(u32 *)found & 0x100U)) {
            PSMTXIdentity(found + 0xb8);
        }
        PSMTXTrans(mtx, x / 10.0f, y / 10.0f, z / 10.0f);
        PSMTXConcat(found + 0xb8, mtx, found + 0xb8);
        *(u32 *)found |= 0x00200100U;
    }
}

s32 Locate(u8 * header, u8 * data, u32 size) {
    u32 offset;
    u32 i;
    if (header == NULL) {
        return -1;
    }
    memset(header, 0, 0x44);
    *(u32 *)(header + 0x3c) |= 1U;
    memcpy(header, data, 0x20);
    if (*(u32 *)header != size) {
        return -1;
    }
    offset = 0x20;
    if (*(u32 *)(header + 4) != 0) {
        *(u8 **)(header + 0x20) = data + 0x20;
        offset = *(u32 *)(header + 4) + 0x20;
    }
    if (*(u32 *)(header + 8) != 0) {
        *(u8 **)(header + 0x24) = data + offset;
        offset += *(u32 *)(header + 8) * 4;
    }
    if (*(u32 *)(header + 0xc) != 0) {
        *(u8 **)(header + 0x28) = data + offset;
        offset += *(u32 *)(header + 0xc) * 8;
    }
    if (*(u32 *)(header + 0x10) != 0) {
        *(u8 **)(header + 0x2c) = data + offset;
        offset += *(u32 *)(header + 0x10) * 8;
    }
    if (offset < *(u32 *)header) {
        *(u8 **)(header + 0x30) = data + offset;
    }
    *(u8 **)(header + 0x40) = data;
    {
        u32 off;
        for (i = 0, off = 0; i < *(u32 *)(header + 8); off += 4, i++) {
            u32 rel = *(u32 *)(*(u8 **)(header + 0x24) + off);
            u8 * base = *(u8 **)(header + 0x20);
            u32 val = *(u32 *)(base + rel);
            if (val <= 0x80000000U) {
                *(u32 *)(base + rel) = val + (u32)base;
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
extern "C" {
#endif

extern char * strstr(const char *, const char *);
extern void PSMTXRotRad(void *, char, f32);
extern void PSMTXMultVec(const void *, const void *, void *);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetArray(s32, const void *, u8);

void mapObjRotate(const char * name, f32 rx, f32 ry, f32 rz);
void spline_getvalue(f32 * out, s32 n, f32 * pts, f32 * knots, f32 * tangs, f32 t);
void func_800900cc(u8 * obj, f32 * minOut, f32 * maxOut, s32 doNext);
void mapObjFlag4Off(s32 isSubstr, const char * name, u32 mask);
void mapObjFlagOff(s32 isSubstr, const char * name, u32 mask);
void mapSetPolygonVtxDesc(u8 * obj, u8 * poly);

void mapObjRotate(const char * name, f32 rx, f32 ry, f32 rz) {
    u8 * found = (u8 *)_inlineGetMapObjEarly(name);
    if (found != NULL) {
        f32 mtxX[3][4];
        f32 mtxY[3][4];
        f32 mtxZ[3][4];
        if (!(*(u32 *)found & 0x100U)) {
            PSMTXIdentity(found + 0xb8);
        }
        PSMTXRotRad(mtxX, 'x', 0.017453292f * rx);
        PSMTXRotRad(mtxY, 'y', 0.017453292f * ry);
        PSMTXRotRad(mtxZ, 'z', 0.017453292f * rz);
        PSMTXConcat(found + 0xb8, mtxZ, found + 0xb8);
        PSMTXConcat(found + 0xb8, mtxY, found + 0xb8);
        PSMTXConcat(found + 0xb8, mtxX, found + 0xb8);
        *(u32 *)found |= 0x00200100U;
    }
}

void spline_getvalue(f32 * out, s32 n, f32 * pts, f32 * knots, f32 * tangs, f32 t) {
    s32 lo, hi;
    f32 dt, h;
    f32 * p0;
    f32 * p1;
    f32 * m0;
    f32 * m1;
    if (n == 2) {
        out[0] = pts[0] + t * (pts[3] - pts[0]);
        out[1] = pts[1] + t * (pts[4] - pts[1]);
        out[2] = pts[2] + t * (pts[5] - pts[2]);
        return;
    }
    lo = 0;
    hi = n - 1;
    while (lo < hi) {
        s32 mid = (lo + hi) / 2;
        if (knots[mid] < t) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    dt = t - knots[lo];
    h = knots[lo + 1] - knots[lo];
    p0 = &pts[lo * 3];
    p1 = &pts[(lo + 1) * 3];
    m0 = &tangs[lo * 3];
    m1 = &tangs[(lo + 1) * 3];
    out[0] = p0[0] + dt * (((p1[0] - p0[0]) / h - h * (2.0f * m0[0] + m1[0])) + dt * (3.0f * m0[0] + dt * (m1[0] - m0[0]) / h));
    out[1] = p0[1] + dt * (((p1[1] - p0[1]) / h - h * (2.0f * m0[1] + m1[1])) + dt * (3.0f * m0[1] + dt * (m1[1] - m0[1]) / h));
    out[2] = p0[2] + dt * (((p1[2] - p0[2]) / h - h * (2.0f * m0[2] + m1[2])) + dt * (3.0f * m0[2] + dt * (m1[2] - m0[2]) / h));
}

void func_800900cc(u8 * obj, f32 * minOut, f32 * maxOut, s32 doNext) {
    if (*(u8 **)(obj + 0xf0) != NULL) {
        func_800900cc(*(u8 **)(obj + 0xf0), minOut, maxOut, 1);
    } else {
        f32 v[3];
        PSMTXMultVec(obj + 0x28, *(u8 **)(obj + 0xc) + 0x3c, v);
        if (minOut[0] > v[0]) minOut[0] = v[0];
        if (minOut[1] > v[1]) minOut[1] = v[1];
        if (minOut[2] > v[2]) minOut[2] = v[2];
        if (maxOut[0] < v[0]) maxOut[0] = v[0];
        if (maxOut[1] < v[1]) maxOut[1] = v[1];
        if (maxOut[2] < v[2]) maxOut[2] = v[2];
        PSMTXMultVec(obj + 0x28, *(u8 **)(obj + 0xc) + 0x48, v);
        if (minOut[0] > v[0]) minOut[0] = v[0];
        if (minOut[1] > v[1]) minOut[1] = v[1];
        if (minOut[2] > v[2]) minOut[2] = v[2];
        if (maxOut[0] < v[0]) maxOut[0] = v[0];
        if (maxOut[1] < v[1]) maxOut[1] = v[1];
        if (maxOut[2] < v[2]) maxOut[2] = v[2];
    }
    if (doNext != 0 && *(u8 **)(obj + 0xf4) != NULL) {
        func_800900cc(*(u8 **)(obj + 0xf4), minOut, maxOut, 1);
    }
}

void mapObjFlag4Off(s32 isSubstr, const char * name, u32 mask) {
    MapObj * obj = (isSubstr == 0) ? _inlineGetMapObjEarly(name) : _inlineGetMapObjSubEarly(name);
    if (obj == NULL) {
        if (isSubstr == 0) {
            _inlineMapErrorEntryEarly(0, name);
        }
        return;
    }
    *(u32 *)((u8 *)obj + 4) &= ~mask;
}

void mapObjFlagOff(s32 isSubstr, const char * name, u32 mask) {
    MapObj * obj = (isSubstr == 0) ? _inlineGetMapObjEarly(name) : _inlineGetMapObjSubEarly(name);
    if (obj == NULL) {
        if (isSubstr == 0) {
            _inlineMapErrorEntryEarly(0, name);
        }
        return;
    }
    obj->flags &= ~mask;
}

void mapSetPolygonVtxDesc(u8 * obj, u8 * poly) {
    u8 * wp = (u8 *)lbl_805adff0;
    u8 * posArr;
    u8 * nrmArr;
    u8 * entry;
    u8 * vcd = *(u8 **)(poly + 0xc);
    entry = wp + *(s32 *)(wp + 0x698) * 0x34c;
    posArr = *(u8 **)vcd + 4;
    nrmArr = *(u8 **)(vcd + 4) + 4;
    u32 mask = *(u32 *)(poly + 8);
    s32 i;
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxAttrFmt(0, 9, 1, 3, (u8)*(u32 *)(*(u8 **)(entry + *(s16 *)(obj + 0xea) * 0x1a4 + 0xb4) + 0x44));
    GXSetArray(9, posArr, 6);
    GXSetVtxDesc(10, 3);
    GXSetVtxAttrFmt(0, 10, 0, 1, 6);
    GXSetArray(10, nrmArr, 3);
    for (i = 0; i < 2; i++) {
        if (mask & (1U << (i + 2))) {
            GXSetVtxDesc(11, 3);
            GXSetVtxAttrFmt(0, 11, 1, 5, 0);
            GXSetArray(11, *(u8 **)(*(u8 **)(poly + 0xc) + i * 4 + 0xc) + 4, 4);
        }
    }
    for (i = 0; i < 8; i++) {
        if (mask & (1U << (i + 4))) {
            GXSetVtxDesc(i + 13, 3);
            GXSetVtxAttrFmt(0, i + 13, 1, 3, (u8)*(u32 *)(*(u8 **)(entry + *(s16 *)(obj + 0xea) * 0x1a4 + 0xb4) + i * 4 + 0x48));
            GXSetArray(i + 13, *(u8 **)(*(u8 **)(poly + 0xc) + i * 4 + 0x18) + 4, 4);
        }
    }
}


s32 mapSetLight(u8 *obj, void **out) {
    Vec3 pos;
    void **dst;
    s32 count = 0;
    u8 *mat;
    s32 i;
    PSMTXMultVec(obj + 0x28, obj + 0x1c, &pos);
    mat = *(u8 **)(*(u8 **)(obj + 0xc) + 0x58);
    if (mat[2] & 8U) {
        if (*(u32 *)(mat + 4) == 0) {
            count = lightGetNearObj(&pos, out, 8, 0);
        } else {
            dst = out;
            for (i = 0; i < 32; i++) {
                u8 *m = *(u8 **)(*(u8 **)(obj + 0xc) + 0x58);
                if (*(u32 *)(m + 4) & (1U << i)) {
                    u8 *wp = (u8 *)lbl_805adff0;
                    s32 cur = *(s32 *)(wp + 0x698);
                    s16 idx = *(s16 *)(obj + 0xea);
                    u8 *entry = wp + cur * 0x34c + idx * 0x1a4;
                    u8 *lightTbl = *(u8 **)(entry + 0xa8);
                    const char *name = **(const char ***)(lightTbl + i * 4 + 4);
                    u8 *lp = (u8 *)lightNameToPtr(name);
                    if (!(*(u16 *)lp & 0x8000U)) {
                        count++;
                        *dst++ = lp;
                        if (count >= 8) {
                            break;
                        }
                    }
                }
            }
            if (count < 8) {
                count += lightGetNearObj(&pos, out + count, 8 - count, 0);
            }
        }
    } else {
        if (*(u32 *)(mat + 4) != 0) {
            for (i = 0; i < 32; i++) {
                u8 *m = *(u8 **)(*(u8 **)(obj + 0xc) + 0x58);
                if (*(u32 *)(m + 4) & (1U << i)) {
                    u8 *wp = (u8 *)lbl_805adff0;
                    s32 cur = *(s32 *)(wp + 0x698);
                    s16 idx = *(s16 *)(obj + 0xea);
                    u8 *entry = wp + cur * 0x34c + idx * 0x1a4;
                    u8 *lightTbl = *(u8 **)(entry + 0xa8);
                    const char *name = **(const char ***)(lightTbl + i * 4 + 4);
                    u8 *lp = (u8 *)lightNameToPtr(name);
                    if (!(*(u16 *)lp & 0x8000U)) {
                        count++;
                        *out++ = lp;
                        if (count >= 8) {
                            break;
                        }
                    }
                }
            }
        } else {
            count = 0;
        }
    }
    return count;
}

void func_8007ee24(u8 *r, u8 *g, u8 *b, f32 val, f32 base) {
    f32 t0 = lbl_80409100[3];
    f32 t1 = lbl_80409100[4];
    f32 t2 = lbl_80409100[5];
    f32 t3 = lbl_80409100[6];
    f32 t4 = lbl_80409100[7];
    f32 mid = t0 + (t1 - t0) / 2.0f;
    if (base + t0 < val) {
        *r = 0;
        *g = 0;
        *b = 0xff;
    } else if (base + mid < val) {
        f32 ratio = (val - (base + mid)) / (t0 - mid);
        *b = (u8)(255.0f * ratio);
        *g = 0xff;
        *r = (u8)(0xff - *b);
    } else if (base + t1 < val) {
        f32 ratio = (val - (base + t1)) / (mid - t1);
        *r = 0xff;
        *g = (u8)(255.0f * ratio);
        *b = 0;
    } else if (base + t2 < val) {
        *r = 0xff;
        *g = 0;
        *b = 0;
    } else if (base + t3 < val) {
        f32 ratio = ((base + t2) - val) / (t2 - t3);
        *r = 0xff;
        *g = (u8)(255.0f * ratio);
        *b = 0;
    } else if (base + t4 < val) {
        f32 ratio = ((base + t3) - val) / (t3 - t4);
        *r = (u8)(255.0f - 255.0f * ratio);
        *g = 0xff;
        *b = 0;
        if (*r < 0x40) *r = 0x40;
    } else {
        *r = 0;
        *g = 0xff;
        *b = 0;
        if (*r < 0x40) *r = 0x40;
    }
}

void func_8007eff0(u8 *r, u8 *g, u8 *b, f32 val, f32 base) {
    f32 t0 = lbl_80409100[3];
    f32 t1 = lbl_80409100[4];
    f32 t2 = lbl_80409100[5];
    f32 t3 = lbl_80409100[6];
    f32 t4 = lbl_80409100[7];
    f32 mid = t0 + (t1 - t0) / 2.0f;
    if (base - t0 > val) {
        *r = 0;
        *g = 0;
        *b = 0xff;
    } else if (base - mid > val) {
        f32 ratio = ((base - mid) - val) / (t0 - mid);
        *b = (u8)(255.0f * ratio);
        *g = 0xff;
        *r = (u8)(0xff - *b);
    } else if (base - t1 > val) {
        f32 ratio = ((base - t1) - val) / (mid - t1);
        *r = 0xff;
        *g = (u8)(255.0f * ratio);
        *b = 0;
    } else if (base - t2 > val) {
        *r = 0xff;
        *g = 0;
        *b = 0;
    } else if (base - t3 > val) {
        f32 ratio = (val - (base - t2)) / (t2 - t3);
        *r = 0xff;
        *g = (u8)(255.0f * ratio);
        *b = 0;
    } else if (base - t4 > val) {
        f32 ratio = (val - (base - t3)) / (t3 - t4);
        *r = (u8)(255.0f - 255.0f * ratio);
        *g = 0xff;
        *b = 0;
        if (*r < 0x40) *r = 0x40;
    } else {
        *r = 0;
        *g = 0xff;
        *b = 0;
        if (*r < 0x40) *r = 0x40;
    }
}

void mapObjFlag4On(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObjEarly(name) : _inlineGetMapObjSubEarly(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntryEarly(0, name);
        }
        return;
    }
    if (!(flag & 0x80U) || *(void **)((u8 *)obj + 0x120) != NULL) {
        *(u32 *)((u8 *)obj + 4) |= flag;
    }
}

void mapObjFlagOn(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObjEarly(name) : _inlineGetMapObjSubEarly(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntryEarly(0, name);
        }
        return;
    }
    if (!(flag & 0x80U) || *(void **)((u8 *)obj + 0x120) != NULL) {
        obj->flags |= flag;
    }
}

void mapGetBoundingBox(s32 entryIdx, Vec3 *minOut, Vec3 *maxOut) {
    u8 *wp = (u8 *)lbl_805adff0;
    u8 *entry = wp + (*(s32 *)(wp + 0x698) * 0x34c + entryIdx * 0x1a4);
    Vec3 z1 = {0.0f, 0.0f, 0.0f};
    Vec3 z2 = {0.0f, 0.0f, 0.0f};
    u8 *obj;
    s32 i;
    *minOut = z1;
    *maxOut = z2;
    obj = *(u8 **)(entry + 0x184);
    for (i = 0; i < *(s32 *)(entry + 0x180); i++, obj += 0x144) {
        u8 *joint = *(u8 **)(obj + 0xc);
        Vec3 pt;
        if (joint == NULL || *(s32 *)(joint + 0x5c) == 0) {
            continue;
        }
        PSMTXMultVec(obj + 0x28, joint + 0x3c, &pt);
        if (minOut->x > pt.x) minOut->x = pt.x;
        if (minOut->y > pt.y) minOut->y = pt.y;
        if (minOut->z > pt.z) minOut->z = pt.z;
        if (maxOut->x < pt.x) maxOut->x = pt.x;
        if (maxOut->y < pt.y) maxOut->y = pt.y;
        if (maxOut->z < pt.z) maxOut->z = pt.z;
        PSMTXMultVec(obj + 0x28, *(u8 **)(obj + 0xc) + 0x48, &pt);
        if (minOut->x > pt.x) minOut->x = pt.x;
        if (minOut->y > pt.y) minOut->y = pt.y;
        if (minOut->z > pt.z) minOut->z = pt.z;
        if (maxOut->x < pt.x) maxOut->x = pt.x;
        if (maxOut->y < pt.y) maxOut->y = pt.y;
        if (maxOut->z < pt.z) maxOut->z = pt.z;
    }
}


void mapFlgOn(u8 *obj, u32 flag, s32 checkSiblings);
void mapFlgOff(u8 *obj, u32 flag, s32 checkSiblings);
void mapFlg4On(u8 *obj, u32 flag, s32 checkSiblings);
void mapFlg4Off(u8 *obj, u32 flag, s32 checkSiblings);

void mapFlgOn(u8 *obj, u32 flag, s32 checkSiblings) {
    if (!(flag & 0x80) || *(void **)(obj + 0x120) != NULL) {
        *(u32 *)obj |= flag;
    }
    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapFlgOn(*(u8 **)(obj + 0xf0), flag, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        mapFlgOn(*(u8 **)(obj + 0xf4), flag, 1);
    }
}

void mapFlgOff(u8 *obj, u32 flag, s32 checkSiblings) {
    *(u32 *)obj &= ~flag;
    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapFlgOff(*(u8 **)(obj + 0xf0), flag, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        mapFlgOff(*(u8 **)(obj + 0xf4), flag, 1);
    }
}

void mapFlg4On(u8 *obj, u32 flag, s32 checkSiblings) {
    if (!(flag & 0x80) || *(void **)(obj + 0x120) != NULL) {
        *(u32 *)(obj + 4) |= flag;
    }
    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapFlg4On(*(u8 **)(obj + 0xf0), flag, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        mapFlg4On(*(u8 **)(obj + 0xf4), flag, 1);
    }
}

void mapFlg4Off(u8 *obj, u32 flag, s32 checkSiblings) {
    *(u32 *)(obj + 4) &= ~flag;
    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapFlg4Off(*(u8 **)(obj + 0xf0), flag, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        mapFlg4Off(*(u8 **)(obj + 0xf4), flag, 1);
    }
}


extern void PSVECAdd(const Vec3 *a, const Vec3 *b, Vec3 *ab);
void mapObjGetPosSub(u8 *obj, Vec3 *outPos, s32 *outCount, s32 checkSiblings);

void mapObjGetPosSub(u8 *obj, Vec3 *outPos, s32 *outCount, s32 checkSiblings) {
    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapObjGetPosSub(*(u8 **)(obj + 0xf0), outPos, outCount, 1);
    } else {
        Vec3 pt;
        PSMTXMultVec(obj + 0x28, obj + 0x1c, &pt);
        PSVECAdd(outPos, &pt, outPos);
        (*outCount)++;
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        mapObjGetPosSub(*(u8 **)(obj + 0xf4), outPos, outCount, 1);
    }
}


typedef struct {
    u8 r, g, b, a;
} MapGXColor;

extern s32 offscreenNameToId(const char *name);

typedef struct MapDmdJoint MapDmdJoint;
MapDmdJoint *mapSearchDmdJointSub(MapDmdJoint *joint, const char *name);
void mapGetJointsSub(u8 *joint, s32 *count);
void setColor(u8 *obj, MapGXColor col, s32 checkSiblings);
void _setOffScrnId(u8 *obj, s32 id, s32 checkSiblings);
void mapGrpFlagOn(s32 isSub, const char *name, u32 flag);
void mapGrpFlagOff(s32 isSub, const char *name, u32 flag);
void mapGrpFlag4On(s32 isSub, const char *name, u32 flag);
void mapGrpFlag4Off(s32 isSub, const char *name, u32 flag);
void mapGrpSetOffScreen(const char *name, const char *offscreenName);
void mapGrpSetColor(const char *name, MapGXColor col);

static inline MapObj *_inlineGetMapObj(const char *name) {
    s32 m, n;
    u8 *entry;
    s32 j, i;
    MapObj *obj;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (name == NULL) {
        return NULL;
    }
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        m = *(s32 *)(entry + 0x180);
        for (j = 0; j < m; j++, obj++) {
            if (strcmp(*(const char **)obj->joint, name) == 0) {
                return obj;
            }
        }
    }
    return NULL;
}

static inline MapObj *_inlineGetMapObjSub(const char *name) {
    s32 m, n;
    u8 *entry;
    s32 j, i;
    MapObj *obj;
    entry = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    if (name == NULL) {
        return NULL;
    }
    n = *(s32 *)entry;
    for (i = 0; i < n; entry += 0x1a4, i++) {
        obj = *(MapObj **)(entry + 0x184);
        m = *(s32 *)(entry + 0x180);
        for (j = 0; j < m; j++, obj++) {
            if (strstr(*(const char **)obj->joint, name) != NULL) {
                return obj;
            }
        }
    }
    return NULL;
}

typedef struct MapDmdJoint {
    const char *name;
    u32 unk4;
    u32 unk8;
    struct MapDmdJoint *child;
    struct MapDmdJoint *next;
} MapDmdJoint;

MapDmdJoint *mapSearchDmdJointSub(MapDmdJoint *joint, const char *name) {
    MapDmdJoint *res;
    if (!strcmp(joint->name, name)) {
        return joint;
    }
    if (joint->child && (res = mapSearchDmdJointSub(joint->child, name)) != NULL) {
        return res;
    }
    if (joint->next && (res = mapSearchDmdJointSub(joint->next, name)) != NULL) {
        return res;
    }
    return NULL;
}

void mapGetJointsSub(u8 *joint, s32 *count) {
    (*count)++;
    if (*(u8 **)(joint + 0xc) != NULL) {
        mapGetJointsSub(*(u8 **)(joint + 0xc), count);
    }
    if (*(u8 **)(joint + 0x10) != NULL) {
        mapGetJointsSub(*(u8 **)(joint + 0x10), count);
    }
}

s32 mapGetJoints(u8 *joint);
void mapGrpClearOffScreen(const char *name, const char *offscreenName);
void mapObjGetPos(const char *name, Vec3 *outPos);

s32 mapGetJoints(u8 *joint) {
    s32 count = 0;
    if (joint != NULL) {
        count++;
        if (*(u8 **)(joint + 0xc) != NULL) {
            mapGetJointsSub(*(u8 **)(joint + 0xc), &count);
        }
    }
    return count;
}

void setColor(u8 *obj, MapGXColor col, s32 checkSiblings) {
    if (obj == NULL) return;
    *(MapGXColor *)(obj + 0x10) = col;
    *(u32 *)obj |= 0x2000;
    if (*(u8 **)(obj + 0xf0) != NULL) {
        setColor(*(u8 **)(obj + 0xf0), col, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        setColor(*(u8 **)(obj + 0xf4), col, 1);
    }
}

void _setOffScrnId(u8 *obj, s32 id, s32 checkSiblings) {
    *(s16 *)(obj + 0xe8) = (s16)id;
    if (*(u8 **)(obj + 0xf0) != NULL) {
        _setOffScrnId(*(u8 **)(obj + 0xf0), id, 1);
    }
    if (checkSiblings && *(u8 **)(obj + 0xf4) != NULL) {
        _setOffScrnId(*(u8 **)(obj + 0xf4), id, 1);
    }
}

static inline void _inlineMapErrorEntry(s32 code, const char *msg) {
    lbl_8050c2d0[lbl_805ae874].code = code;
    strncpy(lbl_8050c2d0[lbl_805ae874].msg, msg, 0x1f);
    strncpy(lbl_8050c2d0[lbl_805ae874].mapName, (const char *)(gp + 0x44), 7);
    lbl_805ae870 = 1;
    lbl_805ae874 = (lbl_805ae874 + 1) % 32;
}

void mapGrpFlagOn(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObj(name) : _inlineGetMapObjSub(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntry(0, name);
        }
        return;
    }
    mapFlgOn((u8 *)obj, flag, 0);
}

void mapGrpFlagOff(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObj(name) : _inlineGetMapObjSub(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntry(0, name);
        }
        return;
    }
    mapFlgOff((u8 *)obj, flag, 0);
}

void mapGrpFlag4On(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObj(name) : _inlineGetMapObjSub(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntry(0, name);
        }
        return;
    }
    mapFlg4On((u8 *)obj, flag, 0);
}

void mapGrpFlag4Off(s32 isSub, const char *name, u32 flag) {
    MapObj *obj = (isSub == 0) ? _inlineGetMapObj(name) : _inlineGetMapObjSub(name);
    if (obj == NULL) {
        if (isSub == 0) {
            _inlineMapErrorEntry(0, name);
        }
        return;
    }
    mapFlg4Off((u8 *)obj, flag, 0);
}

void mapGrpSetOffScreen(const char *name, const char *offscreenName) {
    MapObj *obj = _inlineGetMapObj(name);
    s32 id = offscreenNameToId(offscreenName);
    if (obj == NULL) {
        _inlineMapErrorEntry(0, name);
        return;
    }
    if (obj->flags & 0x10) {
        obj->offscreenId = (s16)id;
    } else {
        _setOffScrnId((u8 *)obj, id, 0);
    }
}

extern const char lbl_80328e0c[];
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);
void mapGrpClearOffScreen(const char *name, const char *offscreenName) {
    MapObj *obj = _inlineGetMapObj(name);
    s32 id = offscreenNameToId(offscreenName);
    if (obj == NULL) {
        _inlineMapErrorEntry(0, name);
        return;
    }
    if (!((obj->offscreenId == id || obj->offscreenId == -1) ? 1 : 0)) {
        __assert2(lbl_80328e0c, 0x174c, lbl_80328e0c + 0x24a, lbl_80328e0c + 0x279, name, offscreenName);
    }
    if (obj->flags & 0x10) {
        obj->offscreenId = -1;
    } else {
        _setOffScrnId((u8 *)obj, -1, 0);
    }
}

void mapGrpSetColor(const char *name, MapGXColor col) {
    MapObj *obj = _inlineGetMapObj(name);
    setColor((u8 *)obj, col, 0);
}

extern void PSVECScale(const Vec3 *src, Vec3 *dst, f32 scale);




void _mapDispMapGrp(s32 a, MapObj *obj);
void mapDispMapGrp(s32 a, MapObj *obj);
void mapDispMapGrp_off(s32 a, MapObj *obj);
void _mapDispMapGrp_NoMaterial(s32 a, MapObj *obj);
void mapDispMapGrp_bbox(s32 a, MapObj *obj);

void _mapDispMapGrp(s32 a, MapObj *obj) {
    _mapDispMapObj(a, obj);
    if (*(MapObj **)((u8 *)obj + 0xf0) != NULL) {
        _mapDispMapGrp(a, *(MapObj **)((u8 *)obj + 0xf0));
    }
    if (obj->flags & 0x20) {
        MapObj *sib = *(MapObj **)((u8 *)obj + 0xf4);
        while (sib != NULL) {
            if (sib->flags & 0x20) {
                _mapDispMapGrp(a, sib);
                break;
            }
            sib = *(MapObj **)((u8 *)sib + 0xf4);
        }
    }
}

void mapDispMapGrp(s32 a, MapObj *obj) {
    _mapDispMapGrp(a, obj);
}

void mapDispMapGrp_off(s32 a, MapObj *obj) {
    u16 left, top, right, bottom;
    if (obj->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        _mapDispMapGrp(a, obj);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(obj->offscreenId, left, top, right, bottom);
    }
}

void _mapDispMapGrp_NoMaterial(s32 a, MapObj *obj) {
    _mapDispMapObj_NoMaterial(a, obj);
    if (*(MapObj **)((u8 *)obj + 0xf0) != NULL) {
        _mapDispMapGrp_NoMaterial(a, *(MapObj **)((u8 *)obj + 0xf0));
    }
    if ((obj->flags & 0x20) && *(MapObj **)((u8 *)obj + 0xf4) != NULL) {
        _mapDispMapGrp_NoMaterial(a, *(MapObj **)((u8 *)obj + 0xf4));
    }
}

void mapDispMapGrp_bbox(s32 a, MapObj *obj) {
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapGrp_NoMaterial(a, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&obj->bbox[0], &obj->bbox[1], &obj->bbox[2], &obj->bbox[3]);
}

static inline void MAP_GX_POS3F(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}

extern void GXCallDisplayList(void *list, u32 nbytes);
extern void GXSetLineWidth(u8 width, s32 texOffsets);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);

void func_8008b4c8(u8 *obj, u8 *mesh);
void func_8008b4c8(u8 *obj, u8 *mesh) {
    if (*(u8 *)(obj + 0x18) != 0) {
        u8 *dl = mesh;
        s32 i;
        for (i = 0; i < *(s32 *)(mesh + 4); i++) {
            GXCallDisplayList(*(void **)(dl + 0x10), *(u32 *)(dl + 0x14));
            dl += 8;
        }
    }
    if (*(u8 *)(obj + 0x1a) != 0 && (*(u32 *)(obj + 4) & 0x10) == 0) {
            GXSetNumChans(1);
        GXSetChanMatColor(4, (MapColor){((u8 *)lbl_80409100)[0], ((u8 *)lbl_80409100)[1], ((u8 *)lbl_80409100)[2], *(u8 *)(obj + 0x1a)});
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetLineWidth(((u8 *)lbl_80409100)[4], 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);

        u8 *joint = *(u8 **)(obj + 0xc);
        {
            Vec3 *maxV = (Vec3 *)(joint + 0x3c);
            Vec3 *minV = (Vec3 *)(joint + 0x48);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);
            MAP_GX_POS3F(maxV->x, minV->y, minV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, minV->z);
            MAP_GX_POS3F(minV->x, maxV->y, minV->z);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(minV->x, minV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, minV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(minV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(minV->x, minV->y, maxV->z);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);
            MAP_GX_POS3F(minV->x, minV->y, maxV->z);
            MAP_GX_POS3F(minV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(minV->x, maxV->y, minV->z);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(maxV->x, minV->y, minV->z);
            MAP_GX_POS3F(maxV->x, minV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, minV->z);
            MAP_GX_POS3F(maxV->x, minV->y, minV->z);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);
            MAP_GX_POS3F(minV->x, minV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, minV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, minV->y, minV->z);
            MAP_GX_POS3F(minV->x, minV->y, minV->z);

            GXBegin(0xb0, 0, 5);
            MAP_GX_POS3F(minV->x, maxV->y, minV->z);
            MAP_GX_POS3F(minV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, maxV->z);
            MAP_GX_POS3F(maxV->x, maxV->y, minV->z);
            MAP_GX_POS3F(minV->x, maxV->y, minV->z);
        }
    }
}


extern void func_8007ee24(u8 *r, u8 *g, u8 *b, f32 a, f32 c);
extern void func_8007eff0(u8 *r, u8 *g, u8 *b, f32 a, f32 c);

void func_8007ecc4(u8 *r, u8 *g, u8 *b, f32 a, f32 c);
void func_8007ecc4(u8 *r, u8 *g, u8 *b, f32 a, f32 c) {
    u8 *cam = (u8 *)camGetPtr(5);
    if (*(f32 *)(cam + 0x74) <= 0.0f) {
        func_8007ee24(r, g, b, a, c);
    } else {
        func_8007eff0(r, g, b, a, c);
    }
    *r = (u8)(s32)((f32)*r * *(f32 *)(cam + 0xe8) + 255.0f * *(f32 *)(cam + 0xec));
    *g = (u8)(s32)((f32)*g * *(f32 *)(cam + 0xe8));
    *b = (u8)(s32)((f32)*b * *(f32 *)(cam + 0xe8));
}


extern u8 *camGetCurPtr(void);
extern s32 lbl_804091c0[2][5];
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, MapColor color);

void mapSetMaterialFog(void);
void mapSetMaterialFog(void) {
    u8 *cam = camGetCurPtr();
    s32 isOrtho = (*(s32 *)(cam + 0x158) == 1);
    u8 *mw = (u8 *)lbl_805adff0;
    u8 *entry = mw + *(s32 *)(mw + 0x698) * 0x34c;
    f32 startZ, endZ;
    MapColor col;

    if (!(*(u16 *)(entry + 4) & 1)) {
        MapColor defCol = {0xff, 0xff, 0xff, 0xff};
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, defCol);
        return;
    }

    if (*(s32 *)(entry + 0x24) != 0 && *(s32 *)(entry + 0x38) == 0) {
        startZ = *(f32 *)(entry + 0x2c) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(cam + 0x194) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(entry + 0x30) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(cam + 0x194) * *(f32 *)(cam + 0xec);
        col = *(MapColor *)(entry + 0x34);
    } else if (*(s32 *)(entry + 0x24) == 0 && *(s32 *)(entry + 0x38) != 0) {
        startZ = *(f32 *)(cam + 0x194) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(entry + 0x40) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(cam + 0x194) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(entry + 0x44) * *(f32 *)(cam + 0xec);
        col = *(MapColor *)(entry + 0x48);
    } else {
        startZ = *(f32 *)(entry + 0x2c) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(entry + 0x40) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(entry + 0x30) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(entry + 0x44) * *(f32 *)(cam + 0xec);
        col.r = (u8)(*(u8 *)(entry + 0x34) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(entry + 0x48) * *(f32 *)(cam + 0xec));
        col.g = (u8)(*(u8 *)(entry + 0x35) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(entry + 0x49) * *(f32 *)(cam + 0xec));
        col.b = (u8)(*(u8 *)(entry + 0x36) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(entry + 0x4a) * *(f32 *)(cam + 0xec));
    }

    GXSetFog(lbl_804091c0[isOrtho][*(s32 *)(entry + 0x28)], startZ, endZ, *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194), col);
}


extern void GXSetTevKColor(s32 id, MapColor color);
extern void GXSetTevColor(s32 id, MapColor color);
void mapSetMaterialLastStageBlend(u32 flags, u32 flags2, MapColor c1, MapColor c2, u8 alpha, u8 tevAlpha, u8 unused3);

void mapSetMaterialLastStageBlend(u32 flags, u32 flags2, MapColor c1, MapColor c2, u8 alpha, u8 tevAlpha, u8 unused3) {
    (void)unused3;
    u8 *base = (u8 *)lbl_805adff0;
    u8 *entry = base + *(s32 *)(base + 0x698) * 0x34c;
    MapColor col = {0xff, 0xff, 0xff, 0xff};
    MapColor tevCol;

    if (flags & 0x2000) {
        col.r = (u8)((col.r * c1.r) / 255);
        col.g = (u8)((col.g * c1.g) / 255);
        col.b = (u8)((col.b * c1.b) / 255);
        col.a = (u8)((col.a * c1.a) / 255);
    }

    if ((*(u16 *)(entry + 4) & 2) && !(flags & 0x20000000)) {
        col.r = (u8)((col.r * entry[0x1a]) / 255);
        col.g = (u8)((col.g * entry[0x1b]) / 255);
        col.b = (u8)((col.b * entry[0x1c]) / 255);
        col.a = (u8)((col.a * entry[0x1d]) / 255);
    }

    if ((*(u16 *)(entry + 4) & 4) && !(flags & 0x40000000)) {
        col.r = (u8)((col.r * entry[0x1e]) / 255);
        col.g = (u8)((col.g * entry[0x1f]) / 255);
        col.b = (u8)((col.b * entry[0x20]) / 255);
        col.a = (u8)((col.a * entry[0x21]) / 255);
    }

    if (flags2 & 0x1000) {
        col.r = (u8)((col.r * c2.r) / 255);
        col.g = (u8)((col.g * c2.g) / 255);
        col.b = (u8)((col.b * c2.b) / 255);
        col.a = (u8)((col.a * c2.a) / 255);
    }

    col.a = (u8)((col.a * alpha) / 255);
    GXSetTevKColor(0, col);

    tevCol.r = ((u8 *)lbl_80409100)[5];
    tevCol.g = ((u8 *)lbl_80409100)[6];
    tevCol.b = ((u8 *)lbl_80409100)[7];
    tevCol.a = tevAlpha;
    GXSetTevColor(1, tevCol);

    if ((*(u16 *)(entry + 4) & 8) && !(flags & 0x10000000)) {
        GXSetTevColor(1, *(MapColor *)(entry + 0x16));
    }
}


extern void *memset(void *dst, s32 val, u32 n);
void mapInit(void);

void mapInit(void) {
    s32 i, j, k;
    memset(lbl_805adff0, 0, 0x6ac);
    for (i = 0; i < 2; i++) {
        u8 *work = (u8 *)lbl_805adff0 + i * 0x34c;
        for (j = 0; j < 2; j++, work += 0x1a4) {
            Vec3 minV = {-1000.0f, -1000.0f, -1000.0f};
            Vec3 maxV = {1000.0f, 1000.0f, 1000.0f};
            u8 *p = work;
            for (k = 0; k < 2; k++, p += 0x60) {
                Vec3 v0 = {maxV.x, maxV.y, maxV.z};
                Vec3 v1 = {minV.x, maxV.y, maxV.z};
                Vec3 v2 = {maxV.x, minV.y, maxV.z};
                Vec3 v3 = {maxV.x, maxV.y, minV.z};
                Vec3 v4 = {minV.x, minV.y, maxV.z};
                Vec3 v5 = {maxV.x, minV.y, minV.z};
                Vec3 v6 = {minV.x, maxV.y, minV.z};
                Vec3 v7 = {minV.x, minV.y, minV.z};
                *(Vec3 *)(p + 0xc0) = v0;
                *(Vec3 *)(p + 0xcc) = v1;
                *(Vec3 *)(p + 0xd8) = v2;
                *(Vec3 *)(p + 0xe4) = v3;
                *(Vec3 *)(p + 0xf0) = v4;
                *(Vec3 *)(p + 0xfc) = v5;
                *(Vec3 *)(p + 0x108) = v6;
                *(Vec3 *)(p + 0x114) = v7;
            }
        }
    }
}


void func_80090270(const char *name, Vec3 *minOut, Vec3 *maxOut);

void func_80090270(const char *name, Vec3 *minOut, Vec3 *maxOut) {
    u8 * found;
    u8 * obj;
    s32 i, j;
    u8 * work = (u8 *)lbl_805adff0 + *(s32 *)((u8 *)lbl_805adff0 + 0x698) * 0x34c;

    if (name == NULL) {
        found = NULL;
    } else {
        s32 nEntries = *(s32 *)work;
        for (i = 0; i < nEntries; work += 0x1a4, i++) {
            obj = *(u8 **)(work + 0x184);
            j = 0;
            {
                s32 nObjs = *(s32 *)(work + 0x180);
                for (; j < nObjs; j++, obj += 0x144) {
                if (strcmp(**(const char ***)(obj + 0xc), name) == 0) {
                    found = obj;
                    goto done;
                }
            }
            }
        }
        found = NULL;
    }
done:
    {
        Vec3 vMin = {100000.0f, 100000.0f, 100000.0f};
        *minOut = vMin;
    }
    {
        Vec3 vMax = {-100000.0f, -100000.0f, -100000.0f};
        *maxOut = vMax;
    }
    if (found == NULL) {
        Vec3 z0 = {0.0f, 0.0f, 0.0f};
        Vec3 z1 = {0.0f, 0.0f, 0.0f};
        *minOut = z0;
        *maxOut = z1;
    } else {
        func_800900cc(found, (f32 *)minOut, (f32 *)maxOut, 0);
    }
}

extern u8 *camGetCurPtr(void);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, MapColor color);
extern s32 lbl_804091c0[2][5];
void mapSetMaterialFogMapObj(u8 *obj);

void mapSetMaterialFogMapObj(u8 *obj) {
    u8 * cam = camGetCurPtr();
    s32 isOrtho = (*(s32 *)(cam + 0x158) == 1);
    u8 * work = (u8 *)lbl_805adff0 + *(s32 *)((u8 *)lbl_805adff0 + 0x698) * 0x34c;
    f32 startZ;
    f32 endZ;
    MapColor col;

    if (!(*(u16 *)(work + 4) & 1U) || (*(u32 *)obj & 0x80000U)) {
        MapColor white = {0xff, 0xff, 0xff, 0xff};
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, white);
        return;
    }
    if (*(s32 *)(work + 0x24) != 0 && *(s32 *)(work + 0x38) == 0) {
        startZ = *(f32 *)(work + 0x2c) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(cam + 0x194) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(work + 0x30) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(cam + 0x194) * *(f32 *)(cam + 0xec);
        col = *(MapColor *)(work + 0x34);
    } else if (*(s32 *)(work + 0x24) == 0 && *(s32 *)(work + 0x38) != 0) {
        startZ = *(f32 *)(cam + 0x194) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(work + 0x40) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(cam + 0x194) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(work + 0x44) * *(f32 *)(cam + 0xec);
        col = *(MapColor *)(work + 0x48);
    } else {
        startZ = *(f32 *)(work + 0x2c) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(work + 0x40) * *(f32 *)(cam + 0xec);
        endZ = *(f32 *)(work + 0x30) * (1.0f - *(f32 *)(cam + 0xec)) + *(f32 *)(work + 0x44) * *(f32 *)(cam + 0xec);
        col.r = (u8)(*(u8 *)(work + 0x34) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(work + 0x48) * *(f32 *)(cam + 0xec));
        col.g = (u8)(*(u8 *)(work + 0x35) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(work + 0x49) * *(f32 *)(cam + 0xec));
        col.b = (u8)(*(u8 *)(work + 0x36) * (1.0f - *(f32 *)(cam + 0xec)) + *(u8 *)(work + 0x4a) * *(f32 *)(cam + 0xec));
    }
    GXSetFog(lbl_804091c0[isOrtho][*(s32 *)(work + 0x28)], startZ, endZ, *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194), col);
}


typedef struct MapAnimCh {
    f32 val;
    f32 inTan;
    f32 outTan;
    s32 isStep;
    f32 pad;
} MapAnimCh;

void func_80084274(u8 *dst, u8 *anim, u8 *track);
void func_80083eb4(u8 *dst, u8 *anim, u8 *track);
void func_80084098(u8 *dst, u8 *anim, u8 *track);

void func_80084274(u8 *dst, u8 *anim, u8 *track) {
    f32 t = *(f32 *)(anim + 0x10);
    s32 nKeys;
    s32 i;
    u8 *k1;

    if (*(u16 *)anim & 8) {
        t = *(f32 *)(track + (*(s32 *)(track + 4) - 1) * 0x68 + 8) - t;
    }
    nKeys = *(s32 *)(track + 4);
    k1 = track + 0x70;
    for (i = 1; i < nKeys; i++, k1 += 0x68) {
        u8 *k0 = track + (i - 1) * 0x68 + 8;
        if (t <= *(f32 *)k1 || i == nKeys - 1) {
            f32 vals[5];
            s32 j;
            u8 *p0 = k0;
            u8 *p1 = k1;
            if (t > *(f32 *)k1) {
                t = *(f32 *)k1;
            }
            for (j = 0; j < 5; j++, p0 += 0x14, p1 += 0x14) {
                if (*(s32 *)(p0 + 0x14) != 0) {
                    vals[j] = *(f32 *)(p0 + 4);
                } else {
                    f32 dt = *(f32 *)k1 - *(f32 *)k0;
                    f32 u = (t - *(f32 *)k0) / (dt == 0.0f ? 1e-8f : dt);
                    f32 u2 = u * u;
                    f32 u3 = u2 * u;
                    f32 h00 = 1.0f + (2.0f * u3 - 3.0f * u2);
                    f32 h10 = u + (u3 - 2.0f * u2);
                    f32 h01 = -2.0f * u3 + 3.0f * u2;
                    f32 h11 = u3 - u2;
                    vals[j] = *(f32 *)(p0 + 4) * h00 + *(f32 *)(p0 + 0xc) * (dt * h10) + *(f32 *)(p1 + 4) * h01 + *(f32 *)(p1 + 8) * (dt * h11);
                }
            }
            *(u8 *)(dst + 0x48) = (u8)(255.0f * vals[0]);
            *(u8 *)(dst + 0x49) = (u8)(255.0f * vals[1]);
            *(u8 *)(dst + 0x4a) = (u8)(255.0f * vals[2]);
            *(u8 *)(dst + 0x4b) = 0xff;
            *(f32 *)(dst + 0x4c) = vals[4];
            *(f32 *)(dst + 0x50) = vals[3];
            break;
        }
    }
}

void func_80083eb4(u8 *dst, u8 *anim, u8 *track) {
    f32 t = *(f32 *)(anim + 0x10);
    s32 nKeys;
    s32 i;
    u8 *k1;

    if (*(u16 *)anim & 8) {
        t = *(f32 *)(track + (*(s32 *)(track + 0x10) - 1) * 0x68 + 0x14) - t;
    }
    nKeys = *(s32 *)(track + 0x10);
    k1 = track + 0x7c;
    for (i = 1; i < nKeys; i++, k1 += 0x68) {
        u8 *k0 = track + (i - 1) * 0x68 + 0x14;
        if (t <= *(f32 *)k1 || i == nKeys - 1) {
            s32 j;
            u8 *p0 = k0;
            u8 *p1 = k1;
            if (t > *(f32 *)k1) {
                t = *(f32 *)k1;
            }
            for (j = 0; j < 5; j++, p0 += 0x14, p1 += 0x14) {
                if (*(s32 *)(p0 + 0x14) != 0) {
                    *(f32 *)(dst + *(s32 *)(track + 4) * 0x1c + j * 4 + 0x2c) = *(f32 *)(p0 + 4);
                } else {
                    f32 dt = *(f32 *)k1 - *(f32 *)k0;
                    f32 u = (t - *(f32 *)k0) / (dt == 0.0f ? 1e-8f : dt);
                    f32 u2 = u * u;
                    f32 u3 = u2 * u;
                    f32 h00 = 1.0f + (2.0f * u3 - 3.0f * u2);
                    f32 h10 = u + (u3 - 2.0f * u2);
                    f32 h01 = -2.0f * u3 + 3.0f * u2;
                    f32 h11 = u3 - u2;
                    *(f32 *)(dst + *(s32 *)(track + 4) * 0x1c + j * 4 + 0x2c) = *(f32 *)(p0 + 4) * h00 + *(f32 *)(p0 + 0xc) * (dt * h10) + *(f32 *)(p1 + 4) * h01 + *(f32 *)(p1 + 8) * (dt * h11);
                }
            }
            *(f32 *)(dst + *(s32 *)(track + 4) * 0x1c + 0x40) = *(f32 *)(track + 8);
            *(f32 *)(dst + *(s32 *)(track + 4) * 0x1c + 0x44) = *(f32 *)(track + 0xc);
            break;
        }
    }
}

void func_80084098(u8 *dst, u8 *anim, u8 *track) {
    f32 t = *(f32 *)(anim + 0x10);
    s32 nKeys;
    s32 i;
    u8 *k1;

    if (*(u16 *)anim & 8) {
        t = *(f32 *)(track + (*(s32 *)(track + 4) - 1) * 0xb8 + 8) - t;
    }
    nKeys = *(s32 *)(track + 4);
    k1 = track + 0xc0;
    for (i = 1; i < nKeys; i++, k1 += 0xb8) {
        u8 *k0 = track + (i - 1) * 0xb8 + 8;
        if (t <= *(f32 *)k1 || i == nKeys - 1) {
            f32 vals[9];
            s32 j;
            u8 *p0 = k0;
            u8 *p1 = k1;
            if (t > *(f32 *)k1) {
                t = *(f32 *)k1;
            }
            for (j = 0; j < 9; j++, p0 += 0x14, p1 += 0x14) {
                if (*(s32 *)(p0 + 0x14) != 0) {
                    vals[j] = *(f32 *)(p0 + 4);
                } else {
                    f32 dt = *(f32 *)k1 - *(f32 *)k0;
                    f32 u = (t - *(f32 *)k0) / (dt == 0.0f ? 1e-8f : dt);
                    f32 u2 = u * u;
                    f32 u3 = u2 * u;
                    f32 h00 = 1.0f + (2.0f * u3 - 3.0f * u2);
                    f32 h10 = u + (u3 - 2.0f * u2);
                    f32 h01 = -2.0f * u3 + 3.0f * u2;
                    f32 h11 = u3 - u2;
                    vals[j] = *(f32 *)(p0 + 4) * h00 + *(f32 *)(p0 + 0xc) * (dt * h10) + *(f32 *)(p1 + 4) * h01 + *(f32 *)(p1 + 8) * (dt * h11);
                }
            }
            *(f32 *)(dst + 0x24) = 10.0f * vals[0];
            *(f32 *)(dst + 0x28) = 10.0f * vals[1];
            *(f32 *)(dst + 0x2c) = 10.0f * vals[2];
            *(f32 *)(dst + 0x30) = vals[3];
            *(f32 *)(dst + 0x34) = vals[4];
            *(f32 *)(dst + 0x38) = vals[5];
            break;
        }
    }
}


extern void *__memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void *ptr);
extern f64 sqrt(f64 x);

void spline_maketable(s32 n, Vec3 *pts, f32 *t, Vec3 *d2);
void spline_maketable(s32 n, Vec3 *pts, f32 *t, Vec3 *d2) {
    f32 *h;
    Vec3 *d;
    s32 i;
    s32 last;
    f32 dx, dy, dz;
    f32 ax, ay, az;

    h = (f32 *)__memAlloc(1, n * sizeof(f32));
    d = (Vec3 *)__memAlloc(1, n * sizeof(Vec3));
    t[0] = 0.0f;
    for (i = 1; i < n; i++) {
        dx = pts[i].x - pts[i - 1].x;
        dy = pts[i].y - pts[i - 1].y;
        dz = pts[i].z - pts[i - 1].z;
        t[i] = t[i - 1] + (f32)sqrt(dx * dx + dy * dy + dz * dz);
    }
    for (i = 1; i < n; i++) {
        t[i] /= t[last = n - 1];
    }
    last = n - 1;
    d2[0].x = 0.0f;
    d2[0].y = 0.0f;
    d2[0].z = 0.0f;
    d2[last].x = 0.0f;
    d2[last].y = 0.0f;
    d2[last].z = 0.0f;
    for (i = 0; i < last; i++) {
        h[i] = t[i + 1] - t[i];
        if (h[i] == 0.0f) {
            h[i] = 0.0001f;
        }
        d[i + 1].x = (pts[i + 1].x - pts[i].x) / h[i];
        d[i + 1].y = (pts[i + 1].y - pts[i].y) / h[i];
        d[i + 1].z = (pts[i + 1].z - pts[i].z) / h[i];
    }
    d2[1].x = d[2].x - d[1].x;
    d2[1].y = d[2].y - d[1].y;
    d2[1].z = d[2].z - d[1].z;
    d[1].x = 2.0f * (t[2] - t[0]);
    d[1].y = 2.0f * (t[2] - t[0]);
    d[1].z = 2.0f * (t[2] - t[0]);
    for (i = 1; i < n - 2; i++) {
        ax = h[i] / d[i].x;
        ay = h[i] / d[i].y;
        az = h[i] / d[i].z;
        d2[i + 1].x = (d[i + 2].x - d[i + 1].x) - ax * d2[i].x;
        d2[i + 1].y = (d[i + 2].y - d[i + 1].y) - ay * d2[i].y;
        d2[i + 1].z = (d[i + 2].z - d[i + 1].z) - az * d2[i].z;
        d[i + 1].x = 2.0f * (t[i + 2] - t[i]) - ax * h[i];
        d[i + 1].y = 2.0f * (t[i + 2] - t[i]) - ay * h[i];
        d[i + 1].z = 2.0f * (t[i + 2] - t[i]) - az * h[i];
    }
    i = n - 2;
    d2[i].x -= h[i] * d2[last].x;
    d2[i].y -= h[i] * d2[last].y;
    d2[i].z -= h[i] * d2[last].z;
    for (i = n - 2; i > 0; i--) {
        d2[i].x = (d2[i].x - h[i] * d2[i + 1].x) / d[i].x;
        d2[i].y = (d2[i].y - h[i] * d2[i + 1].y) / d[i].y;
        d2[i].z = (d2[i].z - h[i] * d2[i + 1].z) / d[i].z;
    }
    __memFree(1, d);
    __memFree(1, h);
}


extern void *TPLGet(void *tpl, s32 idx);
u8 *_mapEnt(u8 *joint, u8 *parent, const void *mtx, s32 isSub);

void mapBuildTexture(u8 *obj, void *tpl, u32 *texNames);
u8 *mapEntrySub(u8 *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 isSub);
void mapPlayAnimationLv(const char *name, s32 mode, s32 level);
void mapCalcAnimMatrix(f32 dst[3][4], const f32 baseMtx[3][4], u8 *anmObj, u8 *track);
void mapMain(void);

#define MAP_TICKS_TO_MSEC(t) ((s64)(t) / ((*(u32 *)0x800000f8 >> 2) / 1000))

void mapBuildTexture(u8 *obj, void *tpl, u32 *texNames) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); i++) {
        u8 *mat = *(u8 **)(*(u8 **)(obj + 0xc) + 0x60 + i * 8);
        for (j = 0; j < mat[0xb]; j++) {
            u8 *texRef = *(u8 **)(mat + 0xc + j * 4);
            const char *name = *(const char **)(*(u8 **)texRef);
            s32 count = (s32)texNames[0];
            s32 found = -1;
            for (k = 0; k < count; k++) {
                if (strcmp((const char *)texNames[1 + k], name) == 0) {
                    found = k;
                    break;
                }
            }
            if (found == -1) {
                found = 0;
            }
            {
                u8 **tplEntry = (u8 **)TPLGet(tpl, found);
                u8 *texData = *(u8 **)texRef;
                *(u32 *)(texData + 0xc) = *(u32 *)(tplEntry[0] + 8);
                *(u16 *)(texData + 8) = *(u16 *)(tplEntry[0] + 2);
                *(u16 *)(texData + 0xa) = *(u16 *)(tplEntry[0] + 0);
                switch (*(u32 *)(tplEntry[0] + 4)) {
                    case 4:
                        texData[4] = 0;
                        break;
                    case 5:
                        texData[4] = 1;
                        break;
                    case 6:
                        texData[4] = 2;
                        break;
                    case 0xe:
                        texData[4] = 3;
                        break;
                    case 0:
                        texData[4] = 4;
                        break;
                    case 1:
                        texData[4] = 5;
                        break;
                    case 2:
                        texData[4] = 6;
                        break;
                    case 3:
                        texData[4] = 7;
                        break;
                    case 8:
                        texData[4] = 8;
                        break;
                    case 9:
                        texData[4] = 9;
                        break;
                    case 0xa:
                        texData[4] = 10;
                        break;
                }
            }
        }
    }

    if (*(u8 **)(obj + 0xf0) != NULL) {
        mapBuildTexture(*(u8 **)(obj + 0xf0), tpl, texNames);
    }
    if (*(u8 **)(obj + 0xf4) != NULL) {
        mapBuildTexture(*(u8 **)(obj + 0xf4), tpl, texNames);
    }
}

u8 *mapEntrySub(u8 *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 isSub) {
    u8 *obj = _mapEnt(joint, parent, mtx, isSub);
    if (*(u8 **)(joint + 0xc) != NULL) {
        *(u8 **)(obj + 0xf0) = mapEntrySub(*(u8 **)(joint + 0xc), obj, obj + 0x28, 0, isSub);
    }
    if (noSiblings == 0) {
        if (*(u8 **)(joint + 0x10) != NULL) {
            *(u8 **)(obj + 0xf4) = mapEntrySub(*(u8 **)(joint + 0x10), parent, mtx, 0, isSub);
        }
    }
    return obj;
}

void mapPlayAnimationLv(const char *name, s32 mode, s32 level) {
    u8 *base = (u8 *)lbl_805adff0 + *(s32 *)((u8 *)lbl_805adff0 + 0x698) * 0x34c;
    s32 numEntries = *(s32 *)base;
    s32 numAnms;
    u8 *entry = base;
    s32 j;
    s32 i;
    s32 found;
    u8 *anm;
    s64 curTime;

    anm = NULL;
    found = 0;
    for (i = 0; i < numEntries; i++) {
        anm = *(u8 **)(entry + 0x194);
        numAnms = *(s32 *)(entry + 0x190);
        for (j = 0; j < numAnms; j++, anm += 0x28) {
            if (strcmp(*(const char **)(*(u8 **)(anm + 0x18)), name) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
        entry += 0x1a4;
    }

    if (!found) {
        return;
    }

    *(u16 *)anm = 0;
    switch (level) {
        case 0:
            break;
        case 1:
            *(u16 *)anm |= 0x100;
            break;
        case 2:
            *(u16 *)anm |= 0x200;
            break;
        case 3:
            *(u16 *)anm |= 0x400;
            break;
        case 4:
            *(u16 *)anm |= 0x800;
            break;
    }

    if (*(u16 *)anm & 0x100) {
        curTime = *(s64 *)(gp + 0x118);
    } else if (*(u16 *)anm & 0x200) {
        curTime = *(s64 *)(gp + 0x120);
    } else if (*(u16 *)anm & 0x400) {
        curTime = *(s64 *)(gp + 0x128);
    } else if (*(u16 *)anm & 0x800) {
        curTime = *(s64 *)(gp + 0x130);
    } else {
        curTime = *(s64 *)(gp + 0xf8);
    }

    *(s64 *)(anm + 8) = MAP_TICKS_TO_MSEC(curTime);
    *(f32 *)(anm + 0x10) = 0.0f;
    *(f32 *)(anm + 0x14) = 1.0f;
    *(u16 *)anm |= 1;

    if (mode == 1) {
        *(u16 *)anm |= 4;
    }
    if (mode == 2) {
        u8 *data = *(u8 **)(anm + 0x18);
        *(s64 *)(anm + 8) -= (u64)((1000.0f * *(f32 *)(data + 8)) / 60.0f);
    }
    if (mode >= 10) {
        *(u16 *)anm |= 8;
    }
}

#pragma dont_inline on
void mapCalcAnimMatrix(f32 dst[3][4], const f32 baseMtx[3][4], u8 *anmObj, u8 *track) {
    f32 frame = *(f32 *)(anmObj + 0x10);
    s32 numKeys;
    s32 i;
    f32 vals[9];

    if (*(u16 *)anmObj & 8) {
        s32 n = *(s32 *)(track + 0x58);
        frame = *(f32 *)(track + 0x5c + (n - 1) * 0x1a8) - frame;
    }

    numKeys = *(s32 *)(track + 0x58);
    for (i = 1; i < numKeys; i++) {
        u8 *k0 = track + 0x5c + (i - 1) * 0x1a8;
        u8 *k1 = track + 0x5c + i * 0x1a8;
        if (frame <= *(f32 *)k1 || i == numKeys - 1) {
            s32 ch;
            f32 tx, ty, tz;
            f32 rx, ry, rz;
            f32 sx, sy, sz;
            f32 mTrans[3][4];
            f32 mScale[3][4];
            f32 mRotX[3][4];
            f32 mRotY[3][4];
            f32 mRotZ[3][4];
            f32 mAcc[3][4];

            if (frame > *(f32 *)k1) {
                frame = *(f32 *)k1;
            }

            for (ch = 0; ch < 9; ch++) {
                u8 *c0 = k0 + ch * 0x14;
                u8 *c1 = k1 + ch * 0x14;
                if (*(s32 *)(c0 + 0x14) != 0) {
                    vals[ch] = *(f32 *)(c0 + 4);
                } else {
                    f32 dt = *(f32 *)k1 - *(f32 *)k0;
                    f32 t = (frame - *(f32 *)k0) / (dt == 0.0f ? 1e-8f : dt);
                    f32 t2 = t * t;
                    f32 t3 = t2 * t;
                    f32 h00 = 1.0f + (2.0f * t3 - 3.0f * t2);
                    f32 h01 = -2.0f * t3 + 3.0f * t2;
                    f32 h10 = t + (t3 - 2.0f * t2);
                    f32 h11 = t3 - t2;
                    vals[ch] = *(f32 *)(c0 + 4) * h00 + *(f32 *)(c1 + 4) * h01 + *(f32 *)(c0 + 0xc) * (dt * h10) + *(f32 *)(c1 + 8) * (dt * h11);
                }
            }

            sx = vals[6] / *(f32 *)(track + 0x1c);
            sy = vals[7] / *(f32 *)(track + 0x20);
            sz = vals[8] / *(f32 *)(track + 0x24);
            tx = vals[0] - *(f32 *)(track + 4);
            ty = vals[1] - *(f32 *)(track + 8);
            tz = vals[2] - *(f32 *)(track + 0xc);
            rx = vals[3] - *(f32 *)(track + 0x10);
            ry = vals[4] - *(f32 *)(track + 0x14);
            rz = vals[5] - *(f32 *)(track + 0x18);

            if (tx != 0.0f || ty != 0.0f || tz != 0.0f) {
                PSMTXTrans(mTrans, tx, ty, tz);
            }
            if (rx != 0.0f) {
                PSMTXRotRad(mRotX, 'x', 0.017453292f * rx);
            }
            if (ry != 0.0f) {
                PSMTXRotRad(mRotY, 'y', 0.017453292f * ry);
            }
            if (rz != 0.0f) {
                PSMTXRotRad(mRotZ, 'z', 0.017453292f * rz);
            }
            PSMTXScale(mScale, sx, sy, sz);
            PSMTXIdentity(mAcc);

            if (tx != 0.0f || ty != 0.0f || tz != 0.0f) {
                PSMTXConcat(mAcc, mTrans, mAcc);
            }
            if (rz != 0.0f) {
                PSMTXConcat(mAcc, mRotZ, mAcc);
            }
            if (ry != 0.0f) {
                PSMTXConcat(mAcc, mRotY, mAcc);
            }
            if (rx != 0.0f) {
                PSMTXConcat(mAcc, mRotX, mAcc);
            }
            if (sx != 0.0f || sy != 0.0f || sz != 0.0f) {
                PSMTXConcat(mAcc, mScale, mAcc);
            }
            PSMTXConcat(baseMtx, mAcc, dst);
            break;
        }
    }
}
#pragma dont_inline off

void mapMain(void) {
    u8 *base = (u8 *)lbl_805adff0 + *(s32 *)((u8 *)lbl_805adff0 + 0x698) * 0x34c;
    u8 *entry = base;
    s32 i;

    for (i = 0; i < *(s32 *)base; i++) {
        u8 *anm = *(u8 **)(entry + 0x194);
        s32 recalc = 0;
        s32 j;

        for (j = 0; j < *(s32 *)(entry + 0x190); j++, anm += 0x28) {
            u16 flags = *(u16 *)anm;
            u8 *data = *(u8 **)(anm + 0x18);
            u32 *matList = *(u32 **)(data + 0xc);
            u32 *uvList = *(u32 **)(data + 0x10);
            u32 *lightList1 = *(u32 **)(data + 0x18);
            u32 *lightList2 = *(u32 **)(data + 0x1c);

            if ((flags & 1) && !(flags & 2)) {
                s64 curTime;
                if (flags & 0x100) {
                    curTime = *(s64 *)(gp + 0x118);
                } else if (flags & 0x200) {
                    curTime = *(s64 *)(gp + 0x120);
                } else if (flags & 0x400) {
                    curTime = *(s64 *)(gp + 0x128);
                } else if (flags & 0x800) {
                    curTime = *(s64 *)(gp + 0x130);
                } else {
                    curTime = *(s64 *)(gp + 0xf8);
                }

                if (!(flags & 0x10)) {
                    f32 newFrame = (60.0f * (f32)(u64)(MAP_TICKS_TO_MSEC(curTime) - *(s64 *)(anm + 8))) / 1000.0f;
                    f32 oldFrame = *(f32 *)(anm + 0x10);
                    if (newFrame < oldFrame) {
                        *(f32 *)(anm + 0x10) = oldFrame - (oldFrame - newFrame);
                    } else {
                        *(f32 *)(anm + 0x10) = oldFrame + *(f32 *)(anm + 0x14) * (newFrame - oldFrame);
                    }
                    *(s64 *)(anm + 8) = MAP_TICKS_TO_MSEC(curTime);
                    *(s64 *)(anm + 8) -= (u64)((1000.0f * *(f32 *)(anm + 0x10)) / 60.0f);
                } else if (flags & 0x20) {
                    *(s64 *)(anm + 8) = MAP_TICKS_TO_MSEC(curTime);
                    *(s64 *)(anm + 8) -= (u64)((1000.0f * *(f32 *)(anm + 0x10)) / 60.0f);
                    *(u16 *)anm &= ~0x30;
                }

                {
                    u8 *d = *(u8 **)(anm + 0x18);
                    f32 f = *(f32 *)(anm + 0x10);
                    if (f >= *(f32 *)(d + 8)) {
                        if (*(u16 *)anm & 4) {
                            while (f > *(f32 *)(d + 8)) {
                                f -= *(f32 *)(d + 8);
                            }
                            *(f32 *)(anm + 0x10) = f;
                            *(s64 *)(anm + 8) = MAP_TICKS_TO_MSEC(curTime);
                            *(s64 *)(anm + 8) -= (u64)((1000.0f * *(f32 *)(anm + 0x10)) / 60.0f);
                        } else {
                            *(f32 *)(anm + 0x10) = *(f32 *)(d + 8);
                            *(u16 *)anm |= 2;
                        }
                    }
                }

                if (matList != NULL) {
                    s32 k;
                    for (k = 0; k < (s32)matList[0]; k++) {
                        u8 *obj = ((u8 **)*(void **)(anm + 0x1c))[k];
                        if (obj != NULL) {
                            mapCalcAnimMatrix((f32 (*)[4])(obj + 0x88), (const f32 (*)[4])(obj + 0x58), anm, (u8 *)matList[1 + k]);
                            recalc = 1;
                            *(u32 *)obj |= 0x300;
                        }
                    }
                }

                if (uvList != NULL) {
                    s32 k;
                    for (k = 0; k < (s32)uvList[0]; k++) {
                        if (((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[0] != NULL) {
                            func_80083eb4(((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[0], anm, (u8 *)uvList[1 + k]);
                        }
                        if (((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[1] != NULL) {
                            func_80083eb4(((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[1], anm, (u8 *)uvList[1 + k]);
                        }
                        if (((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[2] != NULL) {
                            func_80083eb4(((u8 **)((u8 *)*(void **)(anm + 0x20) + k * 0xc))[2], anm, (u8 *)uvList[1 + k]);
                        }
                    }
                }

                if (lightList1 != NULL) {
                    s32 k;
                    for (k = 0; k < (s32)lightList1[0]; k++) {
                        u8 *lp = (u8 *)lightNameToPtr(*(const char **)(lightList1[1 + k]));
                        if (lp != NULL) {
                            func_80084098(lp, anm, (u8 *)lightList1[1 + k]);
                        }
                    }
                }

                if (lightList2 != NULL) {
                    s32 k;
                    for (k = 0; k < (s32)lightList2[0]; k++) {
                        u8 *lp = (u8 *)lightNameToPtr(*(const char **)(lightList2[1 + k]));
                        if (lp != NULL) {
                            func_80084274(lp, anm, (u8 *)lightList2[1 + k]);
                        }
                    }
                }
            }
        }

        if (recalc) {
            f32 mtx[3][4];
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            mapReCalcMatrix(*(u8 **)(entry + 0xb8), mtx, 0);
        }
        entry += 0x1a4;
    }
}


extern u32 lbl_80328d60[];
extern void PSMTXCopy(const f32 (*src)[4], f32 (*dst)[4]);
extern void GXLoadTexMtxImm(const f32 (*m)[4], u32 id, s32 type);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 post);
void mapSetTextureMatrix(u8 *mat);

void mapSetTextureMatrix(u8 *mat) {
    s32 n = mat[0xb] - 1;
    s32 idx = 0;
    s32 i;
    for (i = n; i >= 0; idx++, i--) {
        u8 *sub = mat + i * 0x1c;
        f32 rot = -*(f32 *)(sub + 0x3c);
        f32 sx = *(f32 *)(sub + 0x34);
        f32 sy = *(f32 *)(sub + 0x38);
        f32 tx = *(f32 *)(sub + 0x2c);
        f32 ty = -*(f32 *)(sub + 0x30);
        if (1.0f != sx || 1.0f != sy || 0.0f != tx || 0.0f != ty || 0.0f != rot) {
            f32 outMtx[3][4];
            f32 t2Mtx[3][4];
            f32 transMtx[3][4];
            f32 rotMtx[3][4];
            f32 scaleMtx[3][4];
            if (rot) {
                f32 cx = (0.5f * *(f32 *)(sub + 0x40)) * *(f32 *)(sub + 0x34);
                f32 cy = (1.0f - 0.5f * *(f32 *)(sub + 0x44)) * *(f32 *)(sub + 0x38);
                PSMTXTrans(outMtx, cx, cy, 0.0f);
                PSMTXRotRad(rotMtx, 'z', 0.017453292f * rot);
                PSMTXTrans(t2Mtx, -cx, -cy, 0.0f);
                PSMTXConcat(outMtx, rotMtx, rotMtx);
                PSMTXConcat(rotMtx, t2Mtx, rotMtx);
            }
            if (sx || sy) {
                PSMTXScale(scaleMtx, sx, sy, 1.0f);
            }
            if (tx || ty) {
                PSMTXTrans(transMtx, tx, ty, 0.0f);
            }
            if (rot) {
                if (sx || sy) {
                    PSMTXConcat(rotMtx, scaleMtx, outMtx);
                    if (tx || ty) {
                        PSMTXConcat(outMtx, transMtx, outMtx);
                    }
                } else if (tx || ty) {
                    PSMTXConcat(rotMtx, transMtx, outMtx);
                } else {
                    PSMTXCopy(rotMtx, outMtx);
                }
            } else if (sx || sy) {
                if (tx || ty) {
                    PSMTXConcat(scaleMtx, transMtx, outMtx);
                } else {
                    PSMTXCopy(scaleMtx, outMtx);
                }
            } else if (tx || ty) {
                PSMTXCopy(transMtx, outMtx);
            }
            GXLoadTexMtxImm(outMtx, lbl_80328d60[i], 1U);
            GXSetTexCoordGen2(idx, 1, (mat[0xb] + 3) - idx, lbl_80328d60[i], 0, 0x7dU);
        } else {
            GXSetTexCoordGen2(idx, 1, (mat[0xb] + 3) - idx, 0x3cU, 0, 0x7dU);
        }
    }
}


extern const char lbl_80328e0c[];
extern const s32 lbl_80328d28[];
extern s32 __mapdrv_make_dl;
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern void DCInvalidateRange(void *addr, u32 n);
extern void DCFlushRange(void *addr, u32 n);
extern void GXBeginDisplayList(void *list, u32 size);
extern u32 GXEndDisplayList(void);
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);

extern void mapSetMaterial(void *obj, void *mat);
u8 *mapSearchDmdJointSub2(u8 *joint, const char *name, const char *prefix);
void mapEntryAnimation(s32 idx);
void makeDisplayList(s32 idx);

u8 *mapSearchDmdJointSub2(u8 *joint, const char *name, const char *prefix) {
    char buf[0x100];
    u8 *res;
    strcpy(buf, prefix);
    strcat(buf, *(const char **)joint);
    if (strcmp(buf, name) == 0) {
        return joint;
    }
    if (*(u8 **)(joint + 0xc) != NULL) {
        strcat(buf, lbl_80328e0c + 0x1b9);
        res = mapSearchDmdJointSub2(*(u8 **)(joint + 0xc), name, buf);
        if (res != NULL) {
            return res;
        }
    }
    if (*(u8 **)(joint + 0x10) != NULL) {
        res = mapSearchDmdJointSub2(*(u8 **)(joint + 0x10), name, prefix);
        if (res != NULL) {
            return res;
        }
    }
    return NULL;
}

void mapEntryAnimation(s32 idx) {
    u8 *wp = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    u8 *entry = wp + idx * 0x1a4;
    u32 num = *(u32 *)(entry + 0x5c);
    u32 i;
    u8 *animTable = NULL;
    s32 count;
    u32 allocSize;
    u8 *anim;
    s32 a;

    for (i = 0; i < num; i++) {
        u8 *inf = *(u8 **)(entry + 0x78) + i * 8;
        const char *str = *(const char **)(entry + 0x80) + *(u32 *)(inf + 4);
        if (strcmp(str, lbl_80328e0c + 0xc8) == 0) {
            animTable = *(u8 **)(entry + 0x70) + *(u32 *)(*(u8 **)(entry + 0x78) + i * 8);
            break;
        }
    }
    if (animTable == NULL) {
        return;
    }
    count = *(s32 *)animTable;
    *(s32 *)(entry + 0x190) = count;
    if (count == 0) {
        return;
    }
    allocSize = ((u32)(count * 0x28) + 0x1fU) & ~0x1fU;
    *(void **)(entry + 0x194) = __memAlloc(1, allocSize);
    memset(*(void **)(entry + 0x194), 0, allocSize);

    anim = *(u8 **)(entry + 0x194);
    for (a = 0; a < *(s32 *)(entry + 0x190); a++, anim += 0x28) {
        u8 *data;
        u8 *jointTbl;
        u8 *matTbl;
        *(u16 *)anim = 0;
        data = *(u8 **)(animTable + 4 + a * 4);
        *(u8 **)(anim + 0x18) = data;
        *(void **)(anim + 0x1c) = NULL;
        *(void **)(anim + 0x20) = NULL;

        jointTbl = *(u8 **)(data + 0xc);
        if (jointTbl != NULL && *(s32 *)jointTbl != 0) {
            s32 j;
            *(void **)(anim + 0x1c) = __memAlloc(1, (u32)(*(s32 *)jointTbl * 4));
            memset(*(void **)(anim + 0x1c), 0, (u32)(*(s32 *)(*(u8 **)(*(u8 **)(anim + 0x18) + 0xc)) * 4));
            for (j = 0; j < *(s32 *)(*(u8 **)(*(u8 **)(anim + 0x18) + 0xc)); j++) {
                u8 *jn = *(u8 **)(*(u8 **)(*(u8 **)(anim + 0x18) + 0xc) + 4 + j * 4);
                const char *jname = *(const char **)jn;
                *(MapObj **)(*(u8 **)(anim + 0x1c) + j * 4) = _inlineGetMapObj(jname);
            }
        }
        matTbl = *(u8 **)(*(u8 **)(anim + 0x18) + 0x10);
        if (matTbl != NULL && *(s32 *)matTbl != 0) {
            s32 m;
            char buf[0x100];
            *(void **)(anim + 0x20) = __memAlloc(1, (u32)(*(s32 *)matTbl * 0xc));
            memset(*(void **)(anim + 0x20), 0, (u32)(*(s32 *)(*(u8 **)(*(u8 **)(anim + 0x18) + 0x10)) * 0xc));
            for (m = 0; m < *(s32 *)(*(u8 **)(*(u8 **)(anim + 0x18) + 0x10)); m++) {
                u8 *mt = *(u8 **)(*(u8 **)(*(u8 **)(anim + 0x18) + 0x10) + 4 + m * 4);
                strcpy(buf, *(const char **)mt);
                *(void **)(*(u8 **)(anim + 0x20) + m * 0xc) = mapSearchDmdMaterial(buf);

                mt = *(u8 **)(*(u8 **)(*(u8 **)(anim + 0x18) + 0x10) + 4 + m * 4);
                strcpy(buf, *(const char **)mt);
                strcat(buf, lbl_80328e0c + 0xd8);
                *(void **)(*(u8 **)(anim + 0x20) + m * 0xc + 4) = mapSearchDmdMaterial(buf);

                mt = *(u8 **)(*(u8 **)(*(u8 **)(anim + 0x18) + 0x10) + 4 + m * 4);
                strcpy(buf, *(const char **)mt);
                strcat(buf, lbl_80328e0c + 0xdb);
                *(void **)(*(u8 **)(anim + 0x20) + m * 0xc + 8) = mapSearchDmdMaterial(buf);
            }
        }
    }
}

void makeDisplayList(s32 idx) {
    u8 *wp = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    u8 *tmpBuf = (u8 *)__memAlloc(1, 0x10000);
    u8 *entry = wp + idx * 0x1a4;
    u32 totalSize = 0;
    u8 *curPtr;
    s32 pass;

    __mapdrv_make_dl = 1;
    for (pass = 0; pass < 2; pass++) {
        u8 *obj = *(u8 **)(entry + 0x184);
        s32 i;
        *(u32 *)(obj + 0x100) = 0;
        *(u32 *)(obj + 0x120) = 0;
        *(u32 *)(obj + 0x104) = 0;
        *(u32 *)(obj + 0x124) = 0;
        *(u32 *)(obj + 0x108) = 0;
        *(u32 *)(obj + 0x128) = 0;
        *(u32 *)(obj + 0x10c) = 0;
        *(u32 *)(obj + 0x12c) = 0;
        *(u32 *)(obj + 0x110) = 0;
        *(u32 *)(obj + 0x130) = 0;
        *(u32 *)(obj + 0x114) = 0;
        *(u32 *)(obj + 0x134) = 0;
        *(u32 *)(obj + 0x118) = 0;
        *(u32 *)(obj + 0x138) = 0;
        *(u32 *)(obj + 0x11c) = 0;
        *(u32 *)(obj + 0x13c) = 0;

        for (i = 0; i < *(s32 *)(entry + 0x180); i++, obj += 0x144) {
            u8 *joint = *(u8 **)(obj + 0xc);
            s32 meshNum = *(s32 *)(joint + 0x5c);
            if (meshNum >= 1 && meshNum <= 8) {
                u8 *drawMode = *(u8 **)(joint + 0x58);
                if (!(*(u8 *)(drawMode + 2) & 8U) && *(s32 *)(drawMode + 4) == 0) {
                    if (!shadowGetCharShadowProjection() || !(*(u32 *)obj & 4U)) {
                        s32 j;
                        for (j = 0; j < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); j++) {
                            void *mat = *(void **)(*(u8 **)(obj + 0xc) + 0x60 + j * 8);
                            u32 dlSize;
                            memset(tmpBuf, 0, 0x10000);
                            DCInvalidateRange(tmpBuf, 0x10000);
                            GXBeginDisplayList(tmpBuf, 0x10000);
                            mapSetMaterial(obj, mat);
                            GXSetCullMode(lbl_80328d28[*(u8 *)(*(u8 **)(*(u8 **)(obj + 0xc) + 0x58) + 1)]);
                            dlSize = GXEndDisplayList();
                            *(u32 *)(obj + 0x120 + j * 4) = dlSize;
                            if (dlSize == 0) {
                                __assert2(lbl_80328e0c, 0x414, lbl_80328e0c + 0x37, lbl_80328e0c + 0x46);
                            }
                            if (pass == 0) {
                                totalSize += *(u32 *)(obj + 0x120 + j * 4);
                            } else {
                                *(u8 **)(obj + 0x100 + j * 4) = curPtr;
                                curPtr += *(u32 *)(obj + 0x120 + j * 4);
                                if ((u32)(curPtr - *(u8 **)(entry + 0x19c)) > *(u32 *)(entry + 0x198)) {
                                    __assert2(lbl_80328e0c, 0x41d, lbl_80328e0c + 0x5d, lbl_80328e0c + 0xbb,
                                        (u32)(curPtr - *(u8 **)(entry + 0x19c)), *(u32 *)(entry + 0x198));
                                }
                                memcpy(*(void **)(obj + 0x100 + j * 4), tmpBuf, *(u32 *)(obj + 0x120 + j * 4));
                                DCFlushRange(*(void **)(obj + 0x100 + j * 4), *(u32 *)(obj + 0x120 + j * 4));
                            }
                        }
                    }
                }
            }
        }
        if (pass == 0) {
            *(u32 *)(entry + 0x198) = totalSize;
            if (totalSize != 0) {
                *(void **)(entry + 0x19c) = __memAlloc(1, totalSize);
                curPtr = *(u8 **)(entry + 0x19c);
            } else {
                *(void **)(wp + idx * 0x1a4 + 0x19c) = NULL;
                break;
            }
        }
    }
    __memFree(1, tmpBuf);
    __mapdrv_make_dl = 0;
}




static inline u8 *_mapGetMapObjInline(const char *name) {
    u8 *wp = ((u8 *)lbl_805adff0) + *(s32 *)(((u8 *)lbl_805adff0) + 0x698) * 0x34c;
    s32 i, j;
    if (name == NULL) {
        return NULL;
    }
    for (i = 0; i < *(s32 *)wp; i++) {
        u8 *sub = wp + i * 0x1a4;
        u8 *obj = *(u8 **)(sub + 0x184);
        for (j = 0; j < *(s32 *)(sub + 0x180); j++, obj += 0x144) {
            if (strcmp(*(const char **)(*(u8 **)(obj + 0xc)), name) == 0) {
                return obj;
            }
        }
    }
    return NULL;
}

void mapObjClearOffScreen(const char *objName, const char *offscreenName);
void mapObjClearOffScreen(const char *objName, const char *offscreenName) {
    MapObj *obj = _inlineGetMapObjEarly(objName);
    s32 id = offscreenNameToId(offscreenName);
    if (obj == NULL) {
        _inlineMapErrorEntryEarly(0, objName);
        return;
    }
    if (!((obj->offscreenId == id || obj->offscreenId == -1) ? 1 : 0)) {
        __assert2(lbl_80328e0c, 0x173a, lbl_80328e0c + 0x24a, lbl_80328e0c + 0x279, objName, offscreenName);
    }
    obj->offscreenId = -1;
}

extern void GXSetCoPlanar(s32);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetZCompLoc(s32);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void GXSetZMode(s32, s32, s32);
extern void GXGetCullMode(s32 *);
extern void GXSetTevDirect(s32);
extern void GXSetNumIndStages(s32);
extern s32 lbl_80328d50[];

void _mapDispMapObj(s32 camId, void *objPtr) {
    u8 *cam = (u8 *)camGetPtr(camId);
    u8 a, b, c;
    u8 drawMode;
    u8 *obj = (u8 *)objPtr;
    f32 mv[3][4];
    f32 nrm[3][4];
    s32 curCull, newCull;

    if (camId == 5 || camId == 1 || camId == 7 || camId == 9) {
        a = obj[0x18];
        b = obj[0x19];
        c = obj[0x1a];
    } else {
        __assert2(lbl_80328e0c, 0xa5a, lbl_80328e0c + 0x23f, lbl_80328e0c + 0x241);
        a = 0;
        b = 0;
        c = 0;
    }

    *(u8 **)((u8 *)lbl_805adff0 + 0x6a4) = obj;

    if (*(u32 *)obj & 0x20U) {
        if (*(u32 *)obj & 0x800U) {
            u8 *j = *(u8 **)(obj + 0xc);
            u8 *p = j;
            s32 cnt = 0;
            while (*(u8 **)(p + 0x14) != NULL) {
                p = *(u8 **)(p + 0x14);
            }
            while (p != j) {
                p = *(u8 **)(p + 0x10);
                cnt++;
            }
            if (cnt == 1) {
                GXSetCoPlanar(1);
            }
        }
        drawMode = obj[8];
        if (*(s32 *)(*(u8 **)(obj + 0xc) + 0x5c) > 0) {
            if (mapTestXLU(*(u32 *)obj, *(u32 *)(obj + 4), *(MapColor *)(obj + 0x10), *(MapColor *)(obj + 0x14), a, b, c) != 0) {
                drawMode = 0xa;
            }
            {
                s32 isAT;
                if (a == 0 && c == 0xff) {
                    isAT = 1;
                } else {
                    isAT = 0;
                }
                if (isAT != 0) {
                    drawMode = 7;
                }
            }
        }
        switch (drawMode) {
        case 4:
            GXSetBlendMode(0, 1, 0, 7);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            GXSetZMode(1, 3, 1);
            break;
        case 0:
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            GXSetZMode(0, 3, 0);
            break;
        case 7:
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            GXSetZMode(1, 3, 1);
            break;
        case 1:
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            GXSetZMode(0, 3, 0);
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        default:
            GXSetBlendMode(1, 4, 5, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            GXSetZMode(1, 3, 0);
            break;
        }
    }

    if (camId == 1) {
        GXSetZCompLoc(0);
    }

    PSMTXConcat((void *)(cam + 0x54), (void *)(obj + 0x28), mv);
    GXLoadPosMtxImm(mv, 0);
    if (!(*(u32 *)obj & 0x80U)) {
        PSMTXInvXpose(mv, nrm);
        GXLoadNrmMtxImm(nrm, 0);
    }
    GXSetCurrentMtx(0);
    GXGetCullMode(&curCull);
    newCull = lbl_80328d50[*(u8 *)(*(u8 **)(*(u8 **)(obj + 0xc) + 0x58) + 1)];
    if (curCull != newCull) {
        GXSetCullMode(newCull);
    }
    mapSetMaterialFogMapObj(obj);

    if (*(u32 *)obj & 0x20U) {
        u8 *root = *(u8 **)(obj + 0xec);
        while (root != NULL && !(*(u32 *)root & 0x10U)) {
            root = *(u8 **)(root + 0xec);
        }
        if ((*(u32 *)obj & 0x400U) ||
            ((*(u32 *)obj & 1U) && *(s16 *)(obj + 0xe8) == -1 && *(s16 *)(root + 0xe8) == -1) ||
            (*(u32 *)(obj + 4) & 0x4000U) ||
            ((*(u32 *)obj & 0x2000U) && obj[0x13] == 0) ||
            ((*(u32 *)(obj + 4) & 0x1000U) && obj[0x17] == 0) ||
            root[9] != obj[9]) {
            goto finish;
        }
    }

    {
        s32 i;
        if (*(u32 *)obj & 0x80U) {
            for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); i++) {
                u8 *pair = *(u8 **)(obj + 0xc) + i * 8;
                u8 *poly = *(u8 **)(pair + 0x64);
                u8 *dl = obj + i * 4;
                mapSetTextureMatrix(*(u8 **)(pair + 0x60));
                mapSetMaterialLastStageBlend(*(u32 *)obj, *(u32 *)(obj + 4), *(MapColor *)(obj + 0x10), *(MapColor *)(obj + 0x14), a, b, c);
                mapSetPolygonVtxDesc(obj, poly);
                GXCallDisplayList(*(void **)(dl + 0x100), *(u32 *)(dl + 0x120));
                func_8008b4c8(obj, poly);
            }
        } else {
            for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); i++) {
                u8 *pair = *(u8 **)(obj + 0xc) + i * 8;
                u8 *mat = *(u8 **)(pair + 0x60);
                u8 *poly = *(u8 **)(pair + 0x64);
                mapSetTextureMatrix(mat);
                mapSetMaterialLastStageBlend(*(u32 *)obj, *(u32 *)(obj + 4), *(MapColor *)(obj + 0x10), *(MapColor *)(obj + 0x14), a, b, c);
                mapSetMaterial(obj, mat);
                mapSetPolygon(obj, poly);
            }
        }
    }

finish:
    if ((*(u32 *)obj & 0x800U) && *(void **)(*(u8 **)(obj + 0xc) + 0x10) == NULL) {
        GXSetCoPlanar(0);
    }
    if (*(void **)(*(u8 **)((u8 *)lbl_805adff0 + 0x6a4) + 0x140) != NULL) {
        GXSetTevDirect(0);
        GXSetTevDirect(1);
        GXSetTevDirect(2);
        GXSetTevDirect(3);
        GXSetTevDirect(4);
        GXSetNumIndStages(0);
    }
    *(void **)((u8 *)lbl_805adff0 + 0x6a4) = NULL;
}


extern void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
extern void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void GXLoadTexObj(void *obj, s32 id);
extern void *shadowGetCharShadowTexObj(void);
extern MapColor shadowGetCharShadowColor(void);
extern f32 (*shadowGetCharShadowProjTexMtx(void))[4];
extern void *shadowGetDepthShadowTexObj(void);
extern f32 (*shadowGetDepthShadowDepthMtx(void))[4];
extern f32 (*shadowGetDepthShadowProjTexMtx(void))[4];
extern MapColor shadowGetDepthShadowColor(void);
extern u8 *shadowGetDepthShadowConfig(void);
extern void *shadowGetRamp8TexObj(void);
extern void *shadowGetRamp16TexObj(void);
extern void *shadowGetProjShadowTexObj(void);
extern f32 (*shadowGetProjShadowProjTexMtx(void))[4];
extern MapColor shadowGetProjShadowColor(void);
extern u8 *shadowGetProjShadowConfig(void);
extern double cos(double x);
extern void effGetTexObj(s32 id, void *outTexObj);
extern void C_MTXLightOrtho(f32 (*m)[4], f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern void C_MTXLookAt(f32 (*m)[4], const f32 *pos, const f32 *up, const f32 *target);
extern void func_802498f4(void *info, s32 param);

typedef struct MapTevCbInfo {
    void *entry;
    void *obj;
    f32 (*mtx)[4];
    s32 mode;
    s32 stage;
    s32 texMap;
    s32 texCoord;
    s32 indStages;
} MapTevCbInfo;
typedef struct MapCXCompressionHeader {
    u32 unk0;
    u32 destSize;
} MapCXCompressionHeader;

typedef struct MapARCHandle {
    u32 data[8];
} MapARCHandle;

typedef struct MapARCFileInfo {
    u32 data[3];
} MapARCFileInfo;

extern const char *getMapdataDvdRoot(void);
extern s32 DVDConvertPathToEntrynum(const char *path);
extern s32 fileAsyncf(s32 a, s32 b, const char *fmt, ...);
extern u8 *fileAllocf(s32 a, const char *fmt, ...);
extern void fileFree(void *f);
extern void TPLBind(void *tpl);
extern MapCXCompressionHeader CXGetCompressionHeader(const void *src);
extern void CXUncompressLZ(const void *src, void *dst);
extern s32 ARCInitHandle(void *arcStart, MapARCHandle *handle);
extern s32 ARCOpen(MapARCHandle *handle, const char *path, MapARCFileInfo *af);
extern s32 ARCFastOpen(MapARCHandle *handle, s32 entrynum, MapARCFileInfo *af);
extern s32 ARCConvertPathToEntrynum(MapARCHandle *handle, const char *path);
extern void *ARCGetStartAddrInMem(MapARCFileInfo *af);
extern u32 ARCGetLength(MapARCFileInfo *af);
extern s32 ARCClose(MapARCFileInfo *af);
extern void camLoadRoadNoRead(void *data);
extern void func_8004e4b0(void *data, s32 idx);
extern void GXInvalidateVtxCache(void);
extern void PSMTXScale(void *m, f32 x, f32 y, f32 z);
extern void *hitEntry(void *joint, void *mtx, s32 a);
extern void lightEntry(const char *name, s32 type, Vec3 *pos, Vec3 *rot, MapGXColor *col, f32 a, f32 b, u32 c, u32 flags);
extern void hitGetMapEntryBbox(s32 idx, Vec3 *maxOut, Vec3 *minOut);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern MapGXColor lbl_805adff4;
extern MapGXColor lbl_805b0190;

typedef struct MapFileEntry {
    u8 pad0[0xa0];
    u32 size;
    void **data;
} MapFileEntry;

typedef struct MapDmdHeader {
    u8 pad0[0xc];
    u32 sectionCount;
    u8 pad10[0x10];
    u8 *dataBase;
    u32 pad24;
    u32 *sectionTable;
    u32 pad2c;
    const char *strTable;
} MapDmdHeader;

typedef struct MapDmdInfo {
    const char *version;
    MapDmdJoint *rootJoint;
    const char *mapJointName;
    const char *hitJointName;
} MapDmdInfo;

typedef struct MapFogData {
    s32 enabled;
    s32 type;
    f32 startZ;
    f32 endZ;
    MapGXColor color;
} MapFogData;

typedef struct MapLightData {
    const char *name;
    const char *typeName;
    Vec3 pos;
    Vec3 rot;
    u8 pad20[0xc];
    MapGXColor color;
    f32 f30;
    f32 f34;
    u32 u38;
    u32 flags;
    u32 magic;
} MapLightData;

typedef struct MapLightTable {
    s32 count;
    MapLightData *lights[1];
} MapLightTable;

typedef struct MapLoadWork {
    s32 active;          /* 0x00 */
    u16 flags;           /* 0x04 */
    u8 pad6[0x1e];
    s32 fogEnabled;      /* 0x24 */
    s32 fogType;         /* 0x28 */
    f32 fogStartZ;       /* 0x2c */
    f32 fogEndZ;         /* 0x30 */
    MapGXColor fogColor; /* 0x34 */
    s32 fog2Enabled;     /* 0x38 */
    s32 fog2Type;        /* 0x3c */
    f32 fog2StartZ;      /* 0x40 */
    f32 fog2EndZ;        /* 0x44 */
    MapGXColor fog2Color;/* 0x48 */
    s32 state;           /* 0x4c */
    MapDmdHeader dmd;    /* 0x50 */
    u8 pad84[0x10];
    u8 *dmdData;         /* 0x94 */
    u32 dmdSize;         /* 0x98 */
    void *tplData;       /* 0x9c */
    u32 tplSize;         /* 0xa0 */
    u32 *texTable;       /* 0xa4 */
    MapLightTable *lightTable; /* 0xa8 */
    MapFogData *fogTable;/* 0xac */
    void *camTable;      /* 0xb0 */
    void *animTable;     /* 0xb4 */
    u8 *rootObj;         /* 0xb8 */
    void *hitRoot;       /* 0xbc */
    Vec3 bbox[2][8];     /* 0xc0 */
    s32 jointCount;      /* 0x180 */
    void *objs;          /* 0x184 */
    u8 pad188[0x1c];
    u8 *arcBuf;          /* 0x1a4 */
} MapLoadWork;


s32 mapLoad(const char *mapName);
s32 mapLoad(const char *mapName) {
    MapLoadWork *wp = (MapLoadWork *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    MapFileEntry *f;
    u8 *buf;
    u32 size;
    MapCXCompressionHeader hdr;
    u8 *arcBuf;
    char path1[0x100];
    char path2[0x100];
    MapARCHandle arcHandle;
    MapARCFileInfo arcFile;
    s32 i;
    s32 entrynum;

    switch (wp->state) {
        case 0: {
            MapLoadWork *w0;
            sysWaitDrawSync();
            lbl_805adff0->activeIdx = 0;
            w0 = (MapLoadWork *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
            memset(w0, 0, 0x34c);
            sprintf(path1, lbl_80328e0c + 0xe1, getMapdataDvdRoot(), mapName);
            if (DVDConvertPathToEntrynum(path1) == -1) {
                w0->state = 1;
            } else {
                w0->state = 10;
            }
            return 0;
        }
        case 1:
            if (fileAsyncf(0, 0, lbl_80328e0c + 0xeb, getMapdataDvdRoot(), mapName) == 0) {
                return 0;
            }
            f = (MapFileEntry *)fileAllocf(0, lbl_80328e0c + 0xeb, getMapdataDvdRoot(), mapName);
            size = f->size;
            wp->dmdSize = size;
            buf = (u8 *)__memAlloc(1, (size + 0x1fU) & ~0x1fU);
            wp->dmdData = buf;
            memcpy(buf, *f->data, f->size);
            DCFlushRange(wp->dmdData, f->size);
            fileFree(f);
            wp->state = 2;
            return 0;
        case 2:
            if (fileAsyncf(0, 0, lbl_80328e0c + 0xf9, getMapdataDvdRoot(), mapName) == 0) {
                return 0;
            }
            f = (MapFileEntry *)fileAllocf(0, lbl_80328e0c + 0xf9, getMapdataDvdRoot(), mapName);
            size = f->size;
            wp->tplSize = size;
            buf = (u8 *)__memAlloc(1, (size + 0x1fU) & ~0x1fU);
            wp->tplData = buf;
            memcpy(buf, *f->data, f->size);
            DCFlushRange(wp->tplData, f->size);
            fileFree(f);
            TPLBind(wp->tplData);
            wp->state = 0x14;
            break;
        case 10:
            if (fileAsyncf(0, 0, lbl_80328e0c + 0xe1, getMapdataDvdRoot(), mapName) == 0) {
                return 0;
            }
            f = (MapFileEntry *)fileAllocf(0, lbl_80328e0c + 0xe1, getMapdataDvdRoot(), mapName);
            hdr = CXGetCompressionHeader(*f->data);
            arcBuf = (u8 *)__memAlloc(1, hdr.destSize);
            CXUncompressLZ(*f->data, arcBuf);
            fileFree(f);
            wp->arcBuf = arcBuf;

            {
                MapARCHandle *pArc = &arcHandle;
                MapARCFileInfo *pFile = &arcFile;
                sprintf(path2, lbl_80328e0c + 0x10b, mapName);
                ARCInitHandle(arcBuf, pArc);
                ARCOpen(pArc, path2, pFile);
                wp->dmdData = (u8 *)ARCGetStartAddrInMem(pFile);
                size = ARCGetLength(pFile);
                wp->dmdSize = size;
                DCFlushRange(wp->dmdData, size);
                wp->state = 2;
                ARCClose(pFile);

                sprintf(path2, lbl_80328e0c + 0x120, mapName);
                ARCInitHandle(arcBuf, pArc);
                if (ARCConvertPathToEntrynum(pArc, path2) != -1) {
                    ARCOpen(pArc, path2, pFile);
                    wp->tplData = ARCGetStartAddrInMem(pFile);
                    size = ARCGetLength(pFile);
                    wp->tplSize = size;
                    DCFlushRange(wp->tplData, size);
                    TPLBind(wp->tplData);
                    wp->state = 3;
                    ARCClose(pFile);
                }

                sprintf(path2, lbl_80328e0c + 0x139, mapName);
                ARCInitHandle(arcBuf, pArc);
                if (ARCConvertPathToEntrynum(pArc, path2) != -1) {
                    ARCOpen(pArc, path2, pFile);
                    camLoadRoadNoRead(ARCGetStartAddrInMem(pFile));
                    ARCClose(pFile);
                }

                for (i = 0; i < 0x12; i++) {
                    sprintf(path2, lbl_80328e0c + 0x156, mapName, i);
                    ARCInitHandle(arcBuf, pArc);
                    entrynum = ARCConvertPathToEntrynum(pArc, path2);
                    if (entrynum != -1 && ARCFastOpen(pArc, entrynum, pFile) != 0) {
                        func_8004e4b0(ARCGetStartAddrInMem(pFile), i);
                        ARCClose(pFile);
                    }
                }
            }
            wp->state = 0x14;
            break;
    }

    switch (wp->state) {
        case 0x14: {
        MapDmdHeader *dmd;
        MapDmdInfo *info;
        u8 *jointMap;
        u8 *jointHit;
        f32 mtx[3][4];
        MapLoadWork *wCur;
        s32 jointCount;
        u32 allocSize;

        GXInvalidateVtxCache();
        dmd = &wp->dmd;
        Locate((u8 *)dmd, wp->dmdData, wp->dmdSize);

#define SEARCH_DMD_SEC_SC(dmd, sc, name, out, cast, lbl) do { \
    u32 _si; \
    const char *_nm = (name); \
    void *_res; \
    for (_si = 0; _si < (sc); _si++) { \
        u32 *_tbl = (dmd)->sectionTable; \
        if (strcmp((dmd)->strTable + _tbl[_si * 2 + 1], _nm) == 0) { \
            _res = (dmd)->dataBase + _tbl[_si * 2]; \
            goto lbl; \
        } \
    } \
    _res = NULL; \
lbl: \
    (out) = (cast)_res; \
} while (0)
#define SEARCH_DMD_SEC(dmd, name, out, cast, lbl) do { \
    u32 _sc = (dmd)->sectionCount; \
    SEARCH_DMD_SEC_SC(dmd, _sc, name, out, cast, lbl); \
} while (0)
        {
            u32 _sc0 = dmd->sectionCount;
            SEARCH_DMD_SEC_SC(dmd, _sc0, lbl_80328e0c + 0x16b, info, MapDmdInfo *, _sec_info);
            SEARCH_DMD_SEC_SC(dmd, _sc0, lbl_80328e0c + 0x177, wp->texTable, u32 *, _sec_tex);
        }
        SEARCH_DMD_SEC(dmd, lbl_80328e0c + 0x185, wp->lightTable, MapLightTable *, _sec_light);
        SEARCH_DMD_SEC(dmd, lbl_80328e0c + 0x191, wp->fogTable, MapFogData *, _sec_fog);
        SEARCH_DMD_SEC(dmd, lbl_80328e0c + 0x19b, wp->camTable, void *, _sec_cam);
        SEARCH_DMD_SEC(dmd, lbl_80328e0c + 0x1af, wp->animTable, void *, _sec_anim);

        {
            MapDmdJoint *root = info->rootJoint;
            const char *name = info->mapJointName;
            if (name[0] != '|') {
                jointMap = (u8 *)mapSearchDmdJointSub(root, name);
            } else {
                const char *sep = lbl_80328e0c + 0x1b9;
                jointMap = mapSearchDmdJointSub2((u8 *)root, name, sep);
            }
        }
        {
            MapDmdJoint *root = info->rootJoint;
            const char *name = info->hitJointName;
            if (name[0] != '|') {
                jointHit = (u8 *)mapSearchDmdJointSub(root, name);
            } else {
                const char *sep = lbl_80328e0c + 0x1b9;
                jointHit = mapSearchDmdJointSub2((u8 *)root, name, sep);
            }
        }

        if (strcmp(info->version, lbl_80328e0c + 0x1bb) != 0) {
            __assert2(lbl_80328e0c, 0x686, lbl_80328e0c + 0x1c3, lbl_80328e0c + 0x1e9);
        }

        PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
        wCur = (MapLoadWork *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
        jointCount = mapGetJoints(jointMap);
        wCur->jointCount = jointCount;
        allocSize = ((u32)(jointCount * 0x144) + 0x1fU) & ~0x1fU;
        wCur->objs = __memAlloc(1, allocSize);
        memset(wCur->objs, 0, allocSize);

        wp->rootObj = mapEntrySub(jointMap, NULL, &mtx, 1, 0);
        wp->hitRoot = hitEntry(jointHit, &mtx, 0);

        for (i = 0; i < wp->lightTable->count; i++) {
            MapLightData *light = wp->lightTable->lights[i];
            Vec3 pos;
            s32 type = 1;
            u32 flags = 0;
            const char *typeName;
            MapGXColor col;
            PSVECScale(&light->pos, &pos, 10.0f);
            typeName = light->typeName;
            if (strcmp(typeName, lbl_80328e0c + 0x20c) == 0) {
                type = 0;
            } else if (strcmp(typeName, lbl_80328e0c + 0x219) == 0) {
                type = 1;
            } else if (strcmp(typeName, lbl_80328e0c + 0x224) == 0) {
                type = 2;
            } else if (strcmp(typeName, lbl_80328e0c + 0x235) == 0) {
                type = 3;
            }
            if (light->magic == 0x012d60d8U) {
                flags = light->flags;
            }
            col = light->color;
            lightEntry(light->name, type, &pos, &light->rot, &col,
                       light->f30, light->f34, light->u38, flags);
        }

        *(MapGXColor *)((u8 *)lbl_805adff0 + 0x6a8) = (MapGXColor){ 112, 112, 112, 255 };

        if (wp->fogTable != NULL) {
            wp->fogEnabled = wp->fogTable->enabled;
            wp->fogType = wp->fogTable->type;
            wp->fogStartZ = wp->fogTable->startZ;
            wp->fogEndZ = wp->fogTable->endZ;
            wp->fogColor = wp->fogTable->color;
            if (wp->fogEnabled != 0) {
                wp->flags |= 1U;
            }
        } else {
            wp->fogEnabled = 0;
            wp->fogType = 0;
            wp->fogStartZ = 0.0f;
            wp->fogEndZ = 0.0f;
            wp->fogColor = (MapGXColor){ 0, 0, 0, 0 };
            wp->flags &= ~1U;
        }

        wp->fog2Enabled = 0;
        wp->fog2Type = 0;
        wp->fog2StartZ = 1.0f;
        wp->fog2EndZ = 8192.0f;
        wp->fog2Color = (MapGXColor){ 255, 255, 255, 0 };

        mapBuildTexture(wp->rootObj, wp->tplData, wp->texTable);

        for (i = 0; i < 2; i++) {
            Vec3 maxPos;
            Vec3 minPos;
            if (i == 0) {
                mapGetBoundingBox(0, &maxPos, &minPos);
            } else {
                hitGetMapEntryBbox(0, &maxPos, &minPos);
            }
            wp->bbox[i][0] = (Vec3){ minPos.x, minPos.y, minPos.z };
            wp->bbox[i][1] = (Vec3){ maxPos.x, minPos.y, minPos.z };
            wp->bbox[i][2] = (Vec3){ minPos.x, maxPos.y, minPos.z };
            wp->bbox[i][3] = (Vec3){ minPos.x, minPos.y, maxPos.z };
            wp->bbox[i][4] = (Vec3){ maxPos.x, maxPos.y, minPos.z };
            wp->bbox[i][5] = (Vec3){ minPos.x, maxPos.y, maxPos.z };
            wp->bbox[i][6] = (Vec3){ maxPos.x, minPos.y, maxPos.z };
            wp->bbox[i][7] = (Vec3){ maxPos.x, maxPos.y, maxPos.z };
        }

        makeDisplayList(0);
        func_800808f0(0);
        *(s32 *)((u8 *)lbl_805adff0 + 0x6a0) = 0;
        wp->active = 1;
        mapEntryAnimation(0);
        return 1;
        }
    }

    return 0;
}


typedef enum MapTevStage { MAP_TEVSTAGE0 = 0 } MapTevStage;
typedef enum MapTexCoord { MAP_TEXCOORD0 = 0 } MapTexCoord;
typedef enum MapTexMap { MAP_TEXMAP0 = 0 } MapTexMap;
void mapSetMaterialTev(s32 numTex, s32 mode, u32 attr, u32 flags, f32 (*mtx)[4], u8 *obj);
void mapSetMaterialTev(s32 numTex, s32 mode, u32 attr, u32 flags, f32 (*mtx)[4], u8 *obj) {
    static const u32 _tev_rodata_pre[8] = { 1, 2, 3, 0, 1, 2, 3, 0 };
    (void)_tev_rodata_pre;
    static const u32 texMtxIds[10] = { 30, 33, 36, 39, 42, 45, 48, 51, 54, 57 };
    static const u32 _tev_rodata_gap[12] = { 0, 1, 2, 0, 1, 2, 4, 8, 16, 32, 64, 128 };
    (void)_tev_rodata_gap;
    MapTexMap texMap = (MapTexMap)numTex;
    MapTexCoord texCoord = (MapTexCoord)numTex;
    MapTevStage stage;
    s32 indStages = 0;

    if (numTex > 0) {
        switch (mode) {
            case 0:
                GXSetTevOrder(0, 0, 0, 4);
                GXSetTevOp(0, 0);
                GXSetTevSwapMode(0, 0, 0);
                stage = (MapTevStage)1;
                break;
            case 1:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0, 8, 9, 0xf);
                GXSetTevAlphaIn(1, 7, 7, 7, 0);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 2:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0xf, 0, 9, 0xf);
                GXSetTevAlphaIn(1, 7, 0, 4, 7);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 12:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 7);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0xf, 0xf, 0xf, 0);
                GXSetTevAlphaIn(1, 7, 7, 7, 4);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 3:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0, 0xf, 9, 0xf);
                GXSetTevAlphaIn(1, 0, 7, 4, 7);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 4:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0xf, 0, 8, 0xf);
                GXSetTevAlphaIn(1, 7, 0, 4, 7);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0, 0, 0xff);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 8, 0, 1, 0xf);
                GXSetTevAlphaIn(2, 7, 7, 7, 4);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 5:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 1);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 1);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 2);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 2);
                GXSetTevColorIn(1, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(1, 7, 7, 7, 4);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 2, 2, 0xff);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 2, 4, 9, 0xf);
                GXSetTevAlphaIn(2, 1, 2, 4, 7);
                GXSetTevSwapMode(2, 0, 0);
                GXSetTevOrder(3, 0xff, 0xff, 4);
                GXSetTevColorOp(3, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
                GXSetTevColorIn(3, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(3, 7, 0, 5, 7);
                GXSetTevSwapMode(3, 0, 0);
                stage = (MapTevStage)4;
                break;
            case 6:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0, 8, 1, 0xf);
                GXSetTevAlphaIn(1, 7, 4, 0, 7);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            case 7:
                GXSetTevOrder(0, 0, 0, 0xff);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
                GXSetTevAlphaIn(0, 7, 7, 7, 4);
                GXSetTevSwapMode(0, 0, 0);
                GXSetTevOrder(1, 1, 1, 0xff);
                GXSetTevColorOp(1, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
                GXSetTevColorIn(1, 0, 8, 9, 0xf);
                GXSetTevAlphaIn(1, 0, 7, 4, 4);
                GXSetTevSwapMode(1, 0, 0);
                GXSetTevOrder(2, 0xff, 0xff, 4);
                GXSetTevColorOp(2, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
                GXSetTevColorIn(2, 0xf, 0, 0xa, 0xf);
                GXSetTevAlphaIn(2, 7, 0, 5, 7);
                GXSetTevSwapMode(2, 0, 0);
                stage = (MapTevStage)3;
                break;
            default:
                GXSetTevOrder(0, 0, 0, 4);
                GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
                GXSetTevColorIn(0, 0xf, 0xa, 8, 0xf);
                GXSetTevAlphaIn(0, 7, 5, 4, 7);
                GXSetTevSwapMode(0, 0, 0);
                stage = (MapTevStage)1;
                break;
        }
    } else {
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetTevSwapMode(0, 0, 0);
        stage = (MapTevStage)1;
    }

    GXSetTevKColorSel(stage, 0xc);
    GXSetTevKAlphaSel(stage, 0x1c);
    GXSetTevOrder(stage, 0xff, 0xff, 0xff);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 0xf, 0, 0xe, 0xf);
    GXSetTevAlphaIn(stage, 7, 0, 6, 7);
    GXSetTevSwapMode(stage, 0, 0);
    stage = (MapTevStage)(stage + 1);
    GXSetTevOrder(stage, 0xff, 0xff, 0xff);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 0, 2, 3, 0xf);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevSwapMode(stage, 0, 0);
    stage = (MapTevStage)(stage + 1);
    if (flags & 0x2000U) {
        GXSetTevColorIn(stage - 1, 0xf, 0xf, 0xf, 0xf);
        GXSetTevAlphaIn(stage - 1, 7, 7, 7, 0);
    }

    if ((attr & 4U) && shadowGetCharShadowProjection() != 0 && shadowGetCharShadowTexObj() != NULL) {
        MapColor shadowCol = shadowGetCharShadowColor();
        f32 tmpMtx[3][4];
        PSMTXConcat(shadowGetCharShadowProjTexMtx(), mtx, tmpMtx);
        GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
        GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
        GXLoadTexObj(shadowGetCharShadowTexObj(), texMap);
        GXSetTevOrder(stage, texCoord, texMap, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 0, 0xe, 8, 0xf);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevSwapMode(stage, 0, 0);
        GXSetTevKColor(1, shadowCol);
        GXSetTevKColorSel(stage, 0xd);
        texMap = (MapTexMap)(texMap + 1);
        stage = (MapTevStage)(stage + 1);
        texCoord = (MapTexCoord)texMap;
    }

    if ((attr & 0x10000U) && shadowGetDepthShadowTexObj() != NULL) {
        void *shadowTex = shadowGetDepthShadowTexObj();
        f32 (*depthMtx)[4] = shadowGetDepthShadowDepthMtx();
        f32 (*projMtx)[4] = shadowGetDepthShadowProjTexMtx();
        MapColor shadowCol = shadowGetDepthShadowColor();
        u8 *cfg = shadowGetDepthShadowConfig();
        f32 tmpMtx[3][4];
        switch (*(s32 *)(cfg + 0x3c)) {
            case 0:
                GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevAlphaOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 0xf, 0xf, 8);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp8TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0, 8, 0xc, 0xf);
                GXSetTevColorOp(stage, 8, 0, 0, 0, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, 0xff, 0xff, 0xff);
                GXSetTevColorIn(stage, 0xf, 0xe, 0, 2);
                GXSetTevColorOp(stage, 1, 0, 0, 1, 0);
                GXSetTevKColor(1, shadowCol);
                GXSetTevKColorSel(stage, 0xd);
                GXSetTevAlphaIn(stage, 7, 7, 7, 1);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                stage = (MapTevStage)(stage + 1);
                break;
            case 1:
                GXSetTevColor(2, (MapColor){ 0xff, 0, 0, 0 });
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 8, 4, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp8TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                break;
            case 2:
                GXSetTevColor(2, (MapColor){ 0xff, 0, 0, 0 });
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 8, 4, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                break;
            case 3:
                GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevAlphaOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevSwapModeTable(1, 0, 3, 2, 3);
                GXSetTevSwapModeTable(2, 3, 1, 2, 3);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 0xf, 0xf, 8);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 1);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp16TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0, 8, 0xc, 0xf);
                GXSetTevColorOp(stage, 0xa, 0, 0, 0, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 2);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, 0xff, 0xff, 4);
                GXSetTevColorIn(stage, 0xf, 0xe, 0, 2);
                GXSetTevColorOp(stage, 1, 0, 0, 1, 0);
                GXSetTevKColor(1, shadowCol);
                GXSetTevKColorSel(stage, 0xd);
                GXSetTevAlphaIn(stage, 7, 7, 7, 1);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                stage = (MapTevStage)(stage + 1);
                break;
            case 4:
                GXSetTevColor(2, (MapColor){ 0xff, 0xff, 0, 0 });
                GXSetTevSwapModeTable(1, 3, 1, 2, 3);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 8, 4, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 1);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp16TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                break;
            case 5:
                GXSetTevColor(2, (MapColor){ 0xff, 0xff, 0, 0 });
                GXSetTevSwapModeTable(1, 0, 3, 2, 3);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 8, 4, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 0);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 1);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                break;
        }
    }

    if ((attr & 0x20000U) && shadowGetProjShadowTexObj() != NULL) {
        void *shadowTex = shadowGetProjShadowTexObj();
        f32 (*projMtx)[4] = shadowGetProjShadowProjTexMtx();
        MapColor shadowCol = shadowGetProjShadowColor();
        f32 tmpMtx[3][4];
        shadowGetProjShadowConfig();
        GXSetTevOrder(stage, texCoord, texMap, 0xff);
        GXSetTevColorIn(stage, 0, 0xe, 9, 0xf);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 6, 4, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(stage, 0, 0);
        GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
        GXLoadTexObj(shadowTex, texMap);
        PSMTXConcat(projMtx, mtx, tmpMtx);
        GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
        GXSetTevKColor(1, shadowCol);
        GXSetTevKColorSel(stage, 0xd);
        GXSetTevKAlphaSel(stage, 0x1d);
        stage = (MapTevStage)(stage + 1);
        texMap = (MapTexMap)(texMap + 1);
        texCoord = (MapTexCoord)(texCoord + 1);
    }

    if ((attr & 0x40000U) && shadowGetDepthShadowTexObj() != NULL) {
        void *shadowTex = shadowGetDepthShadowTexObj();
        f32 (*depthMtx)[4] = shadowGetDepthShadowDepthMtx();
        f32 (*projMtx)[4] = shadowGetDepthShadowProjTexMtx();
        MapColor shadowCol = shadowGetDepthShadowColor();
        u8 *cfg = shadowGetDepthShadowConfig();
        f32 tmpMtx[3][4];
        switch (*(s32 *)(cfg + 0x3c)) {
            case 0:
                GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevAlphaOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 0xf, 0xf, 8);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp8TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0, 8, 0xc, 0xf);
                GXSetTevColorOp(stage, 8, 0, 0, 0, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, 0xff, 0xff, 4);
                GXSetTevColorIn(stage, 2, 0xe, 0, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 6);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTevKColor(1, shadowCol);
                GXSetTevKColorSel(stage, 0xd);
                GXSetTevKAlphaSel(stage, 0x1d);
                stage = (MapTevStage)(stage + 1);
                break;
            case 3:
                GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevAlphaOp(stage - 1, 0, 0, 0, 1, 1);
                GXSetTevSwapModeTable(1, 0, 3, 2, 3);
                GXSetTevSwapModeTable(2, 3, 1, 2, 3);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0xf, 0xf, 0xf, 8);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 1);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowGetRamp16TexObj(), texMap);
                PSMTXConcat(depthMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, texCoord, texMap, 0xff);
                GXSetTevColorIn(stage, 0, 8, 0xc, 0xf);
                GXSetTevColorOp(stage, 0xa, 0, 0, 0, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 7);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 2);
                GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
                GXLoadTexObj(shadowTex, texMap);
                PSMTXConcat(projMtx, mtx, tmpMtx);
                GXLoadTexMtxImm(tmpMtx, texMtxIds[texMap], 0);
                stage = (MapTevStage)(stage + 1);
                texMap = (MapTexMap)(texMap + 1);
                texCoord = (MapTexCoord)(texCoord + 1);
                GXSetTevOrder(stage, 0xff, 0xff, 4);
                GXSetTevColorIn(stage, 2, 0xe, 0, 0xf);
                GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
                GXSetTevAlphaIn(stage, 7, 7, 7, 6);
                GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
                GXSetTevSwapMode(stage, 0, 0);
                GXSetTevKColor(1, shadowCol);
                GXSetTevKColorSel(stage, 0xd);
                GXSetTevKAlphaSel(stage, 0x1d);
                stage = (MapTevStage)(stage + 1);
                break;
        }
    }

    if (flags & 0x8000U) {
        f32 eye[3] = { 0.0f, 0.0f, 1.0f };
        f32 up[3] = { 1.0f, 1.0f, 0.0f };
        f32 target[3] = { 0.0f, 0.0f, 0.0f };
        u8 texObj[0x20];
        f32 orthoMtx[3][4];
        f32 lookMtx[3][4];
        s32 val;

        val = (s32)((127.0f * (1.0f - (f32)cos((1.5707963705062866f * (f32)*(u32 *)(gp + 0x14)) / 30.0f))) / 2.0f + 128.0f);
        effGetTexObj(0x22, texObj);
        GXLoadTexObj(texObj, texMap);
        C_MTXLightOrtho(orthoMtx, -2.0f, 2.0f, -2.0f, 2.0f, 0.5f, 0.5f, (f32)*(u32 *)(gp + 0x14) / 50.0f, 0.5f);
        C_MTXLookAt(lookMtx, eye, up, target);
        PSMTXConcat(orthoMtx, lookMtx, orthoMtx);
        GXLoadTexMtxImm(orthoMtx, texMtxIds[texMap], 0);
        GXSetTexCoordGen2(texCoord, 0, 0, texMtxIds[texMap], 0, 0x7dU);
        GXSetTevOrder(stage, texCoord, texMap, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 8, 0, 0xe, 0xf);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevSwapMode(stage, 0, 0);
        GXSetTevKColor(1, (MapColor){ (u8)val, (u8)val, (u8)val, 0xff });
        GXSetTevKColorSel(stage, 0xd);
        stage = (MapTevStage)(stage + 1);
        texMap = (MapTexMap)(texMap + 1);
        texCoord = (MapTexCoord)(texCoord + 1);
    }

    {
        u8 *active = *(u8 **)((u8 *)lbl_805adff0 + 0x6a4);
        if (active != NULL && *(void (**)(MapTevCbInfo *))(active + 0x140) != NULL) {
            MapTevCbInfo info;
            info.entry = active;
            info.obj = NULL;
            info.mtx = mtx;
            info.mode = mode;
            info.stage = stage;
            info.texMap = texMap;
            info.texCoord = texCoord;
            info.indStages = 0;
            (*(void (**)(MapTevCbInfo *))(*(u8 **)((u8 *)lbl_805adff0 + 0x6a4) + 0x140))(&info);
            stage = (MapTevStage)info.stage;
            texMap = (MapTexMap)info.texMap;
            texCoord = (MapTexCoord)info.texCoord;
            indStages = info.indStages;
        }
    }

    if (flags & 0x100000U) {
        MapTevCbInfo info;
        info.entry = *(void **)((u8 *)lbl_805adff0 + 0x6a4);
        info.obj = NULL;
        info.mtx = mtx;
        info.mode = mode;
        info.stage = stage;
        info.texMap = texMap;
        info.texCoord = texCoord;
        info.indStages = indStages;
        func_802498f4(&info, 0);
        stage = (MapTevStage)info.stage;
        texMap = (MapTexMap)info.texMap;
        texCoord = (MapTexCoord)info.texCoord;
        indStages = info.indStages;
    }

    if (obj != NULL && *(void (**)(MapTevCbInfo *, void *))(obj + 0x108) != NULL) {
        MapTevCbInfo info;
        info.entry = NULL;
        info.obj = obj;
        info.mtx = mtx;
        info.mode = mode;
        info.stage = stage;
        info.texMap = texMap;
        info.texCoord = texCoord;
        info.indStages = indStages;
        (*(void (**)(MapTevCbInfo *, void *))(obj + 0x108))(&info, *(void **)(obj + 0x10c));
        stage = (MapTevStage)info.stage;
        texCoord = (MapTexCoord)info.texCoord;
        indStages = info.indStages;
    }

    GXSetNumTexGens((u8)texCoord);
    GXSetNumTevStages((u8)stage);
    GXSetNumIndStages((u8)indStages);
}


extern void OSPanic(const char *file, s32 line, const char *fmt, ...);
extern f32 PSVECSquareDistance(const void *a, const void *b);

u8 *_mapEnt(u8 *joint, u8 *parent, const void *mtx, s32 isSub) {
    f32 mtxT[3][4];
    f32 mtxS[3][4];
    f32 mtxRX[3][4];
    f32 mtxRY[3][4];
    f32 mtxRZ[3][4];
    Vec3 v1;
    Vec3 v2;
    u8 *w = (u8 *)lbl_805adff0;
    u8 *sub = w + *(s32 *)(w + 0x698) * 0x34c + isSub * 0x1a4;
    s32 count = *(s32 *)(sub + 0x180);
    u8 *obj = *(u8 **)(sub + 0x184);
    s32 i;

    for (i = 0; i < count; i++, obj += 0x144) {
        if (*(void **)(obj + 0xc) == NULL) {
            break;
        }
    }

    *(u32 *)obj = 0;
    *(u8 **)(obj + 0xc) = joint;
    *(s16 *)(obj + 0xea) = (s16)isSub;

    PSMTXTrans(mtxT, *(f32 *)(joint + 0x30), *(f32 *)(joint + 0x34), *(f32 *)(joint + 0x38));
    PSMTXScale(mtxS, *(f32 *)(joint + 0x18), *(f32 *)(joint + 0x1c), *(f32 *)(joint + 0x20));
    PSMTXRotRad(mtxRX, 'x', 0.017453292f * *(f32 *)(joint + 0x24));
    PSMTXRotRad(mtxRY, 'y', 0.017453292f * *(f32 *)(joint + 0x28));
    PSMTXRotRad(mtxRZ, 'z', 0.017453292f * *(f32 *)(joint + 0x2c));
    PSMTXConcat(mtxT, mtxRZ, mtxT);
    PSMTXConcat(mtxT, mtxRY, mtxT);
    PSMTXConcat(mtxT, mtxRX, mtxT);
    PSMTXConcat(mtxT, mtxS, obj + 0x58);
    PSMTXConcat(mtx, obj + 0x58, obj + 0x28);
    PSMTXIdentity(obj + 0xb8);

    *(u32 *)obj |= 0x100U;
    obj[9] = 5;
    *(s16 *)(obj + 0xe8) = -1;
    *(u8 **)(obj + 0xec) = parent;
    *(u32 *)(obj + 0xf4) = 0;
    *(u32 *)(obj + 0xf0) = 0;

    if (*(u8 **)(joint + 0x58) != NULL) {
        if ((*(u8 **)(joint + 0x58))[2] & 1) {
            *(u32 *)obj |= 8U;
        }
        switch ((*(u8 **)(joint + 0x58))[0]) {
            case 0: {
                s32 k, cnt2 = 0, cnt1 = 0;
                for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c); i++) {
                    u8 t = (*(u8 **)(*(u8 **)(obj + 0xc) + i * 8 + 0x60))[0xa];
                    if (t == 2) {
                        cnt2++;
                    } else if (t == 1) {
                        cnt1++;
                    }
                    for (k = 0; k < 8; k++) {
                        u8 *tex = *(u8 **)(*(u8 **)(*(u8 **)(obj + 0xc) + i * 8 + 0x60) + k * 4 + 0xc);
                        if (!tex) {
                            break;
                        }
                        t = tex[0xa];
                        if (t == 2) {
                            cnt2++;
                        } else if (t == 1) {
                            cnt1++;
                        }
                    }
                }
                if (cnt2) {
                    obj[8] = 0xa;
                } else if (cnt1) {
                    obj[8] = 7;
                } else {
                    obj[8] = 4;
                }
                break;
            }
            case 1: {
                s32 m = 4;
                if (*(u32 *)obj & 8U) {
                    m = 0;
                }
                obj[8] = (u8)m;
                break;
            }
            case 2: {
                s32 m = 7;
                if (*(u32 *)obj & 8U) {
                    m = 1;
                }
                obj[8] = (u8)m;
                break;
            }
            case 3: {
                s32 m = 0xa;
                if (*(u32 *)obj & 8U) {
                    m = 2;
                }
                obj[8] = (u8)m;
                break;
            }
        }

        if ((*(u8 **)(joint + 0x58))[2] & 2) {
            *(u32 *)obj |= 0x10U;
            if ((*(u8 **)(joint + 0x58))[2] & 0x10) {
                *(u32 *)obj |= 0x800U;
            }
            switch ((*(u8 **)(joint + 0x58))[0]) {
                case 0:
                    obj[8] = 0xa;
                    break;
                case 1:
                    obj[8] = 4;
                    break;
                case 2:
                    obj[8] = 7;
                    break;
                case 3:
                default:
                    obj[8] = 0xa;
                    break;
            }
        }

        if (*(u32 *)obj & 0x10U) {
            if (parent != NULL && ((*(u32 *)parent & 0x10U) || (*(u32 *)parent & 0x20U))) {
                *(u32 *)obj &= ~0x10U;
            }
        } else {
            if (parent != NULL && ((*(u32 *)parent & 0x10U) || (*(u32 *)parent & 0x20U))) {
                *(u32 *)obj |= 0x20U;
                if (*(u32 *)parent & 0x800U) {
                    *(u32 *)obj |= 0x800U;
                }
            }
        }

        if ((*(u8 **)(joint + 0x58))[2] & 4) {
            *(u32 *)obj |= 4U;
        }
    } else {
        OSPanic(lbl_80328e0c, 0x31f, lbl_80328e0c + 9);
    }

    if (*(s32 *)(joint + 0x5c) != 0) {
        PSVECAdd((const Vec3 *)(joint + 0x3c), (const Vec3 *)(joint + 0x48), (Vec3 *)(obj + 0x1c));
        PSVECScale((const Vec3 *)(obj + 0x1c), (Vec3 *)(obj + 0x1c), 0.5f);
    } else {
        *(f32 *)(obj + 0x1c) = *(f32 *)(joint + 0x30);
        *(f32 *)(obj + 0x20) = *(f32 *)(joint + 0x34);
        *(f32 *)(obj + 0x24) = *(f32 *)(joint + 0x38);
    }

    if (*(s32 *)(joint + 0x5c) != 0) {
        PSMTXMultVec(obj + 0x28, (const Vec3 *)(obj + 0x1c), &v1);
        PSMTXMultVec(obj + 0x28, (const Vec3 *)(joint + 0x48), &v2);
        if (PSVECSquareDistance(&v1, &v2) < 20000.0f) {
            *(u32 *)obj |= 2U;
        }
    }

    {
        MapColor c1 = { 0xff, 0xff, 0xff, 0xff };
        *(MapColor *)(obj + 0x10) = c1;
        {
            MapColor c2 = { 0xff, 0xff, 0xff, 0xff };
            *(MapColor *)(obj + 0x14) = c2;
        }
        obj[0x18] = 0xff;
        obj[0x19] = 0;
        obj[0x1a] = 0;
        obj[0x1b] = 0xff;
        *(u32 *)(obj + 4) |= 0x20U;
    }
    return obj;
}


extern f32 func_80058388(s32 camId);
extern f32 PSVecMag(const Vec3 *v);
extern void PSVECNormalize(const Vec3 *src, Vec3 *dst);
extern s32 func_802498b0(void);
extern void PSMTXMultVecArray(void *m, const Vec3 *src, Vec3 *dst, u32 count);
extern void PSMTX44MultVecArray(void *m, const Vec3 *src, Vec3 *dst, u32 count);
extern void *marioGetPtr(void);
extern f32 PSVECDotProduct(const Vec3 *a, const Vec3 *b);
extern f32 dispCalcZ(const Vec3 *pos);
extern void dispEntry(s32 camId, u8 renderMode, f32 order, void *cb, void *param);
extern s32 func_800352b4(s16 id);
extern u8 *func_800352cc(s32 idx);

static inline s32 mapObjCheckMode7(u8 *obj) {
    u8 a = *(u8 *)(obj + 0x18);
    u8 b = *(u8 *)(obj + 0x1a);
    if (a == 0 && b == 0xff) {
        return 1;
    }
    return 0;
}

void mapDisp(void);
void mapDisp(void) {
    u8 *work = (u8 *)&lbl_805adff0->works[lbl_805adff0->activeIdx];
    u8 *cam = (u8 *)camGetPtr(5);
    f32 nearZ = func_80058388(5);
    Vec3 camDir;
    u8 *entry;
    u8 *obj;
    s32 j;
    s32 i;

    if (lbl_805adff0->dispOff != 0) {
        return;
    }

    camDir.x = -*(f32 *)(cam + 0x74);
    camDir.z = -*(f32 *)(cam + 0x7c);
    camDir.y = 0.0f;
    if (PSVecMag(&camDir)) {
        PSVECNormalize(&camDir, &camDir);
    } else {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        camDir = zero;
    }

    entry = work;
    for (i = 0; i < *(s32 *)work; entry += 0x1a4, i++) {
        if (*(void **)(entry + 0xb8) != NULL) {
            f32 scaleMtx[3][4];
            PSMTXScale(scaleMtx, 10.0f, 10.0f, 10.0f);
            mapReCalcMatrix(*(u8 **)(entry + 0xb8), scaleMtx, 0);
        }
        obj = *(u8 **)(entry + 0x184);
        for (j = 0; j < *(s32 *)(entry + 0x180); j++, obj += 0x144) {
            f32 mvMtx[3][4];
            Vec3 worldPos;
            f32 dObj, dMario;
            f32 objX, marioX;
            u8 *cam2;
            u8 drawMode;
            u32 f0 = *(u32 *)obj;
            *(u32 *)obj = f0 & ~0x00100000U;
            if (f0 & 0x00000400U) {
                continue;
            }
            if ((*(u32 *)(obj + 4) & 0x00200000U) && func_802498b0() == 0) {
                continue;
            }
            if ((*(u32 *)obj & 1U) && *(s16 *)(obj + 0xe8) == -1) {
                continue;
            }
            if ((*(u32 *)(obj + 4) & 0x4000U) && *(s16 *)(obj + 0xe8) == -1) {
                continue;
            }
            if ((*(u32 *)obj & 0x2000U) && *(u8 *)(obj + 0x13) == 0) {
                continue;
            }
            if ((*(u32 *)(obj + 4) & 0x2000U) && *(u8 *)(obj + 0x17) == 0) {
                continue;
            }
            if (*(u32 *)obj & 0x4000U) {
                *(s16 *)(obj + 0xfc) = 0;
                *(s16 *)(obj + 0xfe) = 0;
                *(s16 *)(obj + 0xf8) = 0;
                *(s16 *)(obj + 0xfa) = 0;
            }
            if ((*(u32 *)obj & 0x20U) && *(s16 *)(obj + 0xe8) == -1) {
                continue;
            }
            if (!(*(u32 *)obj & 0x10U) && *(s32 *)(*(u8 **)(obj + 0xc) + 0x5c) < 1) {
                continue;
            }
            if (!(*(u32 *)obj & 0x20000000U) && (*(u16 *)(entry + 4) & 2U) && *(u8 *)(entry + 0x1d) == 0) {
                continue;
            }
            if (!(*(u32 *)obj & 0x40000000U) && (*(u16 *)(entry + 4) & 4U) && *(u8 *)(entry + 0x21) == 0) {
                continue;
            }

            PSMTXConcat((void *)(cam + 0x54), (void *)(obj + 0x28), mvMtx);
            if ((*(u32 *)obj & 2U) && *(s32 *)((u8 *)lbl_805adff0 + 0x69c) == 0) {
                u8 *joint = *(u8 **)(obj + 0xc);
                Vec3 corners[8];
                s32 k;
                Vec3 *p;
                {
                    Vec3 c0 = {*(f32 *)(joint + 0x48), *(f32 *)(joint + 0x4c), *(f32 *)(joint + 0x50)};
                    corners[0] = c0;
                    Vec3 c1 = {*(f32 *)(joint + 0x48), *(f32 *)(joint + 0x4c), *(f32 *)(joint + 0x44)};
                    corners[1] = c1;
                    Vec3 c2 = {*(f32 *)(joint + 0x48), *(f32 *)(joint + 0x40), *(f32 *)(joint + 0x50)};
                    corners[2] = c2;
                    Vec3 c3 = {*(f32 *)(joint + 0x48), *(f32 *)(joint + 0x40), *(f32 *)(joint + 0x44)};
                    corners[3] = c3;
                    Vec3 c4 = {*(f32 *)(joint + 0x3c), *(f32 *)(joint + 0x4c), *(f32 *)(joint + 0x50)};
                    corners[4] = c4;
                    Vec3 c5 = {*(f32 *)(joint + 0x3c), *(f32 *)(joint + 0x4c), *(f32 *)(joint + 0x44)};
                    corners[5] = c5;
                    Vec3 c6 = {*(f32 *)(joint + 0x3c), *(f32 *)(joint + 0x40), *(f32 *)(joint + 0x50)};
                    corners[6] = c6;
                    Vec3 c7 = {*(f32 *)(joint + 0x3c), *(f32 *)(joint + 0x40), *(f32 *)(joint + 0x44)};
                    corners[7] = c7;
                }
                PSMTXMultVecArray(mvMtx, corners, corners, 8);
                PSMTX44MultVecArray((void *)(cam + 0x94), corners, corners, 8);
                p = corners;
                for (k = 0; k < 8; k++, p++) {
                    if (!(p->z <= nearZ || p->z > 0.0f ||
                          p->x < -1.0f || p->x > 1.0f ||
                          p->y < -1.0f || p->y > 1.0f)) {
                        break;
                    }
                }
                if (k >= 8) {
                    continue;
                }
            }

            PSMTXMultVec((void *)(obj + 0x28), (Vec3 *)(obj + 0x1c), &worldPos);
            marioX = *(f32 *)((u8 *)marioGetPtr() + 0x5c);
            objX = worldPos.x;
            cam2 = (u8 *)camGetPtr(5);
            if (*(f32 *)(cam2 + 0x74) <= 0.0f) {
                func_8007ee24(obj + 0x18, obj + 0x19, obj + 0x1a, objX, marioX);
            } else {
                func_8007eff0(obj + 0x18, obj + 0x19, obj + 0x1a, objX, marioX);
            }

            *(u8 *)(obj + 0x18) = (u8)(255.0f * *(f32 *)(cam2 + 0xec) + (f32)*(u8 *)(obj + 0x18) * *(f32 *)(cam2 + 0xe8));
            *(u8 *)(obj + 0x19) = (u8)((f32)*(u8 *)(obj + 0x19) * *(f32 *)(cam2 + 0xe8));
            *(u8 *)(obj + 0x1a) = (u8)((f32)*(u8 *)(obj + 0x1a) * *(f32 *)(cam2 + 0xe8));

            dObj = PSVECDotProduct(&camDir, &worldPos);
            dMario = PSVECDotProduct(&camDir, (Vec3 *)((u8 *)marioGetPtr() + 0x5c));
            if (dObj > dMario) {
                if (*(u32 *)(obj + 4) & 0x10U) {
                    *(u8 *)(obj + 0x18) = 0xff;
                    *(u8 *)(obj + 0x19) = 0;
                    *(u8 *)(obj + 0x1a) = 0;
                }
            } else {
                if (*(u32 *)(obj + 4) & 0x20U) {
                    *(u8 *)(obj + 0x18) = 0xff;
                    *(u8 *)(obj + 0x19) = 0;
                    *(u8 *)(obj + 0x1a) = 0;
                }
            }
            if (*(u32 *)gp & 8U) {
                *(u8 *)(obj + 0x18) = 0xff;
                *(u8 *)(obj + 0x19) = 0;
                *(u8 *)(obj + 0x1a) = 0;
            }

            drawMode = *(u8 *)(obj + 8);
            if (*(s32 *)(*(u8 **)(obj + 0xc) + 0x5c) > 0) {
                if (mapTestXLU(*(u32 *)obj, *(u32 *)(obj + 4), *(MapColor *)(obj + 0x10), *(MapColor *)(obj + 0x14), *(u8 *)(obj + 0x18), *(u8 *)(obj + 0x19), *(u8 *)(obj + 0x1a)) != 0) {
                    drawMode = 10;
                }
                if (mapObjCheckMode7(obj) != 0) {
                    drawMode = 7;
                }
            }

            if (*(u32 *)obj & 0x4000U) {
                dispEntry(1, 0, 5000.0f, !(*(u32 *)obj & 0x10U) ? (void *)mapDispMapObj_bbox : (void *)mapDispMapGrp_bbox, obj);
            }
            if (*(s16 *)(obj + 0xe8) != -1) {
                void *cb = !(*(u32 *)obj & 0x10U) ? (void *)mapDispMapObj_off : (void *)mapDispMapGrp_off;
                dispEntry(*(s32 *)(func_800352cc(func_800352b4(*(s16 *)(obj + 0xe8))) + 0x14), drawMode, dispCalcZ((Vec3 *)(obj + 0x1c)), cb, obj);
            }
            if (!(*(u32 *)obj & 1U) && !(*(u32 *)(obj + 4) & 0x4000U)) {
                void *cb = !(*(u32 *)obj & 0x10U) ? (void *)mapDispMapObj : (void *)mapDispMapGrp;
                f32 z = dispCalcZ((Vec3 *)(obj + 0x1c));
                dispEntry(*(u8 *)(obj + 9), drawMode, z, cb, obj);
                *(u32 *)obj |= 0x00100000U;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif


void mapObjGetPos(const char *name, Vec3 *outPos) {
    s32 count = 0;
    Vec3 sum = { 0.0f, 0.0f, 0.0f };
    MapObj *obj = _inlineGetMapObj(name);
    if (obj == NULL) {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        *outPos = zero;
        return;
    }
    mapObjGetPosSub((u8 *)obj, &sum, &count, 0);
    PSVECScale(&sum, outPos, 1.0f / (f32)count);
}

extern "C" void hitReinit(void);
extern "C" void lightReInit(void);
extern "C" void envReInit(void);

extern "C" void mapUnLoad(void);
extern "C" void mapUnLoad(void) {
    u8 *mw;
    s32 i, j;
    sysWaitDrawSync();
    *(s32 *)((u8 *)lbl_805adff0 + 0x698) = 0;
    mw = (u8 *)lbl_805adff0 + *(s32 *)((u8 *)lbl_805adff0 + 0x698) * 0x34c;
    mapReset();
    hitReinit();
    lightReInit();
    envReInit();
    {
        char *name = (char *)(mw + 6);
        u8 *sub = mw;
        s32 idx;
        for (idx = 0; idx < *(s32 *)mw; idx++) {
            strncpy(name, lbl_80328e0c + 0xe0, 0x10);
            sub[0x15] = 0;
            if (*(void (**)(void))(sub + 0x1a0) != NULL) {
                (*(void (**)(void))(sub + 0x1a0))();
            }
            name += 0x1a4;
            sub += 0x1a4;
        }
    }
    memset(mw, 0, 0x34c);
    for (i = 0; i < 2; i++, mw += 0x1a4) {
        Vec3 minV = {-1000.0f, -1000.0f, -1000.0f};
        Vec3 maxV = {1000.0f, 1000.0f, 1000.0f};
        for (j = 0; j < 2; j++) {
            Vec3 *pts = (Vec3 *)(mw + j * 0x60);
            Vec3 v0 = {maxV.x, maxV.y, maxV.z};
            Vec3 v1 = {minV.x, maxV.y, maxV.z};
            Vec3 v2 = {maxV.x, minV.y, maxV.z};
            Vec3 v3 = {maxV.x, maxV.y, minV.z};
            Vec3 v4 = {minV.x, minV.y, maxV.z};
            Vec3 v5 = {maxV.x, minV.y, minV.z};
            Vec3 v6 = {minV.x, maxV.y, minV.z};
            Vec3 v7 = {minV.x, minV.y, minV.z};
            pts[16] = v0;
            pts[17] = v1;
            pts[18] = v2;
            pts[19] = v3;
            pts[20] = v4;
            pts[21] = v5;
            pts[22] = v6;
            pts[23] = v7;
        }
    }
}


extern "C" {

extern s32 lbl_80328d50[];

#define MAP_GX_POS(x, y, z) do { \
    *(volatile f32 *)0xCC008000 = (x); \
    *(volatile f32 *)0xCC008000 = (y); \
    *(volatile f32 *)0xCC008000 = (z); \
} while (0)

void mapSetPolygon(u8 *obj, void *poly) {
    u8 *mesh = (u8 *)poly;
    u8 *wp = (u8 *)lbl_805adff0;
    u8 *mw = wp + *(s32 *)(wp + 0x698) * 0x34c;
    u8 *vcd = *(u8 **)(mesh + 0xc);
    u8 *vtxPos = *(u8 **)(vcd + 0) + 4;
    u8 *vtxNrm = *(u8 **)(vcd + 4) + 4;

    s32 cullMode;
    s32 newCull;
    u32 attrBits;
    s32 i;

    GXGetCullMode(&cullMode);
    newCull = lbl_80328d50[*(u8 *)(*(u8 **)(*(u8 **)(obj + 0xc) + 0x58) + 1)];
    if (cullMode != newCull) {
        GXSetCullMode(newCull);
    }

    attrBits = *(u32 *)(mesh + 8);
    GXClearVtxDesc();

    GXSetVtxDesc(9, 3);
    GXSetVtxAttrFmt(0, 9, 1, 3, (u8)(*(u32 *)(*(u8 **)(mw + *(s16 *)(obj + 0xea) * 0x1a4 + 0xb4) + 0x44)));
    GXSetArray(9, vtxPos, 6);

    GXSetVtxDesc(10, 3);
    GXSetVtxAttrFmt(0, 10, 0, 1, 6);
    GXSetArray(10, vtxNrm, 3);

    for (i = 0; i < 2; i++) {
        if (attrBits & (1U << (i + 2))) {
            GXSetVtxDesc(11, 3);
            GXSetVtxAttrFmt(0, 11, 1, 5, 0);
            GXSetArray(11, *(u8 **)(*(u8 **)(mesh + 0xc) + 0xc + i * 4) + 4, 4);
        }
    }

    for (i = 0; i < 8; i++) {
        if (attrBits & (1U << (i + 4))) {
            GXSetVtxDesc(i + 13, 3);
            GXSetVtxAttrFmt(0, i + 13, 1, 3, (u8)(*(u32 *)(*(u8 **)(mw + *(s16 *)(obj + 0xea) * 0x1a4 + 0xb4) + 0x48 + i * 4)));
            GXSetArray(i + 13, *(u8 **)(*(u8 **)(mesh + 0xc) + 0x18 + i * 4) + 4, 4);
        }
    }

    if (*(u8 *)(obj + 0x18) != 0) {
        for (i = 0; i < *(s32 *)(mesh + 4); i++) {
            GXCallDisplayList(*(void **)(mesh + 0x10 + i * 8), *(u32 *)(mesh + 0x14 + i * 8));
        }
    }

    if (*(u8 *)(obj + 0x1a) != 0 && !(*(u32 *)(obj + 4) & 0x10U)) {
        MapColor col;
        u8 *jnt;
        u8 *pcol = (u8 *)lbl_80409100;
        GXSetNumChans(1);
        col.r = pcol[0];
        col.g = pcol[1];
        col.b = pcol[2];
        col.a = *(u8 *)(obj + 0x1a);
        GXSetChanMatColor(4, col);
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevOp(0, 4);
        GXSetLineWidth(pcol[4], 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);

        jnt = *(u8 **)(obj + 0xc);
        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));

        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));

        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));

        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));

        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x4c), *(f32 *)(jnt + 0x50));

        GXBegin(0xb0, 0, 5);
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x44));
        MAP_GX_POS(*(f32 *)(jnt + 0x3c), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
        MAP_GX_POS(*(f32 *)(jnt + 0x48), *(f32 *)(jnt + 0x40), *(f32 *)(jnt + 0x50));
    }
}


extern u8 *lightGetPaper(void);
extern s32 lightCheckCharaLight(void);
extern u8 *lightGetCharaAmbient(void);
extern void GXInitLightPos(void *lt, f32 x, f32 y, f32 z);
extern void GXInitLightDir(void *lt, f32 nx, f32 ny, f32 nz);
extern void GXInitLightColor(void *lt, MapColor col);
extern void GXInitLightAttn(void *lt, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
extern void GXInitLightSpot(void *lt, f32 cutoff, s32 spotfn);
extern void GXInitLightDistAttn(void *lt, f32 ref_dist, f32 ref_bright, s32 dist_fn);
extern void GXLoadLightObjImm(const void *lt, u32 light);
extern void GXSetChanAmbColor(s32 chan, MapColor col);
extern void PSMTXMultVecSR(const f32 m[3][4], const void *src, void *dst);

static const u32 s_lightMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
static const f32 s_lightDirInit[3] = { 0.0f, 0.0f, 1.0f };

void mapSetMaterialLight(u32 flags, void *pos);
void mapSetMaterialLight(u32 flags, void *pos) {
    u8 lightObj[0x40];
    u8 *lights[8];
    f32 rotZ[3][4];
    f32 rotY[3][4];
    f32 rotX[3][4];
    f32 tmpVec[3];
    f32 dir[3];
    MapColor matCol = { 0xff, 0xff, 0xff, 0xff };
    MapColor ambCol = { 0x00, 0x00, 0x00, 0xff };
    MapColor finalAmb;
    s32 numLights = 0;
    s32 diffFn = 2;
    u32 mask = 0;
    s32 i;

    if (flags & 1U) {
        lights[0] = lightGetPaper();
        numLights = 1;
        if ((flags & 2U) && lightCheckCharaLight() && numLights < 8) {
            numLights += lightGetNearObj(pos, (void **)&lights[numLights], 8 - numLights, 0x80);
        }
    }
    if (flags & 1U) {
        if (numLights == 1) {
            u8 *p = (u8 *)lbl_805adff0;
            ambCol.r = *(u8 *)(p + 0x6a8);
            ambCol.g = *(u8 *)(p + 0x6a9);
            ambCol.b = *(u8 *)(p + 0x6aa);
            ambCol.a = *(u8 *)(p + 0x6ab);
        } else {
            MapColor c = { 0x00, 0x00, 0x00, 0xff };
            ambCol = c;
        }
    } else {
        numLights = lightGetNearObj(pos, (void **)lights, 8, 0x80);
    }

    for (i = 0; i < numLights; i++) {
        u8 *lt = lights[i];
        u16 lflags;
        dir[0] = s_lightDirInit[0];
        dir[1] = s_lightDirInit[1];
        dir[2] = s_lightDirInit[2];
        lflags = *(u16 *)lt;
        if (lflags & 0x1000U) {
            MapColor col;
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), lt + 0x24, tmpVec);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            if (*(u16 *)lights[i] & 0x40U) {
                GXInitLightAttn(lightObj, *(f32 *)(lights[i] + 0x50), 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            } else {
                GXInitLightAttn(lightObj, *(f32 *)(lights[i] + 0x50), 0.0f, 0.0f,
                                *(f32 *)(lights[i] + 0x54), *(f32 *)(lights[i] + 0x58), *(f32 *)(lights[i] + 0x5c));
            }
            diffFn = 1;
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
        } else if (lflags & 0x2000U) {
            MapColor col;
            PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(lt + 0x30));
            PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(lights[i] + 0x34));
            PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(lights[i] + 0x38));
            PSMTXConcat(rotZ, rotY, rotY);
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, dir, dir);
            PSVECScale((const Vec3 *)dir, (Vec3 *)dir, -1048576.0f);
            PSVECAdd((const Vec3 *)(lights[i] + 0x24), (const Vec3 *)dir, (Vec3 *)tmpVec);
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), tmpVec, tmpVec);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
        } else if (lflags & 0x4000U) {
            MapColor col;
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), lt + 0x24, tmpVec);
            PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(lights[i] + 0x30));
            PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(lights[i] + 0x34));
            PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(lights[i] + 0x38));
            PSMTXConcat(rotZ, rotY, rotY);
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, dir, dir);
            PSMTXMultVecSR((const f32 (*)[4])(camGetCurPtr() + 0x54), dir, dir);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            GXInitLightDir(lightObj, dir[0], dir[1], dir[2]);
            GXInitLightSpot(lightObj, *(f32 *)(lights[i] + 0x4c) * 0.5f, 4);
            GXInitLightDistAttn(lightObj, 1000.0f, 0.5f, 0);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
            diffFn = 1;
        }
        mask |= s_lightMasks[i];
    }

    {
        u8 *ca = lightGetCharaAmbient();
        if (ca != NULL) {
            finalAmb.r = *(u8 *)(ca + 0x48);
            finalAmb.g = *(u8 *)(ca + 0x49);
            finalAmb.b = *(u8 *)(ca + 0x4a);
            finalAmb.a = *(u8 *)(ca + 0x4b);
        } else {
            finalAmb = ambCol;
        }
    }

    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, matCol);
    GXSetNumChans(1);
    GXSetChanAmbColor(4, finalAmb);
    if (flags & 4U) {
        GXSetChanMatColor(4, matCol);
        GXSetChanCtrl(0, numLights != 0, 0, 0, mask, 2, diffFn);
        GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    } else {
        GXSetChanCtrl(0, numLights != 0, 0, 1, mask, 2, diffFn);
        GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    }
}


extern u8 *lightGetAmbient(void);
extern void GXInitTexObj(void *obj, void *imagePtr, u16 width, u16 height, u32 format, u32 wrapS, u32 wrapT, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 minFilt, u32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 doEdgeLod, u32 maxAniso);

static const u32 s_wrapTbl[4] = { 0, 1, 2, 0 };

void mapSetMaterial(void *obj_, void *mat_) {
    u8 *obj = (u8 *)obj_;
    u8 *mat = (u8 *)mat_;
    u8 lightObj[0x40];
    f32 rotX[3][4];
    f32 rotY[3][4];
    f32 rotZ[3][4];
    u8 *lights[8];
    u8 texObj[0x20];
    f32 tmpVec[3];
    MapColor finalAmb;
    MapColor ambCol = { 0x00, 0x00, 0x00, 0xff };
    s32 texStage = 0;
    s32 diffFn = 2;
    s32 numLights;
    u32 mask = 0;
    s32 i;

    numLights = mapSetLight(obj, (void **)lights);

    for (i = 0; i < numLights; i++) {
        u8 *lt;
        u16 lflags;
        Vec3 dir = { 0.0f, 0.0f, -1.0f };
        lt = lights[i];
        lflags = *(u16 *)lt;
        if (lflags & 0x1000U) {
            MapColor col;
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), lt + 0x24, tmpVec);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            GXInitLightAttn(lightObj, *(f32 *)(lights[i] + 0x50), 0.0f, 0.0f,
                            *(f32 *)(lights[i] + 0x54), *(f32 *)(lights[i] + 0x58), *(f32 *)(lights[i] + 0x5c));
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
            diffFn = 1;
        } else if (lflags & 0x2000U) {
            MapColor col;
            PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(lt + 0x30));
            PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(lights[i] + 0x34));
            PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(lights[i] + 0x38));
            PSMTXConcat(rotZ, rotY, rotY);
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &dir, &dir);
            PSVECScale(&dir, &dir, -1048576.0f);
            PSVECAdd((const Vec3 *)(lights[i] + 0x24), &dir, (Vec3 *)tmpVec);
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), tmpVec, tmpVec);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            GXInitLightAttn(lightObj, *(f32 *)(lights[i] + 0x50), 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
        } else if (lflags & 0x4000U) {
            MapColor col;
            PSMTXMultVec((const f32 (*)[4])(camGetCurPtr() + 0x54), lt + 0x24, tmpVec);
            PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(lights[i] + 0x30));
            PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(lights[i] + 0x34));
            PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(lights[i] + 0x38));
            PSMTXConcat(rotZ, rotY, rotY);
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &dir, &dir);
            PSMTXMultVecSR((const f32 (*)[4])(camGetCurPtr() + 0x54), &dir, &dir);
            GXInitLightPos(lightObj, tmpVec[0], tmpVec[1], tmpVec[2]);
            GXInitLightDir(lightObj, dir.x, dir.y, dir.z);
            GXInitLightSpot(lightObj, *(f32 *)(lights[i] + 0x4c) * 0.5f, 4);
            GXInitLightDistAttn(lightObj, 1000.0f, 0.5f, 0);
            col.r = *(u8 *)(lights[i] + 0x48);
            col.g = *(u8 *)(lights[i] + 0x49);
            col.b = *(u8 *)(lights[i] + 0x4a);
            col.a = *(u8 *)(lights[i] + 0x4b);
            GXInitLightColor(lightObj, col);
            GXLoadLightObjImm(lightObj, s_lightMasks[i]);
            diffFn = 1;
        }
        mask |= s_lightMasks[i];
    }

    {
        u8 *amb = lightGetAmbient();
        if (amb != NULL) {
            finalAmb.r = *(u8 *)(amb + 0x48);
            finalAmb.g = *(u8 *)(amb + 0x49);
            finalAmb.b = *(u8 *)(amb + 0x4a);
            finalAmb.a = *(u8 *)(amb + 0x4b);
        } else {
            finalAmb = ambCol;
        }
    }

    GXSetNumChans(1);
    GXSetChanAmbColor(4, finalAmb);
    {
        MapColor mc;
        mc.r = mat[4];
        mc.g = mat[5];
        mc.b = mat[6];
        mc.a = mat[7];
        GXSetChanMatColor(4, mc);
    }

    switch (mat[8]) {
    case 0:
        GXSetChanCtrl(0, numLights > 0, 0, 0, mask, 2, diffFn);
        GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
        break;
    case 1:
        GXSetChanCtrl(0, numLights > 0, 0, 1, mask, 2, diffFn);
        GXSetChanCtrl(2, 0, 0, 1, 0, 0, 2);
        break;
    }

    for (i = (s32)mat[0xb] - 1; i >= 0; i--) {
        u8 *wp = (u8 *)lbl_805adff0;
        u8 *texBind = *(u8 **)(mat + 0xc + i * 4);
        const char *texName = **(const char ***)texBind;
        u8 *mapEntry = wp + *(s32 *)(wp + 0x698) * 0x34c + *(s16 *)(obj + 0xea) * 0x1a4;
        u8 *texTbl = *(u8 **)(mapEntry + 0xa4);
        s32 cnt = *(s32 *)texTbl;
        s32 k;
        u8 **tplDesc;
        u8 *texHdr;

        for (k = 0; k < cnt; k++) {
            if (strcmp(*(const char **)(texTbl + 4 + k * 4), texName) == 0) {
                break;
            }
        }
        if (k >= cnt) {
            k = -1;
        }

        tplDesc = (u8 **)TPLGet(*(void **)(mapEntry + 0x9c), k);
        texHdr = *tplDesc;
        GXInitTexObj(texObj, *(void **)(texHdr + 8), *(u16 *)(texHdr + 2), *(u16 *)texHdr,
                     *(u32 *)(texHdr + 4), s_wrapTbl[texBind[8]], s_wrapTbl[texBind[9]],
                     texHdr[0x21] != texHdr[0x22]);

        texHdr = *tplDesc;
        if (texHdr[0x21] == texHdr[0x22]) {
            GXInitTexObjLOD(texObj, 1, 1, (f32)texHdr[0x21], (f32)texHdr[0x22],
                            *(f32 *)(texHdr + 0x1c), 0, texHdr[0x20], 0);
        } else {
            s32 maxLod = (s32)texHdr[0x22] - 2;
            if (maxLod < 0) {
                maxLod = 0;
            }
            GXInitTexObjLOD(texObj, 5, 1, (f32)texHdr[0x21], (f32)maxLod,
                            *(f32 *)(texHdr + 0x1c), 1, 1, 0);
        }
        GXLoadTexObj(texObj, texStage);
        texStage++;
    }

    mapSetMaterialTev(mat[0xb], *(u8 **)(mat + 0x110) != NULL ? **(u8 **)(mat + 0x110) : 0,
                      *(u32 *)obj, *(u32 *)(obj + 4), (f32 (*)[4])(obj + 0x28), NULL);
}

}
