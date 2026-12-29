#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MotJumpVec {
    f32 x;
    f32 y;
    f32 z;
} MotJumpVec;

extern f32 lbl_80428430[];
extern f32 lbl_80428458[];
extern const char* lbl_804284d8[][4];

extern u8* marioGetPtr(void);
extern void func_80131488(void);
extern void marioSetJumpPara(void);
extern f32 func_80118f80(void);
extern void func_80144bbc(f32 a, f32 b, f32 c, f32 d);
extern s32 irand(s32 max);
extern s32 pouchCheckPixlSelected(s32 id);
extern s32 spsndSFXOn_3D(const char* name, MotJumpVec* pos);
extern void spsndSFXOff(s32 id);
extern void marioClearJumpPara(void* p);
extern f32 PSVECDotProduct(MotJumpVec* a, MotJumpVec* b);
extern f32 marioGameGetSpeedScale(void);
extern void PSVECScale(MotJumpVec* src, MotJumpVec* dst, f32 scale);
extern void PSVECAdd(MotJumpVec* a, MotJumpVec* b, MotJumpVec* out);
extern void marioApplyGravity(MotJumpVec* in, MotJumpVec* out);
extern void func_801765a4(void);
extern void marioChgMot2(s32 mot);
extern void func_801129a0(void);

void func_80173c98(void);
void func_80174774(u8* mp);
s32 func_80174880(void);
void func_80174fdc(u8* mp);
void func_801750fc(void);
void func_8017547c(u8* mp);
void func_801754b8(u8* mp);
void func_80175604(u8* mp);
void func_80175884(u8* mp);

void func_80173c98(void) {
    u8* mp = marioGetPtr();
    *(u32*)(mp + 0x0) &= ~0x20000U;
    *(u32*)(mp + 0x0) |= 0x10000U;
    *(u32*)(mp + 0x4) &= ~1U;
    *(f32*)(mp + 0x50) = 0.0f;
    *(f32*)(mp + 0x54) = 0.0f;
    *(u32*)(mp + 0x1c8) = *(u32*)(mp + 0x1c4);
    func_80131488();
    marioSetJumpPara();
    *(f32*)(mp + 0xf8) = *(f32*)(mp + 0x5c);
    *(f32*)(mp + 0xfc) = *(f32*)(mp + 0x60);
    *(f32*)(mp + 0x100) = *(f32*)(mp + 0x64);
    *(f32*)(mp + 0x160) = *(f32*)(mp + 0x148);
    if (*(u16*)(mp + 0x2c) == 4) {
        *(f32*)(mp + 0x160) = func_80118f80();
    }
}

void func_80174774(u8* mp) {
    s32 st = *(s32*)(mp + 0x3c);
    if (st == 6 || st == 8) {
        f32 a, b, c;
        if (*(f32*)(mp + 0xcf4) > 0.0f) {
            *(f32*)(mp + 0xcf4) *= 0.5f;
        }
        a = (*(s32*)(marioGetPtr() + 0x368) != 0) ? lbl_80428458[5] : lbl_80428430[5];
        b = (*(s32*)(marioGetPtr() + 0x368) != 0) ? lbl_80428458[6] : lbl_80428430[6];
        c = (*(s32*)(marioGetPtr() + 0x368) != 0) ? lbl_80428458[7] : lbl_80428430[7];
        func_80144bbc(*(f32*)(mp + 0xcf4), a, b, c);
    }
}

s32 func_80174880(void) {
    u8* mp = marioGetPtr();
    if (*(u16*)(mp + 0x2c) != 7) {
        return 1;
    }
    if (*(s32*)(mp + 0x3c) == 6 || *(s32*)(mp + 0x3c) == 8) {
        return 0;
    }
    return 1;
}

void func_80174fdc(u8* mp) {
    *(u32*)(mp + 0x4) &= ~0x10000000U;
}

#pragma dont_inline on
void func_801750fc(void) {
    u8* mp = marioGetPtr();
    s32 r = irand(10000);
    if (pouchCheckPixlSelected(0xe5) == 0) {
        s32 idx;
        if (r < 2500) {
            idx = 0;
        } else if (r < 5000) {
            idx = 1;
        } else if (r < 7500) {
            idx = 2;
        } else {
            idx = 3;
        }
        spsndSFXOn_3D(lbl_804284d8[*(s8*)(mp + 0x38)][idx], (MotJumpVec*)(mp + 0x5c));
    }
}
#pragma dont_inline off

void func_8017547c(u8* mp) {
    if (*(u16*)(mp + 0x2c) != 10) {
        *(u32*)(mp + 0x4) &= ~0x10U;
        *(u32*)(mp + 0x4) &= ~0x80U;
    }
    *(u32*)(mp + 0xc) &= ~0x10000U;
    *(u32*)(mp + 0x4) &= ~0x20000U;
    *(u32*)(mp + 0x4) &= ~0x02000000U;
}

void func_801754b8(u8* mp) {
    if (*(u32*)(mp + 0xc) & 1) {
        *(u32*)(mp + 0xc) &= ~1U;
        *(u32*)(mp + 0x0) |= 0x40080U;
        marioClearJumpPara(mp + 0xcd8);
        *(f32*)(mp + 0x44) = 3.0f;
        *(f32*)(mp + 0xcf4) = (*(f32*)(mp + 0x1ac) - PSVECDotProduct((MotJumpVec*)(mp + 0x1370), (MotJumpVec*)(mp + 0x5c))) / *(f32*)(mp + 0x44);
        *(s32*)(mp + 0x3c) = 0;
    }
    switch (*(s32*)(mp + 0x3c)) {
    case 0:
        MotJumpVec tmp;
        f32 scale = marioGameGetSpeedScale();
        PSVECScale((MotJumpVec*)(mp + 0x1370), &tmp, *(f32*)(mp + 0xcf4) * scale);
        PSVECAdd((MotJumpVec*)(mp + 0x5c), &tmp, (MotJumpVec*)(mp + 0x5c));
        *(f32*)(mp + 0x44) -= marioGameGetSpeedScale();
        if (*(f32*)(mp + 0x44) <= 0.0f) {
            tmp.x = PSVECDotProduct((MotJumpVec*)(mp + 0x1364), (MotJumpVec*)(mp + 0x5c));
            tmp.z = PSVECDotProduct((MotJumpVec*)(mp + 0x137c), (MotJumpVec*)(mp + 0x5c));
            tmp.y = *(f32*)(mp + 0x1ac);
            marioApplyGravity(&tmp, (MotJumpVec*)(mp + 0x5c));
            *(u32*)(mp + 0x0) &= ~0xc0U;
            *(u32*)(mp + 0x0) &= ~0x40000U;
            if (*(u32*)(mp + 0x0) & 0x00100000U) {
                func_801765a4();
            } else if (*(u32*)(mp + 0x8) & 0x01000000U) {
                marioChgMot2(0x12);
            } else {
                func_801129a0();
            }
        }
        break;
    }
}

void func_80175604(u8* mp) {
    *(u32*)(mp + 0x0) &= ~0x40040U;
    *(u32*)(mp + 0x0) &= ~0x80U;
}

void func_80175884(u8* mp) {
    if (*(u32*)(mp + 0x34c) != 0xffffffffU) {
        spsndSFXOff(*(s32*)(mp + 0x34c));
        *(s32*)(mp + 0x34c) = -1;
    }
    *(u32*)(mp + 0x4) &= ~0x10U;
    *(u32*)(mp + 0x4) &= ~0x80U;
}

extern const char lbl_80335c70[];

void func_80174fec(void);
void func_80174fec(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 0) & 0x40000000U) {
        spsndSFXOn_3D(lbl_80335c70 + 0x16f, (MotJumpVec *)(mp + 0x5c));
    } else if (pouchCheckPixlSelected(0xe5) != 0) {
        if (*(u16 *)(mp + 0x2c) != 9) {
            spsndSFXOn_3D(lbl_80335c70 + 0x180, (MotJumpVec *)(mp + 0x5c));
        }
    } else {
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                spsndSFXOn_3D(lbl_80335c70 + 0x192, (MotJumpVec *)(mp + 0x5c));
                break;
            case 1:
                spsndSFXOn_3D(lbl_80335c70 + 0x1a4, (MotJumpVec *)(mp + 0x5c));
                break;
            case 2:
                spsndSFXOn_3D(lbl_80335c70 + 0x1b6, (MotJumpVec *)(mp + 0x5c));
                break;
            case 3:
                spsndSFXOn_3D(lbl_80335c70 + 0x1c8, (MotJumpVec *)(mp + 0x5c));
                break;
        }
    }
}


extern const char lbl_80335c70[];
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(u8 *mp, s32 a, s32 b);
extern s32 func_8015157c(void);
extern u32 hitGetAttr(void *hit);
extern void func_8009ecc8(s32 type, f32 x, f32 y, f32 z);
extern void marioChgPose(const char *name);
extern f32 func_801444d0(void *p);
extern void func_80144ebc(void *p);
extern void func_801502b8(void);

static inline f32 jump_param_get(s32 idx) {
    return *(s32 *)(marioGetPtr() + 0x368) ? lbl_80428458[idx] : lbl_80428430[idx];
}

void func_80173d30(u8 *mp);
void func_80173d30(u8 *mp) {
    f32 spd, p0, p1, p2, p3;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        {
            u8 *m = marioGetPtr();
            *(u32 *)(m + 0x0) &= ~0x20000U;
            *(u32 *)(m + 0x0) |= 0x10000U;
            *(u32 *)(m + 0x4) &= ~1U;
            *(f32 *)(m + 0x50) = 0.0f;
            *(f32 *)(m + 0x54) = 0.0f;
            *(u32 *)(m + 0x1c8) = *(u32 *)(m + 0x1c4);
            func_80131488();
            marioSetJumpPara();
            *(f32 *)(m + 0xf8) = *(f32 *)(m + 0x5c);
            *(f32 *)(m + 0xfc) = *(f32 *)(m + 0x60);
            *(f32 *)(m + 0x100) = *(f32 *)(m + 0x64);
            *(f32 *)(m + 0x160) = *(f32 *)(m + 0x148);
            if (*(u16 *)(m + 0x2c) == 4) {
                *(f32 *)(m + 0x160) = func_80118f80();
            }
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x110) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(u32 *)(mp + 4) |= 0x20000000U;
        *(s32 *)(mp + 0x368) = 0;
    }
    spd = marioGameGetSpeedScale();
    if ((*(u32 *)mp & 0x00010000U) && (*(s32 *)(mp + 0x3c) >= 8 || *(f32 *)(mp + 0x110) >= 50.0f)) {
        if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(*(u32 *)mp & 0x10U)) {
            func_80148c28(mp, func_801513a4() != 0 ? 2 : 1, 1);
        }
    }
    switch (*(s32 *)(mp + 0x3c)) {
    case 0:
        *(f32 *)(mp + 0x44) += spd;
        if (*(f32 *)(mp + 0x44) >= 3.0f) {
            *(s32 *)(mp + 0x3c) = 4;
            p0 = jump_param_get(0);
            p1 = jump_param_get(1);
            p2 = jump_param_get(2);
            p3 = jump_param_get(3);
            if (!func_8015157c()) {
                p0 *= 0.5f;
                p1 *= 0.5f;
                *(f32 *)(mp + 0x380) = 50.0f;
                p2 *= 0.5f;
                p3 *= 0.5f;
            } else {
                spsndSFXOn_3D(lbl_80335c70, (MotJumpVec *)(mp + 0x5c));
                if (*(void **)(mp + 0x1c8) != NULL && (hitGetAttr(*(void **)(mp + 0x1c8)) & 0x00100000U)) {
                    const char *sfx;
                    func_8009ecc8(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
                    *(s32 *)(mp + 0x368) = 1;
                    p0 = jump_param_get(0);
                    p1 = jump_param_get(1);
                    p2 = jump_param_get(2);
                    p3 = jump_param_get(3);
                    switch (*(s8 *)(mp + 0x38)) {
                    case 0:
                        switch (irand(3)) {
                        case 0: sfx = lbl_80335c70 + 0x19; break;
                        case 1: sfx = lbl_80335c70 + 0x2d; break;
                        case 2: sfx = lbl_80335c70 + 0x41; break;
                        case 3: sfx = lbl_80335c70 + 0x55; break;
                        }
                        break;
                    case 1:
                        switch (irand(3)) {
                        case 0: sfx = lbl_80335c70 + 0x69; break;
                        case 1: sfx = lbl_80335c70 + 0x7d; break;
                        case 2: sfx = lbl_80335c70 + 0x91; break;
                        case 3: sfx = lbl_80335c70 + 0xa5; break;
                        }
                        break;
                    case 2:
                        switch (irand(3)) {
                        case 0: sfx = lbl_80335c70 + 0xb9; break;
                        case 1: sfx = lbl_80335c70 + 0xcd; break;
                        case 2: sfx = lbl_80335c70 + 0xe1; break;
                        case 3: sfx = lbl_80335c70 + 0xf5; break;
                        }
                        break;
                    case 3:
                        switch (irand(3)) {
                        case 0: sfx = lbl_80335c70 + 0x109; break;
                        case 1: sfx = lbl_80335c70 + 0x11d; break;
                        case 2: sfx = lbl_80335c70 + 0x131; break;
                        case 3: sfx = lbl_80335c70 + 0x145; break;
                        }
                        break;
                    }
                    spsndSFXOn_3D(sfx, (MotJumpVec *)(mp + 0x5c));
                }
            }
            func_80144bbc(p0, p1, p2, p3);
            if (*(s32 *)(mp + 0x3ac) == 3) {
                *(s32 *)(mp + 0x3ac) = 0;
            }
            if (*(s32 *)(mp + 0x3ac) != 1) {
                if (*(void **)(mp + 0x3a4) != NULL) {
                    *(s32 *)(mp + 0x3ac) = 2;
                    marioChgPose(lbl_80335c70 + 0x159);
                } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                    marioChgPose(lbl_80335c70 + 0x15d);
                } else {
                    marioChgPose(lbl_80335c70 + 0x161);
                }
            }
        }
        break;
    case 4:
        func_801444d0(mp + 0xcd8);
        *(f32 *)(mp + 0x60) += *(f32 *)(mp + 0xce0);
        *(f32 *)(mp + 0x110) = *(f32 *)(mp + 0xd08);
        func_80144ebc(mp + 0xcd8);
        if (*(f32 *)(mp + 0xcf8) < 0.0f) {
            *(s32 *)(mp + 0x3c) = 6;
        }
        break;
    case 6: {
        f32 dy = *(f32 *)(mp + 0xcf4) * spd;
        *(f32 *)(mp + 0x60) += dy;
        *(f32 *)(mp + 0x110) += dy;
        if (*(f32 *)(mp + 0x110) >= *(f32 *)(mp + 0x380) * jump_param_get(9)) {
            *(s32 *)(mp + 0x3c) = 8;
            *(f32 *)(mp + 0xce4) = *(f32 *)(mp + 0xcf4);
            *(f32 *)(mp + 0xce8) = 0.0f;
            *(f32 *)(mp + 0xcec) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0xcf0) = *(f32 *)(mp + 0x110);
        }
        if (*(f32 *)(mp + 0xcf4) <= 0.0f) {
            *(s32 *)(mp + 0x3c) = 8;
            *(f32 *)(mp + 0xce4) = *(f32 *)(mp + 0xcf4);
            *(f32 *)(mp + 0xce8) = 0.0f;
            *(f32 *)(mp + 0xcec) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0xcf0) = *(f32 *)(mp + 0x110);
        }
        break;
    }
    case 8: {
        s32 prevI = (s32)*(f32 *)(mp + 0xce8);
        s32 nextI;
        s32 steps;
        *(f32 *)(mp + 0xce8) += spd;
        nextI = (s32)*(f32 *)(mp + 0xce8);
        steps = nextI - prevI;
        while (steps != 0) {
            *(f32 *)(mp + 0xce4) += (-1.0f - *(f32 *)(mp + 0xce4)) * jump_param_get(8);
            *(f32 *)(mp + 0xcec) += *(f32 *)(mp + 0xce4);
            *(f32 *)(mp + 0xcf0) += *(f32 *)(mp + 0xce4);
            steps--;
            if (*(f32 *)(mp + 0xce4) <= 0.0f) {
                steps = 0;
            }
        }
        if (*(f32 *)(mp + 0xce4) > 0.0f) {
            f32 nextV = *(f32 *)(mp + 0xce4) + (-1.0f - *(f32 *)(mp + 0xce4)) * jump_param_get(8);
            f32 frac = nextV * (*(f32 *)(mp + 0xce8) - (f32)(s32)*(f32 *)(mp + 0xce8));
            *(f32 *)(mp + 0xcf4) = frac;
            *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0xcec) + frac;
            *(f32 *)(mp + 0x110) = *(f32 *)(mp + 0xcf0) + frac;
        } else {
            *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0xcec);
            *(f32 *)(mp + 0x110) = *(f32 *)(mp + 0xcf0);
            *(f32 *)(mp + 0xcf4) = -1.0f;
        }
        if (*(f32 *)(mp + 0xcf4) <= 0.0f) {
            if (*(void **)(mp + 0x3a4) != NULL) {
                marioChgPose(lbl_80335c70 + 0x166);
            } else if (*(s32 *)(mp + 0x3ac) != 3) {
                if (*(u32 *)(mp + 4) & 0x00800000U) {
                    marioChgPose(lbl_80335c70 + 0x15d);
                } else {
                    marioChgPose(lbl_80335c70 + 0x16a);
                }
            }
            func_801502b8();
            p0 = jump_param_get(4);
            p1 = jump_param_get(5);
            p2 = jump_param_get(6);
            p3 = jump_param_get(7);
            func_80144bbc(p0, p1, p2, p3);
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
            *(s32 *)(mp + 0x3c) = 20;
        }
        break;
    }
    case 20:
        *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
        if (*(f32 *)(mp + 0x44) <= 0.0f) {
            *(s32 *)(mp + 0x3c) = 30;
        }
        break;
    }
    *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern void *effNameToPtr(const char *);
extern void effSoftDelete(void *);
extern s32 spsndSFX_chk(s32);
extern void spsndSFXOff(s32);
extern const char lbl_80335c70[];
void func_80175b50(u8 *mp);

void func_80175b50(u8 *mp) {
    void *eff = effNameToPtr(lbl_80335c70 + 0x1f0);
    if (eff != NULL) {
        effSoftDelete(eff);
    }
    if (!(*(u32 *)(mp + 0xc) & 1U)) {
        if (spsndSFX_chk(*(s32 *)(mp + 0x368)) != 0) {
            spsndSFXOff(*(s32 *)(mp + 0x368));
        }
        *(s32 *)(mp + 0x368) = -1;
    }
    *(u32 *)mp &= ~0x100U;
}

extern void func_8012f418(void);
extern void func_8012f4c0(void);
extern void marioChgPose(const char *);
extern void func_801750fc(void);
extern void func_80174fec(void);
extern s32 func_801468c8(void);
extern s32 func_80148870(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(u8 *, s32, s32);
extern s32 func_80152028(void);
extern s32 func_80146cf0(void);
extern void marioDropCatch(void);
extern void *func_800c98d8(s32, s32);
extern void effSetName(void *, const char *);
extern void marioChgMot(s32);
extern void marioSetFallPara(void);
extern s32 func_80146570(void);
extern f32 func_80118f40(void);

void func_801751ac(u8 *mp);
void func_801751ac(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        u8 *m2;
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp |= 0x00080000U;
        *(u32 *)mp &= ~0x80U;
        *(f32 *)(mp + 0x44) = 2.0f;
        *(s32 *)(mp + 0x3c) = 0xa;
        m2 = marioGetPtr();
        *(u32 *)m2 &= ~0x00020000U;
        *(u32 *)m2 |= 0x00010000U;
        *(u32 *)(m2 + 4) &= ~1U;
        *(f32 *)(m2 + 0x50) = 0.0f;
        *(f32 *)(m2 + 0x54) = 0.0f;
        *(s32 *)(m2 + 0x1c8) = *(s32 *)(m2 + 0x1c4);
        func_80131488();
        marioSetJumpPara();
        *(f32 *)(m2 + 0xf8) = *(f32 *)(m2 + 0x5c);
        *(f32 *)(m2 + 0xfc) = *(f32 *)(m2 + 0x60);
        *(f32 *)(m2 + 0x100) = *(f32 *)(m2 + 0x64);
        *(f32 *)(m2 + 0x160) = *(f32 *)(m2 + 0x148);
        if (*(u16 *)(m2 + 0x2c) == 4) {
            *(f32 *)(m2 + 0x160) = func_80118f80();
        }
        if (*(u16 *)(mp + 0x2c) == 9) {
            if (*(s32 *)(mp + 0x14a0) > 0) {
                func_8012f418();
                *(u32 *)(mp + 8) &= ~0x00008000U;
            } else {
                func_8012f4c0();
            }
            if (*(s32 *)(mp + 0x3ac) == 4) {
                *(s32 *)(mp + 0x3ac) = 0;
            }
        }
        if (*(s32 *)(mp + 0x3a4) != 0) {
            *(s32 *)(mp + 0x3ac) = 2;
            marioChgPose(lbl_80335c70 + 0x159);
        } else if (*(s32 *)(mp + 0x3ac) != 3) {
            if (*(u32 *)(mp + 4) & 0x00800000U) {
                marioChgPose(lbl_80335c70 + 0x15d);
            } else {
                marioChgPose(lbl_80335c70 + 0x161);
            }
        }
        if (*(u16 *)(mp + 0x2c) == 9 && *(s32 *)(mp + 0x14a0) > 0) {
            func_801750fc();
        }
        if ((s32)*(u8 *)(mp + 0x38) != 2 || *(u16 *)(mp + 0x2e) != 0xe || *(u16 *)(mp + 0x2c) != 9) {
            func_80174fec();
        }
        if (*(f32 *)(mp + 0x50) == 0.0f && *(u16 *)(mp + 0x2e) != 0x11) {
            *(f32 *)(mp + 0xd4) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0xd8) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0xdc) = *(f32 *)(mp + 0x64);
        }
        *(u32 *)(mp + 0xc) &= ~0x00010000U;
        *(u32 *)(mp + 0xc) |= 0x00080000U;
    }
    if (func_801468c8() != 0) {
        return;
    }
    if ((*(u32 *)(mp + 4) & 0x00800000U) && (u8)(*(u8 *)(mp + 0x38) - 1) <= 1) {
        if (func_80148870() != 0) {
            return;
        }
    }
    if (marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) {
        if (!(*(u32 *)mp & 0x10U)) {
            s32 mode = (func_801513a4() != 0) ? 2 : 1;
            if (*(u16 *)(mp + 0x2c) != 6) {
                func_80148c28(mp, mode, 1);
            }
        }
    }
    *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
    *(u32 *)(mp + 4) &= ~0x80U;
    if (*(s8 *)(mp + 0x38) == 3 && func_80152028() != 0) {
        *(u32 *)(mp + 4) |= 0x80U;
    }
}

void func_80175620(u8 *mp);
void func_80175620(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x00010000U;
        *(u32 *)mp |= 0x00020000U;
        if (*(u32 *)(mp + 0x34c) != 0xffffffffU) {
            spsndSFXOff(*(s32 *)(mp + 0x34c));
            *(s32 *)(mp + 0x34c) = -1;
        }
        *(s32 *)(mp + 0x3c) = 0;
        if (*(u16 *)(mp + 0x2c) != 0xb) {
            if (!(*(u32 *)(mp + 8) & 0x00008000U)) {
                if (*(s32 *)(mp + 0x3a4) != 0) {
                    marioChgPose(lbl_80335c70 + 0x166);
                } else if (*(s32 *)(mp + 0x3ac) != 3) {
                    if (*(u32 *)(mp + 4) & 0x00800000U) {
                        marioChgPose(lbl_80335c70 + 0x15d);
                    } else {
                        marioChgPose(lbl_80335c70 + 0x16a);
                    }
                }
            }
        } else {
            *(u32 *)mp |= 0x80U;
        }
        if (*(f32 *)(mp + 0x50) == 0.0f) {
            if (*(u16 *)(mp + 0x2e) != 0x4a) {
                *(f32 *)(mp + 0xd4) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0xd8) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0xdc) = *(f32 *)(mp + 0x64);
            }
            *(f32 *)(mp + 0x160) = *(f32 *)(mp + 0x148);
            *(u32 *)mp |= 0x00080000U;
        }
        *(MotJumpVec *)(mp + 0x104) = *(MotJumpVec *)(mp + 0x5c);
        if (*(u32 *)(mp + 0x34c) == 0xffffffffU && *(f32 *)(mp + 0x54) == 0.0f) {
            if (*(f32 *)(mp + 0x60) - *(f32 *)(mp + 0x1a8) > 50.0f) {
                *(s32 *)(mp + 0x34c) = (s32)spsndSFXOn_3D(lbl_80335c70 + 0x1da, (MotJumpVec *)(mp + 0x5c));
            }
        }
    }
    if (func_801468c8() != 0) {
        return;
    }
    if ((*(u32 *)(mp + 4) & 0x00800000U) && ((u8)(*(u8 *)(mp + 0x38) - 1) <= 1)) {
        if (func_80148870() != 0) {
            return;
        }
    }
    if (func_80146cf0() != 0) {
        return;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            if (*(f32 *)(mp + 0x60) <= *(f32 *)(mp + 0xfc)) {
                *(s32 *)(mp + 0x3c) = 0xa;
            }
            break;
    }
    *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
    *(u32 *)(mp + 4) &= ~0x80U;
    if (*(u16 *)(mp + 0x2c) != 0xb && (s32)*(u8 *)(mp + 0x38) == 3 && func_80152028() != 0) {
        *(u32 *)(mp + 4) |= 0x80U;
    }
}

void func_801758dc(u8 *mp);
void func_801758dc(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)mp |= 0x100U;
        {
            MotJumpVec z1 = {0.0f, 0.0f, 0.0f};
            MotJumpVec z2 = {0.0f, 0.0f, 0.0f};
            *(MotJumpVec *)(mp + 0xa4) = z1;
            *(MotJumpVec *)(mp + 0xb0) = z2;
        }
        marioChgPose(lbl_80335c70 + 0x1ec);
        *(f32 *)(mp + 0x44) = 0.0f;
        marioDropCatch();
        effSetName(func_800c98d8(4, 0), lbl_80335c70 + 0x1f0);
        *(s32 *)(mp + 0x368) = -1;
        if (pouchCheckPixlSelected(0xe5) == 0) {
            const char *sfx;
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    sfx = lbl_80335c70 + 0x1fc;
                    break;
                case 1:
                    sfx = lbl_80335c70 + 0x217;
                    break;
                case 2:
                    sfx = lbl_80335c70 + 0x232;
                    break;
                case 3:
                    sfx = lbl_80335c70 + 0x24d;
                    break;
            }
            *(s32 *)(mp + 0x368) = (s32)spsndSFXOn_3D(sfx, (MotJumpVec *)(mp + 0x5c));
        }
    }
    *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
    if (*(f32 *)(mp + 0x44) > 60.0f) {
        void *eff = effNameToPtr(lbl_80335c70 + 0x1f0);
        if (eff != NULL) {
            effSoftDelete(eff);
        }
        if (spsndSFX_chk(*(s32 *)(mp + 0x368)) != 0) {
            spsndSFXOff(*(s32 *)(mp + 0x368));
        }
        *(s32 *)(mp + 0x368) = -1;
        *(u32 *)mp &= ~0x100U;
        marioChgMot(0xa);
        marioSetFallPara();
        return;
    }
    if (func_80146570() != 0) {
        void *eff = effNameToPtr(lbl_80335c70 + 0x1f0);
        if (eff != NULL) {
            effSoftDelete(eff);
        }
        if (spsndSFX_chk(*(s32 *)(mp + 0x368)) != 0) {
            spsndSFXOff(*(s32 *)(mp + 0x368));
        }
        *(s32 *)(mp + 0x368) = -1;
        *(u32 *)mp &= ~0x100U;
        if (func_801513a4() != 0) {
            f32 spd = func_80118f80();
            f32 ang = *(f32 *)(mp + 0x16c);
            *(f32 *)(mp + 0x148) = spd;
            *(f32 *)(mp + 0x3c8) = ang;
            *(f32 *)(mp + 0x3c4) = ang;
            *(f32 *)(mp + 0x178) = ang;
            *(f32 *)(mp + 0x3d0) = 1440.0f;
        } else if (!(*(f32 *)(mp + 0x168))) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        } else {
            f32 spd = func_80118f40();
            f32 ang = *(f32 *)(mp + 0x16c);
            *(f32 *)(mp + 0x148) = spd;
            *(f32 *)(mp + 0x3c8) = ang;
            *(f32 *)(mp + 0x3c4) = ang;
            *(f32 *)(mp + 0x178) = ang;
            *(f32 *)(mp + 0x3d0) = 480.0f;
        }
    }
}

extern f32 func_801317a0(void);
extern u32 hitGetAttr(void *);
extern void marioGravityDotProduct(MotJumpVec *in, MotJumpVec *out);
extern s32 marioCheck3d(void);
extern f32 func_80150378(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 func_801386d4(f32 *outDist, MotJumpVec *pos, f32 ang, f32 maxDist);
extern f32 func_801504e8(f32 ang);
extern void sincosf(f32 ang, f32 *s, f32 *c);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 func_801444d0(void *jp);
extern void func_801502b8(void);
extern f32 func_80119000(void);
extern f32 func_80118fc0(void);

static inline f32 motJumpCalcRotSpd(f32 spd) {
    f32 rot;
    if (spd < func_80119000()) {
        if (spd > func_80118fc0()) {
            f32 base = func_80118fc0();
            f32 diff = func_80119000() - base;
            rot = 480.0f + 1440.0f * ((spd - func_80118fc0()) / diff);
            if (rot > 1440.0f) {
                rot = 1440.0f;
            }
        } else {
            rot = 480.0f * (spd / func_80118fc0());
            if (rot > 480.0f) {
                rot = 480.0f;
            }
        }
    } else {
        rot = 1440.0f;
    }
    return rot;
}

void func_801748d4(u8 *mp);
void func_801748d4(u8 *mp) {
    MotJumpVec tmp2;
    if (*(u32 *)(mp + 0xc) & 1U) {
        MotJumpVec checkPos;
        MotJumpVec p;
        MotJumpVec v2;
        MotJumpVec v1;
        f32 s;
        f32 c;
        f32 hitDist;
        f32 dist;
        if (*(s8 *)(mp + 0x38) != 2) {
            if (*(u32 *)(mp + 0) & 0x02000000U) {
                dist = 0.5f * func_801317a0() + 14.0f;
            } else {
                dist = 0.5f * func_801317a0() + 35.0f;
            }
        } else {
            if (*(u32 *)(mp + 0) & 0x02000000U) {
                dist = 10.0f + func_801317a0();
            } else {
                dist = 30.0f + func_801317a0();
            }
        }
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0) |= 0x80U;
        *(u32 *)(mp + 4) |= 0x20000000U;
        {
            u8 *m2 = marioGetPtr();
            *(u32 *)(m2 + 0x0) &= ~0x20000U;
            *(u32 *)(m2 + 0x0) |= 0x10000U;
            *(u32 *)(m2 + 0x4) &= ~1U;
            *(f32 *)(m2 + 0x50) = 0.0f;
            *(f32 *)(m2 + 0x54) = 0.0f;
            *(u32 *)(m2 + 0x1c8) = *(u32 *)(m2 + 0x1c4);
            func_80131488();
            marioSetJumpPara();
            *(f32 *)(m2 + 0xf8) = *(f32 *)(m2 + 0x5c);
            *(f32 *)(m2 + 0xfc) = *(f32 *)(m2 + 0x60);
            *(f32 *)(m2 + 0x100) = *(f32 *)(m2 + 0x64);
            *(f32 *)(m2 + 0x160) = *(f32 *)(m2 + 0x148);
            if (*(u16 *)(m2 + 0x2c) == 4) {
                *(f32 *)(m2 + 0x160) = func_80118f80();
            }
        }
        if (*(u32 *)(mp + 4) & 0x00800000U) {
            marioChgPose(lbl_80335c70 + 0x15d);
        } else {
            marioChgPose(lbl_80335c70 + 0x161);
        }
        if (*(void **)(mp + 0x1c8) != NULL) {
            if (hitGetAttr(*(void **)(mp + 0x1c8)) & 0x80000000U) {
                u8 *hitObj = *(u8 **)(*(u8 **)(mp + 0x1c8) + 0x100);
                f32 tx, tz;
                f32 d, a;
                marioGravityDotProduct((MotJumpVec *)(marioGetPtr() + 0x5c), &v1);
                marioGravityDotProduct((MotJumpVec *)(hitObj + 0x18), &v2);
                if (marioCheck3d() == 0) {
                    if (v1.x == v2.x) {
                        a = func_80150378();
                    } else {
                        a = angleABf(v2.x, 0.0f, v1.x, 0.0f);
                    }
                } else {
                    if (v1.x == v2.x && v1.z == v2.z) {
                        a = func_80150378();
                    } else {
                        a = angleABf(v2.x, v2.z, v1.x, v1.z);
                    }
                }
                *(f32 *)(mp + 0x178) = a;
                p.x = *(f32 *)(hitObj + 0x18);
                p.y = 0.5f * *(f32 *)(mp + 0x198) + *(f32 *)(hitObj + 0x1c);
                p.z = *(f32 *)(hitObj + 0x20);
                {
                    typedef struct { u32 a, b, c; } U32Vec3;
                    *(U32Vec3 *)&checkPos = *(U32Vec3 *)&p;
                }
                if (func_801386d4(&hitDist, &checkPos, *(f32 *)(mp + 0x178), 5.0f * func_801317a0()) != 0 &&
                    hitDist >= 0.0f && hitDist <= dist) {
                    f32 rev = func_801504e8(180.0f + *(f32 *)(mp + 0x178));
                    *(f32 *)(mp + 0x178) = rev;
                    *(f32 *)(mp + 0x174) = rev;
                    *(f32 *)(mp + 0x3c4) = rev;
                    *(f32 *)(mp + 0x3c8) = rev;
                }
                sincosf(*(f32 *)(mp + 0x178), &s, &c);
                s = (f32)(s32)(1000.0f * s + (s >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
                c = (f32)(s32)(1000.0f * c + (c >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
                tx = s * dist + *(f32 *)(hitObj + 0x18);
                if (marioCheck3d() == 1) {
                    tz = c * dist + *(f32 *)(hitObj + 0x20);
                } else {
                    tz = *(f32 *)(mp + 0x64);
                }
                *(f32 *)(mp + 0x44) = 20.0f;
                d = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), tx, tz);
                a = *(f32 *)(mp + 0x178);
                *(f32 *)(mp + 0x174) = a;
                *(f32 *)(mp + 0x3c4) = a;
                *(f32 *)(mp + 0x3c8) = a;
                *(f32 *)(mp + 0x148) = d / *(f32 *)(mp + 0x44);
            }
        } else {
            f32 rev = func_801504e8(180.0f + *(f32 *)(mp + 0x178));
            f32 tx, tz;
            sincosf(rev, &s, &c);
            tx = s * dist + *(f32 *)(mp + 0x5c);
            if (marioCheck3d() == 1) {
                tz = c * dist + *(f32 *)(mp + 0x64);
            } else {
                tz = *(f32 *)(mp + 0x64);
            }
            *(f32 *)(mp + 0x178) = rev;
            *(f32 *)(mp + 0x174) = rev;
            *(f32 *)(mp + 0x3c4) = rev;
            *(f32 *)(mp + 0x3c8) = rev;
            *(f32 *)(mp + 0x44) = 20.0f;
            *(f32 *)(mp + 0x148) = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), tx, tz) / *(f32 *)(mp + 0x44);
        }
        {
            u32 f = *(u32 *)(mp + 4) | 0x10000000U;
            *(s32 *)(mp + 0x3c) = 0;
            *(f32 *)(mp + 0x378) = *(f32 *)(mp + 0x148);
            *(u32 *)(mp + 4) = f;
        }
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            func_801444d0(mp + 0xcd8);
            if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
                if (*(u32 *)(mp + 4) & 0x00800000U) {
                    marioChgPose(lbl_80335c70 + 0x15d);
                } else {
                    marioChgPose(lbl_80335c70 + 0x16a);
                }
                func_801502b8();
                PSVECScale((MotJumpVec *)(mp + 0x1370), &tmp2, *(f32 *)(mp + 0xce0));
                PSVECAdd((MotJumpVec *)(mp + 0x5c), &tmp2, (MotJumpVec *)(mp + 0x5c));
                marioSetFallPara();
                *(u32 *)(mp + 0) &= ~0x10000U;
                *(u32 *)(mp + 0) |= 0x20000U;
                *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
                *(s32 *)(mp + 0x3c) = 10;
            } else {
                PSVECScale((MotJumpVec *)(mp + 0x1370), &tmp2, *(f32 *)(mp + 0xce0));
                PSVECAdd((MotJumpVec *)(mp + 0x5c), &tmp2, (MotJumpVec *)(mp + 0x5c));
            }
            *(f32 *)(mp + 0x148) = *(f32 *)(mp + 0x378);
            *(f32 *)(mp + 0x3d0) = motJumpCalcRotSpd(*(f32 *)(mp + 0x148));
            break;
        }
        case 10: {
            *(f32 *)(mp + 0x148) = *(f32 *)(mp + 0x378);
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(f32 *)(mp + 0x148) -= 0.1f;
                if (*(f32 *)(mp + 0x148) < 0.0f) {
                    *(f32 *)(mp + 0x148) = 0.0f;
                }
                *(f32 *)(mp + 0x3d0) = motJumpCalcRotSpd(*(f32 *)(mp + 0x148));
                *(s32 *)(mp + 0x3c) = 20;
            }
            break;
        }
    }
    *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
}

}
