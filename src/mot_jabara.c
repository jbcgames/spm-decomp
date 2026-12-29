#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8* marioGetPtr(void);

s32 func_80171e10(void);
void func_80171eac(s32 enable);
s32 func_80173834(void);

s32 func_80171e10(void) {
    s32 ret = 5;
    u8* mp = marioGetPtr();
    if (*(u16*)(mp + 0x2c) != 0x11) {
        ret = 0;
    } else {
        s32 st = *(s32*)(mp + 0x3c);
        if (st == 0x14) {
            ret = 1;
        } else if (st >= 0x28 && st <= 0x2b) {
            ret = 2;
        } else if (st >= 0x32 && st <= 0x34) {
            ret = 3;
        } else if (st >= 0x1e && st <= 0x1f) {
            ret = 4;
        }
    }
    return ret;
}

void func_80171eac(s32 enable) {
    u8* mp = marioGetPtr();
    if (*(u16*)(mp + 0x2c) == 0x11 && !(*(u32*)(mp + 0xc) & 1)) {
        if (*(void**)(marioGetPtr() + 0x374) != 0) {
            if (enable != 0) {
                **(u32**)(marioGetPtr() + 0x374) |= 4U;
            } else {
                **(u32**)(marioGetPtr() + 0x374) &= ~4U;
            }
        }
    }
}

s32 func_80173834(void) {
    u8* mp = marioGetPtr();
    if (*(u16*)(mp + 0x2c) != 0x11) {
        return 0;
    }
    if (*(s32*)(mp + 0x3c) >= 0x28 && *(s32*)(mp + 0x3c) < 0x32) {
        return 1;
    }
    return 0;
}


typedef struct {
    f32 x, y, z;
} JabaraVec;

extern f32 func_80131ad4(void);
extern f32 func_80131c24(void);
extern void func_801502bc(void);
extern u32 hitGetAttr(void *hit);
extern void marioChgMot(s32 mot);
extern void marioChgMotSub(s32 mot, s32 sub);
extern void __memFree(s32 heap, void *ptr);

static inline JabaraVec zeroVec(void) { JabaraVec v = {0.0f, 0.0f, 0.0f}; return v; }
void func_80173888(void);
void func_80173888(void) {
    u8 *mp = marioGetPtr();
    s32 flag = 0;
    {
        u8 *mp2 = marioGetPtr();
        JabaraVec z3;
        JabaraVec z2;
        JabaraVec z1;
        *(u32 *)&z1.x = 0; *(u32 *)&z1.y = 0; *(u32 *)&z1.z = 0;
        *(JabaraVec *)(mp2 + 0xa4) = z1;
        *(u32 *)&z2.x = 0; *(u32 *)&z2.y = 0; *(u32 *)&z2.z = 0;
        *(JabaraVec *)(mp2 + 0x8c) = z2;
        *(u32 *)&z3.x = 0; *(u32 *)&z3.y = 0; *(u32 *)&z3.z = 0;
        *(JabaraVec *)(mp2 + 0xb0) = z3;
        *(f32 *)(mp2 + 0x194) = func_80131ad4();
        *(f32 *)(mp2 + 0x198) = func_80131c24();
        func_801502bc();
        *(u32 *)(mp2 + 8) &= ~4U;
        *(u32 *)(mp2 + 8) &= ~0x100U;
    }
    if (*(void **)(marioGetPtr() + 0x374) != NULL) {
        if ((*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 2U) != 0) {
            if (*(void **)(mp + 0x1c4) != NULL) {
                if ((hitGetAttr(*(void **)(mp + 0x1c4)) & 0x2006U) == 0) {
                    flag = 1;
                }
            }
        }
    }
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        marioChgMot(0x46);
    } else if (flag != 0) {
        marioChgMot(0x11);
    } else if (*(f32 *)(mp + 0x3d0) <= 0.0f) {
        marioChgMotSub(0, 0);
    } else {
        marioChgMotSub(1, 0);
    }
    if (*(void **)(marioGetPtr() + 0x374) != NULL) {
        __memFree(1, *(void **)(marioGetPtr() + 0x374));
        *(void **)(marioGetPtr() + 0x374) = NULL;
    }
}


extern u8 *camGetPtr(s32 id);
extern void marioPaperOff(void);
extern void func_801522f4(void);
extern void spsndSFXOff(s32 id);
extern const char lbl_80335918[];
extern void *effNameToPtr(const char *name);
extern void effSoftDelete(void *eff);
extern void marioClearJumpPara(void *p);
typedef struct Vec3 { f32 x, y, z; } Vec3;

void func_80173a30(u8 *mp);
void func_80173a30(u8 *mp) {
    u32 f = *(u32 *)(mp + 0xc);
    *(u32 *)(mp + 0xc) = f & ~0x40U;
    if (f & 1U) {
        return;
    }
    *(u32 *)mp &= ~0x80U;
    *(u32 *)mp &= ~0x400U;
    *(u32 *)mp &= ~0x100U;
    if (*(void **)(marioGetPtr() + 0x374) == NULL || !(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 4U)) {
        u8 *cam = camGetPtr(*(s32 *)(mp + 0x120));
        *(u32 *)cam &= ~0x400U;
    }
    if (*(u32 *)(mp + 8) & 0x40000000U) {
        marioPaperOff();
    }
    {
        u8 *p = marioGetPtr();
        {
            Vec3 z3;
            Vec3 z2;
            Vec3 z1;
            *(u32 *)&z1.x = 0; *(u32 *)&z1.y = 0; *(u32 *)&z1.z = 0;
            *(Vec3 *)(p + 0xa4) = z1;
            *(u32 *)&z2.x = 0; *(u32 *)&z2.y = 0; *(u32 *)&z2.z = 0;
            *(Vec3 *)(p + 0x8c) = z2;
            *(u32 *)&z3.x = 0; *(u32 *)&z3.y = 0; *(u32 *)&z3.z = 0;
            *(Vec3 *)(p + 0xb0) = z3;
        }
        *(f32 *)(p + 0x194) = func_80131ad4();
        *(f32 *)(p + 0x198) = func_80131c24();
        func_801502bc();
        *(u32 *)(p + 8) &= ~4U;
        *(u32 *)(p + 8) &= ~0x100U;
    }
    if (*(s32 *)(mp + 0x3c) < 0x14) {
        func_801522f4();
    }
    if (*(void **)(marioGetPtr() + 0x374) != NULL) {
        if (*(u32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) != 0xffffffffU) {
            spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
            *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
        }
        if (*(u32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) != 0xffffffffU) {
            spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28));
            *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) = -1;
        }
        __memFree(1, *(void **)(marioGetPtr() + 0x374));
        *(void **)(marioGetPtr() + 0x374) = NULL;
    }
    {
        void *e = effNameToPtr(lbl_80335918 + 0xb4);
        if (e != NULL) {
            effSoftDelete(e);
        }
    }
    {
        void *e = effNameToPtr(lbl_80335918 + 0xbc);
        if (e != NULL) {
            effSoftDelete(e);
        }
    }
    switch (*(u16 *)(mp + 0x2c)) {
        case 3:
        case 6:
        case 7:
        case 10:
        case 11:
            return;
        default:
            break;
    }
    marioClearJumpPara(mp + 0xcd8);
}

extern void func_80176dd4(void);
extern void *__memAlloc(s32 heap, s32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern void func_80131614(void);
extern f32 marioGameGetSpeedScale(void);
extern void marioPaperLightOn(void);
extern s32 func_80146570(void);
extern void marioChgPose(const char *);
extern void marioPaperOn(const char *);
extern void marioChgPaper2(const char *);
extern void marioPaperLightOff(void);
extern void func_801335bc(void);
extern s32 func_80121e18(void *);
extern s32 spsndSFXOn_3D(const char *, void *);
extern s32 func_80126cfc(void);
extern f32 func_80136fac(void *, void *);
extern s32 func_80137974(void *, f32 *, void *, f32);
extern s32 func_80151800(void);
extern s32 sysMsec2Frame(s32);
extern s32 func_80152030(void);
extern void marioChgPaper(const char *);
extern void func_80174fec(void);
extern s32 pouchCheckPixlSelected(s32);
extern void func_801435a0(f32 *, f32 *, f32 *, f32 *);
extern void func_80144bbc(f32, f32, f32, f32);
extern void func_8014239c(void);
extern void func_80131488(void);
extern void func_80130d64(s32, s32);
extern void *func_8024f9f8(s32);
extern void func_8024fb04(void);
extern void effSetName(void *, const char *);
extern void func_801444d0(void *);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(void *, s32, s32);
extern f32 func_8013672c(void);
extern void PSVECScale(const void *, void *, f32);
extern void PSVECAdd(const void *, const void *, void *);
extern void func_80133478(void);
extern void func_801424e0(void);
extern void func_801502b8(void);
extern f32 PSVECDotProduct(const void *, const void *);
extern void marioApplyGravity(void *, void *);
extern const char *mobjGetModelName(void *);
extern s32 strcmp(const char *, const char *);
extern void marioSetFallPara(void);
extern void func_801442b4(void *);
extern void *func_801361ac(void *, f32);
extern s32 func_80152028(void);
extern u8 lbl_80428350[];
extern void evtEntryType(void *, s32, s32, s32);
extern void func_801d1084(void);
extern s32 func_80126618(void);
extern void animPoseSetLocalTime(s32, f32);
extern s32 func_80126c98(void);
extern f64 cos(f64);
extern f64 sin(f64);
extern void *func_801361fc(void *, f32, f32);
extern s32 func_8015161c(void);
extern s32 func_801515a4(void);
extern void func_80142ccc(void);

static inline s32 isJabaraMobj_80171f34(const char *name) {
    if (strcmp(name, lbl_80335918 + 0xc5) == 0) return 1;
    if (strcmp(name, lbl_80335918 + 0xd2) == 0) return 1;
    if (strcmp(name, lbl_80335918 + 0xe3) == 0) return 1;
    if (strcmp(name, lbl_80335918 + 0xf4) == 0) return 1;
    return strcmp(name, lbl_80335918 + 0x103) == 0;
}

static inline void cleanupJabara_80171f34(void) {
    u8 *p = marioGetPtr();
    {
        JabaraVec z1 = { 0.0f, 0.0f, 0.0f };
        *(JabaraVec *)(p + 0xa4) = z1;
    }
    {
        JabaraVec z2 = { 0.0f, 0.0f, 0.0f };
        *(JabaraVec *)(p + 0x8c) = z2;
    }
    {
        JabaraVec z3 = { 0.0f, 0.0f, 0.0f };
        *(JabaraVec *)(p + 0xb0) = z3;
    }
    *(f32 *)(p + 0x194) = func_80131ad4();
    *(f32 *)(p + 0x198) = func_80131c24();
    func_801502bc();
    *(u32 *)(p + 8) &= ~4U;
    *(u32 *)(p + 8) &= ~0x100U;
    if (*(void **)(marioGetPtr() + 0x374) != NULL) {
        __memFree(1, *(void **)(marioGetPtr() + 0x374));
        *(void **)(marioGetPtr() + 0x374) = NULL;
    }
}

typedef struct {
    u8 pad_0[0x9b8];
    u8 *unk_9b8[20];
    s32 unk_a08;
} JabaraMario9b8;

void func_80171f34(u8 *mp);
void func_80171f34(u8 *mp) {
    JabaraVec hitPos;
    JabaraVec tmpVec;
    JabaraVec checkPos;
    JabaraVec gravPos;
    s32 pad1, pad2;
    f32 checkDist;
    s32 checkOut;
    f32 jp0, jp1, jp2, jp3;
    s32 release;
    s32 sfxFlag;
    void *landHit;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(s32 *)(mp + 0x368) = 0;
        *(s32 *)(mp + 0x36c) = 0;
        *(s32 *)(mp + 0x370) = 0;
        *(s32 *)(mp + 0x374) = 0;
        *(s32 *)(mp + 0x378) = 0;
        *(s32 *)(mp + 0x37c) = 0;
        *(s32 *)(mp + 0x380) = 0;
        if (*(u32 *)(mp + 8) & 0x01000000U) {
            func_80176dd4();
        }
        *(u32 *)mp &= ~0xf0000U;
        *(u32 *)(mp + 4) &= ~1U;
        if (*(u32 *)(mp + 4) & 0x400000U) {
            *(u32 *)mp |= 0x100U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(void **)(marioGetPtr() + 0x374) = __memAlloc(1, 0x2c);
        memset(*(void **)(marioGetPtr() + 0x374), 0, 0x2c);
        *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
        *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) = -1;
        *(u32 *)(mp + 4) &= ~0x800U;
        func_80131614();
    }

    if (*(s32 *)(mp + 0x3c) < 20 && *(f32 *)(mp + 0x180) != *(f32 *)(mp + 0x184)) {
        f32 diff = 0.125f * (*(f32 *)(mp + 0x184) - *(f32 *)(mp + 0x180)) * marioGameGetSpeedScale();
        if (__fabsf(diff) < 1.0f) {
            *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
            if (*(u32 *)(mp + 8) & 0x40000000U) {
                marioPaperLightOn();
            }
        } else {
            *(f32 *)(mp + 0x180) += diff;
        }
    }

    if (*(s32 *)(mp + 0x3c) < 20 && func_80146570() != 0) {
        return;
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            *(u32 *)(mp + 8) |= 0x100U;
            *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) = 1;
            *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) = 0;
            *(f32 *)(mp + 0x50) = 0.0f;
            *(f32 *)(mp + 0x54) = 0.0f;
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(s32 *)(mp + 0x3c) = 10;
            if (*(u32 *)(mp + 0xc) & 0x40U) {
                marioChgPose(lbl_80335918);
                *(u32 *)(mp + 0xc) &= ~0x40U;
            } else {
                marioChgPose(lbl_80335918 + 4);
            }
            marioPaperOn(lbl_80335918 + 8);
            marioChgPaper2(lbl_80335918 + 0x12);
            if (*(f32 *)(mp + 0x180) != *(f32 *)(mp + 0x184)) {
                marioPaperLightOff();
            }
            *(JabaraVec *)(mp + 0xf8) = *(JabaraVec *)(mp + 0x5c);
            func_801335bc();
            if (*(u16 *)(mp + 0x2c) != 0x11) {
                *(s32 *)(mp + 0x3c) = 100;
            } else if (*(void **)(mp + 0x1c4) != NULL && func_80121e18(*(void **)(mp + 0x1c4)) == 2) {
                marioChgMot(0x19);
            }
            break;
        }
        case 10: {
            if (*(u16 *)(mp + 0x2c) != 0x11) {
                *(s32 *)(mp + 0x3c) = 100;
                break;
            }
            spsndSFXOn_3D(lbl_80335918 + 0x1a, mp + 0x5c);
            *(f32 *)(mp + 0x198) = 0.9f * func_80131c24();
            *(s32 *)(mp + 0x3c) = 11;
            *(f32 *)(mp + 0x44) = 20.0f;
        }
        case 11: {
            if (func_80126cfc() >= 8) {
                *(s32 *)(mp + 0x3c) = 12;
                if (!(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 0x10000U)) {
                    *(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) |= 0x10000U;
                }
            }
        }
        case 12: {
            func_80136fac(&pad1, &pad2);
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(f32 *)(mp + 0x44) = 20.0f;
                *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) += 1;
                if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) >= 20) {
                    *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) = 20;
                }
            }
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) == 3) {
                if (!(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 0x40000U)) {
                    *(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) |= 0x40000U;
                    spsndSFXOn_3D(lbl_80335918 + 0x35, mp + 0x5c);
                }
                marioChgPaper2(lbl_80335918 + 0x50);
                *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) = 3;
                *(f32 *)(mp + 0x198) = 0.4f * func_80131c24();
            } else if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 4) == 2) {
                if (!(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 0x20000U)) {
                    *(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) |= 0x20000U;
                    spsndSFXOn_3D(lbl_80335918 + 0x58, mp + 0x5c);
                }
                marioChgPaper2(lbl_80335918 + 0x73);
                *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) = 2;
                *(f32 *)(mp + 0x198) = 0.65f * func_80131c24();
            }
            {
                f32 yoff = *(f32 *)(mp + 0x138);
                if (yoff && !(*(u32 *)mp & 0x30000U)) {
                    *(f32 *)(mp + 0x60) += yoff;
                    *(f32 *)(mp + 0x138) = 0.0f;
                }
            }
            func_801335bc();
            if (*(u16 *)(mp + 0x2c) != 0x11) {
                *(s32 *)(mp + 0x3c) = 100;
                return;
            }
            if (*(void **)(mp + 0x1c4) != NULL && func_80121e18(*(void **)(mp + 0x1c4)) == 2) {
                marioChgMot(0x19);
                return;
            }
            checkPos = *(JabaraVec *)(mp + 0x5c);
            release = 0;
            if (*(u32 *)(mp + 4) & 0x4000U) {
                checkDist = 5.0f;
            } else {
                checkDist = 25.0f;
            }
            if (func_80137974(&checkPos, &checkDist, &checkOut, 0.0f) != 0) {
                if (func_80151800() == 0) {
                    s32 maxF;
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x20) += 1;
                    maxF = sysMsec2Frame(5000);
                    if (*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x20) > maxF) {
                        release = 1;
                    }
                    if (*(u32 *)(mp + 4) & 0x400000U) {
                        release = 1;
                    }
                }
                if (release == 0) {
                    break;
                }
            }
            if (release == 0 && func_80152030() != 0) {
                break;
            }
            marioChgPose(lbl_80335918 + 0x7b);
            marioChgPaper(lbl_80335918 + 0x80);
            spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
            *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 3) {
                *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = spsndSFXOn_3D(lbl_80335918 + 0x88, mp + 0x5c);
            } else {
                func_80174fec();
            }
            if (pouchCheckPixlSelected(0xe5) == 0) {
                *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) = spsndSFXOn_3D(lbl_80335918 + 0x9f, mp + 0x5c);
            }
            if (*(u32 *)(mp + 0x10) & 8U) {
                *(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) = 0;
            }
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 3) {
                jp0 = 10.45f;
                jp1 = 0.278f;
                jp2 = -0.031f;
                jp3 = 0.0f;
            } else if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 2) {
                jp0 = 8.0f;
                jp1 = -0.84f;
                jp2 = 0.08f;
                jp3 = -0.015f;
            } else {
                jp0 = 4.3f;
                jp1 = -0.84f;
                jp2 = 0.08f;
                jp3 = -0.015f;
            }
            if (*(u32 *)mp & 0x02000000U) {
                func_801435a0(&jp0, &jp1, &jp2, &jp3);
            }
            func_80144bbc(jp0, jp1, jp2, jp3);
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 3) {
                func_8014239c();
            }
            *(JabaraVec *)(mp + 0xf8) = *(JabaraVec *)(mp + 0x5c);
            *(void **)(mp + 0x1c8) = *(void **)(mp + 0x1c4);
            func_80131488();
            *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
            *(f32 *)(mp + 0x36c) = *(f32 *)(mp + 0x184);
            *(f32 *)(mp + 0x198) = func_80131c24();
            marioPaperLightOn();
            if (*(u32 *)(mp + 4) & 0x800000U) {
                func_80130d64(3, 11);
            }
            *(u32 *)mp &= ~0x100U;
            *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) |= 0x400U;
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 3) {
                void *e1 = func_8024f9f8(0);
                func_8024fb04();
                effSetName(e1, lbl_80335918 + 0xb4);
                {
                    void *e2 = func_8024f9f8(0);
                    func_8024fb04();
                    effSetName(e2, lbl_80335918 + 0xbc);
                }
            }
            *(s32 *)(mp + 0x3c) = 20;
            break;
        }
        case 20: {
            f32 topY;
            func_801444d0(mp + 0xcd8);
            if ((marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) && !(*(u32 *)mp & 0x10U)) {
                func_80148c28(mp, (func_801513a4() != 0) + 1, 1);
            }
            if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) == 3) {
                topY = func_80136fac(&pad1, &pad2);
            } else {
                topY = func_8013672c();
            }
            if (*(void **)(mp + 0x1d4) == NULL) {
                PSVECScale(mp + 0x1370, &tmpVec, *(f32 *)(mp + 0xce0));
                PSVECAdd(mp + 0x5c, &tmpVec, mp + 0x5c);
                func_80133478();
                if (*(void **)(mp + 0x208) != NULL && (hitGetAttr(*(void **)(mp + 0x208)) & 0x100000U)) {
                    func_801424e0();
                }
                if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
                    void *e;
                    e = effNameToPtr(lbl_80335918 + 0xb4);
                    if (e != NULL) {
                        effSoftDelete(e);
                    }
                    e = effNameToPtr(lbl_80335918 + 0xbc);
                    if (e != NULL) {
                        effSoftDelete(e);
                    }
                    if (*(u32 *)(mp + 4) & 0x400000U) {
                        *(u32 *)mp &= ~0x80U;
                        *(u32 *)mp &= ~0x400U;
                        marioPaperOff();
                        func_80173888();
                        return;
                    }
                    *(s32 *)(mp + 0x3c) = 30;
                    func_801502b8();
                }
            } else {
                void *e;
                f32 startY;
                if (*(u16 *)(mp + 0x2c) != 0x11) {
                    return;
                }
                *(f32 *)(mp + 0x148) = 0.0f;
                *(f32 *)(mp + 0x3d0) = 0.0f;
                spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
                *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
                if (*(u32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) != 0xffffffffU) {
                    spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28));
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x28) = -1;
                }
                e = effNameToPtr(lbl_80335918 + 0xb4);
                if (e != NULL) {
                    effSoftDelete(e);
                }
                e = effNameToPtr(lbl_80335918 + 0xbc);
                if (e != NULL) {
                    effSoftDelete(e);
                }
                startY = PSVECDotProduct(mp + 0x1370, mp + 0xf8);
                if (topY < startY) {
                    void *oldHit;
                    u8 *p;
                    marioPaperOff();
                    oldHit = *(void **)(mp + 0x1c4);
                    tmpVec.x = PSVECDotProduct(mp + 0x1364, mp + 0x5c);
                    tmpVec.z = PSVECDotProduct(mp + 0x137c, mp + 0x5c);
                    tmpVec.y = startY;
                    marioApplyGravity(&tmpVec, &gravPos);
                    p = marioGetPtr();
                    *(f32 *)(p + 0x50) = 0.0f;
                    *(f32 *)(p + 0x54) = 0.0f;
                    *(void **)(p + 0x1c4) = oldHit;
                    *(void **)(p + 0x1c8) = NULL;
                    *(JabaraVec *)(p + 0x5c) = gravPos;
                    *(u32 *)p &= ~0xf0000U;
                    func_80173888();
                    return;
                }
                PSVECScale(mp + 0x1370, &tmpVec, topY - PSVECDotProduct(mp + 0x1370, mp + 0x5c));
                PSVECAdd(mp + 0x5c, &tmpVec, mp + 0x5c);
                if (*(s16 *)(*(u8 **)(marioGetPtr() + 0x374) + 6) <= 2) {
                    if (*(u32 *)(mp + 4) & 0x400000U) {
                        *(u32 *)mp &= ~0x80U;
                        *(u32 *)mp &= ~0x400U;
                        marioPaperOff();
                        func_80173888();
                        return;
                    }
                    *(s32 *)(mp + 0x3c) = 30;
                } else {
                    s32 i;
                    *(s32 *)(mp + 0x3c) = 30;
                    for (i = 0; i < ((JabaraMario9b8 *)mp)->unk_a08; i++) {
                        if (((JabaraMario9b8 *)mp)->unk_9b8[i] != NULL) {
                            if (!(hitGetAttr(((JabaraMario9b8 *)mp)->unk_9b8[i]) & 0x80000000U)) {
                                *(s32 *)(mp + 0x3c) = 40;
                                break;
                            }
                            if (!isJabaraMobj_80171f34(mobjGetModelName(*(void **)(((JabaraMario9b8 *)mp)->unk_9b8[i] + 0x100)))) {
                                *(s32 *)(mp + 0x3c) = 40;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 30: {
            marioChgPose(lbl_80335918 + 0x112);
            marioChgPaper(lbl_80335918 + 0x117);
            marioSetFallPara();
            *(s32 *)(mp + 0x3c) = 31;
        }
        case 31: {
            f32 dy;
            void *landHit;
            func_801442b4(mp + 0xcd8);
            dy = *(f32 *)(mp + 0xce0);
            if ((marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) && !(*(u32 *)mp & 0x10U)) {
                func_80148c28(mp, (func_801513a4() != 0) + 1, 1);
            }
            {
                f32 startY = PSVECDotProduct(mp + 0x1370, mp + 0xf8);
                if (PSVECDotProduct(mp + 0x1370, mp + 0x5c) <= startY) {
                    if (*(void **)(marioGetPtr() + 0x374) == NULL || !(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 4U)) {
                        *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) &= ~0x400U;
                    }
                }
            }
            landHit = func_801361ac(&hitPos, dy);
            if (landHit == NULL) {
                PSVECScale(mp + 0x1370, &tmpVec, *(f32 *)(mp + 0xce0));
                PSVECAdd(mp + 0x5c, &tmpVec, mp + 0x5c);
            } else {
                u8 *p;
                if (func_80152028() != 0) {
                    *(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) |= 2U;
                }
                marioPaperOff();
                p = marioGetPtr();
                *(f32 *)(p + 0x50) = 0.0f;
                *(f32 *)(p + 0x54) = 0.0f;
                *(void **)(p + 0x1c4) = landHit;
                *(void **)(p + 0x1c8) = NULL;
                *(JabaraVec *)(p + 0x5c) = hitPos;
                *(u32 *)p &= ~0xf0000U;
                func_80173888();
                return;
            }
            break;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 40: {
            spsndSFXOn_3D(lbl_80335918 + 0x11f, mp + 0x5c);
            spsndSFXOn_3D(lbl_80335918 + 0x135, mp + 0x5c);
            evtEntryType(lbl_80428350, 0, 0, 0);
            func_801d1084();
            marioClearJumpPara(mp + 0xcd8);
            marioChgPose(lbl_80335918 + 0x7b);
            marioChgPaper(lbl_80335918 + 0x14b);
            *(s8 *)(mp + 0x383) = 1;
            *(s16 *)(mp + 0x24) = 1;
            { JabaraVec z = { 0.0f, 0.0f, 0.0f }; *(JabaraVec *)(mp + 0x8c) = z; }
            *(f32 *)(mp + 0x44) = 50.0f;
            *(s32 *)(mp + 0x3c) = 41;
            break;
        }
        case 41: {
            animPoseSetLocalTime(((s32 *)(mp + 0x24c))[func_80126618()], (f32)*(s8 *)(mp + 0x383));
            *(s8 *)(mp + 0x383) += 1;
            if (*(s8 *)(mp + 0x383) <= 8) {
                PSVECScale(mp + 0x1370, &tmpVec, -1.0f);
                PSVECAdd(mp + 0x8c, &tmpVec, mp + 0x8c);
            }
            if (*(s8 *)(mp + 0x383) >= 8) {
                *(s8 *)(mp + 0x383) = 8;
                *(f32 *)(mp + 0x198) = 4.0f;
            }
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 42;
            }
            break;
        }
        case 42: {
            PSVECScale(mp + 0x1370, &tmpVec, 2.0f);
            PSVECAdd(mp + 0x8c, &tmpVec, mp + 0x8c);
            if (__fabsf(PSVECDotProduct(mp + 0x1370, mp + 0x8c)) <= 2.0f) {
                { JabaraVec z = { 0.0f, 0.0f, 0.0f }; *(JabaraVec *)(mp + 0x8c) = z; }
            }
            animPoseSetLocalTime(((s32 *)(mp + 0x24c))[func_80126618()], (f32)*(s8 *)(mp + 0x383));
            if (++(*(s8 *)(mp + 0x383)) >= 16) {
                *(s8 *)(mp + 0x383) = 16;
                if (*(u32 *)(mp + 4) & 0x400000U) {
                    *(u32 *)mp &= ~0x80U;
                    *(u32 *)mp &= ~0x400U;
                    marioPaperOff();
                    func_80173888();
                    return;
                }
                marioChgPaper(lbl_80335918 + 0x153);
                marioPaperLightOff();
                if (*(f32 *)(mp + 0x184) >= 90.0f && *(f32 *)(mp + 0x184) <= 270.0f) {
                    JabaraVec v = { 0.0f, -3.0f, 0.0f };
                    *(JabaraVec *)(mp + 0xb0) = v;
                } else {
                    JabaraVec v = { 0.0f, 3.0f, 0.0f };
                    *(JabaraVec *)(mp + 0xb0) = v;
                }
                *(s32 *)(mp + 0x3c) = 43;
                *(f32 *)(mp + 0x44) = 24.0f;
            }
            break;
        }
        case 43: {
            if (func_80126c98() == 0) {
                break;
            }
            marioChgPose(lbl_80335918 + 0x15b);
            marioChgPaper(lbl_80335918 + 0x15f);
            marioPaperLightOff();
            *(s32 *)(mp + 0x3c) = 50;
            *(s8 *)(mp + 0x383) = 0;
            *(f32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x10) = 0.0f;
            {
                JabaraVec v = { 3.0f, 0.0f, 0.0f };
                *(JabaraVec *)(mp + 0xb0) = v;
            }
        }
        case 50: {
            f32 sway;
            f32 fallSpd;
            animPoseSetLocalTime(((s32 *)(mp + 0x24c))[func_80126618()], (f32)*(s8 *)(mp + 0x383));
            sfxFlag = 0;
            if (*(s8 *)(mp + 0x383) >= 35 && *(s8 *)(mp + 0x383) <= 98) {
                sway = (180.0f == *(f32 *)(mp + 0x184)) ? 0.6f : -0.6f;
                if (sway != *(f32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x1c)) {
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x18) += 1;
                    sfxFlag = 1;
                }
                *(f32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x1c) = sway;
            } else {
                sway = (180.0f == *(f32 *)(mp + 0x184)) ? -0.6f : 0.6f;
                if (sway != *(f32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x1c)) {
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x18) += 1;
                    sfxFlag = 1;
                }
                *(f32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x1c) = sway;
            }
            if (sfxFlag != 0) {
                spsndSFXOn_3D(lbl_80335918 + 0x167, mp + 0x5c);
            }
            PSVECScale(mp + 0x1364, &tmpVec, sway * (f32)cos((3.1415927f * *(f32 *)(mp + 0x170)) / 180.0f));
            PSVECAdd(mp + 0x8c, &tmpVec, mp + 0x8c);
            PSVECScale(mp + 0x137c, &tmpVec, sway * (f32)sin((3.1415927f * *(f32 *)(mp + 0x170)) / 180.0f));
            PSVECAdd(mp + 0x8c, &tmpVec, mp + 0x8c);
            if ((marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) && !(*(u32 *)mp & 0x10U)) {
                func_80148c28(mp, 1, 1);
            }
            {
                f32 s = (f32)sin(3.1415927f * 0.5f);
                fallSpd = -1.0f * s * marioGameGetSpeedScale();
            }
            landHit = func_801361fc(&hitPos, fallSpd, PSVECDotProduct(mp + 0x1370, mp + 0x8c));
            if (landHit == NULL) {
                PSVECScale(mp + 0x1370, &tmpVec, fallSpd);
                PSVECAdd(mp + 0x5c, &tmpVec, mp + 0x5c);
                {
                    f32 startY = PSVECDotProduct(mp + 0x1370, mp + 0xf8);
                    if (PSVECDotProduct(mp + 0x1370, mp + 0x5c) <= startY) {
                        if (*(void **)(marioGetPtr() + 0x374) == NULL || !(*(u32 *)(*(u8 **)(marioGetPtr() + 0x374)) & 4U)) {
                            *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) &= ~0x400U;
                        }
                    }
                }
                if (++(*(s8 *)(mp + 0x383)) > 120) {
                    *(s8 *)(mp + 0x383) = 0;
                }
                if (func_8015161c() != 0) {
                    spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
                    *(u32 *)mp &= ~0x80U;
                    *(u32 *)mp &= ~0x400U;
                    marioPaperOff();
                    func_80173888();
                    return;
                }
                if (func_801515a4() != 0) {
                    spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
                    *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
                    { JabaraVec z = { 0.0f, 0.0f, 0.0f }; *(JabaraVec *)(mp + 0xb0) = z; }
                    *(s32 *)(mp + 0x3c) = 61;
                    *(void **)(mp + 0x1c8) = *(void **)(mp + 0x1c4);
                    *(void **)(mp + 0x1c4) = NULL;
                    *(f32 *)(mp + 0x148) = 0.0f;
                    *(u32 *)mp &= ~0x400U;
                    cleanupJabara_80171f34();
                    marioPaperOff();
                    func_80142ccc();
                    *(f32 *)(mp + 0x148) = 0.0f;
                    return;
                }
            } else {
                spsndSFXOff(*(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24));
                *(s32 *)(*(u8 **)(marioGetPtr() + 0x374) + 0x24) = -1;
                *(void **)(mp + 0x1c4) = landHit;
                *(void **)(mp + 0x1c8) = NULL;
                *(JabaraVec *)(mp + 0x5c) = hitPos;
                *(s32 *)(mp + 0x3c) = 52;
                *(s8 *)(mp + 0x383) = 0;
                *(f32 *)(mp + 0x44) = 20.0f;
                *(f32 *)(mp + 0x148) = 0.0f;
                *(f32 *)(mp + 0x3d0) = 0.0f;
                if (hitGetAttr(landHit) & 0x2000U) {
                    { JabaraVec z = { 0.0f, 0.0f, 0.0f }; *(JabaraVec *)(mp + 0xb0) = z; }
                    *(s32 *)(mp + 0x3c) = 61;
                    *(u32 *)mp &= ~0x400U;
                    cleanupJabara_80171f34();
                    marioPaperOff();
                    *(f32 *)(mp + 0x148) = 0.0f;
                    marioChgMot(0);
                }
            }
            break;
        }
        case 52: {
            animPoseSetLocalTime(((s32 *)(mp + 0x24c))[func_80126618()], (f32)*(s8 *)(mp + 0x383));
            *(void **)(mp + 0x1c4) = func_801361ac(&hitPos, 10.0f * marioGameGetSpeedScale());
            if (*(void **)(mp + 0x1c4) != NULL) {
                *(JabaraVec *)(mp + 0x5c) = hitPos;
            }
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 60;
            }
            break;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 60:
        { JabaraVec z = { 0.0f, 0.0f, 0.0f }; *(JabaraVec *)(mp + 0xb0) = z; }
        *(s32 *)(mp + 0x3c) = 61;
        *(void **)(mp + 0x1c8) = *(void **)(mp + 0x1c4);
        *(void **)(mp + 0x1c4) = NULL;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(u32 *)mp &= ~0x400U;
        cleanupJabara_80171f34();
        marioPaperOff();
        func_80142ccc();
        *(f32 *)(mp + 0x148) = 0.0f;
        break;
    }
}

#ifdef __cplusplus
}
#endif
