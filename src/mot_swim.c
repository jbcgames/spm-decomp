#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif
extern s32 func_801143c8(u8 *a, s32 b, s32 c, s32 d, s32 e);
extern s32 func_80114598(u8 *a, s32 b, s32 c, s32 d, s32 e);
extern void func_801147c0(void *a);
void func_80114968(s32 arg);
void func_80115fd4(void);


extern f32 lbl_80426320[];

extern void *memset(void *dst, s32 val, u32 n);
extern void *__memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void *ptr);
extern u8 *marioGetPtr(void);
extern void marioChgMot(s32 mot);
extern void effSoftDelete(void *eff);
extern void animPoseRelease(s32 id);
extern void func_80114968(s32 arg0);
extern void func_80144ebc(void *p);
extern void func_80144bbc(f32 a, f32 b, f32 c, f32 d);
extern f32 func_80131ad4(void);
extern void func_8012b018(s32 a, f32 b);
extern void func_8012cbcc(void);
extern void func_8012cc38(void);
extern s32 func_8025241c(s32 a);
extern f32 func_80118f40(void);

f32 func_80112af8(void);
f32 func_80112b08(void);
void func_80112b18(void);
void func_8011346c(u8 *mp);
s32 func_80113cb0(void);
f32 func_80113cfc(void);
void func_80113ea4(void);
void func_8011400c(u8 *p, s32 type);
void func_80114054(void);
void func_80114af0(void);
void *func_80115970(void);
s32 func_801159a8(void);
void *func_801159f4(void);
void func_80115a48(u8 *p);
s32 func_80115a70(void);
s32 func_80115b04(void);
s32 func_80115b98(void);
s32 func_80115d84(void);
u8 func_801161b0(void);
s32 func_80116224(void);
void func_8011727c(u8 *mp);
void func_801174ec(void);
s32 func_801177e4(void);
s32 func_80117ae8(void);
f32 func_80117c78(void);
s32 func_80117d18(void);

f32 func_80112af8(void) {
    return lbl_80426320[5];
}

f32 func_80112b08(void) {
    return lbl_80426320[6];
}

void func_80112b18(void) {
    u8 *p = marioGetPtr() + 0xcd8;
    func_80144ebc(p);
    *(f32 *)(p + 0x20) = lbl_80426320[1];
    *(f32 *)(p + 0x24) = lbl_80426320[2];
    *(f32 *)(p + 0x28) = lbl_80426320[3];
    if (*(u16 *)(marioGetPtr() + 0x2c) == 0x4b) {
        *(f32 *)(p + 0x1c) *= 2.0f / 9.0f;
        *(f32 *)(p + 0x20) *= 2.0f / 9.0f;
        *(f32 *)(p + 0x24) *= 2.0f / 9.0f;
        *(f32 *)(p + 0x28) *= 2.0f / 9.0f;
    }
    func_80144bbc(*(f32 *)(p + 0x1c), *(f32 *)(p + 0x20), *(f32 *)(p + 0x24), *(f32 *)(p + 0x28));
}

void func_8011346c(u8 *mp) {
    if (*(s32 *)(mp + 0x3ac) == 4) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    *(f32 *)(mp + 0x194) = func_80131ad4();
    if (*(u16 *)(mp + 0x2c) != 3) {
        *(u32 *)(mp + 4) &= ~0x20000000U;
    }
    if (*(s32 *)(mp + 0x3c) >= 30) {
        if (!(*(u32 *)(mp + 4) & 0x40000U)) {
            func_8012b018(2, 75.0f);
        }
        *(u32 *)mp &= ~0x80U;
        *(f32 *)(mp + 0x1478) = 0.0f;
        *(volatile u32 *)(mp + 4) &= ~0x10000000U;
        *(u32 *)(mp + 8) &= ~0x100U;
        *(volatile u32 *)(mp + 4) &= ~0x40000U;
    }
}

s32 func_80113cb0(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x45) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) >= 30;
}

f32 func_80113cfc(void) {
    u8 *mp = marioGetPtr();
    f32 v;
    if (func_80113cb0()) {
        return 2.0f;
    }
    v = *(f32 *)(mp + 0x158);
    if (*(u32 *)(mp + 4) & 0x4000U) {
        v *= 0.75f;
    }
    if (*(u32 *)(mp + 0x10) & 2U) {
        v *= 0.5f;
    }
    if (*(f32 *)(mp + 0x164) != 0.0f) {
        v *= *(f32 *)(mp + 0x164);
    }
    return v;
}

void func_80113ea4(void) {
    u8 *mp = marioGetPtr();
    if (!(*(u32 *)(mp + 4) & 0x4000U)) {
        s32 hit = 0;
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                *(f32 *)(mp + 0x194) = 24.0f;
                hit = 1;
                break;
            case 3:
                *(f32 *)(mp + 0x194) = 22.0f;
                hit = 1;
                break;
        }
        if (hit && (*(u32 *)mp & 0x02000000U)) {
            *(f32 *)(mp + 0x194) = 0.4f * *(f32 *)(mp + 0x194);
        }
    }
}

#pragma dont_inline on
void func_8011400c(u8 *p, s32 type) {
    u8 *sub = p + 0x10;
    *(u8 **)(p + 0xc) = sub;
    *(s32 *)p = type;
    if (type != 0) {
        *(s32 *)(p + 4) = 4;
        *(u8 **)(p + 8) = sub + 0x6c;
        *(s32 *)(sub + 0x50) = *(s32 *)(sub + 0x30) = *(s32 *)(sub + 0x10) = -1;
    } else {
        *(u8 **)(p + 8) = sub;
        *(s32 *)(p + 4) = 4;
    }
}
#pragma dont_inline reset

#pragma dont_inline on
void func_80114054(void) {
    u8 *mp = marioGetPtr();
    u8 *buf;
    s32 flag = (s32)((*(u32 *)(mp + 0xc) >> 5) & 1U);
    u32 sz = 0xd0U;
    if (flag) {
        sz = 0x4fcU;
    }
    buf = (u8 *)__memAlloc(0, sz);
    memset(buf, 0, 4);
    func_8011400c(buf, flag);
    *(u8 **)(mp + 0x35c) = buf;
    *(u32 *)(mp + 0xc) &= ~0x20U;
    if (flag) {
        func_8012cbcc();
    } else {
        func_8012cc38();
    }
}
#pragma dont_inline reset
#pragma dont_inline off

void func_80114af0(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        func_80114968(1);
    }
}

void *func_80115970(void) {
    u8 *mp = marioGetPtr();
    return (*(u32 *)(mp + 4) & 0x00400000U) ? *(void **)(mp + 0x35c) : NULL;
}

s32 func_801159a8(void) {
    u8 *w = (u8 *)func_80115970();
    return (*(s32 *)w != 0) ? 0x18 : 4;
}

void *func_801159f4(void) {
    u8 *w = (u8 *)func_80115970();
    if (*(s32 *)w != 0) {
        return *(u8 **)(w + 0xc) + 0x6c;
    }
    return *(u8 **)(w + 0xc);
}

void func_80115a48(u8 *p) {
    *(u32 *)p &= ~1U;
    if (*(s8 *)(p + 4) == 0) {
        effSoftDelete(*(void **)(p + 0x28));
    } else {
        animPoseRelease(*(s32 *)(p + 0x28));
    }
}

static inline u8 *swimGetSub(void) {
    u8 *w = (u8 *)func_80115970();
    if (w == NULL) {
        return NULL;
    }
    if (*(s32 *)w != 0) {
        return *(u8 **)(w + 0xc);
    }
    return NULL;
}

s32 func_80115a70(void) {
    u8 *sub = swimGetSub();
    if (sub == NULL) {
        return 0;
    }
    if (*(s8 *)sub >= 2) {
        return 0;
    }
    (*(s8 *)sub)++;
    return 1;
}

s32 func_80115b04(void) {
    u8 *sub = swimGetSub();
    if (sub == NULL) {
        return 0;
    }
    if (*(s8 *)(sub + 1) >= 1) {
        return 0;
    }
    (*(s8 *)(sub + 1))++;
    return 1;
}

s32 func_80115b98(void) {
    u8 *sub = swimGetSub();
    if (sub == NULL) {
        return 0;
    }
    if (*(s8 *)(sub + 2) >= 2) {
        return 0;
    }
    (*(s8 *)(sub + 2))++;
    if (*(s8 *)(sub + 2) > 1) {
        *(u8 *)(sub + 7) = 0;
    }
    return 1;
}

s32 func_80115d84(void) {
    u8 *sub = swimGetSub();
    if (sub == NULL) {
        return 0;
    }
    if (*(s32 *)(sub + 8) == 0) {
        *(s32 *)(sub + 8) = func_8025241c(0);
    }
    *(s8 *)(sub + 4) = 3;
    return 1;
}

u8 func_801161b0(void) {
    u8 *sub = swimGetSub();
    return (sub != NULL) ? *(u8 *)(sub + 5) : (u8)0;
}

s32 func_80116224(void) {
    u8 *sub = swimGetSub();
    if (sub == NULL) {
        return 0;
    }
    return *(s8 *)(sub + 4) > 0;
}

void func_8011727c(u8 *mp) {
    if (*(s32 *)(mp + 0x3ac) == 4) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    *(u32 *)(mp + 0xc) &= ~0x20U;
    *(f32 *)(mp + 0x194) = func_80131ad4();
    if (*(s32 *)(mp + 0x3c) >= 10 && *(s32 *)(mp + 0x3c) < 20) {
        if (!(*(u32 *)(mp + 4) & 0x40000U)) {
            func_8012b018(2, 75.0f);
        }
        *(f32 *)(mp + 0x1478) = 0.0f;
    }
    *(u32 *)(mp + 4) &= ~0x40000U;
}

void func_801174ec(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        u8 *p;
        u8 *w = *(u8 **)(mp + 0x35c);
        if (*(s32 *)w != 0) {
            s32 i;
            u8 *sub = *(u8 **)(w + 0xc);
            p = sub;
            for (i = 0; i < *(s8 *)(sub + 3); i++) {
                if (*(s32 *)(p + 0x10) >= 0) {
                    animPoseRelease(*(s32 *)(p + 0x10));
                    *(s32 *)(p + 0x10) = -1;
                }
                p += 0x20;
            }
        }
        __memFree(0, w);
        *(void **)(mp + 0x35c) = NULL;
        *(u32 *)(mp + 4) &= ~0x00400000U;
        marioChgMot(0);
    }
}

s32 func_801177e4(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x46) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3c) < 10) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) < 20;
}

s32 func_80117ae8(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x46) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) >= 20;
}

f32 func_80117c78(void) {
    u8 *w = (u8 *)func_80115970();
    f32 mult;
    if (w == NULL) {
        mult = 1.0f;
    } else if (*(s32 *)w == 0) {
        mult = 1.0f;
    } else {
        s8 v = *(s8 *)*(u8 **)(w + 0xc);
        if (v == 0) {
            mult = 1.0f;
        } else if (v == 1) {
            mult = 2.0f;
        } else {
            mult = 3.0f;
        }
    }
    { f32 v = func_80118f40(); return v * mult; }
}

s32 func_80117d18(void) {
    return 0;
}


extern void effDelete(void * eff);
extern f32 marioGetScale(void);
extern f32 reviseAngle(f32 angle);
extern f32 func_801504e8(f32 angle);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void animPoseDrawMtx(s32 id, const f32 mtx[3][4], f32 rotY, s32 mode, f32 scale);
extern void func_80252844(void * eff, s32 val);

s32 func_80115f00(void);
void * func_80113f34(u8 * work);
void func_80115e20(void);
void func_8011574c(s32 camId, u8 * entry);
void func_801162a8(void);
void func_80115838(s32 camId, u8 * entry);
void func_80117b34(void);

static inline u8 * getSwimSubWork(void) {
    u8 * mp = marioGetPtr();
    u8 * w = (*(u32 *)(mp + 4) & 0x00400000U) ? *(u8 **)(mp + 0x35c) : NULL;
    if (w == NULL) {
        return NULL;
    }
    if (*(s32 *)w != 0) {
        return *(u8 **)(w + 0xc);
    }
    return NULL;
}

s32 func_80115f00(void) {
    u8 * sub = getSwimSubWork();
    if (sub == NULL) {
        return 0;
    }
    if (*(s8 *)(sub + 0) > 0) return 1;
    if (*(s8 *)(sub + 1) > 0) return 1;
    if (*(s8 *)(sub + 2) > 0) return 1;
    if (*(s8 *)(sub + 3) > 0) return 1;
    return *(s8 *)(sub + 4) > 0;
}

void * func_80113f34(u8 * work) {
    u8 * sub = *(u8 **)(work + 0xc);
    u8 * entry = sub + 0x6c;
    s32 i;
    for (i = 0; i < 0x18; i++, entry += 0x30) {
        if (*(u32 *)entry & 1U) {
            *(u32 *)entry &= ~1U;
            if (*(s8 *)(entry + 4) == 0) {
                effSoftDelete(*(void **)(entry + 0x28));
            } else {
                animPoseRelease(*(s32 *)(entry + 0x28));
            }
        }
    }
    if (*(void **)(sub + 8) != NULL) {
        effDelete(*(void **)(sub + 8));
    }
    __memFree(0, work);
    work = (u8 *)__memAlloc(0, 0xd0);
    memset(work, 0, 0xd0);
    func_8011400c(work, 0);
    return work;
}

void func_80115e20(void) {
    u8 * sub = getSwimSubWork();
    if (sub != NULL) {
        u8 * entry = sub;
        s32 i;
        for (i = 0; i < *(s8 *)(sub + 3); entry += 0x20, i++) {
            if (*(s32 *)(entry + 0x10) >= 0) {
                animPoseRelease(*(s32 *)(entry + 0x10));
                *(s32 *)(entry + 0x10) = -1;
            }
        }
        sub[0] = 0;
        sub[1] = 0;
        sub[2] = 0;
        sub[3] = 0;
        sub[4] = 0;
        sub[7] = 0;
    }
}

void func_8011574c(s32 camId, u8 * entry) {
    (void)camId;
    f32 tmp[3][4];
    f32 mtx[3][4];
    f32 scale;
    if (!(*(u32 *)entry & 1U)) {
        return;
    }
    scale = marioGetScale();
    PSMTXScale(mtx, scale, scale, scale);
    if (*(u32 *)entry & 0x20U) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * reviseAngle(180.0f));
        PSMTXConcat(tmp, mtx, mtx);
    }
    PSMTXTrans(tmp, *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10));
    PSMTXConcat(tmp, mtx, mtx);
    animPoseDrawMtx(*(s32 *)(entry + 0x28), mtx, 0.0f, 1, 2.0f);
    animPoseDrawMtx(*(s32 *)(entry + 0x28), mtx, 0.0f, 2, 2.0f);
    animPoseDrawMtx(*(s32 *)(entry + 0x28), mtx, 0.0f, 3, 2.0f);
}

void func_801162a8(void) {
    u8 * sub = getSwimSubWork();
    s32 has = (sub == NULL) ? 0 : (*(s8 *)(sub + 4) > 0);
    if (has) {
        u8 * sub2 = getSwimSubWork();
        (*(s8 *)(sub2 + 4))--;
        if ((s8)(u8)*(s8 *)(sub2 + 4) <= 0) {
            if (*(void **)(sub2 + 8) != NULL) {
                effSoftDelete(*(void **)(sub2 + 8));
                *(void **)(sub2 + 8) = NULL;
            }
        } else {
            if (*(void **)(sub2 + 8) != NULL) {
                func_80252844(*(void **)(sub2 + 8), 2);
            }
        }
    }
}

void func_80115838(s32 camId, u8 * entry) {
    (void)camId;
    f32 tmp[3][4];
    f32 mtx[3][4];
    f32 scale;
    f32 ang;
    if (*(s32 *)(entry + 4) < 0) {
        return;
    }
    scale = marioGetScale();
    PSMTXScale(mtx, scale, scale, scale);
    ang = func_801504e8(*(f32 *)(entry + 0x18));
    if (ang >= 90.0f && ang <= 270.0f) {
        PSMTXScale(tmp, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(tmp, mtx, mtx);
    }
    PSMTXRotRad(tmp, 'Y', 0.017453292f * reviseAngle(*(f32 *)(entry + 0x18) - *(f32 *)(marioGetPtr() + 0x170)));
    PSMTXConcat(tmp, mtx, mtx);
    PSMTXTrans(tmp, *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10), *(f32 *)(entry + 0x14));
    PSMTXConcat(tmp, mtx, mtx);
    animPoseDrawMtx(*(s32 *)(entry + 4), mtx, 0.0f, 1, 1.0f);
    animPoseDrawMtx(*(s32 *)(entry + 4), mtx, 0.0f, 2, 1.0f);
    animPoseDrawMtx(*(s32 *)(entry + 4), mtx, 0.0f, 3, 1.0f);
}

void func_80117b34(void) {
    u8 * mp = marioGetPtr();
    u32 flags4 = *(u32 *)(mp + 4);
    if (flags4 & 0x00004000U) {
        return;
    }
    if (*(s32 *)(mp + 0x3a4) != 0) {
        return;
    }
    if (flags4 & 0x00800000U) {
        return;
    }
    if (!(flags4 & 0x00200000U)) {
        u8 * mp2 = marioGetPtr();
        s32 set;
        if (*(u32 *)(mp2 + 4) & 0x00004000U) {
            return;
        }
        set = 0;
        switch (*(s8 *)(mp2 + 0x38)) {
            case 0:
                *(f32 *)(mp2 + 0x194) = 24.0f;
                set = 1;
                break;
            case 3:
                *(f32 *)(mp2 + 0x194) = 22.0f;
                set = 1;
                break;
        }
        if (set && (*(u32 *)mp2 & 0x02000000U)) {
            *(f32 *)(mp2 + 0x194) = 0.4f * *(f32 *)(mp2 + 0x194);
        }
    } else {
        s32 set = 0;
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                *(f32 *)(mp + 0x194) = 28.0f;
                set = 1;
                break;
            case 1:
                *(f32 *)(mp + 0x194) = 32.0f;
                set = 1;
                break;
            case 3:
                *(f32 *)(mp + 0x194) = 30.0f;
                set = 1;
                break;
        }
        if (set && (*(u32 *)mp & 0x02000000U)) {
            *(f32 *)(mp + 0x194) = 0.4f * *(f32 *)(mp + 0x194);
        }
    }
}


void func_80114968(s32 arg) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *work = *(u8 **)(mp + 0x35c);
    if (!(*(u32 *)(mp + 4) & 0x00200000U)) return;
    if (*(s32 *)work == 0) {
        if (func_801143c8(*(u8 **)(work + 0xc), 4, 0, 0, arg) > 0) {
            func_801147c0(NULL);
        }
    } else {
        u8 *sub = *(u8 **)(work + 0xc);
        s8 nextState = 0;
        s32 hitAny = 0;
        s32 count = *(s8 *)(sub + 3) + 1;
        s32 i;
        s32 res;
        u8 *slot;
        s32 off;
        if ((s32)sub[2] == 1) {
            nextState = (s8)(*(s8 *)(sub + 7) == 0);
        }
        for (i = 0, off = 0; i < count; off += 0x120, i++) {
            slot = (u8 *)(sub + off + 0x6c);
            res = func_801143c8(slot, 4, *(s8 *)(sub + 1), i, arg);
            s32 mode = *(s8 *)(sub + 2);
            if (mode > 0) {
                s32 kind;
                if (mode == 1) {
                    mode |= ((s32)*(s8 *)(sub + 7)) << 16;
                    kind = 1;
                } else {
                    kind = 2;
                }
                {
                    s32 r2 = func_80114598(slot + 0xc0, kind, mode, i, arg);
                    if (r2 > 0) {
                        hitAny = 1;
                    }
                    res += r2;
                }
            }
            if (res > 0) {
                if (i == 0) {
                    func_801147c0(NULL);
                } else {
                    func_801147c0(sub + (i - 1) * 0x20 + 0xc);
                }
            }
        }
        if ((s32)sub[2] == 1 && hitAny != 0) {
            *(s8 *)(sub + 7) = nextState;
        }
    }
}

static inline u8 *get_swim_sub(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *w = (*(u32 *)(mp + 4) & 0x00400000U) ? *(u8 **)(mp + 0x35c) : NULL;
    if (w == NULL) return NULL;
    if (*(s32 *)w != 0) return *(u8 **)(w + 0xc);
    return NULL;
}

static inline s32 _swimHasAnyTimer(void) {
    u8 *sub2 = get_swim_sub();
    if (sub2 == NULL) return 0;
    if (*(s8 *)(sub2 + 0) > 0) return 1;
    if (*(s8 *)(sub2 + 1) > 0) return 1;
    if (*(s8 *)(sub2 + 2) > 0) return 1;
    if (*(s8 *)(sub2 + 3) > 0) return 1;
    return (*(s8 *)(sub2 + 4) > 0) ? 1 : 0;
}

void func_80115fd4(void) {
    u8 *sub = get_swim_sub();
    if (sub == NULL) return;
    if (_swimHasAnyTimer() != 0) {
        if (*(s8 *)(sub + 6) == 0) {
            *(s8 *)(sub + 6) = 3;
        }
        if (*(s8 *)(sub + 5) + *(s8 *)(sub + 6) > 0x40) {
            *(s8 *)(sub + 5) = 0x40;
            *(s8 *)(sub + 6) = -3;
        } else if (*(s8 *)(sub + 5) + *(s8 *)(sub + 6) < 0) {
            *(s8 *)(sub + 5) = 0;
            *(s8 *)(sub + 6) = 3;
        } else {
            *(s8 *)(sub + 5) += *(s8 *)(sub + 6);
        }
    } else {
        if (*(s8 *)(sub + 6) >= 0) {
            *(s8 *)(sub + 6) = -3;
        }
        if (*(s8 *)(sub + 5) + *(s8 *)(sub + 6) < 0) {
            *(s8 *)(sub + 5) = 0;
        } else {
            *(s8 *)(sub + 5) += *(s8 *)(sub + 6);
        }
    }
}


extern f32 func_80118f40(void);
extern s32 marioCheck3d(void);
extern f32 PSVecMag(const void *v);
extern void sincosf(f32 ang, f32 *s, f32 *c);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void PSVECAdd(const void *a, const void *b, void *ab);
extern void PSVECNormalize(const void *src, void *dst);
extern f32 marioGameGetSpeedScale(void);

typedef struct SwimSwimVec {
    f32 x, y, z;
} SwimSwimVec;

void func_801163c8(void);
void func_801163c8(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 dx, dy, dz;
    f32 accel = 0.05f * func_80118f40();
    f32 maxSpd = 1.2f * func_80118f40();
    f32 mult;
    f32 s, c;
    SwimSwimVec v;
    *(u32 *)(mp + 4) &= ~0x20U;
    {
        u8 *m2 = (u8 *)marioGetPtr();
        u8 *hit = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : NULL;
        if (hit == NULL) {
            mult = 1.0f;
        } else if (*(s32 *)hit == 0) {
            mult = 1.0f;
        } else {
            s8 type = **(s8 **)(hit + 0xc);
            if (type == 0) {
                mult = 1.0f;
            } else if (type == 1) {
                mult = 2.0f;
            } else {
                mult = 3.0f;
            }
        }
    }
    accel *= mult;
    maxSpd *= mult;
    if (*(s32 *)(mp + 0x3a4) != 0) {
        accel *= 0.5f;
        maxSpd *= 0.5f;
    }
    if (!marioCheck3d()) {
        SwimSwimVec zero = {0};
        v = zero;
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    }
    if (*(s8 *)(mp + 0x316) != 0 || *(s8 *)(mp + 0x317) != 0 || 0.0f != PSVecMag(&v)) {
        if (!marioCheck3d()) {
            if (*(s8 *)(mp + 0x316) != 0 || *(s8 *)(mp + 0x317) != 0) {
                sincosf(*(f32 *)(mp + 0x374), &s, &c);
                dx = s;
                dy = -c;
            } else {
                dx = 0.0f;
                dy = 0.0f;
            }
            dz = 0.0f;
        } else {
            SwimSwimVec d;
            if (*(s8 *)(mp + 0x316) != 0 || *(s8 *)(mp + 0x317) != 0) {
                sincosf(*(f32 *)(mp + 0x374), &s, &c);
                d.x = s;
                d.z = c;
                if (__fabsf(c) < 0.01f && v.z != 0.0f) {
                    if (v.z > 0.0f) {
                        d.z = -1.0f;
                    } else {
                        d.z = 1.0f;
                    }
                    {
                        f32 len = distABf(0.0f, 0.0f, d.x, d.z);
                        d.x /= len;
                        d.z /= len;
                    }
                }
            } else {
                if (v.z != 0.0f) {
                    d.x = 0.0f;
                    if (v.z > 0.0f) {
                        d.z = -1.0f;
                    } else {
                        d.z = 1.0f;
                    }
                } else {
                    d.x = 0.0f;
                    d.z = 0.0f;
                }
            }
            if (v.x > 0.0f) {
                d.y = 1.0f;
            } else if (v.x < 0.0f) {
                d.y = -1.0f;
            } else {
                d.y = 0.0f;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
        }
        if (dx != 0.0f || dy != 0.0f || dz != 0.0f) {
            if (*(f32 *)(mp + 0x148) == 0.0f) {
                *(f32 *)(mp + 0x148) = accel;
                *(f32 *)(mp + 0x1354) = dx;
                *(f32 *)(mp + 0x1358) = dy;
                *(f32 *)(mp + 0x135c) = dz;
            } else {
                SwimSwimVec cur;
                SwimSwimVec add;
                cur.x = *(f32 *)(mp + 0x1354) * *(f32 *)(mp + 0x148);
                cur.y = *(f32 *)(mp + 0x1358) * *(f32 *)(mp + 0x148);
                cur.z = *(f32 *)(mp + 0x135c) * *(f32 *)(mp + 0x148);
                add.x = dx * accel;
                add.y = dy * accel;
                add.z = dz * accel;
                PSVECAdd(&cur, &add, &cur);
                *(f32 *)(mp + 0x148) = PSVecMag(&cur);
                if (*(f32 *)(mp + 0x148) > maxSpd) {
                    *(f32 *)(mp + 0x148) = maxSpd;
                }
                if (*(f32 *)(mp + 0x148) != 0.0f) {
                    PSVECNormalize(&cur, &cur);
                }
                *(f32 *)(mp + 0x1354) = cur.x;
                *(f32 *)(mp + 0x1358) = cur.y;
                *(f32 *)(mp + 0x135c) = cur.z;
                if (__fabsf(*(f32 *)(mp + 0x1354) - dx) < 0.01f) {
                    *(f32 *)(mp + 0x1354) = dx;
                }
                if (__fabsf(*(f32 *)(mp + 0x1358) - dy) < 0.01f) {
                    *(f32 *)(mp + 0x1358) = dy;
                }
                if (__fabsf(*(f32 *)(mp + 0x135c) - dz) < 0.01f) {
                    *(f32 *)(mp + 0x135c) = dz;
                }
            }
        }
        *(f32 *)(mp + 0x378) = 0.0f;
    } else {
        *(f32 *)(mp + 0x378) += marioGameGetSpeedScale();
        if (*(f32 *)(mp + 0x378) > 30.0f) {
            *(f32 *)(mp + 0x378) = 30.0f;
        }
    }
    *(u32 *)(mp + 4) |= 0x20U;
}


extern const char lbl_80332d20[];
extern void *fairyGetExtra(void);
extern void fairySetAnim(void *fairy, const char *anim);
extern s32 strcmp(const char *a, const char *b);
extern void animPoseSetAnim(s32 id, const char *anim, s32 force);

static inline void _swimSetAnim1(u8 *obj, const char *anim) {
    s32 id = *(s32 *)(obj + 4);
    const char *a = anim;
    if (id < 0) {
        return;
    }
    if (*(const char **)(obj + 8) != NULL && strcmp(*(const char **)(obj + 8), a) == 0) {
        return;
    }
    animPoseSetAnim(id, a, 1);
    *(const char **)(obj + 8) = a;
}

static inline void _swimSetAnim(u8 *obj, const char *anim) {
    const char *a = anim;
    s32 id = *(s32 *)(obj + 4);
    if (id < 0) {
        return;
    }
    if (*(const char **)(obj + 8) != NULL && strcmp(*(const char **)(obj + 8), a) == 0) {
        return;
    }
    animPoseSetAnim(id, a, 1);
    *(const char **)(obj + 8) = a;
}

void func_801147c0(void *objArg);
void func_801147c0(void *objArg) {
    u8 *obj = (u8 *)objArg;
    if (obj == NULL) {
        void *fairy = fairyGetExtra();
        u8 *mp = marioGetPtr();
        if (marioCheck3d() == 0) {
            fairySetAnim(fairy, lbl_80332d20 + 0xd7);
        } else if (*(u32 *)(mp + 8) & 0x80000000U) {
            fairySetAnim(fairy, lbl_80332d20 + 0xd7);
        } else {
            fairySetAnim(fairy, lbl_80332d20 + 0xd3);
        }
    } else {
        if (marioCheck3d() == 0) {
            _swimSetAnim1(obj, lbl_80332d20 + 0xd7);
        } else if (*(u32 *)obj & 1U) {
            _swimSetAnim(obj, lbl_80332d20 + 0xd7);
        } else {
            _swimSetAnim(obj, lbl_80332d20 + 0xd3);
        }
    }
}


extern void __assert(const char *file, s32 line, const char *cond);
extern void effSoftDelete(void *eff);
extern void animPoseRelease(s32 id);
extern void __memFree(s32 heap, void *ptr);
extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);

extern void marioChgMot(s32 mot);
void func_801173b4(void);
void func_801173b4(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 notSwim = 0;
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        u8 *m2 = (u8 *)marioGetPtr();
        u8 *wk = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : NULL;
        if (wk == NULL) {
            __assert(lbl_80332d20 + 0x8d, 0xb7a, lbl_80332d20 + 0x14a);
        }
        if (*(s32 *)wk == 0) {
            s32 i;
            u8 *p = *(u8 **)(wk + 0xc);
            for (i = 0; i < 4; i++, p += 0x30) {
                if (*(u32 *)p & 1U) {
                    *(u32 *)p &= ~1U;
                    if (*(s8 *)(p + 4) == 0) {
                        effSoftDelete(*(void **)(p + 0x28));
                    } else {
                        animPoseRelease(*(s32 *)(p + 0x28));
                    }
                }
            }
            __memFree(0, wk);
            wk = (u8 *)__memAlloc(0, 0x4fc);
            memset(wk, 0, 0x4fc);
            func_8011400c(wk, 1);
            *(u8 **)(mp + 0x35c) = wk;
        }
    } else {
        notSwim = 1;
    }
    if (*(u16 *)(mp + 0x2c) != 0x46) {
        if (notSwim != 0) {
            *(u32 *)(mp + 0xc) |= 0x20U;
        }
        marioChgMot(0x46);
    }
}


void func_8011730c(void);
void func_8011730c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        u8 *m2 = (u8 *)marioGetPtr();
        u8 *wk = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : NULL;
        if (wk == NULL) {
            __assert(lbl_80332d20 + 0x8d, 0xb64, lbl_80332d20 + 0x14a);
        }
        if (*(s32 *)wk != 0) {
            *(void **)(mp + 0x35c) = func_80113f34(wk);
        }
    }
    if (*(u16 *)(mp + 0x2c) != 0x46) {
        marioChgMot(0x46);
    }
}


typedef struct { f32 x, y, z; } SwimVec;
extern void func_8015fee4(s32, SwimVec, u32);
extern void spsndSFXOn_3D(const char *, SwimVec *);
void func_80113da8(void);

void func_80113da8(void) {
    u8 *mp = marioGetPtr();
    SwimVec v;
    v.x = *(f32 *)(mp + 0x5c);
    v.y = *(f32 *)(mp + 0x234);
    v.z = *(f32 *)(mp + 0x64);
    func_8015fee4(1, v, *(u32 *)mp & 0x02000000U);
    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            spsndSFXOn_3D(lbl_80332d20 + 0x29, (SwimVec *)(mp + 0x5c));
            break;
        case 1:
            spsndSFXOn_3D(lbl_80332d20 + 0x41, (SwimVec *)(mp + 0x5c));
            break;
        case 2:
            spsndSFXOn_3D(lbl_80332d20 + 0x59, (SwimVec *)(mp + 0x5c));
            break;
        case 3:
            spsndSFXOn_3D(lbl_80332d20 + 0x71, (SwimVec *)(mp + 0x5c));
            break;
    }
}


extern s32 animPoseEntry(const char *, s32);
extern void animPoseSetAnim(s32, const char *, s32);
extern s32 strcmp(const char *, const char *);
extern s32 strncmp(const char *, const char *, u32);
extern void *fairyGetExtra(void);
void func_801140ec(u8 *p, s32 type, s32 idx, s32 flag);
extern void *func_800d0484(s32, f32, f32, f32, f32);
extern void marioChgMot2(s32);
extern s32 marioIsAnimFinished(void);
extern void marioChgPose(const char *);
extern void func_80144cf4(f32, f32, f32, f32);
extern s32 marioCheck3d(void);
extern void marioSetPaperAnimeLocalTime(s32);

s32 func_80115c44(void);
s32 func_80115c44(void) {
    u8 *ent;
    u8 *sub;
    u8 *m = marioGetPtr();
    u8 *wk = (*(u32 *)(m + 4) & 0x00400000U) ? *(u8 **)(m + 0x35c) : NULL;
    if (wk == NULL) {
        sub = NULL;
    } else if (*(s32 *)wk != 0) {
        sub = *(u8 **)(wk + 0xc);
    } else {
        sub = NULL;
    }
    if (sub == NULL) {
        return 0;
    }
    {
        s8 idx = *(s8 *)(sub + 3);
        if (idx >= 3) {
            return 0;
        }
        {
            s32 id;
            ent = sub + (idx << 5);
            *(s32 *)(ent + 0xc) = 0;
            id = animPoseEntry(lbl_80332d20 + 0x121, 0);
            *(s32 *)(ent + 0x10) = id;
            *(const char **)(ent + 0x14) = NULL;
            {
                const char *anim = lbl_80332d20 + 0xdb;
                if (id >= 0) {
                if (*(const char **)(ent + 0x14) == NULL || strcmp(*(const char **)(ent + 0x14), anim) != 0) {
                    animPoseSetAnim(id, anim, 1);
                    *(const char **)(ent + 0x14) = anim;
                }
                }
            }
            m = marioGetPtr();
            *(f32 *)(ent + 0x18) = *(f32 *)(m + 0x5c);
            *(f32 *)(ent + 0x1c) = *(f32 *)(m + 0x60);
            *(f32 *)(ent + 0x20) = *(f32 *)(m + 0x64);
            m = marioGetPtr();
            {
                f32 v = *(f32 *)(m + 0x184);
                *(f32 *)(ent + 0x28) = v;
                *(f32 *)(ent + 0x24) = v;
            }
            *(s8 *)(sub + 3) += 1;
            return 1;
        }
    }
}

s32 func_801143c8(u8 *p, s32 count, s32 type, s32 a3, s32 a4) {
    u8 *mp = marioGetPtr();
    s32 i;
    s32 ret;
    fairyGetExtra();
    ret = 0;
    for (i = 0; i < count; i++, p += 0x30) {
        if ((*(u32 *)p & 1U) == 0) {
            f32 scale;
            func_801140ec(p, type, a3, a4);
            *(u8 *)(p + 4) = 0;
            *(u8 *)(p + 5) = 0;
            if (type == 0) {
                *(f32 *)(p + 0x14) = 30.0f;
                *(f32 *)(p + 0x18) = 30.0f;
                *(f32 *)(p + 0x1c) = 30.0f;
                scale = 0.8f;
            } else {
                *(f32 *)(p + 0x14) = 40.0f;
                *(f32 *)(p + 0x18) = 40.0f;
                *(f32 *)(p + 0x1c) = 40.0f;
                scale = 1.0f;
            }
            if (*(u32 *)p & 2U) {
                scale = 0.4f * scale;
                *(f32 *)(p + 0x14) = 0.4f * *(f32 *)(p + 0x14);
                *(f32 *)(p + 0x18) = 0.4f * *(f32 *)(p + 0x18);
                *(f32 *)(p + 0x1c) = 0.4f * *(f32 *)(p + 0x1c);
            }
            *(f32 *)(p + 0x14) *= *(f32 *)(mp + 0xbc);
            *(f32 *)(p + 0x18) *= *(f32 *)(mp + 0xbc);
            *(f32 *)(p + 0x1c) *= *(f32 *)(mp + 0xbc);
            scale *= *(f32 *)(mp + 0xbc);
            *(f32 *)(p + 0x20) = 6.0f;
            if (*(u32 *)p & 2U) {
                *(f32 *)(p + 0x20) *= 0.4f;
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                *(f32 *)(p + 0x20) *= 0.75f;
            }
            if (type == 0) {
                *(f32 *)(p + 0x2c) = 0.0f;
            } else {
                *(f32 *)(p + 0x2c) = 1.0f;
            }
            *(void **)(p + 0x28) = func_800d0484(0, *(f32 *)(p + 8), *(f32 *)(p + 0xc), *(f32 *)(p + 0x10), scale);
            spsndSFXOn_3D(type == 0 ? (lbl_80332d20 + 0x9c) : (lbl_80332d20 + 0xb1), (SwimVec *)(p + 8));
            ret = 1;
            break;
        }
    }
    return ret;
}

void func_80113524(void);
void func_80113524(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)mp & 0x10000000U) {
        return;
    }
    marioChgMot2(0x45);
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~1U;
    *(f32 *)(mp + 0x50) = 0.0f;
    *(f32 *)(mp + 0x44) = 0.0f;
    *(s32 *)(mp + 0x3ac) = 0;
    {
        SwimVec z1 = {0.0f, 0.0f, 0.0f};
        *(SwimVec *)(mp + 0xa4) = z1;
    }
    {
        SwimVec z2 = {0.0f, 0.0f, 0.0f};
        *(SwimVec *)(mp + 0xb0) = z2;
    }
    if (*(s32 *)(mp + 0x3ac) != 4) {
        const char *pose = *(const char **)(mp + 0x1c);
        if (strncmp(pose, lbl_80332d20 + 5, 4) == 0 || strncmp(pose, lbl_80332d20 + 0xa, 4) == 0) {
            if (marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332d20);
            }
        } else {
            marioChgPose(lbl_80332d20);
        }
    }
    *(s32 *)(mp + 0x3c) = 10;
    {
        f32 a = lbl_80426320[4];
        func_80144cf4(a, -0.01f, 0.0f, 0.0f);
    }
    *(u32 *)mp |= 0x00020000U;
    *(u32 *)(mp + 4) |= 0x20000000U;
    *(s32 *)(mp + 0x1c8) = *(s32 *)(mp + 0x1c4);
    *(s32 *)(mp + 0x1c4) = 0;
    *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
    *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
    *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
    {
        u8 *m2 = marioGetPtr();
        if (!(*(u32 *)(m2 + 4) & 0x4000U)) {
            s32 changed = 0;
            switch (*(s8 *)(m2 + 0x38)) {
                case 0:
                    *(f32 *)(m2 + 0x194) = 24.0f;
                    changed = 1;
                    break;
                case 3:
                    *(f32 *)(m2 + 0x194) = 22.0f;
                    changed = 1;
                    break;
            }
            if (changed != 0 && (*(u32 *)m2 & 0x02000000U)) {
                *(f32 *)(m2 + 0x194) = 0.4f * *(f32 *)(m2 + 0x194);
            }
        }
    }
}

s32 func_80114598(u8 *p, s32 count, s32 type, s32 a3, s32 a4) {
    u8 *mp = marioGetPtr();
    u8 *q;
    s32 i;
    s32 ret;
    fairyGetExtra();
    q = p;
    for (i = 0; i < count; q += 0x30, i++) {
        if (*(u32 *)q & 1U) {
            break;
        }
    }
    if (i < count) {
        return 0;
    }
    ret = 0;
    for (i = 0; i < count; i++, p += 0x30) {
        s32 id;
        func_801140ec(p, type, a3, a4);
        *(u8 *)(p + 4) = 1;
        if ((type & 0xffff) == 1) {
            *(u8 *)(p + 5) = (u8)(type >> 16);
        } else {
            *(u8 *)(p + 5) = (u8)(i & 1);
        }
        *(f32 *)(p + 0x14) = 30.0f;
        *(f32 *)(p + 0x18) = 10.0f;
        *(f32 *)(p + 0x1c) = 10.0f;
        if (*(u32 *)p & 2U) {
            *(f32 *)(p + 0x14) = 0.4f * *(f32 *)(p + 0x14);
            *(f32 *)(p + 0x18) = 0.4f * *(f32 *)(p + 0x18);
            *(f32 *)(p + 0x1c) = 0.4f * *(f32 *)(p + 0x1c);
        }
        *(f32 *)(p + 0x14) *= *(f32 *)(mp + 0xbc);
        *(f32 *)(p + 0x18) *= *(f32 *)(mp + 0xbc);
        *(f32 *)(p + 0x1c) *= *(f32 *)(mp + 0xbc);
        *(f32 *)(p + 0x20) = 5.625f;
        if (*(u32 *)p & 2U) {
            *(f32 *)(p + 0x20) *= 0.4f;
        }
        if (*(u32 *)(mp + 4) & 0x4000U) {
            *(f32 *)(p + 0x20) *= 0.75f;
        }
        *(f32 *)(p + 0x2c) = 0.0f;
        id = animPoseEntry(lbl_80332d20 + 0xc6, 0);
        *(s32 *)(p + 0x28) = id;
        animPoseSetAnim(id, lbl_80332d20 + 0xd3, 1);
        ret++;
    }
    return ret;
}

void func_80116844(void);
void func_80116844(void) {
    u8 *mp = marioGetPtr();
    u8 *m2 = marioGetPtr();
    const char *cur;
    const char *p1;
    const char *p2;
    s32 moving;
    s32 inRange;
    SwimVec v;

    if (*(u16 *)(m2 + 0x2c) != 0x46) {
        inRange = 0;
    } else if (*(s32 *)(m2 + 0x3c) < 0xa) {
        inRange = 0;
    } else {
        inRange = (*(s32 *)(m2 + 0x3c) < 0x14);
    }
    if (inRange != 0) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x00200000U) {
        p1 = lbl_80332d20 + 0x12f;
        p2 = lbl_80332d20 + 0x134;
    } else {
        p2 = lbl_80332d20;
        p1 = lbl_80332d20 + 5;
    }
    moving = 0;
    if (*(s8 *)(mp + 0x316) != 0 || *(s8 *)(mp + 0x317) != 0) {
        moving = 1;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (marioCheck3d() == 1 && PSVecMag(&v)) {
        moving = 1;
    }
    if (*(s32 *)(mp + 0x3a4) != 0) {
        if (moving != 0) {
            if (strncmp(*(const char **)(mp + 0x1c), lbl_80332d20 + 0x139, 4) != 0) {
                marioChgPose(lbl_80332d20 + 0x139);
            }
        } else {
            if (strncmp(*(const char **)(mp + 0x1c), lbl_80332d20 + 0x13e, 4) != 0) {
                marioChgPose(lbl_80332d20 + 0x13e);
            }
        }
        return;
    }
    switch (*(s32 *)(mp + 0x3ac)) {
        case 0:
            cur = *(const char **)(mp + 0x1c);
            if (strcmp(cur, lbl_80332d20 + 0x142) == 0) {
                if (marioIsAnimFinished() != 0) {
                    marioChgPose(p2);
                }
            } else if (moving != 0) {
                if (strncmp(cur, p1, 4) != 0) {
                    marioChgPose(p1);
                } else if (marioIsAnimFinished() != 0) {
                    marioSetPaperAnimeLocalTime(0);
                }
            } else if (*(f32 *)(mp + 0x14f0)) {
                marioChgPose(lbl_80332d20 + 0x146);
            } else if (strncmp(cur, p1, 4) == 0) {
                if (marioIsAnimFinished() != 0) {
                    marioChgPose(p2);
                }
            }
            break;
        case 3:
            if (marioIsAnimFinished() != 0) {
                *(s32 *)(mp + 0x3ac) = 0;
                if (*(u32 *)(mp + 4) & 0x00800000U) {
                    marioChgPose(lbl_80332d20 + 0x11d);
                } else {
                    marioChgPose(p2);
                }
            }
            break;
        case 4:
            if (moving != 0) {
                marioChgPose(p2);
                *(s32 *)(mp + 0x3ac) = 0;
            }
            break;
    }
}


extern f32 reviseAngle(f32);
extern f32 PSVecSquareMag(const void *);
extern void PSVECNormalize(const void *, void *);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 func_8015051c(f32);
extern void sincosf(f32, f32 *, f32 *);
extern void func_80117b34(void);
extern void marioClearJumpPara(void *);

typedef struct {
    f32 v[13];
} SwimJumpPara;

void func_8011372c(void);
void func_8011372c(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)mp & 0x10000000U) {
        return;
    }
    func_80144ebc(mp + 0xcd8);
    if (*(f32 *)(mp + 0xcf4) <= 0.0f) {
        func_80113524();
        return;
    }
    if (*(u16 *)(mp + 0x2c) == 0x11 || *(u16 *)(mp + 0x2c) == 0xe) {
        SwimJumpPara tmp = *(SwimJumpPara *)(mp + 0xcd8);
        marioChgMot2(0x45);
        *(f32 *)(mp + 0xcd8) = tmp.v[0];
        *(f32 *)(mp + 0xcdc) = tmp.v[1];
        *(f32 *)(mp + 0xce0) = tmp.v[2];
        *(f32 *)(mp + 0xce4) = tmp.v[3];
        *(f32 *)(mp + 0xce8) = tmp.v[4];
        *(f32 *)(mp + 0xcec) = tmp.v[5];
        *(f32 *)(mp + 0xcf0) = tmp.v[6];
        *(f32 *)(mp + 0xcf4) = tmp.v[7];
        *(f32 *)(mp + 0xcf8) = tmp.v[8];
        *(f32 *)(mp + 0xcfc) = tmp.v[9];
        *(f32 *)(mp + 0xd00) = tmp.v[10];
        *(f32 *)(mp + 0xd04) = tmp.v[11];
        *(f32 *)(mp + 0xd08) = tmp.v[12];
    } else {
        marioChgMot2(0x45);
    }
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~1U;
    *(f32 *)(mp + 0x50) = 0.0f;
    *(f32 *)(mp + 0x44) = 0.0f;
    *(s32 *)(mp + 0x3ac) = 0;
    {
        SwimVec z1 = {0.0f, 0.0f, 0.0f};
        *(SwimVec *)(mp + 0xa4) = z1;
    }
    {
        SwimVec z2 = {0.0f, 0.0f, 0.0f};
        *(SwimVec *)(mp + 0xb0) = z2;
    }
    {
        const char *pose = *(const char **)(mp + 0x1c);
        if (strncmp(pose, lbl_80332d20 + 5, 4) == 0 || strncmp(pose, lbl_80332d20 + 0xa, 4) == 0) {
            if (marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332d20);
            }
        } else {
            marioChgPose(lbl_80332d20);
        }
    }
    *(s32 *)(mp + 0x3c) = 1;
    *(u32 *)mp |= 0x00010000U;
    *(u32 *)(mp + 4) |= 0x20000000U;
    *(s32 *)(mp + 0x1c8) = *(s32 *)(mp + 0x1c4);
    *(s32 *)(mp + 0x1c4) = 0;
    {
        u8 *m2 = marioGetPtr();
        if (!(*(u32 *)(m2 + 4) & 0x4000U)) {
            s32 changed = 0;
            switch (*(s8 *)(m2 + 0x38)) {
                case 0:
                    *(f32 *)(m2 + 0x194) = 24.0f;
                    changed = 1;
                    break;
                case 3:
                    *(f32 *)(m2 + 0x194) = 22.0f;
                    changed = 1;
                    break;
            }
            if (changed != 0 && (*(u32 *)m2 & 0x02000000U)) {
                *(f32 *)(m2 + 0x194) = 0.4f * *(f32 *)(m2 + 0x194);
            }
        }
    }
}

void func_80113a10(SwimVec *pos);
void func_80113a10(SwimVec *pos) {
    u8 *mp = marioGetPtr();
    SwimVec v;
    if (*(u16 *)(mp + 0x2c) != 0x45) {
        marioChgMot2(0x45);
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        {
            SwimVec z1 = {0.0f, 0.0f, 0.0f};
            *(SwimVec *)(mp + 0xa4) = z1;
        }
        {
            SwimVec z2 = {0.0f, 0.0f, 0.0f};
            *(SwimVec *)(mp + 0xb0) = z2;
        }
        *(u32 *)(mp + 4) |= 0x20000000U;
        {
            u8 *m2 = marioGetPtr();
            if (!(*(u32 *)(m2 + 4) & 0x4000U)) {
                s32 changed = 0;
                switch (*(s8 *)(m2 + 0x38)) {
                    case 0:
                        *(f32 *)(m2 + 0x194) = 24.0f;
                        changed = 1;
                        break;
                    case 3:
                        *(f32 *)(m2 + 0x194) = 22.0f;
                        changed = 1;
                        break;
                }
                if (changed != 0 && (*(u32 *)m2 & 0x02000000U)) {
                    *(f32 *)(m2 + 0x194) = 0.4f * *(f32 *)(m2 + 0x194);
                }
            }
        }
    }
    *(s32 *)(mp + 0x1c8) = *(s32 *)(mp + 0x1c4);
    *(s32 *)(mp + 0x1c4) = 0;
    if (*(f32 *)(mp + 0x180) >= 90.0f && *(f32 *)(mp + 0x180) <= 270.0f) {
        *(f32 *)(mp + 0x180) = 180.0f;
        *(f32 *)(mp + 0x184) = 180.0f;
    } else {
        *(f32 *)(mp + 0x180) = 0.0f;
        *(f32 *)(mp + 0x184) = 0.0f;
    }
    func_80144bbc(0.742f, -0.017f, -0.001f, 0.0f);
    *(u32 *)mp |= 0x00010000U;
    *(u32 *)mp &= ~0x00020000U;
    if (marioCheck3d() == 0) {
        v.x = *(f32 *)(mp + 0x5c) - pos->x;
        v.y = 0.0f;
        v.z = 0.0f;
    } else {
        v.x = *(f32 *)(mp + 0x5c) - pos->x;
        v.y = 0.0f;
        v.z = *(f32 *)(mp + 0x64) - pos->z;
    }
    if (PSVecSquareMag(&v)) {
        f32 ang = angleABf(0.0f, 0.0f, v.x, v.z);
        *(f32 *)(mp + 0x3c8) = ang;
        *(f32 *)(mp + 0x3c4) = ang;
        *(f32 *)(mp + 0x178) = ang;
    } else {
        f32 ang = func_8015051c(180.0f + *(f32 *)(mp + 0x184));
        *(f32 *)(mp + 0x3c8) = ang;
        *(f32 *)(mp + 0x3c4) = ang;
        *(f32 *)(mp + 0x178) = ang;
    }
    *(f32 *)(mp + 0xf8) = *(f32 *)(mp + 0x5c);
    *(f32 *)(mp + 0xfc) = *(f32 *)(mp + 0x60);
    *(f32 *)(mp + 0x100) = *(f32 *)(mp + 0x64);
    *(u32 *)mp |= 0x80U;
    *(u32 *)(mp + 4) |= 0x10000000U;
    *(u32 *)(mp + 8) |= 0x100U;
    *(f32 *)(mp + 0x148) = 2.0f;
    *(f32 *)(mp + 0x3d0) = 1440.0f;
    *(s32 *)(mp + 0x3c) = 0x1e;
    marioChgPose(lbl_80332d20 + 0x89);
}

void func_801140ec(u8 *p, s32 type, s32 idx, s32 flag) {
    u8 *mp = marioGetPtr();
    u8 *fairy = (u8 *)fairyGetExtra();
    f32 yoff;
    *(u32 *)p = 0x80000001U;
    if (*(u32 *)mp & 0x02000000U) {
        *(u32 *)p |= 2U;
    }
    if (flag != 0) {
        *(u32 *)p |= 0x100U;
    }
    *(u8 *)(p + 6) = (u8)type;
    *(u8 *)(p + 7) = (u8)idx;
    if (idx == 0) {
        if (marioCheck3d() == 0) {
            f32 ang = reviseAngle(*(f32 *)(mp + 0x184));
            if (ang >= 90.0f && ang <= 270.0f) {
                *(u32 *)p |= 0x20U;
            }
        } else if (*(u32 *)(mp + 8) & 0x80000000U) {
            *(u32 *)p |= 0x20U;
        }
    } else {
        u8 *m2 = marioGetPtr();
        u8 *wk = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : NULL;
        u8 *sub; if (wk == NULL) sub = NULL; else if (*(s32 *)wk != 0) sub = *(u8 **)(wk + 0xc); else sub = NULL;
        u8 *arr = (sub != NULL) ? (sub + 0xc) : NULL;
        if (arr == NULL) {
            __assert(lbl_80332d20 + 0x8d, 0x3f6, lbl_80332d20 + 0x98);
        }
        if (marioCheck3d() == 0) {
            f32 ang = reviseAngle(*(f32 *)(arr + ((idx - 1) << 5) + 0x1c));
            if (ang >= 90.0f && ang <= 270.0f) {
                *(u32 *)p |= 0x20U;
            }
        } else if (*(u32 *)(arr + ((idx - 1) << 5)) & 1U) {
            *(u32 *)p |= 0x20U;
        }
    }
    yoff = 10.0f;
    if (*(u32 *)p & 2U) {
        yoff = 0.4f * yoff;
    }
    yoff *= *(f32 *)(mp + 0xc0);
    if (idx == 0) {
        *(f32 *)(p + 8) = *(f32 *)(fairy + 0x48);
        *(f32 *)(p + 0xc) = *(f32 *)(fairy + 0x4c);
        *(f32 *)(p + 0x10) = *(f32 *)(fairy + 0x50);
    } else {
        u8 *m2 = marioGetPtr();
        u8 *wk = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : NULL;
        u8 *sub; if (wk == NULL) sub = NULL; else if (*(s32 *)wk != 0) sub = *(u8 **)(wk + 0xc); else sub = NULL;
        u8 *arr = (sub != NULL) ? (sub + 0xc) : NULL;
        u8 *ent;
        if (arr == NULL) {
            __assert(lbl_80332d20 + 0x8d, 0x410, lbl_80332d20 + 0x98);
        }
        ent = arr + ((idx - 1) << 5);
        *(f32 *)(p + 8) = *(f32 *)(ent + 0xc);
        *(f32 *)(p + 0xc) = *(f32 *)(ent + 0x10);
        *(f32 *)(p + 0x10) = *(f32 *)(ent + 0x14);
    }
    *(f32 *)(p + 0xc) += yoff;
    *(f32 *)(p + 0x24) = 120.0f;
}

void func_8011759c(SwimVec *pos);
void func_8011759c(SwimVec *pos) {
    u8 *mp = marioGetPtr();
    SwimVec v;
    if (*(u16 *)(mp + 0x2c) != 0x46) {
        marioChgMot2(0x46);
        func_80117b34();
    }
    if (marioCheck3d() == 0) {
        v.x = *(f32 *)(mp + 0x5c) - pos->x;
        v.y = *(f32 *)(mp + 0x60) - pos->y;
        v.z = 0.0f;
    } else {
        v.x = *(f32 *)(mp + 0x5c) - pos->x;
        v.y = 0.0f;
        v.z = *(f32 *)(mp + 0x64) - pos->z;
    }
    if (PSVecSquareMag(&v)) {
        PSVECNormalize(&v, &v);
    } else {
        f32 ang = func_8015051c(180.0f + *(f32 *)(mp + 0x184));
        sincosf(ang, &v.x, &v.z);
        v.y = 0.0f;
    }
    *(f32 *)(mp + 0x1354) = (f32)(s32)(1000.0f * v.x + (v.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x1358) = (f32)(s32)(1000.0f * v.y + (v.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x135c) = (f32)(s32)(1000.0f * v.z + (v.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x148) = 2.0f;
    *(f32 *)(mp + 0x378) = 30.0f;
    *(s32 *)(mp + 0x3c) = 0xa;
    marioChgPose(lbl_80332d20 + 0x89);
    *(f32 *)(mp + 0x44) = 100.0f;
}

void func_80117840(SwimVec *pos, f32 a, f32 b);
void func_80117840(SwimVec *pos, f32 a, f32 b) {
    u8 *mp = marioGetPtr();
    SwimVec v;
    if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
        return;
    }
    marioChgMot2(0x46);
    func_80117b34();
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~1U;
    marioClearJumpPara(mp + 0xcd8);
    *(f32 *)(mp + 0x50) = 0.0f;
    if (PSVecSquareMag(pos)) {
        PSVECNormalize(pos, &v);
    } else {
        f32 ang = func_8015051c(180.0f + *(f32 *)(mp + 0x184));
        sincosf(ang, &v.x, &v.z);
        v.y = 0.0f;
    }
    *(f32 *)(mp + 0x1354) = (f32)(s32)(1000.0f * v.x + (v.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x1358) = (f32)(s32)(1000.0f * v.y + (v.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x135c) = (f32)(s32)(1000.0f * v.z + (v.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    *(f32 *)(mp + 0x148) = a + b;
    if (*(f32 *)(mp + 0x148) > 1.2f * func_80118f40()) {
        *(f32 *)(mp + 0x148) = 1.2f * func_80118f40();
    }
    *(f32 *)(mp + 0x378) = 30.0f;
    *(s32 *)(mp + 0x3c) = 0x14;
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        marioChgPose(lbl_80332d20 + 0x11d);
        *(s32 *)(mp + 0x3ac) = 0;
    } else {
        if (*(u32 *)(mp + 4) & 0x00200000U) {
            marioChgPose(lbl_80332d20 + 0x134);
        } else {
            marioChgPose(lbl_80332d20);
        }
        *(s32 *)(mp + 0x3ac) = 0;
    }
    *(f32 *)(mp + 0x44) = 40.0f;
}

extern f32 PSVECDistance(void *, void *);
extern void PSVECSubtract(void *, void *, void *);
extern void PSVECScale(void *, void *, f32);
typedef struct { f32 x, y, z; } SwimV3;
extern f32 animPoseGetLoopTimes(s32 id);
extern void animPoseMain(s32 id);
extern f32 dispCalcZ(void * pos);
extern void dispEntry(s32 camId, s32 mode, f32 z, void * cb, void * param);

static s32 swimAnimFinished(u8 * p) {
    s32 id = *(s32 *)(p + 4);
    if (id < 0) {
        return 1;
    }
    return animPoseGetLoopTimes(id) >= 1.0f;
}

static void swimSetAnim(u8 * p, const char * anim) {
    s32 id = *(s32 *)(p + 4);
    const char * next = anim;
    if (id < 0) {
        return;
    }
    if (*(const char **)(p + 8) == NULL || strcmp(*(const char **)(p + 8), next) != 0) {
        animPoseSetAnim(id, next, 1);
        *(const char **)(p + 8) = next;
    }
}

void func_80114b24(u8 * p, SwimV3 * target, f32 dist);
void func_80114b24(u8 * p, SwimV3 * target, f32 dist) {
    if (PSVECDistance((SwimV3 *)(p + 0xc), target) >= dist) {
        SwimV3 diff;
        SwimV3 oldPos;
        oldPos.x = *(f32 *)(p + 0xc);
        oldPos.y = *(f32 *)(p + 0x10);
        oldPos.z = *(f32 *)(p + 0x14);
        PSVECSubtract((SwimV3 *)(p + 0xc), target, &diff);
        PSVECNormalize(&diff, &diff);
        PSVECScale(&diff, &diff, dist);
        PSVECAdd(target, &diff, (SwimV3 *)(p + 0xc));
        if (marioCheck3d() == 0) {
            if (*(f32 *)(p + 0xc) > oldPos.x) {
                *(f32 *)(p + 0x1c) = 180.0f;
            } else if (*(f32 *)(p + 0xc) < oldPos.x) {
                *(f32 *)(p + 0x1c) = 0.0f;
            }
        } else {
            if (*(f32 *)(p + 0x14) > oldPos.z) {
                *(f32 *)(p + 0x1c) = 180.0f;
            } else if (*(f32 *)(p + 0x14) < oldPos.z) {
                *(f32 *)(p + 0x1c) = 0.0f;
            }
            if (*(f32 *)(p + 0xc) > oldPos.x) {
                *(u32 *)p |= 1U;
            } else {
                *(u32 *)p &= ~1U;
            }
        }
    }
    if (__fabsf(*(f32 *)(p + 0x1c) - *(f32 *)(p + 0x18)) < 0.5f) {
        *(f32 *)(p + 0x18) = *(f32 *)(p + 0x1c);
    } else {
        *(f32 *)(p + 0x18) += (0.125f * (*(f32 *)(p + 0x1c) - *(f32 *)(p + 0x18))) * marioGameGetSpeedScale();
    }
    if (marioCheck3d() == 0) {
        const char * cur = *(const char **)(p + 8);
        if (strcmp(cur, lbl_80332d20 + 0xd7) == 0) {
            if (swimAnimFinished(p)) {
                swimSetAnim(p, lbl_80332d20 + 0xdb);
            }
        } else {
            s32 id = *(s32 *)(p + 4);
            const char * next = lbl_80332d20 + 0xdb;
            if (id >= 0 && (cur == NULL || strcmp(cur, next) != 0)) {
                animPoseSetAnim(id, next, 1);
                *(const char **)(p + 8) = next;
            }
        }
    } else if (*(u32 *)p & 1U) {
        const char * cur = *(const char **)(p + 8);
        if (strcmp(cur, lbl_80332d20 + 0xd7) == 0) {
            if (swimAnimFinished(p)) {
                swimSetAnim(p, lbl_80332d20 + 0xdb);
            }
        } else {
            s32 id = *(s32 *)(p + 4);
            const char * next = lbl_80332d20 + 0xdb;
            if (id >= 0 && (cur == NULL || strcmp(cur, next) != 0)) {
                animPoseSetAnim(id, next, 1);
                *(const char **)(p + 8) = next;
            }
        }
    } else {
        const char * cur = *(const char **)(p + 8);
        if (strcmp(cur, lbl_80332d20 + 0xd3) == 0) {
            if (swimAnimFinished(p)) {
                swimSetAnim(p, lbl_80332d20 + 0xdf);
            }
        } else {
            s32 id = *(s32 *)(p + 4);
            const char * next = lbl_80332d20 + 0xdf;
            if (id >= 0 && (cur == NULL || strcmp(cur, next) != 0)) {
                animPoseSetAnim(id, next, 1);
                *(const char **)(p + 8) = next;
            }
        }
    }
    if (*(s32 *)(p + 4) >= 0) {
        animPoseMain(*(s32 *)(p + 4));
        dispEntry(5, 7, dispCalcZ((SwimV3 *)(p + 0xc)), (void *)func_80115838, p);
    }
}

extern void func_80131488(void);
extern s32 func_801515a4(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(u8 *, s32, s32);
extern s32 func_80148870(void);
extern void func_801444d0(void *);
extern s32 func_80151524(void);
extern f32 func_801318bc(void);

static void swim_initSpeed(void) {
    u8 *m = marioGetPtr();
    if (!(*(u32 *)(m + 4) & 0x00004000U)) {
        s32 ok = 0;
        switch (*(s8 *)(m + 0x38)) {
            case 0:
                *(f32 *)(m + 0x194) = 24.0f;
                ok = 1;
                break;
            case 3:
                *(f32 *)(m + 0x194) = 22.0f;
                ok = 1;
                break;
        }
        if (ok && (*(u32 *)m & 0x02000000U)) {
            *(f32 *)(m + 0x194) = 0.4f * *(f32 *)(m + 0x194);
        }
    }
}

static s32 swim_checkSub(void) {
    u8 *m = marioGetPtr();
    if (*(u16 *)(m + 0x2c) != 0x45) {
        return 0;
    }
    return *(s32 *)(m + 0x3c) >= 0x1e;
}

static void swim_splash(void) {
    u8 *m = marioGetPtr();
    SwimVec v;
    v.x = *(f32 *)(m + 0x5c);
    v.y = *(f32 *)(m + 0x234);
    v.z = *(f32 *)(m + 0x64);
    func_8015fee4(1, v, *(u32 *)m & 0x02000000U);
    switch (*(s8 *)(m + 0x38)) {
        case 0: spsndSFXOn_3D(lbl_80332d20 + 0x29, (SwimVec *)(m + 0x5c)); break;
        case 1: spsndSFXOn_3D(lbl_80332d20 + 0x41, (SwimVec *)(m + 0x5c)); break;
        case 2: spsndSFXOn_3D(lbl_80332d20 + 0x59, (SwimVec *)(m + 0x5c)); break;
        case 3: spsndSFXOn_3D(lbl_80332d20 + 0x71, (SwimVec *)(m + 0x5c)); break;
    }
}

void func_80112bc4(u8 *mp);
void func_80112bc4(u8 *mp) {
    u8 *jp = mp + 0xcd8;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        func_80131488();
        {
        SwimV3 z1 = {0.0f, 0.0f, 0.0f};
        SwimV3 z2 = {0.0f, 0.0f, 0.0f};
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(s32 *)(mp + 0x3ac) = 0;
        *(f32 *)(mp + 0xa4) = z1.x;
        *(f32 *)(mp + 0xa8) = z1.y;
        *(f32 *)(mp + 0xac) = z1.z;
        *(f32 *)(mp + 0xb0) = z2.x;
        *(f32 *)(mp + 0xb4) = z2.y;
        *(f32 *)(mp + 0xb8) = z2.z;
        }
        marioChgPose(lbl_80332d20);
        func_80144cf4(0.0f, 0.0f, 0.0f, 0.0f);
        *(u32 *)(mp + 4) |= 0x20000000U;
        *(s32 *)(mp + 0x1c8) = *(s32 *)(mp + 0x1c4);
        *(s32 *)(mp + 0x1c4) = 0;
        swim_initSpeed();
    }

    if (!swim_checkSub()) {
        if ((*(s32 *)(mp + 0x3c) >= 0 && *(s32 *)(mp + 0x3c) <= 1) ||
            (*(s32 *)(mp + 0x3c) >= 0xa && *(s32 *)(mp + 0x3c) <= 0xb)) {
            if (func_801515a4() != 0) {
                *(s32 *)(mp + 0x3c) = 0;
            }
        }

        if (*(s32 *)(mp + 0x3c) >= 0 && *(s32 *)(mp + 0x3c) <= 1) {
            if ((marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) && !(*(u32 *)mp & 0x10U)) {
                func_80148c28(mp, (func_801513a4() != 0) + 1, 1);
            }
        }

        {
            const char *pose = *(const char **)(mp + 0x1c);
            if ((strncmp(pose, lbl_80332d20 + 5, 4) == 0 || strncmp(pose, lbl_80332d20 + 0xa, 4) == 0) &&
                marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332d20);
            }
        }

        if (*(s8 *)(mp + 0x38) == 0) {
            if (func_80148870() != 0) {
                return;
            }
        }

        if ((u8)(*(u8 *)(mp + 0x38) - 1) <= 1U) {
            if (func_80148870() != 0) {
                if ((s32)*(u8 *)(mp + 0x38) == 1 && (*(u32 *)mp & 0x00010000U)) {
                    return;
                }
                func_80144ebc(jp);
                if (*(u32 *)mp & 0x00010000U) {
                    *(f32 *)(jp + 0x1c) = lbl_80426320[4];
                }
                *(f32 *)(jp + 0x20) = lbl_80426320[1];
                *(f32 *)(jp + 0x24) = lbl_80426320[2];
                *(f32 *)(jp + 0x28) = lbl_80426320[3];
                *(f32 *)(jp + 0x1c) = (2.0f / 9.0f) * *(f32 *)(jp + 0x1c);
                *(f32 *)(jp + 0x20) = (2.0f / 9.0f) * *(f32 *)(jp + 0x20);
                *(f32 *)(jp + 0x24) = (2.0f / 9.0f) * *(f32 *)(jp + 0x24);
                *(f32 *)(jp + 0x28) = (2.0f / 9.0f) * *(f32 *)(jp + 0x28);
                func_80144bbc(*(f32 *)(jp + 0x1c), *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
                *(u32 *)mp &= ~0x00010000U;
                *(u32 *)mp |= 0x00020000U;
                *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
                return;
            }
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            func_80144ebc(jp);
            if (*(f32 *)(jp + 0x1c) < lbl_80426320[6]) {
                *(f32 *)(jp + 0x1c) = lbl_80426320[6];
            }
            *(f32 *)(jp + 0x1c) += lbl_80426320[0];
            *(f32 *)(jp + 0x20) = lbl_80426320[1];
            *(f32 *)(jp + 0x24) = lbl_80426320[2];
            *(f32 *)(jp + 0x28) = lbl_80426320[3];
            if (*(f32 *)(jp + 0x1c) > lbl_80426320[5]) {
                *(f32 *)(jp + 0x1c) = lbl_80426320[5];
            }
            func_80144bbc(*(f32 *)(jp + 0x1c), *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
            *(s32 *)(mp + 0x3c) += 1;
            *(u32 *)mp &= ~0x00020000U;
            *(u32 *)mp |= 0x00010000U;
            if (strncmp(*(const char **)(mp + 0x1c), lbl_80332d20 + 5, 4) != 0) {
                spsndSFXOn_3D(lbl_80332d20 + 0xf, (SwimVec *)(mp + 0x5c));
                marioChgPose(lbl_80332d20 + 5);
            }
            *(f32 *)(mp + 0xf8) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0xfc) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x100) = *(f32 *)(mp + 0x64);
            /* fallthrough */
        case 1:
            if (*(s32 *)(mp + 0x1d4) != 0) {
                func_80144bbc(lbl_80426320[4], -0.01f, 0.0f, 0.0f);
                if (*(u32 *)(mp + 4) & 0x200U) {
                    *(s32 *)(mp + 0x3c) = 0x14;
                } else {
                    *(s32 *)(mp + 0x3c) = 0xa;
                }
            } else {
                func_801444d0(jp);
                *(f32 *)(mp + 0x60) += *(f32 *)(jp + 8);
                f32 vy;
                func_80144ebc(jp);
                vy = *(f32 *)(jp + 0x1c);
                if (*(u32 *)(mp + 4) & 0x200U) {
                    *(s32 *)(mp + 0x3c) = 0x14;
                } else if (vy < 0.0f) {
                    *(s32 *)(mp + 0x3c) = 0xa;
                }
            }
            break;
        case 0xa:
            func_80144ebc(jp);
            *(f32 *)(jp + 0x20) = lbl_80426320[1];
            *(f32 *)(jp + 0x24) = lbl_80426320[2];
            *(f32 *)(jp + 0x28) = lbl_80426320[3];
            func_80144bbc(*(f32 *)(jp + 0x1c), *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0x14:
            func_80144ebc(jp);
            *(f32 *)(jp + 0x1c) = 0.0f;
            *(f32 *)(jp + 0x20) = lbl_80426320[1];
            *(f32 *)(jp + 0x24) = lbl_80426320[2];
            *(f32 *)(jp + 0x28) = lbl_80426320[3];
            func_80144bbc(*(f32 *)(jp + 0x1c), *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0x15:
            if (func_801515a4() != 0 && func_80151524() != 0) {
                swim_splash();
                *(u32 *)(mp + 4) |= 0x20000000U;
                if (__fabs(*(f32 *)(mp + 0x60) - *(f32 *)(mp + 0x234)) > func_801318bc()) {
                    *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0x234) - func_801318bc();
                }
                *(u32 *)(mp + 4) |= 0x10U;
                marioChgMot(3);
            } else if (!(*(u32 *)(mp + 4) & 0x200U)) {
                *(s32 *)(mp + 0x3c) = 0xa;
            }
            break;
        case 0x1e:
            if (*(s32 *)(mp + 0x1d4) != 0) {
                func_80144bbc(lbl_80426320[4], -0.01f, 0.0f, 0.0f);
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                func_801444d0(jp);
                *(f32 *)(mp + 0x60) += *(f32 *)(jp + 8);
                func_80144ebc(jp);
                if (*(f32 *)(jp + 0x1c) < 0.0f) {
                    *(s32 *)(mp + 0x3c) += 1;
                }
            }
            break;
        case 0x1f:
            func_80144ebc(jp);
            *(f32 *)(jp + 0x20) = lbl_80426320[1];
            *(f32 *)(jp + 0x24) = lbl_80426320[2];
            *(f32 *)(jp + 0x28) = lbl_80426320[3];
            func_80144bbc(*(f32 *)(jp + 0x1c), *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0x20:
            if (*(f32 *)(mp + 0xfc) >= *(f32 *)(mp + 0x60)) {
                if (!(*(u32 *)(mp + 4) & 0x00040000U)) {
                    func_8012b018(2, 112.5f);
                }
                *(u32 *)(mp + 4) &= ~0x00040000U;
                *(f32 *)(mp + 0x1478) = 0.0f;
                *(u32 *)mp &= ~0x80U;
                *(u32 *)(mp + 4) &= ~0x10000000U;
                *(u32 *)(mp + 8) &= ~0x100U;
                marioChgPose(lbl_80332d20);
                *(s32 *)(mp + 0x3c) = 0xb;
            }
            break;
    }
}

extern void * gp;
extern SwimVec lbl_80332d00;
extern SwimVec lbl_80332d0c;
extern void * camGetPtr(s32);
extern s32 spmarioGetSystemLevel(void);
extern s32 marioChkKey(void);
extern s32 marioCtrlOnChk(void);
extern void * func_801416a8(void *, s32, s32, s32, f32, f32, f32, f32);
extern void marioGetScreenPos(SwimVec *, f32 *, f32 *, f32 *);
extern const char * animPoseGetCurrentAnim(s32);

#pragma warn_implicitconv off
void func_80114fa4(void);
void func_80114fa4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 is3d;
    u8 * wp;
    camGetPtr(*(s32 *)(mp + 0x120));
    is3d = marioCheck3d();

    if (spmarioGetSystemLevel() != 0) {
        u8 * m = (u8 *)marioGetPtr();
        wp = (*(u32 *)(m + 4) & 0x00400000U) ? *(u8 **)(m + 0x35c) : 0;
        if (wp != 0 && *(s32 *)wp != 0) {
            u8 * sub = *(u8 **)(wp + 0xc);
            s32 cnt = *(s8 *)(sub + 3);
            u8 * elem = sub + 0xc;
            s32 i;
            for (i = cnt - 1; i >= 0; i--) {
                u8 * e = elem + i * 0x20;
                if (*(s32 *)(e + 4) >= 0) {
                    ((void (*)(s32))animPoseMain)(*(s32 *)(e + 4));
                    ((f32 (*)(void *))dispCalcZ)(e + 0xc);
                    ((void (*)(s32, s32, f32, void *, void *))dispEntry)(5, 7, 0.0f, (void *)func_80115838, e);
                }
            }
        }
        return;
    }

    {
        u8 * m = (u8 *)marioGetPtr();
        wp = (*(u32 *)(m + 4) & 0x00400000U) ? *(u8 **)(m + 0x35c) : 0;
        if (wp == 0) {
            return;
        }
        if (*(s32 *)wp != 0) {
            u8 * sub = *(u8 **)(wp + 0xc);
            s32 cnt = *(s8 *)(sub + 3);
            u8 * elem = sub + 0xc;
            s32 i;
            for (i = cnt - 1; i > 0; i--) {
                ((void (*)(void *, void *, f32))func_80114b24)(elem + i * 0x20, elem + (i - 1) * 0x20 + 0xc, 30.0f);
            }
            ((void (*)(void *, void *, f32))func_80114b24)(elem, (u8 *)marioGetPtr() + 0x5c, 40.0f);
        }
    }

    {
        u8 * m = (u8 *)marioGetPtr();
        u8 * arr;
        s32 i;
        wp = (*(u32 *)(m + 4) & 0x00400000U) ? *(u8 **)(m + 0x35c) : 0;
        arr = (*(s32 *)wp != 0) ? (*(u8 **)(wp + 0xc) + 0x6c) : *(u8 **)(wp + 0xc);

        for (i = 0; ; ) {
            u8 * p = arr;
            u32 flags = *(u32 *)p;
            f32 speed;
            if (flags & 1U) {
                if (!(flags & 0x00000100U)) {
                    if (marioChkKey() == 0 || marioCtrlOnChk() == 0 || (*(u32 *)mp & 0x00000010U)) {
                        *(u32 *)p &= ~1U;
                        if (*(s8 *)(p + 4) == 0) {
                            ((void (*)(s32))effSoftDelete)(*(s32 *)(p + 0x28));
                        } else {
                            ((void (*)(s32))animPoseRelease)(*(s32 *)(p + 0x28));
                        }
                        goto next;
                    }
                }
                {
                    speed = *(f32 *)(p + 0x20) * marioGameGetSpeedScale();
                    void * hit;
                    if ((*(u32 *)p & 0x80000000U) && *(s8 *)(p + 7) == 0) {
                        SwimVec hpos;
                        f32 radius;
                        hpos.x = *(f32 *)(mp + 0x5c);
                        hpos.z = *(f32 *)(mp + 0x64);
                        hpos.y = *(f32 *)(p + 0xc) - 0.5f * *(f32 *)(p + 0x18);
                        radius = *(f32 *)(p + 0x14) + __fabsf(*(f32 *)(mp + 0x5c) - *(f32 *)(p + 8));
                        hit = func_801416a8(&hpos, is3d, (*(u32 *)p >> 1) & 1, 0, radius, *(f32 *)(p + 0x18), speed,
                                            (*(u32 *)p & 0x20U) ? 90.0f : 270.0f);
                    } else {
                        SwimVec hpos;
                        hpos.x = *(f32 *)(p + 8);
                        hpos.y = *(f32 *)(p + 0xc);
                        hpos.z = *(f32 *)(p + 0x10);
                        hpos.y -= 0.5f * *(f32 *)(p + 0x18);
                        hit = func_801416a8(&hpos, is3d, (*(u32 *)p >> 1) & 1, 0, *(f32 *)(p + 0x14), *(f32 *)(p + 0x18), speed,
                                            (*(u32 *)p & 0x20U) ? 90.0f : 270.0f);
                    }
                    *(u32 *)p &= ~0x80000000U;
                    if (hit != 0) {
                        u8 * h = (u8 *)hit;
                        (*(s16 *)(h + 0xe0))++;
                        switch (*(u16 *)(h + 0xe2)) {
                            case 1:
                                ((void (*)(const char *, void *))spsndSFXOn_3D)(lbl_80332d20 + 0xe3, p + 8);
                                break;
                            case 2:
                                ((void (*)(const char *, void *))spsndSFXOn_3D)(lbl_80332d20 + 0xfe, p + 8);
                                break;
                        }
                        *(u32 *)p &= ~1U;
                        if (*(s8 *)(p + 4) == 0) {
                            ((void (*)(s32))effSoftDelete)(*(s32 *)(p + 0x28));
                        } else {
                            ((void (*)(s32))animPoseRelease)(*(s32 *)(p + 0x28));
                        }
                        goto next;
                    }
                }
                {
                    u32 f = *(u32 *)p;
                    SwimVec dir;
                    if ((f & 0x00000100U) && strcmp((char *)gp + 0x44, lbl_80332d20 + 0x116) == 0 && *(f32 *)(p + 8) > 450.0f) {
                        *(f32 *)(p + 8) = 450.0f;
                        *(u32 *)p &= ~1U;
                        if (*(s8 *)(p + 4) == 0) {
                            ((void (*)(s32))effSoftDelete)(*(s32 *)(p + 0x28));
                        } else {
                            ((void (*)(s32))animPoseRelease)(*(s32 *)(p + 0x28));
                        }
                        goto next;
                    }
                    if (*(s8 *)(p + 4) == 0) {
                        dir = (f & 0x20U) ? lbl_80332d00 : lbl_80332d0c;
                    } else {
                        dir.x = (f & 0x20U) ? 1.0f : -1.0f;
                        if (*(f32 *)(p + 0x24) < 110.0f) {
                            dir.y = (*(s8 *)(p + 5) == 0) ? 1.5f : -1.5f;
                            speed *= 0.5f;
                        } else {
                            dir.y = 0.0f;
                        }
                        dir.z = 0.0f;
                    }
                    ((void (*)(void *, void *))PSVECNormalize)(&dir, &dir);
                    ((void (*)(void *, void *, f32))PSVECScale)(&dir, &dir, speed);
                    ((void (*)(void *, void *, void *))PSVECAdd)(p + 8, &dir, p + 8);
                    *(f32 *)(p + 0x24) -= marioGameGetSpeedScale();
                    if (*(f32 *)(p + 0x24) < 0.0f) {
                        *(u32 *)p &= ~1U;
                        if (*(s8 *)(p + 4) == 0) {
                            ((void (*)(s32))effSoftDelete)(*(s32 *)(p + 0x28));
                        } else {
                            ((void (*)(s32))animPoseRelease)(*(s32 *)(p + 0x28));
                        }
                        goto next;
                    }
                }
                if (marioCheck3d() == 0) {
                    SwimVec pos;
                    f32 sx, sy, sz;
                    pos.x = *(f32 *)(p + 8);
                    pos.y = *(f32 *)(p + 0xc);
                    pos.z = *(f32 *)(p + 0x10);
                    marioGetScreenPos(&pos, &sx, &sy, &sz);
                    if (sx < -50.0f || sx > 658.0f || sy < -50.0f || sy > 530.0f) {
                        *(u32 *)p &= ~1U;
                        if (*(s8 *)(p + 4) == 0) {
                            ((void (*)(s32))effDelete)(*(s32 *)(p + 0x28));
                        } else {
                            ((void (*)(s32))animPoseRelease)(*(s32 *)(p + 0x28));
                        }
                        goto next;
                    }
                }
                if (*(s8 *)(p + 4) == 0) {
                    *(f32 *)(*(u8 **)(*(u8 **)(p + 0x28) + 0xc) + 4) = *(f32 *)(p + 8);
                    *(f32 *)(*(u8 **)(*(u8 **)(p + 0x28) + 0xc) + 8) = *(f32 *)(p + 0xc);
                    *(f32 *)(*(u8 **)(*(u8 **)(p + 0x28) + 0xc) + 0xc) = *(f32 *)(p + 0x10);
                } else {
                    if (strcmp(animPoseGetCurrentAnim(*(s32 *)(p + 0x28)), lbl_80332d20 + 0xd3) == 0 &&
                        ((f32 (*)(s32))animPoseGetLoopTimes)(*(s32 *)(p + 0x28)) >= 1.0f) {
                        ((void (*)(s32, const char *, s32))animPoseSetAnim)(*(s32 *)(p + 0x28), lbl_80332d20 + 0x11d, 1);
                    }
                    ((void (*)(s32))animPoseMain)(*(s32 *)(p + 0x28));
                    ((f32 (*)(void *))dispCalcZ)(p + 8);
                    ((void (*)(s32, s32, f32, void *, void *))dispEntry)(5, 4, 0.0f, (void *)func_8011574c, p);
                }
            }
        next:
            i++;
            arr += 0x30;
            {
                u8 * m2 = (u8 *)marioGetPtr();
                u8 * w2 = (*(u32 *)(m2 + 4) & 0x00400000U) ? *(u8 **)(m2 + 0x35c) : 0;
                s32 limit = (*(s32 *)w2 != 0) ? 0x18 : 4;
                if (i >= limit) {
                    break;
                }
            }
        }
    }
}


extern void func_8012d8b4(void);
extern void func_801510a4(f32 *, f32 *);
extern s32 func_80152194(void);
extern s32 func_8015157c(void);

void func_80116afc(u8 * mp);
void func_80116afc(u8 * mp) {
    f32 ang, mag;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0) &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        if (!marioCheck3d()) {
            *(f32 *)(mp + 0x374) = func_8015051c(*(f32 *)(mp + 0x184));
        } else {
            *(f32 *)(mp + 0x374) = (*(u32 *)(mp + 8) & 0x80000000U) ? 90.0f : 180.0f;
        }
        *(f32 *)(mp + 0x378) = 0.0f;
        if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x1354) = 0.0f;
            *(f32 *)(mp + 0x1358) = 0.0f;
            *(f32 *)(mp + 0x135c) = 0.0f;
            func_80114054();
            func_8012d8b4();
        }
        if (*(u32 *)(mp + 4) & 0x00800000U) {
            marioChgPose(lbl_80332d20 + 0x11d);
            *(s32 *)(mp + 0x3ac) = 0;
        } else if (*(void **)(mp + 0x3a4) != 0) {
            marioChgPose(lbl_80332d20 + 0x13e);
            *(s32 *)(mp + 0x3ac) = 2;
        } else if (*(s32 *)(mp + 0x3ac) != 4) {
            if (*(u32 *)(mp + 4) & 0x00200000U) {
                marioChgPose(lbl_80332d20 + 0x134);
            } else {
                marioChgPose(lbl_80332d20);
            }
            *(s32 *)(mp + 0x3ac) = 0;
            func_80117b34();
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(u32 *)(mp + 4) |= 0x00400000U;
    }
    func_80116844();
    if (func_80148870() != 0) {
        return;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            if (*(f32 *)(mp + 0x148) <= 0.0f) {
                *(s32 *)(mp + 0x368) = 0;
            }
            func_801510a4(&ang, &mag);
            if (mag > 20.0f) {
                *(f32 *)(mp + 0x374) = (f32)(s32)ang;
            }
            func_801515a4();
            func_801163c8();
            *(f32 *)(mp + 0x1354) = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x1354) + (*(f32 *)(mp + 0x1354) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
            *(f32 *)(mp + 0x1358) = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x1358) + (*(f32 *)(mp + 0x1358) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
            *(f32 *)(mp + 0x135c) = (f32)(s32)(1000.0f * *(f32 *)(mp + 0x135c) + (*(f32 *)(mp + 0x135c) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
            if (func_80152194() != 0) {
                func_80114968(0);
            }
            break;
        }
        case 1:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 0;
            }
            break;
        case 10:
        case 11:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 80.0f) {
                *(f32 *)(mp + 0x148) = (2.0f * *(f32 *)(mp + 0x44)) / 80.0f;
            }
            switch (*(s32 *)(mp + 0x3c)) {
                case 10:
                    if (*(f32 *)(mp + 0x44) <= 60.0f) {
                        (*(s32 *)(mp + 0x3c))++;
                    }
                    break;
                case 11: {
                    func_801510a4(&ang, &mag);
                    if (mag || func_8015157c() != 0 || *(f32 *)(mp + 0x44) <= 20.0f) {
                        if (*(u32 *)(mp + 4) & 0x00800000U) {
                            marioChgPose(lbl_80332d20 + 0x11d);
                        } else if (*(u32 *)(mp + 4) & 0x00200000U) {
                            marioChgPose(lbl_80332d20 + 0x134);
                        } else {
                            marioChgPose(lbl_80332d20);
                        }
                        *(f32 *)(mp + 0x44) = 20.0f;
                        *(f32 *)(mp + 0x37c) = *(f32 *)(mp + 0x148);
                        (*(s32 *)(mp + 0x3c))++;
                    }
                    break;
                }
            }
            break;
        case 12:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                *(f32 *)(mp + 0x148) = *(f32 *)(mp + 0x37c) * (*(f32 *)(mp + 0x44) / 20.0f);
            } else {
                *(f32 *)(mp + 0x148) = 0.0f;
                *(f32 *)(mp + 0x1354) = 0.0f;
                *(f32 *)(mp + 0x1358) = 0.0f;
                *(f32 *)(mp + 0x135c) = 0.0f;
                if (!marioCheck3d()) {
                    *(f32 *)(mp + 0x374) = func_8015051c(*(f32 *)(mp + 0x184));
                } else {
                    *(f32 *)(mp + 0x374) = (*(u32 *)(mp + 8) & 0x80000000U) ? 90.0f : 180.0f;
                }
                *(s32 *)(mp + 0x3c) = 0;
                *(f32 *)(mp + 0x378) = 0.0f;
                if (!(*(u32 *)(mp + 4) & 0x00040000U)) {
                    func_8012b018(2, 75.0f);
                }
                *(u32 *)(mp + 4) &= ~0x00040000U;
                *(f32 *)(mp + 0x1478) = 0.0f;
            }
            break;
        case 20:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 0;
            }
            break;
    }
    if (func_801177e4() != 0) {
        return;
    }
    if (!marioCheck3d()) {
        if (*(f32 *)(mp + 0x168)) {
            f32 ang = *(f32 *)(mp + 0x16c);
            *(f32 *)(mp + 0x1b4) = ang;
            *(f32 *)(mp + 0x188) = ang;
            *(f32 *)(mp + 0x174) = ang;
        }
    } else {
        SwimVec v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        f32 dir = *(f32 *)(mp + 0x174);
        if ((f32)*(s8 *)(mp + 0x317) < 0.0f) {
            if ((f32)*(s8 *)(mp + 0x316) < 0.0f || v.x > 0.0f) {
                dir = 45.0f;
            } else if ((f32)*(s8 *)(mp + 0x316) > 0.0f || v.x < 0.0f) {
                dir = 135.0f;
            } else {
                dir = 90.0f;
            }
        } else if ((f32)*(s8 *)(mp + 0x317) > 0.0f) {
            if ((f32)*(s8 *)(mp + 0x316) < 0.0f || v.x > 0.0f) {
                dir = 315.0f;
            } else if ((f32)*(s8 *)(mp + 0x316) > 0.0f || v.x < 0.0f) {
                dir = 225.0f;
            } else {
                dir = 270.0f;
            }
        } else if (*(u32 *)(mp + 8) & 0x80000000U) {
            if ((f32)*(s8 *)(mp + 0x316) < 0.0f || v.x > 0.0f) {
                dir = 45.0f;
            } else if ((f32)*(s8 *)(mp + 0x316) > 0.0f || v.x < 0.0f) {
                dir = 135.0f;
            }
        } else {
            if ((f32)*(s8 *)(mp + 0x316) < 0.0f || v.x > 0.0f) {
                dir = 0.0f;
            } else if ((f32)*(s8 *)(mp + 0x316) > 0.0f || v.x < 0.0f) {
                dir = 180.0f;
            }
        }
        *(f32 *)(mp + 0x1b4) = dir;
        *(f32 *)(mp + 0x188) = dir;
        *(f32 *)(mp + 0x174) = dir;
    }
}

#ifdef __cplusplus
}
#endif
