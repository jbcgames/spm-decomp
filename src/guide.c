#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 lbl_80510398[];
extern f32 lbl_804265b8[];
extern f32 lbl_804265c8[];
extern f32 lbl_804265d8[];

extern void *memset(void *dst, s32 val, u32 size);
extern s32 strcmp(const char *a, const char *b);
extern void func_8012167c(void);
extern u8 *marioGetPtr(void);
extern void PSVECNormalize(const f32 *src, f32 *dst);
extern f32 PSVECDotProduct(const f32 *a, const f32 *b);
extern f32 func_8015051c(f32 val);
extern void sincosf(f32 angle, f32 *s, f32 *c);
extern void PSVECScale(const f32 *src, f32 *dst, f32 scale);
extern void PSVECAdd(const f32 *a, const f32 *b, f32 *out);

void func_80121bc8(void);
u8 *guideGetWork(void);
void func_80121ba4(f32 *out);
s32 func_80121d84(void);
void guideEnterRunMode1(void);
void guideInit(void);
f32 func_80121900(void);
f32 func_80121948(void);
void guideEnterRunMode2(void);
s32 guideCanSearch(void);
void func_80121db4(void);
void guideEnterRunMode5(const f32 *dir, f32 a, f32 b);
void guideSetAnim(const char *name);
f32 func_801215f0(void);
void func_80121bcc(f32 *out);

void func_80121bc8(void) {
    func_8012167c();
}

u8 *guideGetWork(void) {
    return lbl_80510398;
}

void func_80121ba4(f32 *out) {
    out[0] = *(f32 *)(lbl_80510398 + 0x58);
    out[1] = *(f32 *)(lbl_80510398 + 0x5c);
    out[2] = *(f32 *)(lbl_80510398 + 0x60);
}

s32 func_80121d84(void) {
    u8 *wp = lbl_80510398;
    if (!(*(u16 *)wp & 1U)) {
        return 0;
    }
    return !(*(volatile u16 *)wp & 0x80U) ? 1 : 0;
}

void guideEnterRunMode1(void) {
    u8 *g = lbl_80510398;
    s32 mode = *(s32 *)(g + 0x20);
    if (mode != 1) {
        if (mode != 5) {
            *(s32 *)(g + 0x24) = mode;
        }
        *(s32 *)(g + 0x20) = 1;
        g[3] |= 1;
    }
}

void guideInit(void) {
    memset(lbl_80510398, 0, 0xb4U);
    *(s32 *)(lbl_80510398 + 8) = -1;
}

f32 func_80121900(void) {
    u8 *mp = marioGetPtr();
    f32 v = 25.0f * *(f32 *)(lbl_80510398 + 0x64);
    if (*(u32 *)mp & 0x02000000U) {
        v = 0.4f * v;
    }
    return v;
}

f32 func_80121948(void) {
    u8 *mp = marioGetPtr();
    f32 v = 25.0f * *(f32 *)(lbl_80510398 + 0x68);
    if (*(u32 *)mp & 0x02000000U) {
        v = 0.4f * v;
    }
    return v;
}

void guideEnterRunMode2(void) {
    u8 *g = lbl_80510398;
    if (!(*(u16 *)g & 0x100U)) {
        s32 mode = *(s32 *)(g + 0x20);
        if (mode == 1) {
            if (mode != 2) {
                if (mode != 5) {
                    *(s32 *)(g + 0x24) = mode;
                }
                *(s32 *)(g + 0x20) = 2;
                g[3] |= 1;
            }
        }
    }
}

s32 guideCanSearch(void) {
    u8 *wp = lbl_80510398;
    if (!func_80121d84()) {
        return 0;
    }
    return !(*(volatile u16 *)wp & 0x100U) ? 1 : 0;
}

void func_80121db4(void) {
    u8 *wp = lbl_80510398;
    if (guideCanSearch()) {
        wp[3] |= 4;
    }
}

void guideEnterRunMode5(const f32 *dir, f32 a, f32 b) {
    u8 *wp = lbl_80510398;
    PSVECNormalize(dir, (f32 *)(wp + 0x34));
    {
        s32 mode = *(s32 *)(wp + 0x20);
        *(f32 *)(wp + 0x70) = b;
        *(f32 *)(wp + 0x30) = a;
        if (mode != 5) {
            if (mode != 5) {
                *(s32 *)(wp + 0x24) = mode;
            }
            *(s32 *)(wp + 0x20) = 5;
            wp[3] |= 1;
        }
    }
}

void guideSetAnim(const char *name) {
    u8 *wp = lbl_80510398;
    const char *(*cb)(const char *) = *(const char *(**)(const char *))(wp + 0x1c);
    if (cb != NULL) {
        name = cb(name);
    }
    if (*(const char **)(wp + 0xc) == NULL || strcmp(*(const char **)(wp + 0xc), name) != 0) {
        *(const char **)(wp + 0xc) = name;
        wp[3] |= 2;
    }
}

f32 func_801215f0(void) {
    u8 *mp = marioGetPtr();
    f32 v = 10.0f + lbl_804265b8[(s8)mp[0x38]];
    mp = marioGetPtr();
    if (*(u32 *)mp & 0x02000000U) {
        v = 0.4f * v;
    }
    if (*(u16 *)(mp + 0x2c) == 0x27 || (*(u32 *)(mp + 4) & 0x00004000U)) {
        v *= *(f32 *)(mp + 0xc0);
    }
    return v;
}

void func_80121bcc(f32 *out) {
    u8 *mp = marioGetPtr();
    f32 dx;
    f32 dy;
    f32 s, c;
    f32 tmp[3];
    if (*(u32 *)mp & 0x00100000U) {
        dx = 0.0f;
    } else {
        dx = lbl_804265c8[(s8)mp[0x38]];
    }
    dy = lbl_804265d8[(s8)mp[0x38]];
    if (*(u32 *)(mp + 4) & 0x00004000U) {
        dx *= 0.1f;
        dy *= 0.1f;
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        dy += PSVECDotProduct((const f32 *)(mp + 0x1370), (const f32 *)(mp + 0x8c));
    }
    if (*(u32 *)mp & 0x02000000U) {
        dx = 0.4f * dx;
        dy = 0.4f * dy;
    }
    sincosf(180.0f + func_8015051c(*(f32 *)(mp + 0x180)), &s, &c);
    PSVECScale((const f32 *)(mp + 0x1364), tmp, s * dx);
    PSVECAdd((const f32 *)(mp + 0x5c), tmp, out);
    PSVECScale((const f32 *)(mp + 0x1370), tmp, dy);
    PSVECAdd(out, tmp, out);
    PSVECScale((const f32 *)(mp + 0x137c), tmp, c * dx);
    PSVECAdd(out, tmp, out);
}


extern f32 marioGetScale(void);
extern void PSMTXScale(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const void *a, const void *b, void *ab);
extern f32 func_801504e8(f32 angle);
extern s32 marioCheck3d(void);
extern void PSMTXRotRad(void *mtx, char axis, f32 rad);
extern void PSMTXRotAxisRad(void *mtx, const void *axis, f32 rad);
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void animPoseDrawMtx(s32 id, const void *mtx, s32 mode, f32 a, f32 b);

typedef struct GuideVec3 {
    f32 x, y, z;
} GuideVec3;

void guideDisp(s32 cameraId, u8 *work);
void guideDisp(s32 cameraId, u8 *work) {
    f32 scaleMtx[3][4];
    f32 rotMtx[3][4];
    f32 transMtx[3][4];
    f32 mtx[3][4];
    u8 *mp;
    f32 scale;
    f32 angle;
    (void)cameraId;

    mp = marioGetPtr();
    mtx[0][0] = *(f32 *)(mp + 0x1364);
    mtx[1][0] = *(f32 *)(mp + 0x1368);
    mtx[2][0] = *(f32 *)(mp + 0x136c);
    mtx[0][1] = *(f32 *)(mp + 0x1370);
    mtx[1][1] = *(f32 *)(mp + 0x1374);
    mtx[2][1] = *(f32 *)(mp + 0x1378);
    mtx[0][2] = *(f32 *)(mp + 0x137c);
    mtx[1][2] = *(f32 *)(mp + 0x1380);
    mtx[2][2] = *(f32 *)(mp + 0x1384);
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;

    scale = marioGetScale();
    PSMTXScale(scaleMtx, scale * *(f32 *)(work + 0x64), scale * *(f32 *)(work + 0x68), scale * *(f32 *)(work + 0x6c));
    PSMTXConcat(mtx, scaleMtx, mtx);

    angle = func_801504e8(*(f32 *)(work + 0x7c) - *(f32 *)(mp + 0x170) - 90.0f);
    if (0.0f == *(f32 *)(work + 0x80)) {
        angle += 30.0f;
    } else {
        angle -= 30.0f;
    }

    if (marioCheck3d() == 1) {
        s32 mode = *(s32 *)(mp + 0x1360);
        if (mode == 1) {
            PSMTXRotRad(rotMtx, 'y', 0.017453292f * angle);
        } else if (mode == 2) {
            GuideVec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f * angle);
        } else {
            PSMTXRotAxisRad(rotMtx, (const void *)(mp + 0x1370), 0.017453292f * angle);
        }
    } else {
        s32 mode = *(s32 *)(mp + 0x1360);
        if (mode == 1) {
            PSMTXRotRad(rotMtx, 'y', 0.017453292f * angle);
        } else if (mode == 2) {
            GuideVec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f * angle);
        } else {
            PSMTXRotAxisRad(rotMtx, (const void *)(mp + 0x1370), 0.017453292f * angle);
        }
    }

    PSMTXConcat(rotMtx, mtx, mtx);
    PSMTXTrans(transMtx, *(f32 *)(work + 0x40), *(f32 *)(work + 0x44), *(f32 *)(work + 0x48));
    PSMTXConcat(transMtx, mtx, mtx);

    animPoseDrawMtx(*(s32 *)(work + 8), mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(work + 8), mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(work + 8), mtx, 3, 0.0f, 1.0f);
}


extern s32 spmarioGetSystemLevel(void);
extern void *camGetPtr(s32 id);
extern f32 reviseAngle(f32 a);
extern f32 marioGameGetSpeedScale(void);
extern void animPoseSetAnim(s32 id, const char *name, s32 flag);
extern void animPoseMain(s32 id);
extern void PSMTX44MultVec(const void *mtx, const void *src, void *dst);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);
extern void *func_801333b8(void *pos, f32 *outY);
extern u32 hitGetAttr(void *hit);
extern void func_80127f5c(void *pos, void *rot, u32 attr, f32 y, f32 r);

extern void (*lbl_80426590[])(void *);
void guideDispMain(void);
void guideMain(void);

static inline s32 _guideIsActive(u8 *wp) {
    return !(*(u16 *)lbl_80510398 & 1U) ? 0 : (s32)!((*(u16 *)wp & 0x80) != 0);
}

void guideMain(void) {
    u8 *wp = (u8 *)lbl_80510398;
    if (!(*(u32 *)marioGetPtr() & 1U)) {
        return;
    }
    if (!_guideIsActive(wp)) {
        return;
    }
    if (spmarioGetSystemLevel() != 0) {
        s32 pause = 0;
        if (*(s32 *)(wp + 0x20) != 5) {
            pause = 1;
        } else if (*(u16 *)wp & 0x8000U) {
            pause = 1;
        }
        if (pause != 0) {
            guideDispMain();
            *(f32 *)((u8 *)lbl_80510398 + 0x4c) = *(f32 *)((u8 *)lbl_80510398 + 0x40);
            *(f32 *)((u8 *)lbl_80510398 + 0x50) = *(f32 *)((u8 *)lbl_80510398 + 0x44);
            *(f32 *)((u8 *)lbl_80510398 + 0x54) = *(f32 *)((u8 *)lbl_80510398 + 0x48);
            return;
        }
    }

    func_8012167c();
    lbl_80426590[*(s32 *)(wp + 0x20)](wp);

    if (*(f32 *)(wp + 0x70)) {
        f32 ang = reviseAngle(*(f32 *)(wp + 0x78) - *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        if (ang >= 190.0f && ang <= 350.0f) {
            *(f32 *)(wp + 0x80) = 0.0f;
        } else if (ang >= 10.0f && ang <= 170.0f) {
            *(f32 *)(wp + 0x80) = 180.0f;
        }
    }

    if (__fabsf(*(f32 *)(wp + 0x80) - *(f32 *)(wp + 0x7c)) < 1.0f) {
        *(f32 *)(wp + 0x7c) = *(f32 *)(wp + 0x80);
    } else {
        *(f32 *)(wp + 0x7c) += (0.125f * (*(f32 *)(wp + 0x80) - *(f32 *)(wp + 0x7c))) * marioGameGetSpeedScale();
    }

    guideDispMain();
    *(f32 *)((u8 *)lbl_80510398 + 0x4c) = *(f32 *)((u8 *)lbl_80510398 + 0x40);
    *(f32 *)((u8 *)lbl_80510398 + 0x50) = *(f32 *)((u8 *)lbl_80510398 + 0x44);
    *(f32 *)((u8 *)lbl_80510398 + 0x54) = *(f32 *)((u8 *)lbl_80510398 + 0x48);
}

void guideDispMain(void) {
    u8 *wp = (u8 *)lbl_80510398;
    u8 *mp = (u8 *)marioGetPtr();

    if (wp[3] & 2U) {
        wp[3] &= ~2U;
        animPoseSetAnim(*(s32 *)(wp + 8), *(const char **)(wp + 0xc), 1);
    }
    animPoseMain(*(s32 *)(wp + 8));

    if (!(wp[2] & 1U)) {
        GuideVec3 pos = *(GuideVec3 *)(wp + 0x40);
        f32 z;
        PSMTX44MultVec((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x94, &pos, &pos);
        z = 5000.0f * pos.z + 5000.0f;
        if (z < 0.0f) {
            z = 0.0f;
        } else if (z > 10000.0f) {
            z = 10000.0f;
        }
        z *= -1.0f;
        dispEntry(*(s32 *)(wp + 0x10), 7, (void (*)(s32, void *))guideDisp, wp, z);
    }

    *(void **)(wp + 0x14) = func_801333b8(wp + 0x40, (f32 *)(wp + 0x18));
    if (!(wp[2] & 1U) && !(*(u16 *)wp & 0x200U) && *(void **)(wp + 0x14) != NULL && !(*(u32 *)mp & 0x02000000U)) {
        f32 r;
        u8 *m2 = (u8 *)marioGetPtr();
        r = 25.0f * *(f32 *)((u8 *)lbl_80510398 + 0x68);
        if (*(u32 *)m2 & 0x02000000U) {
            r = 0.4f * r;
        }
        func_80127f5c(wp + 0x40, wp + 0x64, hitGetAttr(*(void **)(wp + 0x14)), *(f32 *)(wp + 0x18), r);
    }
}

extern void __assert(const char *file, s32 line, const char *cond);

extern const char lbl_803335e8[];
void runMode0Main(u8 *wp);
void runMode0Main(u8 *wp) {
    if (wp[3] & 1U) {
        const char *anim = lbl_803335e8 + 0x18;
        u8 *g = (u8 *)lbl_80510398;
        const char *(*cb)(const char *);
        wp[3] &= ~1U;
        cb = *(const char *(**)(const char *))(g + 0x1c);
        if (cb != NULL) {
            anim = cb(anim);
        }
        if (*(const char **)(g + 0xc) == NULL || strcmp(*(const char **)(g + 0xc), anim) != 0) {
            *(const char **)(g + 0xc) = anim;
            g[3] |= 2U;
        }
    }
}

void guideEnterRunMode(s32 mode);
void guideEnterRunMode(s32 mode) {
    u8 *g = (u8 *)lbl_80510398;
    if (((mode >= 0 && mode < 6) ? 1 : 0) == 0) {
        __assert(lbl_803335e8 + 0x30, 0x425, lbl_803335e8 + 0x38);
    }
    if (*(s32 *)(g + 0x20) == mode) {
        return;
    }
    if (*(s32 *)(g + 0x20) != 5) {
        *(s32 *)(g + 0x24) = *(s32 *)(g + 0x20);
    }
    *(s32 *)(g + 0x20) = mode;
    g[3] |= 1U;
}

#ifdef __cplusplus
}
#endif

extern "C" {
void runMode1Main(u8 *wp);

void runMode1Main(u8 *wp) {
    const char *anim;
    marioGetPtr();
    if (wp[3] & 1U) {
        u8 *g = (u8 *)lbl_80510398;
        anim = lbl_803335e8 + 0x14;
        wp[3] &= ~1U;
        *(f32 *)(wp + 0x70) = 0.0f;
        {
            const char *(*cb)(const char *) = *(const char *(**)(const char *))(g + 0x1c);
            if (cb != NULL) {
                anim = cb(anim);
            }
        }
        if (*(const char **)(g + 0xc) == NULL || strcmp(*(const char **)(g + 0xc), anim) != 0) {
            *(const char **)(g + 0xc) = anim;
            g[3] |= 2U;
        }
    }
}


/* === Batch: 3 functions (1,756 B) === */
typedef struct { f32 x, y, z; } Vec3;
extern f32 lbl_804265a8[];
extern f32 func_80121f40(void);
extern f32 func_80150378(void);
extern void marioGravityDotProduct(const void *, Vec3 *);
extern void marioApplyGravity(const Vec3 *, void *);
extern s32 evtGetValue(void *, s32);
extern s32 animPoseEntry(const char *, s32);
extern void *animPoseGetAnimBaseDataPtr(s32);
extern void animPoseRelease(s32);
extern f32 func_80118f40(void);
extern f32 angleABf(f32, f32, f32, f32);

void guideReInit(void);
void runMode5Main(u8 *wp);

static inline f32 g_scale_x(f32 v) {
    u8 *m = marioGetPtr();
    if (*(u32 *)m & 0x02000000U) {
        v = 0.4f * v;
    }
    if (*(u16 *)(m + 0x2c) == 0x27 || (*(u32 *)(m + 4) & 0x4000U)) {
        v *= *(f32 *)(m + 0xbc);
    }
    return v;
}

static inline f32 g_scale_y(f32 v) {
    u8 *m = marioGetPtr();
    if (*(u32 *)m & 0x02000000U) {
        v = 0.4f * v;
    }
    if (*(u16 *)(m + 0x2c) == 0x27 || (*(u32 *)(m + 4) & 0x4000U)) {
        v *= *(f32 *)(m + 0xc0);
    }
    return v;
}

static inline f32 g_width(void) {
    u8 *m = marioGetPtr();
    f32 w = 25.0f * *(f32 *)(lbl_80510398 + 0x64);
    if (*(u32 *)m & 0x02000000U) {
        w = 0.4f * w;
    }
    return w;
}

void func_8012167c(void) {
    u8 *mp = marioGetPtr();
    u8 *g = lbl_80510398;
    f32 dx, dy;
    f32 s, c;
    Vec3 out, gpos;

    {
        u8 *m = marioGetPtr();
        dx = 12.5f + (10.0f + lbl_804265a8[*(s8 *)(m + 0x38)]);
    }
    dx += func_80121f40();
    dx = g_scale_x(dx);
    {
        u8 *m = marioGetPtr();
        dy = 10.0f + lbl_804265b8[*(s8 *)(m + 0x38)];
    }
    dy = g_scale_y(dy);

    if (0.5f * g_width() + dx > *(f32 *)(mp + 0x22c)) {
        f32 w = g_width();
        if (*(f32 *)(mp + 0x22c) > 10.0f + w) {
            dx = *(f32 *)(mp + 0x22c) - 12.5f;
        } else {
            dy = *(f32 *)(mp + 0x1a0) * *(f32 *)(mp + 0xc0) + 10.0f;
            dx = 5.0f;
        }
        dx = g_scale_x(dx);
        dy = g_scale_y(dy);
    }

    sincosf(func_80150378(), &s, &c);
    marioGravityDotProduct(mp + 0x5c, &gpos);
    out.x = s * dx + gpos.x;
    out.y = gpos.y + dy;
    out.z = c * dx + gpos.z;
    marioApplyGravity(&out, g + 0x58);
}

static inline void g_set_anim_inline(const char *anim) {
    u8 *g = lbl_80510398;
    const char *(*cb)(const char *) = *(const char *(**)(const char *))(g + 0x1c);
    if (cb != NULL) {
        anim = cb(anim);
    }
    if (*(const char **)(g + 0xc) == NULL || strcmp(*(const char **)(g + 0xc), anim) != 0) {
        *(const char **)(g + 0xc) = anim;
        g[3] |= 2U;
    }
}

void guideReInit(void) {
    u8 *g = lbl_80510398;
    u8 *mp = marioGetPtr();
    u16 savedFlag = (u16)(*(u16 *)lbl_80510398 & 0x80U);
    s32 poseId = *(s32 *)(g + 8);
    memset(g, 0, 0xb4);
    *(u16 *)lbl_80510398 = (u16)(savedFlag | 1U);
    if (poseId < 0) {
        if (evtGetValue(NULL, -0x0a21fe80) <= 0x1a5) {
            poseId = animPoseEntry(lbl_803335e8, 2);
        } else {
            poseId = animPoseEntry(lbl_803335e8 + 0xa, 2);
        }
    } else {
        u8 *base = (u8 *)animPoseGetAnimBaseDataPtr(poseId);
        if (evtGetValue(NULL, -0x0a21fe80) <= 0x1a5) {
            if (strcmp((const char *)(base + 4), lbl_803335e8 + 0xa) == 0) {
                animPoseRelease(poseId);
                poseId = animPoseEntry(lbl_803335e8, 2);
            }
        } else {
            if (strcmp((const char *)(base + 4), lbl_803335e8) == 0) {
                animPoseRelease(poseId);
                poseId = animPoseEntry(lbl_803335e8 + 0xa, 2);
            }
        }
    }
    *(s32 *)(g + 8) = poseId;
    *(s32 *)(g + 0x10) = 5;
    if (*(u32 *)(mp + 4) & 0x4000U) {
        Vec3 sc = {0.1f, 0.1f, 0.1f};
        *(Vec3 *)(g + 0x64) = sc;
    } else {
        Vec3 sc = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(g + 0x64) = sc;
    }
    {
        u8 *g2 = lbl_80510398;
        s32 cur = *(s32 *)(g2 + 0x20);
        if (cur != 2) {
            if (cur != 5) {
                *(s32 *)(g2 + 0x24) = cur;
            }
            *(s32 *)(g2 + 0x20) = 2;
            g2[3] |= 1U;
        }
    }
    g_set_anim_inline(lbl_803335e8 + 0x14);
}

void runMode5Main(u8 *wp) {
    Vec3 delta;
    Vec3 gdir;
    if (wp[3] & 1U) {
        wp[3] &= ~1U;
        if (*(f32 *)(wp + 0x70) > 0.5f + func_80118f40()) {
            g_set_anim_inline(lbl_803335e8 + 0x1c);
        } else {
            g_set_anim_inline(lbl_803335e8 + 0x20);
        }
    }
    PSVECScale((const f32 *)(wp + 0x34), (f32 *)&delta, *(f32 *)(wp + 0x70) * marioGameGetSpeedScale());
    PSVECAdd((const f32 *)(wp + 0x40), (const f32 *)&delta, (f32 *)(wp + 0x40));
    marioGravityDotProduct(wp + 0x34, &gdir);
    *(f32 *)(wp + 0x78) = angleABf(0.0f, 0.0f, gdir.x, gdir.z);
    *(f32 *)(wp + 0x30) -= marioGameGetSpeedScale();
    if (*(f32 *)(wp + 0x30) <= 0.0f) {
        s32 prevMode = *(s32 *)(wp + 0x24);
        u8 *g = lbl_80510398;
        *(f32 *)(wp + 0x30) = 0.0f;
        *(f32 *)(wp + 0x70) = 0.0f;
        if (!((prevMode >= 0 && prevMode < 6) ? 1 : 0)) {
            __assert(lbl_803335e8 + 0x30, 0x425, lbl_803335e8 + 0x38);
        }
        if (*(s32 *)(g + 0x20) != prevMode) {
            if (*(s32 *)(g + 0x20) != 5) {
                *(s32 *)(g + 0x24) = *(s32 *)(g + 0x20);
            }
            *(s32 *)(g + 0x20) = prevMode;
            g[3] |= 1U;
        }
    }
}


extern f32 PSVECDistance(const f32 *, const f32 *);
extern void PSVECSubtract(const f32 *, const f32 *, f32 *);

extern f32 func_801317a0(void);

void runMode3Main(u8 *wp);
void runMode3Main(u8 *wp) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 target, scaled, delta;
    f32 s, c;
    f32 rad, yoff;
    if (wp[3] & 1U) {
        wp[3] &= ~1U;
        *(s32 *)(wp + 0x28) = 0;
        *(f32 *)(wp + 0x70) = *(f32 *)(mp + 0x150);
        g_set_anim_inline(lbl_803335e8 + 0x20);
    }
    rad = 3.0f;
    yoff = (5.0f + *(f32 *)(mp + 0x1a0)) * *(f32 *)(mp + 0xc0);
    if (*(u32 *)mp & 0x02000000U) {
        yoff = 0.4f * yoff;
    }
    sincosf(180.0f + func_8015051c(*(f32 *)(mp + 0x180)), &s, &c);
    PSVECScale((const f32 *)(mp + 0x1364), (f32 *)&scaled, s * rad);
    PSVECAdd((const f32 *)(mp + 0x5c), (const f32 *)&scaled, (f32 *)&target);
    PSVECScale((const f32 *)(mp + 0x1370), (f32 *)&scaled, yoff);
    PSVECAdd((const f32 *)&target, (const f32 *)&scaled, (f32 *)&target);
    PSVECScale((const f32 *)(mp + 0x137c), (f32 *)&scaled, c * rad);
    PSVECAdd((const f32 *)&target, (const f32 *)&scaled, (f32 *)&target);

    switch (*(s32 *)(wp + 0x28)) {
        case 0: {
            f32 dist = PSVECDistance((const f32 *)(wp + 0x40), (const f32 *)&target);
            if (dist <= 2.0f) {
                *(Vec3 *)(wp + 0x40) = target;
                *(f32 *)(wp + 0x7c) = reviseAngle(*(f32 *)(mp + 0x180));
                g_set_anim_inline(lbl_803335e8 + 0x2c);
                *(f32 *)(wp + 0x2c) = 0.0f;
                (*(s32 *)(wp + 0x28))++;
            } else {
                *(f32 *)(wp + 0x70) = 0.1f * dist;
                PSVECSubtract((const f32 *)&target, (const f32 *)(wp + 0x40), (f32 *)&delta);
                PSVECNormalize((const f32 *)&delta, (f32 *)&delta);
                PSVECScale((const f32 *)&delta, (f32 *)&delta, *(f32 *)(wp + 0x70));
                PSVECAdd((const f32 *)&delta, (const f32 *)(wp + 0x40), (f32 *)(wp + 0x40));
                *(f32 *)(wp + 0x78) = angleABf(
                    0.0f,
                    0.0f,
                    PSVECDotProduct((const f32 *)(mp + 0x1364), (const f32 *)&delta),
                    PSVECDotProduct((const f32 *)(mp + 0x137c), (const f32 *)&delta)
                );
                *(f32 *)(wp + 0x7c) = reviseAngle(270.0f - *(f32 *)(wp + 0x78));
            }
            break;
        }
        case 1:
            *(Vec3 *)(wp + 0x40) = target;
            *(f32 *)(wp + 0x7c) = reviseAngle(*(f32 *)(mp + 0x180));
            *(f32 *)(wp + 0x2c) += marioGameGetSpeedScale();
            if (*(f32 *)(wp + 0x2c) >= 600.0f) {
                u8 *g = lbl_80510398;
                s32 cur = *(s32 *)(g + 0x20);
                if (cur != 4) {
                    if (cur != 5) {
                        *(s32 *)(g + 0x24) = cur;
                    }
                    *(s32 *)(g + 0x20) = 4;
                    g[3] |= 1U;
                }
            }
            break;
    }
}

void runMode4Main(u8 *wp);
void runMode4Main(u8 *wp) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 target, delta, scaled;
    f32 s, c;
    f32 rad, yoff;
    if (wp[3] & 1U) {
        wp[3] &= ~1U;
        g_set_anim_inline(lbl_803335e8 + 0x20);
        *(f32 *)(wp + 0x98) = 0.0f;
        *(f32 *)(wp + 0x70) = 1.5f;
        *(s32 *)(wp + 0x28) = 0;
    }
    mp = (u8 *)mp;
    *(f32 *)(wp + 0x98) += 1.5f * marioGameGetSpeedScale();
    if (*(f32 *)(wp + 0x98) >= 360.0f) {
        *(f32 *)(wp + 0x98) -= 360.0f;
    }
    rad = func_801317a0();
    yoff = (5.0f + *(f32 *)(mp + 0x1a0)) * *(f32 *)(mp + 0xc0);
    if (*(u32 *)mp & 0x02000000U) {
        yoff = 0.4f * yoff;
    }
    if (rad > 20.0f) {
        rad = 20.0f;
    }
    sincosf(*(f32 *)(wp + 0x98), &s, &c);
    PSVECScale((const f32 *)(mp + 0x1364), (f32 *)&scaled, s * rad);
    PSVECAdd((const f32 *)(mp + 0x5c), (const f32 *)&scaled, (f32 *)&target);
    PSVECScale((const f32 *)(mp + 0x1370), (f32 *)&scaled, yoff);
    PSVECAdd((const f32 *)&target, (const f32 *)&scaled, (f32 *)&target);
    PSVECScale((const f32 *)(mp + 0x137c), (f32 *)&scaled, c * rad);
    PSVECAdd((const f32 *)&target, (const f32 *)&scaled, (f32 *)&target);

    switch (*(s32 *)(wp + 0x28)) {
        case 0: {
            f32 dist = PSVECDistance((const f32 *)(wp + 0x40), (const f32 *)&target);
            if (dist <= 5.0f) {
                *(Vec3 *)(wp + 0x40) = target;
                *(f32 *)(wp + 0x70) = 1.5f;
                *(f32 *)(wp + 0x78) = reviseAngle(90.0f + *(f32 *)(wp + 0x98));
                *(f32 *)(wp + 0x2c) = 0.0f;
                (*(s32 *)(wp + 0x28))++;
            } else {
                *(f32 *)(wp + 0x70) = 0.1f * dist;
                PSVECSubtract((const f32 *)&target, (const f32 *)(wp + 0x40), (f32 *)&delta);
                PSVECNormalize((const f32 *)&delta, (f32 *)&delta);
                PSVECScale((const f32 *)&delta, (f32 *)&delta, *(f32 *)(wp + 0x70));
                PSVECAdd((const f32 *)&delta, (const f32 *)(wp + 0x40), (f32 *)(wp + 0x40));
                *(f32 *)(wp + 0x78) = angleABf(
                    0.0f,
                    0.0f,
                    PSVECDotProduct((const f32 *)(mp + 0x1364), (const f32 *)&delta),
                    PSVECDotProduct((const f32 *)(mp + 0x137c), (const f32 *)&delta)
                );
            }
            break;
        }
        case 1:
            *(Vec3 *)(wp + 0x40) = target;
            *(f32 *)(wp + 0x78) = reviseAngle(90.0f + *(f32 *)(wp + 0x98));
            *(f32 *)(wp + 0x2c) += marioGameGetSpeedScale();
            if (*(f32 *)(wp + 0x2c) >= 600.0f) {
                u8 *g = lbl_80510398;
                s32 cur = *(s32 *)(g + 0x20);
                if (cur != 3) {
                    if (cur != 5) {
                        *(s32 *)(g + 0x24) = cur;
                    }
                    *(s32 *)(g + 0x20) = 3;
                    g[3] |= 1U;
                }
            }
            break;
    }
    *(f32 *)(wp + 0x7c) = reviseAngle((270.0f - *(f32 *)(wp + 0x78)) + *(f32 *)(mp + 0x170));
}


extern f32 func_80113cfc(void);
extern f32 func_80118f80(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

static inline void guideSetAnim_in(const char *name) {
    u8 *g = lbl_80510398;
    const char *(*cb)(const char *) = *(const char *(**)(const char *))(g + 0x1c);
    if (cb != NULL) {
        name = cb(name);
    }
    if (*(const char **)(g + 0xc) == NULL || strcmp(*(const char **)(g + 0xc), name) != 0) {
        *(const char **)(g + 0xc) = name;
        g[3] |= 2U;
    }
}

void runMode2Main(u8 *wp);
void runMode2Main(u8 *wp) {
    u8 *mp = marioGetPtr();
    f32 vSpd1;
    f32 vSpd2;
    f32 maxSpd;
    f32 fastSpd;
    Vec3 step;
    Vec3 curPos;
    Vec3 tgtPos;
    Vec3 marioPos;

    if (*(u16 *)(mp + 0x2c) == 0x45) {
        f32 a = func_80113cfc();
        {
            f32 b = func_80118f80();
            if (b > a) {
                a = b;
            }
        }
        maxSpd = (0.1f + a) * marioGameGetSpeedScale();
    } else {
        f32 scale = marioGameGetSpeedScale();
        f32 tmp = 0.1f + func_80118f80();
        maxSpd = tmp * scale;
    }

    fastSpd = 15.0f * marioGameGetSpeedScale();
    vSpd1 = 4.0f * marioGameGetSpeedScale();
    vSpd2 = 15.0f * marioGameGetSpeedScale();

    if (*(u32 *)mp & 0x02000000U) {
        fastSpd *= 0.4f;
        vSpd1 *= 0.4f;
        vSpd2 *= 0.4f;
    }

    if (wp[3] & 1U) {
        wp[3] &= ~1U;
        *(u16 *)wp &= ~4U;
        *(f32 *)(wp + 0x70) = 0.0f;
        *(f32 *)(wp + 0x74) = 0.0f;
    }

    if (PSVECDistance((const f32 *)(wp + 0x40), (const f32 *)(wp + 0x58)) > 500.0f) {
        Vec3 diff;
        PSVECSubtract((const f32 *)(wp + 0x40), (const f32 *)(wp + 0x58), (f32 *)&diff);
        PSVECNormalize((const f32 *)&diff, (f32 *)&diff);
        PSVECScale((const f32 *)&diff, (f32 *)&diff, 500.0f);
        PSVECAdd((const f32 *)(wp + 0x58), (const f32 *)&diff, (f32 *)(wp + 0x40));
    }

    marioGravityDotProduct(wp + 0x40, &curPos);
    marioGravityDotProduct(wp + 0x58, &tgtPos);
    marioGravityDotProduct(mp + 0x5c, &marioPos);

    if (*(u16 *)wp & 4U) {
        Vec3 pt;
        f32 dist;
        f32 spd;
        func_80121bcc((f32 *)&pt);
        dist = PSVECDistance((const f32 *)&pt, (const f32 *)(wp + 0x40));
        if (dist < 0.5f) {
            spd = 0.0f;
        } else if (dist < 150.0f) {
            spd = 0.5f + ((0.5f * maxSpd - 0.5f) * (dist - 0.5f)) / 149.5f;
        } else {
            spd = maxSpd;
        }

        if (spd) {
            if (dist <= spd) {
                *(f32 *)(wp + 0x70) = dist;
                *(f32 *)(wp + 0x78) = angleABf(curPos.x, curPos.z, marioPos.x, marioPos.z);
                *(f32 *)(wp + 0x40) = pt.x;
                *(f32 *)(wp + 0x44) = pt.y;
                *(f32 *)(wp + 0x48) = pt.z;
            } else {
                *(f32 *)(wp + 0x70) = spd;
                *(f32 *)(wp + 0x78) = angleABf(curPos.x, curPos.z, marioPos.x, marioPos.z);
                PSVECSubtract((const f32 *)&pt, (const f32 *)(wp + 0x40), (f32 *)&step);
                PSVECNormalize((const f32 *)&step, (f32 *)&step);
                PSVECScale((const f32 *)&step, (f32 *)&step, *(f32 *)(wp + 0x70));
                PSVECAdd((const f32 *)(wp + 0x40), (const f32 *)&step, (f32 *)(wp + 0x40));
            }
            if (*(f32 *)(wp + 0x70) > 0.5f + func_80118f40()) {
                guideSetAnim_in(lbl_803335e8 + 0x1c);
            } else {
                guideSetAnim_in(lbl_803335e8 + 0x20);
            }
        } else {
            *(f32 *)(wp + 0x70) = 0.0f;
            *(f32 *)(wp + 0x40) = pt.x;
            *(f32 *)(wp + 0x44) = pt.y;
            *(f32 *)(wp + 0x48) = pt.z;
            guideSetAnim_in(lbl_803335e8 + 0x24);
        }

        if (strcmp(*(const char **)(mp + 0x1c), lbl_803335e8 + 0x28) != 0) {
            *(u16 *)wp &= ~4U;
        }
        return;
    }

    {
        f32 dist = distABf(curPos.x, curPos.z, tgtPos.x, tgtPos.z);
        f32 spd;
        if (*(f32 *)(mp + 0x148) > 0.0f) {
            if (dist < maxSpd) {
                spd = dist;
            } else if (dist < 150.0f) {
                spd = maxSpd;
            } else if (dist < 250.0f) {
                { f32 diff = fastSpd - maxSpd; spd = maxSpd + (diff * (dist - 150.0f)) / 100.0f; }
            } else {
                spd = fastSpd;
            }
        } else {
            if (dist <= 0.0f) {
                spd = 0.0f;
            } else if (dist < 0.5f) {
                spd = 0.5f;
            } else if (dist < 50.0f) {
                spd = 0.5f + ((maxSpd - 0.5f) * (dist - 0.5f)) / 49.5f;
            } else if (dist < 150.0f) {
                spd = maxSpd;
            } else if (dist < 250.0f) {
                { f32 diff = fastSpd - maxSpd; spd = maxSpd + (diff * (dist - 150.0f)) / 100.0f; }
            } else {
                spd = fastSpd;
            }
        }

        if (spd > 0.0f) {
            if (dist <= spd) {
                *(f32 *)(wp + 0x70) = dist;
                *(f32 *)(wp + 0x78) = angleABf(curPos.x, curPos.z, marioPos.x, marioPos.z);
                curPos.x = tgtPos.x;
                curPos.z = tgtPos.z;
            } else {
                *(f32 *)(wp + 0x70) = spd;
                *(f32 *)(wp + 0x78) = angleABf(curPos.x, curPos.z, tgtPos.x, tgtPos.z);
                step.x = (f32)sin(*(f32 *)(wp + 0x78) * 0.017453292f);
                step.y = 0.0f;
                step.z = -(f32)cos(0.017453292f * *(f32 *)(wp + 0x78));
                PSVECScale((const f32 *)&step, (f32 *)&step, *(f32 *)(wp + 0x70));
                PSVECAdd((const f32 *)&curPos, (const f32 *)&step, (f32 *)&curPos);
            }
            if (*(f32 *)(wp + 0x70) > 0.5f + func_80118f40()) {
                guideSetAnim_in(lbl_803335e8 + 0x1c);
            } else {
                guideSetAnim_in(lbl_803335e8 + 0x20);
            }
        } else {
            *(f32 *)(wp + 0x70) = 0.0f;
            curPos.x = tgtPos.x;
            curPos.z = tgtPos.z;
            if (*(const char **)(mp + 0x1c) != NULL && strcmp(*(const char **)(mp + 0x1c), lbl_803335e8 + 0x28) == 0) {
                *(u16 *)wp |= 4U;
            } else {
                guideSetAnim_in(lbl_803335e8 + 0x14);
            }
        }
    }

    {
        s32 grounded;
        f32 vspd;
        f32 absDy;
        f32 dy;

        if (*(u32 *)(mp + 4) & 0x00400000U) {
            grounded = (0.0f == *(f32 *)(mp + 0x1358));
        } else {
            grounded = (*(s32 *)(mp + 0x1c4) != 0);
        }

        dy = tgtPos.y - curPos.y;
        absDy = __fabsf(dy);
        if (0.0f == absDy) {
            vspd = 0.0f;
        } else if (absDy < 1.0f) {
            vspd = 0.5f;
        } else if (absDy < 50.0f) {
            vspd = 0.5f + ((vSpd1 - 0.5f) * (absDy - 1.0f)) / 49.0f;
        } else if (absDy < 100.0f) {
            vspd = vSpd1;
        } else if (absDy < 250.0f) {
            { f32 diff = vSpd2 - vSpd1; vspd = vSpd1 + (diff * (absDy - 100.0f)) / 150.0f; }
        } else {
            vspd = vSpd2;
        }

        if (grounded != 0) {
            if (__fabsf(dy) > __fabsf(*(f32 *)(wp + 0x74))) {
                if (dy > 0.0f) {
                    *(f32 *)(wp + 0x74) = vspd;
                } else if (dy < 0.0f) {
                    *(f32 *)(wp + 0x74) = -vspd;
                } else {
                    *(f32 *)(wp + 0x74) = 0.0f;
                }
            } else {
                *(f32 *)(wp + 0x74) = dy;
                *(u16 *)wp |= 2U;
            }
            curPos.y += *(f32 *)(wp + 0x74);
        } else {
            if (dy > 0.0f) {
                *(f32 *)(wp + 0x74) = vspd;
            } else if (dy < 0.0f) {
                *(f32 *)(wp + 0x74) = -vspd;
            } else {
                *(f32 *)(wp + 0x74) = 0.0f;
            }
            curPos.y += *(f32 *)(wp + 0x74);
        }
    }

    marioApplyGravity(&curPos, (Vec3 *)(wp + 0x40));
}

}
