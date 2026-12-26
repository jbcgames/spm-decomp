#include <common.h>
#define PSVECNormalize _orig_PSVECNormalize
#define PSVECSubtract _orig_PSVECSubtract
#define PSVecMag _orig_PSVecMag
#define PSMTX44MultVec _orig_PSMTX44MultVec
#include <wii/mtx.h>

extern const char lbl_803334a8[];
#undef PSVECNormalize
#undef PSVECSubtract
#undef PSVecMag
#undef PSMTX44MultVec

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FairyColor {
    u8 r, g, b, a;
} FairyColor;

typedef struct FairyEntry {
    u16 flags;
    u16 flags2;
    s32 itemId;
    u8 pad8[0x4];
    s32 animPoseId;
    const char * animName;
    const char * (*animCb)(struct FairyEntry *, const char *);
    FairyColor color;
    s32 paperPoseId;
    u8 pad20[0x8];
    s32 runMode;
    s32 prevRunMode;
    u8 pad30[0x8];
    f32 field_38;
    Vec3 dir;
    Vec3 pos;
    Vec3 pos2;
    Vec3 pos3;
    f32 field_6c;
    u8 pad70[0x10];
    f32 width;
    f32 height;
    u8 pad88[0x44];
    s32 field_cc;
} FairyEntry; // size 0xd0

typedef struct FairyWork {
    u32 flags;
    FairyEntry entries[4];
    s32 maxEntries;
    s32 num;
    s32 numExtra;
    u8 pad350[0x18];
} FairyWork; // size 0x368

extern FairyWork lbl_80510030;
extern f32 lbl_80426560[];

extern void _fairyReInit(void);
extern f32 animPoseGetLoopTimes(s32 id);
extern u8 * marioGetPtr(void);
extern void animPoseSetMaterialEvtColor(s32 id, FairyColor * col);
extern s32 strcmp(const char * a, const char * b);
extern void __assert(const char * file, s32 line, const char * cond);
extern void * memset(void * dst, s32 val, u32 size);
extern void PSVECNormalize(const Vec3 * src, Vec3 * dst);
extern void animPoseRelease(s32 id);
extern void animPaperPoseRelease(s32 id);
extern void func_8011ceb4(FairyEntry * cur, FairyEntry * prev);
extern void fairyUpdate(FairyEntry * cur, FairyEntry * prev);

// Forward prototypes
void fairyReset(void);
void fairyReInit(void);
FairyEntry * fairyGetEntries(void);
s32 fairyGetNum(void);
s32 fairyGetNumExtra(void);
void func_8011f39c(void);
void fairyOff(void);
void fairyOn(void);
s32 func_8011f534(FairyEntry * fp);
FairyEntry * fairyGetExtra(void);
s32 func_8011ea48(FairyEntry * fp);
f32 func_8011f2d4(FairyEntry * fp);
f32 func_8011f320(FairyEntry * fp);
FairyEntry * fairyIdToPtr(s32 id);
void fairySetMaterialEvtAlpha(FairyEntry * fp, u8 alpha);
FairyEntry * fairyItemIdToPtr(s32 itemId);
void fairySetAllPositions(const Vec3 * pos);
f32 func_8011d3bc(void);
void fairyAllEnterRunMode0(void);
void fairyAllEnterRunMode1(void);
void fairySetAnim(FairyEntry * fp, const char * name);
void fairyIdEnterRunMode0(s32 id);
void fairyIdEnterRunMode1(s32 id);
void fairyEnterRunModeAlt(FairyEntry * fp, s32 runMode);
void fairyInit(void);
void func_8011f3b0(FairyEntry * fp, const Vec3 * dir, f32 f1, f32 f2);
void fairyFreeExtra(void);
void func_8011d300(s32 id);
void fairyMain(void);
void fairyEnterRunMode(FairyEntry * fp, s32 runMode);

void fairyReset(void) {
    _fairyReInit();
}

void fairyReInit(void) {
    _fairyReInit();
}

FairyEntry * fairyGetEntries(void) {
    return lbl_80510030.entries;
}

s32 fairyGetNum(void) {
    return lbl_80510030.num;
}

s32 fairyGetNumExtra(void) {
    return lbl_80510030.numExtra;
}

void func_8011f39c(void) {
    lbl_80510030.flags |= 0x80000000U;
}

void fairyOff(void) {
    lbl_80510030.flags |= 1U;
}

void fairyOn(void) {
    lbl_80510030.flags &= ~1U;
}

s32 func_8011f534(FairyEntry * fp) {
    if (fp->field_38 > 0.0f && fp->runMode == 4) {
        return 0;
    }
    return 1;
}

FairyEntry * fairyGetExtra(void) {
    FairyWork * wp = &lbl_80510030;
    if (wp->flags & 1U) {
        return NULL;
    }
    if (wp->numExtra <= 0) {
        return NULL;
    }
    return &wp->entries[wp->num];
}

s32 func_8011ea48(FairyEntry * fp) {
    if (fp->animPoseId == -1) {
        return 1;
    }
    return animPoseGetLoopTimes(fp->animPoseId) >= 1.0f;
}

f32 func_8011f2d4(FairyEntry * fp) {
    u8 * mp = marioGetPtr();
    f32 w = 30.0f * fp->width;
    if (*(u32 *)(mp + 0) & 0x02000000U) {
        w = 0.4f * w;
    }
    return w;
}

f32 func_8011f320(FairyEntry * fp) {
    u8 * mp = marioGetPtr();
    f32 h = 30.0f * fp->height;
    if (*(u32 *)(mp + 0) & 0x02000000U) {
        h = 0.4f * h;
    }
    return h;
}

FairyEntry * fairyIdToPtr(s32 id) {
    FairyWork * wp = &lbl_80510030;
    if (wp->flags & 1U) {
        return NULL;
    }
    if (id < 0 || id >= wp->num + wp->numExtra) {
        return NULL;
    }
    return &wp->entries[id];
}

void fairySetMaterialEvtAlpha(FairyEntry * fp, u8 alpha) {
    if (fp->animPoseId != -1) {
        FairyColor col;
        fp->color.a = alpha;
        col = fp->color;
        animPoseSetMaterialEvtColor(fp->animPoseId, &col);
    }
}

FairyEntry * fairyItemIdToPtr(s32 itemId) {
    FairyEntry * fp = lbl_80510030.entries;
    s32 i;
    if (lbl_80510030.flags & 1U) {
        return NULL;
    }
    for (i = 0; i < lbl_80510030.num; i++, fp++) {
        if (itemId == fp->itemId) {
            return &lbl_80510030.entries[i];
        }
    }
    return NULL;
}

void fairySetAllPositions(const Vec3 * pos) {
    s32 i;
    for (i = 0; i < lbl_80510030.num + lbl_80510030.numExtra; i++) {
        FairyEntry * fp = &lbl_80510030.entries[i];
        fp->pos = *pos;
        fp->pos2 = *pos;
        fp->pos3 = *pos;
    }
}

f32 func_8011d3bc(void) {
    u8 * mp = marioGetPtr();
    f32 val = lbl_80426560[*(s8 *)(mp + 0x38)];
    mp = marioGetPtr();
    if (*(u32 *)(mp + 0) & 0x02000000U) {
        val = 0.4f * val;
    }
    if (*(u16 *)(mp + 0x2c) == 0x27 || (*(u32 *)(mp + 4) & 0x00004000U)) {
        val *= *(f32 *)(mp + 0xc0);
    }
    return val;
}

void fairyAllEnterRunMode0(void) {
    s32 i;
    for (i = 0; i < lbl_80510030.num + lbl_80510030.numExtra; i++) {
        FairyEntry * fp = &lbl_80510030.entries[i];
        if (fp->runMode != 0) {
            if (fp->runMode != 4 && fp->runMode != 3) {
                fp->prevRunMode = fp->runMode;
            }
            if (fp->itemId == 0xdd && fp->runMode == 6) {
                fp->field_cc = 0;
                fp->prevRunMode = 2;
            }
            fp->runMode = 0;
            fp->flags2 |= 1U;
        }
    }
}

void fairyAllEnterRunMode1(void) {
    s32 i;
    for (i = 0; i < lbl_80510030.num + lbl_80510030.numExtra; i++) {
        FairyEntry * fp = &lbl_80510030.entries[i];
        if (fp->runMode != 1) {
            if (fp->runMode != 4 && fp->runMode != 3) {
                fp->prevRunMode = fp->runMode;
            }
            if (fp->itemId == 0xdd && fp->runMode == 6) {
                fp->field_cc = 0;
                fp->prevRunMode = 2;
            }
            fp->runMode = 1;
            fp->flags2 |= 1U;
        }
    }
}

void fairySetAnim(FairyEntry * fp, const char * name) {
    if (fp->flags & 0x10U) {
        return;
    }
    if (fp->animPoseId == -1) {
        return;
    }
    if (fp->animName != NULL && strcmp(fp->animName, name) == 0) {
        return;
    }
    if (fp->animCb != NULL) {
        name = fp->animCb(fp, name);
    }
    fp->animName = name;
    fp->flags2 |= 2U;
}

void fairyIdEnterRunMode0(s32 id) {
    if (id >= 0 && id < lbl_80510030.num + lbl_80510030.numExtra) {
        FairyEntry * fp = &lbl_80510030.entries[id];
        if (fp->runMode != 0) {
            if (fp->runMode != 4 && fp->runMode != 3) {
                fp->prevRunMode = fp->runMode;
            }
            if (fp->itemId == 0xdd && fp->runMode == 6) {
                fp->field_cc = 0;
                fp->prevRunMode = 2;
            }
            fp->runMode = 0;
            fp->flags2 |= 1U;
        }
    }
}

void fairyIdEnterRunMode1(s32 id) {
    if (id >= 0 && id < lbl_80510030.num + lbl_80510030.numExtra) {
        FairyEntry * fp = &lbl_80510030.entries[id];
        if (fp->runMode != 1) {
            if (fp->runMode != 4 && fp->runMode != 3) {
                fp->prevRunMode = fp->runMode;
            }
            if (fp->itemId == 0xdd && fp->runMode == 6) {
                fp->field_cc = 0;
                fp->prevRunMode = 2;
            }
            fp->runMode = 1;
            fp->flags2 |= 1U;
        }
    }
}

void fairyEnterRunModeAlt(FairyEntry * fp, s32 runMode) {
    if (!((0 <= runMode && runMode < 7) ? 1 : 0)) {
        __assert(lbl_803334a8 + 0x1c, 0x628, lbl_803334a8 + 0x24);
    }
    if (fp->runMode != runMode) {
        if (fp->runMode != 4 && fp->runMode != 3) {
            fp->prevRunMode = fp->runMode;
        }
        fp->runMode = runMode;
        fp->flags2 &= (u16)~1U;
    }
}

void fairyInit(void) {
    s32 i;
    memset(&lbl_80510030, 0, sizeof(lbl_80510030));
    lbl_80510030.maxEntries = 4;
    for (i = 0; i < lbl_80510030.maxEntries; i++) {
        FairyColor col = { 255, 255, 255, 255 };
        lbl_80510030.entries[i].animPoseId = -1;
        lbl_80510030.entries[i].color = col;
        lbl_80510030.entries[i].paperPoseId = -1;
    }
}

void func_8011f3b0(FairyEntry * fp, const Vec3 * dir, f32 f1, f32 f2) {
    PSVECNormalize(dir, &fp->dir);
    fp->field_38 = f1;
    fp->field_6c = f2;
    if (fp->runMode != 4) {
        if (fp->runMode != 4 && fp->runMode != 3) {
            fp->prevRunMode = fp->runMode;
        }
        if (fp->itemId == 0xdd && fp->runMode == 6) {
            fp->field_cc = 0;
            fp->prevRunMode = 2;
        }
        fp->runMode = 4;
        fp->flags2 |= 1U;
    }
}

void fairyFreeExtra(void) {
    FairyWork * wp = &lbl_80510030;
    FairyEntry * fp = fairyGetExtra();
    if (fp != NULL) {
        if (fp->animPoseId >= 0) {
            animPoseRelease(fp->animPoseId);
            fp->animPoseId = -1;
        }
        if (fp->paperPoseId >= 0) {
            animPaperPoseRelease(fp->paperPoseId);
            fp->paperPoseId = -1;
        }
        wp->numExtra = 0;
    }
}

void func_8011d300(s32 id) {
    FairyEntry * fp = fairyIdToPtr(id);
    if (fp != NULL) {
        if (id == 0) {
            func_8011ceb4(fp, NULL);
        } else {
            func_8011ceb4(fp, fairyIdToPtr(id - 1));
        }
    }
}

void fairyMain(void) {
    FairyWork * wp = &lbl_80510030;
    FairyEntry * fp = wp->entries;
    if (*(u32 *)marioGetPtr() & 1U) {
        if (!(wp->flags & 1U)) {
            if ((wp->num + wp->numExtra) != 0) {
                s32 i;
                fairyUpdate(fp, NULL);
                for (i = 1; i < wp->num + wp->numExtra; i++) {
                    fairyUpdate(&fp[i], &fp[i - 1]);
                }
            }
        }
    }
}

void fairyEnterRunMode(FairyEntry * fp, s32 runMode) {
    if (!((0 <= runMode && runMode < 7) ? 1 : 0)) {
        __assert(lbl_803334a8 + 0x1c, 0x5f7, lbl_803334a8 + 0x24);
    }
    if (fp->runMode != runMode) {
        if (fp->runMode != 4 && fp->runMode != 3) {
            fp->prevRunMode = fp->runMode;
        }
        if (fp->itemId == 0xdd && fp->runMode == 6) {
            fp->field_cc = 0;
            fp->prevRunMode = 2;
        }
        fp->runMode = runMode;
        fp->flags2 |= 1U;
    }
}


extern void PSVECSubtract(const Vec3 * a, const Vec3 * b, Vec3 * dst);
extern f32 PSVecMag(const Vec3 * v);
extern void PSMTX44MultVec(const void * mtx, const Vec3 * src, Vec3 * dst);
extern void func_8012d8b4(void);
extern u8 * camGetPtr(s32 id);
extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void * param, f32 z);
extern void fairyDisp(s32 camId, void * param);
extern void * func_801333b8(Vec3 * pos, f32 * outY);
extern u32 hitGetAttr(void * hit);
extern s32 func_80127f5c(Vec3 * pos, Vec3 * unk, u32 attr, f32 y, f32 radius);
extern void func_800375e4(s32 id, u8 alpha);

void func_8011f45c(FairyEntry * fp, const Vec3 * target, f32 speed);
void fairyIdEnterRunMode2(s32 id);
void fairyDispMain(FairyEntry * fp);
void fairyAllEnterRunMode2(void);

static inline void fairySetRunMode(FairyEntry * fp, s32 runMode) {
    if (fp->runMode != runMode) {
        if (fp->runMode != 4 && fp->runMode != 3) {
            fp->prevRunMode = fp->runMode;
        }
        if (fp->itemId == 0xdd && fp->runMode == 6) {
            fp->field_cc = 0;
            fp->prevRunMode = 2;
        }
        fp->runMode = runMode;
        fp->flags2 |= 1U;
    }
}

void func_8011f45c(FairyEntry * fp, const Vec3 * target, f32 speed) {
    Vec3 diff;
    f32 dist;
    PSVECSubtract(target, &fp->pos, &diff);
    dist = PSVecMag(&diff);
    PSVECNormalize(&diff, &fp->dir);
    fp->field_38 = speed;
    fp->field_6c = dist / speed;
    fairySetRunMode(fp, 4);
}

void fairyIdEnterRunMode2(s32 id) {
    FairyWork * wp = &lbl_80510030;
    FairyEntry * fp;
    u8 * mp;
    if (wp->flags & 1U) {
        fp = NULL;
    } else if (id < 0 || id >= wp->num + wp->numExtra) {
        fp = NULL;
    } else {
        fp = &wp->entries[id];
    }
    mp = marioGetPtr();
    if (fp == NULL) {
        return;
    }
    if ((u32)fp->runMode <= 1U) {
        if ((*(u32 *)(mp + 4) & 0x00200000U) && (fp->flags & 0x0200U)) {
            if (*(u32 *)(mp + 4) & 0x00400000U) {
                func_8012d8b4();
            } else {
                fp->field_cc = 0;
                fairySetRunMode(fp, 2);
            }
        } else {
            fairySetRunMode(fp, 2);
        }
    }
}

void fairyDispMain(FairyEntry * fp) {
    u8 * mp = marioGetPtr();
    Vec3 screenPos;
    f32 z;
    if (!(fp->flags & 2U) && fp->animPoseId != -1) {
        screenPos = fp->pos;
        PSMTX44MultVec(camGetPtr(5) + 0x94, &screenPos, &screenPos);
        z = 5000.0f * screenPos.z + 5000.0f;
        if (z < 0.0f) {
            z = 0.0f;
        } else if (z > 10000.0f) {
            z = 10000.0f;
        }
        z *= -1.0f;
        if (fp->color.a < 0xff) {
            dispEntry(*(s32 *)(&fp->pad8[0]), 0xa, fairyDisp, fp, z);
        } else {
            dispEntry(*(s32 *)(&fp->pad8[0]), 7, fairyDisp, fp, z);
        }
        *(void **)(&fp->pad20[0]) = func_801333b8(&fp->pos, (f32 *)(&fp->pad20[4]));
        if (!(fp->flags & 0x0400U) && *(void **)(&fp->pad20[0]) != NULL &&
            !(*(u32 *)(mp + 0) & 0x02000000U) && fp->color.a != 0) {
            u8 * mp2 = marioGetPtr();
            f32 radius = 30.0f * fp->height;
            if (*(u32 *)(mp2 + 0) & 0x02000000U) {
                radius = 0.4f * radius;
            }
            func_800375e4(
                func_80127f5c(&fp->pos, (Vec3 *)&fp->width, hitGetAttr(*(void **)(&fp->pad20[0])),
                              *(f32 *)(&fp->pad20[4]), radius),
                fp->color.a);
        }
    }
}

void fairyAllEnterRunMode2(void) {
    FairyEntry * fp = lbl_80510030.entries;
    u8 * mp = marioGetPtr();
    s32 i;
    for (i = 0; i < lbl_80510030.num; i++, fp++) {
        if ((u32)fp->runMode <= 1U) {
            fairySetRunMode(fp, 2);
        }
    }
    for (i = 0; i < lbl_80510030.numExtra; i++, fp++) {
        if ((u32)fp->runMode <= 1U) {
            if ((*(u32 *)(mp + 4) & 0x00200000U) && (fp->flags & 0x0200U)) {
                if (*(u32 *)(mp + 4) & 0x00400000U) {
                    func_8012d8b4();
                } else {
                    fp->field_cc = 0;
                    fairySetRunMode(fp, 2);
                }
            } else {
                fairySetRunMode(fp, 2);
            }
        }
    }
}

extern f32 marioGetScale(void);
extern f32 func_801504e8(f32);
extern s32 marioCheck3d(void);
extern f32 compAngle(f32, f32);
extern f32 reviseAngle(f32);
extern void GXSetZScaleOffset(f32, f32);
extern void animPoseDrawMtx(s32, void *, s32, f32, f32);
extern f32 func_80121f40(void);
extern f32 func_80150378(void);
extern void sincosf(f32, f32 *, f32 *);
extern void marioGravityDotProduct(const Vec3 *, Vec3 *);
extern void marioApplyGravity(const Vec3 *, Vec3 *);
extern s32 guideCanSearch(void);
extern u8 * guideGetWork(void);
extern f32 lbl_80426550[];
extern f32 lbl_80426560[];

void fairyDisp(s32 camId, void * param) {
    u8 * fp = (u8 *)param;
    u8 * mp = (u8 *)marioGetPtr();
    Mtx34 m;
    Mtx34 trans;
    Mtx34 scale;
    Mtx34 rot;
    Vec3 pos;
    Vec3 tmp;
    (void)camId;

    if (*(s32 *)(fp + 0xc) == -1) {
        return;
    }

    m[0][0] = *(f32 *)(mp + 0x1364);
    m[1][0] = *(f32 *)(mp + 0x1368);
    m[2][0] = *(f32 *)(mp + 0x136c);
    m[0][1] = *(f32 *)(mp + 0x1370);
    m[1][1] = *(f32 *)(mp + 0x1374);
    m[2][1] = *(f32 *)(mp + 0x1378);
    m[0][2] = *(f32 *)(mp + 0x137c);
    m[1][2] = *(f32 *)(mp + 0x1380);
    m[2][2] = *(f32 *)(mp + 0x1384);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;

    {
        f32 ms = marioGetScale();
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, ms * *(f32 *)(fp + 0x80), ms * *(f32 *)(fp + 0x84), ms * *(f32 *)(fp + 0x88));
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(m, scale, m);
    }

    {
        f32 ang = func_801504e8(*(f32 *)(fp + 0x78));
        s32 flip = (ang >= 90.0f && ang <= 270.0f) ? 1 : 0;
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, 1.0f, 1.0f, flip ? -1.0f : 1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(scale, m, m);
    }

    if (marioCheck3d() == 1 && (*(s32 *)(mp + 0x1360) == 2 || *(s32 *)(mp + 0x1360) == 3)) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, 1.0f, 1.0f, -1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(scale, m, m);
    }

    if (__fabsf(compAngle(0.0f, func_801504e8(*(f32 *)(fp + 0x90)))) >= 90.0f) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, 1.0f, 1.0f, -1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(scale, m, m);
    }

    if (__fabsf(compAngle(0.0f, reviseAngle(*(f32 *)(fp + 0x8c)))) >= 90.0f) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(scale, 1.0f, 1.0f, -1.0f);
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(scale, m, m);
    }

    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, -*(f32 *)(fp + 0x98), -*(f32 *)(fp + 0x9c), -*(f32 *)(fp + 0xa0));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, m, m);

    if (*(s32 *)(mp + 0x1360) == 1 || *(s32 *)(mp + 0x1360) == 2) {
        ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (const Vec3 *)(mp + 0x137c), 0.017453292f * -*(f32 *)(fp + 0x94));
    } else {
        ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (const Vec3 *)(mp + 0x137c), 0.017453292f * *(f32 *)(fp + 0x94));
    }
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(rot, m, m);

    ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (const Vec3 *)(mp + 0x1364), 0.017453292f * *(f32 *)(fp + 0x8c));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(rot, m, m);

    {
        f32 dy = func_801504e8(*(f32 *)(fp + 0x78) - *(f32 *)(mp + 0x170));
        if (marioCheck3d() == 1) {
            if (*(s32 *)(mp + 0x1360) == 1) {
                ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rot, 'y', 0.017453292f * dy);
            } else if (*(s32 *)(mp + 0x1360) == 2) {
                Vec3 ax = { -1.0f, 0.0f, 0.0f };
                ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, &ax, 0.017453292f * dy);
            } else {
                ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (Vec3 *)(mp + 0x1370), 0.017453292f * dy);
            }
        } else {
            ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (Vec3 *)(mp + 0x1370), 0.017453292f * dy);
        }
        ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(rot, m, m);
    }

    ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rot, (Vec3 *)(mp + 0x1370), 0.017453292f * func_801504e8(*(f32 *)(fp + 0x90)));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(rot, m, m);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, *(f32 *)(fp + 0x98), *(f32 *)(fp + 0x9c), *(f32 *)(fp + 0xa0));
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, m, m);

    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((const Vec3 *)(mp + 0x1364), &tmp, *(f32 *)(fp + 0xa4));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((const Vec3 *)(fp + 0x48), &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &tmp, *(f32 *)(fp + 0xa8));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((const Vec3 *)(mp + 0x137c), &tmp, *(f32 *)(fp + 0xac));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);

    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(trans, pos.x, pos.y, pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(trans, m, m);

    if ((*(u16 *)fp & 4) && !marioCheck3d()) {
        GXSetZScaleOffset(0.1f, 0.0f);
    }
    animPoseDrawMtx(*(s32 *)(fp + 0xc), m, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(fp + 0xc), m, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(fp + 0xc), m, 3, 0.0f, 1.0f);
    if ((*(u16 *)fp & 4) && !marioCheck3d()) {
        GXSetZScaleOffset(1.0f, 0.0f);
    }
}

static f32 fairyScaleX(f32 v) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)mp & 0x02000000U) {
        v = 0.4f * v;
    }
    if (*(u16 *)(mp + 0x2c) != 0x27 && (*(u32 *)(mp + 4) & 0x00004000U)) {
        v *= *(f32 *)(mp + 0xbc);
    }
    return v;
}

static f32 fairyScaleY(f32 v) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)mp & 0x02000000U) {
        v = 0.4f * v;
    }
    if (*(u16 *)(mp + 0x2c) != 0x27 && (*(u32 *)(mp + 4) & 0x00004000U)) {
        v *= *(f32 *)(mp + 0xc0);
    }
    return v;
}

static f32 fairyGetWidth(u8 * fp) {
    if (fp == NULL) {
        return 0.0f;
    }
    {
        u8 * mp = (u8 *)marioGetPtr();
        f32 w = 30.0f * *(f32 *)(fp + 0x80);
        if (*(u32 *)mp & 0x02000000U) {
            w = 0.4f * w;
        }
        return w;
    }
}

void func_8011ceb4(FairyEntry * curArg, FairyEntry * prevArg) {
    u8 * fp = (u8 *)curArg;
    u8 * prev = (u8 *)prevArg;
    u8 * mp = (u8 *)marioGetPtr();
    f32 dx, dy;
    f32 s, c;
    Vec3 dst;

    {
        u8 * mp2 = (u8 *)marioGetPtr();
        if (prev == NULL) {
            dx = 15.0f + (40.0f + lbl_80426550[*(s8 *)(mp2 + 0x38)]);
        } else {
            dx = 40.0f;
            dx += func_80121f40();
        }
    }
    dx = fairyScaleX(dx);

    {
        u8 * mp2 = (u8 *)marioGetPtr();
        dy = lbl_80426560[*(s8 *)(mp2 + 0x38)];
    }
    dy = fairyScaleY(dy);

    sincosf(func_80150378(), &s, &c);

    if (prev != NULL) {
        Vec3 ppos;
        f32 stepDist, totalDist;
        u8 * second;
        f32 w;
        f32 yoff;
        marioGravityDotProduct((const Vec3 *)(prev + 0x60), &ppos);
        {
            u8 * mp2 = (u8 *)marioGetPtr();
            totalDist = 15.0f + (40.0f + lbl_80426550[*(s8 *)(mp2 + 0x38)]);
        }
        totalDist += func_80121f40();
        totalDist = fairyScaleX(totalDist);
        marioGetPtr();
        stepDist = 40.0f;
        stepDist += func_80121f40();
        stepDist = fairyScaleX(stepDist);
        { f32 one = 1.0f; totalDist = totalDist + one * stepDist; }
        second = (u8 *)fairyIdToPtr(1);
        w = fairyGetWidth(second);
        if (0.5f * w + totalDist > *(f32 *)(mp + 0x22c)) {
            yoff = 40.0f;
            dx = 0.0f;
            yoff = fairyScaleY(yoff);
        } else {
            yoff = 0.0f;
        }
        dst.x = s * dx + ppos.x;
        dst.y = ppos.y + yoff;
        dst.z = c * dx + ppos.z;
    } else {
        f32 w;
        {
            u8 * mp2 = (u8 *)marioGetPtr();
            w = 30.0f * *(f32 *)(fp + 0x80);
            if (*(u32 *)mp2 & 0x02000000U) {
                w = 0.4f * w;
            }
        }
        if (0.5f * w + dx > *(f32 *)(mp + 0x22c)) {
            Vec3 base;
            f32 xoff, yoff;
            if (guideCanSearch()) {
                marioGravityDotProduct((const Vec3 *)(guideGetWork() + 0x40), &base);
                xoff = 0.0f;
                yoff = 25.0f;
            } else {
                marioGravityDotProduct((Vec3 *)(mp + 0x5c), &base);
                xoff = 5.0f;
                yoff = *(f32 *)(mp + 0x1a0) * *(f32 *)(mp + 0xc0) + 40.0f;
            }
            yoff = fairyScaleY(yoff);
            dst.x = s * xoff + base.x;
            dst.y = base.y + yoff;
            dst.z = c * xoff + base.z;
        } else {
            Vec3 base;
            marioGravityDotProduct((Vec3 *)(mp + 0x5c), &base);
            dst.x = s * dx + base.x;
            dst.y = base.y + dy;
            dst.z = c * dx + base.z;
        }
    }
    marioApplyGravity(&dst, (Vec3 *)(fp + 0x60));
}


extern f32 lbl_80426550[];
extern f32 func_80121f40(void);

f32 func_8011d440(void);

f32 func_8011d440(void) {
    s32 total = *(s32 *)((u8 *)&lbl_80510030 + 0x348) + *(s32 *)((u8 *)&lbl_80510030 + 0x34c);
    f32 step;
    f32 h;
    u8 *mp;

    if (total == 0) {
        return 0.0f;
    }

    f32 w = lbl_80426550[*(s8 *)((u8 *)marioGetPtr() + 0x38)];
    h = 40.0f + w;
    h = 15.0f + h;
    h += func_80121f40();
    mp = (u8 *)marioGetPtr();
    if (*(u32 *)mp & 0x02000000U) {
        h = 0.4f * h;
    }
    if (*(u16 *)(mp + 0x2c) == 0x27 || (*(u32 *)(mp + 4) & 0x4000)) {
        h *= *(f32 *)(mp + 0xbc);
    }

    if (total - 1 > 0) {
        marioGetPtr();
        step = 40.0f;
        step += func_80121f40();
        mp = (u8 *)marioGetPtr();
        if (*(u32 *)mp & 0x02000000U) {
            step = 0.4f * step;
        }
        if (*(u16 *)(mp + 0x2c) == 0x27 || (*(u32 *)(mp + 4) & 0x4000)) {
            step *= *(f32 *)(mp + 0xbc);
        }
        h += (f32)(total - 1) * step;
    }

    return h;
}

extern const char lbl_803334a8[];
extern void animPoseSetPaperAnimGroup(s32 id, const char *name, s32 unk);
extern s32 animPaperPoseEntry(const char *name, s32 type);
extern void animPoseSetPaperAnim(s32 id, const char *name, s32 unk);
extern void animPoseSetMaterialLightFlagOn(s32 id, s32 flag);
extern void animPoseSetFlagF0On(s32 id, u32 flag);

void fairyIdEnterRunMode(s32 id, s32 mode);
void fairyIdEnterRunMode(s32 id, s32 mode) {
    if (id < 0 || id >= *(s32 *)(((u8 *)&lbl_80510030) + 0x348) + *(s32 *)(((u8 *)&lbl_80510030) + 0x34c)) {
        return;
    }
    if (((mode >= 0 && mode < 7) ? 1 : 0) == 0) {
        __assert(lbl_803334a8 + 0x1c, 0x5f7, lbl_803334a8 + 0x24);
    }
    {
        u8 *fp = ((u8 *)&lbl_80510030) + id * 0xd0;
        s32 cur = *(s32 *)(fp + 0x2c);
        if (cur == mode) {
            return;
        }
        if (cur != 4 && cur != 3) {
            *(s32 *)(fp + 0x30) = cur;
        }
        if (*(s32 *)(((u8 *)&lbl_80510030) + id * 0xd0 + 8) == 0xdd && *(s32 *)(fp + 0x2c) == 6) {
            *(s32 *)(((u8 *)&lbl_80510030) + id * 0xd0 + 0xd0) = 0;
            *(s32 *)(((u8 *)&lbl_80510030) + id * 0xd0 + 0x30) = 2;
        }
        *(s32 *)(fp + 0x2c) = mode;
        *(u16 *)(((u8 *)&lbl_80510030) + id * 0xd0 + 6) |= 1U;
    }
}

void fairyUpdateAnimPose(u8 *fp);
void fairyUpdateAnimPose(u8 *fp) {
    if (*(s32 *)(fp + 0xc) == -1) {
        return;
    }
    if (*(s32 *)(fp + 0x1c) >= 0) {
        animPoseSetPaperAnimGroup(*(s32 *)(fp + 0xc), NULL, 0);
        animPoseRelease(*(s32 *)(fp + 0x1c));
        *(s32 *)(fp + 0x1c) = -1;
    }
    *(s32 *)(fp + 0x1c) = animPaperPoseEntry(lbl_803334a8 + 0x8b, 2);
    animPoseSetPaperAnimGroup(*(s32 *)(fp + 0xc), lbl_803334a8 + 0x8b, 1);
    animPoseSetPaperAnim(*(s32 *)(fp + 0xc), lbl_803334a8 + 0x92, 1);
    animPoseSetMaterialLightFlagOn(*(s32 *)(fp + 0xc), 1);
    {
        u8 col[4];
        col[0] = fp[0x18];
        col[1] = fp[0x19];
        col[2] = fp[0x1a];
        col[3] = fp[0x1b];
        animPoseSetMaterialEvtColor(*(s32 *)(fp + 0xc), (FairyColor *)col);
    }
    animPoseSetFlagF0On(*(s32 *)(fp + 0xc), 0x2000);
}


extern s32 pouchCheckPixlSelected(s32 id);
extern s32 animPoseEntry(const char *name, s32 type);
extern void fairyEntry(void);
extern f32 func_80150688(f32 a);
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);
extern const char *lbl_80426548[];

void fairyExtraEntry(s32 type);
void _fairyReInit(void);

static inline u8 *_fairyFindById(s32 id) {
    u8 *wp = (u8 *)&lbl_80510030;
    u8 *arr = wp + 4;
    s32 i;
    if (*(u32 *)wp & 1U) {
        return NULL;
    }
    for (i = 0; i < *(s32 *)(wp + 0x348); i++) {
        if (*(s32 *)(arr + i * 0xd0 + 4) == id) {
            return arr + i * 0xd0;
        }
    }
    return NULL;
}

static inline u8 *_fairyGetExtra(void) {
    u8 *wp = (u8 *)&lbl_80510030;
    if (*(u32 *)wp & 1U) {
        return NULL;
    }
    if (*(s32 *)(wp + 0x34c) <= 0) {
        return NULL;
    }
    return wp + *(s32 *)(wp + 0x348) * 0xd0 + 4;
}

void _fairyReInit(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *wp = (u8 *)&lbl_80510030;
    s32 extraType;
    s32 savedMode;
    s32 savedCC;
    f32 savedAngle;
    Vec3 savedPos;

    if (_fairyFindById(0xdf) != NULL && !pouchCheckPixlSelected(0xdf)) {
        if (*(s32 *)(mp + 0x268) != -1) {
            animPoseRelease(*(s32 *)(mp + 0x268));
            *(s32 *)(mp + 0x268) = -1;
        }
    }
    if (*(s32 *)(wp + 0x34c) > 0) {
        u8 *ex = _fairyGetExtra();
        u8 *ex2;
        savedPos.x = *(f32 *)(ex + 0x48);
        savedPos.y = *(f32 *)(ex + 0x4c);
        savedPos.z = *(f32 *)(ex + 0x50);
        extraType = *(s32 *)(wp + 0x350);
        savedMode = *(s32 *)(ex + 0x28);
        savedCC = *(s32 *)(ex + 0xcc);
        savedAngle = *(f32 *)(ex + 0x7c);
        ex2 = _fairyGetExtra();
        if (ex2 != NULL) {
            if (*(s32 *)(ex2 + 0xc) >= 0) {
                animPoseRelease(*(s32 *)(ex2 + 0xc));
                *(s32 *)(ex2 + 0xc) = -1;
            }
            if (*(s32 *)(ex2 + 0x1c) >= 0) {
                animPaperPoseRelease(*(s32 *)(ex2 + 0x1c));
                *(s32 *)(ex2 + 0x1c) = -1;
            }
            *(s32 *)(wp + 0x34c) = 0;
        }
    } else {
        extraType = -1;
    }
    fairyEntry();
    if (extraType != -1) {
        u8 *ex;
        fairyExtraEntry(extraType);
        ex = _fairyGetExtra();
        if (!((savedMode >= 0 && savedMode < 7) ? 1 : 0)) {
            __assert(lbl_803334a8 + 0x1c, 0x5f7, lbl_803334a8 + 0x24);
        }
        if (*(s32 *)(ex + 0x28) != savedMode) {
            if (*(s32 *)(ex + 0x28) != 4 && *(s32 *)(ex + 0x28) != 3) {
                *(s32 *)(ex + 0x2c) = *(s32 *)(ex + 0x28);
            }
            if (*(s32 *)(ex + 4) == 0xdd && *(s32 *)(ex + 0x28) == 6) {
                *(s32 *)(ex + 0xcc) = 0;
                *(s32 *)(ex + 0x2c) = 2;
            }
            *(s32 *)(ex + 0x28) = savedMode;
            *(u16 *)(ex + 2) |= 1U;
        }
        *(s32 *)(ex + 0xcc) = savedCC;
        *(f32 *)(ex + 0x48) = savedPos.x;
        *(f32 *)(ex + 0x4c) = savedPos.y;
        *(f32 *)(ex + 0x50) = savedPos.z;
        *(f32 *)(ex + 0x78) = savedAngle;
        *(f32 *)(ex + 0x7c) = savedAngle;
        *(f32 *)(ex + 0x74) = func_80150688(savedAngle);
    }
    if (pouchCheckPixlSelected(0xdf) && *(s32 *)(mp + 0x268) <= -1) {
        *(s32 *)(mp + 0x268) = animPoseEntry(lbl_803334a8 + 0x84, 2);
    }
}

void fairyExtraEntry(s32 type) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *wp = (u8 *)&lbl_80510030;
    u8 *fp;
    const char *anim;

    if (!((type >= 0 && type < 2) ? 1 : 0)) {
        __assert(lbl_803334a8 + 0x1c, 0x7ea, lbl_803334a8 + 0x9a);
    }
    if (*(s32 *)(wp + 0x34c) > 0) {
        return;
    }
    if (*(s32 *)(wp + 0x348) + *(s32 *)(wp + 0x34c) > *(s32 *)(wp + 0x344)) {
        __assert2(lbl_803334a8 + 0x1c, 0x7f0, lbl_803334a8 + 0xc2, lbl_803334a8 + 0xe7);
    }
    fp = (u8 *)&((FairyWork *)wp)->entries[*(s32 *)(wp + 0x348)];
    memset(fp, 0, 0xd0);
    *(u16 *)(fp + 0) = 0x200;
    *(u16 *)(fp + 2) = 0;
    *(s32 *)(fp + 0x28) = 2;
    *(f32 *)(fp + 0x48) = *(f32 *)(mp + 0x5c);
    *(f32 *)(fp + 0x4c) = *(f32 *)(mp + 0x60);
    *(f32 *)(fp + 0x50) = *(f32 *)(mp + 0x64);
    *(f32 *)(fp + 0x54) = *(f32 *)(mp + 0x5c);
    *(f32 *)(fp + 0x58) = *(f32 *)(mp + 0x60);
    *(f32 *)(fp + 0x5c) = *(f32 *)(mp + 0x64);
    *(f32 *)(fp + 0x60) = *(f32 *)(mp + 0x5c);
    *(f32 *)(fp + 0x64) = *(f32 *)(mp + 0x60);
    *(f32 *)(fp + 0x68) = *(f32 *)(mp + 0x64);
    *(f32 *)(fp + 0x6c) = 0.0f;
    *(f32 *)(fp + 0x74) = 270.0f;
    *(f32 *)(fp + 0x78) = 0.0f;
    *(f32 *)(fp + 0x7c) = 0.0f;
    if (*(u32 *)(mp + 4) & 0x4000U) {
        Vec3 s = {0.1f, 0.1f, 0.1f};
        *(Vec3 *)(fp + 0x80) = s;
    } else {
        Vec3 s = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(fp + 0x80) = s;
    }
    {
        FairyColor col = {0xff, 0xff, 0xff, 0xff};
        *(FairyColor *)(fp + 0x18) = col;
    }
    *(s32 *)(fp + 8) = 5;
    *(s32 *)(fp + 0xc) = animPoseEntry(lbl_80426548[type], 2);
    *(const char **)(fp + 0x10) = NULL;
    anim = lbl_803334a8 + 0x18;
    if (!(*(u16 *)(fp + 0) & 0x10U) && *(s32 *)(fp + 0xc) != -1) {
        if (*(const char **)(fp + 0x10) == NULL || strcmp(*(const char **)(fp + 0x10), anim) != 0) {
            if (*(const char *(**)(void *, const char *))(fp + 0x14) != NULL) {
                anim = (*(const char *(**)(void *, const char *))(fp + 0x14))(fp, anim);
            }
            *(const char **)(fp + 0x10) = anim;
            *(u16 *)(fp + 2) |= 2U;
        }
    }
    *(s32 *)(fp + 0x1c) = -1;
    *(s32 *)(wp + 0x34c) = 1;
    *(s32 *)(wp + 0x350) = type;
}


extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);
extern f32 marioGameGetSpeedScale(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void animPoseMain(s32 id);
extern void animPoseSetAnim(s32 id, const char *name, s32 flag);
extern s32 spmarioGetSystemLevel(void);
extern void func_8011bc08(FairyEntry *cur, FairyEntry *prev);
extern s32 func_80126618(void);
extern u32 animPoseGetFlagF0(s32 id);
extern s32 pouchCountPixlsNotSelected(void);
extern s32 pouchGetCurPixl(void);
extern u8 itemDataTable[];
extern f32 func_801318bc(void);

static inline void _fairySetAnim_inl(FairyEntry *fp, const char *name) {
    if (fp->flags & 0x10U) {
        return;
    }
    if (fp->animPoseId == -1) {
        return;
    }
    if (fp->animName != NULL && strcmp(fp->animName, name) == 0) {
        return;
    }
    if (fp->animCb != NULL) {
        name = fp->animCb(fp, name);
    }
    fp->animName = name;
    fp->flags2 |= 2U;
}

static inline void _fairyEnterRunMode_inl(FairyEntry *fp, s32 runMode) {
    if (((0 <= runMode && runMode < 7) ? 1 : 0) == 0) {
        __assert(lbl_803334a8 + 0x1c, 0x5f7, lbl_803334a8 + 0x24);
    }
    if (fp->runMode != runMode) {
        if (fp->runMode != 4 && fp->runMode != 3) {
            fp->prevRunMode = fp->runMode;
        }
        if (fp->itemId == 0xdd && fp->runMode == 6) {
            fp->field_cc = 0;
            fp->prevRunMode = 2;
        }
        fp->runMode = runMode;
        fp->flags2 |= 1U;
    }
}

void fairyEntry(void);
void fairyEntry(void) {
    u8 *mp = marioGetPtr();
    s32 i;
    u32 flagF0;
    Vec3 scale;
    s32 count;
    FairyEntry *fp;

    for (i = 0, fp = lbl_80510030.entries; i < lbl_80510030.num; i++, fp++) {
        if (fp->animPoseId >= 0) {
            animPoseRelease(fp->animPoseId);
            fp->animPoseId = -1;
        }
        if (fp->paperPoseId >= 0) {
            animPaperPoseRelease(fp->paperPoseId);
            fp->paperPoseId = -1;
        }
    }

    if (*(s32 *)(mp + 0x24c + func_80126618() * 4) != -1) {
        flagF0 = animPoseGetFlagF0(*(s32 *)(mp + 0x24c + func_80126618() * 4));
    } else {
        flagF0 = 0;
    }

    if (*(u32 *)(mp + 4) & 0x4000U) {
        Vec3 s = { 0.1f, 0.1f, 0.1f };
        scale = s;
    } else {
        Vec3 s = { 1.0f, 1.0f, 1.0f };
        scale = s;
    }

    count = pouchCountPixlsNotSelected();
    lbl_80510030.num = 0;

    for (i = 0, fp = lbl_80510030.entries; i < count; i++, fp++) {
        s32 pixl;
        fp->flags = 0;
        if (fp->runMode != 2) {
            if (fp->runMode != 4 && fp->runMode != 3) {
                fp->prevRunMode = fp->runMode;
            }
            if (fp->itemId == 0xdd && fp->runMode == 6) {
                fp->field_cc = 0;
                fp->prevRunMode = 2;
            }
            fp->runMode = 2;
            fp->flags2 |= 1U;
        }
        fp->field_cc = 0;
        pixl = pouchGetCurPixl();
        if (pixl != 0) {
            const char *modelName;
            Vec3 z1 = { 0.0f, 0.0f, 0.0f };
            Vec3 z2 = { 0.0f, 0.0f, 0.0f };
            Vec3 z3 = { 0.0f, 0.0f, 0.0f };
            FairyColor col = { 0xff, 0xff, 0xff, 0xff };
            fp->itemId = pixl;
            *(s32 *)((u8 *)fp + 8) = 5;
            *(Vec3 *)((u8 *)fp + 0x80) = scale;
            *(Vec3 *)((u8 *)fp + 0x8c) = z1;
            *(Vec3 *)((u8 *)fp + 0x98) = z2;
            *(Vec3 *)((u8 *)fp + 0xa4) = z3;
            fp->color = col;
            modelName = *(const char **)(itemDataTable + pixl * 0x2c + 8);
            if (modelName != NULL) {
                fp->animPoseId = animPoseEntry(modelName, 2);
                fp->animName = NULL;
                _fairySetAnim_inl(fp, lbl_803334a8 + 0x18);
                animPoseSetFlagF0On(fp->animPoseId, flagF0);
                fp->animCb = NULL;
                lbl_80510030.num++;
                if (lbl_80510030.num > lbl_80510030.maxEntries) {
                    __assert2(lbl_803334a8 + 0x1c, 0x3c8, lbl_803334a8 + 0x52, lbl_803334a8 + 0x67);
                }
            }
        }
    }
}

void func_8011c4d8(FairyEntry *fp);
void func_8011c4d8(FairyEntry *fp) {
    u8 *mp = marioGetPtr();
    if (fp->flags2 & 1U) {
        Vec3 off;
        fp->flags2 &= (u16)~1U;
        *(s32 *)((u8 *)fp + 0x30) = 0;
        *(f32 *)((u8 *)fp + 0x34) = 0.0f;
        *(Vec3 *)((u8 *)fp + 0xb0) = fp->pos;
        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &off, func_801318bc());
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &off, (Vec3 *)((u8 *)fp + 0xbc));
        _fairySetAnim_inl(fp, lbl_803334a8 + 4);
    }

    switch (*(s32 *)((u8 *)fp + 0x30)) {
        case 0: {
            f32 t = *(f32 *)((u8 *)fp + 0x34) + marioGameGetSpeedScale();
            *(f32 *)((u8 *)fp + 0x34) = t;
            if (t >= 45.0f) {
                fp->pos = *(Vec3 *)((u8 *)fp + 0xbc);
                _fairySetAnim_inl(fp, lbl_803334a8);
                *(s32 *)((u8 *)fp + 0x30) = 10;
            } else {
                f32 r = 0.001f * intplGetValue(11, (s32)(100.0f * t), 4500, 0.0f, 1000.0f);
                fp->pos.x = *(f32 *)((u8 *)fp + 0xb0) + r * (*(f32 *)((u8 *)fp + 0xbc) - *(f32 *)((u8 *)fp + 0xb0));
                fp->pos.y = *(f32 *)((u8 *)fp + 0xb4) + r * (*(f32 *)((u8 *)fp + 0xc0) - *(f32 *)((u8 *)fp + 0xb4));
                fp->pos.z = *(f32 *)((u8 *)fp + 0xb8) + r * (*(f32 *)((u8 *)fp + 0xc4) - *(f32 *)((u8 *)fp + 0xb8));
            }
            break;
        }
        case 10:
            break;
        case 20:
            *(Vec3 *)((u8 *)fp + 0xbc) = *(Vec3 *)((u8 *)fp + 0xb0);
            *(Vec3 *)((u8 *)fp + 0xb0) = fp->pos;
            *(f32 *)((u8 *)fp + 0x34) = 0.0f;
            (*(s32 *)((u8 *)fp + 0x30))++;
            _fairySetAnim_inl(fp, lbl_803334a8 + 4);
            break;
        case 21: {
            f32 t = *(f32 *)((u8 *)fp + 0x34) + marioGameGetSpeedScale();
            *(f32 *)((u8 *)fp + 0x34) = t;
            if (t >= 45.0f) {
                fp->pos = fp->pos3;
                _fairyEnterRunMode_inl(fp, fp->prevRunMode);
            } else {
                f32 r = 0.001f * intplGetValue(11, (s32)(100.0f * t), 4500, 0.0f, 1000.0f);
                fp->pos.x = *(f32 *)((u8 *)fp + 0xb0) + r * (fp->pos3.x - *(f32 *)((u8 *)fp + 0xb0));
                fp->pos.y = *(f32 *)((u8 *)fp + 0xb4) + r * (fp->pos3.y - *(f32 *)((u8 *)fp + 0xb4));
                fp->pos.z = *(f32 *)((u8 *)fp + 0xb8) + r * (fp->pos3.z - *(f32 *)((u8 *)fp + 0xb8));
            }
            break;
        }
    }
}

void func_8011c920(FairyEntry *fp);
void func_8011c920(FairyEntry *fp) {
    if (fp->flags2 & 1U) {
        fp->flags2 &= (u16)~1U;
        *(s32 *)((u8 *)fp + 0x30) = 0;
        *(f32 *)((u8 *)fp + 0x34) = 0.0f;
        *(Vec3 *)((u8 *)fp + 0xb0) = fp->pos;
        _fairySetAnim_inl(fp, lbl_803334a8 + 4);
    }

    switch (*(s32 *)((u8 *)fp + 0x30)) {
        case 0: {
            f32 t = *(f32 *)((u8 *)fp + 0x34) + marioGameGetSpeedScale();
            *(f32 *)((u8 *)fp + 0x34) = t;
            if (t >= 30.0f) {
                u8 *mp;
                Vec3 g1, g2;
                f32 ang;
                fp->field_6c = 0.0f;
                fp->pos = *(Vec3 *)((u8 *)fp + 0xbc);
                mp = marioGetPtr();
                marioGravityDotProduct(&fp->pos, &g1);
                marioGravityDotProduct((Vec3 *)(mp + 0x5c), &g2);
                ang = angleABf(g2.x, g2.z, g1.x, g1.z);
                if (reviseAngle(ang - *(f32 *)(camGetPtr(5) + 0x180)) >= 180.0f) {
                    *(f32 *)((u8 *)fp + 0x78) = 0.0f;
                    *(f32 *)((u8 *)fp + 0x7c) = 0.0f;
                } else {
                    *(f32 *)((u8 *)fp + 0x78) = 180.0f;
                    *(f32 *)((u8 *)fp + 0x7c) = 180.0f;
                }
                _fairySetAnim_inl(fp, lbl_803334a8 + 0x4a);
                *(s32 *)((u8 *)fp + 0x30) = 10;
            } else {
                f32 r = 0.001f * intplGetValue(11, (s32)(100.0f * t), 3000, 0.0f, 1000.0f);
                fp->pos.x = *(f32 *)((u8 *)fp + 0xb0) + r * (*(f32 *)((u8 *)fp + 0xbc) - *(f32 *)((u8 *)fp + 0xb0));
                fp->pos.y = *(f32 *)((u8 *)fp + 0xb4) + r * (*(f32 *)((u8 *)fp + 0xc0) - *(f32 *)((u8 *)fp + 0xb4));
                fp->pos.z = *(f32 *)((u8 *)fp + 0xb8) + r * (*(f32 *)((u8 *)fp + 0xc4) - *(f32 *)((u8 *)fp + 0xb8));
                fp->field_6c = ((f32 (*)(const Vec3 *, const Vec3 *))PSVECDistance)(&fp->pos, &fp->pos2);
            }
            break;
        }
        case 10: {
            s32 done;
            if (fp->animPoseId == -1) {
                done = 1;
            } else {
                done = animPoseGetLoopTimes(fp->animPoseId) >= 1.0f;
            }
            if (done != 0) {
                _fairySetAnim_inl(fp, lbl_803334a8 + 0x4e);
                *(s32 *)((u8 *)fp + 0x30) = 20;
            }
            break;
        }
        case 20:
            break;
        case 30:
            *(Vec3 *)((u8 *)fp + 0xbc) = *(Vec3 *)((u8 *)fp + 0xb0);
            *(Vec3 *)((u8 *)fp + 0xb0) = fp->pos;
            *(f32 *)((u8 *)fp + 0x34) = 0.0f;
            (*(s32 *)((u8 *)fp + 0x30))++;
            _fairySetAnim_inl(fp, lbl_803334a8 + 4);
            break;
        case 31: {
            f32 t = *(f32 *)((u8 *)fp + 0x34) + marioGameGetSpeedScale();
            *(f32 *)((u8 *)fp + 0x34) = t;
            if (t >= 30.0f) {
                fp->field_6c = 0.0f;
                fp->pos = *(Vec3 *)((u8 *)fp + 0xbc);
                _fairyEnterRunMode_inl(fp, fp->prevRunMode);
            } else {
                f32 r = 0.001f * intplGetValue(11, (s32)(100.0f * t), 3000, 0.0f, 1000.0f);
                fp->pos.x = *(f32 *)((u8 *)fp + 0xb0) + r * (*(f32 *)((u8 *)fp + 0xbc) - *(f32 *)((u8 *)fp + 0xb0));
                fp->pos.y = *(f32 *)((u8 *)fp + 0xb4) + r * (*(f32 *)((u8 *)fp + 0xc0) - *(f32 *)((u8 *)fp + 0xb4));
                fp->pos.z = *(f32 *)((u8 *)fp + 0xb8) + r * (*(f32 *)((u8 *)fp + 0xc4) - *(f32 *)((u8 *)fp + 0xb8));
                fp->field_6c = ((f32 (*)(const Vec3 *, const Vec3 *))PSVECDistance)(&fp->pos, &fp->pos2);
            }
            break;
        }
    }
}

void fairyUpdate(FairyEntry *fp, FairyEntry *prev) {
    if (spmarioGetSystemLevel() != 0 && fp->runMode != 4) {
        if (fp->animPoseId >= 0 && !(fp->flags & 1U)) {
            animPoseMain(fp->animPoseId);
        }
        fairyDispMain(fp);
        fp->pos2 = fp->pos;
        return;
    }

    func_8011ceb4(fp, prev);

    switch (fp->runMode) {
        case 0:
            if (fp->flags2 & 1U) {
                fp->flags2 &= (u16)~1U;
                fp->field_6c = 0.0f;
                _fairySetAnim_inl(fp, lbl_803334a8 + 0x80);
            }
            break;
        case 1:
            if (fp->flags2 & 1U) {
                fp->flags2 &= (u16)~1U;
                fp->field_6c = 0.0f;
                _fairySetAnim_inl(fp, lbl_803334a8 + 0x18);
            }
            break;
        case 2:
            func_8011bc08(fp, prev);
            break;
        case 3:
            func_8011c4d8(fp);
            break;
        case 4: {
            Vec3 g;
            Vec3 v;
            if (fp->flags2 & 1U) {
                fp->flags2 &= (u16)~1U;
                _fairySetAnim_inl(fp, lbl_803334a8 + 4);
            }
            ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)(&fp->dir, &v, fp->field_6c * marioGameGetSpeedScale());
            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&fp->pos, &v, &fp->pos);
            marioGravityDotProduct(&fp->dir, &g);
            *(f32 *)((u8 *)fp + 0x74) = angleABf(0.0f, 0.0f, g.x, g.z);
            fp->field_38 -= marioGameGetSpeedScale();
            if (fp->field_38 <= 0.0f) {
                fp->field_38 = 0.0f;
                _fairyEnterRunMode_inl(fp, fp->prevRunMode);
            }
            break;
        }
        case 5:
            func_8011c920(fp);
            break;
        case 6:
            if (fp->field_cc != 0) {
                ((void (*)(FairyEntry *))fp->field_cc)(fp);
            }
            break;
    }

    if (fp->flags2 & 2U) {
        fp->flags2 &= ~2;
        if (fp->animPoseId >= 0) {
            animPoseSetAnim(fp->animPoseId, fp->animName, 1);
        }
    }

    if (fp->animPoseId >= 0 && !(fp->flags & 1U)) {
        animPoseMain(fp->animPoseId);
    }

    if (fp->field_6c) {
        f32 ang = reviseAngle(*(f32 *)((u8 *)fp + 0x74) - *(f32 *)(camGetPtr(5) + 0x180));
        if (ang >= 190.0f && ang <= 350.0f) {
            *(f32 *)((u8 *)fp + 0x7c) = 0.0f;
        } else if (ang >= 10.0f && ang <= 170.0f) {
            *(f32 *)((u8 *)fp + 0x7c) = 180.0f;
        }
    }

    if (__fabsf(*(f32 *)((u8 *)fp + 0x7c) - *(f32 *)((u8 *)fp + 0x78)) < 1.0f) {
        *(f32 *)((u8 *)fp + 0x78) = *(f32 *)((u8 *)fp + 0x7c);
    } else {
        *(f32 *)((u8 *)fp + 0x78) += 0.125f * (*(f32 *)((u8 *)fp + 0x7c) - *(f32 *)((u8 *)fp + 0x78)) * marioGameGetSpeedScale();
    }

    fairyDispMain(fp);
    fp->pos2 = fp->pos;
}

extern f64 sin(f64);
extern f64 cos(f64);
extern f32 func_80113cfc(void);
extern f32 func_80118f80(void);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern s32 func_8016c694(void);
extern f32 func_80118f40(void);

static inline void fairy_set_anim_inline(u8 * fp, const char * name) {
    if (!(*(u16 *)fp & 0x10) && *(s32 *)(fp + 0xc) != -1) {
        if (*(const char **)(fp + 0x10) == 0 || strcmp(*(const char **)(fp + 0x10), name) != 0) {
            const char * (*cb)(void *, const char *) = *(const char * (**)(void *, const char *))(fp + 0x14);
            if (cb != 0) {
                name = cb(fp, name);
            }
            *(const char **)(fp + 0x10) = name;
            *(u16 *)(fp + 2) |= 2;
        }
    }
}

#pragma warn_implicitconv off
void func_8011bc08(FairyEntry * fpArg, FairyEntry * guideArg);
void func_8011bc08(FairyEntry * fpArg, FairyEntry * guideArg) {
    u8 * g2 = (u8 *)guideArg;
    u8 * fp = (u8 *)fpArg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * gw = (u8 *)guideGetWork();
    f32 f31_spd;
    f32 f29_spd;
    f32 f30_spd;
    f32 f28_spd;
    Vec3 diff;
    Vec3 fposG, targetG, marioG, gwG, g2G;
    f32 dist, spd;
    s32 hasTarget;
    f32 dy, ady, yspd;

    if (*(u16 *)(mp + 0x2c) == 0x45) {
        f32 s1 = func_80113cfc();
        f32 s2 = func_80118f80();
        if (s2 > s1) {
            s1 = s2;
        }
        f31_spd = (0.1f + s1) * marioGameGetSpeedScale();
    } else {
        f32 sc = marioGameGetSpeedScale();
        f32 f8 = func_80118f80();
        f31_spd = (0.1f + f8) * sc;
    }

    f28_spd = 15.0f * marioGameGetSpeedScale();
    f30_spd = 4.0f * marioGameGetSpeedScale();
    f29_spd = 15.0f * marioGameGetSpeedScale();
    if (*(u32 *)mp & 0x02000000U) {
        f28_spd *= 0.4f;
        f30_spd *= 0.4f;
        f29_spd *= 0.4f;
    }

    if (*(u16 *)(fp + 2) & 1) {
        *(u16 *)(fp + 2) &= ~1;
        *(u16 *)fp = (*(u16 *)fp & ~8) | 0x20;
        *(f32 *)(fp + 0x6c) = 0.0f;
        *(f32 *)(fp + 0x70) = 0.0f;
    }

    if (((f32 (*)(const void *, const void *))PSVECDistance)((Vec3 *)(fp + 0x48), (Vec3 *)(fp + 0x60)) > 500.0f) {
        ((void (*)(const void *, const void *, void *))PSVECSubtract)((Vec3 *)(fp + 0x48), (Vec3 *)(fp + 0x60), &diff);
        ((void (*)(const void *, void *))PSVECNormalize)(&diff, &diff);
        ((void (*)(const void *, void *, f32))PSVECScale)(&diff, &diff, 500.0f);
        ((void (*)(const void *, const void *, void *))PSVECAdd)((Vec3 *)(fp + 0x60), &diff, (Vec3 *)(fp + 0x48));
    }

    ((void (*)(const void *, void *))marioGravityDotProduct)((Vec3 *)(fp + 0x48), &fposG);
    ((void (*)(const void *, void *))marioGravityDotProduct)((Vec3 *)(fp + 0x60), &targetG);
    ((void (*)(const void *, void *))marioGravityDotProduct)((Vec3 *)(mp + 0x5c), &marioG);
    ((void (*)(const void *, void *))marioGravityDotProduct)((Vec3 *)(gw + 0x40), &gwG);
    if (g2 != 0) {
        ((void (*)(const void *, void *))marioGravityDotProduct)((Vec3 *)(g2 + 0x48), &g2G);
    }

    dist = distABf(fposG.x, fposG.z, targetG.x, targetG.z);
    spd = dist;
    if (*(f32 *)(mp + 0x148) > 0.0f) {
        if (dist < f31_spd) {
            spd = dist;
        } else if (dist < 250.0f) {
            spd = f31_spd;
        } else if (dist < 350.0f) {
            spd = f31_spd + ((f28_spd - f31_spd) * (dist - 250.0f)) / 100.0f;
        } else {
            spd = f28_spd;
        }
    } else if (dist <= 0.0f) {
        spd = 0.0f;
    } else if (dist < 0.5f) {
        spd = dist;
    } else if (dist < 50.0f) {
        spd = 0.5f + ((f31_spd - 0.5f) * (dist - 0.5f)) / 49.5f;
    } else if (dist < 250.0f) {
        spd = f31_spd;
    } else if (dist < 350.0f) {
        spd = f31_spd + ((f28_spd - f31_spd) * (dist - 250.0f)) / 100.0f;
    } else {
        spd = f28_spd;
    }

    if (spd > 0.0f) {
        if (dist <= spd) {
            *(f32 *)(fp + 0x6c) = dist;
            *(f32 *)(fp + 0x74) = ((f32 (*)(f32, f32, f32, f32))angleABf)(fposG.x, fposG.z, marioG.x, marioG.z);
            fposG.x = targetG.x;
            fposG.z = targetG.z;
        } else {
            Vec3 step;
            *(f32 *)(fp + 0x6c) = spd;
            *(f32 *)(fp + 0x74) = ((f32 (*)(f32, f32, f32, f32))angleABf)(fposG.x, fposG.z, targetG.x, targetG.z);
            step.x = (f32)sin(0.01745329238474369f * *(f32 *)(fp + 0x74));
            step.y = 0.0f;
            step.z = -(f32)cos(0.01745329238474369f * *(f32 *)(fp + 0x74));
            ((void (*)(const void *, void *, f32))PSVECScale)(&step, &step, *(f32 *)(fp + 0x6c));
            ((void (*)(const void *, const void *, void *))PSVECAdd)(&fposG, &step, &fposG);
        }

        if (*(s32 *)(fp + 4) == 0xe7 && func_8016c694() != 0 && *(f32 *)(mp + 0x164) > 1.0f) {
            fairy_set_anim_inline(fp, lbl_803334a8);
        } else if (*(f32 *)(fp + 0x6c) > 0.5f + func_80118f40()) {
            fairy_set_anim_inline(fp, lbl_803334a8 + 4);
        } else {
            fairy_set_anim_inline(fp, lbl_803334a8 + 8);
        }
    } else {
        *(f32 *)(fp + 0x6c) = 0.0f;
        fposG.x = targetG.x;
        fposG.z = targetG.z;
        if (*(const char **)(mp + 0x1c) != 0 && strcmp(*(const char **)(mp + 0x1c), lbl_803334a8 + 0xc) == 0) {
            if ((*(u16 *)fp & 0x0200) && (*(u32 *)(mp + 4) & 0x00080000U)) {
                fairy_set_anim_inline(fp, lbl_803334a8 + 0x10);
            } else {
                fairy_set_anim_inline(fp, lbl_803334a8 + 0x14);
            }
        } else {
            fairy_set_anim_inline(fp, lbl_803334a8 + 0x18);
        }
    }

    if (g2 != 0) {
        if (*(s32 *)(g2 + 0x28) == 2) {
            hasTarget = (*(u16 *)g2 >> 3) & 1;
        } else {
            hasTarget = 1;
        }
    } else if (((s32 (*)(void))guideCanSearch)() != 0) {
        if (*(s32 *)(gw + 0x20) == 2) {
            hasTarget = (*(u16 *)gw >> 1) & 1;
        } else {
            hasTarget = 1;
        }
    } else {
        hasTarget = *(s32 *)(mp + 0x1c4) != 0;
    }

    if (hasTarget != 0) {
        dy = targetG.y - fposG.y;
    } else if (g2 != 0) {
        dy = g2G.y - fposG.y;
    } else if (((s32 (*)(void))guideCanSearch)() != 0) {
        dy = gwG.y - fposG.y;
    } else {
        dy = targetG.y - fposG.y;
    }

    ady = __fabsf(dy);
    if (ady == 0.0f) {
        yspd = 0.0f;
    } else if (ady < 1.0f) {
        yspd = 0.5f;
    } else if (ady < 50.0f) {
        yspd = 0.5f + ((f30_spd - 0.5f) * (ady - 1.0f)) / 49.0f;
    } else if (ady < 100.0f) {
        yspd = f30_spd;
    } else if (ady < 250.0f) {
        yspd = f30_spd + ((f29_spd - f30_spd) * (ady - 100.0f)) / 150.0f;
    } else {
        yspd = f29_spd;
    }

    if (hasTarget != 0) {
        if (ady > __fabsf(*(f32 *)(fp + 0x70))) {
            if (dy > 0.0f) {
                *(f32 *)(fp + 0x70) = yspd;
            } else if (dy < 0.0f) {
                *(f32 *)(fp + 0x70) = -yspd;
            } else {
                *(f32 *)(fp + 0x70) = 0.0f;
            }
        } else {
            *(f32 *)(fp + 0x70) = dy;
            *(u16 *)fp |= 8;
        }
        fposG.y += *(f32 *)(fp + 0x70);
    } else {
        if (dy > 0.0f) {
            *(f32 *)(fp + 0x70) = yspd;
        } else if (dy < 0.0f) {
            *(f32 *)(fp + 0x70) = -yspd;
        } else {
            *(f32 *)(fp + 0x70) = 0.0f;
        }
        fposG.y += *(f32 *)(fp + 0x70);
    }

    ((void (*)(const void *, void *))marioApplyGravity)(&fposG, (Vec3 *)(fp + 0x48));
}

#ifdef __cplusplus
}
#endif
