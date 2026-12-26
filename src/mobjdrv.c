#define PSVECAdd _orig_PSVECAdd
#define PSMTXTrans _orig_PSMTXTrans
#define PSMTXScale _orig_PSMTXScale
#define PSMTXRotRad _orig_PSMTXRotRad
#define PSMTXConcat _orig_PSMTXConcat
#include <common.h>
#undef PSMTXConcat
#undef PSMTXRotRad
#undef PSMTXScale
#undef PSMTXTrans
#undef PSVECAdd

#ifdef __cplusplus
extern "C" {
typedef struct MobjVec3Top { f32 x, y, z; } MobjVec3Top;
static const MobjVec3Top s_mobj_hit_v1a = { -2.5f, 0.0f, -2.5069029331207275f };
static const MobjVec3Top s_mobj_hit_v2a = { 2.5f, 5.663225173950195f, 2.5069029331207275f };
static const MobjVec3Top s_mobj_hit_v1b = { -1.25f, 0.0f, -1.253451943397522f };
static const MobjVec3Top s_mobj_hit_v2b = { 1.25f, 2.8316121101379395f, 1.253451943397522f };
#endif

typedef struct MobjColor {
    u8 r, g, b, a;
} MobjColor;

typedef struct MobjHitSlot {
    void * hit;
    char name[0x84];
} MobjHitSlot; // size 0x88

typedef struct MobjEntry {
    u32 flags;
    u32 flags2;
    char name[0x1c];
    f32 scale;
    u8 pad28[0x20];
    s32 animPoseId;
    u8 alpha;
    u8 col1;
    u8 col2;
    u8 col3;
    u8 pad50[0xc];
    MobjHitSlot hits[3];
    u8 pad1f4[0x18];
    s32 offscreenId;
    u8 pad210[0x2c];
    s32 evtId;
    u8 pad240[0x10];
    void * field_250;
    u8 pad254[0x54];
} MobjEntry; // size 0x2a8

typedef struct MobjWork {
    s32 num;
    MobjEntry * entries;
    u8 pad8[0x4];
    s16 field_c;
    u8 padE[0x2];
    void * subEntries;
    u8 active;
} MobjWork;

extern MobjWork * lbl_805adf10;

extern u8 * animPoseGetAnimBaseDataPtr(s32 id);
extern void * memset(void * dst, s32 val, u32 size);
extern s32 offscreenNameToId(const char * name);
extern void * __memAlloc(s32 heap, u32 size);
extern u32 animPoseGetMaterialEvtColor(s32 id);
extern void func_8002d9bc(s32 a, MobjEntry * mop, MobjColor col, u8 c1, u8 c2, u8 c3);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 * left, u16 * top, u16 * right, u16 * bottom);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom);
extern void func_80029c34(s32, void *);
extern void func_80029e50(s32, void *);
extern s32 evtCheckID(s32 id);
extern u8 * evtEntryType(void * script, s32 priority, s32 flag, s32 type);
extern u8 * dispGetCurWork(void);
extern s32 strcmp(const char * a, const char * b);
extern void __assert2(const char * file, s32 line, const char * cond, const char * fmt, ...);
extern const char * hitGetName(void * hit);
extern void hitGrpAttrOn(s32 flag, const char * name, u32 attr);
extern void hitGrpAttrOff(s32 flag, const char * name, u32 attr);
extern const char * animPoseGetCurrentAnim(s32 id);
extern void animPoseSetAnim(s32 id, const char * name, s32 flag);
extern s32 camCheck3d(s32 camId);
extern void marioResetHitObj(const char * name);
extern void hitDelete(const char * name);
extern void animPoseRelease(s32 id);

// Forward prototypes
MobjEntry * func_8002d890(void);
s32 func_8002d89c(void);
void func_8002ed80(void);
void func_8002ed90(void);
void func_8002e940(MobjEntry * mop);
void mobjDropFromCatch(MobjEntry * mop);
void func_8002e968(MobjEntry * mop);
const char * mobjGetModelName(MobjEntry * mop);
void func_8002eb0c(MobjEntry * mop, void * arg);
MobjEntry * func_8002e980(void);
f32 func_8002ea0c(MobjEntry * mop);
void mobjReset(void);
f32 func_8002e9bc(MobjEntry * mop);
void func_8002d8a8(const char * name);
void mobjInit(void);
void func_8002a03c(s32 a, MobjEntry * mop);
void func_8002a150(s32 a, MobjEntry * mop);
void func_8002a1d4(s32 a, MobjEntry * mop);
u8 * mobjRunEvent(MobjEntry * mop, void * script);
void func_8002a0bc(s32 a, MobjEntry * mop);
MobjEntry * mobjNameToPtrNoAssert(const char * name);
void func_8002d914(const char * name);
MobjEntry * mobjNameToPtr(const char * name);
void func_8002d720(const char * name, u32 attr);
void func_8002d7d8(const char * name, u32 attr);
void func_8002ea54(void);
s32 func_8002cf0c(u8 * a, u8 * hit);
void func_8002a258(s32 a, MobjEntry * mop);
void mobjDelete(const char * name);
void func_8002a31c(s32 a, MobjEntry * mop);

MobjEntry * func_8002d890(void) {
    return lbl_805adf10->entries;
}

s32 func_8002d89c(void) {
    return lbl_805adf10->num;
}

void func_8002ed80(void) {
    lbl_805adf10->active = 1;
}

void func_8002ed90(void) {
    lbl_805adf10->active = 0;
}

void func_8002e940(MobjEntry * mop) {
    mop->flags |= 0x00020000U;
    mop->flags &= ~0x00000020U;
}

void mobjDropFromCatch(MobjEntry * mop) {
    mop->flags &= ~0x00020000U;
    mop->flags |= 0x00000020U;
}

void func_8002e968(MobjEntry * mop) {
    mop->flags &= ~0x00020000U;
    mop->flags |= 0x00000020U;
    mop->flags |= 0x00040000U;
}

const char * mobjGetModelName(MobjEntry * mop) {
    return (const char *)(animPoseGetAnimBaseDataPtr(mop->animPoseId) + 4);
}

void func_8002eb0c(MobjEntry * mop, void * arg) {
    if (mop != NULL && (mop->flags & 1U) && !(mop->flags & 8U)) {
        mop->field_250 = arg;
        mop->flags |= 8U;
    }
}

MobjEntry * func_8002e980(void) {
    s32 n = lbl_805adf10->num;
    MobjEntry * mop = lbl_805adf10->entries;
    s32 i;
    for (i = 0; i < n; i++, mop++) {
        if ((mop->flags & 1U) && (mop->flags & 0x00040000U)) {
            return mop;
        }
    }
    return NULL;
}

f32 func_8002ea0c(MobjEntry * mop) {
    u8 * base = animPoseGetAnimBaseDataPtr(mop->animPoseId);
    f32 v = *(f32 *)(base + 0xe0);
    if (v < 0.0f) {
        v = -v;
    }
    return 10.0f * (mop->scale * v);
}

void mobjReset(void) {
    memset(lbl_805adf10->entries, 0, (u32)(lbl_805adf10->num * 0x2a8));
    lbl_805adf10->field_c = 0;
    lbl_805adf10->active = 1;
}

f32 func_8002e9bc(MobjEntry * mop) {
    u8 * base = animPoseGetAnimBaseDataPtr(mop->animPoseId);
    f32 diff = *(f32 *)(base + 0xdc) - *(f32 *)(base + 0xd0);
    if (diff < 0.0f) {
        diff = -diff;
    }
    return 10.0f * (mop->scale * diff);
}

void func_8002d8a8(const char * name) {
    MobjEntry * mop = lbl_805adf10->entries;
    s32 id = offscreenNameToId(name);
    s32 i;
    for (i = 0; i < lbl_805adf10->num; i++, mop++) {
        if ((mop->flags & 1U) && !(mop->flags2 & 2U)) {
            mop->offscreenId = id;
        }
    }
}

void mobjInit(void) {
    lbl_805adf10->num = 0x100;
    lbl_805adf10->entries = (MobjEntry *)__memAlloc(0, (u32)(lbl_805adf10->num * 0x2a8));
    lbl_805adf10->field_c = 0;
    lbl_805adf10->subEntries = __memAlloc(0, (u32)(lbl_805adf10->num * 0x18));
    lbl_805adf10->active = 1;
}

void func_8002a03c(s32 a, MobjEntry * mop) {
    u32 c = animPoseGetMaterialEvtColor(mop->animPoseId);
    MobjColor col;
    col.r = (u8)(c >> 24);
    col.g = (u8)(c >> 16);
    col.b = (u8)(c >> 8);
    col.a = mop->alpha;
    func_8002d9bc(a, mop, col, mop->col1, mop->col2, mop->col3);
}

void func_8002a150(s32 a, MobjEntry * mop) {
    u16 left, top, right, bottom;
    if (mop->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_80029c34(a, mop);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(mop->offscreenId, left, top, right, bottom);
    }
}

void func_8002a1d4(s32 a, MobjEntry * mop) {
    u16 left, top, right, bottom;
    if (mop->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_80029e50(a, mop);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(mop->offscreenId, left, top, right, bottom);
    }
}

u8 * mobjRunEvent(MobjEntry * mop, void * script) {
    u8 * evt;
    if (script == NULL) {
        return NULL;
    }
    if (evtCheckID(mop->evtId)) {
        return NULL;
    }
    mop->evtId = 0;
    evt = evtEntryType(script, 0x1e, 0, 0);
    *(MobjEntry **)(evt + 0x16c) = mop;
    mop->evtId = *(s32 *)(evt + 0x158);
    return evt;
}

void func_8002a0bc(s32 a, MobjEntry * mop) {
    u32 c = animPoseGetMaterialEvtColor(mop->animPoseId);
    MobjColor col;
    u8 c1, c2, c3;
    col.a = (u8)c;
    col.r = (u8)(c >> 24);
    col.g = (u8)(c >> 16);
    col.b = (u8)(c >> 8);
    c1 = mop->col1;
    c2 = mop->col2;
    c3 = mop->col3;
    switch ((s32)dispGetCurWork()[1]) {
        case 4:
            func_8002d9bc(a, mop, col, c1, c2, c3);
            break;
    }
}

MobjEntry * mobjNameToPtrNoAssert(const char * name) {
    s32 i = 0;
    s32 n = lbl_805adf10->num;
    MobjEntry * mop = lbl_805adf10->entries;
    for (; i < n; i++, mop++) {
        if ((mop->flags & 1U) && strcmp(mop->name, name) == 0) {
            break;
        }
    }
    if (i >= n) {
        return NULL;
    }
    return mop;
}

void func_8002d914(const char * name) {
    MobjEntry * mop = lbl_805adf10->entries;
    s32 id = offscreenNameToId(name);
    s32 i;
    for (i = 0; i < lbl_805adf10->num; i++, mop++) {
        if ((mop->flags & 1U) && !(mop->flags2 & 2U) && mop->offscreenId != -1) {
            if (mop->offscreenId != id) {
                __assert2("mobjdrv.c", 0xbee, "mop->offscreenId == id",
                          "\x88\xe1\x82\xa4\x82\xe0\x82\xcc\x82\xf0\x8f\xc1\x82\xbb\x82\xa4\x82\xc6\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7");
            }
            mop->offscreenId = -1;
        }
    }
}

MobjEntry * mobjNameToPtr(const char * name) {
    s32 i;
    s32 n = lbl_805adf10->num;
    MobjEntry * mop = lbl_805adf10->entries;
    for (i = 0; i < n; i++, mop++) {
        if ((mop->flags & 1U) && strcmp(mop->name, name) == 0) {
            break;
        }
    }
    if (i >= n) {
        extern const char lbl_80323cd0[];
        __assert2(lbl_80323cd0 + 0x6c, 0x969, lbl_80323cd0 + 0x96,
                  lbl_80323cd0 + 0x10a,
                  name);
    }
    return mop;
}

void func_8002d720(const char * name, u32 attr) {
    MobjEntry * mop = mobjNameToPtrNoAssert(name);
    if (mop != NULL) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (mop->hits[i].hit != NULL) {
                hitGrpAttrOn(0, hitGetName(mop->hits[i].hit), attr);
            }
        }
    }
}

void func_8002d7d8(const char * name, u32 attr) {
    MobjEntry * mop = mobjNameToPtrNoAssert(name);
    if (mop != NULL) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (mop->hits[i].hit != NULL) {
                hitGrpAttrOff(0, hitGetName(mop->hits[i].hit), attr);
            }
        }
    }
}

extern const char lbl_80323cd0[];
void func_8002ea54(void) {
    s32 i;
    s32 n = lbl_805adf10->num;
    MobjEntry * mop = lbl_805adf10->entries;
    for (i = 0; i < n; i++, mop++) {
        if (mop->flags & 1U) {
            const char * model = mobjGetModelName(mop);
            if (strcmp(model, lbl_80323cd0 + 0x173) == 0 || strcmp(model, lbl_80323cd0 + 0x189) == 0) {
                if (strcmp(animPoseGetCurrentAnim(mop->animPoseId), lbl_80323cd0 + 0x19b) == 0) {
                    animPoseSetAnim(mop->animPoseId, lbl_80323cd0 + 0x19b, 1);
                }
            }
        }
    }
}

s32 func_8002cf0c(u8 * a, u8 * hit) {
    u32 attr = *(u32 *)(hit + 4);
    if (camCheck3d(5)) {
        if (attr & 0x40000000U) {
            return 0;
        }
    } else {
        if (attr & 0x20000000U) {
            return 0;
        }
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    if (*(u32 *)(*(u8 **)(hit + 0x100)) & 0x00000100U) {
        return 0;
    }
    { f32 d = *(f32 *)(a + 0xc) - *(f32 *)(hit + 0xf0); f32 lim = 100.0f; return !(__fabs(d) > lim); }
}

void func_8002a258(s32 a, MobjEntry * mop) {
    u16 left, top, right, bottom;
    if (mop->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_8002a03c(a, mop);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(mop->offscreenId, left, top, right, bottom);
    }
}

void mobjDelete(const char * name) {
    s32 i;
    s32 n = lbl_805adf10->num;
    MobjEntry * mop = lbl_805adf10->entries;
    for (i = 0; i < n; i++, mop++) {
        if ((mop->flags & 1U) && strcmp(mop->name, name) == 0) {
            s32 j;
            for (j = 0; j < 3; j++) {
                if (mop->hits[j].hit != NULL) {
                    marioResetHitObj(mop->hits[j].name);
                    hitDelete(mop->hits[j].name);
                    mop->hits[j].hit = NULL;
                }
            }
            animPoseRelease(mop->animPoseId);
            mop->flags &= ~1U;
            break;
        }
    }
}

void func_8002a31c(s32 a, MobjEntry * mop) {
    u16 left, top, right, bottom;
    if (mop->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_8002a0bc(a, mop);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(mop->offscreenId, left, top, right, bottom);
    }
}

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
extern "C" {
#endif

typedef struct MobjColor4 { u8 r, g, b, a; } MobjColor4;
extern u8 lbl_805af648, lbl_805af649, lbl_805af64a, lbl_805af64b;
extern u8 lbl_805af640, lbl_805af641, lbl_805af642, lbl_805af643;
extern void PSVECAdd(const void *, const void *, void *);
extern void PSMTXTrans(void *, f32, f32, f32);
extern void PSMTXScale(void *, f32, f32, f32);
extern void PSMTXRotRad(void *, char, f32);
extern void PSMTXConcat(const void *, const void *, void *);
extern void hitReCalcMatrix(void *, void *);
extern void animPoseSetMaterialAnmColor(s32, u8, u8, u8, u8);
extern void animPoseSetMaterialEvtColor(s32, MobjColor4);
extern void animPoseSetFlagF0Off(s32, u32);
extern void animPoseSetFlagF0On(s32, u32);
extern void animPoseDrawMtx(s32, void *, f32, s32, f32);
extern void func_800297c0(s32 camId, u8 *mobj);

void mobjHitOff(const char * name);
void mobjHitOn(const char * name);
void mobjCalcMtx2(u8 * mobj);

void mobjHitOff(const char * name) {
    u8 * wp = (u8 *)lbl_805adf10;
    u8 * p;
    s32 n = *(s32 *)wp;
    p = *(u8 **)(wp + 4);
    s32 i;
    for (i = 0; i < n; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && strcmp((const char *)(p + 8), name) == 0) {
            break;
        }
    }
    if (i >= n) {
        p = NULL;
    }
    if (p != NULL) {
        u8 * h;
        h = *(u8 **)(p + 0x5c);
        if (h != NULL) {
            *(u16 *)h |= 1U;
        }
        h = *(u8 **)(p + 0xe4);
        if (h != NULL) {
            *(u16 *)h |= 1U;
        }
        h = *(u8 **)(p + 0x16c);
        if (h != NULL) {
            *(u16 *)h |= 1U;
        }
    }
}

void mobjHitOn(const char * name) {
    u8 * wp = (u8 *)lbl_805adf10;
    u8 * p;
    s32 n = *(s32 *)wp;
    p = *(u8 **)(wp + 4);
    s32 i;
    for (i = 0; i < n; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && strcmp((const char *)(p + 8), name) == 0) {
            break;
        }
    }
    if (i >= n) {
        p = NULL;
    }
    if (p != NULL) {
        u8 * h;
        h = *(u8 **)(p + 0x5c);
        if (h != NULL) {
            *(u16 *)h &= ~1U;
        }
        h = *(u8 **)(p + 0xe4);
        if (h != NULL) {
            *(u16 *)h &= ~1U;
        }
        h = *(u8 **)(p + 0x16c);
        if (h != NULL) {
            *(u16 *)h &= ~1U;
        }
    }
}

void mobjCalcMtx2(u8 * mobj) {
    f32 outMtx[3][4];
    f32 rotZ[3][4];
    f32 rotY[3][4];
    f32 rotX[3][4];
    f32 scaleMtx[3][4];
    f32 transMtx[3][4];
    f32 pos[3];
    s32 i;
    PSVECAdd(mobj + 0x18, mobj + 0x200, pos);
    PSMTXTrans(transMtx, pos[0], pos[1], pos[2]);
    PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
    PSMTXRotRad(rotX, 'x', 0.017453292f * *(f32 *)(mobj + 0x30));
    PSMTXRotRad(rotY, 'y', 0.017453292f * *(f32 *)(mobj + 0x34));
    PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32 *)(mobj + 0x38));
    PSMTXConcat(transMtx, rotZ, transMtx);
    PSMTXConcat(transMtx, rotY, transMtx);
    PSMTXConcat(transMtx, rotX, transMtx);
    PSMTXConcat(transMtx, scaleMtx, outMtx);
    for (i = 0; i < 3; i++, mobj += 0x88) {
        void * h = *(void **)(mobj + 0x5c);
        if (h != NULL) {
            hitReCalcMatrix(h, outMtx);
        }
    }
}

void func_80029e50(s32 camId, void * mobj_v);
void func_80029e50(s32 camId, void * mobj_v) {
    u8 * mobj = (u8 *)mobj_v;
    (void)camId;
    MobjColor4 col;
    u8 * dw;
    f32 scaleMtx[3][4];
    f32 rotMtx[3][4];
    f32 mtx[3][4];
    animPoseSetMaterialAnmColor(*(s32 *)(mobj + 0x48), *(u8 *)(mobj + 0x4d), *(u8 *)(mobj + 0x4e), *(u8 *)(mobj + 0x4f), 0);
    col.r = lbl_805af648;
    col.g = lbl_805af649;
    col.b = lbl_805af64a;
    col.a = lbl_805af64b;
    animPoseSetMaterialEvtColor(*(s32 *)(mobj + 0x48), col);
    animPoseSetFlagF0Off(*(s32 *)(mobj + 0x48), 0x2000U);
    dw = (u8 *)dispGetCurWork();
    PSMTXTrans(mtx, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
    if (*(f32 *)(mobj + 0x38) != 0.0f) {
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    if (*(f32 *)(mobj + 0x34) != 0.0f) {
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * *(f32 *)(mobj + 0x34));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    if (*(f32 *)(mobj + 0x30) != 0.0f) {
        PSMTXRotRad(rotMtx, 'x', 0.017453292f * *(f32 *)(mobj + 0x30));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x24), *(f32 *)(mobj + 0x28), *(f32 *)(mobj + 0x2c));
    PSMTXConcat(mtx, scaleMtx, mtx);
    switch (*(u8 *)(dw + 1)) {
        case 4:
            animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 1, 10.0f);
            break;
        case 7:
            animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 2, 10.0f);
            break;
        case 10:
        default:
            animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 3, 10.0f);
            break;
    }
    animPoseSetMaterialAnmColor(*(s32 *)(mobj + 0x48), 0xff, 0, 0, 0);
}

void func_80029c34(s32 camId, void * mobj_v);
void func_80029c34(s32 camId, void * mobj_v) {
    u8 * mobj = (u8 *)mobj_v;
    MobjColor4 col;
    MobjColor4 col2;
    f32 scaleMtx[3][4];
    f32 rotMtx[3][4];
    f32 mtx[3][4];
    {
        u32 raw = animPoseGetMaterialEvtColor(*(s32 *)(mobj + 0x48));
        col.r = (u8)(raw >> 24);
        col.g = (u8)(raw >> 16);
        col.b = (u8)(raw >> 8);
        col.a = *(u8 *)(mobj + 0x4c);
    }
    animPoseSetMaterialAnmColor(*(s32 *)(mobj + 0x48), *(u8 *)(mobj + 0x4d), *(u8 *)(mobj + 0x4e), *(u8 *)(mobj + 0x4f), 0);
    animPoseSetMaterialEvtColor(*(s32 *)(mobj + 0x48), col);
    animPoseSetFlagF0On(*(s32 *)(mobj + 0x48), 0x2000U);
    PSMTXTrans(mtx, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
    if (*(f32 *)(mobj + 0x38) != 0.0f) {
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    if (*(f32 *)(mobj + 0x34) != 0.0f) {
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * *(f32 *)(mobj + 0x34));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    if (*(f32 *)(mobj + 0x30) != 0.0f) {
        PSMTXRotRad(rotMtx, 'x', 0.017453292f * *(f32 *)(mobj + 0x30));
        PSMTXConcat(mtx, rotMtx, mtx);
    }
    PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x24), *(f32 *)(mobj + 0x28), *(f32 *)(mobj + 0x2c));
    PSMTXConcat(mtx, scaleMtx, mtx);
    animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 1, 10.0f);
    animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 2, 10.0f);
    animPoseDrawMtx(*(s32 *)(mobj + 0x48), mtx, 0.0f, 3, 10.0f);
    animPoseSetMaterialAnmColor(*(s32 *)(mobj + 0x48), 0xff, 0, 0, 0);
    col2.r = lbl_805af640;
    col2.g = lbl_805af641;
    col2.b = lbl_805af642;
    col2.a = lbl_805af643;
    animPoseSetMaterialEvtColor(*(s32 *)(mobj + 0x48), col2);
    animPoseSetFlagF0Off(*(s32 *)(mobj + 0x48), 0x2000U);
    if (*(u8 *)(mobj + 0x4f) != 0) {
        func_800297c0(camId, mobj);
    }
}

extern u8 *camGetPtr(s32 id);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(s32 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(s32 enable, s32 func, s32 update);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanMatColor(s32 chan, MobjColor color);
extern void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetLineWidth(u8 width, s32 texOffsets);
extern void GXLoadPosMtxImm(f32 mtx[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
extern u8 lbl_80409100[5];

static inline void MOBJ_GX_POS3F(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}

typedef struct { f32 x, y, z; } MobjMobjVec;

void func_800297c0(s32 camId, u8 *mobj) {
    f32 mtx[3][4];
    f32 rotMtx[3][4];
    f32 scaleMtx[3][4];
    MobjMobjVec maxV;
    MobjMobjVec minV;
    u8 *cam = camGetPtr(camId);
    u8 *base = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));

    maxV = *(MobjMobjVec *)(base + 0xd0);
    minV = *(MobjMobjVec *)(base + 0xdc);

    if (*(u8 *)(mobj + 0x4d) == 0 && *(u8 *)(mobj + 0x4f) == 0xff) {
        GXSetBlendMode(0, 1, 0, 0);
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 1);
    }
    GXSetNumChans(1);
    GXSetChanMatColor(4, (MobjColor){lbl_80409100[0], lbl_80409100[1], lbl_80409100[2], *(u8 *)(mobj + 0x4f)});
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetLineWidth(lbl_80409100[4], 0);

    PSMTXTrans(mtx, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
    PSMTXScale(scaleMtx, 10.0f * *(f32 *)(mobj + 0x24), 10.0f * *(f32 *)(mobj + 0x28), 10.0f * *(f32 *)(mobj + 0x2c));
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * *(f32 *)(mobj + 0x34));
    PSMTXConcat(mtx, rotMtx, mtx);
    PSMTXConcat(mtx, scaleMtx, mtx);
    PSMTXConcat((f32 (*)[4])(cam + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, maxV.z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(maxV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, minV.z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, minV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, minV.y, minV.z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, maxV.z);
    MOBJ_GX_POS3F(maxV.x, maxV.y, minV.z);
    MOBJ_GX_POS3F(minV.x, maxV.y, minV.z);
}

extern u8 lbl_80403920[];
extern void *func_8005b52c(void);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, s32 norm, u32 post);
extern void GXSetArray(s32 attr, void *basePtr, u8 stride);
extern u8 *animGetPtr(void);
extern u8 *animPoseGetAnimPosePtr(s32 id);
extern void TPLGetGXTexObjFromPalette(void *pal, void *texObj, u32 id);
extern void GXInitTexObjWrapMode(void *texObj, s32 s, s32 t);
extern void GXInitTexObjLOD(void *texObj, s32 minFilt, s32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, s32 biasClamp, s32 doEdgeLod, s32 maxAniso);
extern void GXLoadTexObj(void *texObj, s32 id);
extern void GXSetTevColor(s32 id, MobjColor color);
extern u32 animPoseGetFlagF4(s32 id);
extern void func_802498f4(void *buf, s32 arg);
extern void GXSetCullMode(s32 mode);
extern void GXCallDisplayList(void *list, u32 nbytes);

void func_8002d9bc(s32 camId, MobjEntry *mobjEntry, MobjColor col, u8 c1, u8 c2, u8 c3) {
    f32 mtx[3][4];
    f32 scaleMtx[3][4];
    u8 texObj[0x20];
    u8 tevBuf[0x20];
    u8 *tbl = lbl_80403920;
    u8 *mobj = (u8 *)mobjEntry;
    u8 *cam = camGetPtr(camId);
    f32 scale = 25.0f * *(f32 *)(mobj + 0x24);
    u8 *animWork;
    u8 *pose;
    void *pal;

    (void)c3;

    if (func_8005b52c() != (void *)func_8002d9bc) {
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
        GXSetNumTevStages(3);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXSetTevOrder(1, 0xff, 0xff, 0xff);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        GXSetTevColorIn(1, 0xf, 0, 2, 0xf);
        GXSetTevAlphaIn(1, 7, 0, 1, 7);
        GXSetTevOrder(2, 0xff, 0xff, 0xff);
        GXSetTevColorOp(2, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
        GXSetTevColorIn(2, 0, 6, 7, 0xf);
        GXSetTevAlphaIn(2, 7, 7, 7, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 2);
        GXSetVtxAttrFmt(0, 9, 1, 3, 0xe);
        GXSetArray(9, tbl + 0x2120, 6);
        GXSetVtxDesc(0xb, 2);
        GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
        GXSetArray(0xb, tbl + 0x2160, 4);
        GXSetVtxDesc(0xd, 2);
        GXSetVtxAttrFmt(0, 0xd, 1, 3, 0xd);
        GXSetArray(0xd, tbl + 0x2180, 4);
    }

    animWork = animGetPtr();
    pose = animPoseGetAnimPosePtr(*(s32 *)(mobj + 0x48));
    pal = **(void ***)(*(u8 **)(*(u8 **)(animWork + 8) + *(s32 *)(*(u8 **)animWork + (*(s32 *)(pose + 0x10) << 4) + 0xc) * 0xc + 8) + 0xa4);
    TPLGetGXTexObjFromPalette(pal, texObj, 0);
    GXInitTexObjWrapMode(texObj, 1, 1);
    GXInitTexObjLOD(texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(texObj, 0);

    PSMTXTrans(mtx, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
    PSMTXScale(scaleMtx, scale, scale, scale);
    PSMTXConcat(mtx, scaleMtx, mtx);
    PSMTXConcat((f32 (*)[4])(cam + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);

    GXSetTevColor(1, (MobjColor){col.r, col.g, col.b, (u8)((col.a * c1) / 255)});
    col.r = lbl_80409100[5];
    col.g = lbl_80409100[6];
    col.b = lbl_80409100[7];
    col.a = c2;
    GXSetTevColor(3, col);

    if (animPoseGetFlagF4(*(s32 *)(mobj + 0x48)) & 0x00100000U) {
        *(u32 *)(tevBuf + 0x10) = 3;
        func_802498f4(tevBuf, 0);
        GXSetNumTevStages((u8)*(u32 *)(tevBuf + 0x10));
    }

    if (*(s32 *)(cam + 0x158) != 1) {
        s32 pass;
        {
            void **dlTbl = (void **)(tbl + 0x2280);
            u8 *szTbl = tbl + 0x2298;
            for (pass = 0; pass < 2; pass++) {
                u32 i;
                u8 *szPtr;
                GXSetCullMode(pass == 0 ? 1 : 2);
                szPtr = szTbl;
                for (i = 0; i < 6; i++, szPtr++) {
                    if (*(u16 *)(mobj + 0x25a) & (1 << i)) {
                        GXCallDisplayList(dlTbl[i], (u32)(*szPtr) << 5);
                    }
                }
            }
        }
    } else {
        GXSetCullMode(2);
        GXCallDisplayList(((void **)(tbl + 0x2280))[3], (u32)(tbl + 0x2298)[3] << 5);
    }
}

void func_8002e4c8(s32 camId, s32 param);
void func_8002e4c8(s32 camId, s32 param) {
    u8 *cam = camGetPtr(camId);
    s32 idx = (param >> 8) * 2;
    MobjMobjVec *sub = (MobjMobjVec *)lbl_805adf10->subEntries;
    MobjMobjVec *maxV = &sub[idx];
    MobjMobjVec *minV = &sub[idx + 1];

    GXSetNumChans(1);
    GXSetChanMatColor(4, (MobjColor){lbl_80409100[0], lbl_80409100[1], lbl_80409100[2], (u8)param});
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetLineWidth(lbl_80409100[4], 0);
    GXLoadPosMtxImm((f32 (*)[4])(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, maxV->z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(maxV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, minV->z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, minV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, minV->y, minV->z);

    GXBegin(0xb0, 0, 5);
    MOBJ_GX_POS3F(minV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, maxV->z);
    MOBJ_GX_POS3F(maxV->x, maxV->y, minV->z);
    MOBJ_GX_POS3F(minV->x, maxV->y, minV->z);
}


extern u8 *gp;
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void *hitCheckFilter(void *filter, f32 *hx, f32 *hy, f32 *hz, f32 *len, f32 *nx, f32 *ny, f32 *nz,
                            f32 px, f32 py, f32 pz, f32 dx, f32 dy, f32 dz);

void func_8002d2c0(u8 *obj);
void func_8002d2c0(u8 *obj) {
    f32 ratio;
    f32 dist;
    f32 halfW;
    f32 vx;
    f32 vz;
    u8 *base;
    f32 stepY;
    f32 width;
    f32 height;
    f32 dir[3];
    f32 hx, hy, hz, hitLen, nx, ny, nz;
    void *hit;
    s32 i;

    ratio = 60.0f / (f32)*(s32 *)(gp + 4);
    vx = *(f32 *)(obj + 0x3c) * ratio;
    vz = *(f32 *)(obj + 0x44) * ratio;
    *(void **)(obj + 0x220) = NULL;
    if (!*(f32 *)(obj + 0x3c) && !*(f32 *)(obj + 0x44)) {
        return;
    }
    dist = distABf(0.0f, 0.0f, vx, vz);
    angleABf(0.0f, 0.0f, vx, vz);
    if (dist < 1.0f) {
        *(f32 *)(obj + 0x3c) = 0.0f;
        *(f32 *)(obj + 0x44) = 0.0f;
        return;
    }
    base = animPoseGetAnimBaseDataPtr(*(s32 *)(obj + 0x48));
    width = 10.0f * (*(f32 *)(obj + 0x24) * __fabsf(*(f32 *)(base + 0xdc) - *(f32 *)(base + 0xd0)));
    base = animPoseGetAnimBaseDataPtr(*(s32 *)(obj + 0x48));
    height = 10.0f * (*(f32 *)(obj + 0x24) * __fabsf(*(f32 *)(base + 0xe0)));
    halfW = 0.5f * width;
    dir[0] = vx / dist;
    dir[1] = 0.0f;
    dir[2] = vz / dist;
    stepY = height / 2.0f;

    for (i = 0; i < 3; i++) {
        hitLen = 1.0f + (dist + halfW);
        hit = hitCheckFilter((void *)func_8002cf0c, &hx, &hy, &hz, &hitLen, &nx, &ny, &nz,
                             *(f32 *)(obj + 0x18), *(f32 *)(obj + 0x1c) + stepY * (f32)i, *(f32 *)(obj + 0x20),
                             dir[0], 0.0f, dir[2]);
        if (hit != NULL && hitLen <= halfW) {
            break;
        }
    }
    if (i < 3) {
        *(void **)(obj + 0x220) = hit;
        *(f32 *)(obj + 0x18) = hx - dir[0] * halfW;
        *(f32 *)(obj + 0x20) = hz - dir[2] * halfW;
        *(f32 *)(obj + 0x3c) = 0.0f;
        *(f32 *)(obj + 0x44) = 0.0f;
    } else {
        *(f32 *)(obj + 0x18) += vx;
        *(f32 *)(obj + 0x20) += vz;
    }
}


extern s32 lbl_80405bc0[6];
extern s32 memcmp_as4(const void *a, const void *b, u32 n);
extern void func_8002e278(void);

void func_8002dfc4(void);

void func_8002dfc4(void) {
    u8 *p;
    u8 *q;
    s32 i;
    s32 j;
    s32 k;

    p = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
    for (i = 0; i < *(s32 *)(u8 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1) && (*(u32 *)p & 0x8000)) {
            *(u16 *)(p + 0x25a) |= 0x3f;
            *(u16 *)(p + 0x2a4) = (u16)i;
        }
    }

    p = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
    for (i = 0; i < *(s32 *)(u8 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1) && (*(u32 *)p & 0x8000) && !(*(u32 *)p & 0x100)) {
            q = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
            for (j = 0; j < *(s32 *)(u8 *)lbl_805adf10; j++, q += 0x2a8) {
                if (p != q && (*(u32 *)q & 1) && (*(u32 *)q & 0x8000) && !(*(u32 *)q & 0x100)) {
                    for (k = 0; k < 6; k++) {
                        if (memcmp_as4(p + 0x25c + k * 0xc, q + 0x25c + lbl_80405bc0[k] * 0xc, 0xc) == 0) {
                            *(u16 *)(p + 0x25a) &= (u16)~(1 << k);
                            *(u16 *)(q + 0x25a) &= (u16)~(1 << lbl_80405bc0[k]);
                            *(u16 *)(q + 0x2a4) = *(u16 *)(p + 0x2a4);
                        }
                    }
                }
            }
        }
    }

    p = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
    for (i = 0; i < *(s32 *)(u8 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1) && (*(u32 *)p & 0x8000)) {
            if (!(*(u16 *)(p + 0x25a) & 2)) {
                *(u32 *)p |= 2;
            } else {
                *(u32 *)p &= ~2U;
            }
            if (!(*(u16 *)(p + 0x25a) & 0x3f)) {
                **(u16 **)(p + 0x5c) |= 1;
                **(u16 **)(p + 0xe4) |= 1;
            } else {
                **(u16 **)(p + 0x5c) &= (u16)~1;
                **(u16 **)(p + 0xe4) &= (u16)~1;
            }
        }
    }

    p = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
    for (i = 0; i < *(s32 *)(u8 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1) && (*(u32 *)p & 0x8000)) {
            q = *(u8 **)((u8 *)(u8 *)lbl_805adf10 + 4);
            for (j = 0; j < i; j++, q += 0x2a8) {
                if ((*(u32 *)q & 1) && (*(u32 *)q & 0x8000) && *(u16 *)(p + 0x258) == *(u16 *)(q + 0x258)) {
                    break;
                }
            }
            if (j >= i) {
                *(u16 *)(p + 0x25a) |= 0x1000;
            } else {
                *(u16 *)(p + 0x25a) &= (u16)~0x1000;
            }
        }
    }

    func_8002e278();
}


typedef struct { f32 x, y, z; } MobjVec;
extern MobjVec lbl_80323c70[];
void func_8002de94(u8 *mobj);

void func_8002de94(u8 *mobj) {
    s32 i, n;
    u8 *p;
    *(u32 *)mobj |= 0x8000U;
    for (i = 0; i < 6; i++) {
        *(u16 *)(mobj + 0x25a) |= 1 << i;
        PSVECAdd((const MobjVec *)(mobj + 0x18), &lbl_80323c70[i], (MobjVec *)(mobj + 0x25c + i * 0xc));
    }
    n = *(s32 *)(u8 *)lbl_805adf10;
    p = *(u8 **)((u8 *)lbl_805adf10 + 4);
    for (i = 0; i < n; i++, p += 0x2a8) {
        if ((*(u32 *)mobj & 1U) && (*(u32 *)mobj & 0x8000U) && p != mobj &&
            *(f32 *)(p + 0x18) == *(f32 *)(mobj + 0x18) &&
            *(f32 *)(p + 0x1c) == *(f32 *)(mobj + 0x1c)) {
            *(u16 *)(mobj + 0x258) = *(u16 *)(p + 0x258);
            break;
        }
    }
    if (i >= *(s32 *)(u8 *)lbl_805adf10) {
        *(u16 *)(mobj + 0x25a) |= 0x1000;
        *(u16 *)((u8 *)lbl_805adf10 + 0xc) += 1;
        *(u16 *)(mobj + 0x258) = *(u16 *)((u8 *)lbl_805adf10 + 0xc);
    }
    func_8002dfc4();
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern const char lbl_80323cd0[];
extern void __assert2(const char *, s32, const char *, const char *, ...);
void mobjSetPosition(const char *name, f32 x, f32 y, f32 z);

void mobjSetPosition(const char *name, f32 x, f32 y, f32 z) {
    u8 *wp = (u8 *)lbl_805adf10;
    u8 *p;
    s32 n;
    n = *(s32 *)wp;
    p = *(u8 **)(wp + 4);
    s32 i;
    for (i = 0; i < n; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && strcmp((const char *)(p + 8), name) == 0) {
            break;
        }
    }
    if (i >= n) {
        __assert2(lbl_80323cd0 + 0x6c, 0x969, lbl_80323cd0 + 0x96, lbl_80323cd0 + 0x10a, name);
    }
    *(f32 *)(p + 0x18) = x;
    *(f32 *)(p + 0x1c) = y + 0.1f;
    *(f32 *)(p + 0x20) = z;
}


/* === Batch: 3 functions (1,860 B) === */
typedef struct { f32 x, y, z; } Vec3;
extern u32 strlen(const char *);
extern char *strcpy(char *, const char *);

extern s32 animPoseEntry(const char *, s32);
extern void animPosePeraOff(s32);
extern void animPoseSetMaterialLightFlagOn(s32, u32);
extern void *mapGetWork(void);
extern void mobjHitEntry(u8 *, s32);
extern void evtSetValue(void *, s32, s32);
extern void swCoinSet(s32);

s32 mobjEntry(const char *name, const char *animName);
void func_8002e278(void);
void func_8002eb60(u8 *mobj);

s32 mobjEntry(const char *name, const char *animName) {
    u8 *wp = (u8 *)lbl_805adf10;
    s32 i;
    s32 n = *(s32 *)wp;
    u8 *p = *(u8 **)(wp + 4);
    for (i = 0; i < n; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && strcmp((const char *)(p + 8), name) == 0) {
            break;
        }
    }
    if (i != n) {
        __assert2(lbl_80323cd0 + 0x6c, 0x62c, lbl_80323cd0 + 0x76, lbl_80323cd0 + 0x7d,
                  name != NULL ? name : lbl_80323cd0 + 0x8d);
    }
    p = *(u8 **)((u8 *)lbl_805adf10 + 4);
    for (i = 0; i < n; i++, p += 0x2a8) {
        if (!(*(u32 *)p & 1U)) {
            break;
        }
    }
    if (i >= n) {
        __assert2(lbl_80323cd0 + 0x6c, 0x632, lbl_80323cd0 + 0x96, lbl_80323cd0 + 0x9c);
    }
    if (strlen(name) >= 0x10U) {
        __assert2(lbl_80323cd0 + 0x6c, 0x633, lbl_80323cd0 + 0xba, lbl_80323cd0 + 0xda);
    }
    memset(p, 0, 0x2a8);
    *(u32 *)p |= 1U;
    strcpy((char *)(p + 8), name);
    {
        Vec3 z1 = {0.0f, 0.0f, 0.0f};
        Vec3 one = {1.0f, 1.0f, 1.0f};
        Vec3 z2 = {0.0f, 0.0f, 0.0f};
        Vec3 z3 = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(p + 0x18) = z1;
        *(Vec3 *)(p + 0x24) = one;
        *(Vec3 *)(p + 0x30) = z2;
        *(Vec3 *)(p + 0x3c) = z3;
    }
    *(s32 *)(p + 0x54) = 5;
    *(u8 *)(p + 0x4c) = 0xff;
    *(u8 *)(p + 0x4d) = 0xff;
    *(u8 *)(p + 0x4e) = 0;
    *(u8 *)(p + 0x4f) = 0;
    *(s32 *)(p + 0x48) = animPoseEntry(animName, 0);
    animPosePeraOff(*(s32 *)(p + 0x48));
    animPoseSetMaterialLightFlagOn(*(s32 *)(p + 0x48), 2);
    if (*(u16 *)((u8 *)mapGetWork() + 4) & 6U) {
        animPoseSetFlagF0On(*(s32 *)(p + 0x48), 0x60000000U);
    }
    if (strcmp(animName, lbl_80323cd0 + 0xe9) == 0) {
        *(u32 *)(p + 4) |= 0x00100000U;
    }
    if (strcmp(animName, lbl_80323cd0 + 0xf9) == 0) {
        *(u32 *)(p + 4) |= 4U;
    }
    mobjHitEntry((u8 *)p, 0);
    *(s32 *)(p + 0x20c) = -1;
    *(s32 *)(p + 0x220) = 0;
    *(s32 *)(p + 0x224) = 0;
    return i;
}

void func_8002e278(void) {
    u8 *p = *(u8 **)((u8 *)lbl_805adf10 + 4);
    s32 i = 0;
    s32 outIdx = 0;
    for (; i < *(s32 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && (*(u32 *)p & 0x00008000U)) {
            Vec3 minV = {10000.0f, 10000.0f, 10000.0f};
            Vec3 maxV = {-10000.0f, -10000.0f, -10000.0f};
            u8 *q = *(u8 **)((u8 *)lbl_805adf10 + 4);
            s32 j;
            s32 n = *(s32 *)lbl_805adf10;
            for (j = 0; j < n; j++, q += 0x2a8) {
                if ((*(u32 *)q & 1U) && (*(u32 *)q & 0x00008000U) && *(u16 *)(q + 0x2a4) == i) {
                    if (minV.x > *(f32 *)(q + 0x18)) minV.x = *(f32 *)(q + 0x18);
                    if (minV.y > *(f32 *)(q + 0x1c)) minV.y = *(f32 *)(q + 0x1c);
                    if (minV.z > *(f32 *)(q + 0x20)) minV.z = *(f32 *)(q + 0x20);
                    if (maxV.x < *(f32 *)(q + 0x18)) maxV.x = *(f32 *)(q + 0x18);
                    if (maxV.y < *(f32 *)(q + 0x1c)) maxV.y = *(f32 *)(q + 0x1c);
                    if (maxV.z < *(f32 *)(q + 0x20)) maxV.z = *(f32 *)(q + 0x20);
                }
            }
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx] = minV;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx + 1] = maxV;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx].x -= 12.5f;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx + 1].x += 12.5f;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx + 1].y += 25.0f;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx].z -= 12.5f;
            ((Vec3 *)*(void **)((u8 *)lbl_805adf10 + 0x10))[outIdx + 1].z += 12.5f;
            outIdx += 2;
        }
    }
}

void func_8002eb60(u8 *mobj) {
    s32 cnt = 0;
    s32 i, j;
    u8 *list[16];
    u8 *p = *(u8 **)((u8 *)lbl_805adf10 + 4);

    if (camCheck3d(5) != 0) {
        return;
    }
    if (!(*(u32 *)(mobj + 4) & 0x20U)) {
        return;
    }
    for (i = 0; i < *(s32 *)lbl_805adf10; i++, p += 0x2a8) {
        if ((*(u32 *)p & 1U) && (*(u32 *)(p + 4) & 0x20U) &&
            *(f32 *)(mobj + 0x18) == *(f32 *)(p + 0x18) &&
            *(f32 *)(mobj + 0x1c) == *(f32 *)(p + 0x1c)) {
            list[cnt++] = p;
        }
    }
    if (cnt <= 0) {
        return;
    }
    if (cnt >= 16) {
        __assert2(lbl_80323cd0 + 0x6c, 0xfcf, lbl_80323cd0 + 0x19f, lbl_80323cd0 + 0x1a6);
    }
    for (i = 0; i < cnt - 1; i++) {
        for (j = i + 1; j < cnt; j++) {
            if (*(f32 *)(list[i] + 0x20) < *(f32 *)(list[j] + 0x20)) {
                u8 *tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }
    *(u32 *)mobj &= ~8U;
    *(u32 *)(list[0] + 0x250) = *(u32 *)(mobj + 0x250);
    *(u32 *)list[0] |= 8U;
    for (i = 1; i < cnt; i++) {
        u8 *cur = list[i];
        if (*(u32 *)mobj & 0x00008000U) {
            if (*(u32 *)(mobj + 0x250) != 0x40000000U) {
                if (*(s32 *)(cur + 0x254) != 0) {
                    evtSetValue(NULL, *(s32 *)(cur + 0x254), 1);
                }
                swCoinSet(*(s32 *)(cur + 0x238));
                mobjDelete((const char *)(cur + 8));
            } else {
                *(u32 *)cur |= 8U;
                *(u32 *)(cur + 4) |= 0x40U;
            }
        } else {
            *(u32 *)cur |= 8U;
            *(u32 *)(cur + 4) |= 0x40U;
        }
    }
}


extern u8 *gp;
extern void *hitCheckFilter(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32);
extern void spsndSFXOn_3D(const char *, const void *);

typedef struct MobjVec3 {
    f32 x, y, z;
} MobjVec3;

static inline s32 mobj_check_ceil(u8 *mobj) {
    f32 dy = *(f32 *)(mobj + 0x40) * (60.0f / (f32)*(s32 *)(gp + 4));
    if (dy <= 0.0f) {
        return 0;
    }
    if (!(*(u32 *)mobj & 0x00040000U)) {
        return 0;
    }
    {
        u8 *base = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));
        f32 h = 10.0f * (*(f32 *)(mobj + 0x24) * __fabsf(*(f32 *)(base + 0xe0)));
        f32 hx, hy, hz, dist, nx, ny, nz;
        dist = 1.0f + __fabsf(dy);
        if (hitCheckFilter((void *)func_8002cf0c, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                           *(f32 *)(mobj + 0x18), 0.1f + (*(f32 *)(mobj + 0x1c) + h), *(f32 *)(mobj + 0x20),
                           0.0f, 1.0f, 0.0f) != 0) {
            *(f32 *)(mobj + 0x1c) = hy - h;
            *(f32 *)(mobj + 0x40) = 0.0f;
            return 1;
        }
        return 0;
    }
}

void func_8002cfcc(u8 *mobj);
void func_8002cfcc(u8 *mobj) {
    f32 scale = 60.0f / (f32)*(s32 *)(gp + 4);
    f32 dy = *(f32 *)(mobj + 0x40) * scale;
    f32 grav = -0.38111111521720886f * scale;
    f32 bounce = 0.75f;
    f32 friction = 0.6000000238418579f;
    *(void **)(mobj + 0x224) = 0;
    if (dy >= 0.0f) {
        if (!mobj_check_ceil(mobj)) {
            *(f32 *)(mobj + 0x1c) += dy;
            *(f32 *)(mobj + 0x40) += grav;
        }
    } else {
        f32 hx, hy, hz, dist, nx, ny, nz;
        void *hit;
        dist = 10.0f + (1.0f + __fabsf(dy));
        hit = hitCheckFilter((void *)func_8002cf0c, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                             *(f32 *)(mobj + 0x18), 10.0f + *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20),
                             0.0f, -1.0f, 0.0f);
        if (hit != 0) {
            *(void **)(mobj + 0x224) = hit;
            *(f32 *)(mobj + 0x1c) = hy;
            *(f32 *)(mobj + 0x58) = bounce * *(f32 *)(mobj + 0x58);
            if (*(u32 *)mobj & 0x00040000U) {
                spsndSFXOn_3D(lbl_80323cd0 + 0x12c, mobj + 0x18);
            }
            *(f32 *)(mobj + 0x40) = *(f32 *)(mobj + 0x58);
            *(f32 *)(mobj + 0x3c) = friction * *(f32 *)(mobj + 0x3c);
            *(f32 *)(mobj + 0x44) = friction * *(f32 *)(mobj + 0x44);
            if (__fabsf(*(f32 *)(mobj + 0x58)) <= 1.6666666269302368f * scale) {
                *(f32 *)(mobj + 0x40) = 0.0f;
                *(f32 *)(mobj + 0x3c) = 0.0f;
                *(f32 *)(mobj + 0x44) = 0.0f;
                *(f32 *)(mobj + 0x58) = 0.0f;
                *(u32 *)mobj &= ~0x00040000U;
            }
        } else {
            *(f32 *)(mobj + 0x1c) += dy;
            *(f32 *)(mobj + 0x40) += grav;
        }
    }
}

void mobjCalcMtx(u8 *mobj);
void mobjCalcMtx(u8 *mobj) {
    f32 finalMtx[3][4];
    f32 rotZ[3][4];
    f32 rotY[3][4];
    f32 rotX[3][4];
    f32 scaleMtx[3][4];
    f32 transMtx[3][4];
    MobjVec3 pos;
    MobjVec3 bbMin;
    MobjVec3 bbMax;
    u8 *base;
    s32 i;
    PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
    base = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));
    bbMin = *(MobjVec3 *)(base + 0xd0);
    bbMax = *(MobjVec3 *)(base + 0xdc);
    if (*(u32 *)mobj & 0x00000600U) {
        bbMin.z = -1.25f;
        bbMax.z = 1.25f;
    }
    if (strcmp((const char *)(base + 4), lbl_80323cd0) == 0) {
        bbMin.z = -0.5f;
        bbMax.z = 0.5f;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 9) == 0) {
        MobjVec3 v1 = { -2.5f, 0.0f, -2.5069029331207275f };
        MobjVec3 v2 = { 2.5f, 5.663225173950195f, 2.5069029331207275f };
        bbMin = v1;
        bbMax = v2;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x18) == 0) {
        MobjVec3 v1 = { -1.25f, 0.0f, -1.253451943397522f };
        MobjVec3 v2 = { 1.25f, 2.8316121101379395f, 1.253451943397522f };
        bbMin = v1;
        bbMax = v2;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x23) == 0) {
        bbMin.z = -0.5f;
        bbMax.z = 0.5f;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x35) == 0 ||
               strcmp((const char *)(base + 4), lbl_80323cd0 + 0x44) == 0) {
        bbMin.z = -2.5f;
        bbMax.z = 2.5f;
    }

    if (*(u32 *)(mobj + 4) & 0x00100000U) {
        bbMin.x = -2.5f;
        bbMin.y = 4.5f;
        bbMin.z = -2.5f;
        bbMax.x = 2.5f;
        bbMax.y = 9.5f;
        bbMax.z = 2.5f;
        *(f32 *)(mobj + 0x1f4) = 10.0f * (*(f32 *)(mobj + 0x24) * __fabsf(bbMax.x - bbMin.x));
        *(f32 *)(mobj + 0x1f8) = 10.0f * (*(f32 *)(mobj + 0x28) * __fabsf(bbMax.y - bbMin.y));
        *(f32 *)(mobj + 0x1fc) = 10.0f * (*(f32 *)(mobj + 0x2c) * __fabsf(bbMax.z - bbMin.z));
    } else {
        *(f32 *)(mobj + 0x1f4) = 10.0f * (*(f32 *)(mobj + 0x24) * __fabsf(bbMax.x - bbMin.x));
        *(f32 *)(mobj + 0x1f8) = 10.0f * (*(f32 *)(mobj + 0x28) * __fabsf(bbMax.y));
        *(f32 *)(mobj + 0x1fc) = 10.0f * (*(f32 *)(mobj + 0x2c) * __fabsf(bbMax.z - bbMin.z));
    }

    PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
    PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
    PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
    PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
    PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
    PSMTXConcat(transMtx, rotZ, transMtx);
    PSMTXConcat(transMtx, rotY, transMtx);
    PSMTXConcat(transMtx, rotX, transMtx);
    PSMTXConcat(transMtx, scaleMtx, finalMtx);
    for (i = 0; i < 3; i++, mobj += 0x88) {
        if (*(void **)(mobj + 0x5c) != 0) {
            hitReCalcMatrix(*(void **)(mobj + 0x5c), finalMtx);
        }
    }
}


extern void PSVECScale(const void *, void *, f32);
extern void *memcpy(void *, const void *, u32);
extern char *strcat(char *, const char *);
extern u8 *hitEntryMOBJ(void *, void *);

u8 mobj_hit_pad0[0x1678] = { 1 };
static u8 s_hit_1678[0x80] = { 1 };
static u8 s_hit_16f8[0x68] = { 1 };
static u8 s_hit_1760[0xb8] = { 1 };
static u8 s_hit_1818[0x68] = { 1 };
static u8 s_hit_1880[0xb8] = { 1 };
static u8 s_hit_1938[0x68] = { 1 };
static u8 s_hit_19a0[0xe0] = { 1 };
static u8 s_hit_1a80[0x68] = { 1 };
static u8 s_hit_1ae8[0xc8] = { 1 };
static u8 s_hit_1bb0[0x80] = { 1 };
static u8 s_hit_1c30[0xb8] = { 1 };
static u8 s_hit_1ce8[0x68] = { 1 };
static u8 s_hit_1d50[0xc8] = { 1 };
static u8 s_hit_1e18[0xc8] = { 1 };
static u8 s_hit_1ee0[0xc8] = { 1 };
static u8 s_hit_1fa8[0x80] = { 1 };
static u8 s_hit_2028[0x68] = { 1 };
static u8 s_hit_2090[0x68] = { 1 };

void mobjHitEntry(u8 *mobj, s32 type) {
    u8 *base;
    MobjVec3 bbMin;
    MobjVec3 bbMax;
    MobjVec3 pos;
    f32 finalMtx[3][4];
    s32 i;

    base = animPoseGetAnimBaseDataPtr(*(s32 *)(mobj + 0x48));
    bbMin = *(MobjVec3 *)(base + 0xd0);
    bbMax = *(MobjVec3 *)(base + 0xdc);

    for (i = 0; i < 3; i++) {
        if (((MobjEntry *)mobj)->hits[i].hit != 0) {
            hitDelete(((MobjEntry *)mobj)->hits[i].name);
        }
    }

    if ((*(u32 *)mobj & 0x00000600U) || type == 5) {
        bbMin.z = -1.25f;
        bbMax.z = 1.25f;
    }

    if (strcmp((const char *)(base + 4), lbl_80323cd0) == 0) {
        bbMin.z = -0.5f;
        bbMax.z = 0.5f;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 9) == 0) {
        MobjVec3Top v1 = s_mobj_hit_v1a;
        MobjVec3Top v2 = s_mobj_hit_v2a;
        bbMin.x = v1.x; bbMin.y = v1.y; bbMin.z = v1.z;
        bbMax.x = v2.x; bbMax.y = v2.y; bbMax.z = v2.z;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x18) == 0) {
        MobjVec3Top v1 = s_mobj_hit_v1b;
        MobjVec3Top v2 = s_mobj_hit_v2b;
        bbMin.x = v1.x; bbMin.y = v1.y; bbMin.z = v1.z;
        bbMax.x = v2.x; bbMax.y = v2.y; bbMax.z = v2.z;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x23) == 0) {
        bbMin.z = -0.5f;
        bbMax.z = 0.5f;
    } else if (strcmp((const char *)(base + 4), lbl_80323cd0 + 0x35) == 0 ||
               strcmp((const char *)(base + 4), lbl_80323cd0 + 0x44) == 0) {
        bbMin.z = -0.5f;
        bbMax.z = 0.5f;
    }

    if (*(u32 *)(mobj + 4) & 0x00100000U) {
        bbMin.x = -2.5f;
        bbMin.y = 4.5f;
        bbMin.z = -2.5f;
        bbMax.x = 2.5f;
        bbMax.y = 9.5f;
        bbMax.z = 2.5f;
        PSVECAdd(&bbMax, &bbMin, mobj + 0x200);
        PSVECScale(mobj + 0x200, mobj + 0x200, 0.5f);
        PSVECScale(mobj + 0x200, mobj + 0x200, 10.0f);
        *(f32 *)(mobj + 0x1f4) = 10.0f * (*(f32 *)(mobj + 0x24) * __fabsf(bbMax.x - bbMin.x));
        *(f32 *)(mobj + 0x1f8) = 10.0f * (*(f32 *)(mobj + 0x28) * __fabsf(bbMax.y - bbMin.y));
        *(f32 *)(mobj + 0x1fc) = 10.0f * (*(f32 *)(mobj + 0x2c) * __fabsf(bbMax.z - bbMin.z));
    } else {
        PSVECAdd(&bbMax, &bbMin, mobj + 0x200);
        PSVECScale(mobj + 0x200, mobj + 0x200, 0.5f);
        PSVECScale(mobj + 0x200, mobj + 0x200, 10.0f);
        *(f32 *)(mobj + 0x204) = 0.0f;
        *(f32 *)(mobj + 0x1f4) = 10.0f * (*(f32 *)(mobj + 0x24) * __fabsf(bbMax.x - bbMin.x));
        *(f32 *)(mobj + 0x1f8) = 10.0f * (*(f32 *)(mobj + 0x28) * __fabsf(bbMax.y));
        *(f32 *)(mobj + 0x1fc) = 10.0f * (*(f32 *)(mobj + 0x2c) * __fabsf(bbMax.z - bbMin.z));
    }

    switch (type) {
    case 0: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);
        if (*(u32 *)(mobj + 4) & 4) {
            *(u8 *)(*(u8 **)(s_hit_1678 + 0x58) + 1) = 3;
            *(u8 *)(*(u8 **)(s_hit_16f8 + 0x58) + 1) = 3;
        }
        memcpy(mobj + 0x78, s_hit_1678, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_16f8, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;

        if (*(u32 *)(mobj + 4) & 4) {
            *(u8 *)(*(u8 **)(s_hit_1678 + 0x58) + 1) = 1;
            *(u8 *)(*(u8 **)(s_hit_16f8 + 0x58) + 1) = 1;
        }
        break;
    }
    case 1: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_1818, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_1880, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;
        break;
    }
    case 2: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_1938, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_19a0, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;
        break;
    }
    case 3: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_1a80, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_1ae8, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;

        if (strcmp((const char *)(base + 4), lbl_80323cd0) == 0) {
            memcpy(mobj + 0x188, s_hit_1c30, 0x68);
        } else {
            memcpy(mobj + 0x188, s_hit_1bb0, 0x68);
        }
        strcpy((char *)(mobj + 0x170), lbl_80323cd0 + 0x65);
        strcat((char *)(mobj + 0x170), (const char *)(mobj + 8));
        *(char **)(mobj + 0x188) = (char *)(mobj + 0x170);
        *(u8 **)(mobj + 0x16c) = hitEntryMOBJ(mobj + 0x188, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x16c) + 0x100) = mobj;
        break;
    }
    case 4: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_1ce8, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_1d50, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;
        break;
    }
    case 6: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_1e18, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_1ee0, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;

        memcpy(mobj + 0x188, s_hit_1fa8, 0x68);
        strcpy((char *)(mobj + 0x170), lbl_80323cd0 + 0x65);
        strcat((char *)(mobj + 0x170), (const char *)(mobj + 8));
        *(char **)(mobj + 0x188) = (char *)(mobj + 0x170);
        *(u8 **)(mobj + 0x16c) = hitEntryMOBJ(mobj + 0x188, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x16c) + 0x100) = mobj;
        break;
    }
    case 5: {
        memcpy(mobj + 0x100, s_hit_1760, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;
        *(u32 *)mobj |= 0x800;
        break;
    }
    case 7: {
        f32 rotZ[3][4];
        f32 rotY[3][4];
        f32 rotX[3][4];
        f32 scaleMtx[3][4];
        f32 transMtx[3][4];
        PSVECAdd(mobj + 0x18, mobj + 0x200, &pos);
        PSMTXTrans(transMtx, pos.x, pos.y, pos.z);
        PSMTXScale(scaleMtx, *(f32 *)(mobj + 0x1f4), *(f32 *)(mobj + 0x1f8), *(f32 *)(mobj + 0x1fc));
        PSMTXRotRad(rotX, 'x', 0.01745329238474369f * *(f32 *)(mobj + 0x30));
        PSMTXRotRad(rotY, 'y', 0.01745329238474369f * *(f32 *)(mobj + 0x34));
        PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(mobj + 0x38));
        PSMTXConcat(transMtx, rotZ, transMtx);
        PSMTXConcat(transMtx, rotY, transMtx);
        PSMTXConcat(transMtx, rotX, transMtx);
        PSMTXConcat(transMtx, scaleMtx, finalMtx);

        memcpy(mobj + 0x78, s_hit_16f8, 0x68);
        strcpy((char *)(mobj + 0x60), lbl_80323cd0 + 0x5e);
        strcat((char *)(mobj + 0x60), (const char *)(mobj + 8));
        *(char **)(mobj + 0x78) = (char *)(mobj + 0x60);
        *(u8 **)(mobj + 0x5c) = hitEntryMOBJ(mobj + 0x78, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x5c) + 0x100) = mobj;

        memcpy(mobj + 0x100, s_hit_2090, 0x68);
        strcpy((char *)(mobj + 0xe8), lbl_80323cd0 + 0x57);
        strcat((char *)(mobj + 0xe8), (const char *)(mobj + 8));
        *(char **)(mobj + 0x100) = (char *)(mobj + 0xe8);
        *(u8 **)(mobj + 0xe4) = hitEntryMOBJ(mobj + 0x100, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0xe4) + 0x100) = mobj;

        memcpy(mobj + 0x188, s_hit_2028, 0x68);
        strcpy((char *)(mobj + 0x170), lbl_80323cd0 + 0x65);
        strcat((char *)(mobj + 0x170), (const char *)(mobj + 8));
        *(char **)(mobj + 0x188) = (char *)(mobj + 0x170);
        *(u8 **)(mobj + 0x16c) = hitEntryMOBJ(mobj + 0x188, finalMtx);
        *(u8 **)(*(u8 **)(mobj + 0x16c) + 0x100) = mobj;
        break;
    }
    }
}

extern u8 * marioGetPtr(void);
extern s32 spmarioGetSystemLevel(void);
extern s32 marioGetPaneForPos(void *);
extern s32 marioGetGravity(void);
extern s32 func_801707a8(void);
extern s32 func_801bd7dc(s32, void *);
extern u8 * npcGetWorkPtr(void);
extern void animPoseMain(s32);
extern f32 func_80058388(s32);
extern s32 func_802498b0(void);
extern void PSMTXMultVec(void *, void *, void *);
extern void PSMTX44MultVec(void *, void *, void *);
extern void func_8007ecc4(f32, f32, u8 *, u8 *, u8 *);
extern void mapGetBlend(MobjColor *);
extern void mapGetBlend2(MobjColor *);
extern u32 animPoseGetFlagF0(s32);
extern void * shadowEntry(f32, f32, f32, f32);
extern void shadowSetType(void *, s32);
extern void func_8003765c(void *, f32);
extern void func_800375fc(void *, f32, f32, f32);
extern void shadowSetVolumeDecay(void *, f32, f32);
extern void shadowSetSize(void *, s32);
extern void func_800375e4(void *, u8);
extern f32 dispCalcZ(void *);
extern void dispEntry(s32, s32, f32, void *, void *);

typedef struct MarioMobjArr {
    u8 pad0[0x3ec];
    void * arr3ec[0x18];
    s32 cnt44c;
    u8 pad450[0x244];
    void * arr694[0x32];
    s32 cnt75c;
    u8 pad760[0x39c];
    void * arrAfc[0x20];
    s32 cntB7c;
    u8 padB80[0xc4];
    void * arrC44[0x1e];
    s32 cntCbc;
} MarioMobjArr;

void mobjMain(void);
void mobjMain(void) {
    u8 * mp = marioGetPtr();
    u8 * hitObj = *(u8 **)(mp + 0x1d4);
    u8 * wp = (u8 *)lbl_805adf10;
    u8 * newHit = NULL;
    s32 num = *(s32 *)wp;
    u8 * mop = *(u8 **)(wp + 4);
    s32 i;
    f32 zmin;
    u8 * mp2;
    u8 * cam;
    s32 num2;
    u8 * mop2;

    if (hitObj != NULL) {
        if (*(u8 **)(wp + 8) == NULL || ((*(u16 *)*(u8 **)(wp + 8) & 0x80U) == 0 && strcmp(hitGetName(*(u8 **)((u8 *)lbl_805adf10 + 8)), hitGetName(hitObj)) != 0)) {
            newHit = *(u8 **)(mp + 0x1d4);
            *(u8 **)((u8 *)lbl_805adf10 + 8) = newHit;
        } else {
            u8 * wp2 = (u8 *)lbl_805adf10;
            u8 * p2 = *(u8 **)(wp2 + 8);
            if (p2 != NULL && (*(u16 *)p2 & 0x80U)) {
                *(u8 **)(wp2 + 8) = NULL;
            }
        }
    } else {
        *(u8 **)(wp + 8) = NULL;
    }

    for (i = 0; i < num; i++, mop += 0x2a8) {
        u32 flg = *(u32 *)mop;
        if (!(flg & 1U)) {
            continue;
        }
        if (*(u32 *)(mop + 4) & 0x200U) {
            continue;
        }
        if (!(flg & 0x10000U)) {
            if (spmarioGetSystemLevel() != 0) {
                continue;
            }
        }
        if (*(u32 *)mop & 4U) {
            mobjCalcMtx(mop);
            *(u32 *)mop &= ~4U;
        }
        if (*(u32 *)mop & 0x20U) {
            func_8002cfcc(mop);
            mobjCalcMtx(mop);
        } else if (*(u32 *)mop & 0x20000U) {
            *(u32 *)(mop + 0x224) = 0;
        }
        if (*(u32 *)(mop + 4) & 0x4000U) {
            if (marioGetPaneForPos(mop + 0x18) != *(s32 *)(mp + 0x1550)) {
                if (*(u8 **)(mop + 0x5c) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0x5c) |= 1U;
                }
                if (*(u8 **)(mop + 0xe4) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0xe4) |= 1U;
                }
                if (*(u8 **)(mop + 0x16c) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0x16c) |= 1U;
                }
            } else {
                if (*(u8 **)(mop + 0x5c) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0x5c) &= ~1U;
                }
                if (*(u8 **)(mop + 0xe4) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0xe4) &= ~1U;
                }
                if (*(u8 **)(mop + 0x16c) != NULL) {
                    *(u16 *)*(u8 **)(mop + 0x16c) &= ~1U;
                }
            }
        }
        if (!(*(u32 *)(mop + 4) & 0x2000U) && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1 && marioGetPaneForPos(mop + 0x18) != *(s32 *)(mp + 0x1550)) {
            continue;
        }
        func_8002d2c0(mop);
        if (!(*(u32 *)mop & 8U)) {
            s32 j;
            s32 hitFlag = 0;
            MarioMobjArr * mpa = (MarioMobjArr *)mp;
            for (j = 0; j < 3; ) {
                u8 * h = (u8 *)((MobjEntry *)mop)->hits[j++].hit;
                if (h == NULL) {
                    continue;
                }
                if (camCheck3d(5) != 0) {
                    if (*(u32 *)(h + 4) & 0x40000000U) {
                        continue;
                    }
                } else {
                    if (*(u32 *)(h + 4) & 0x20000000U) {
                        continue;
                    }
                }
                if (*(u32 *)mop & 0x400000U) {
                    if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
                        s32 mask;
                        if (!(*(u32 *)(marioGetPtr() + 0x10) & 0x10U)) {
                            switch (marioGetGravity()) {
                                case 0: mask = 2; break;
                                case 1: mask = 1; break;
                                case 2: mask = 4; break;
                                case 3:
                                default: mask = 8; break;
                            }
                        } else {
                            switch (marioGetGravity()) {
                                case 0: mask = 1; break;
                                case 1: mask = 2; break;
                                case 2: mask = 8; break;
                                case 3:
                                default: mask = 4; break;
                            }
                        }
                        if (*(u16 *)(mp + 0x314) & mask) {
                            if (*(u8 **)(mp + 0x1bc) == h) {
                                *(u32 *)(mop + 0x250) = 0x400000U;
                                hitFlag = 1;
                            }
                            if (*(u8 **)(mp + 0x1f8) == h) {
                                *(u32 *)(mop + 0x250) = 0x400000U;
                                hitFlag = 1;
                            }
                            if (strcmp((const char *)(animPoseGetAnimBaseDataPtr(*(s32 *)(mop + 0x48)) + 4), lbl_80323cd0) == 0 && *(u8 **)(mp + 0x1f4) == h) {
                                *(u32 *)(mop + 0x250) = 0x400000U;
                                hitFlag = 1;
                            }
                        }
                    } else {
                        if (*(u8 **)(mp + 0x1cc) == h) {
                            *(u32 *)(mop + 0x250) = 0x400000U;
                            hitFlag = 1;
                        }
                    }
                    if (hitFlag != 0) {
                        if (*(s32 *)(mp + 0x3a4) != 0 || *(u16 *)(mp + 0x2c) == 3 || *(u16 *)(mp + 0x2c) == 0xa) {
                            hitFlag = 0;
                        } else {
                            break;
                        }
                    }
                }
                if (*(u32 *)mop & 0x100000U) {
                    s32 k;
                    for (k = 0; k < mpa->cntB7c; k++) {
                        if (mpa->arrAfc[k] == h) {
                            *(u32 *)(mop + 0x250) = 0x100000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                    if (*(u8 **)(mp + 0x1e8) == h) {
                        *(u32 *)(mop + 0x250) = 0x100000U;
                        hitFlag = 1;
                        break;
                    }
                }
                if ((*(u32 *)mop & 0x1000000U) && newHit == h && ((*(u32 *)(mp + 4) & 0x100U) || ((*(u32 *)(mp + 4) & 0x400000U) && (*(u32 *)(mop + 4) & 0x400U)))) {
                    *(u32 *)(mop + 0x250) = 0x1000000U;
                    hitFlag = 1;
                    break;
                }
                if (*(u32 *)mop & 0x800000U) {
                    s32 k;
                    for (k = 0; k < mpa->cnt44c; k++) {
                        if (mpa->arr3ec[k] == h) {
                            *(u32 *)(mop + 0x250) = 0x800000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                }
                if (*(u32 *)mop & 0x2000000U) {
                    s32 k;
                    for (k = 0; k < mpa->cnt44c; k++) {
                        if (mpa->arr3ec[k] == h && func_801707a8() != 0) {
                            *(u32 *)(mop + 0x250) = 0x2000000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                }
                if ((*(u32 *)mop & 0x4000000U) && (*(u32 *)mp & 0x40000000U)) {
                    s32 k;
                    for (k = 0; k < mpa->cnt75c; k++) {
                        if (mpa->arr694[k] == h) {
                            *(u32 *)(mop + 0x250) = 0x4000000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                    for (k = 0; k < mpa->cnt44c; k++) {
                        if (mpa->arr3ec[k] == h) {
                            *(u32 *)(mop + 0x250) = 0x4000000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                }
                if (*(u32 *)mop & 0x200000U) {
                    s32 k;
                    for (k = 0; k < mpa->cntCbc; k++) {
                        if (mpa->arrC44[k] == h) {
                            *(u32 *)(mop + 0x250) = 0x200000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                }
                if ((*(u32 *)mop & 0x8000000U) && *(s16 *)(h + 0xe0) > 0) {
                    *(s16 *)(h + 0xe0) = 0;
                    *(u32 *)(mop + 0x250) = 0x8000000U;
                    *(u32 *)(mop + 4) |= 0x1000U;
                    hitFlag = 1;
                    break;
                }
                if ((*(u32 *)mop & 0x8000000U) && *(u8 **)(mp + 0x200) == h) {
                    *(u32 *)(mop + 0x250) = 0x8000000U;
                    hitFlag = 1;
                    break;
                }
                if ((*(u32 *)mop & 0x20000000U) && func_801bd7dc(0, h) != 0) {
                    *(u32 *)(mop + 0x250) = 0x20000000U;
                    hitFlag = 1;
                    break;
                }
                if ((*(u32 *)mop & 0x40000000U) && *(u8 **)(mp + 0x1fc) == h) {
                    *(u32 *)(mop + 0x250) = 0x40000000U;
                    hitFlag = 1;
                    break;
                }
                if (*(u32 *)mop & 0x80000000U) {
                    u8 * nw = npcGetWorkPtr();
                    s32 nnum = *(s32 *)(nw + 4);
                    u8 * ne = *(u8 **)(nw + 8);
                    s32 k;
                    for (k = 0; k < nnum; k++, ne += 0x748) {
                        if ((*(u32 *)(ne + 8) & 1U) && *(s32 *)(ne + 0x2f8) == 5 && *(u8 **)(ne + 0x408) == h) {
                            *(u32 *)(mop + 0x250) = 0x80000000U;
                            hitFlag = 1;
                            break;
                        }
                    }
                    if (hitFlag != 0) {
                        break;
                    }
                }
                if (*(u32 *)mop & 0x80000000U) {
                    u8 * e2 = (u8 *)func_8002e980();
                    if (e2 != NULL && (*(u8 **)(e2 + 0x220) == h || *(u8 **)(e2 + 0x224) == h)) {
                        *(u32 *)(mop + 0x250) = 0x80000000U;
                        hitFlag = 1;
                        break;
                    }
                }
            }
            if (*(u16 *)(mp + 0x2c) == 0x19) {
                hitFlag = 0;
            }
            if ((*(u32 *)mop & 0x200U) && camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
                hitFlag = 0;
            }
            if ((*(u32 *)mop & 0x400U) && camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
                hitFlag = 0;
            }
            {
                u16 mot = *(u16 *)(mp + 0x2c);
                if (mot == 0x47 || mot == 0x48 || mot == 0x49) {
                    hitFlag = 0;
                }
                if (mot == 0x18 || mot == 0x1e) {
                    hitFlag = 0;
                }
                if (mot == 0x1f || mot == 0x20 || mot == 0x21 || mot == 0x22) {
                    hitFlag = 0;
                }
            }
            if (!lbl_805adf10->active) {
                hitFlag = 0;
            }
            if (*(u32 *)mop & 0x20000U) {
                hitFlag = 0;
            }
            if (hitFlag != 0) {
                *(u32 *)mop |= 8U;
                func_8002eb60(mop);
            }
        }
        if (*(u32 *)mop & 0x80U) {
            *(u32 *)mop &= ~8U;
        }
        if (*(void (**)(void *))(mop + 0x240) != NULL) {
            (*(void (**)(void *))(mop + 0x240))(mop);
        }
        if ((*(u32 *)mop & 1U) && !(*(u32 *)mop & 0x8000U)) {
            animPoseMain(*(s32 *)(mop + 0x48));
        }
    }

    num2 = lbl_805adf10->num;
    mop2 = (u8 *)lbl_805adf10->entries;
    zmin = func_80058388(5);
    mp2 = marioGetPtr();
    cam = (u8 *)camGetPtr(*(s32 *)(mp2 + 0x120));

    for (i = 0; i < num2; i++, mop2 += 0x2a8) {
        u8 col[4];
        void * fnOpa;
        void * fnXlu;
        void * fnOffOpa;
        void * fnOffXlu;

        if (!(*(u32 *)mop2 & 1U)) {
            continue;
        }
        if (*(u32 *)(mop2 + 4) & 0x200U) {
            continue;
        }
        if (!(*(u32 *)(mop2 + 4) & 0x2000U) && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1 && marioGetPaneForPos(mop2 + 0x18) != *(s32 *)(mp2 + 0x1550)) {
            continue;
        }
        if (*(u32 *)mop2 & 0x8000U) {
            u16 sf = *(u16 *)(mop2 + 0x25a);
            if (!(sf & 0x3fU)) {
                continue;
            }
            if (*(s32 *)(cam + 0x158) == 1 && !(sf & 0x1000U)) {
                continue;
            }
            *(u16 *)*(u8 **)(mop2 + 0x5c) &= ~1U;
            *(u16 *)*(u8 **)(mop2 + 0xe4) &= ~1U;
        }
        {
            u32 c = animPoseGetMaterialEvtColor(*(s32 *)(mop2 + 0x48));
            col[0] = (u8)(c >> 24);
            col[1] = (u8)(c >> 16);
            col[2] = (u8)(c >> 8);
            col[3] = (u8)c;
        }
        if ((*(u32 *)mop2 & 0x4000U) && *(s32 *)(mop2 + 0x20c) == -1) {
            continue;
        }
        if ((*(u32 *)mop2 & 0x100U) && func_802498b0() == 0) {
            continue;
        }
        if (!(*(u32 *)mop2 & 0x40U)) {
            MobjVec3Top sp;
            PSMTXMultVec((u8 *)camGetPtr(5) + 0x54, mop2 + 0x18, &sp);
            PSMTX44MultVec((u8 *)camGetPtr(5) + 0x94, &sp, &sp);
            if (camCheck3d(5) != 0) {
                if (__fabsf(sp.x) > 2.0f || __fabsf(sp.y) > 3.0f) {
                    continue;
                }
            } else {
                if (__fabsf(sp.x) > 1.5f || __fabsf(sp.y) > 1.5f) {
                    continue;
                }
            }
            if (sp.z > 0.0f || sp.z < zmin) {
                continue;
            }
        }
        func_8007ecc4(*(f32 *)(mop2 + 0x18), *(f32 *)(mp2 + 0x5c), mop2 + 0x4d, mop2 + 0x4e, mop2 + 0x4f);
        if (*(f32 *)(mop2 + 0x18) > *(f32 *)(mp2 + 0x5c)) {
            if (*(u32 *)(mop2 + 4) & 0x10000U) {
                mop2[0x4d] = 0xff;
                mop2[0x4e] = 0;
                mop2[0x4f] = 0;
            }
        } else {
            mop2[0x4d] = 0xff;
            mop2[0x4e] = 0;
            mop2[0x4f] = 0;
        }
        col[3] = mop2[0x4d];
        if (!(*(u32 *)mop2 & 0x84102U)) {
            u8 * mw = (u8 *)mapGetWork();
            MobjColor b1, b2;
            mapGetBlend(&b1);
            mapGetBlend2(&b2);
            if (!((*(u16 *)(mw + 4) & 2U) && !(animPoseGetFlagF0(*(s32 *)(mop2 + 0x48)) & 0x20000000U) && b1.a != 0xff) &&
                !((*(u16 *)(mw + 4) & 4U) && !(animPoseGetFlagF0(*(s32 *)(mop2 + 0x48)) & 0x40000000U) && b2.a != 0xff) &&
                camCheck3d(5) != 0) {
                void * sh = shadowEntry(*(f32 *)(mop2 + 0x18), *(f32 *)(mop2 + 0x1c), *(f32 *)(mop2 + 0x20),
                                        (10.0f * *(f32 *)(mop2 + 0x24) * *(f32 *)(mop2 + 0x1f4)) / 25.0f);
                if (*(u32 *)mop2 & 0x1000000U) {
                    shadowSetType(sh, 1);
                    func_8003765c(sh, (10.0f * *(f32 *)(mop2 + 0x24) * *(f32 *)(mop2 + 0x1f4)) / 20.0f);
                }
                func_800375fc(sh, *(f32 *)(mop2 + 0x18) + *(f32 *)(mop2 + 0x200), *(f32 *)(mop2 + 0x1c), *(f32 *)(mop2 + 0x20) + *(f32 *)(mop2 + 0x208));
                if (*(f32 *)(mop2 + 0x34) == 90.0f || *(f32 *)(mop2 + 0x34) == 270.0f) {
                    shadowSetVolumeDecay(sh, (10.0f * *(f32 *)(mop2 + 0x2c) * *(f32 *)(mop2 + 0x1fc)) / 20.0f,
                                             (10.0f * *(f32 *)(mop2 + 0x24) * *(f32 *)(mop2 + 0x1f4)) / 20.0f);
                } else {
                    shadowSetVolumeDecay(sh, (10.0f * *(f32 *)(mop2 + 0x24) * *(f32 *)(mop2 + 0x1f4)) / 20.0f,
                                             (10.0f * *(f32 *)(mop2 + 0x2c) * *(f32 *)(mop2 + 0x1fc)) / 20.0f);
                }
                shadowSetSize(sh, 5);
                func_800375e4(sh, col[3]);
            }
        }
        if (*(u32 *)mop2 & 0x8000U) {
            u8 * sub = (u8 *)lbl_805adf10->subEntries + i * 0x18;
            if (*(f32 *)sub < *(f32 *)(sub + 0xc)) {
                if (mop2[0x4d] == 0 && mop2[0x4f] == 0xff) {
                    dispEntry(5, 7, dispCalcZ(mop2 + 0x18), (void *)func_8002e4c8, (void *)((u32)(i << 8) | mop2[0x4f]));
                } else if (mop2[0x4f] != 0) {
                    dispEntry(5, 10, dispCalcZ(mop2 + 0x18), (void *)func_8002e4c8, (void *)((u32)(i << 8) | mop2[0x4f]));
                }
                if (*(s32 *)(mop2 + 0x20c) != -1 && !(*(u32 *)(mop2 + 4) & 0x800U)) {
                    if (mop2[0x4d] == 0 && mop2[0x4f] == 0xff) {
                        dispEntry(1, 7, dispCalcZ(mop2 + 0x18), (void *)func_8002e4c8, (void *)((u32)(i << 8) | mop2[0x4f]));
                    } else if (mop2[0x4f] != 0) {
                        dispEntry(1, 10, dispCalcZ(mop2 + 0x18), (void *)func_8002e4c8, (void *)((u32)(i << 8) | mop2[0x4f]));
                    }
                }
            }
            fnOpa = (void *)func_8002a0bc;
            fnXlu = (void *)func_8002a03c;
            fnOffOpa = (void *)func_8002a31c;
            fnOffXlu = (void *)func_8002a258;
        } else {
            fnOpa = (void *)func_80029e50;
            fnXlu = (void *)func_80029c34;
            fnOffOpa = (void *)func_8002a1d4;
            fnOffXlu = (void *)func_8002a150;
        }
        if (!(*(u32 *)mop2 & 0x4000U)) {
            if (col[3] != 0xff || mop2[0x4c] != 0xff) {
                dispEntry(*(s32 *)(mop2 + 0x54), 10, dispCalcZ(mop2 + 0x18), fnXlu, mop2);
            } else {
                dispEntry(*(s32 *)(mop2 + 0x54), 4, dispCalcZ(mop2 + 0x18), fnOpa, mop2);
                dispEntry(*(s32 *)(mop2 + 0x54), 7, dispCalcZ(mop2 + 0x18), fnOpa, mop2);
                dispEntry(*(s32 *)(mop2 + 0x54), 10, dispCalcZ(mop2 + 0x18), fnOpa, mop2);
            }
        }
        if (*(s32 *)(mop2 + 0x20c) != -1 && !(*(u32 *)(mop2 + 4) & 0x800U)) {
            if (col[3] != 0xff) {
                dispEntry(1, 10, dispCalcZ(mop2 + 0x18), fnOffXlu, mop2);
            } else {
                dispEntry(1, 4, dispCalcZ(mop2 + 0x18), fnOffOpa, mop2);
                dispEntry(1, 7, dispCalcZ(mop2 + 0x18), fnOffOpa, mop2);
                dispEntry(1, 10, dispCalcZ(mop2 + 0x18), fnOffOpa, mop2);
            }
        }
    }
}
}
