#include <common.h>
typedef struct Vec3 { f32 x, y, z; } Vec3;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805ae830;

extern s32 strcmp(const char *s1, const char *s2);
extern char *strstr(const char *s1, const char *s2);
extern void __memFree(s32 heap, void *ptr);
extern u8 *mapGetWork(void);
extern void *mapGetMapObj(const char *name);
extern void mapErrorEntry(s32 type, const char *name);
extern void PSVECCrossProduct(const void *a, const void *b, void *out);
extern void PSVECSubtract(const void *a, const void *b, void *out);
extern void PSVECNormalize(const void *src, void *dst);
extern f32 PSVECDistance(const void *a, const void *b);
extern void PSMTXMultVec(const void *mtx, const void *src, void *dst);
extern void PSMTXIdentity(void *mtx);
extern void PSMTXScale(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern f64 sqrt(f64 x);
extern s32 func_8006f128(u8 *obj, Vec3 *pos, void *dir, f32 rad);
extern void PSMTXConcat(const void *a, const void *b, void *ab);

void hitReCalcMatrix2(u8 * obj, const void * parentMtx, s32 force);
void hitInit(void);
void hitReinit(void);
void hitDelete(const char *name);
void hitRecalcMatrices(void);
void hitObjFlagOn(s32 isSub, const char *name, u16 flag);
void hitObjFlagOff(s32 isSub, const char *name, u16 flag);
void hitObjAttrOn(s32 isSub, const char *name, u32 attr);
void hitObjAttrOff(s32 isSub, const char *name, u32 attr);
void hitReCalcMatrix(u8 *obj, const void *mtx);
s32 chkFilterAttr(u8 *a, u8 *b);
void func_8006f710(void);
void func_8006f7cc(const char *name, f32 x, f32 y, f32 z);
void func_8006f884(const char *name, f32 x, f32 y, f32 z);
u8 *hitNameToPtr(const char *name);
u8 *hitSubNameToPtr(const char *name);
void hitObjGetNormal(const char *name, void *outNormal);
u32 hitGetAttr(u8 *obj);
void hitBindMapObj(const char *hitName, const char *mapObjName);

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern s32 mapGetJoints(void *joint);
extern u8 *_hitEnt(void *joint, u8 *parent, const void *mtx, s32 entryIdx);
u8 *hitEntrySub(void *joint, u8 *parent, const void *mtx, s32 unk, s32 entryIdx);
u8 *hitEntry(void *joint, const void *mtx, s32 entryIdx);
void hitFlgOn(u8 *obj, u16 flag, s32 checkSibling);
void hitFlgOff(u8 *obj, u16 flag, s32 checkSibling);
void hitAtrOn(u8 *obj, u32 attr, s32 checkSibling);
void hitAtrOff(u8 *obj, u32 attr, s32 checkSibling);
u8 *hitEntry(void *joint, const void *mtx, s32 entryIdx);
void hitGetMapEntryBbox(s32 entryIdx, Vec3 *minOut, Vec3 *maxOut);
void hitGrpAttrOff(s32 isSub, const char *name, u32 attr);
void hitGrpFlagOff(s32 isSub, const char *name, u16 flag);
void hitGrpAttrOn(s32 isSub, const char *name, u32 attr);
void hitGrpFlagOn(s32 isSub, const char *name, u16 flag);
void func_8007058c(u8 *obj, Vec3 *minOut, Vec3 *maxOut, s32 checkSibling);

void hitInit(void) {
}

void hitReinit(void) {
    u8 *entry;
    u8 *work = mapGetWork();
    s32 j;
    s32 i;
    u8 *hitObj;
    entry = work;
    for (i = 0; i < *(s32 *)work; i++) {
        hitObj = *(u8 **)(entry + 0x18c);
        if (hitObj != NULL) {
            for (j = 0; j < *(s32 *)(entry + 0x188); j++, hitObj += 0x114) {
                if (*(void **)(hitObj + 0xdc) != NULL) {
                    __memFree(1, *(void **)(hitObj + 0xdc));
                }
            }
            __memFree(1, *(void **)(entry + 0x18c));
            *(void **)(entry + 0x18c) = NULL;
            *(s32 *)(entry + 0x188) = 0;
        }
        entry += 0x1a4;
    }
}

void hitDelete(const char *name) {
    u8 *entry = mapGetWork();
    s32 count = *(s32 *)entry;
    s32 num;
    s32 j;
    s32 i;
    u8 *hitObj;
    for (i = 0; i < count; i++) {
        hitObj = *(u8 **)(entry + 0x18c);
        num = *(s32 *)(entry + 0x188);
        for (j = 0; j < num; j++, hitObj += 0x114) {
            if (!(*(u16 *)hitObj & 0x80U)) {
                const char *objName = **(const char ***)(hitObj + 8);
                if (strcmp(name, objName) == 0) {
                    if (*(void **)(hitObj + 0xdc) != NULL) {
                        __memFree(1, *(void **)(hitObj + 0xdc));
                        *(void **)(hitObj + 0xdc) = NULL;
                        *(u16 *)(hitObj + 0xd8) = 0;
                    }
                    *(void **)(hitObj + 8) = NULL;
                    *(u16 *)hitObj |= 0x80U;
                    func_8006f710();
                    return;
                }
            }
        }
        entry += 0x1a4;
    }
}

void hitRecalcMatrices(void) {
    u8 *entry;
    u8 *work = mapGetWork();
    entry = work;
    s32 i;
    for (i = 0; i < *(s32 *)work; i++) {
        s32 num = *(s32 *)(entry + 0x188);
        s32 j;
        u8 *hitObj = *(u8 **)(entry + 0x18c);
        for (j = 0; j < num; j++, hitObj += 0x114) {
            if (*(u16 *)hitObj & 0x40U) {
                break;
            }
        }
        if (j < num) {
            f32 mtx[3][4];
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            hitReCalcMatrix2((u8 *)*(void **)(entry + 0xbc), mtx, 0);
        }
        entry += 0x1a4;
    }
}

void hitObjFlagOn(s32 isSub, const char *name, u16 flag) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    *(u16 *)obj |= flag;
}

void hitObjFlagOff(s32 isSub, const char *name, u16 flag) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    *(u16 *)obj &= ~flag;
}

void hitObjAttrOn(s32 isSub, const char *name, u32 attr) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    *(u32 *)(obj + 4) |= attr;
}

void hitObjAttrOff(s32 isSub, const char *name, u32 attr) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    *(u32 *)(obj + 4) &= ~attr;
}

void hitReCalcMatrix(u8 *obj, const void *mtx) {
    f32 pos[3];
    *(u16 *)obj |= 0x40U;
    hitReCalcMatrix2(obj, mtx, 0);
    PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, pos);
    *(f32 *)(obj + 0xfc) = PSVECDistance(pos, obj + 0xf0);
}

s32 chkFilterAttr(u8 *a, u8 *b) {
    return (*(u32 *)(b + 4) & *(u32 *)(a + 4)) == 0;
}

void func_8006f710(void) {
    u8 *work = mapGetWork();
    u8 *entry = work;
    u8 *joint;
    s32 i;
    s32 j;
    u8 *hitObj;
    u8 *prev;
    lbl_805ae830 = NULL;
    prev = NULL;
    for (i = 0; i < *(s32 *)work; i++) {
        hitObj = *(u8 **)(entry + 0x18c);
        for (j = 0; j < *(s32 *)(entry + 0x188); j++, hitObj += 0x114) {
            if (!(*(u16 *)hitObj & 0x85U)) {
                joint = *(u8 **)(hitObj + 8);
                if (joint != NULL && *(s32 *)(joint + 0x5c) != 0) {
                    if (prev == NULL) {
                        lbl_805ae830 = hitObj;
                        prev = hitObj;
                    } else {
                        *(u8 **)(prev + 0x110) = hitObj;
                        prev = hitObj;
                    }
                }
            }
        }
        entry += 0x1a4;
    }
    if (prev != NULL) {
        *(void **)(prev + 0x110) = NULL;
    }
}

void func_8006f7cc(const char *name, f32 x, f32 y, f32 z) {
    u8 *obj = hitNameToPtr(name);
    if (obj != NULL) {
        f32 mtx[3][4];
        if (!(*(u16 *)obj & 0x40U)) {
            PSMTXIdentity(obj + 0x9c);
        }
        PSMTXTrans(mtx, x / 10.0f, y / 10.0f, z / 10.0f);
        PSMTXConcat(obj + 0x9c, mtx, obj + 0x9c);
        *(u16 *)obj |= 0x2040U;
    }
}

void func_8006f884(const char *name, f32 x, f32 y, f32 z) {
    u8 *obj = hitNameToPtr(name);
    if (obj != NULL) {
        f32 mtx[3][4];
        if (!(*(u16 *)obj & 0x40U)) {
            PSMTXIdentity(obj + 0x9c);
        }
        PSMTXScale(mtx, x, y, z);
        PSMTXConcat(obj + 0x9c, mtx, obj + 0x9c);
        *(u16 *)obj |= 0x2040U;
    }
}

u8 *hitNameToPtr(const char *name) {
    u8 *entry;
    s32 count;
    s32 num;
    s32 j;
    s32 i;
    u8 *hitObj;
    u8 *work = mapGetWork();
    if (name == NULL) {
        return NULL;
    }
    count = *(s32 *)work;
    entry = work;
    for (i = 0; i < count; i++) {
        hitObj = *(u8 **)(entry + 0x18c);
        num = *(s32 *)(entry + 0x188);
        for (j = 0; j < num; j++, hitObj += 0x114) {
            if (!(*(u16 *)hitObj & 0x80U)) {
                if (strcmp(**(const char ***)(hitObj + 8), name) == 0) {
                    return hitObj;
                }
            }
        }
        entry += 0x1a4;
    }
    return NULL;
}

u8 *hitSubNameToPtr(const char *name) {
    u8 *entry;
    s32 count;
    s32 num;
    s32 j;
    s32 i;
    u8 *hitObj;
    u8 *work = mapGetWork();
    if (name == NULL) {
        return NULL;
    }
    count = *(s32 *)work;
    entry = work;
    for (i = 0; i < count; i++) {
        hitObj = *(u8 **)(entry + 0x18c);
        num = *(s32 *)(entry + 0x188);
        for (j = 0; j < num; j++, hitObj += 0x114) {
            if (!(*(u16 *)hitObj & 0x80U)) {
                if (strstr(**(const char ***)(hitObj + 8), name) != NULL) {
                    return hitObj;
                }
            }
        }
        entry += 0x1a4;
    }
    return NULL;
}

void hitObjGetNormal(const char *name, void *outNormal) {
    u8 *obj = hitNameToPtr(name);
    if (obj != NULL) {
        u8 *joint = *(u8 **)(obj + 8);
        if (*(s32 *)(joint + 0x5c) > 0) {
            PSVECNormalize(*(u8 **)(obj + 0xdc) + 0x48, outNormal);
        }
    }
}

u32 hitGetAttr(u8 *obj) {
    if (obj != NULL) {
        return *(u32 *)(obj + 4);
    }
    return 0;
}

void hitBindMapObj(const char *hitName, const char *mapObjName) {
    u8 *hitObj = hitNameToPtr(hitName);
    void *mapObj = mapGetMapObj(mapObjName);
    if (mapObj == NULL) {
        mapErrorEntry(0, mapObjName);
        return;
    }
    if (hitObj == NULL) {
        mapErrorEntry(1, hitName);
        return;
    }
    *(void **)(hitObj + 0x100) = mapObj;
    *(u16 *)hitObj |= 0x20U;
}


extern void * hitCheckVecFilter(u8 * chk, s32 (*filter)(u8 *, u8 *));
extern s32 func_8006e400(u8 * check, u8 * poly);
extern void mapCalcAnimMatrix(void * dst, void * src, void * anm, void * data);
extern s32 hitCalcVtxPosition(u8 * obj);

void * hitCheckFilter(void * filter, f32 * outX, f32 * outY, f32 * outZ, f32 * outDist, f32 * outNx, f32 * outNy, f32 * outNz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
void hitBindUpdate(const char * name);
void * hitCheckAttr(u32 attr, f32 * outX, f32 * outY, f32 * outZ, f32 * outDist, f32 * outNx, f32 * outNy, f32 * outNz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
s32 func_8006ef1c(u8 * check, u8 * obj);
void hitMain(void);
void hitReCalcMatrix2(u8 * obj, const void * parentMtx, s32 force);

typedef struct HitCheckWork {
    s32 singleSided; /* 0x00 */
    u32 attr;        /* 0x04 */
    u32 unk08;       /* 0x08 */
    Vec3 start;      /* 0x0c */
    Vec3 dir;        /* 0x18 */
    Vec3 hitPos;     /* 0x24 */
    Vec3 hitNorm;    /* 0x30 */
    f32 dist;        /* 0x3c */
    u32 unk40;       /* 0x40 */
    void * hitObj;   /* 0x44 */
} HitCheckWork;

void * hitCheckFilter(void * filter, f32 * outX, f32 * outY, f32 * outZ, f32 * outDist, f32 * outNx, f32 * outNy, f32 * outNz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz) {
    HitCheckWork temp;
    HitCheckWork * check = &temp;
    void * ret;
    check->start = (Vec3){x, y, z};
    check->dir = (Vec3){dx, dy, dz};
    check->dist = *outDist;
    ret = hitCheckVecFilter((u8 *)check, (s32 (*)(u8 *, u8 *))filter);
    if (ret == NULL) {
        return NULL;
    }
    *outDist = check->dist;
    *outX = check->hitPos.x;
    *outY = check->hitPos.y;
    *outZ = check->hitPos.z;
    *outNx = check->hitNorm.x;
    *outNy = check->hitNorm.y;
    *outNz = check->hitNorm.z;
    return ret;
}

void hitBindUpdate(const char * name) {
    u8 * obj = hitNameToPtr(name);
    if (obj == NULL) {
        mapErrorEntry(1, name);
        return;
    }
    if (!(*(u16 *)obj & 0x20U)) {
        return;
    }
    {
        u8 * bind = *(u8 **)(obj + 0x104);
        if (bind != NULL) {
            Vec3 pos;
            *(u16 *)obj |= 0x40U;
            hitReCalcMatrix2(obj, bind + 0xc, 0);
        PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, &pos);
        *(f32 *)(obj + 0xfc) = PSVECDistance(&pos, obj + 0xf0);
    } else {
        f32 mtx[3][4];
        Vec3 pos;
        PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
        *(u16 *)obj |= 0x40U;
        hitReCalcMatrix2(obj, mtx, 0);
        PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, &pos);
        *(f32 *)(obj + 0xfc) = PSVECDistance(&pos, obj + 0xf0);
    }
    }
}

void * hitCheckAttr(u32 attr, f32 * outX, f32 * outY, f32 * outZ, f32 * outDist, f32 * outNx, f32 * outNy, f32 * outNz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz) {
    HitCheckWork temp;
    HitCheckWork * check = &temp;
    void * ret;
    check->start = (Vec3){x, y, z};
    check->dir = (Vec3){dx, dy, dz};
    check->dist = *outDist;
    check->attr = attr;
    ret = hitCheckVecFilter((u8 *)check, (s32 (*)(u8 *, u8 *))chkFilterAttr);
    if (ret == NULL) {
        return NULL;
    }
    *outDist = check->dist;
    *outX = check->hitPos.x;
    *outY = check->hitPos.y;
    *outZ = check->hitPos.z;
    *outNx = check->hitNorm.x;
    *outNy = check->hitNorm.y;
    *outNz = check->hitNorm.z;
    return ret;
}

s32 func_8006ef1c(u8 * check, u8 * obj) {
    s32 i;
    u8 * poly;
    if (*(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) {
        *(s32 *)check = 1;
    } else {
        *(s32 *)check = 0;
    }
    poly = *(u8 **)(obj + 0xdc);
    for (i = 0; i < *(s16 *)(obj + 0xd8); i++, poly += 0x54) {
        if (*(s32 *)check != 0) {
            f32 dot = *(f32 *)(poly + 0x48) * *(f32 *)(check + 0x18) +
                      *(f32 *)(poly + 0x4c) * *(f32 *)(check + 0x1c) +
                      *(f32 *)(poly + 0x50) * *(f32 *)(check + 0x20);
            if (dot >= 0.0f) {
                continue;
            }
        }
        if (func_8006e400(check, poly) != 0) {
            return 1;
        }
    }
    return 0;
}

void hitMain(void) {
    u8 * entry;
    u8 * work = mapGetWork();
    s32 j;
    s32 i;
    u8 * anm;
    s32 updated;
    u8 * item;
    s32 k;
    func_8006f710();
    entry = work;
    for (i = 0; i < *(s32 *)work; entry += 0x1a4, i++) {
        anm = *(u8 **)(entry + 0x194);
        updated = 0;
        j = 0;
        for (; j < *(s32 *)(entry + 0x190); j++, anm += 0x28) {
            u16 flags = *(u16 *)anm;
            u8 * anmList = *(u8 **)(*(u8 **)(anm + 0x18) + 0xc);
            if ((flags & 1U) && (!(flags & 2U) || !(flags & 0x1000U)) && anmList != NULL) {
                item = anmList;
                for (k = 0; k < *(s32 *)anmList; item += 4, k++) {
                    u8 * hitObj = hitNameToPtr(**(const char ***)(item + 4));
                    if (hitObj != NULL) {
                        mapCalcAnimMatrix(hitObj + 0x6c, hitObj + 0x3c, anm, *(void **)(item + 4));
                        *(u16 *)hitObj |= 0x50U;
                        *(u16 *)anm |= 0x1000U;
                        updated = 1;
                    }
                }
            }
        }
        if (updated != 0) {
            f32 mtx[3][4];
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            hitReCalcMatrix2(*(u8 **)(entry + 0xbc), mtx, 0);
        }
    }
}

void hitReCalcMatrix2(u8 * obj, const void * parentMtx, s32 force) {
    u16 flags = *(u16 *)obj;
    s32 dirty = 0;
    if (flags & 0x40U) {
        dirty = 1;
    }
    if (force != 0) {
        dirty = 1;
    }
    if (dirty != 0) {
        if (flags & 0x10U) {
            PSMTXConcat(parentMtx, obj + 0x6c, obj + 0xc);
        } else {
            PSMTXConcat(parentMtx, obj + 0x3c, obj + 0xc);
        }
        if (*(u16 *)obj & 0x2000U) {
            PSMTXConcat(obj + 0xc, obj + 0x9c, obj + 0xc);
        }
        {
            u16 cur = *(u16 *)obj;
            *(u16 *)obj = (u16)(cur & ~0x40U);
            if (cur & 0x20U) {
                PSMTXConcat(obj + 0xc, *(u8 **)(obj + 0x100) + 0xb8, obj + 0xc);
            }
        }
        PSMTXMultVec(obj + 0xc, obj + 0xcc, obj + 0xf0);
        hitCalcVtxPosition(obj);
        *(u16 *)obj &= ~0x40U;
        if (*(u8 **)(obj + 0x108) != NULL) {
            hitReCalcMatrix2(*(u8 **)(obj + 0x108), obj + 0xc, 1);
        }
        if (*(u8 **)(obj + 0x10c) != NULL) {
            hitReCalcMatrix2(*(u8 **)(obj + 0x10c), parentMtx, force);
        }
    } else {
        if (*(u8 **)(obj + 0x108) != NULL) {
            hitReCalcMatrix2(*(u8 **)(obj + 0x108), obj + 0xc, force);
        }
        if (*(u8 **)(obj + 0x10c) != NULL) {
            hitReCalcMatrix2(*(u8 **)(obj + 0x10c), parentMtx, force);
        }
    }
}


u8 *hitEntry(void *joint, const void *mtx, s32 entryIdx) {
    u8 *work = mapGetWork() + entryIdx * 0x1a4;
    s32 joints = mapGetJoints(joint);
    u32 allocSize;
    u8 *root;
    void *child;
    *(s32 *)(work + 0x188) = joints;
    allocSize = (((joints + 0x200) * 0x114) + 0x1f) & ~0x1fU;
    *(void **)(work + 0x18c) = __memAlloc(1, allocSize);
    memset(*(void **)(work + 0x18c), 0, allocSize);
    root = _hitEnt(joint, NULL, mtx, entryIdx);
    child = *(void **)((u8 *)joint + 0xc);
    if (child != NULL) {
        u8 *c = _hitEnt(child, root, root + 0xc, entryIdx);
        void *gc = *(void **)((u8 *)child + 0xc);
        void *sib;
        if (gc != NULL) {
            u8 *g = _hitEnt(gc, c, c + 0xc, entryIdx);
            void *ggc = *(void **)((u8 *)gc + 0xc);
            void *gsib;
            if (ggc != NULL) {
                *(u8 **)(g + 0x108) = hitEntrySub(ggc, g, g + 0xc, 0, entryIdx);
            }
            gsib = *(void **)((u8 *)gc + 0x10);
            if (gsib != NULL) {
                *(u8 **)(g + 0x10c) = hitEntrySub(gsib, c, c + 0xc, 0, entryIdx);
            }
            *(u8 **)(c + 0x108) = g;
        }
        sib = *(void **)((u8 *)child + 0x10);
        if (sib != NULL) {
            u8 *s = _hitEnt(sib, root, root + 0xc, entryIdx);
            void *sc = *(void **)((u8 *)sib + 0xc);
            void *ssib;
            if (sc != NULL) {
                *(u8 **)(s + 0x108) = hitEntrySub(sc, s, s + 0xc, 0, entryIdx);
            }
            ssib = *(void **)((u8 *)sib + 0x10);
            if (ssib != NULL) {
                *(u8 **)(s + 0x10c) = hitEntrySub(ssib, root, root + 0xc, 0, entryIdx);
            }
            *(u8 **)(c + 0x10c) = s;
        }
        *(u8 **)(root + 0x108) = c;
    }
    return root;
}

void hitGetMapEntryBbox(s32 entryIdx, Vec3 *minOut, Vec3 *maxOut) {
    u8 *work = mapGetWork() + entryIdx * 0x1a4;
    Vec3 z1 = {0.0f, 0.0f, 0.0f};
    Vec3 z2 = {0.0f, 0.0f, 0.0f};
    u8 *hitObj;
    s32 i;
    *minOut = z1;
    *maxOut = z2;
    hitObj = *(u8 **)(work + 0x18c);
    for (i = 0; i < *(s32 *)(work + 0x188); i++, hitObj += 0x114) {
        u8 *joint = *(u8 **)(hitObj + 8);
        Vec3 pt;
        if (joint == NULL || *(s32 *)(joint + 0x5c) == 0) {
            continue;
        }
        PSMTXMultVec(hitObj + 0xc, joint + 0x3c, &pt);
        if (minOut->x > pt.x) minOut->x = pt.x;
        if (minOut->y > pt.y) minOut->y = pt.y;
        if (minOut->z > pt.z) minOut->z = pt.z;
        if (maxOut->x < pt.x) maxOut->x = pt.x;
        if (maxOut->y < pt.y) maxOut->y = pt.y;
        if (maxOut->z < pt.z) maxOut->z = pt.z;
        PSMTXMultVec(hitObj + 0xc, *(u8 **)(hitObj + 8) + 0x48, &pt);
        if (minOut->x > pt.x) minOut->x = pt.x;
        if (minOut->y > pt.y) minOut->y = pt.y;
        if (minOut->z > pt.z) minOut->z = pt.z;
        if (maxOut->x < pt.x) maxOut->x = pt.x;
        if (maxOut->y < pt.y) maxOut->y = pt.y;
        if (maxOut->z < pt.z) maxOut->z = pt.z;
    }
}

void hitFlgOn(u8 *obj, u16 flag, s32 checkSibling) {
    *(u16 *)obj |= flag;
    if (*(u8 **)(obj + 0x108) != NULL) {
        hitFlgOn(*(u8 **)(obj + 0x108), flag, 1);
    }
    if (checkSibling && *(u8 **)(obj + 0x10c) != NULL) {
        hitFlgOn(*(u8 **)(obj + 0x10c), flag, 1);
    }
}

void hitFlgOff(u8 *obj, u16 flag, s32 checkSibling) {
    *(u16 *)obj &= ~flag;
    if (*(u8 **)(obj + 0x108) != NULL) {
        hitFlgOff(*(u8 **)(obj + 0x108), flag, 1);
    }
    if (checkSibling && *(u8 **)(obj + 0x10c) != NULL) {
        hitFlgOff(*(u8 **)(obj + 0x10c), flag, 1);
    }
}

void hitAtrOn(u8 *obj, u32 attr, s32 checkSibling) {
    *(u32 *)(obj + 4) |= attr;
    if (*(u8 **)(obj + 0x108) != NULL) {
        hitAtrOn(*(u8 **)(obj + 0x108), attr, 1);
    }
    if (checkSibling && *(u8 **)(obj + 0x10c) != NULL) {
        hitAtrOn(*(u8 **)(obj + 0x10c), attr, 1);
    }
}

void hitAtrOff(u8 *obj, u32 attr, s32 checkSibling) {
    *(u32 *)(obj + 4) &= ~attr;
    if (*(u8 **)(obj + 0x108) != NULL) {
        hitAtrOff(*(u8 **)(obj + 0x108), attr, 1);
    }
    if (checkSibling && *(u8 **)(obj + 0x10c) != NULL) {
        hitAtrOff(*(u8 **)(obj + 0x10c), attr, 1);
    }
}

void hitGrpFlagOn(s32 isSub, const char *name, u16 flag) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    hitFlgOn(obj, flag, 0);
}

void hitGrpFlagOff(s32 isSub, const char *name, u16 flag) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    hitFlgOff(obj, flag, 0);
}

void hitGrpAttrOn(s32 isSub, const char *name, u32 attr) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    hitAtrOn(obj, attr, 0);
}

void hitGrpAttrOff(s32 isSub, const char *name, u32 attr) {
    u8 *obj;
    if (isSub == 0) {
        obj = hitNameToPtr(name);
    } else {
        obj = hitSubNameToPtr(name);
    }
    if (obj == NULL) {
        if (isSub == 0) {
            mapErrorEntry(1, name);
        }
        return;
    }
    hitAtrOff(obj, attr, 0);
}

void func_8007058c(u8 *obj, Vec3 *minOut, Vec3 *maxOut, s32 checkSibling) {
    if (*(u8 **)(obj + 0x108) != NULL) {
        func_8007058c(*(u8 **)(obj + 0x108), minOut, maxOut, 1);
    } else {
        Vec3 out, pt;
        u8 *joint = *(u8 **)(obj + 8);
        pt.x = *(f32 *)(joint + 0x3c);
        pt.y = *(f32 *)(joint + 0x40);
        pt.z = *(f32 *)(joint + 0x44);
        pt.x += 0.1f;
        pt.y += 0.1f;
        pt.z += 0.1f;
        PSMTXMultVec(obj + 0xc, &pt, &out);
        if (minOut->x > out.x) minOut->x = out.x;
        if (minOut->y > out.y) minOut->y = out.y;
        if (minOut->z > out.z) minOut->z = out.z;
        if (maxOut->x < out.x) maxOut->x = out.x;
        if (maxOut->y < out.y) maxOut->y = out.y;
        if (maxOut->z < out.z) maxOut->z = out.z;
        joint = *(u8 **)(obj + 8);
        pt.x = *(f32 *)(joint + 0x48);
        pt.y = *(f32 *)(joint + 0x4c);
        pt.z = *(f32 *)(joint + 0x50);
        pt.x -= 0.1f;
        pt.y -= 0.1f;
        pt.z -= 0.1f;
        PSMTXMultVec(obj + 0xc, &pt, &out);
        if (minOut->x > out.x) minOut->x = out.x;
        if (minOut->y > out.y) minOut->y = out.y;
        if (minOut->z > out.z) minOut->z = out.z;
        if (maxOut->x < out.x) maxOut->x = out.x;
        if (maxOut->y < out.y) maxOut->y = out.y;
        if (maxOut->z < out.z) maxOut->z = out.z;
    }
    if (checkSibling && *(u8 **)(obj + 0x10c) != NULL) {
        func_8007058c(*(u8 **)(obj + 0x10c), minOut, maxOut, 1);
    }
}


extern void PSVECAdd(const Vec3 *a, const Vec3 *b, Vec3 *ab);
void hitObjGetPosSub(u8 *obj, Vec3 *outPos, s32 *outCount, s32 checkSiblings);

void hitObjGetPosSub(u8 *obj, Vec3 *outPos, s32 *outCount, s32 checkSiblings) {
    if (*(u8 **)(obj + 0x108) != NULL) {
        hitObjGetPosSub(*(u8 **)(obj + 0x108), outPos, outCount, 1);
    } else {
        Vec3 pt;
        ((void (*)(void *, void *, Vec3 *))PSMTXMultVec)(obj + 0xc, obj + 0xcc, &pt);
        ((void (*)(Vec3 *, Vec3 *, Vec3 *))PSVECAdd)(outPos, &pt, outPos);
        (*outCount)++;
    }
    if (checkSiblings && *(u8 **)(obj + 0x10c) != NULL) {
        hitObjGetPosSub(*(u8 **)(obj + 0x10c), outPos, outCount, 1);
    }
}


extern void PSVECScale(const Vec3 *src, Vec3 *dst, f32 scale);

void hitObjGetPos(const char *name, Vec3 *outPos);
void hitObjGetPos(const char *name, Vec3 *outPos) {
    s32 count = 0;
    Vec3 sum = { 0.0f, 0.0f, 0.0f };
    u8 *obj = (u8 *)hitNameToPtr(name);
    if (obj == NULL) {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        *outPos = zero;
        return;
    }
    hitObjGetPosSub(obj, &sum, &count, 0);
    PSVECScale(&sum, outPos, 1.0f / (f32)count);
}


extern void __assert2(const char *file, s32 line, const char *expr, const char *fmt, ...);
extern const char lbl_80328598[];
u8 *hitEntryMOBJ(void *joint, const void *mtx);
u8 *hitEntrySub(void *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 arg4);

static inline u8 *_hitEntrySubL1(void *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 arg4) {
    u8 *hit = _hitEnt(joint, parent, mtx, arg4);
    if (*(void **)((u8 *)joint + 0xc) != NULL) {
        *(u8 **)(hit + 0x108) = hitEntrySub(*(void **)((u8 *)joint + 0xc), hit, hit + 0xc, 0, arg4);
    }
    if (!noSiblings && *(void **)((u8 *)joint + 0x10) != NULL) {
        *(u8 **)(hit + 0x10c) = hitEntrySub(*(void **)((u8 *)joint + 0x10), parent, mtx, 0, arg4);
    }
    return hit;
}

static inline u8 *_hitEntrySubOnce(void *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 arg4) {
    u8 *hit = _hitEnt(joint, parent, mtx, arg4);
    if (*(void **)((u8 *)joint + 0xc) != NULL) {
        *(u8 **)(hit + 0x108) = _hitEntrySubL1(*(void **)((u8 *)joint + 0xc), hit, hit + 0xc, 0, arg4);
    }
    if (!noSiblings && *(void **)((u8 *)joint + 0x10) != NULL) {
        *(u8 **)(hit + 0x10c) = _hitEntrySubL1(*(void **)((u8 *)joint + 0x10), parent, mtx, 0, arg4);
    }
    return hit;
}

u8 *hitEntryMOBJ(void *joint, const void *mtx) {
    u8 *work = mapGetWork();
    s32 joints = mapGetJoints(joint);
    s32 freeCount = 0;
    s32 i;
    u8 *entry = *(u8 **)(work + 0x18c);

    for (i = 0; i < *(s32 *)(work + 0x188); i++, entry += 0x114) {
        if (*(void **)(entry + 8) == NULL && (*(u16 *)entry & 0x80)) {
            freeCount++;
        }
    }
    if (freeCount < joints) {
        *(s32 *)(work + 0x188) += joints - freeCount;
        if (*(s32 *)(work + 0x188) >= mapGetJoints(*(u8 **)(*(u8 **)(work + 0xb8) + 0xc)) + 0x200) {
            __assert2(lbl_80328598, 0x134, lbl_80328598 + 0x61, lbl_80328598 + 0xb5);
        }
    }
    {
        u8 *hit = _hitEnt(joint, NULL, mtx, 0);
        if (*(void **)((u8 *)joint + 0xc) != NULL) {
            *(u8 **)(hit + 0x108) = _hitEntrySubOnce(*(void **)((u8 *)joint + 0xc), hit, hit + 0xc, 0, 0);
        }
        return hit;
    }
}

#pragma dont_inline on
u8 *hitEntrySub(void *joint, u8 *parent, const void *mtx, s32 noSiblings, s32 arg4) {
    u8 *hit = _hitEnt(joint, parent, mtx, arg4);
    if (*(void **)((u8 *)joint + 0xc) != NULL) {
        u8 *j1 = *(u8 **)((u8 *)joint + 0xc);
        u8 *h1 = _hitEnt(j1, hit, hit + 0xc, arg4);
        if (*(void **)(j1 + 0xc) != NULL) {
            u8 *j2 = *(u8 **)(j1 + 0xc);
            u8 *h2 = _hitEnt(j2, h1, h1 + 0xc, arg4);
            if (*(void **)(j2 + 0xc) != NULL) {
                *(u8 **)(h2 + 0x108) = hitEntrySub(*(void **)(j2 + 0xc), h2, h2 + 0xc, 0, arg4);
            }
            if (*(void **)(j2 + 0x10) != NULL) {
                *(u8 **)(h2 + 0x10c) = hitEntrySub(*(void **)(j2 + 0x10), h1, h1 + 0xc, 0, arg4);
            }
            *(u8 **)(h1 + 0x108) = h2;
        }
        if (*(void **)(j1 + 0x10) != NULL) {
            u8 *j2 = *(u8 **)(j1 + 0x10);
            u8 *h2 = _hitEnt(j2, hit, hit + 0xc, arg4);
            if (*(void **)(j2 + 0xc) != NULL) {
                *(u8 **)(h2 + 0x108) = hitEntrySub(*(void **)(j2 + 0xc), h2, h2 + 0xc, 0, arg4);
            }
            if (*(void **)(j2 + 0x10) != NULL) {
                *(u8 **)(h2 + 0x10c) = hitEntrySub(*(void **)(j2 + 0x10), hit, hit + 0xc, 0, arg4);
            }
            *(u8 **)(h1 + 0x10c) = h2;
        }
        *(u8 **)(hit + 0x108) = h1;
    }
    if (!noSiblings && *(void **)((u8 *)joint + 0x10) != NULL) {
        u8 *j1 = *(u8 **)((u8 *)joint + 0x10);
        u8 *h1 = _hitEnt(j1, parent, mtx, arg4);
        if (*(void **)(j1 + 0xc) != NULL) {
            u8 *j2 = *(u8 **)(j1 + 0xc);
            u8 *h2 = _hitEnt(j2, h1, h1 + 0xc, arg4);
            if (*(void **)(j2 + 0xc) != NULL) {
                *(u8 **)(h2 + 0x108) = hitEntrySub(*(void **)(j2 + 0xc), h2, h2 + 0xc, 0, arg4);
            }
            if (*(void **)(j2 + 0x10) != NULL) {
                *(u8 **)(h2 + 0x10c) = hitEntrySub(*(void **)(j2 + 0x10), h1, h1 + 0xc, 0, arg4);
            }
            *(u8 **)(h1 + 0x108) = h2;
        }
        if (*(void **)(j1 + 0x10) != NULL) {
            u8 *j2 = *(u8 **)(j1 + 0x10);
            u8 *h2 = _hitEnt(j2, parent, mtx, arg4);
            if (*(void **)(j2 + 0xc) != NULL) {
                *(u8 **)(h2 + 0x108) = hitEntrySub(*(void **)(j2 + 0xc), h2, h2 + 0xc, 0, arg4);
            }
            if (*(void **)(j2 + 0x10) != NULL) {
                *(u8 **)(h2 + 0x10c) = hitEntrySub(*(void **)(j2 + 0x10), parent, mtx, 0, arg4);
            }
            *(u8 **)(h1 + 0x10c) = h2;
        }
        *(u8 **)(hit + 0x10c) = h1;
    }
    return hit;
}
#pragma dont_inline off


s32 func_8006debc(u8 *chk, u8 *tri);
s32 func_8006debc(u8 *chk, u8 *tri) {
    Vec3 d0, d1, d2;
    f32 dot, ny, t;
    d0.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0);
    d0.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 4);
    d0.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 8);
    dot = *(f32 *)(tri + 0x48) * d0.x + *(f32 *)(tri + 0x4c) * d0.y + *(f32 *)(tri + 0x50) * d0.z;
    if (*(s32 *)(chk + 0) != 0) {
        if (dot < 0.0f) return 0;
        if (d0.z * *(f32 *)(tri + 0x24) - d0.x * *(f32 *)(tri + 0x2c) < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (d1.z * *(f32 *)(tri + 0x30) - d1.x * *(f32 *)(tri + 0x38) < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (d2.z * *(f32 *)(tri + 0x3c) - d2.x * *(f32 *)(tri + 0x44) < 0.0f) return 0;
    } else {
        if (*(f32 *)(tri + 0x4c) * dot <= 0.0f) return 0;
        if (dot * (d0.z * *(f32 *)(tri + 0x24) - d0.x * *(f32 *)(tri + 0x2c)) < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (dot * (d1.z * *(f32 *)(tri + 0x30) - d1.x * *(f32 *)(tri + 0x38)) < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (dot * (d2.z * *(f32 *)(tri + 0x3c) - d2.x * *(f32 *)(tri + 0x44)) < 0.0f) return 0;
    }
    ny = -*(f32 *)(tri + 0x4c);
    if (*(f32 *)(chk + 0x3c) >= 0.0f && (-dot / ny) >= *(f32 *)(chk + 0x3c)) {
        return 0;
    }
    t = -dot / ny;
    *(f32 *)(chk + 0x24) = *(f32 *)(chk + 0xc);
    *(f32 *)(chk + 0x28) = *(f32 *)(chk + 0x10) - t;
    *(f32 *)(chk + 0x2c) = *(f32 *)(chk + 0x14);
    *(f32 *)(chk + 0x3c) = t;
    if (dot >= 0.0f) {
        *(f32 *)(chk + 0x30) = *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = *(f32 *)(tri + 0x50);
    } else {
        *(f32 *)(chk + 0x30) = -1.0f * *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = -1.0f * *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = -1.0f * *(f32 *)(tri + 0x50);
    }
    return 1;
}

s32 func_8006e160(u8 *chk, u8 *tri);
s32 func_8006e160(u8 *chk, u8 *tri) {
    Vec3 d0, d1, d2;
    f32 dot, ny, t;
    d0.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0);
    d0.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 4);
    d0.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 8);
    dot = *(f32 *)(tri + 0x48) * d0.x + *(f32 *)(tri + 0x4c) * d0.y + *(f32 *)(tri + 0x50) * d0.z;
    if (*(s32 *)(chk + 0) != 0) {
        if (dot < 0.0f) return 0;
        if (d0.z * *(f32 *)(tri + 0x24) - d0.x * *(f32 *)(tri + 0x2c) > 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (d1.z * *(f32 *)(tri + 0x30) - d1.x * *(f32 *)(tri + 0x38) > 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (d2.z * *(f32 *)(tri + 0x3c) - d2.x * *(f32 *)(tri + 0x44) > 0.0f) return 0;
    } else {
        if (*(f32 *)(tri + 0x4c) * dot >= 0.0f) return 0;
        if (dot * (d0.z * *(f32 *)(tri + 0x24) - d0.x * *(f32 *)(tri + 0x2c)) > 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (dot * (d1.z * *(f32 *)(tri + 0x30) - d1.x * *(f32 *)(tri + 0x38)) > 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (dot * (d2.z * *(f32 *)(tri + 0x3c) - d2.x * *(f32 *)(tri + 0x44)) > 0.0f) return 0;
    }
    ny = *(f32 *)(tri + 0x4c);
    if (*(f32 *)(chk + 0x3c) >= 0.0f && (-dot / ny) >= *(f32 *)(chk + 0x3c)) {
        return 0;
    }
    t = -dot / ny;
    *(f32 *)(chk + 0x24) = *(f32 *)(chk + 0xc);
    *(f32 *)(chk + 0x28) = *(f32 *)(chk + 0x10) + t;
    *(f32 *)(chk + 0x2c) = *(f32 *)(chk + 0x14);
    *(f32 *)(chk + 0x3c) = t;
    if (dot >= 0.0f) {
        *(f32 *)(chk + 0x30) = *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = *(f32 *)(tri + 0x50);
    } else {
        *(f32 *)(chk + 0x30) = -1.0f * *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = -1.0f * *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = -1.0f * *(f32 *)(tri + 0x50);
    }
    return 1;
}

typedef s32 (*HitFilterCb)(void *ctx, u8 *obj);

s32 func_80071f44(HitFilterCb cb, s32 is3d, f32 x, f32 y, f32 z, f32 radius, u8 **outArr, s32 maxOut);
s32 func_80071f44(HitFilterCb cb, s32 is3d, f32 x, f32 y, f32 z, f32 radius, u8 **outArr, s32 maxOut) {
    u8 *entry;
    u8 *mw = mapGetWork();
    u8 ctx[0x50];
    Vec3 pos;
    Vec3 tmp;
    u32 mask;
    s32 i;
    s32 j;
    u8 *pctx;
    s32 count;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    pctx = ctx;
    count = 0;
    mask = is3d ? 0x40000000U : 0x20000000U;
    entry = mw;
    for (i = 0; i < *(s32 *)(mw + 0); entry += 0x1a4, i++) {
        u8 *obj = *(u8 **)(entry + 0x18c);
        for (j = 0; j < *(s32 *)(entry + 0x188); j++, obj += 0x114) {
            f32 dist, objRad;
            if (*(u16 *)(obj + 0) & 0x85) continue;
            if (*(s32 *)(*(u8 **)(obj + 8) + 0x5c) == 0) continue;
            if (!(*(u32 *)(obj + 4) & mask)) continue;
            if (*(u32 *)(obj + 4) & 0x40000000U) {
                tmp.x = pos.x - *(f32 *)(obj + 0xf0);
                tmp.y = pos.y - *(f32 *)(obj + 0xf4);
                tmp.z = pos.z - *(f32 *)(obj + 0xf8);
                dist = (f32)sqrt(tmp.x * tmp.x + tmp.y * tmp.y);
                PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, &tmp);
                tmp.x = tmp.x - *(f32 *)(obj + 0xf0);
                tmp.y = tmp.y - *(f32 *)(obj + 0xf4);
                tmp.z = tmp.z - *(f32 *)(obj + 0xf8);
                objRad = (f32)sqrt(tmp.x * tmp.x + tmp.y * tmp.y);
            } else {
                dist = (f32)sqrt(
                    (pos.x - *(f32 *)(obj + 0xf0)) * (pos.x - *(f32 *)(obj + 0xf0)) +
                    (pos.y - *(f32 *)(obj + 0xf4)) * (pos.y - *(f32 *)(obj + 0xf4)) +
                    (pos.z - *(f32 *)(obj + 0xf8)) * (pos.z - *(f32 *)(obj + 0xf8)));
                objRad = *(f32 *)(obj + 0xfc);
            }
            if (dist > radius + objRad) continue;
            if (cb != NULL && !cb(pctx, obj)) continue;
            if (count < maxOut) {
                *outArr++ = obj;
                count++;
            }
        }
    }
    return count;
}


s32 func_8006e400(u8 *chk, u8 *tri);
s32 func_8006e400(u8 *chk, u8 *tri) {
    Vec3 d0, d1, d2;
    f32 dot, denom, t;
    d0.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0);
    d0.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 4);
    d0.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 8);
    dot = *(f32 *)(tri + 0x48) * d0.x + *(f32 *)(tri + 0x4c) * d0.y + *(f32 *)(tri + 0x50) * d0.z;
    if (*(s32 *)(chk + 0) != 0) {
        if (dot < 0.0f) return 0;
        if (d0.x * (-*(f32 *)(tri + 0x28) * *(f32 *)(chk + 0x20)) + d0.y * (*(f32 *)(tri + 0x24) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x2c) * *(f32 *)(chk + 0x18)) + d0.z * (*(f32 *)(tri + 0x28) * *(f32 *)(chk + 0x18)) < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (d1.x * (-*(f32 *)(tri + 0x34) * *(f32 *)(chk + 0x20)) + d1.y * (*(f32 *)(tri + 0x30) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x38) * *(f32 *)(chk + 0x18)) + d1.z * (*(f32 *)(tri + 0x34) * *(f32 *)(chk + 0x18)) < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (d2.x * (-*(f32 *)(tri + 0x40) * *(f32 *)(chk + 0x20)) + d2.y * (*(f32 *)(tri + 0x3c) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x44) * *(f32 *)(chk + 0x18)) + d2.z * (*(f32 *)(tri + 0x40) * *(f32 *)(chk + 0x18)) < 0.0f) return 0;
    } else {
        if (dot * (*(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) + *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20)) >= 0.0f) return 0;
        if (dot * (d0.x * (-*(f32 *)(tri + 0x28) * *(f32 *)(chk + 0x20)) + d0.y * (*(f32 *)(tri + 0x24) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x2c) * *(f32 *)(chk + 0x18)) + d0.z * (*(f32 *)(tri + 0x28) * *(f32 *)(chk + 0x18))) < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        if (dot * (d1.x * (-*(f32 *)(tri + 0x34) * *(f32 *)(chk + 0x20)) + d1.y * (*(f32 *)(tri + 0x30) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x38) * *(f32 *)(chk + 0x18)) + d1.z * (*(f32 *)(tri + 0x34) * *(f32 *)(chk + 0x18))) < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        if (dot * (d2.x * (-*(f32 *)(tri + 0x40) * *(f32 *)(chk + 0x20)) + d2.y * (*(f32 *)(tri + 0x3c) * *(f32 *)(chk + 0x20) - *(f32 *)(tri + 0x44) * *(f32 *)(chk + 0x18)) + d2.z * (*(f32 *)(tri + 0x40) * *(f32 *)(chk + 0x18))) < 0.0f) return 0;
    }
    denom = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) + *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
    if (*(f32 *)(chk + 0x3c) >= 0.0f && (-dot / denom) >= *(f32 *)(chk + 0x3c)) {
        return 0;
    }
    t = -dot / denom;
    *(f32 *)(chk + 0x24) = *(f32 *)(chk + 0xc) + *(f32 *)(chk + 0x18) * t;
    *(f32 *)(chk + 0x28) = *(f32 *)(chk + 0x10);
    *(f32 *)(chk + 0x2c) = *(f32 *)(chk + 0x14) + *(f32 *)(chk + 0x20) * t;
    *(f32 *)(chk + 0x3c) = t;
    if (dot >= 0.0f) {
        *(f32 *)(chk + 0x30) = *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = *(f32 *)(tri + 0x50);
    } else {
        *(f32 *)(chk + 0x30) = -1.0f * *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = -1.0f * *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = -1.0f * *(f32 *)(tri + 0x50);
    }
    return 1;
}

u8 *func_8006f47c(HitFilterCb cb, void *dir, s32 is2d, f32 x, f32 y, f32 z, f32 radius);
u8 *func_8006f47c(HitFilterCb cb, void *dir, s32 is2d, f32 x, f32 y, f32 z, f32 radius) {
    u8 *entry;
    u8 *mw = mapGetWork();
    u8 ctx[0x48];
    Vec3 pos;
    Vec3 tmp;
    f32 bestDist = -1.0f;
    s32 i;
    s32 j;
    s32 bestObj;
    s32 bestEntry;
    u8 *pctx;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    pctx = ctx;
    *(u32 *)(ctx + 4) = is2d ? 0x20000000U : 0x40000000U;
    entry = mw;
    bestObj = -1;
    for (i = 0; i < *(s32 *)(mw + 0); entry += 0x1a4, i++) {
        u8 *obj = *(u8 **)(entry + 0x18c);
        for (j = 0; j < *(s32 *)(entry + 0x188); j++, obj += 0x114) {
            f32 dist, objRad;
            if (*(u16 *)(obj + 0) & 0x85) continue;
            if (*(s32 *)(*(u8 **)(obj + 8) + 0x5c) == 0) continue;
            if (*(u32 *)(obj + 4) & *(u32 *)(ctx + 4)) continue;
            if (*(u32 *)(obj + 4) & 0x40000000U) {
                tmp.x = pos.x - *(f32 *)(obj + 0xf0);
                tmp.y = pos.y - *(f32 *)(obj + 0xf4);
                tmp.z = pos.z - *(f32 *)(obj + 0xf8);
                dist = (f32)sqrt(tmp.x * tmp.x + tmp.y * tmp.y);
                PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, &tmp);
                tmp.x = tmp.x - *(f32 *)(obj + 0xf0);
                tmp.y = tmp.y - *(f32 *)(obj + 0xf4);
                tmp.z = tmp.z - *(f32 *)(obj + 0xf8);
                objRad = (f32)sqrt(tmp.x * tmp.x + tmp.y * tmp.y);
            } else {
                dist = (f32)sqrt(
                    (pos.x - *(f32 *)(obj + 0xf0)) * (pos.x - *(f32 *)(obj + 0xf0)) +
                    (pos.y - *(f32 *)(obj + 0xf4)) * (pos.y - *(f32 *)(obj + 0xf4)) +
                    (pos.z - *(f32 *)(obj + 0xf8)) * (pos.z - *(f32 *)(obj + 0xf8)));
                objRad = *(f32 *)(obj + 0xfc);
            }
            if (dist > radius + objRad) continue;
            if (cb != NULL && !cb(pctx, obj)) continue;
            if (bestDist < 0.0f || bestDist > dist) {
                if (func_8006f128(obj, &pos, dir, radius)) {
                    bestDist = dist;
                    bestObj = j;
                    bestEntry = i;
                }
            }
        }
    }
    if (bestObj < 0) {
        return NULL;
    }
    return *(u8 **)(mw + bestEntry * 0x1a4 + 0x18c) + bestObj * 0x114;
}


s32 func_8006da4c(u8 *chk, u8 *tri);
s32 func_8006da4c(u8 *chk, u8 *tri) {
    Vec3 d0, d1, d2;
    Vec3 c0, c1, c2;
    Vec3 step;
    f32 dot, denom, t;
    d0.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0);
    d0.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 4);
    d0.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 8);
    dot = *(f32 *)(tri + 0x48) * d0.x + *(f32 *)(tri + 0x4c) * d0.y + *(f32 *)(tri + 0x50) * d0.z;
    if (*(s32 *)(chk + 0) != 0) {
        if (dot < 0.0f) return 0;
        PSVECCrossProduct(chk + 0x18, tri + 0x24, &c0);
        if (d0.x * c0.x + d0.y * c0.y + d0.z * c0.z < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        PSVECCrossProduct(chk + 0x18, tri + 0x30, &c1);
        if (d1.x * c1.x + d1.y * c1.y + d1.z * c1.z < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        PSVECCrossProduct(chk + 0x18, tri + 0x3c, &c2);
        if (d2.x * c2.x + d2.y * c2.y + d2.z * c2.z < 0.0f) return 0;
        denom = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) + *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c) + *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
    } else {
        denom = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) + *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c) + *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
        if (denom * dot >= 0.0f) return 0;
        PSVECCrossProduct(chk + 0x18, tri + 0x24, &c0);
        if (dot * (d0.x * c0.x + d0.y * c0.y + d0.z * c0.z) < 0.0f) return 0;
        d1.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0xc);
        d1.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x10);
        d1.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x14);
        PSVECCrossProduct(chk + 0x18, tri + 0x30, &c1);
        if (dot * (d1.x * c1.x + d1.y * c1.y + d1.z * c1.z) < 0.0f) return 0;
        d2.x = *(f32 *)(chk + 0xc) - *(f32 *)(tri + 0x18);
        d2.y = *(f32 *)(chk + 0x10) - *(f32 *)(tri + 0x1c);
        d2.z = *(f32 *)(chk + 0x14) - *(f32 *)(tri + 0x20);
        PSVECCrossProduct(chk + 0x18, tri + 0x3c, &c2);
        if (dot * (d2.x * c2.x + d2.y * c2.y + d2.z * c2.z) < 0.0f) return 0;
    }
    if (*(f32 *)(chk + 0x3c) >= 0.0f && (-dot / denom) >= *(f32 *)(chk + 0x3c)) {
        return 0;
    }
    t = -dot / denom;
    *(f32 *)(chk + 0x3c) = t;
    step.x = *(f32 *)(chk + 0x18) * t;
    step.y = *(f32 *)(chk + 0x1c) * t;
    step.z = *(f32 *)(chk + 0x20) * t;
    *(f32 *)(chk + 0x24) = *(f32 *)(chk + 0xc) + step.x;
    *(f32 *)(chk + 0x28) = *(f32 *)(chk + 0x10) + step.y;
    *(f32 *)(chk + 0x2c) = *(f32 *)(chk + 0x14) + step.z;
    if (dot >= 0.0f) {
        *(f32 *)(chk + 0x30) = *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = *(f32 *)(tri + 0x50);
    } else {
        *(f32 *)(chk + 0x30) = -1.0f * *(f32 *)(tri + 0x48);
        *(f32 *)(chk + 0x34) = -1.0f * *(f32 *)(tri + 0x4c);
        *(f32 *)(chk + 0x38) = -1.0f * *(f32 *)(tri + 0x50);
    }
    return 1;
}

extern void *marioGetPtr(void);
extern f32 PSVecMag(const Vec3 *v);
extern u8 *caseCheckHitObj(u8 *obj);

s32 func_8006f128(u8 *obj, Vec3 *pos, void *dirArg, f32 rad) {
    u8 chk[0x44];
    u8 *pchk = chk;
    Vec3 *dir = (Vec3 *)dirArg;
    u8 *caseObj;
    s32 i, j, hit;
    f32 maxDist, minDist;
    u8 *tri;

    marioGetPtr();
    caseObj = caseCheckHitObj(obj);
    if (caseObj != NULL && *(s32 *)(caseObj + 4) != 0xc) {
        caseObj = NULL;
    }

    for (i = 0; i < 3; i++) {
        if (*(u32 *)(obj + 4) & 0x40000000) {
            switch (i) {
                case 0:
                    maxDist = rad;
                    *(f32 *)(chk + 0x18) = *(f32 *)(obj + 0xf0) - pos->x;
                    *(f32 *)(chk + 0x1c) = *(f32 *)(obj + 0xf4) - pos->y;
                    *(f32 *)(chk + 0x20) = 0.0f;
                    *(f32 *)(chk + 0x3c) = rad;
                    break;
                case 1:
                    maxDist = 10000.0f;
                    *(f32 *)(chk + 0x18) = 0.0f;
                    *(f32 *)(chk + 0x1c) = 0.0f;
                    *(f32 *)(chk + 0x20) = -1.0f;
                    *(f32 *)(chk + 0x3c) = 10000.0f;
                    break;
                case 2:
                    maxDist = 10000.0f;
                    *(f32 *)(chk + 0x18) = 0.0f;
                    *(f32 *)(chk + 0x1c) = 0.0f;
                    *(f32 *)(chk + 0x20) = 1.0f;
                    *(f32 *)(chk + 0x3c) = 10000.0f;
                    break;
            }
        } else {
            *(f32 *)(chk + 0x18) = *(f32 *)(obj + 0xf0) - pos->x;
            *(f32 *)(chk + 0x1c) = *(f32 *)(obj + 0xf4) - pos->y;
            *(f32 *)(chk + 0x20) = *(f32 *)(obj + 0xf8) - pos->z;
        }

        PSVECNormalize((Vec3 *)(pchk + 0x18), (Vec3 *)(pchk + 0x18));
        *(f32 *)(chk + 0x0c) = pos->x;
        *(f32 *)(chk + 0x10) = pos->y;
        *(f32 *)(chk + 0x14) = pos->z;
        hit = 0;
        minDist = -1.0f;
        if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) {
            *(s32 *)(chk + 0x00) = 1;
        } else {
            *(s32 *)(chk + 0x00) = 0;
        }

        tri = *(u8 **)(obj + 0xdc);
        for (j = 0; j < *(s16 *)(obj + 0xd8); j++, tri += 0x54) {
            if (*(s32 *)(chk + 0x00)) {
                f32 dot = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18)
                        + *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c)
                        + *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
                if (dot >= 0.0f) {
                    continue;
                }
            }
            if ((*(u32 *)(obj + 4) & 0x40000000) && i == 0) {
                f32 m1 = PSVecMag((Vec3 *)(tri + 0x48));
                f32 m2 = PSVecMag(dir);
                f32 denom = m2 * m1;
                f32 dot = dir->x * *(f32 *)(tri + 0x48)
                        + dir->y * *(f32 *)(tri + 0x4c)
                        + dir->z * *(f32 *)(tri + 0x50);
                if (dot / denom > 0.7f) {
                    continue;
                }
            }
            if (func_8006da4c(pchk, (u8 *)tri)) {
                if (minDist < 0.0f || minDist > *(f32 *)(chk + 0x3c)) {
                    minDist = *(f32 *)(chk + 0x3c);
                    hit = 1;
                }
            }
        }

        if (minDist <= maxDist && hit) {
            return 1;
        }
        if ((*(u32 *)(obj + 4) & 0x40000000) && caseObj == NULL) {
            break;
        }
        if (*(u32 *)(obj + 4) & 0x20000000) {
            break;
        }
    }
    return 0;
}





void func_80070790(const char *name, Vec3 *minV, Vec3 *maxV);

void func_80070790(const char *name, Vec3 *minV, Vec3 *maxV) {
    u8 *hit = (u8 *)hitNameToPtr(name);
    {
        Vec3 mn = {10000.0f, 10000.0f, 10000.0f};
        *minV = mn;
    }
    {
        Vec3 mx = {-10000.0f, -10000.0f, -10000.0f};
        *maxV = mx;
    }
    if (hit == NULL) {
        Vec3 z1 = {0.0f, 0.0f, 0.0f};
        Vec3 z2 = {0.0f, 0.0f, 0.0f};
        *minV = z1;
        *maxV = z2;
    } else {
        func_8007058c(hit, minV, maxV, 0);
    }
}


extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern void __assert2(const char *file, s32 line, const char *expr, const char *fmt, ...);


const char *hitGetName(u8 *hit);
const char *hitGetName(u8 *hit) {
    u8 *mw;
    s32 n;
    s32 i;
    if (hit == NULL) {
        return lbl_80328598 + 0xbe;
    }
    if (*(u16 *)hit & 0x80U) {
        return lbl_80328598 + 0xbe;
    }
    if (*(void **)(hit + 8) == NULL) {
        return lbl_80328598 + 0xbe;
    }
    mw = (u8 *)mapGetWork();
    n = *(s32 *)mw;
    for (i = 0; i < n; mw += 0x1a4, i++) {
        u8 *buf = *(u8 **)(mw + 0x18c);
        u32 sz = ((*(s32 *)(mw + 0x188) + 0x200) * 0x114 + 0x1f) & ~0x1fU;
        if (hit >= buf && hit < buf + sz) {
            break;
        }
    }
    if (i >= n) {
        return lbl_80328598 + 0xbe;
    }
    return **(const char ***)(hit + 8);
}


extern void __assert(const char *file, s32 line, const char *expr);
extern void PSMTXRotRad(void *mtx, char axis, f32 rad);

u8 *_hitEnt(void *jointPtr, u8 *parent, const void *mtx, s32 mapId) {
    u8 *joint = (u8 *)jointPtr;
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    f32 rotXMtx[3][4];
    f32 rotYMtx[3][4];
    f32 rotZMtx[3][4];
    Vec3 tmpVec;
    u8 *mw = mapGetWork() + mapId * 0x1a4;
    s32 maxObjs = *(s32 *)(mw + 0x188);
    u8 *obj = *(u8 **)(mw + 0x18c);
    s32 j;
    s32 i;
    s32 k;
    s32 total;

    for (i = 0; i < maxObjs; i++, obj += 0x114) {
        if (*(void **)(obj + 8) == NULL || (*(u16 *)obj & 0x80U)) {
            break;
        }
    }
    if (i >= maxObjs) {
        __assert2(lbl_80328598, 0x88, lbl_80328598 + 9, lbl_80328598 + 0x31);
    }

    *(u16 *)obj = 0;
    *(u8 **)(obj + 8) = joint;
    *(s16 *)(obj + 0xda) = (s16)mapId;

    PSMTXTrans(transMtx, *(f32 *)(joint + 0x30), *(f32 *)(joint + 0x34), *(f32 *)(joint + 0x38));
    PSMTXScale(scaleMtx, *(f32 *)(joint + 0x18), *(f32 *)(joint + 0x1c), *(f32 *)(joint + 0x20));
    PSMTXRotRad(rotXMtx, 'x', 0.017453292f * *(f32 *)(joint + 0x24));
    PSMTXRotRad(rotYMtx, 'y', 0.017453292f * *(f32 *)(joint + 0x28));
    PSMTXRotRad(rotZMtx, 'z', 0.017453292f * *(f32 *)(joint + 0x2c));
    PSMTXConcat(transMtx, rotZMtx, transMtx);
    PSMTXConcat(transMtx, rotYMtx, transMtx);
    PSMTXConcat(transMtx, rotXMtx, transMtx);
    PSMTXConcat(transMtx, scaleMtx, obj + 0x3c);
    PSMTXConcat(mtx, obj + 0x3c, obj + 0xc);
    PSMTXIdentity(obj + 0x9c);

    *(u8 **)(obj + 0x104) = parent;
    *(void **)(obj + 0x10c) = NULL;
    *(void **)(obj + 0x108) = NULL;
    *(void **)(obj + 0xdc) = NULL;
    *(u16 *)(obj + 0xe0) = 0;

    if (*(u8 **)(joint + 0x58) != NULL) {
        *(u32 *)(obj + 4) = *(u32 *)(*(u8 **)(joint + 0x58) + 8);
    } else {
        *(u32 *)(obj + 4) = 0;
    }

    if (*(s32 *)(joint + 0x5c) != 0) {
        PSVECAdd((const Vec3 *)(joint + 0x3c), (const Vec3 *)(joint + 0x48), (Vec3 *)(obj + 0xcc));
        PSVECScale((const Vec3 *)(obj + 0xcc), (Vec3 *)(obj + 0xcc), 0.5f);
    } else {
        *(f32 *)(obj + 0xcc) = *(f32 *)(joint + 0x30);
        *(f32 *)(obj + 0xd0) = *(f32 *)(joint + 0x34);
        *(f32 *)(obj + 0xd4) = *(f32 *)(joint + 0x38);
    }

    PSMTXMultVec(obj + 0xc, obj + 0xcc, obj + 0xf0);
    *(f32 *)(joint + 0x3c) -= 0.1f;
    *(f32 *)(joint + 0x40) -= 0.1f;
    *(f32 *)(joint + 0x44) -= 0.1f;
    *(f32 *)(joint + 0x48) += 0.1f;
    *(f32 *)(joint + 0x4c) += 0.1f;
    *(f32 *)(joint + 0x50) += 0.1f;
    PSMTXMultVec(obj + 0xc, *(u8 **)(obj + 8) + 0x48, &tmpVec);
    *(f32 *)(obj + 0xfc) = PSVECDistance(&tmpVec, obj + 0xf0);

    {
        typedef struct HitMesh0 {
            u8 pad0[3];
            u8 isDispList;
            s32 count;
            u8 pad8[8];
            u32 *polys[1];
        } HitMesh0;
        typedef struct HitDispList {
            u8 *dl;
            u32 size;
        } HitDispList;
        typedef struct HitMesh1 {
            u8 pad0[3];
            u8 isDispList;
            s32 count;
            u8 pad8[8];
            HitDispList dls[1];
        } HitMesh1;
        for (total = 0, k = 0; k < *(s32 *)(*(u8 **)(obj + 8) + 0x5c); k++) {
            HitMesh0 *mesh = *(HitMesh0 **)(*(u8 **)(obj + 8) + 0x64 + k * 8);
            if (mesh == NULL) {
                continue;
            }
            if (mesh->isDispList == 0) {
                for (j = 0; j < mesh->count; j++) {
                    total += (s32)mesh->polys[j][0] - 2;
                }
            } else {
                HitMesh1 *m1 = (HitMesh1 *)mesh;
                for (i = 0; i < m1->count; i++) {
                    j = (s32)m1->dls[i].dl;
                    total += (s32)*(u16 *)((u8 *)j + 1) - 2;
                }
            }
        }
    }

    if (total > 0) {
        s16 actual;
        *(void **)(obj + 0xdc) = __memAlloc(1, (u32)(total * 0x54));
        actual = (s16)hitCalcVtxPosition(obj);
        *(s16 *)(obj + 0xd8) = actual;
        if (actual > total) {
            __assert2(lbl_80328598, 0xed, lbl_80328598 + 0x3c, lbl_80328598 + 0x58,
                      **(const char ***)(obj + 8), actual, total);
        }
    }
    return obj;
}

typedef struct HitCheckVecItem {
    s32 oneSided;       // 0x00
    u8 pad04[0x08];     // 0x04
    Vec3 start;         // 0x0c
    Vec3 dir;           // 0x18
    Vec3 hitPos;        // 0x24
    Vec3 hitNorm;       // 0x30
    f32 dist;           // 0x3c
    u32 unk40;          // 0x40
    u8 *hitObj;         // 0x44
} HitCheckVecItem;      // size 0x48

u8 *hitCheckVecFilter2(HitCheckVecItem *checks, s32 count, s32 (*filter)(HitCheckVecItem *, u8 *), Vec3 *axis, f32 maxAxisDist);
u8 *hitCheckVecFilter2(HitCheckVecItem *checks, s32 count, s32 (*filter)(HitCheckVecItem *, u8 *), Vec3 *axis, f32 maxAxisDist) {
    Vec3 bestPos[50];
    Vec3 bestNorm[50];
    f32 bestDist[50];
    f32 minDist[50];
    u8 *bestObj[50];
    Vec3 normTmp;
    Vec3 diff;
    s32 i;
    s32 j;
    u8 *ret;
    s32 k;
    u8 *tri;
    u8 *obj;

    mapGetWork();
    if (((count > 0 && count <= 50) ? 1 : 0) == 0) {
        __assert(lbl_80328598, 0xc2c, lbl_80328598 + 0xbf);
    }
    if (checks->dir.y == 0.0f) {
        __assert2(lbl_80328598, 0xc2d, lbl_80328598 + 0xdb, lbl_80328598 + 0xee, checks->dir.y);
    }
    if (((checks->dir.x != 0.0f || checks->dir.z != 0.0f) ? 1 : 0) == 0) {
        __assert2(lbl_80328598, 0xc2e, lbl_80328598 + 0x118, lbl_80328598 + 0x143, checks->dir.x, checks->dir.z);
    }

    for (i = 0; i < count; i++) {
        minDist[i] = -1.0f;
        bestObj[i] = NULL;
        checks[i].hitObj = NULL;
    }

    if (!(checks->dir.x * checks->dir.x + checks->dir.y * checks->dir.y + checks->dir.z * checks->dir.z)) {
        return NULL;
    }

    for (obj = lbl_805ae830; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
        diff.x = *(f32 *)(obj + 0xf0) - checks->start.x;
        diff.y = *(f32 *)(obj + 0xf4) - checks->start.y;
        diff.z = *(f32 *)(obj + 0xf8) - checks->start.z;
        if (filter != NULL && filter(checks, obj) == 0) {
            continue;
        }
        if (__fabsf(checks->dir.x * diff.x + checks->dir.y * diff.y + checks->dir.z * diff.z) > checks->dist + *(f32 *)(obj + 0xfc)) {
            continue;
        }
        if (__fabsf(axis->x * diff.x + axis->y * diff.y + axis->z * diff.z) > maxAxisDist + *(f32 *)(obj + 0xfc)) {
            continue;
        }
        {
            s32 oneSided = (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1);
            for (i = 0; i < count; i++) {
                checks[i].oneSided = oneSided;
            }
        }
        {
            tri = *(u8 **)(obj + 0xdc);
            for (j = 0; j < *(s16 *)(obj + 0xd8); j++, tri += 0x54) {
                if (checks->oneSided != 0) {
                    if (*(f32 *)(tri + 0x48) * checks->dir.x +
                        *(f32 *)(tri + 0x4c) * checks->dir.y +
                        *(f32 *)(tri + 0x50) * checks->dir.z >= 0.0f) {
                        continue;
                    }
                }
                {
                    for (k = 0; k < count; k++) {
                        if (func_8006da4c((u8 *)&checks[k], tri) != 0) {
                            if (minDist[k] < 0.0f || minDist[k] > checks[k].dist) {
                                minDist[k] = checks[k].dist;
                                bestDist[k] = checks[k].dist;
                                bestPos[k] = checks[k].hitPos;
                                bestNorm[k] = checks[k].hitNorm;
                                bestObj[k] = obj;
                            }
                        }
                    }
                }
            }
        }
    }

    ret = NULL;
    for (i = 0; i < count; i++) {
        checks[i].hitObj = bestObj[i];
        if (bestObj[i] != NULL) {
            ret = bestObj[i];
            PSVECNormalize(&bestNorm[i], &normTmp);
            checks[i].dist = bestDist[i];
            checks[i].hitPos = bestPos[i];
            checks[i].hitNorm = normTmp;
        }
    }
    return ret;
}


void *hitCheckVecFilter(u8 *chk, s32 (*filter)(u8 *, u8 *)) {
    Vec3 bestPos;
    Vec3 bestNorm;
    Vec3 normTmp;
    Vec3 mid;
    u8 *obj;
    u8 *bestObj;
    s32 i;
    f32 bestDist;
    u8 *tri;
    f32 halfLen;
    f32 sz, sy, sx;
    f32 dz, dx, dy;

    mapGetWork();
    bestObj = NULL;
    dy = *(f32 *)(chk + 0x1c);
    dx = *(f32 *)(chk + 0x18);
    dz = *(f32 *)(chk + 0x20);
    if (!(dx * dx + dy * dy + dz * dz)) {
        return NULL;
    }

    bestDist = -1.0f;
    halfLen = *(f32 *)(chk + 0x3c) / 2.0f;
    sx = dx * halfLen;
    sy = dy * halfLen;
    sz = dz * halfLen;
    mid.x = *(f32 *)(chk + 0xc) + sx;
    mid.y = *(f32 *)(chk + 0x10) + sy;
    mid.z = *(f32 *)(chk + 0x14) + sz;
    obj = lbl_805ae830;

    if (0.0f == dy) {
        for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
            if (filter != NULL && !filter(chk, obj)) {
                continue;
            }
            {
                f32 ox = mid.x - *(f32 *)(obj + 0xf0);
                f32 oy = mid.y - *(f32 *)(obj + 0xf4);
                f32 oz = mid.z - *(f32 *)(obj + 0xf8);
                if ((f32)sqrt(ox * ox + oy * oy + oz * oz) > halfLen + *(f32 *)(obj + 0xfc)) {
                    continue;
                }
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
            tri = *(u8 **)(obj + 0xdc);
            for (i = 0; i < *(s16 *)(obj + 0xd8); i++, tri += 0x54) {
                if (*(s32 *)chk != 0) {
                    f32 dot = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) +
                              *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c) +
                              *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
                    if (dot >= 0.0f) {
                        continue;
                    }
                }
                if (func_8006e400(chk, tri)) {
                    if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                        bestObj = obj;
                        bestDist = *(f32 *)(chk + 0x3c);
                        bestPos.x = *(f32 *)(chk + 0x24);
                        bestPos.y = *(f32 *)(chk + 0x28);
                        bestPos.z = *(f32 *)(chk + 0x2c);
                        bestNorm.x = *(f32 *)(chk + 0x30);
                        bestNorm.y = *(f32 *)(chk + 0x34);
                        bestNorm.z = *(f32 *)(chk + 0x38);
                    }
                }
            }
        }
    } else if (0.0f == dx && 0.0f == dz) {
        if (-1.0f == dy) {
            for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
                if (filter != NULL && !filter(chk, obj)) {
                    continue;
                }
                {
                    f32 ox = mid.x - *(f32 *)(obj + 0xf0);
                    f32 oy = mid.y - *(f32 *)(obj + 0xf4);
                    f32 oz = mid.z - *(f32 *)(obj + 0xf8);
                    if ((f32)sqrt(ox * ox + oy * oy + oz * oz) > halfLen + *(f32 *)(obj + 0xfc)) {
                        continue;
                    }
                }
                if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
                tri = *(u8 **)(obj + 0xdc);
                for (i = 0; i < *(s16 *)(obj + 0xd8); i++, tri += 0x54) {
                    if (*(s32 *)chk != 0 && *(f32 *)(tri + 0x4c) <= 0.0f) {
                        continue;
                    }
                    if (func_8006debc(chk, tri)) {
                        if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                            bestObj = obj;
                            bestDist = *(f32 *)(chk + 0x3c);
                            bestPos.x = *(f32 *)(chk + 0x24);
                            bestPos.y = *(f32 *)(chk + 0x28);
                            bestPos.z = *(f32 *)(chk + 0x2c);
                            bestNorm.x = *(f32 *)(chk + 0x30);
                            bestNorm.y = *(f32 *)(chk + 0x34);
                            bestNorm.z = *(f32 *)(chk + 0x38);
                        }
                    }
                }
            }
        } else if (1.0f == dy) {
            for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
                if (filter != NULL && !filter(chk, obj)) {
                    continue;
                }
                {
                    f32 ox = mid.x - *(f32 *)(obj + 0xf0);
                    f32 oy = mid.y - *(f32 *)(obj + 0xf4);
                    f32 oz = mid.z - *(f32 *)(obj + 0xf8);
                    if ((f32)sqrt(ox * ox + oy * oy + oz * oz) > halfLen + *(f32 *)(obj + 0xfc)) {
                        continue;
                    }
                }
                if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
                tri = *(u8 **)(obj + 0xdc);
                for (i = 0; i < *(s16 *)(obj + 0xd8); i++, tri += 0x54) {
                    if (*(s32 *)chk != 0 && *(f32 *)(tri + 0x4c) >= 0.0f) {
                        continue;
                    }
                    if (func_8006e160(chk, tri)) {
                        if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                            bestObj = obj;
                            bestDist = *(f32 *)(chk + 0x3c);
                            bestPos.x = *(f32 *)(chk + 0x24);
                            bestPos.y = *(f32 *)(chk + 0x28);
                            bestPos.z = *(f32 *)(chk + 0x2c);
                            bestNorm.x = *(f32 *)(chk + 0x30);
                            bestNorm.y = *(f32 *)(chk + 0x34);
                            bestNorm.z = *(f32 *)(chk + 0x38);
                        }
                    }
                }
            }
        } else {
            goto any_direction;
        }
    } else {
    any_direction:
        for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
            if (filter != NULL && !filter(chk, obj)) {
                continue;
            }
            {
                f32 ox = mid.x - *(f32 *)(obj + 0xf0);
                f32 oy = mid.y - *(f32 *)(obj + 0xf4);
                f32 oz = mid.z - *(f32 *)(obj + 0xf8);
                if ((f32)sqrt(ox * ox + oy * oy + oz * oz) > halfLen + *(f32 *)(obj + 0xfc)) {
                    continue;
                }
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
            tri = *(u8 **)(obj + 0xdc);
            for (i = 0; i < *(s16 *)(obj + 0xd8); i++, tri += 0x54) {
                if (*(s32 *)chk != 0) {
                    f32 dot = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) +
                              *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c) +
                              *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
                    if (dot >= 0.0f) {
                        continue;
                    }
                }
                if (func_8006da4c(chk, tri)) {
                    if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                        bestObj = obj;
                        bestDist = *(f32 *)(chk + 0x3c);
                        bestPos.x = *(f32 *)(chk + 0x24);
                        bestPos.y = *(f32 *)(chk + 0x28);
                        bestPos.z = *(f32 *)(chk + 0x2c);
                        bestNorm.x = *(f32 *)(chk + 0x30);
                        bestNorm.y = *(f32 *)(chk + 0x34);
                        bestNorm.z = *(f32 *)(chk + 0x38);
                    }
                }
            }
        }
    }

    if (bestObj == NULL) {
        return NULL;
    }

    PSVECNormalize(&bestNorm, &normTmp);
    *(f32 *)(chk + 0x3c) = bestDist;
    *(Vec3 *)(chk + 0x24) = bestPos;
    *(Vec3 *)(chk + 0x30) = normTmp;
    return bestObj;
}


typedef struct {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 e0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
} HitTri54;

void *func_800717d8(u8 *chk, s32 (*filter)(u8 *, u8 *), HitTri54 *outTri);
void *func_800717d8(u8 *chk, s32 (*filter)(u8 *, u8 *), HitTri54 *outTri) {
    u8 *bestTri;
    u8 *obj;
    u8 *bestObj;
    f32 vz, vy, vx;
    f32 dz, dx, dy;
    f32 bestDist, halfLen;
    Vec3 bestPos, bestNorm, normTmp, mid;
    u8 *tri;
    s32 i;

    mapGetWork();
    bestObj = NULL;
    bestTri = NULL;
    dy = *(f32 *)(chk + 0x1c);
    dx = *(f32 *)(chk + 0x18);
    dz = *(f32 *)(chk + 0x20);
    if (!(dx * dx + dy * dy + dz * dz)) {
        return NULL;
    }

    halfLen = *(f32 *)(chk + 0x3c) / 2.0f;
    vx = dx * halfLen;
    vy = dy * halfLen;
    vz = dz * halfLen;
    mid.x = *(f32 *)(chk + 0xc) + vx;
    mid.y = *(f32 *)(chk + 0x10) + vy;
    mid.z = *(f32 *)(chk + 0x14) + vz;
    bestDist = -1.0f;
    obj = lbl_805ae830;

    if (0.0f == dy) {
        for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
            if (filter != NULL && !filter(chk, obj)) {
                continue;
            }
            if ((f32)sqrt((mid.x - *(f32 *)(obj + 0xf0)) * (mid.x - *(f32 *)(obj + 0xf0)) +
                          (mid.y - *(f32 *)(obj + 0xf4)) * (mid.y - *(f32 *)(obj + 0xf4)) +
                          (mid.z - *(f32 *)(obj + 0xf8)) * (mid.z - *(f32 *)(obj + 0xf8))) > halfLen + *(f32 *)(obj + 0xfc)) {
                continue;
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
            tri = *(u8 **)(obj + 0xdc);
            for (i = 0; i < *(s16 *)(obj + 0xd8); i++, tri += 0x54) {
                if (*(s32 *)chk != 0) {
                    f32 dot = *(f32 *)(tri + 0x48) * *(f32 *)(chk + 0x18) +
                              *(f32 *)(tri + 0x4c) * *(f32 *)(chk + 0x1c) +
                              *(f32 *)(tri + 0x50) * *(f32 *)(chk + 0x20);
                    if (dot >= 0.0f) {
                        continue;
                    }
                }
                if (func_8006e400(chk, tri)) {
                    if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                        bestObj = obj;
                        bestTri = tri;
                        bestDist = *(f32 *)(chk + 0x3c);
                        bestPos.x = *(f32 *)(chk + 0x24);
                        bestPos.y = *(f32 *)(chk + 0x28);
                        bestPos.z = *(f32 *)(chk + 0x2c);
                        bestNorm.x = *(f32 *)(chk + 0x30);
                        bestNorm.y = *(f32 *)(chk + 0x34);
                        bestNorm.z = *(f32 *)(chk + 0x38);
                    }
                }
            }
        }
    } else if (0.0f == dx && 0.0f == dz) {
        if (-1.0f == dy) {
            for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
                u8 *t;
                s32 j;
                if (filter != NULL && !filter(chk, obj)) {
                    continue;
                }
                if ((f32)sqrt((mid.x - *(f32 *)(obj + 0xf0)) * (mid.x - *(f32 *)(obj + 0xf0)) +
                              (mid.y - *(f32 *)(obj + 0xf4)) * (mid.y - *(f32 *)(obj + 0xf4)) +
                              (mid.z - *(f32 *)(obj + 0xf8)) * (mid.z - *(f32 *)(obj + 0xf8))) > halfLen + *(f32 *)(obj + 0xfc)) {
                    continue;
                }
                if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
                t = *(u8 **)(obj + 0xdc);
                for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                    if (*(s32 *)chk != 0 && *(f32 *)(t + 0x4c) <= 0.0f) {
                        continue;
                    }
                    if (func_8006debc(chk, t)) {
                        if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                            bestObj = obj;
                            bestTri = t;
                            bestDist = *(f32 *)(chk + 0x3c);
                            bestPos.x = *(f32 *)(chk + 0x24);
                            bestPos.y = *(f32 *)(chk + 0x28);
                            bestPos.z = *(f32 *)(chk + 0x2c);
                            bestNorm.x = *(f32 *)(chk + 0x30);
                            bestNorm.y = *(f32 *)(chk + 0x34);
                            bestNorm.z = *(f32 *)(chk + 0x38);
                        }
                    }
                }
            }
        } else if (1.0f == dy) {
            for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
                u8 *t;
                s32 j;
                if (filter != NULL && !filter(chk, obj)) {
                    continue;
                }
                if ((f32)sqrt((mid.x - *(f32 *)(obj + 0xf0)) * (mid.x - *(f32 *)(obj + 0xf0)) +
                              (mid.y - *(f32 *)(obj + 0xf4)) * (mid.y - *(f32 *)(obj + 0xf4)) +
                              (mid.z - *(f32 *)(obj + 0xf8)) * (mid.z - *(f32 *)(obj + 0xf8))) > halfLen + *(f32 *)(obj + 0xfc)) {
                    continue;
                }
                if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
                t = *(u8 **)(obj + 0xdc);
                for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                    if (*(s32 *)chk != 0 && *(f32 *)(t + 0x4c) >= 0.0f) {
                        continue;
                    }
                    if (func_8006e160(chk, t)) {
                        if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                            bestObj = obj;
                            bestTri = t;
                            bestDist = *(f32 *)(chk + 0x3c);
                            bestPos.x = *(f32 *)(chk + 0x24);
                            bestPos.y = *(f32 *)(chk + 0x28);
                            bestPos.z = *(f32 *)(chk + 0x2c);
                            bestNorm.x = *(f32 *)(chk + 0x30);
                            bestNorm.y = *(f32 *)(chk + 0x34);
                            bestNorm.z = *(f32 *)(chk + 0x38);
                        }
                    }
                }
            }
        } else {
            goto general;
        }
    } else {
    general:
        for (; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
            u8 *t;
            s32 j;
            if (filter != NULL && !filter(chk, obj)) {
                continue;
            }
            if ((f32)sqrt((mid.x - *(f32 *)(obj + 0xf0)) * (mid.x - *(f32 *)(obj + 0xf0)) +
                          (mid.y - *(f32 *)(obj + 0xf4)) * (mid.y - *(f32 *)(obj + 0xf4)) +
                          (mid.z - *(f32 *)(obj + 0xf8)) * (mid.z - *(f32 *)(obj + 0xf8))) > halfLen + *(f32 *)(obj + 0xfc)) {
                continue;
            }
            if (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1) { *(s32 *)chk = 1; } else { *(s32 *)chk = 0; }
            t = *(u8 **)(obj + 0xdc);
            for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                if (*(s32 *)chk != 0) {
                    f32 dot = *(f32 *)(t + 0x48) * *(f32 *)(chk + 0x18) +
                              *(f32 *)(t + 0x4c) * *(f32 *)(chk + 0x1c) +
                              *(f32 *)(t + 0x50) * *(f32 *)(chk + 0x20);
                    if (dot >= 0.0f) {
                        continue;
                    }
                }
                if (func_8006da4c(chk, t)) {
                    if (bestDist < 0.0f || bestDist > *(f32 *)(chk + 0x3c)) {
                        bestObj = obj;
                        bestTri = t;
                        bestDist = *(f32 *)(chk + 0x3c);
                        bestPos.x = *(f32 *)(chk + 0x24);
                        bestPos.y = *(f32 *)(chk + 0x28);
                        bestPos.z = *(f32 *)(chk + 0x2c);
                        bestNorm.x = *(f32 *)(chk + 0x30);
                        bestNorm.y = *(f32 *)(chk + 0x34);
                        bestNorm.z = *(f32 *)(chk + 0x38);
                    }
                }
            }
        }
    }

    if (bestObj == NULL) {
        return NULL;
    }

    PSVECNormalize(&bestNorm, &normTmp);
    *outTri = *(HitTri54 *)bestTri;
    *(f32 *)(chk + 0x3c) = bestDist;
    *(Vec3 *)(chk + 0x24) = bestPos;
    *(Vec3 *)(chk + 0x30) = normTmp;
    return bestObj;
}


u8 *func_800710b4(u8 *chks, s32 count, s32 (*filter)(void *, void *), f32 radius);
u8 *func_800710b4(u8 *chks, s32 count, s32 (*filter)(void *, void *), f32 radius) {
    Vec3 bestPos[50];
    Vec3 bestNorm[50];
    Vec3 mid[50];
    f32 bestDist2[50];
    f32 bestDist[50];
    f32 halfLen[50];
    u8 *bestObj[50];
    s32 i;
    u8 *obj;
    u8 *c;
    Vec3 normTmp;
    u8 *ret;

    mapGetWork();
    if (!((count > 0 && count <= 50) ? 1 : 0)) {
        __assert2(lbl_80328598, 0xc88, lbl_80328598 + 0xbf, lbl_80328598 + 0x172, count);
    }

    for (i = 0, c = chks; i < count; i++, c += 0x48) {
        bestDist[i] = -1.0f;
        bestObj[i] = NULL;
        halfLen[i] = *(f32 *)(c + 0x3c) / 2.0f;
        PSVECScale((Vec3 *)(c + 0x18), &mid[i], halfLen[i]);
        PSVECAdd((Vec3 *)(c + 0xc), &mid[i], &mid[i]);
        *(u8 **)(c + 0x44) = NULL;
    }

    if (!(*(f32 *)(chks + 0x18) * *(f32 *)(chks + 0x18) +
          *(f32 *)(chks + 0x1c) * *(f32 *)(chks + 0x1c) +
          *(f32 *)(chks + 0x20) * *(f32 *)(chks + 0x20))) {
        return NULL;
    }

    for (obj = lbl_805ae830; obj != NULL; obj = *(u8 **)(obj + 0x110)) {
        s32 isOneSided;
        if (filter != NULL && !filter(chks, obj)) {
            continue;
        }
        isOneSided = (*(u8 *)(*(u8 **)(*(u8 **)(obj + 8) + 0x58) + 1) == 1);
        for (i = 0, c = chks; i < count; i++, c += 0x48) {
            f32 dy = *(f32 *)(c + 0x1c);
            if (0.0f == dy) {
                Vec3 d;
                f32 r;
                u8 *t;
                s32 j;
                d.x = *(f32 *)(obj + 0xf0) - *(f32 *)(c + 0xc);
                d.y = *(f32 *)(obj + 0xf4) - *(f32 *)(c + 0x10);
                d.z = *(f32 *)(obj + 0xf8) - *(f32 *)(c + 0x14);
                r = *(f32 *)(c + 0x3c) + *(f32 *)(obj + 0xfc);
                if (d.x * d.x + d.z * d.z > r * r) {
                    continue;
                }
                if (__fabsf(d.y) > radius + *(f32 *)(obj + 0xfc)) {
                    continue;
                }
                *(s32 *)c = isOneSided;
                t = *(u8 **)(obj + 0xdc);
                for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                    if (*(s32 *)c != 0) {
                        f32 dot = *(f32 *)(t + 0x48) * *(f32 *)(c + 0x18) +
                                  *(f32 *)(t + 0x4c) * *(f32 *)(c + 0x1c) +
                                  *(f32 *)(t + 0x50) * *(f32 *)(c + 0x20);
                        if (dot >= 0.0f) {
                            continue;
                        }
                    }
                    if (func_8006e400(c, t)) {
                        if (bestDist[i] < 0.0f || bestDist[i] > *(f32 *)(c + 0x3c)) {
                            bestDist[i] = *(f32 *)(c + 0x3c);
                            bestDist2[i] = *(f32 *)(c + 0x3c);
                            bestPos[i].x = *(f32 *)(c + 0x24);
                            bestPos[i].y = *(f32 *)(c + 0x28);
                            bestPos[i].z = *(f32 *)(c + 0x2c);
                            bestNorm[i].x = *(f32 *)(c + 0x30);
                            bestNorm[i].y = *(f32 *)(c + 0x34);
                            bestNorm[i].z = *(f32 *)(c + 0x38);
                            bestObj[i] = obj;
                        }
                    }
                }
            } else if (0.0f == *(f32 *)(c + 0x18) && 0.0f == *(f32 *)(c + 0x20)) {
                if (-1.0f == dy) {
                    Vec3 d;
                    f32 r;
                    u8 *t;
                    s32 j;
                    d.x = *(f32 *)(obj + 0xf0) - *(f32 *)(c + 0xc);
                    d.y = *(f32 *)(obj + 0xf4) - *(f32 *)(c + 0x10);
                    d.z = *(f32 *)(obj + 0xf8) - *(f32 *)(c + 0x14);
                    r = radius + *(f32 *)(obj + 0xfc);
                    if (__fabsf(d.y) > *(f32 *)(c + 0x3c) + *(f32 *)(obj + 0xfc)) {
                        continue;
                    }
                    if (d.x * d.x + d.z * d.z > r * r) {
                        continue;
                    }
                    *(s32 *)c = isOneSided;
                    t = *(u8 **)(obj + 0xdc);
                    for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                        if (*(s32 *)c != 0 && *(f32 *)(t + 0x4c) <= 0.0f) {
                            continue;
                        }
                        if (func_8006debc(c, t)) {
                            if (bestDist[i] < 0.0f || bestDist[i] > *(f32 *)(c + 0x3c)) {
                                bestDist[i] = *(f32 *)(c + 0x3c);
                                bestDist2[i] = *(f32 *)(c + 0x3c);
                                bestPos[i].x = *(f32 *)(c + 0x24);
                                bestPos[i].y = *(f32 *)(c + 0x28);
                                bestPos[i].z = *(f32 *)(c + 0x2c);
                                bestNorm[i].x = *(f32 *)(c + 0x30);
                                bestNorm[i].y = *(f32 *)(c + 0x34);
                                bestNorm[i].z = *(f32 *)(c + 0x38);
                                bestObj[i] = obj;
                            }
                        }
                    }
                } else if (1.0f == dy) {
                    Vec3 d;
                    f32 r;
                    u8 *t;
                    s32 j;
                    d.x = *(f32 *)(obj + 0xf0) - *(f32 *)(c + 0xc);
                    d.y = *(f32 *)(obj + 0xf4) - *(f32 *)(c + 0x10);
                    d.z = *(f32 *)(obj + 0xf8) - *(f32 *)(c + 0x14);
                    r = radius + *(f32 *)(obj + 0xfc);
                    if (__fabsf(d.y) > *(f32 *)(c + 0x3c) + *(f32 *)(obj + 0xfc)) {
                        continue;
                    }
                    if (d.x * d.x + d.z * d.z > r * r) {
                        continue;
                    }
                    *(s32 *)c = isOneSided;
                    t = *(u8 **)(obj + 0xdc);
                    for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                        if (*(s32 *)c != 0 && *(f32 *)(t + 0x4c) >= 0.0f) {
                            continue;
                        }
                        if (func_8006e160(c, t)) {
                            if (bestDist[i] < 0.0f || bestDist[i] > *(f32 *)(c + 0x3c)) {
                                bestDist[i] = *(f32 *)(c + 0x3c);
                                bestDist2[i] = *(f32 *)(c + 0x3c);
                                bestPos[i].x = *(f32 *)(c + 0x24);
                                bestPos[i].y = *(f32 *)(c + 0x28);
                                bestPos[i].z = *(f32 *)(c + 0x2c);
                                bestNorm[i].x = *(f32 *)(c + 0x30);
                                bestNorm[i].y = *(f32 *)(c + 0x34);
                                bestNorm[i].z = *(f32 *)(c + 0x38);
                                bestObj[i] = obj;
                            }
                        }
                    }
                } else {
                    goto general;
                }
            } else {
            general:
                if (PSVECDistance(&mid[i], (Vec3 *)(obj + 0xf0)) > *(f32 *)(obj + 0xfc) + halfLen[i]) {
                    continue;
                }
                *(s32 *)c = isOneSided;
                {
                    u8 *t = *(u8 **)(obj + 0xdc);
                    s32 j;
                    for (j = 0; j < *(s16 *)(obj + 0xd8); j++, t += 0x54) {
                        if (*(s32 *)c != 0) {
                            f32 dot = *(f32 *)(t + 0x48) * *(f32 *)(c + 0x18) +
                                      *(f32 *)(t + 0x4c) * *(f32 *)(c + 0x1c) +
                                      *(f32 *)(t + 0x50) * *(f32 *)(c + 0x20);
                            if (dot >= 0.0f) {
                                continue;
                            }
                        }
                        if (func_8006da4c(c, t)) {
                            if (bestDist[i] < 0.0f || bestDist[i] > *(f32 *)(c + 0x3c)) {
                                bestDist[i] = *(f32 *)(c + 0x3c);
                                bestDist2[i] = *(f32 *)(c + 0x3c);
                                bestPos[i].x = *(f32 *)(c + 0x24);
                                bestPos[i].y = *(f32 *)(c + 0x28);
                                bestPos[i].z = *(f32 *)(c + 0x2c);
                                bestNorm[i].x = *(f32 *)(c + 0x30);
                                bestNorm[i].y = *(f32 *)(c + 0x34);
                                bestNorm[i].z = *(f32 *)(c + 0x38);
                                bestObj[i] = obj;
                            }
                        }
                    }
                }
            }
        }
    }

    ret = NULL;
    for (i = 0, c = chks; i < count; i++, c += 0x48) {
        *(u8 **)(c + 0x44) = bestObj[i];
        if (bestObj[i] != NULL) {
            ret = bestObj[i];
            PSVECNormalize(&bestNorm[i], &normTmp);
            *(f32 *)(c + 0x3c) = bestDist2[i];
            *(f32 *)(c + 0x24) = bestPos[i].x;
            *(f32 *)(c + 0x28) = bestPos[i].y;
            *(f32 *)(c + 0x2c) = bestPos[i].z;
            *(f32 *)(c + 0x30) = normTmp.x;
            *(f32 *)(c + 0x34) = normTmp.y;
            *(f32 *)(c + 0x38) = normTmp.z;
        }
    }
    return ret;
}

}


static inline void hit_set_gqr5(u32 scale) {
    u32 g = (scale << 8) | 7U;
    register u32 val = (g << 16) | g;
    asm {
        mtspr 0x395, val
    }
}

static inline f32 hit_load_s16_q5(register const s16 *base, register s32 byteOff) {
    register f32 ret;
    asm {
        psq_lx ret, base, byteOff, 1, 5
    }
    return ret;
}

typedef struct HitTri84 {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;
    Vec3 e0;
    Vec3 e1;
    Vec3 e2;
    Vec3 normal;
} HitTri84;


s32 hitCalcVtxPosition(u8 *obj) {
    s32 i;
    Vec3 p0;
    u8 *mw;
    Vec3 p1;
    Vec3 p2;
    s32 j;
    s32 k;
    s32 stride;
    s32 count = 0;
    u8 *mesh;

    stride = (s32)*(void **)(obj + 0xdc);
    i = 0;
    if (i != 0) {
        stride = stride;
    }
    if ((void *)stride == NULL) {
        return 0;
    }

    for (i = 0; i < *(s32 *)(*(u8 **)(obj + 8) + 0x5c); i++) {
        mesh = *(u8 **)(*(u8 **)(obj + 8) + 0x64 + i * 8);
        if (mesh == NULL) {
            continue;
        }
        if (*(u8 *)(mesh + 3) == 0) {
            typedef struct HitPolyUnpacked {
                s32 count;
                s16 idx[1];
            } HitPolyUnpacked;
            typedef struct HitMeshUnpacked {
                u8 pad[4];
                s32 polyCount;
                u32 attr;
                void *vtxTbl;
                HitPolyUnpacked *polys[1];
            } HitMeshUnpacked;
            HitMeshUnpacked *umesh = (HitMeshUnpacked *)mesh;
            s16 i1;
            s16 i2;
            HitTri84 *tri;
            Vec3 *vtx;
            k = 0;
            for (j = 0; j < umesh->polyCount; j++) {
                HitPolyUnpacked *poly = umesh->polys[j];
                for (k = 0; k < poly->count - 2; k++) {
                    s16 *idx;
                    int next1 = k + 1;
                    int next2 = k + 2;
                    idx = &poly->idx[k * 12];
                    i1 = poly->idx[next1 * 12];
                    i2 = poly->idx[next2 * 12];
                    tri = (HitTri84 *)(*(u8 **)(obj + 0xdc) + count * 0x54);
                    vtx = (Vec3 *)(*(u8 **)(*(u8 **)(mesh + 0xc)) + 4);
                    PSMTXMultVec(obj + 0xc, &vtx[*idx], &tri->v0);
                    PSMTXMultVec(obj + 0xc, &vtx[!(k & 1) ? i2 : i1], &tri->v1);
                    PSMTXMultVec(obj + 0xc, &vtx[!(k & 1) ? i1 : i2], &tri->v2);
                    PSVECSubtract(&tri->v2, &tri->v0, &tri->e0);
                    PSVECSubtract(&tri->v0, &tri->v1, &tri->e1);
                    PSVECSubtract(&tri->v1, &tri->v2, &tri->e2);
                    PSVECCrossProduct(&tri->e0, &tri->e1, &tri->normal);
                    if (tri->normal.x != 0.0f || tri->normal.y != 0.0f || tri->normal.z != 0.0f) {
                        count++;
                    }
                }
            }
        } else {
            u32 bit;
            u32 m;
            typedef struct HitMeshPacked {
                u8 pad[4];
                s32 polyCount;
                u32 attr;
                void *vtxTbl;
                struct { u8 *dl; u32 size; } dls[1];
            } HitMeshPacked;
            HitMeshPacked *pmesh = (HitMeshPacked *)mesh;
            mw = mapGetWork();
            m = 0;
            for (bit = 0; bit < 12; bit++) {
                m += (pmesh->attr >> bit) & 1U;
            }
            stride = (s32)(m * 2);
            for (k = 0; k < pmesh->polyCount; k++) {
                u8 *dl = pmesh->dls[k].dl;
                bit = (u32)(*(u16 *)(dl + 1) - 2);
                for (j = 0; j < (s32)bit; j++) {
                    u16 idx0;
                    const s16 *vtx;
                    s32 even;
                    u16 idx2;
                    s32 i0;
                    s32 i1;
                    s32 i2;
                    u16 idx1;
                    register u32 gqr;
                    HitTri84 *tri;
                    vtx = (const s16 *)(*(u8 **)(*(u8 **)(mesh + 0xc)) + 4);
                    tri = (HitTri84 *)(*(u8 **)(obj + 0xdc) + count * 0x54);
                    m = (u32)dl;
                    m += (u32)(stride * (j + 1));
                    idx1 = *(u16 *)(m + 3);
                    m = (u32)dl;
                    m += (u32)(stride * (j + 2));
                    idx2 = *(u16 *)(m + 3);
                    even = !(j & 1);
                    m = (u32)dl;
                    m += (u32)(j * stride);
                    idx0 = *(u16 *)(m + 3);
                    i0 = (s32)(idx0 * 3);
                    i1 = (s32)((even ? idx2 : idx1) * 3);
                    i2 = (s32)((even ? idx1 : idx2) * 3);
                    gqr = (*(u32 *)(*(u8 **)(mw + *(s16 *)(obj + 0xda) * 0x1a4 + 0xb4) + 0x44) << 8) | 7U;
                    gqr |= gqr << 16;
                    asm {
                        mtspr 0x395, gqr
                    }
                    p0.x = hit_load_s16_q5(vtx, (i0) * 2);
                    p0.y = hit_load_s16_q5(vtx, (i0 + 1) * 2);
                    p0.z = hit_load_s16_q5(vtx, (i0 + 2) * 2);
                    p1.x = hit_load_s16_q5(vtx, (i1) * 2);
                    p1.y = hit_load_s16_q5(vtx, (i1 + 1) * 2);
                    p1.z = hit_load_s16_q5(vtx, (i1 + 2) * 2);
                    p2.x = hit_load_s16_q5(vtx, (i2) * 2);
                    p2.y = hit_load_s16_q5(vtx, (i2 + 1) * 2);
                    p2.z = hit_load_s16_q5(vtx, (i2 + 2) * 2);
                    PSMTXMultVec(obj + 0xc, &p0, &tri->v0);
                    PSMTXMultVec(obj + 0xc, &p1, &tri->v1);
                    PSMTXMultVec(obj + 0xc, &p2, &tri->v2);
                    PSVECSubtract(&tri->v2, &tri->v0, &tri->e0);
                    PSVECSubtract(&tri->v0, &tri->v1, &tri->e1);
                    PSVECSubtract(&tri->v1, &tri->v2, &tri->e2);
                    PSVECCrossProduct(&tri->e0, &tri->e1, &tri->normal);
                    if (tri->normal.x != 0.0f || tri->normal.y != 0.0f || tri->normal.z != 0.0f) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
