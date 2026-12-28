#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);
extern s32 marioCheck3d(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void marioChgMot(s32 mot);
extern void marioChgMot2(s32 mot);
extern u8 *fairyItemIdToPtr(s32 id);
extern s32 func_80126c98(u8 *fairy);
extern f32 func_80131ad4(void);
extern void marioPaperOff(void);
extern void mapResetPaperAmbColor(void);
extern void func_801502bc(void);
extern void fairyEnterRunMode(u8 *fairy, s32 mode);
extern s32 func_8012c0f8(f32 *out, f32 val);

s32 func_8017670c(void);
void func_80176730(void);
void func_8017684c(void);
void func_80176880(void);
void func_801765a4(void);
s32 func_80176a10(void);
s32 func_801767ac(void);
void func_80176638(void);
s32 func_80176758(void);
s32 func_801767f8(void);
f32 func_8017889c(void);
void func_801765e0(void);
s32 func_801768b4(void);
s32 func_80176d64(void);
s32 func_80176688(void);
void func_80176918(void);
s32 func_801764a4(s32 a, s32 b);
s32 func_80176c64(void);

s32 func_8017670c(void) {
    marioGetPtr();
    return 1;
}

void func_80176730(void) {
    u8 *mp = marioGetPtr();
    *(u32 *)(mp + 0x338) = 0;
}

void func_8017684c(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)mp & 0x00100000U) {
        *(s32 *)(mp + 0x384) = 0x6e;
    }
}

void func_80176880(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)mp & 0x00100000U) {
        *(s32 *)(mp + 0x384) = 0x78;
    }
}

void func_801765a4(void) {
    u8 *mp = marioGetPtr();
    marioChgMot2(0x12);
    *(s32 *)(mp + 0x384) = 0x14;
}

s32 func_80176a10(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x12 && *(s32 *)(mp + 0x384) == 0xa) {
        return 1;
    }
    return 0;
}

s32 func_801767ac(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        return 0;
    }
    return *(s32 *)(mp + 0x384) >= 0x6e;
}

void func_80176638(void) {
    u8 *mp = marioGetPtr();
    marioChgMot2(0x12);
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~0x00000001U;
    *(u32 *)(mp + 4) &= ~0x20000000U;
}

s32 func_80176758(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        return 0;
    }
    {
        s32 s = *(s32 *)(mp + 0x384);
        if (s >= 0x50 && s <= 0x68) {
            return 1;
        }
    }
    return 0;
}

s32 func_801767f8(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        return 0;
    }
    {
        s32 s = *(s32 *)(mp + 0x384);
        if (s >= 0x50 && s < 0x6e) {
            return 1;
        }
    }
    return 0;
}

void func_801765e0(void) {
    u8 *mp = marioGetPtr();
    marioChgMot2(0x12);
    *(s32 *)(mp + 0x384) = 0xa;
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~0x00000001U;
    *(u32 *)(mp + 4) &= ~0x20000000U;
}

s32 func_801768b4(void) {
    s32 ret = 0;
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x12) {
        s32 s = *(s32 *)(mp + 0x384);
        if ((s >= 0x82 && s <= 0x84) || (s >= 0x78 && s <= 0x7a)) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_80176d64(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        return 0;
    }
    {
        s32 s = *(s32 *)(mp + 0x384);
        if (s != 2 && s != 4) {
            return 0;
        }
    }
    if (func_80126c98(fairyItemIdToPtr(0xdf)) == 0) {
        return 0;
    }
    return 1;
}

s32 func_80176688(void) {
    u8 *mp = marioGetPtr();
    if (!(*(u32 *)mp & 0x00100000U)) {
        return 1;
    }
    {
        s32 s = *(s32 *)(mp + 0x384);
        if (s >= 0x50 && s <= 0x52) {
            return 0;
        }
        if (s >= 0x5a && s <= 0x52) {
            return 0;
        }
        if (s >= 0x64 && s <= 0x68) {
            return 0;
        }
    }
    return 1;
}

void func_80176918(void) {
    f32 pos;
    u8 *mp = marioGetPtr();
    if (*(u32 *)(mp + 8) & 0x01000000U) {
        *(u32 *)mp &= ~0x00100000U;
        if (*(f32 *)(mp + 0x178) >= 180.0f) {
            *(f32 *)(mp + 0x180) = 0.0f;
            *(f32 *)(mp + 0x184) = 0.0f;
        } else {
            *(f32 *)(mp + 0x180) = 180.0f;
            *(f32 *)(mp + 0x184) = 180.0f;
        }
        *(u32 *)(mp + 8) &= ~0x01000c00U;
        *(u32 *)mp &= ~0x00200000U;
        *(f32 *)(mp + 0x194) = func_80131ad4();
        marioPaperOff();
        mapResetPaperAmbColor();
        *(u32 *)(mp + 8) &= ~0x00000004U;
        func_801502bc();
        {
            u8 *fairy = fairyItemIdToPtr(0xdf);
            *(u16 *)fairy &= ~0x10U;
            fairyEnterRunMode(fairy, 2);
        }
        if (func_8012c0f8(&pos, func_80131ad4()) != 0) {
            *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = pos;
            *(u32 *)mp |= 0x80000000U;
        }
    }
}

s32 func_801764a4(s32 a, s32 b) {
    u8 *mp = marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    (void)a;
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46 && mot != 0x12) {
        return 0;
    }
    if ((*(u32 *)mp & 0x00100000U) && !func_801767ac()) {
        func_8017670c();
        func_8017684c();
        return 1;
    }
    if (*(u32 *)(mp + 8) & 0x01000000U) {
        return 0;
    }
    *(s32 *)(mp + 0xe7c) = b;
    marioChgMot(0x12);
    return 1;
}

s32 func_80176c64(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        return 1;
    }
    if ((*(u32 *)(mp + 8) & 0x01000000U) && !(*(u32 *)mp & 0x00100000U)) {
        return 0;
    }
    if (func_80176a10()) {
        return 0;
    }
    return func_80176688() != 0;
}


f32 func_8017889c(void) {
    u8 *mp = marioGetPtr();
    if (!(*(u32 *)mp & 0x00100000U)) {
        return *(f32 *)(mp + 0x180);
    }
    if (*(s32 *)(mp + 0x384) == 10) {
        u8 *cam = camGetPtr(*(s32 *)(mp + 0x120));
        if (!marioCheck3d()) {
            return 270.0f;
        }
        switch (*(s32 *)(mp + 0x1360)) {
        case 0:
        case 1: {
            f32 ang = angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64));
            return 270.0f - (ang - *(f32 *)(mp + 0x170));
        }
        default:
            return 270.0f;
        }
    }
    if (!marioCheck3d()) {
        switch (*(s32 *)(mp + 0x1360)) {
        case 1:
        case 2:
            if (*(s16 *)(mp + 0x382) == 1) {
                return 280.0f;
            }
            if (*(s16 *)(mp + 0x382) == 2) {
                return 260.0f;
            }
            break;
        }
    } else {
        switch (*(s32 *)(mp + 0x1360)) {
        case 2:
        case 3:
            if (*(s16 *)(mp + 0x382) == 1) {
                return 280.0f;
            }
            if (*(s16 *)(mp + 0x382) == 2) {
                return 260.0f;
            }
            break;
        }
    }
    if (*(s16 *)(mp + 0x382) == 1) {
        return 260.0f;
    }
    return 280.0f;
}


typedef struct SlitVec3 {
    f32 x, y, z;
} SlitVec3;
typedef struct SlitCheck {
    u8 pad0[0xc];
    SlitVec3 pos;
    SlitVec3 dir;
    u8 pad1[0x18];
    f32 dist;
    u8 pad2[0x8];
} SlitCheck;
extern u8 *marioGetPtr(void);
extern void sincosf(f32 deg, f32 *s, f32 *c);
extern void PSVECScale(const void *src, void *dst, f32 scale);
extern void PSVECAdd(const void *a, const void *b, void *ab);
extern s32 func_8006ef1c(void *chk, void *arg);
extern f32 reviseAngle(f32 deg);

s32 func_80176a54(void *arg, const SlitVec3 *basePos, f32 ang1, f32 ang2, f32 dist);
#pragma dont_inline on
s32 func_80176a54(void *arg, const SlitVec3 *basePos, f32 ang1, f32 ang2, f32 dist) {
    SlitCheck chk;
    SlitVec3 center, tmp;
    f32 s, c;
    u8 *mp = marioGetPtr();
    SlitCheck *pChk = &chk;

    sincosf(ang1, &s, &c);
    PSVECScale(mp + 0x1370, &tmp, 11.0f);
    PSVECAdd(basePos, &tmp, &center);
    chk.pos.x = center.x;
    chk.pos.y = center.y;
    chk.pos.z = center.z;
    PSVECScale(mp + 0x1364, &chk.dir, s);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&chk.dir, &tmp, &chk.dir);
    chk.dist = dist;
    if (!func_8006ef1c(pChk, arg)) {
        return 0;
    }

    sincosf(reviseAngle(90.0f + ang2), &s, &c);
    PSVECScale(mp + 0x1364, &tmp, s);
    PSVECAdd(&center, &tmp, &pChk->pos);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&pChk->pos, &tmp, &pChk->pos);
    chk.dist = dist;
    if (!func_8006ef1c(pChk, arg)) {
        return 0;
    }

    sincosf(reviseAngle(ang2 - 90.0f), &s, &c);
    PSVECScale(mp + 0x1364, &tmp, s);
    PSVECAdd(&center, &tmp, &pChk->pos);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&pChk->pos, &tmp, &pChk->pos);
    chk.dist = dist;
    return func_8006ef1c(pChk, arg) != 0;
}
#pragma dont_inline off


extern f32 func_80131ad4(void);
extern void marioPaperOff(void);
extern void mapResetPaperAmbColor(void);
extern void func_801502bc(void);
extern u8 *fairyItemIdToPtr(s32 id);
extern void fairyEnterRunMode(u8 *fp, s32 mode);
extern void marioChgMotSub(s32 mot, s32 arg);
void func_80176dd4(u8 *mp);

#define SLIT_EXIT_SUB(mp) do { \
    *(f32 *)((mp) + 0x194) = func_80131ad4(); \
    if (*(f32 *)((mp) + 0x178) >= 180.0f) { \
        *(f32 *)((mp) + 0x180) = 0.0f; \
        *(f32 *)((mp) + 0x184) = 0.0f; \
    } else { \
        *(f32 *)((mp) + 0x180) = 180.0f; \
        *(f32 *)((mp) + 0x184) = 180.0f; \
    } \
    *(u32 *)(mp) &= ~0x00200000U; \
    *(u32 *)((mp) + 8) &= ~0x01000c00U; \
    marioPaperOff(); \
    mapResetPaperAmbColor(); \
    *(u32 *)((mp) + 8) &= ~4U; \
    func_801502bc(); \
    { \
        u8 *fp = fairyItemIdToPtr(0xdf); \
        *(u16 *)fp &= ~0x10U; \
        fairyEnterRunMode(fp, 2); \
    } \
    if (func_8012c0f8(&scale, func_80131ad4()) != 0) { \
        *(f32 *)((mp) + 0xbc) = *(f32 *)((mp) + 0xc4) = scale; \
        *(u32 *)(mp) |= 0x80000000U; \
    } \
} while (0)

void func_80176dd4(u8 *mp) {
    f32 scale;
    *(u32 *)(mp + 8) &= ~1U;
    *(u32 *)(mp + 0xc) &= ~0x00900010U;
    if (*(s32 *)(mp + 0x384) <= 2) {
        if (!(*(u32 *)(mp + 0x374) & 0x100U)) {
            *(u32 *)mp &= ~0x100U;
        }
        if (*(u32 *)(mp + 0x374) & 0x10000U) {
            *(u32 *)mp |= 0x10000U;
        }
        if (*(u32 *)(mp + 0x374) & 0x20000U) {
            *(u32 *)mp |= 0x20000U;
        }
        *(u32 *)(mp + 0x374) = 0;
    } else if (*(u16 *)(mp + 0x2c) == 0x4a) {
        *(u32 *)mp &= ~0x100U;
    }

    if ((*(u32 *)(mp + 0xc) & 0x00200000U) && *(u16 *)(mp + 0x2c) != 0x48) {
        *(u32 *)(mp + 0xc) &= ~0x00200000U;
        if (!(*(u32 *)mp & 0x00100000U) && (*(u32 *)(mp + 8) & 0x01000000U)) {
            SLIT_EXIT_SUB(mp);
        }
        marioChgMotSub(0x48, 0);
        *(u32 *)mp |= 0x10000000U;
        return;
    }

    {
        u16 mot = *(u16 *)(mp + 0x2c);
        if (mot == 0x12 || mot == 0 || mot == 1 || mot == 2 || mot == 0xc ||
            mot == 3 || mot == 7 || mot == 8 || mot == 6 ||
            (mot == 0x1f || mot == 0x20 || mot == 0x21)) {
            return;
        }
        if (!(*(u32 *)mp & 0x00100000U)) {
            if (*(u32 *)(mp + 8) & 0x01000000U) {
                SLIT_EXIT_SUB(mp);
            }
        } else {
            if ((mot == 0xa || mot == 0xb)) {
                return;
            }
            *(u32 *)mp &= ~0x00100000U;
            SLIT_EXIT_SUB(mp);
        }
    }
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern void func_8017723c(void);
extern const char lbl_80335f28[];
extern const char lbl_80335f5d[];
extern void marioChgPose(const char *);
extern void marioChgPaper(const char *);
void func_8017719c(void);

void func_8017719c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    func_8017723c();
    *(u32 *)(mp + 0xc) &= ~1U;
    *(u16 *)(mp + 0x2c) = 0x12;
    *(s32 *)(mp + 0x384) = 0xa;
    *(f32 *)(mp + 0x180) = 270.0f;
    *(f32 *)(mp + 0x184) = 270.0f;
    marioChgPose(lbl_80335f28);
    marioChgPaper(lbl_80335f28 + 4);
    *(u16 *)(mp + 0x37e) = 0;
    *(f32 *)(mp + 0x194) = 6.0f;
    *(u32 *)mp |= 0x00100000U;
    *(u32 *)(mp + 8) |= 0x01000000U;
}

typedef struct { u8 r, g, b, a; } SlitColor;
extern u8 lbl_805b2edb;
extern void mapSetPaperAmbColor(SlitColor);
extern void marioPaperOn(const char *);



#pragma dont_inline on
void func_8017723c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    *(s32 *)(mp + 0x36c) = 0;
    *(u16 *)(mp + 0x37e) = 0;
    *(u16 *)(mp + 0x37c) = 0;
    *(u16 *)(mp + 0x382) = 0;
    *(u32 *)mp &= ~0xf0000U;
    *(u32 *)(mp + 4) &= ~1U;
    *(u32 *)(mp + 8) |= 4U;
    *(u32 *)(mp + 8) |= 0x01000000U;
    if (*(s32 *)(mp + 0x260) == -1) {
        {
            u8 a = lbl_805b2edb;
            SlitColor col;
            col.r = 0xa8;
            col.g = 0xa8;
            col.b = 0xa8;
            col.a = a;
            mapSetPaperAmbColor(col);
        }
        marioPaperOn(lbl_80335f28 + 0xb);
    }
    if ((s32)*(u8 *)(mp + 0x38) == 2) {
        marioChgPose(lbl_80335f28 + 0x12);
    } else {
        marioChgPose(lbl_80335f28 + 0x17);
    }
    marioChgPaper(lbl_80335f28 + 0x1c);
    *(f32 *)(mp + 0x38c) = *(f32 *)(mp + 0x184);
}
#pragma dont_inline off

extern void func_80148c28(u8 *mp, s32 a, s32 b);
extern void fairyEnterRunModeAlt(u8 *fairy, s32 mode);
extern void spsndSFXOn_3D(const char *name, void *pos);
extern void fairySetAnim(u8 *fairy, const char *name);
extern f32 func_801504e8(f32 ang);
extern f32 marioGameGetSpeedScale(void);
extern s32 func_801487b0(void);
extern s32 func_80146570(void);
extern s32 marioChkKey(void);
extern s32 func_801513a4(void);
extern u32 hitGetAttr(void *hit);
extern s32 sysMsec2Frame(s32 msec);
extern void func_801510a4(f32 *ang, f32 *mag);
extern f32 compAngle(f32 a, f32 b);
extern void marioSetFallPara(void);
extern f32 func_80150688(f32 ang);
extern void marioChgMotCharAbility(void);
extern void marioChgMotSub(s32 a, s32 b);

static inline s32 slit_update_angle(void) {
    u8 *m = marioGetPtr();
    f32 target = func_8017889c();
    s32 done = 0;
    if (*(f32 *)(m + 0x180) == target) {
        done = 1;
    } else {
        *(f32 *)(m + 0x180) += 0.35f * (target - *(f32 *)(m + 0x180)) * marioGameGetSpeedScale();
        if (__fabsf(*(f32 *)(m + 0x180) - target) <= 1.0f) {
            *(f32 *)(m + 0x180) = target;
            done = 1;
        }
    }
    *(f32 *)(m + 0x184) = *(f32 *)(m + 0x180);
    return done;
}

extern const f32 lbl_805b2ec4;
void func_80177330(u8 *mp);
void func_80177330(u8 *mp) {
    u8 *fairy;
    f32 scaleOut;
    if (!*(f32 *)(mp + 0x168)) {
        *(u32 *)(mp + 0xc) &= ~0x00008000U;
    }
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        func_8017723c();
        *(s32 *)(mp + 0x384) = 0;
        *(f32 *)(mp + 0x50) = 0.0f;
    }
    fairy = fairyItemIdToPtr(0xdf);
    if ((*(u32 *)mp & 0x00100000U) && !(*(u32 *)mp & 0x00200000U) && !(*(u32 *)mp & 0x00000010U) &&
        !(*(u32 *)(mp + 4) & 0x00400000U)) {
        s32 st = *(s32 *)(mp + 0x384);
        if (st == 0x14 || st == 0x15) {
            func_80148c28(mp, 2, 0);
        }
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0:
            *(s32 *)(mp + 0x36c) = 0;
            *(s32 *)(mp + 0x384) = 2;
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
            func_801502bc();
            *(u32 *)(mp + 0x374) = (*(u32 *)mp & 0x00030000U) | (*(u32 *)mp & 0x00000100U);
            if (*(s32 *)(mp + 0x1c4) == 0) {
                *(u32 *)mp |= 0x00000100U;
            }
            *(u32 *)mp &= ~0x00030000U;
            fairyEnterRunModeAlt(fairy, 1);
            *(f32 *)(fairy + 0x6c) = 0.0f;
            spsndSFXOn_3D(lbl_80335f28 + 0x24, mp + 0x5c);
            break;
        case 2:
            if (((s32 (*)(void))func_80126c98)() == 0) {
                break;
            }
            *(u32 *)mp |= 0x00100000U;
            *(s32 *)(mp + 0x384) = 4;
            *(f32 *)(mp + 0x194) = 6.0f;
            *(f32 *)(mp + 0x180) = 270.0f;
            *(f32 *)(mp + 0x184) = 270.0f;
            *(u32 *)(mp + 8) |= 1U;
            fairySetAnim(fairy, lbl_80335f28 + 0x35);
            *(u16 *)fairy |= 0x10U;
            fairyEnterRunMode(fairy, 2);
            *(f32 *)(mp + 0x148) = 0.0f;
            if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                marioChgPose(lbl_80335f5d);
            }
            marioChgPaper(lbl_80335f28 + 4);
        case 4:
            *(s32 *)(mp + 0x384) = 10;
            *(s16 *)(mp + 0x37e) = 0;
            if (!(*(u32 *)(mp + 0x374) & 0x00000100U)) {
                *(u32 *)mp &= ~0x00000100U;
            }
            if (*(u32 *)(mp + 0x374) & 0x00010000U) {
                *(u32 *)mp |= 0x00010000U;
            }
            if (*(u32 *)(mp + 0x374) & 0x00020000U) {
                *(u32 *)mp |= 0x00020000U;
            }
            *(volatile u32 *)(mp + 0x374) = 0;
            if (*(volatile f32 *)(mp + 0x4c) != *(volatile const f32 *)&lbl_805b2ec4) {
                    if (!(*(u32 *)(mp + 0xc) & 0x00008000U) && !(*(u32 *)(mp + 4) & 0x00400000U)) {
                        marioChgPose(lbl_80335f28 + 0x39);
                    }
                    marioChgPaper(lbl_80335f28 + 0x3d);
                    if (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) <= 180.0f) {
                        *(s16 *)(mp + 0x382) = 1;
                    } else {
                        *(s16 *)(mp + 0x382) = 2;
                    }
                    slit_update_angle();
                    *(u32 *)(mp + 8) &= ~1U;
                    break;
            }
        case 10:
            if (slit_update_angle() != 0) {
                *(u32 *)(mp + 8) |= 1U;
            }
            if (func_801487b0() != 0) {
                *(u32 *)(mp + 0xc) |= 0x00800000U;
                func_8017684c();
                break;
            }
            if (*(u32 *)(mp + 4) & 0x00400000U) {
                *(f32 *)(mp + 0x148) = 0.0f;
                *(f32 *)(mp + 0x3d0) = 0.0f;
                break;
            }
            if (func_80146570() != 0) {
                *(s32 *)(mp + 0x384) = 0x14;
                *(f32 *)(mp + 0x180) = func_8017889c();
                *(s32 *)(mp + 0x384) = 10;
                *(u32 *)(mp + 8) &= ~1U;
                return;
            }
            if (!*(f32 *)(mp + 0x168)) {
                *(f32 *)(mp + 0x148) = 0.0f;
                *(f32 *)(mp + 0x3d0) = 0.0f;
                if (*(s32 *)(mp + 0x36c) == 0) {
                    marioChgPose(lbl_80335f28);
                    marioChgPaper(lbl_80335f28 + 4);
                }
                break;
            }
            *(f32 *)(mp + 0x148) = *(f32 *)(marioGetPtr() + 0x148);
            if (!(*(u32 *)(mp + 0xc) & 0x00008000U)) {
                marioChgPose(lbl_80335f28 + 0x39);
            }
            {
                f32 a = func_801504e8(*(f32 *)(mp + 0x16c) - *(f32 *)(mp + 0x170));
                if ((a >= 315.0f || a <= 45.0f) || (a >= 135.0f && a <= 225.0f)) {
                    marioChgPaper(lbl_80335f28 + 0x45);
                } else {
                    marioChgPaper(lbl_80335f28 + 0x3d);
                    if (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) <= 180.0f) {
                        *(f32 *)(mp + 0x38c) = 180.0f;
                        *(s16 *)(mp + 0x382) = 1;
                    } else {
                        *(s16 *)(mp + 0x382) = 2;
                        *(f32 *)(mp + 0x38c) = 0.0f;
                    }
                }
            }
            *(s32 *)(mp + 0x384) = 0x14;
            *(u32 *)(mp + 8) &= ~1U;
            break;
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0x14:
            slit_update_angle();
            if (*(s16 *)(mp + 0x37c) > 0) {
                *(s16 *)(mp + 0x37c) = 0;
                marioChgPaper(lbl_80335f28 + 0x3d);
                *(f32 *)(mp + 0x180) = func_8017889c();
            }
            if (func_801487b0() != 0) {
                *(u32 *)(mp + 0xc) |= 0x00800000U;
                func_8017684c();
                break;
            }
            if (!(*(u32 *)mp & 0x00030000U)) {
                func_80146570();
            }
            if (marioChkKey() != 0) {
                if (!*(f32 *)(mp + 0x168)) {
                    *(f32 *)(mp + 0x148) = 0.0f;
                    *(f32 *)(mp + 0x3d0) = 0.0f;
                    *(s16 *)(mp + 0x37e) += 1;
                    if (*(s16 *)(mp + 0x37e) >= 6) {
                        *(s32 *)(mp + 0x384) = 4;
                    }
                    break;
                }
                *(s16 *)(mp + 0x37e) = 0;
                if (!(*(u32 *)(mp + 0xc) & 0x00008000U)) {
                    marioChgPose(func_801513a4() != 0 ? (lbl_80335f28 + 0x4d) : (lbl_80335f28 + 0x39));
                }
                *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x16c);
                *(f32 *)(mp + 0x148) = *(f32 *)(marioGetPtr() + 0x148);
            }
            {
                f32 a = func_801504e8(*(f32 *)(mp + 0x16c) - *(f32 *)(mp + 0x170));
                if ((a >= 315.0f || a <= 45.0f) || (a >= 135.0f && a <= 225.0f)) {
                    marioChgPaper(lbl_80335f28 + 0x45);
                    *(s16 *)(mp + 0x37e) = 6;
                    *(s16 *)(mp + 0x382) = 0;
                    *(f32 *)(mp + 0x180) = (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) <= 180.0f) ? 260.0f : 280.0f;
                    break;
                }
            }
            marioChgPaper(lbl_80335f28 + 0x3d);
            {
                f32 ang = func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170));
                if (*(s16 *)(mp + 0x382) == 0) {
                    *(s16 *)(mp + 0x382) = (s16)((ang >= 180.0f) ? 2 : 1);
                }
                if (*(s16 *)(mp + 0x382) == 1) {
                    if (ang >= 180.0f) {
                        marioChgPaper(lbl_80335f28 + 0x51);
                        *(s16 *)(mp + 0x37c) = 6;
                        *(s32 *)(mp + 0x384) = 0x15;
                        *(s16 *)(mp + 0x382) = 2;
                        *(f32 *)(mp + 0x148) = *(f32 *)(marioGetPtr() + 0x148);
                        *(f32 *)(mp + 0x38c) = 0.0f;
                        *(f32 *)(mp + 0x3c8) = *(f32 *)(mp + 0x178);
                        *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x178);
                    }
                } else if (*(s16 *)(mp + 0x382) == 2) {
                    if (ang <= 180.0f) {
                        marioChgPaper(lbl_80335f28 + 0x51);
                        *(s16 *)(mp + 0x37c) = 6;
                        *(s32 *)(mp + 0x384) = 0x15;
                        *(s16 *)(mp + 0x382) = 1;
                        *(f32 *)(mp + 0x148) = *(f32 *)(marioGetPtr() + 0x148);
                        *(f32 *)(mp + 0x38c) = 180.0f;
                        *(f32 *)(mp + 0x3c8) = *(f32 *)(mp + 0x178);
                        *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x178);
                    }
                }
            }
            break;
        case 0x15:
            if (func_801487b0() != 0) {
                *(u32 *)(mp + 0xc) |= 0x00800000U;
                func_8017684c();
                break;
            }
            if (!(*(u32 *)mp & 0x00030000U) && func_80146570() != 0) {
                marioChgPaper(lbl_80335f28 + 0x3d);
                *(s32 *)(mp + 0x384) = 0x14;
                *(f32 *)(mp + 0x180) = func_8017889c();
                break;
            }
            *(s16 *)(mp + 0x37c) -= 1;
            if (*(s16 *)(mp + 0x37c) <= 0) {
                marioChgPaper(lbl_80335f28 + 0x3d);
                *(s32 *)(mp + 0x384) = 0x14;
                *(f32 *)(mp + 0x180) = func_8017889c();
            }
            break;
    }

    if ((*(u32 *)mp & 0x00100000U) && *(s32 *)(mp + 0x384) < 0x6e) {
        if (*(void **)(mp + 0x1cc) != NULL) {
            if (*(s32 *)(mp + 0x1c4) != 0 && *(u16 *)(mp + 0x2c) == 0x12) {
                if (hitGetAttr(*(void **)(mp + 0x1cc)) & 0x10U) {
                    f32 a = func_801504e8(*(f32 *)(mp + 0x16c) - *(f32 *)(mp + 0x170));
                    if (a > 90.0f && a < 270.0f) {
                        *(f32 *)(mp + 0x370) = 180.0f;
                    } else {
                        *(f32 *)(mp + 0x370) = 0.0f;
                    }
                    s32 frames = sysMsec2Frame(50);
                    if (++*(s32 *)(mp + 0x36c) >= frames) {
                        *(f32 *)(mp + 0x178) = func_801504e8(*(f32 *)(mp + 0x370) + *(f32 *)(mp + 0x170));
                        *(s32 *)(mp + 0x36c) = 0;
                        if (func_80176a54(*(void **)(mp + 0x1cc), (const SlitVec3 *)(mp + 0x5c), *(f32 *)(mp + 0x178), *(f32 *)(mp + 0x174), 20.0f) != 0) {
                            *(s32 *)(mp + 0x384) = 0x50;
                        }
                    }
                } else {
                    *(s32 *)(mp + 0x36c) = 0;
                }
            }
        } else {
            s32 pushed = 0;
            if (*(s32 *)(mp + 0x1c4) != 0 && *(u16 *)(mp + 0x2c) == 0x12 && !(*(u32 *)mp & 0x00200000U)) {
                if (*(void **)(mp + 0x1f8) != NULL && (hitGetAttr(*(void **)(mp + 0x1f8)) & 0x10U)) {
                    f32 ang, mag;
                    func_801510a4(&ang, &mag);
                    if (__fabsf(compAngle(0.0f, ang)) < 5.0f) {
                        pushed = 1;
                        s32 frames = sysMsec2Frame(50);
                    if (++*(s32 *)(mp + 0x36c) >= frames) {
                            f32 dist = 10.0f + *(f32 *)(mp + 0x224);
                            *(s32 *)(mp + 0x36c) = 0;
                            *(f32 *)(mp + 0x370) = 0.0f;
                            *(f32 *)(mp + 0x178) = 0.0f;
                            if (func_80176a54(*(void **)(mp + 0x1f8), (const SlitVec3 *)(mp + 0x5c), 0.0f, 0.0f, dist) != 0) {
                                *(s32 *)(mp + 0x384) = 0x5a;
                            }
                        }
                    }
                }
                if (pushed == 0 && *(void **)(mp + 0x1f4) != NULL && (hitGetAttr(*(void **)(mp + 0x1f4)) & 0x10U)) {
                    f32 ang, mag;
                    func_801510a4(&ang, &mag);
                    if (__fabsf(compAngle(0.0f, ang)) > 175.0f) {
                        pushed = 1;
                        s32 frames = sysMsec2Frame(50);
                    if (++*(s32 *)(mp + 0x36c) >= frames) {
                            f32 dist = 10.0f + *(f32 *)(mp + 0x228);
                            *(s32 *)(mp + 0x36c) = 0;
                            *(f32 *)(mp + 0x370) = 180.0f;
                            *(f32 *)(mp + 0x178) = 180.0f;
                            if (func_80176a54(*(void **)(mp + 0x1f4), (const SlitVec3 *)(mp + 0x5c), 180.0f, 180.0f, dist) != 0) {
                                *(s32 *)(mp + 0x384) = 0x5a;
                            }
                        }
                    }
                }
            }
            if ((*(s32 *)(mp + 0x384) < 0x64 || *(s32 *)(mp + 0x384) > 0x68) &&
                *(void **)(mp + 0x1c4) != NULL && (hitGetAttr(*(void **)(mp + 0x1c4)) & 0x10U)) {
                *(s32 *)(mp + 0x36c) += 3;
                marioChgPaper(lbl_80335f28 + 0x58);
                if (*(s32 *)(mp + 0x36c) >= 15 && *(u16 *)(mp + 0x2c) == 0x12) {
                    *(s32 *)(mp + 0x384) = 0x64;
                }
            } else if (pushed == 0) {
                *(s32 *)(mp + 0x36c) -= 1;
                if (*(s32 *)(mp + 0x36c) < 0) {
                    *(s32 *)(mp + 0x36c) = 0;
                }
            }
        }
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0x50:
            *(u32 *)mp |= 0x10000000U;
            if (0.0f == *(f32 *)(mp + 0x370)) {
                marioChgPaper(lbl_80335f28 + 0x60);
            } else {
                marioChgPaper(lbl_80335f28 + 0x68);
            }
            *(f32 *)(mp + 0x388) = 20.0f;
            *(s32 *)(mp + 0x384) = 0x51;
            *(u32 *)mp |= 0x00000400U;
            *(u32 *)mp |= 0x00200000U;
            *(f32 *)(mp + 0x148) = (2.0f * *(f32 *)(mp + 0x194)) / 20.0f;
            break;
        case 0x51:
            *(f32 *)(mp + 0x388) -= 1.0f;
            if (*(f32 *)(mp + 0x388) <= 0.0f) {
                *(s32 *)(mp + 0x384) = 0x52;
            }
            break;
        case 0x52:
            *(u32 *)mp &= ~0x00000400U;
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)mp &= ~0x10000000U;
            *(s32 *)(mp + 0x384) = 0x14;
            break;
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0x5a: {
            f32 dist;
            *(u32 *)mp |= 0x10000000U;
            *(u32 *)(mp + 8) &= ~1U;
            if (0.0f == *(f32 *)(mp + 0x370)) {
                marioChgPaper(lbl_80335f28 + 0x60);
                dist = *(f32 *)(mp + 0x224);
            } else {
                marioChgPaper(lbl_80335f28 + 0x68);
                dist = *(f32 *)(mp + 0x228);
            }
            *(f32 *)(mp + 0x388) = 30.0f;
            {
                f32 spd = (2.0f * func_80131ad4() + dist) / *(f32 *)(mp + 0x388);
                *(u32 *)mp |= 0x00000400U;
                *(s32 *)(mp + 0x384) += 1;
                *(u32 *)mp |= 0x00200000U;
                *(f32 *)(mp + 0x378) = spd;
                *(f32 *)(mp + 0x148) = spd;
            }
            break;
        }
        case 0x5b:
            *(f32 *)(mp + 0x148) = *(f32 *)(mp + 0x378) * marioGameGetSpeedScale();
            *(f32 *)(mp + 0x388) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x388) <= 0.0f) {
                *(s32 *)(mp + 0x384) += 1;
            }
            break;
        case 0x5c:
            *(u32 *)mp &= ~0x00000400U;
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)mp &= ~0x10000000U;
            *(s32 *)(mp + 0x384) = 0x14;
            break;
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0x64:
            *(u32 *)mp |= 0x10000000U;
            marioChgPaper(lbl_80335f28 + 0x58);
            *(f32 *)(mp + 0x388) = (f32)sysMsec2Frame(500);
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(s32 *)(mp + 0x384) = 0x65;
            {
                u8 *m = marioGetPtr();
                *(s32 *)(m + 0x338) = 1;
                *(f32 *)(m + 0x33c) = *(f32 *)(m + 0x5c);
                *(f32 *)(m + 0x340) = *(f32 *)(m + 0x60);
                *(f32 *)(m + 0x344) = *(f32 *)(m + 0x64);
            }
        case 0x65:
            *(s32 *)(mp + 0x384) = 0x66;
            *(f32 *)(mp + 0x388) = 15.0f;
            *(u32 *)mp |= 0x00000100U;
            marioSetFallPara();
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x000a0000U;
        case 0x66:
            *(f32 *)(mp + 0x180) = (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) <= 180.0f) ? 260.0f : 280.0f;
            *(f32 *)(mp + 0x388) -= 1.0f;
            if (*(f32 *)(mp + 0x388) > 0.0f) {
                break;
            }
            *(s32 *)(mp + 0x384) = 0x67;
            *(u32 *)mp &= ~0x00000100U;
            *(u32 *)mp &= ~0x10000000U;
        case 0x67:
            if (*(s32 *)(mp + 0x1c4) == 0) {
                break;
            }
            *(u32 *)mp &= ~0x000f0000U;
            *(s32 *)(mp + 0x384) = 0x68;
        case 0x68:
            *(s32 *)(mp + 0x384) = 0x14;
            break;
    }

    switch (*(s32 *)(mp + 0x384)) {
        case 0x6e: {
            *(u32 *)(mp + 8) &= ~1U;
            *(u32 *)mp &= ~0x00300000U;
            *(f32 *)(mp + 0x194) = func_80131ad4();
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335f28 + 0x12);
            } else {
                marioChgPose(lbl_80335f28 + 0x17);
            }
            marioChgPaper(lbl_80335f28 + 0x70);
            *(s32 *)(mp + 0x384) = 0x6f;
            if (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) >= 180.0f) {
                *(f32 *)(mp + 0x180) = 0.0f;
                *(f32 *)(mp + 0x184) = 0.0f;
                *(f32 *)(mp + 0x178) = func_80150688(0.0f);
            } else {
                *(f32 *)(mp + 0x180) = 180.0f;
                *(f32 *)(mp + 0x184) = 180.0f;
                *(f32 *)(mp + 0x178) = func_80150688(180.0f);
            }
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(u16 *)fairy &= ~0x10U;
            fairyEnterRunModeAlt(fairy, 1);
            *(f32 *)(fairy + 0x6c) = 0.0f;
            if (func_8012c0f8(&scaleOut, func_80131ad4()) != 0) {
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = scaleOut;
                *(u32 *)mp |= 0x80000000U;
            }
            spsndSFXOn_3D(lbl_80335f28 + 0x78, mp + 0x5c);
            break;
        }
        case 0x6f:
            if (((s32 (*)(void))func_80126c98)() != 0) {
                *(s32 *)(mp + 0x384) = 0x70;
            }
            break;
        case 0x70:
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)(mp + 8) &= ~0x01000c00U;
            marioPaperOff();
            mapResetPaperAmbColor();
            *(u32 *)(mp + 8) &= ~4U;
            func_801502bc();
            if (*(u32 *)(mp + 0xc) & 0x00100000U) {
                *(u32 *)(mp + 0xc) &= ~0x00100000U;
                marioChgMot(0x47);
                *(u32 *)mp |= 0x10000000U;
            } else if (*(u32 *)(mp + 0xc) & 0x00200000U) {
                *(u32 *)(mp + 0xc) &= ~0x00200000U;
                marioChgMot(0x48);
                *(u32 *)mp |= 0x10000000U;
            } else if (*(u32 *)(mp + 0xc) & 0x00800000U) {
                *(u32 *)(mp + 0xc) &= ~0x00800000U;
                if (*(u32 *)(mp + 0x374) & 0x00020000U) {
                    *(u32 *)mp &= ~0x00000100U;
                    *(u32 *)mp |= 0x00020000U;
                    marioSetFallPara();
                    marioChgMot(0x4a);
                } else {
                    marioChgMotCharAbility();
                }
            } else if (*(u32 *)(mp + 0xc) & 0x00000010U) {
                *(u32 *)(mp + 0xc) &= ~0x00000010U;
                marioChgMot(0x13);
            } else {
                marioChgMotSub(0, 0);
            }
            fairyEnterRunMode(fairy, 2);
            break;
        case 0x78: {
            *(u32 *)(mp + 8) &= ~1U;
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)mp &= ~0x10000000U;
            *(u32 *)mp &= ~0x00000400U;
            *(u32 *)mp &= ~0x00100000U;
            *(f32 *)(mp + 0x194) = func_80131ad4();
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335f28 + 0x12);
            } else {
                marioChgPose(lbl_80335f28 + 0x17);
            }
            marioChgPaper(lbl_80335f28 + 0x70);
            *(s32 *)(mp + 0x384) = 0x79;
            if (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) >= 180.0f) {
                *(f32 *)(mp + 0x180) = 0.0f;
                *(f32 *)(mp + 0x184) = 0.0f;
                *(f32 *)(mp + 0x178) = func_80150688(0.0f);
            } else {
                *(f32 *)(mp + 0x180) = 180.0f;
                *(f32 *)(mp + 0x184) = 180.0f;
                *(f32 *)(mp + 0x178) = func_80150688(180.0f);
            }
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(u16 *)fairy &= ~0x10U;
            fairyEnterRunModeAlt(fairy, 1);
            *(f32 *)(fairy + 0x6c) = 0.0f;
            if (func_8012c0f8(&scaleOut, func_80131ad4()) != 0) {
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = scaleOut;
                *(u32 *)mp |= 0x80000000U;
            }
            spsndSFXOn_3D(lbl_80335f28 + 0x78, mp + 0x5c);
            break;
        }
        case 0x79:
            if (((s32 (*)(void))func_80126c98)() != 0) {
                *(s32 *)(mp + 0x384) = 0x7a;
            }
            break;
        case 0x7a:
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)(mp + 8) &= ~0x01000c00U;
            marioPaperOff();
            mapResetPaperAmbColor();
            *(u32 *)(mp + 8) &= ~4U;
            func_801502bc();
            marioChgMot(0);
            fairyEnterRunMode(fairy, 2);
            break;
        case 0x82: {
            *(u32 *)(mp + 8) &= ~1U;
            *(u32 *)mp &= ~0x00100000U;
            *(f32 *)(mp + 0x194) = func_80131ad4();
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335f28 + 0x12);
            } else {
                marioChgPose(lbl_80335f28 + 0x17);
            }
            marioChgPaper(lbl_80335f28 + 0x70);
            *(s32 *)(mp + 0x384) = 0x83;
            if (func_801504e8(*(f32 *)(mp + 0x178) - *(f32 *)(mp + 0x170)) >= 180.0f) {
                *(f32 *)(mp + 0x180) = 0.0f;
                *(f32 *)(mp + 0x184) = 0.0f;
                *(f32 *)(mp + 0x178) = func_80150688(0.0f);
            } else {
                *(f32 *)(mp + 0x180) = 180.0f;
                *(f32 *)(mp + 0x184) = 180.0f;
                *(f32 *)(mp + 0x178) = func_80150688(180.0f);
            }
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(u16 *)fairy &= ~0x10U;
            fairyEnterRunModeAlt(fairy, 1);
            *(f32 *)(fairy + 0x6c) = 0.0f;
            if (func_8012c0f8(&scaleOut, func_80131ad4()) != 0) {
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = scaleOut;
                *(u32 *)mp |= 0x80000000U;
            }
            spsndSFXOn_3D(lbl_80335f28 + 0x78, mp + 0x5c);
            break;
        }
        case 0x83:
            if (((s32 (*)(void))func_80126c98)() != 0) {
                *(s32 *)(mp + 0x384) = 0x84;
            }
            break;
        case 0x84:
            *(u32 *)mp &= ~0x00200000U;
            *(u32 *)mp &= ~0x00000400U;
            *(u32 *)(mp + 8) &= ~0x01000c00U;
            marioPaperOff();
            mapResetPaperAmbColor();
            *(u32 *)(mp + 8) &= ~4U;
            func_801502bc();
            marioChgMot(0);
            fairyEnterRunMode(fairy, 2);
            break;
    }
}
}

