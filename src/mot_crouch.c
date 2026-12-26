#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { f32 x, y, z; } CrouchVec;

extern u8 *marioGetPtr(void);
extern f32 func_80131c24(void);
extern f32 func_801318bc(void);
extern f32 func_801317a0(void);
extern void func_8023b38c(u32, s32);
extern f32 PSVECDotProduct(const void *, const void *);
extern void PSVECScale(const void *, void *, f32);
extern void PSVECAdd(const void *, const void *, void *);
extern s32 func_80133000(void *, void *, void *, void *, f32 *);
extern void marioChgMot(s32);
extern s32 func_80151694(void);
extern void marioChgPose(const char *);
extern f32 func_80150688(f32);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(u8 *, s32, s32);
extern s32 func_801515a4(void);
extern s32 func_80148928(void);
extern void func_80173c98(void);
extern void func_80144ebc(void *);
extern void marioSetFallPara(void);
extern f32 marioGameGetSpeedScale(void);
extern void marioChgPoseTime(const char *, s32);
extern u8 *caseCheckHitObj(void *);
extern void marioChgMot2(s32);

extern u32 hitGetAttr(void *);
extern const char *mobjGetModelName(void *);
extern s32 strcmp(const char *, const char *);
extern s32 pouchCheckPixlSelected(s32);
extern u32 spsndSFXOn_3D(const char *, void *);
extern const char lbl_80333268[];

void func_80119ac0(u8 *mp);
void func_8011a2fc(u8 *mp);
void func_8011a430(u8 *mp);
void func_8011a710(u8 *mp);
s32 func_8011a76c(void);

void func_80119ac0(u8 *mp) {
    f32 h = func_801318bc();
    f32 halfW = 0.5f * func_801317a0();
    f32 bestDist;
    f32 bestDot;
    s32 i;
    CrouchVec start, dir, hitPos, hitNrm, basePos, tmp;
    f32 dist;

    bestDot = 10000.0f;
    bestDist = 10000.0f;
    for (i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                start.x = *(f32 *)(mp + 0x5c);
                start.y = *(f32 *)(mp + 0x60);
                start.z = *(f32 *)(mp + 0x64);
                break;
            case 1:
                PSVECScale(mp + 0x1364, &tmp, halfW);
                PSVECAdd(mp + 0x5c, &tmp, &start);
                break;
            case 2:
                PSVECScale(mp + 0x1364, &tmp, -halfW);
                PSVECAdd(mp + 0x5c, &tmp, &start);
                break;
        }
        dir.x = *(f32 *)(mp + 0x1370);
        dir.y = *(f32 *)(mp + 0x1374);
        dir.z = *(f32 *)(mp + 0x1378);
        dist = 1000.0f;
        if (func_80133000(&start, &dir, &hitPos, &hitNrm, &dist) != 0 && dist < bestDist) {
            bestDot = PSVECDotProduct(mp + 0x1370, &hitPos);
            bestDist = dist;
        }
    }
    *(f32 *)(mp + 0x37c) = bestDot;

    PSVECScale(mp + 0x1370, &tmp, h);
    PSVECAdd(mp + 0x5c, &tmp, &basePos);
    bestDist = 10000.0f;
    bestDot = -10000.0f;
    for (i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                start = basePos;
                break;
            case 1:
                PSVECScale(mp + 0x1364, &tmp, halfW);
                PSVECAdd(&basePos, &tmp, &start);
                break;
            case 2:
                PSVECScale(mp + 0x1364, &tmp, -halfW);
                PSVECAdd(&basePos, &tmp, &start);
                break;
        }
        PSVECScale(mp + 0x1370, &dir, -1.0f);
        dist = 1000.0f;
        if (func_80133000(&start, &dir, &hitPos, &hitNrm, &dist) != 0 && dist < bestDist) {
            bestDot = PSVECDotProduct(mp + 0x1370, &hitPos);
            bestDist = dist;
        }
    }
    *(f32 *)(mp + 0x380) = bestDot;
}

static inline void crouchJumpSfx(void) {
    u8 *mp = marioGetPtr();
    if (pouchCheckPixlSelected(0xe5) != 0) {
        spsndSFXOn_3D(lbl_80333268 + 0x4d, mp + 0x5c);
    } else {
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                spsndSFXOn_3D(lbl_80333268 + 0x5f, mp + 0x5c);
                break;
            case 1:
                spsndSFXOn_3D(lbl_80333268 + 0x71, mp + 0x5c);
                break;
            case 2:
                spsndSFXOn_3D(lbl_80333268 + 0x83, mp + 0x5c);
                break;
            case 3:
                spsndSFXOn_3D(lbl_80333268 + 0x71, mp + 0x5c);
                break;
        }
    }
}

void func_80119d6c(u8 *mp);

void func_80119d6c(u8 *mp) {
    s32 canStand = 0;
    if (!(*(u32 *)mp & 0x00020000U)) {
        if (!marioKeyOffChk() || !marioCtrlOffChk()) {
            if (!(*(u32 *)mp & 0x10U)) {
                func_80148c28(mp, (func_801513a4() != 0) + 1, *(f32 *)(mp + 0x50) > 0.0f);
            }
        }
    }
    if (*(void **)(mp + 0x1c4) != 0) {
        if (!(hitGetAttr(*(void **)(mp + 0x1c4)) & 0x204U) && 0.0f == *(f32 *)(mp + 0x50) && func_801515a4() != 0) {
            if ((s32)*(u8 *)(mp + 0x38) == 3 && func_80148928() != 0) {
                *(u32 *)(mp + 0xc) |= 0x40U;
                return;
            }
            if (*(u32 *)(mp + 4) & 0x100U) {
                marioChgMot(0x45);
                return;
            }
            func_80173c98();
            if ((s32)*(u8 *)(mp + 0x38) == 1) {
                marioChgPose(lbl_80333268 + 0x48);
            }
            crouchJumpSfx();
            *(u32 *)(mp + 0xc) |= 0x00080000U;
            *(f32 *)(mp + 0xd4) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0xd8) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0xdc) = *(f32 *)(mp + 0x64);
        }
    } else if (*(s32 *)(mp + 0x3b0) != 0 && func_801515a4() != 0) {
        if ((s32)*(u8 *)(mp + 0x38) == 3 && func_80148928() != 0) {
            *(u32 *)(mp + 0xc) |= 0x40U;
            return;
        }
        if (*(u32 *)(mp + 4) & 0x100U) {
            marioChgMot(0x45);
            return;
        }
        func_80173c98();
        crouchJumpSfx();
        if ((s32)*(u8 *)(mp + 0x38) == 1) {
            marioChgPose(lbl_80333268 + 0x48);
        }
        *(u32 *)(mp + 0xc) |= 0x00080000U;
    }

    if (*(u32 *)mp & 0x00030000U) {
        if (*(s32 *)(mp + 0x1d4) != 0) {
            func_80144ebc(mp + 0xcd8);
            if (*(f32 *)(mp + 0xcf4) >= 0.0f) {
                marioSetFallPara();
                *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
            }
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            if (*(f32 *)(mp + 0x50) <= 3.0f) {
                *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x178);
                *(f32 *)(mp + 0x3c8) = *(f32 *)(mp + 0x178);
                *(f32 *)(mp + 0x3d0) = 0.0f;
            }
        }
        *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
    } else if (*(void **)(mp + 0x1c4) != 0 && strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x48) == 0) {
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            marioChgPoseTime(lbl_80333268 + 0x95, 6);
        } else {
            marioChgPoseTime(lbl_80333268 + 0x95, 5);
        }
    }

    if (*(void **)(mp + 0x1c4) != 0) {
        u8 *ce = caseCheckHitObj(*(void **)(mp + 0x1c4));
        if (ce != 0 && *(s32 *)(ce + 4) == 3 && ((*(u32 *)(mp + 4) & 0x4000U) || !(*(u16 *)ce & 0x40U))) {
            canStand = 1;
        }
    }

    if (func_80151694() == 0 || (canStand != 0 && *(s8 *)(mp + 0x317) > 0x3c)) {
        f32 h = func_80131c24();
        if (__fabsf(*(f32 *)(mp + 0x37c) - *(f32 *)(mp + 0x380)) < h) {
            marioChgMot(0);
            return;
        }
        {
            f32 dot = PSVECDotProduct(mp + 0x1370, mp + 0x5c);
            if (!(__fabsf(*(f32 *)(mp + 0x37c) - *(f32 *)(mp + 0xc0) * (*(f32 *)(mp + 0x198) + dot)) <
                  *(f32 *)(mp + 0xc0) * (h - *(f32 *)(mp + 0x198)))) {
                if (*(u32 *)mp & 0x00010000U) {
                    marioChgMot2(3);
                    marioChgPose(lbl_80333268 + 0x99);
                } else if (*(u32 *)mp & 0x00020000U) {
                    marioChgMot2(0xa);
                    marioChgPose(lbl_80333268 + 0x9e);
                } else if (!*(f32 *)(mp + 0x168) && !*(f32 *)(mp + 0x148)) {
                    marioChgMot(0);
                } else {
                    marioChgMot(1);
                }
            }
        }
    }
}

void func_8011a2fc(u8 *mp) {
    f32 h = func_80131c24();
    f32 dot = PSVECDotProduct(mp + 0x1370, mp + 0x5c);
    if (__fabsf(*(f32 *)(mp + 0x37c) - *(f32 *)(mp + 0xc0) * (*(f32 *)(mp + 0x198) + dot)) >=
        *(f32 *)(mp + 0xc0) * (h - *(f32 *)(mp + 0x198))) {
        if (!*(f32 *)(mp + 0x168) && !*(f32 *)(mp + 0x148)) {
            marioChgMot(0);
        } else {
            marioChgMot(1);
        }
        return;
    }
    if (func_80151694() != 0) {
        *(s32 *)(mp + 0x3c) = 0xa;
        marioChgPose(lbl_80333268 + 0x95);
        return;
    }
    if (*(f32 *)(mp + 0x168)) {
        marioChgPose(lbl_80333268 + 0x33);
    } else {
        marioChgPose(lbl_80333268 + 0x2f);
    }
    *(f32 *)(mp + 0x148) = 0.0f;
    *(f32 *)(mp + 0x134) = -*(f32 *)(mp + 0x14c);
    if (*(f32 *)(mp + 0x168)) {
        *(f32 *)(mp + 0x184) = func_80150688(*(f32 *)(mp + 0x16c));
    }
}

void func_8011a430(u8 *mp) {
    u8 *hit;
    s32 canSlide;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0xf0000U;
        *(u32 *)(mp + 4) &= ~1U;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0xa;
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                *(f32 *)(mp + 0x198) = 24.0f;
                break;
            case 1:
                *(f32 *)(mp + 0x198) = 37.0f;
                break;
            case 2:
                *(f32 *)(mp + 0x198) = 48.0f;
                break;
            case 3:
                *(f32 *)(mp + 0x198) = 33.0f;
                break;
        }
        if (*(u32 *)mp & 0x02000000U) {
            *(f32 *)(mp + 0x198) = 0.4f * *(f32 *)(mp + 0x198);
        }
        marioChgPose(lbl_80333268 + 0x95);
        *(u32 *)(mp + 0x368) = 0xffffffffU;
    }
    if (*(u32 *)mp & 0x10U) {
        return;
    }
    func_80119ac0(mp);
    switch (*(s32 *)(mp + 0x3c)) {
        case 0xa:
            func_80119d6c(mp);
            break;
        case 0x14:
            func_8011a2fc(mp);
            break;
    }
    hit = *(u8 **)(mp + 0x1c4);
    if (hit == 0) {
        canSlide = 0;
    } else {
        u32 attr = hitGetAttr(hit);
        if (attr & 0x00100000U) {
            canSlide = 0;
        } else if ((attr & 0x80000000U) && strcmp(mobjGetModelName(*(void **)(hit + 0x100)), lbl_80333268 + 0x15) == 0) {
            canSlide = 0;
        } else {
            canSlide = pouchCheckPixlSelected(0xe5) == 0;
        }
    }
    if (canSlide != 0) {
        if (*(f32 *)(mp + 0x148) > 1.5f) {
            *(f32 *)(mp + 0x44) += 1.0f;
            if ((s32)*(f32 *)(mp + 0x44) % 10 == 1) {
                const char *sfx;
                switch (*(s8 *)(mp + 0x38)) {
                    case 0:
                        sfx = lbl_80333268 + 0xa3;
                        break;
                    case 1:
                        sfx = lbl_80333268 + 0xb6;
                        break;
                    case 2:
                        sfx = lbl_80333268 + 0xc9;
                        break;
                    case 3:
                        sfx = lbl_80333268 + 0xdc;
                        break;
                }
                *(u32 *)(mp + 0x368) = spsndSFXOn_3D(sfx, mp + 0x5c);
            }
        } else {
            if (*(u32 *)(mp + 0x368) != 0xffffffffU) {
                func_8023b38c(*(u32 *)(mp + 0x368), 0x64);
                *(u32 *)(mp + 0x368) = 0xffffffffU;
            }
        }
    } else {
        if (*(u32 *)(mp + 0x368) != 0xffffffffU) {
            func_8023b38c(*(u32 *)(mp + 0x368), 0x64);
        }
        *(u32 *)(mp + 0x368) = 0xffffffffU;
        *(f32 *)(mp + 0x44) = 0.0f;
    }
}

void func_8011a710(u8 *mp) {
    if (!(*(u32 *)(mp + 0xc) & 1U)) {
        *(f32 *)(mp + 0x198) = func_80131c24();
        if (*(u32 *)(mp + 0x368) != 0xffffffffU) {
            func_8023b38c(*(u32 *)(mp + 0x368), 0x64);
        }
        *(u32 *)(mp + 0x368) = 0xffffffffU;
    }
}

s32 func_8011a76c(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 4) {
        return 0;
    }
    return (*(s32 *)(mp + 0x3c) == 0x14) + 1;
}

#ifdef __cplusplus
}
#endif
