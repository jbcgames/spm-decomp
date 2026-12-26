#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805adfe0;
extern u8 itemDataTable[];

extern void *memset(void *dst, s32 val, u32 size);
extern f32 frand(f32 max);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern s32 irand(s32 max);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern s32 strcmp(const char *a, const char *b);
extern void *__memAlloc(s32 heap, u32 size);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void animPoseDrawMtx(s32 id, f32 mtx[3][4], f32 rotY, s32 mode, f32 scale);
extern void animPoseSetAnim(s32 id, const char *name, s32 force);
extern void animPoseRelease(s32 id);
extern void iconDelete(const char *name);
extern void iconFlagOn(const char *name, s32 flag);
extern void effSoftDelete(void *eff);
extern void *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);
extern s32 camCheck3d(s32 id);

u8 *itemGetWork(void);
void func_8007dd50(void);
void itemReInit(void);
void func_80077c48(void);
void func_80077c90(void);
s32 itemCheckForId(s32 id);
f32 func_8007d868(u8 *item);
void itemInit(void);
void func_80077724(s32 camId, u8 *item);
u8 *itemNameToPtr(const char *name);
s32 func_8007bc2c(const char *name);
void itemSetAnim(const char *name, const char *anim);
void itemDelete(const char *name);
s32 func_8007be24(u8 *a, u8 *b);
void func_8007e0e4(u8 *item);
void func_8007dd60(s32 camId);
void func_8007d454(u8 *item);

u8 *itemGetWork(void) {
    return lbl_805adfe0;
}

void func_8007dd50(void) {
    lbl_805adfe0[0x68] = 0;
}

void itemReInit(void) {
    memset(*(void **)(lbl_805adfe0 + 4), 0, (u32)(*(s32 *)lbl_805adfe0 * 0x88));
    lbl_805adfe0[0x68] = 0;
    *(u32 *)(lbl_805adfe0 + 0x6c) = 0;
}

void func_80077c48(void) {
    u8 *entry = *(u8 **)(lbl_805adfe0 + 4);
    s32 i;
    for (i = 0; i < *(s32 *)lbl_805adfe0; i++, entry += 0x88) {
        u32 flags = *(u32 *)entry;
        if ((flags & 1U) && !(flags & 0x00800000U)) {
            *(u32 *)entry = flags | 0x02000000U;
        }
    }
}

void func_80077c90(void) {
    u8 *entry = *(u8 **)(lbl_805adfe0 + 4);
    s32 i;
    for (i = 0; i < *(s32 *)lbl_805adfe0; i++, entry += 0x88) {
        u32 flags = *(u32 *)entry;
        if ((flags & 1U) && !(flags & 0x00800000U)) {
            *(u32 *)entry = flags & ~0x02000000U;
        }
    }
}

s32 itemCheckForId(s32 id) {
    s32 i;
    u8 *wp = lbl_805adfe0;
    s32 n = *(s32 *)wp;
    u8 *entry = *(u8 **)(wp + 4);
    for (i = 0; i < n; i++, entry += 0x88) {
        if ((*(u32 *)entry & 1U) && *(s16 *)(entry + 0x10) == id) {
            return 1;
        }
    }
    return 0;
}

f32 func_8007d868(u8 *item) {
    u32 flags = *(u32 *)item;
    if (flags & 0x10000000U) {
        return 0.0f;
    }
    if (flags & 0x80000000U) {
        return 90.0f;
    }
    if (flags & 0x20000000U) {
        return 180.0f;
    }
    if (flags & 0x40000000U) {
        return 270.0f;
    }
    return 0.0f;
}

void itemInit(void) {
    memset(lbl_805adfe0, 0, 0x80U);
    *(s32 *)lbl_805adfe0 = 0x100;
    *(void **)(lbl_805adfe0 + 4) = __memAlloc(0, (u32)(*(s32 *)lbl_805adfe0 * 0x88));
    lbl_805adfe0[0x68] = 0;
    *(u32 *)(lbl_805adfe0 + 0x6c) = 0;
    *(s32 *)(lbl_805adfe0 + 0x74) = -1;
}

void func_80077724(s32 camId, u8 *item) {
    f32 mtx[3][4];
    (void)camId;
    PSMTXTrans(mtx, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c));
    animPoseDrawMtx(*(s32 *)(item + 0x28), mtx, 0.0f, 1, 2.0f);
    animPoseDrawMtx(*(s32 *)(item + 0x28), mtx, 0.0f, 2, 2.0f);
    animPoseDrawMtx(*(s32 *)(item + 0x28), mtx, 0.0f, 3, 2.0f);
}

u8 *itemNameToPtr(const char *name) {
    s32 i;
    u8 *wp = lbl_805adfe0;
    u8 *entry = *(u8 **)(wp + 4);
    s32 n = *(s32 *)wp;
    for (i = 0; i < n; i++, entry += 0x88) {
        if ((*(u32 *)entry & 1U) && strcmp((const char *)(entry + 4), name) == 0) {
            break;
        }
    }
    if (i < *(s32 *)wp) {
        return entry;
    }
    return NULL;
}

s32 func_8007bc2c(const char *name) {
    u8 *entry = itemNameToPtr(name);
    if (entry == NULL) {
        return 0;
    }
    return *(u16 *)(entry + 0x34) == 8;
}

void itemSetAnim(const char *name, const char *anim) {
    u8 *entry = itemNameToPtr(name);
    if (entry != NULL && *(s32 *)(entry + 0x28) != -1) {
        animPoseSetAnim(*(s32 *)(entry + 0x28), anim, 0);
    }
}

void itemDelete(const char *name) {
    u8 *wp;
    u8 *entry;
    s32 n;
    s32 i;
    wp = lbl_805adfe0;
    entry = *(u8 **)(wp + 4);
    n = *(s32 *)wp;
    for (i = 0; i < n; i++, entry += 0x88) {
        if ((*(u32 *)entry & 1U) && strcmp((const char *)(entry + 4), name) == 0) {
            break;
        }
    }
    if (i < *(s32 *)wp) {
        if (*(void **)(entry + 0x24) != NULL) {
            iconDelete((const char *)(entry + 4));
        }
        if (*(s32 *)(entry + 0x28) != -1) {
            animPoseRelease(*(s32 *)(entry + 0x28));
        }
        memset(entry, 0, 0x88U);
    }
}

s32 func_8007be24(u8 *a, u8 *b) {
    u32 fb = *(u32 *)(b + 4);
    u32 both = fb & *(u32 *)(a + 4);
    if (both & 0x60000000U) {
        return 0;
    }
    if (both & 0x00000200U) {
        return 0;
    }
    if (fb & 0x00080000U) {
        return 0;
    }
    if (fb & 0x00002000U) {
        return 0;
    }
    if (fb & 0x00000001U) {
        return 0;
    }
    if (fb & 0x04000000U) {
        return 0;
    }
    if (!(fb & 0x80000000U)) {
        return 1;
    }
    {
        u8 *sub = *(u8 **)(b + 0x100);
        if (*(u32 *)sub & 0x00000100U) {
            return 0;
        }
    }
    return __fabs(*(f32 *)(a + 0xc) - *(f32 *)(b + 0xf0)) <= 100.0f;
}

void func_8007e0e4(u8 *item) {
    if (*(u32 *)item & 0x00004000U) {
        u8 **holder;
        u8 *wp = lbl_805adfe0;
        holder = *(u8 ***)(wp + 0x6c);
        if (holder != NULL) {
            s32 n;
            u8 *p = *holder;
            s32 i;
            n = *(s32 *)(wp + 0x70);
            for (i = 0; i < n; i++, p += 0x1c) {
                if (*p != 0) {
                    u8 *it = *(u8 **)(p + 0x18);
                    if (it != NULL && strcmp((const char *)(it + 4), (const char *)(item + 4)) == 0) {
                        *p = 0;
                        effSoftDelete(*(void **)(p + 0x14));
                        *(void **)(p + 0x14) = NULL;
                        *(void **)(p + 0x18) = NULL;
                        break;
                    }
                }
            }
        }
    }
}

void func_8007dd60(s32 camId) {
    marioGetPtr();
    {
        u8 **holder = *(u8 ***)(lbl_805adfe0 + 0x6c);
        if (holder != NULL) {
            u8 *p = *holder;
            s32 i;
            for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0x70); i++, p += 0x1c) {
                if (*p != 0) {
                    u8 *it = *(u8 **)(p + 0x18);
                    if (it != NULL) {
                        f32 mult = 1.0f;
                        f32 mtx[3][4];
                        if (*(s16 *)(it + 0x10) == 2) {
                            mult = 3.0f;
                        }
                        PSMTXTrans(mtx, *(f32 *)(it + 0x14), 20.0f * mult + *(f32 *)(it + 0x18), *(f32 *)(it + 0x1c));
                        {
                            u8 *cam = (u8 *)camGetPtr(camId);
                            f32 rot = -*(f32 *)(cam + 0x180);
                            animPoseDrawMtx(*(s32 *)(lbl_805adfe0 + 0x74), mtx, rot, 2, 2.0f);
                        }
                    }
                }
            }
        }
    }
}

void func_8007d454(u8 *item) {
    u8 *icon = *(u8 **)(item + 0x24);
    *(u32 *)(item + 0x7c) = *(u32 *)item;
    *(s16 *)(item + 0x34) = 0xa;
    *(s16 *)(item + 0x36) = 0;
    *(u32 *)(item + 0x74) = 0;
    *(u32 *)(item + 0x70) = 0;
    *(u32 *)item |= 0x00040000U;
    *(u32 *)item &= ~0x00000300U;
    *(u32 *)item &= ~0x00001000U;
    if (icon != NULL) {
        *(f32 *)(icon + 0x18) = 0.0f;
    }
    if (camCheck3d(5) == 0) {
        s32 i;
        u8 *entry = *(u8 **)(lbl_805adfe0 + 4);
        for (i = 0; i < *(s32 *)lbl_805adfe0; i++, entry += 0x88) {
            u32 ef = *(u32 *)entry;
            if ((ef & 1U) && !(ef & 0x00800000U) && item != entry &&
                *(s16 *)(item + 0x10) == *(s16 *)(entry + 0x10) &&
                *(f32 *)(item + 0x14) == *(f32 *)(entry + 0x14) &&
                *(f32 *)(item + 0x18) == *(f32 *)(entry + 0x18)) {
                *(u32 *)entry = ef | 0x00800000U;
                iconFlagOn((const char *)(entry + 4), 2);
            }
        }
    }
}


extern void swSet(s32 flag);
extern void _swSet(s32 flag);
extern void swGameCoinSet(s32 id);
extern void swCoinSet(s32 id);
extern void * smartAlloc(u32 size, s32 type);
void func_8007d8fc(s32 idx, void *entry);
extern void iconFlagOff(const char * name, s32 flag);
extern u8 * gp;

void func_8007d568(u8 * item);
void func_8007dc24(void);
void func_8007d684(u8 * item);

void func_8007d568(u8 * item) {
    s32 i;
    u8 * p;
    *(u32 *)item = (*(u32 *)item | 8U) & ~0x00040000U;
    if (camCheck3d(5) == 0) {
        p = *(u8 **)(lbl_805adfe0 + 4);
        for (i = 0; i < *(s32 *)lbl_805adfe0; i++, p += 0x88) {
            if ((*(u32 *)p & 1U) && (*(u32 *)p & 0x00800000U)) {
                s32 sw = *(s32 *)(p + 0x2c);
                if (sw != 0) {
                    if (sw >= -130000000 && sw <= -120000000) {
                        swSet(sw + 130000000);
                    } else if (sw >= -110000000 && sw <= -100000000) {
                        _swSet(sw + 110000000);
                    }
                }
                if (*(s16 *)(p + 0x12) == 0 && *(s16 *)(p + 0x10) == 1) {
                    swGameCoinSet(*(s32 *)(p + 0x80));
                } else {
                    swCoinSet(*(s32 *)(p + 0x80));
                }
                itemDelete((const char *)(p + 4));
            }
        }
    }
}

void func_8007dc24(void) {
    camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120));
    if (lbl_805adfe0[0x68] != 0) {
        return;
    }
    if (*(void **)(lbl_805adfe0 + 0x6c) == NULL) {
        s32 i;
        u8 * p;
        *(s32 *)(lbl_805adfe0 + 0x70) = 0x1e;
        *(void **)(lbl_805adfe0 + 0x6c) = smartAlloc((u32)(*(s32 *)(lbl_805adfe0 + 0x70) * 0x1c), 1);
        memset(**(void ***)(lbl_805adfe0 + 0x6c), 0, (u32)(*(s32 *)(lbl_805adfe0 + 0x70) * 0x1c));
        p = **(u8 ***)(lbl_805adfe0 + 0x6c);
        for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0x70); i++, p += 0x1c) {
            func_8007d8fc(i, p);
        }
    } else {
        s32 i;
        u8 * p = **(u8 ***)(lbl_805adfe0 + 0x6c);
        for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0x70); i++, p += 0x1c) {
            if (p[0] == 0) {
                func_8007d8fc(i, p);
            }
        }
    }
    lbl_805adfe0[0x68] = 1;
    *(s64 *)(lbl_805adfe0 + 0x78) = *(s64 *)(gp + 0xf8);
}

void func_8007d684(u8 * item) {
    if (*(u16 *)(item + 0x34) != 10) {
        return;
    }
    *(u32 *)item &= ~0x00040000U;
    *(u16 *)(item + 0x34) = 11;
    *(u16 *)(item + 0x36) = 0;
    if (*(s16 *)(item + 0x10) >= 0x41 && *(s16 *)(item + 0x10) < 0xd8) {
        *(u32 *)item |= 0x600U;
        *(s32 *)(item + 0x74) = 6000;
        *(s32 *)(item + 0x70) = 0;
    } else {
        if (*(u32 *)(item + 0x7c) & 0x200U) {
            *(u32 *)item |= 0x200U;
            *(s32 *)(item + 0x74) = 6000;
            *(s32 *)(item + 0x70) = 0;
        }
        if (*(u32 *)(item + 0x7c) & 0x400U) {
            *(u32 *)item |= 0x400U;
        }
    }
    if (camCheck3d(5) == 0) {
        s32 i;
        u8 * p = *(u8 **)(lbl_805adfe0 + 4);
        for (i = 0; i < *(s32 *)lbl_805adfe0; i++, p += 0x88) {
            if ((*(u32 *)p & 1U) && (*(u32 *)p & 0x00800000U)) {
                *(f32 *)(p + 0x14) = *(f32 *)(item + 0x14);
                *(f32 *)(p + 0x18) = *(f32 *)(item + 0x18);
                *(u32 *)p &= ~0x00800000U;
                iconFlagOff((const char *)(p + 4), 2);
            }
        }
    }
}


typedef struct { f32 x, y, z; } ItemVec3;
typedef struct {
    u32 flags;
    u32 mask;
    u32 unk_08;
    ItemVec3 pos;
    ItemVec3 dir;
    ItemVec3 hitPos;
    ItemVec3 hitNorm;
    f32 dist;
    u32 unk_40[3];
} ItemHitCheck;

extern f32 func_801318bc(void);
extern void PSVECScale(const void * src, void * dst, f32 scale);
extern void PSVECAdd(const void * a, const void * b, void * dst);
extern void PSVECSubtract(const void * a, const void * b, void * dst);
extern f32 PSVECDotProduct(const void * a, const void * b);
extern void * hitCheckVecFilter(void * hc, s32 (*filter)(u8 *, u8 *));
extern void pouchAddCoin(s32 n);
extern void swSet(s32 id);
extern void _swSet(s32 id);
extern void swGameCoinSet(s32 id);
extern void swCoinSet(s32 id);
extern s32 marioCheck3d(void);
extern s32 marioGetPaneForPos(const void * pos);

void * func_8007ce34(u8 * item);
void func_8007cfc0(u8 * mobj);
u8 * func_8007d1f4(f32 * outDist, f32 x, f32 y, f32 z, f32 w, f32 h);

void * func_8007ce34(u8 * item) {
    u8 * mp = (u8 *)marioGetPtr();
    ItemHitCheck hc;
    ItemVec3 v;
    void * hit;
    PSVECScale(mp + 0x1370, &v, 0.5f * func_801318bc());
    PSVECAdd(mp + 0x5c, &v, &hc.pos);
    hc.dir = *(ItemVec3 *)(mp + 0x1370);
    v.x = *(f32 *)(item + 0x14) - *(f32 *)(mp + 0x5c);
    v.y = *(f32 *)(item + 0x18) - *(f32 *)(mp + 0x60);
    v.z = *(f32 *)(item + 0x1c) - *(f32 *)(mp + 0x64);
    hc.dist = 18.0f + PSVECDotProduct(mp + 0x1370, &v);
    if (camCheck3d(5)) {
        hc.mask = 0x40000000U;
    } else {
        hc.mask = 0x20000000U;
    }
    hit = hitCheckVecFilter(&hc, func_8007be24);
    if (hit != NULL) {
        v.x = hc.hitPos.x - *(f32 *)(item + 0x14);
        v.y = hc.hitPos.y - *(f32 *)(item + 0x18);
        v.z = hc.hitPos.z - *(f32 *)(item + 0x1c);
        PSVECScale(mp + 0x1370, &v, PSVECDotProduct(mp + 0x1370, &v) - 18.0f);
        *(f32 *)(item + 0x14) += v.x;
        *(f32 *)(item + 0x18) += v.y;
        *(f32 *)(item + 0x1c) += v.z;
    }
    return hit;
}

void func_8007cfc0(u8 * mobj) {
    ItemVec3 center, minPos, maxPos;
    u8 * item;
    s32 i;
    marioGetPtr();
    PSVECAdd(mobj + 0x18, mobj + 0x200, &center);
    PSVECSubtract(&center, mobj + 0x1f4, &minPos);
    PSVECAdd(&center, mobj + 0x1f4, &maxPos);
    if (!camCheck3d(5)) {
        minPos.z = -1000.0f;
        maxPos.z = 1000.0f;
    }
    item = *(u8 **)(lbl_805adfe0 + 4);
    for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0); i++, item += 0x88) {
        u32 flags = *(u32 *)(item + 0);
        if (!(flags & 1U) || (flags & 2U) || (flags & 0x4000U)) {
            continue;
        }
        if (!(minPos.x < *(f32 *)(item + 0x14) && *(f32 *)(item + 0x14) < maxPos.x)) continue;
        if (!(minPos.z < *(f32 *)(item + 0x1c) && *(f32 *)(item + 0x1c) < maxPos.z)) continue;
        if (!(minPos.y < *(f32 *)(item + 0x18) && *(f32 *)(item + 0x18) < 5.0f + maxPos.y)) continue;
        switch (*(s16 *)(item + 0x10)) {
        case 1:
        case 2: {
            s32 sw;
            *(s16 *)(item + 0x34) = 2;
            *(s16 *)(item + 0x36) = 0;
            if (*(s16 *)(item + 0x10) == 1) {
                pouchAddCoin(1);
            } else {
                pouchAddCoin(3);
            }
            sw = *(s32 *)(item + 0x2c);
            if (sw != 0) {
                if (sw >= -130000000 && sw <= -120000000) {
                    swSet(sw + 130000000);
                } else if (sw >= -110000000 && sw <= -100000000) {
                    _swSet(sw + 110000000);
                }
            }
            if (*(s16 *)(item + 0x12) == 0 && *(s16 *)(item + 0x10) == 1) {
                swGameCoinSet(*(s32 *)(item + 0x80));
            } else {
                swCoinSet(*(s32 *)(item + 0x80));
            }
            break;
        }
        default:
            *(s32 *)(item + 0x54) = 0;
            *(s32 *)(item + 0x50) = 0;
            *(f32 *)(item + 0x48) = 300.0f;
            break;
        }
    }
}

u8 * func_8007d1f4(f32 * outDist, f32 x, f32 y, f32 z, f32 w, f32 h) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * item;
    u8 * best = NULL;
    s32 i;
    *outDist = 10000.0f;
    item = *(u8 **)(lbl_805adfe0 + 4);
    for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0); i++, item += 0x88) {
        u32 flags = *(u32 *)(item + 0);
        f32 dist;
        if (!(flags & 1U)) continue;
        if (flags & 0x000a0002U) continue;
        if (flags & 0x04000000U) continue;
        if (flags & 0x00040000U) continue;
        if (*(u16 *)(item + 0x34) == 8) continue;
        if ((flags & 0x80U) && !(*(u32 *)(mp + 0) & 0x02000000U)) continue;
        if (!(flags & 0x80U) && (*(u32 *)(mp + 0) & 0x02000000U)) continue;
        if (!marioCheck3d()) {
            if (*(u32 *)(item + 0) & 0x00200000U) continue;
        } else {
            if (*(u32 *)(item + 0) & 0x00100000U) continue;
        }
        if (*(s32 *)(camGetPtr(5) + 0x158) == 1) {
            ItemVec3 qp, ip;
            ip.x = *(f32 *)(item + 0x14);
            ip.y = *(f32 *)(item + 0x18);
            ip.z = *(f32 *)(item + 0x1c);
            qp.x = x; qp.y = y; qp.z = z;
            if (marioGetPaneForPos(&qp) != marioGetPaneForPos(&ip)) continue;
        }
        if (*(f32 *)(item + 0x18) > y) {
            if (*(f32 *)(item + 0x18) > y + h) continue;
        } else {
            if (y > 18.0f + *(f32 *)(item + 0x18)) continue;
        }
        if (camCheck3d(5)) {
            dist = distABf(x, z, *(f32 *)(item + 0x14), *(f32 *)(item + 0x1c));
        } else {
            dist = distABf(x, 0.0f, *(f32 *)(item + 0x14), 0.0f);
        }
        if (dist > 0.5f * (18.0f + w)) continue;
        if (dist < *outDist) {
            *outDist = dist;
            best = item;
        }
    }
    return best;
}


#define ITEM_TICKS_TO_USEC(t) (((s64)(t) * 8) / ((*(u32 *)0x800000f8 / 4) / 125000))

s32 func_8007a2e0(u8 * item);
s32 func_8007a2e0(u8 * item) {
    switch (*(u16 *)(item + 0x36)) {
    case 0:
        *(u16 *)(item + 0x36) = 1;
        *(s64 *)(item + 0x50) = 0;
        *(f32 *)(item + 0x44) = 100.0f + frand(100.0f);
        *(f32 *)(item + 0x3c) = frand(360.0f);
        *(f32 *)(item + 0x40) = frand(360.0f);
        *(u32 *)(item + 0) &= ~0x00020000U;
        break;
    case 1:
        if (*(f32 *)(item + 0x44) > 0.1f) {
            f32 dt = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x58)) / 1000000.0f;
            f32 t0 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50)) / 1000000.0f;
            f32 t1 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50) + *(s64 *)(item + 0x58));
            f32 vx, vz, vy;
            (void)t1;
            {
                f32 s1 = (f32)sin((f32)(0.017453292f * *(f32 *)(item + 0x3c)));
                vx = dt * ((*(f32 *)(item + 0x44) * (f32)cos((f32)(0.017453292f * *(f32 *)(item + 0x40)))) * s1);
            }
            {
                f32 c1 = (f32)cos((f32)(0.017453292f * *(f32 *)(item + 0x3c)));
                vz = dt * ((*(f32 *)(item + 0x44) * (f32)cos((f32)(0.017453292f * *(f32 *)(item + 0x40)))) * -c1);
            }
            vy = dt * (*(f32 *)(item + 0x44) * (f32)sin((f32)(0.017453292f * *(f32 *)(item + 0x40))));
            switch (*(s16 *)(item + 0x12)) {
            case 0x11:
            case 0x12:
                if (t0 > 1.0f) {
                    *(u32 *)(item + 0) |= 8U;
                    return 0;
                }
                break;
            }
            *(f32 *)(item + 0x14) += vx;
            *(f32 *)(item + 0x18) += vy;
            *(f32 *)(item + 0x44) *= 0.97f;
            *(f32 *)(item + 0x1c) += vz;
        } else {
            switch (*(s16 *)(item + 0x12)) {
            case 0x11:
            case 0x12:
                *(u32 *)(item + 0) |= 8U;
                return 0;
            }
        }
        break;
    }
    return 0;
}


extern void func_800a08a8(s32 type, f32 x, f32 y, f32 z, f32 s);
extern void spsndSFXOn_3D(const char *sfx, const f32 *pos);
extern void pouchAddCoin(s32 n);
extern void func_800a4868(s32 type, f32 x, f32 y, f32 z, f32 s);
extern void func_800a49a4(void);
extern void func_80154f3c(s32 flag, s32 mode);
extern void func_800b3014(s32 a);
extern void pouchAddHp(s32 hp);
extern f32 func_801318bc(void);
extern void func_80091654(s32 val, f32 x, f32 y, f32 z);
extern void func_80091788(void);
extern void func_801561d4(s32 a, s32 b);
extern void func_80118b6c(void);
extern void func_80251aac(s32 type, f32 x, f32 y, f32 z, f32 s);
extern void func_80251d24(s32 type);
extern void func_80115a70(void);
extern void func_80115b04(void);
extern void func_80115b98(void);
extern void func_80115c44(void);
extern void func_80115d84(void);

void itemHandlePickupEffect(const f32 *pos, s32 itemId);
void itemHandlePickupEffect(const f32 *pos, s32 itemId) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 i;
    f32 p[3];

    switch (itemId) {
        case 1:
            func_800a08a8(0, pos[0], 17.5f + pos[1], pos[2], 1.0f);
            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", pos);
            pouchAddCoin(1);
            break;
        case 2:
            for (i = 0; i < 5; i++) {
                p[0] = pos[0] + (-45.0f + frand(90.0f));
                p[1] = 30.0f + (pos[1] + (-45.0f + frand(90.0f)));
                p[2] = pos[2] + (-45.0f + frand(90.0f));
                func_800a08a8(1, p[0], p[1], p[2], 1.0f);
            }
            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", pos);
            pouchAddCoin(3);
            break;
        case 3:
            func_800a4868(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_800a49a4();
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            func_80154f3c(0x400, 2);
            break;
        case 4:
            func_800a4868(1, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_800a49a4();
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            func_80154f3c(0x800, 2);
            break;
        case 5:
            func_800b3014(4);
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            spsndSFXOn_3D("SFX_I_HAPPYFLOWER1", pos);
            func_80154f3c(0x1000, 2);
            break;
        case 6:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            pouchAddHp(*(u16 *)(itemDataTable + itemId * 0x2c + 0x1c));
            func_80091654(10, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60) + func_801318bc(), *(f32 *)(mp + 0x64));
            func_80091788();
            func_801561d4(1, 8);
            break;
        case 7:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            pouchAddHp(*(u16 *)(itemDataTable + itemId * 0x2c + 0x1c));
            func_80091654(20, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60) + func_801318bc(), *(f32 *)(mp + 0x64));
            func_80091788();
            func_801561d4(1, 8);
            break;
        case 8:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            pouchAddHp(*(u16 *)(itemDataTable + itemId * 0x2c + 0x1c));
            func_80091654(50, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60) + func_801318bc(), *(f32 *)(mp + 0x64));
            func_80091788();
            func_801561d4(1, 8);
            break;
        case 9:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            func_80154f3c(0x4000, 2);
            break;
        case 10:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            func_80118b6c();
            break;
        case 11:
            func_80251aac(3, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_80251d24(3);
            spsndSFXOn_3D("SFX_I_CHOCO_SPEEDUP1", pos);
            func_80115a70();
            break;
        case 12:
            func_80251aac(2, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_80251d24(2);
            spsndSFXOn_3D("SFX_I_CHOCO_POWERUP1", pos);
            func_80115b04();
            break;
        case 13:
            func_80251aac(1, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_80251d24(1);
            spsndSFXOn_3D("SFX_I_CHOCO_MISSILE1", pos);
            func_80115b98();
            break;
        case 14:
            func_80251aac(4, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_80251d24(4);
            spsndSFXOn_3D("SFX_I_CHOCO_BUNSIN1", pos);
            func_80115c44();
            break;
        case 15:
            func_80251aac(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            func_80251d24(0);
            spsndSFXOn_3D("SFX_I_CHOCO_BARRIER1", pos);
            func_80115d84();
            break;
        case 0:
        default:
            spsndSFXOn_3D("SFX_ITEM_GET_ITEM1", pos);
            break;
    }
}


extern s32 marioGetGravity(void);
extern void marioGetGravUnitDown(f32 *out);
extern void func_800a08a8(s32 a, f32 x, f32 y, f32 z, f32 scale);
void *func_8007bee4(u8 *item, f32 *x, f32 *y, f32 *z, f32 *angOut, f32 vx, f32 vz, f32 ang);
void *func_8007c8ec(u8 *item, f32 *x, f32 *y, f32 *z, f32 vy);
void *func_8007c3b8(u8 *item, f32 *x, f32 *y, f32 *z, f32 vy);
extern u32 hitGetAttr(void);
extern void func_80079468(u8 *item);

#define ITEM_USEC_TO_TICKS(usec) ((s64)(((usec) * (f32)((*(u32 *)0x800000f8 >> 2) / 125000)) / 8.0f))

s32 func_80079814(u8 *item);
s32 func_80079814(u8 *item) {
    switch (*(u16 *)(item + 0x36)) {
        case 0:
            *(u16 *)(item + 0x36) = 1;
            *(s64 *)(item + 0x50) = 0;
            switch (*(u16 *)(item + 0x34)) {
                case 2:
                    *(f32 *)(item + 0x44) = 0.0f;
                    *(f32 *)(item + 0x3c) = 0.0f;
                    *(f32 *)(item + 0x48) = 340.0f;
                    break;
                case 4:
                    *(f32 *)(item + 0x44) = 90.0f;
                    *(f32 *)(item + 0x3c) = 90.0f;
                    if (*(u32 *)item & 0x40) {
                        *(f32 *)(item + 0x3c) = 180.0f;
                    }
                    *(f32 *)(item + 0x48) = 300.0f;
                    break;
                case 5:
                    *(f32 *)(item + 0x44) = 50.0f + frand(100.0f);
                    if (*(u32 *)item & 0x20) {
                        { f32 camY = *(f32 *)(camGetPtr(5) + 0x180); f32 marioY = *(f32 *)((u8 *)marioGetPtr() + 0x180); *(f32 *)(item + 0x3c) = (270.0f - marioY) + camY; }
                        *(f32 *)(item + 0x3c) += (irand(1000) > 500) ? 180.0f : 0.0f;
                    }
                    if (*(u32 *)item & 0x40) {
                        { f32 camY = *(f32 *)(camGetPtr(5) + 0x180); f32 marioY = *(f32 *)((u8 *)marioGetPtr() + 0x180); *(f32 *)(item + 0x3c) = (270.0f - marioY) + camY; }
                        *(f32 *)(item + 0x3c) += (irand(1000) > 500) ? 180.0f : 0.0f;
                    }
                    *(f32 *)(item + 0x48) = 200.0f + frand(200.0f);
                    break;
                case 6:
                    *(f32 *)(item + 0x44) = 50.0f + frand(100.0f);
                    if (*(u32 *)item & 0x20) {
                        { f32 camY = *(f32 *)(camGetPtr(5) + 0x180); f32 marioY = *(f32 *)((u8 *)marioGetPtr() + 0x180); *(f32 *)(item + 0x3c) = (270.0f - marioY) + camY; }
                        if (marioGetGravity() == 2 || marioGetGravity() == 1) {
                            *(f32 *)(item + 0x3c) *= -1.0f;
                        }
                    }
                    if (*(u32 *)item & 0x40) {
                        { f32 camY = *(f32 *)(camGetPtr(5) + 0x180); f32 marioY = *(f32 *)((u8 *)marioGetPtr() + 0x180); *(f32 *)(item + 0x3c) = (270.0f - marioY) + camY; }
                    }
                    *(f32 *)(item + 0x48) = 300.0f + frand(200.0f);
                    break;
                case 11:
                    *(f32 *)(item + 0x44) = 0.0f;
                    *(f32 *)(item + 0x48) = 0.0f;
                    break;
            }
            break;
        case 1: {
            f32 gravDown[3];
            f32 dt, t0, t1, vx, vz, g, vy;
            marioGetGravUnitDown(gravDown);
            dt = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x58)) / 1000000.0f;
            t0 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50)) / 1000000.0f;
            t1 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50) + *(s64 *)(item + 0x58)) / 1000000.0f;
            vx = dt * (*(f32 *)(item + 0x44) * (f32)sin(0.017453292f * *(f32 *)(item + 0x3c)));
            vz = dt * (*(f32 *)(item + 0x44) * -(f32)cos(0.017453292f * *(f32 *)(item + 0x3c)));
            g = (*(u32 *)item & 0x00400000U) ? -49.0f : -490.0f;
            vy = *(f32 *)(item + 0x48) * dt + g * (t1 * t1 - t0 * t0);
            switch (*(u16 *)(item + 0x34)) {
                case 2:
                    if (vy < 0.0f) {
                        func_800a08a8(0, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 1.0f);
                        itemDelete((const char *)(item + 4));
                        return 1;
                    }
                    break;
                default:
                    if (*(s16 *)(item + 0x12) == 13 || *(s16 *)(item + 0x12) == 14) {
                        if (t0 > 1.0f) {
                            *(u32 *)item |= 8;
                            return 0;
                        }
                    }
                    break;
            }
            func_8007bee4(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), (f32 *)(item + 0x3c), vx, vz, *(f32 *)(item + 0x3c));
            if (func_8007c8ec(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), vy)) {
                f32 g2 = (*(u32 *)item & 0x00400000U) ? -49.0f : -490.0f;
                f32 tPeak = -*(f32 *)(item + 0x48) / (2.0f * g2);
                *(s64 *)(item + 0x50) = ITEM_USEC_TO_TICKS(1000000.0f * tPeak);
            } else if (func_8007c3b8(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), vy)) {
                *(f32 *)(item + 0x48) = -*(f32 *)(item + 0x48) * *(f32 *)(item + 0x4c);
                if (__fabsf(*(f32 *)(item + 0x48)) < 0.1f) {
                    *(f32 *)(item + 0x48) = 0.0f;
                }
                if (hitGetAttr() & 0x200) {
                    *(u32 *)item |= 0x00400000U;
                    *(f32 *)(item + 0x48) = 0.0f;
                }
                if (*(u16 *)(item + 0x34) == 5 || *(u16 *)(item + 0x34) == 6) {
                    *(f32 *)(item + 0x44) *= *(f32 *)(item + 0x4c);
                }
                *(s64 *)(item + 0x50) = 0;
                func_80079468(item);
                *(u32 *)item &= ~0x00020000U;
                if (*(s16 *)(item + 0x12) == 13 || *(s16 *)(item + 0x12) == 14) {
                    *(u32 *)item |= 8;
                    return 0;
                }
            }
            break;
        }
    }
    return 0;
}


typedef f32 ItemMtx34[3][4];
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSMTXMultVec(f32 mtx[3][4], const ItemVec3 *src, ItemVec3 *dst);
extern void PSVECNormalize(const ItemVec3 *src, ItemVec3 *dst);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern f32 reviseAngle(f32 ang);
extern void func_800710b4(void *rays, s32 count, void *filter, f32 radius);
extern void *mapGetWork(void);
extern void *func_8024f9f8(s32 arg);
extern u8 *itemEntry(const char *name, s32 type, f32 x, f32 y, f32 z, s32 mode, s32 arg6, s32 arg7);

void func_800795b8(u8 *item);

void func_800795b8(u8 *item) {
    f32 dt = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x58)) / 1000000.0f;
    f32 t0 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50)) / 1000000.0f;
    f32 t1 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50) + *(s64 *)(item + 0x58)) / 1000000.0f;
    f32 g = (*(u32 *)item & 0x00400000U) ? -49.0f : -490.0f;
    f32 dy = *(f32 *)(item + 0x48) * dt + g * (t1 * t1 - t0 * t0);

    if (func_8007c8ec(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), dy)) {
        f32 tPeak = -*(f32 *)(item + 0x48) / (2.0f * g);
        *(s64 *)(item + 0x50) = ITEM_USEC_TO_TICKS(1000000.0f * tPeak);
    } else if (func_8007c3b8(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), dy)) {
        *(f32 *)(item + 0x48) = -*(f32 *)(item + 0x48) * *(f32 *)(item + 0x4c);
        if (*(f32 *)(item + 0x48) < 0.1f) {
            *(f32 *)(item + 0x48) = 0.0f;
        }
        if (hitGetAttr() & 0x200) {
            *(u32 *)item |= 0x00400000U;
            *(f32 *)(item + 0x48) = 0.0f;
        }
        func_80079468(item);
        *(u32 *)item &= ~0x00020000U;
        if (!*(f32 *)(item + 0x48)) {
            *(s64 *)(item + 0x50) = 0;
        }
    }
}

typedef struct ItemRay {
    u32 f0;
    u32 f4;
    u32 f8;
    ItemVec3 pos;
    ItemVec3 dir;
    ItemVec3 hitPos;
    ItemVec3 hitNorm;
    f32 dist;
    f32 outDist;
    void *hitPtr;
    u32 pad;
} ItemRay;

void *func_8007bee4(u8 *item, f32 *outX, f32 *outY, f32 *outZ, f32 *outAngle, f32 dx, f32 dz, f32 angle) {
    f32 h = 18.0f * *(f32 *)(item + 0x20);
    f32 w = 0.8f * h;
    f32 rotDeg;
    ItemMtx34 mtx;
    ItemVec3 vIn;
    ItemVec3 vRot;
    ItemVec3 vNorm;
    u32 mask;
    f32 dist;
    f32 ang;
    ItemRay rays[3];
    s32 i;
    s32 denom = 2;
    void *hitPtr;
    f32 minDist;
    ItemVec3 hitPos;
    s32 hitIdx;

    *outX = *(f32 *)(item + 0x14);
    *outY = *(f32 *)(item + 0x18);
    *outZ = *(f32 *)(item + 0x1c);
    *outAngle = angle;

    if (dx == 0.0f && dz == 0.0f) {
        return NULL;
    }

    if (*(u32 *)item & 0x10000000U) {
        rotDeg = 0.0f;
    } else if (*(u32 *)item & 0x80000000U) {
        rotDeg = 90.0f;
    } else if (*(u32 *)item & 0x20000000U) {
        rotDeg = 180.0f;
    } else if (*(u32 *)item & 0x40000000U) {
        rotDeg = 270.0f;
    } else {
        rotDeg = 0.0f;
    }

    PSMTXRotRad(mtx, 'z', 0.017453292f * rotDeg);
    vIn.x = 0.0f;
    vIn.y = 0.0f;
    vIn.z = 0.0f;
    vIn.x = dx;
    vIn.z = dz;
    PSMTXMultVec(mtx, &vIn, &vRot);
    PSVECNormalize(&vRot, &vNorm);

    if (camCheck3d(5)) {
        mask = 0x40000000U;
    } else {
        mask = 0x20000000U;
    }

    dist = distABf(0.0f, 0.0f, dx, dz) + 0.01f;
    ang = angleABf(0.0f, 0.0f, dx, dz);
    sin(0.017453292f * ang);
    cos(0.017453292f * ang);
    dist += w * 0.5f;

    for (i = 0; i < 3; i++) {
        ItemVec3 off;
        ItemVec3 offRot;
        ItemVec3 base;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        off.y = (f32)i * (h / (f32)denom) + 0.01f;
        offRot = off;
        PSMTXMultVec(mtx, &offRot, &offRot);
        base.x = *(f32 *)(item + 0x14);
        base.y = *(f32 *)(item + 0x18);
        base.z = *(f32 *)(item + 0x1c);
        PSVECAdd(&offRot, &base, &rays[i].pos);
        rays[i].f0 = 0;
        rays[i].f4 = mask;
        rays[i].dir = vNorm;
        rays[i].dist = dist;
    }

    func_800710b4(rays, 3, (void *)func_8007be24, w);

    hitPtr = NULL;
    minDist = 10000.0f;
    if (rays[0].hitPtr != NULL && rays[0].outDist < minDist) {
        minDist = rays[0].outDist;
        hitPtr = rays[0].hitPtr;
        hitPos = rays[0].hitPos;
        hitIdx = 0;
    }
    if (rays[1].hitPtr != NULL && rays[1].outDist < minDist) {
        minDist = rays[1].outDist;
        hitPtr = rays[1].hitPtr;
        hitPos = rays[1].hitPos;
        hitIdx = 1;
    }
    if (rays[2].hitPtr != NULL && rays[2].outDist < minDist) {
        hitPtr = rays[2].hitPtr;
        hitPos = rays[2].hitPos;
        hitIdx = 2;
    }

    if (hitPtr != NULL) {
        ItemVec3 corr;
        ItemVec3 corrRot;
        *outAngle = reviseAngle(angle + 180.0f);
        corr.x = (w * 0.5f) * (f32)sin(0.017453292f * *outAngle);
        corr.y = -((f32)hitIdx * (h / (f32)denom) + 0.01f);
        corr.z = (w * 0.5f) * -(f32)cos(0.017453292f * *outAngle);
        corrRot = corr;
        PSMTXMultVec(mtx, &corrRot, &corrRot);
        *outX = hitPos.x + corrRot.x;
        *outY = hitPos.y + corrRot.y;
        *outZ = hitPos.z + corrRot.z;
        return hitPtr;
    }

    *outX += vRot.x;
    *outY += vRot.y;
    *outZ += vRot.z;
    return NULL;
}

typedef struct MapBounds6 {
    f32 x1, y1, z1, x2, y2, z2;
} MapBounds6;

void func_8007d8fc(s32 idx, void *entryPtr) {
    u8 *entry = (u8 *)entryPtr;
    u8 *mp = (u8 *)marioGetPtr();
    u8 *cam = camGetPtr(*(s32 *)(mp + 0x120));
    s32 group = idx / 10;
    u8 *mw = (u8 *)mapGetWork();
    MapBounds6 b1;
    MapBounds6 b2;

    b1.x1 = *(f32 *)(mw + 0xc0);
    b1.y1 = *(f32 *)(mw + 0xc4);
    b1.z1 = *(f32 *)(mw + 0xc8);
    b1.x2 = *(f32 *)(mw + 0x114);
    b1.y2 = *(f32 *)(mw + 0x118);
    b1.z2 = *(f32 *)(mw + 0x11c);

    b2.x1 = *(f32 *)(mw + 0x120);
    b2.y1 = *(f32 *)(mw + 0x124);
    b2.z1 = *(f32 *)(mw + 0x128);
    b2.x2 = *(f32 *)(mw + 0x174);
    b2.y2 = *(f32 *)(mw + 0x178);
    b2.z2 = *(f32 *)(mw + 0x17c);

    if (b1.z2 < b2.z2) {
        f32 tmp = b1.z2;
        b1.z2 = b2.z2;
        b2.z2 = tmp;
    }
    if (b1.z1 > b2.z1) {
        f32 tmp = b1.z1;
        b1.z1 = b2.z1;
        b2.z1 = tmp;
    }

    *(f32 *)(entry + 4) = *(f32 *)(mp + 0x5c) + (-500.0f + frand(1000.0f));
    *(f32 *)(entry + 0xc) = b1.z2 + frand(b1.z1 - b1.z2);
    *(f32 *)(entry + 0x10) = 0.6f + frand(0.4f);
    entry[0] = 1;
    entry[1] = 0;

    if ((*(s64 *)(gp + 0xf8) - *(s64 *)(lbl_805adfe0 + 0x78)) / (*(u32 *)0x800000f8 >> 2) > 5) {
        if (irand(1000) < 50) {
            entry[1] = 1;
        }
    }

    if (entry[1] != 0) {
        *(f32 *)(entry + 0x10) *= 2.0f;
    }

    if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
        *(f32 *)(entry + 8) = *(f32 *)(cam + 0xf0) + (*(f32 *)(cam + 0x16c) + (200.0f * (f32)group + frand(200.0f * (f32)(group + 1) - 200.0f * (f32)group)));
    } else {
        *(f32 *)(entry + 8) = 200.0f + (*(f32 *)(cam + 0x16c) + (200.0f * (f32)group + frand(200.0f * (f32)(group + 1) - 200.0f * (f32)group)));
    }

    if (*(void **)(entry + 0x14) == NULL) {
        *(void **)(entry + 0x14) = func_8024f9f8(0);
    }
    if (*(void **)(entry + 0x18) == NULL) {
        s32 kind = 2;
        u8 *it;
        if (entry[1] == 0) {
            kind = 1;
        }
        it = itemEntry(NULL, kind, *(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), 0, 0, 0);
        *(u8 **)(entry + 0x18) = it;
        *(u32 *)it |= 0x4000;
    }
}


extern const char lbl_80328940[];
extern u8 lbl_805b0100, lbl_805b0101, lbl_805b0102, lbl_805b0103;
extern const char *msgSearch(const char *key);
extern int sprintf(char *buf, const char *fmt, ...);
extern void evtMsgFmtStr(char *buf, const char *str);
extern u16 FontGetMessageWidthLine(const char *str, u16 *lines);
extern s32 winMgrAction(s32 id);
extern void FontDrawStart(void);
extern void FontDrawColor(u8 *col);
extern void FontDrawMessage(s32 x, s32 y, const char *msg);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);

void func_8007a598(u8 *win);
void func_8007a598(u8 *win) {
    char buf[0x400];
    u8 col[4];
    u16 lines;
    u8 *item = *(u8 **)(win + 0x2c);
    s16 type = *(s16 *)(item + 0x10);
    const char *name = msgSearch(*(const char **)(itemDataTable + type * 0x2c + 0x10));
    u16 width;

    type = *(s16 *)(item + 0x10);
    if (type >= 0x11a && type < 0x21a) {
        sprintf(buf, msgSearch(lbl_80328940 + 0x1cb), name);
        evtMsgFmtStr(buf, name);
    } else if (type >= 0xea && type < 0x11a) {
        sprintf(buf, msgSearch(lbl_80328940 + 0x1d4), name);
        evtMsgFmtStr(buf, name);
    } else {
        sprintf(buf, msgSearch(lbl_80328940 + 0x1dc), name);
        evtMsgFmtStr(buf, name);
    }

    width = FontGetMessageWidthLine(buf, &lines);
    if ((s32)width + 0x14 > *(s32 *)(win + 0x20)) {
        *(s32 *)(win + 0x20) = (s32)width + 0x14;
        *(s32 *)(win + 0x18) = -((s32)width + 0x14) / 2;
    }
    *(s32 *)(win + 0x24) = *(s32 *)(*(u8 **)(win + 0x28) + 0x18) + (s32)lines * 0x18;
    if (winMgrAction(*(s32 *)(lbl_805adfe0 + 0x10)) == 0) {
        FontDrawStart();
        col[0] = lbl_805b0100;
        col[1] = lbl_805b0101;
        col[2] = lbl_805b0102;
        col[3] = lbl_805b0103;
        FontDrawColor(col);
        FontDrawMessage(-(s32)width / 2, *(s32 *)(win + 0x1c) - 8, buf);
    }
}

s32 itemTypeNameToId(const char *name);
s32 itemTypeNameToId(const char *name) {
    char buf[0x40];
    s32 i;
    for (i = 0x41; i < 0x78; i++) {
        strcpy(buf, lbl_80328940 + 0x2a5);
        strcat(buf, *(const char **)(itemDataTable + i * 0x2c));
        if (strcmp(name, buf) == 0) {
            return i;
        }
    }
    for (i = 0x78; i < 0xd8; i++) {
        strcpy(buf, lbl_80328940 + 0x2b2);
        strcat(buf, *(const char **)(itemDataTable + i * 0x2c));
        if (strcmp(name, buf) == 0) {
            return i;
        }
    }
    for (i = 0x11a; i < 0x21a; i++) {
        strcpy(buf, lbl_80328940 + 0x2c0);
        strcat(buf, *(const char **)(itemDataTable + i * 0x2c));
        if (strcmp(name, buf) == 0) {
            return i;
        }
    }
    return 0;
}


extern void spsndSFX_vol(s32 id, s8 vol);

void func_80079468(u8 *item);
void func_80079468(u8 *item) {
    f32 pos[3];
    s32 sfx;
    s32 vol;
    pos[0] = *(f32 *)(item + 0x14);
    pos[1] = *(f32 *)(item + 0x18);
    pos[2] = *(f32 *)(item + 0x1c);
    if (*(f32 *)(item + 0x48) == 0.0f) {
        return;
    }
    switch (*(s16 *)(item + 0x10)) {
        case 1:
        case 2:
            sfx = ((s32 (*)(const char *, const void *))spsndSFXOn_3D)(lbl_80328940 + 0x150, pos);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            sfx = ((s32 (*)(const char *, const void *))spsndSFXOn_3D)(lbl_80328940 + 0x164, pos);
            break;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 26:
        case 27:
        case 28:
        case 29:
        case 33:
        case 34:
        case 37:
        case 38:
        case 40:
        case 44:
        case 46:
        case 47:
        case 48:
        case 49:
            sfx = ((s32 (*)(const char *, const void *))spsndSFXOn_3D)(lbl_80328940 + 0x17a, pos);
            break;
        case 10:
            sfx = ((s32 (*)(const char *, const void *))spsndSFXOn_3D)(lbl_80328940 + 0x18d, pos);
            break;
        default:
            sfx = ((s32 (*)(const char *, const void *))spsndSFXOn_3D)(lbl_80328940 + 0x19f, pos);
            break;
    }
    vol = (s32)(127.0f / (f32)(*(u8 *)(item + 0x84) + 1));
    if (vol < 0) {
        vol = 0;
    }
    if (vol > 0x7f) {
        vol = 0x7f;
    }
    spsndSFX_vol(sfx, (s8)vol);
    *(u8 *)(item + 0x84) += 1;
}


extern s32 animGroupBaseAsync(const char *name, s32 type, void *cb);
extern s32 animPoseEntry(const char *name, s32 type);
extern void animPoseMain(s32 id);
extern s32 func_802498dc(void);
extern s32 spmarioGetSystemLevel(void);
extern void func_8024fb10(void *eff, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern void smartFree(void *sp);
extern void dispEntry(s32 camNo, s32 mode, f32 order, void (*cb)(s32, void *), void *param);

void func_8007de50(void);
void func_8007de50(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *cam = camGetPtr(*(s32 *)(mp + 0x120));
    u8 *p;
    s32 i;
    (void)cam;
    if (*(s32 *)(lbl_805adfe0 + 0x74) == -1) {
        if (!animGroupBaseAsync(lbl_80328940 + 0x2ce, 2, NULL)) {
            return;
        }
        *(s32 *)(lbl_805adfe0 + 0x74) = animPoseEntry(lbl_80328940 + 0x2ce, 2);
        animPoseSetAnim(*(s32 *)(lbl_805adfe0 + 0x74), lbl_80328940 + 0x14c, 1);
        animPoseMain(*(s32 *)(lbl_805adfe0 + 0x74));
    }
    if (*(void **)(lbl_805adfe0 + 0x6c) == NULL) {
        return;
    }
    p = *(u8 **)(*(void **)(lbl_805adfe0 + 0x6c));
    for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0x70); i++, p += 0x1c) {
        if (!func_802498dc() && spmarioGetSystemLevel() == 0 && *(u8 *)p != 0) {
            if (*(void **)(p + 0x18) != NULL && (*(u32 *)(*(u8 **)(p + 0x18)) & 0x00040000U)) {
                continue;
            }
            *(f32 *)(p + 8) -= *(f32 *)(p + 0x10) * *(f32 *)((u8 *)gp + 0x1c);
            if (*(void **)(p + 0x18) != NULL) {
                *(f32 *)(*(u8 **)(p + 0x18) + 0x14) = *(f32 *)(p + 4);
                *(f32 *)(*(u8 **)(p + 0x18) + 0x18) = *(f32 *)(p + 8);
                *(f32 *)(*(u8 **)(p + 0x18) + 0x1c) = *(f32 *)(p + 0xc);
            }
            if (*(void **)(p + 0x14) != NULL) {
                f32 scale = 1.0f;
                func_8024fb10(*(void **)(p + 0x14), *(f32 *)(p + 4), 35.0f * scale + *(f32 *)(p + 8), *(f32 *)(p + 0xc), 20.0f, 20.0f, 20.0f);
            }
            if (*(f32 *)(p + 8) < *(f32 *)(mp + 0x60) - 300.0f) {
                if (*(u8 *)(lbl_805adfe0 + 0x68) != 0) {
                    func_8007d8fc(i, p);
                } else {
                    *(u8 *)p = 0;
                    effSoftDelete(*(void **)(p + 0x14));
                    *(void **)(p + 0x14) = NULL;
                    itemDelete((const char *)(*(u8 **)(p + 0x18) + 4));
                    *(void **)(p + 0x18) = NULL;
                }
            }
        }
    }
    if (*(u8 *)(lbl_805adfe0 + 0x68) == 0) {
        u8 *arr = *(u8 **)(*(void **)(lbl_805adfe0 + 0x6c));
        s32 j;
        for (j = 0; j < *(s32 *)(lbl_805adfe0 + 0x70); j++, arr += 0x1c) {
            if (*(u8 *)arr != 0) {
                break;
            }
        }
        if (j >= *(s32 *)(lbl_805adfe0 + 0x70)) {
            smartFree(*(void **)(lbl_805adfe0 + 0x6c));
            *(void **)(lbl_805adfe0 + 0x6c) = NULL;
        }
    }
    dispEntry(5, 4, 0.0f, (void (*)(s32, void *))func_8007dd60, NULL);
}



void func_80079df4(u8 *item);

void func_80079df4(u8 *item) {
    ItemVec3 gravDown;
    marioGetGravUnitDown(&gravDown.x);

    switch (*(u16 *)(item + 0x36)) {
        case 0: {
            ItemVec3 pos;
            *(u16 *)(item + 0x36) = 1;
            *(s64 *)(item + 0x50) = 0;
            pos.x = *(f32 *)(item + 0x14);
            pos.y = *(f32 *)(item + 0x18);
            pos.z = *(f32 *)(item + 0x1c);
            spsndSFXOn_3D(lbl_80328940 + 0x1b3, (f32 *)&pos);
            *(f32 *)(item + 0x38) = *(f32 *)(item + 0x18);
            *(u32 *)item |= 0x2000U;
            *(f32 *)(item + 0x48) = 40.0f * -gravDown.y;
            break;
        }
        case 1: {
            f32 dt = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x58)) / 1000000.0f;
            (void)((f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50)) / 1000000.0f);
            (void)((f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50) + *(s64 *)(item + 0x58)) / 1000000.0f);
            { f32 dy = *(f32 *)(item + 0x48) * dt; *(f32 *)(item + 0x18) += dy; }
            if (__fabsf(*(f32 *)(item + 0x38) - *(f32 *)(item + 0x18)) >= 25.0f) {
                *(u16 *)(item + 0x36) = 2;
                *(s64 *)(item + 0x50) = 0;
                *(f32 *)(item + 0x48) = 0.0f;
                *(f32 *)(item + 0x3c) = 90.0f;
                *(f32 *)(item + 0x18) = *(f32 *)(item + 0x38) + 25.0f * -gravDown.y;
                if (*(u32 *)item & 0x00010000U) {
                    *(u32 *)item &= ~0x00010000U;
                    *(f32 *)(item + 0x3c) += 180.0f;
                }
                *(f32 *)(item + 0x44) = 80.0f;
                *(u32 *)item &= ~2U;
                if (*(u32 *)item & 0x10U) {
                    *(u16 *)(item + 0x34) = 0;
                    *(u16 *)(item + 0x36) = 0;
                }
                if (*(s16 *)(item + 0x10) == 10) {
                    *(u32 *)item |= 0x1020U;
                    *(u16 *)(item + 0x34) = 4;
                    *(u16 *)(item + 0x36) = 0;
                    *(f32 *)(item + 0x4c) = 1.0f;
                }
                *(u32 *)item &= ~0x00002000U;
            }
            break;
        }
        case 2: {
            f32 dt, t0, t1, vx, vz, g, vy;
            void *hit;
            if (camCheck3d(5)) {
                *(u32 *)item = (*(u32 *)item & ~0x20U) | 0x40U;
            } else {
                *(u32 *)item = (*(u32 *)item | 0x20U) & ~0x40U;
            }
            dt = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x58)) / 1000000.0f;
            t0 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50)) / 1000000.0f;
            t1 = (f32)ITEM_TICKS_TO_USEC(*(s64 *)(item + 0x50) + *(s64 *)(item + 0x58)) / 1000000.0f;
            vx = dt * (*(f32 *)(item + 0x44) * (f32)sin(0.017453292f * *(f32 *)(item + 0x3c)));
            vz = dt * (*(f32 *)(item + 0x44) * -(f32)cos(0.017453292f * *(f32 *)(item + 0x3c)));
            g = (*(u32 *)item & 0x00400000U) ? -49.0f : -490.0f;
            vy = *(f32 *)(item + 0x48) * dt + g * (t1 * t1 - t0 * t0);
            if (func_8007bee4(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), (f32 *)(item + 0x3c), vx, vz, *(f32 *)(item + 0x3c))) {
                break;
            }
            if (func_8007c8ec(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), vy)) {
                f32 g2 = (*(u32 *)item & 0x00400000U) ? -49.0f : -490.0f;
                f32 tPeak = -*(f32 *)(item + 0x48) / (2.0f * g2);
                *(s64 *)(item + 0x50) = ITEM_USEC_TO_TICKS(1000000.0f * tPeak);
            } else if ((hit = func_8007c3b8(item, (f32 *)(item + 0x14), (f32 *)(item + 0x18), (f32 *)(item + 0x1c), vy)) != NULL) {
                *(f32 *)(item + 0x48) = 0.0f;
                *(s64 *)(item + 0x50) = 0;
                if (((u32 (*)(void *))hitGetAttr)(hit) & 0x200U) {
                    *(u32 *)item |= 0x00400000U;
                }
            }
            break;
        }
    }
}

void *func_8007c3b8(u8 *item, f32 *outX, f32 *outY, f32 *outZ, f32 vy) {
    ItemVec3 downVec = {0.0f, -1.0f, 0.0f};
    f32 w = 18.0f * *(f32 *)(item + 0x20);
    f32 h = w;
    f32 rotDeg;
    ItemMtx34 mtx;
    ItemVec3 moveVec;
    u32 mask;
    f32 rayDist;
    ItemRay rays[3];
    s32 i;
    s32 denom = 2;
    void *hitPtr;
    f32 minDist;
    ItemVec3 hitPos;

    if (*(s16 *)(item + 0x10) == 10) {
        w = 0.8f * (18.0f * *(f32 *)(item + 0x20));
    }

    if (*(u32 *)item & 0x10000000U) {
        rotDeg = 0.0f;
    } else if (*(u32 *)item & 0x80000000U) {
        rotDeg = 90.0f;
    } else if (*(u32 *)item & 0x20000000U) {
        rotDeg = 180.0f;
    } else if (*(u32 *)item & 0x40000000U) {
        rotDeg = 270.0f;
    } else {
        rotDeg = 0.0f;
    }

    PSMTXRotRad(mtx, 'z', 0.017453292f * rotDeg);
    PSMTXMultVec(mtx, &downVec, &downVec);

    *outX = *(f32 *)(item + 0x14);
    *outY = *(f32 *)(item + 0x18);
    *outZ = *(f32 *)(item + 0x1c);

    {
        ItemVec3 v;
        v.x = vy * -downVec.x;
        v.y = vy * -downVec.y;
        v.z = vy * -downVec.z;
        moveVec = v;
    }

    if (PSVECDotProduct(&moveVec, &downVec) < 0.0f) {
        return NULL;
    }

    if (camCheck3d(5)) {
        mask = 0x40000000U;
    } else {
        mask = 0x20000000U;
    }
    if (*(u32 *)item & 0x00400000U) {
        mask |= 0x200U;
    }

    rayDist = h * 0.5f + __fabsf(vy);
    for (i = 0; i < 3; i++) {
        ItemVec3 offRot;
        rays[i].f0 = 0;
        rays[i].f4 = mask;
        if (*(u32 *)item & 0x20U) {
            ItemVec3 off;
            ItemVec3 base;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.0f;
            off.x = -w * 0.5f + (f32)i * (w / (f32)denom);
            off.y = h * 0.5f;
            offRot = off;
            PSMTXMultVec(mtx, &offRot, &offRot);
            base.x = *(f32 *)(item + 0x14);
            base.y = *(f32 *)(item + 0x18);
            base.z = *(f32 *)(item + 0x1c);
            PSVECAdd(&offRot, &base, &rays[i].pos);
        } else {
            ItemVec3 off;
            ItemVec3 base;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.0f;
            off.z = -w * 0.5f + (f32)i * (w / (f32)denom);
            off.y = h * 0.5f;
            offRot = off;
            PSMTXMultVec(mtx, &offRot, &offRot);
            base.x = *(f32 *)(item + 0x14);
            base.y = *(f32 *)(item + 0x18);
            base.z = *(f32 *)(item + 0x1c);
            PSVECAdd(&offRot, &base, &rays[i].pos);
        }
        rays[i].dir = downVec;
        rays[i].dist = rayDist;
    }

    func_800710b4(rays, 3, (void *)func_8007be24, 18.0f * *(f32 *)(item + 0x20));

    hitPtr = NULL;
    minDist = 10000.0f;
    for (i = 0; i < 3; i++) {
        if (rays[i].hitPtr != NULL && rays[i].dist < minDist) {
            ItemVec3 offRot;
            minDist = rays[i].dist;
            hitPtr = rays[i].hitPtr;
            hitPos = rays[i].hitPos;
            if (*(u32 *)item & 0x20U) {
                ItemVec3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                off.x = -w * 0.5f + (f32)i * (w / (f32)denom);
                offRot = off;
            } else {
                ItemVec3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                off.z = -w * 0.5f + (f32)i * (w / (f32)denom);
                offRot = off;
            }
            PSMTXMultVec(mtx, &offRot, &offRot);
            PSVECSubtract(&hitPos, &offRot, &hitPos);
        }
    }

    if (hitPtr != NULL) {
        *outX = hitPos.x;
        *outY = hitPos.y;
        *outZ = hitPos.z;
        return hitPtr;
    }

    *outX += moveVec.x;
    *outY += moveVec.y;
    *outZ += moveVec.z;
    return NULL;
}

void *func_8007c8ec(u8 *item, f32 *outX, f32 *outY, f32 *outZ, f32 vy) {
    ItemVec3 downVec = {0.0f, -1.0f, 0.0f};
    f32 w = 18.0f * *(f32 *)(item + 0x20);
    f32 h = w;
    f32 rotDeg;
    ItemMtx34 mtx;
    ItemVec3 moveVec;
    u32 mask;
    f32 rayDist;
    ItemRay rays[3];
    s32 i;
    s32 denom = 2;
    void *hitPtr;
    f32 minDist;
    ItemVec3 hitPos;

    if (*(s16 *)(item + 0x10) == 10) {
        w = 0.8f * (18.0f * *(f32 *)(item + 0x20));
    }

    if (*(u32 *)item & 0x10000000U) {
        rotDeg = 0.0f;
    } else if (*(u32 *)item & 0x80000000U) {
        rotDeg = 90.0f;
    } else if (*(u32 *)item & 0x20000000U) {
        rotDeg = 180.0f;
    } else if (*(u32 *)item & 0x40000000U) {
        rotDeg = 270.0f;
    } else {
        rotDeg = 0.0f;
    }

    PSMTXRotRad(mtx, 'z', 0.017453292f * rotDeg);
    PSMTXMultVec(mtx, &downVec, &downVec);

    *outX = *(f32 *)(item + 0x14);
    *outY = *(f32 *)(item + 0x18);
    *outZ = *(f32 *)(item + 0x1c);

    {
        ItemVec3 v;
        v.x = vy * -downVec.x;
        v.y = vy * -downVec.y;
        v.z = vy * -downVec.z;
        moveVec = v;
    }

    if (PSVECDotProduct(&moveVec, &downVec) > 0.0f) {
        return NULL;
    }

    if (camCheck3d(5)) {
        mask = 0x40000000U;
    } else {
        mask = 0x20000000U;
    }
    if (*(u32 *)item & 0x00400000U) {
        mask |= 0x200U;
    }

    rayDist = h * 0.5f + __fabsf(vy);
    for (i = 0; i < 3; i++) {
        ItemVec3 offRot;
        rays[i].f0 = 0;
        rays[i].f4 = mask;
        if (*(u32 *)item & 0x20U) {
            ItemVec3 off;
            ItemVec3 base;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.0f;
            off.x = -w * 0.5f + (f32)i * (w / (f32)denom);
            off.y = h * 0.5f;
            offRot = off;
            PSMTXMultVec(mtx, &offRot, &offRot);
            base.x = *(f32 *)(item + 0x14);
            base.y = *(f32 *)(item + 0x18);
            base.z = *(f32 *)(item + 0x1c);
            PSVECAdd(&offRot, &base, &rays[i].pos);
        } else {
            ItemVec3 off;
            ItemVec3 base;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.0f;
            off.z = -w * 0.5f + (f32)i * (w / (f32)denom);
            off.y = h * 0.5f;
            offRot = off;
            PSMTXMultVec(mtx, &offRot, &offRot);
            base.x = *(f32 *)(item + 0x14);
            base.y = *(f32 *)(item + 0x18);
            base.z = *(f32 *)(item + 0x1c);
            PSVECAdd(&offRot, &base, &rays[i].pos);
        }
        rays[i].dir.x = -downVec.x;
        rays[i].dir.y = -downVec.y;
        rays[i].dir.z = -downVec.z;
        rays[i].dist = rayDist;
    }

    func_800710b4(rays, 3, (void *)func_8007be24, 18.0f * *(f32 *)(item + 0x20));

    hitPtr = NULL;
    minDist = 10000.0f;
    for (i = 0; i < 3; i++) {
        if (rays[i].hitPtr != NULL && rays[i].dist < minDist) {
            ItemVec3 offRot;
            minDist = rays[i].dist;
            hitPtr = rays[i].hitPtr;
            hitPos = rays[i].hitPos;
            if (*(u32 *)item & 0x20U) {
                ItemVec3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                off.x = -w * 0.5f + (f32)i * (w / (f32)denom);
                off.y = h;
                offRot = off;
            } else {
                ItemVec3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 0.0f;
                off.z = -w * 0.5f + (f32)i * (w / (f32)denom);
                off.y = h;
                offRot = off;
            }
            PSMTXMultVec(mtx, &offRot, &offRot);
            PSVECSubtract(&hitPos, &offRot, &hitPos);
        }
    }

    if (hitPtr != NULL) {
        *outX = hitPos.x;
        *outY = hitPos.y;
        *outZ = hitPos.z;
        return hitPtr;
    }

    *outX += moveVec.x;
    *outY += moveVec.y;
    *outZ += moveVec.z;
    return NULL;
}

extern u8 lbl_804090d8[];
extern s32 lbl_805ae86c;
extern void spmarioSystemLevel(s32);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern void marioKeyOn(void);
extern void marioCtrlOn(void);
extern void func_801502bc(void);
extern void pouchAddXp(s32 xp);
extern void func_80176918(void);
extern void marioChgMot(s32);
extern void marioChgPose(const char *);
extern void func_8012662c(void);
extern f32 func_801318f8(void);
extern void *func_800939e0(s32, f32, f32, f32, f32);
extern s32 func_800e11d0(void);
extern s32 msgWindow_Entry(const char *, s32, s32);
extern s32 winMgrEntry(void *);
extern void winMgrOpen(s32);
extern void winMgrSetParam(s32, void *);
extern void winMgrSetPriority(s32, s32);
extern void winMgrSetSize(s32, s32, s32, s32, s32);
extern void winMgrCloseAutoDelete(s32);
extern void pausewinMsgBoxInit(void);
extern void pausewinMsgBoxMain(void);
extern void pausewinMsgBoxDisp(void);
extern void pausewinMsgBoxDelete(void);
extern s32 pausewinEntry(s32, s32, s32, void *, void *, void *, void *, void *, f32, f32, f32, f32);
extern u8 *pausewinGetEntry(s32);
extern void pausewinSetMessage(u8 *, s32, s32);
extern void pausewinAppear(s32);
extern void pausewinDelete(s32);
extern void spsndBGMOn(s32, const char *);
extern void spsndBGMOff_f_d_alt(s32, s32);
extern void func_8023cfe8(s32, s32, s32);
extern void func_8023b680(s32, s32);
extern void func_8023d0dc(s32, s32);
extern void func_8023b77c(s32);
extern s32 pouchAddItem(s32);
extern void pouchRemoveItem(s32);
extern s32 windowCheckID(s32);
extern u32 wpadGetButtonsPressed(s32);
extern void evtEntry(void *, s32, s32);
extern s32 evtGetValue(void *, s32);
extern void evtSetValue(void *, s32, s32);
extern void func_801528d4(void);
extern void func_801299f8(void);
extern void func_80126688(void);
extern s32 func_8003bc78(s32, s32, s32);
extern s32 func_8003c8a8(s32);
extern s32 func_8003c9d0(s32);
extern void func_8003c90c(s32);

s32 func_8007a758(u8 *item);
s32 func_8007a758(u8 *item) {
    u8 *mario = (u8 *)marioGetPtr();
    ItemVec3 gravDown;
    marioGetGravUnitDown(&gravDown.x);

    switch (*(u16 *)(item + 0x36)) {
        case 0: {
            f32 yOff;
            u8 *cam;
            ItemVec3 camDir;
            s32 effType;
            s16 itemId;

            spmarioSystemLevel(2);
            marioKeyOff();
            marioCtrlOff();
            func_801502bc();
            if (*(u32 *)(mario + 0) & 0x00100000U) {
                func_80176918();
                marioChgMot(0);
            }
            if (!(*(u32 *)(mario + 0) & 0x00130000U) &&
                *(u16 *)(mario + 0x2c) != 0xd &&
                *(u16 *)(mario + 0x2c) != 4) {
                strcpy((char *)(lbl_805adfe0 + 0x20), *(const char **)(mario + 0x1c));
                marioChgPose(lbl_80328940 + 0x1e5);
            } else {
                func_8012662c();
            }

            yOff = func_801318f8() + 10.0f;
            if (*(u32 *)(mario + 4) & 0x00800000U) {
                yOff += 30.0f;
            }
            *(f32 *)(item + 0x14) = *(f32 *)(mario + 0x5c) - yOff * gravDown.x;
            *(f32 *)(item + 0x18) = *(f32 *)(mario + 0x60) - yOff * gravDown.y;
            *(f32 *)(item + 0x1c) = *(f32 *)(mario + 0x64) - yOff * gravDown.z;
            *(f32 *)(item + 0x20) = 1.0f;
            *(u32 *)(item + 0) &= ~0x00000300U;
            *(u32 *)(item + 0) &= ~0xF0000000U;

            switch (marioGetGravity()) {
                case 0:
                    *(u32 *)(item + 0) |= 0x10000000U;
                    break;
                case 1:
                    *(u32 *)(item + 0) |= 0x20000000U;
                    break;
                case 2:
                    *(u32 *)(item + 0) |= 0x40000000U;
                    break;
                case 3:
                    *(u32 *)(item + 0) |= 0x80000000U;
                    break;
            }

            cam = camGetPtr(5);
            { typedef struct { u32 a, b, c; } U3; *(U3 *)&camDir = *(U3 *)(cam + 0x74); }
            itemId = *(s16 *)(item + 0x10);
            if (itemId < 0x41) {
                effType = 2;
            } else if (itemId < 0xd8) {
                effType = 4;
            } else if (itemId < 0xdc) {
                effType = 0;
            } else if (itemId < 0xe8) {
                effType = 1;
            } else {
                effType = 3;
            }

            *(void **)(lbl_805adfe0 + 8) = func_800939e0(
                effType,
                (*(f32 *)(item + 0x14) - 9.0f * gravDown.x) - 10.0f * camDir.x,
                (*(f32 *)(item + 0x18) - 9.0f * gravDown.y) - 10.0f * camDir.y,
                (*(f32 *)(item + 0x1c) - 9.0f * gravDown.z) - 10.0f * camDir.z,
                angleABf(0.0f, 0.0f, gravDown.x, gravDown.y)
            );

            if (func_800e11d0()) {
                if (*(void **)(item + 0x24) != 0) {
                    iconFlagOn((const char *)(item + 4), 0x100);
                }
                if (*(s32 *)(item + 0x28) != -1) {
                    *(u32 *)(item + 0) |= 4;
                }
            }
            *(u32 *)(item + 0) &= ~0x00001000U;
            if (*(u8 **)(item + 0x24) != 0) {
                *(f32 *)(*(u8 **)(item + 0x24) + 0x18) = 0.0f;
            }

            if (*(s16 *)(item + 0x10) == 0x18) {
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x1e9), 0, 0);
            } else {
                *(s32 *)(lbl_805adfe0 + 0x10) = winMgrEntry(lbl_804090d8);
                winMgrOpen(*(s32 *)(lbl_805adfe0 + 0x10));
                winMgrSetParam(*(s32 *)(lbl_805adfe0 + 0x10), item);
                winMgrSetPriority(*(s32 *)(lbl_805adfe0 + 0x10), 0);

                if ((*(s16 *)(item + 0x10) >= 0x11a && *(s16 *)(item + 0x10) < 0x21a) ||
                    (*(s16 *)(item + 0x10) >= 0xea && *(s16 *)(item + 0x10) < 0x11a)) {
                    *(s32 *)(lbl_805adfe0 + 0x60) = -1;
                } else {
                    *(s32 *)(lbl_805adfe0 + 0x60) = pausewinEntry(
                        1, 0, 0,
                        (void *)pausewinMsgBoxInit,
                        (void *)pausewinMsgBoxMain,
                        (void *)pausewinMsgBoxDisp,
                        0,
                        (void *)pausewinMsgBoxDelete,
                        -262.0f, 124.0f, 524.0f, 80.0f
                    );
                    *(u16 *)pausewinGetEntry(*(s32 *)(lbl_805adfe0 + 0x60)) |= 0x80;
                    pausewinSetMessage(pausewinGetEntry(*(s32 *)(lbl_805adfe0 + 0x60)), *(s16 *)(item + 0x10), 0);
                    pausewinAppear(*(s32 *)(lbl_805adfe0 + 0x60));
                }

                if ((*(s16 *)(item + 0x10) >= 0x11a && *(s16 *)(item + 0x10) < 0x21a) ||
                    (*(s16 *)(item + 0x10) >= 0xea && *(s16 *)(item + 0x10) < 0x11a)) {
                    if (*(s32 *)(mario + 0x12c) < 300) {
                        winMgrSetSize(*(s32 *)(lbl_805adfe0 + 0x10),
                            *(s32 *)(lbl_804090d8 + 0xc),
                            *(s32 *)(lbl_804090d8 + 0x10) - 0xf5,
                            *(s32 *)(lbl_804090d8 + 0x14),
                            *(s32 *)(lbl_804090d8 + 0x18));
                    } else {
                        winMgrSetSize(*(s32 *)(lbl_805adfe0 + 0x10),
                            *(s32 *)(lbl_804090d8 + 0xc),
                            *(s32 *)(lbl_804090d8 + 0x10) - 0x32,
                            *(s32 *)(lbl_804090d8 + 0x14),
                            *(s32 *)(lbl_804090d8 + 0x18));
                    }
                } else if (*(s32 *)(mario + 0x12c) < 300) {
                    winMgrSetSize(*(s32 *)(lbl_805adfe0 + 0x10),
                        *(s32 *)(lbl_804090d8 + 0xc),
                        *(s32 *)(lbl_804090d8 + 0x10) - 0xf5,
                        *(s32 *)(lbl_804090d8 + 0x14),
                        *(s32 *)(lbl_804090d8 + 0x18));
                    *(f32 *)(pausewinGetEntry(*(s32 *)(lbl_805adfe0 + 0x60)) + 8) -= 245.0f;
                }
            }

            if (*(s16 *)(item + 0x10) >= 0xdc && *(s16 *)(item + 0x10) < 0xe8) {
                spsndBGMOn(0x12, lbl_80328940 + 0x1f5);
                lbl_805ae86c = *(s32 *)(gp + 4) * 3;
            } else if (*(s16 *)(item + 0x10) >= 0x10 && *(s16 *)(item + 0x10) < 0x41) {
                spsndBGMOn(0x12, lbl_80328940 + 0x209);
                lbl_805ae86c = *(s32 *)(gp + 4) * 2;
            } else if (*(s16 *)(item + 0x10) >= 0x11a && *(s16 *)(item + 0x10) < 0x21a) {
                spsndBGMOn(0x12, lbl_80328940 + 0x21d);
                lbl_805ae86c = (*(s32 *)(gp + 4) * 2) + (*(s32 *)(gp + 4) / 2);
            } else {
                spsndBGMOn(0x12, lbl_80328940 + 0x22e);
                lbl_805ae86c = *(s32 *)(gp + 4);
            }

            func_8023cfe8(0, 0, 250);
            func_8023cfe8(1, 0, 250);
            func_8023b680(0, 250);

            if (pouchAddItem(*(s16 *)(item + 0x10))) {
                *(u16 *)(item + 0x36) = 1;
            } else {
                *(u16 *)(item + 0x36) = 3;
            }
            break;
        }
        case 1: {
            if (*(s16 *)(item + 0x10) != 0x18 && winMgrAction(*(s32 *)(lbl_805adfe0 + 0x10))) {
                break;
            }
            lbl_805ae86c--;
            if (lbl_805ae86c == 0) {
                spsndBGMOff_f_d_alt(2, 500);
                func_8023d0dc(0, 1000);
                func_8023d0dc(1, 1000);
                func_8023b77c(1000);
                lbl_805ae86c = -1;
            }
            if (*(s16 *)(item + 0x10) == 0x18) {
                if (windowCheckID(*(s32 *)(lbl_805adfe0 + 0x64))) {
                    break;
                }
            } else {
                if (!(wpadGetButtonsPressed(0) & 0xb00)) {
                    break;
                }
            }
            if (lbl_805ae86c >= 0) {
                spsndBGMOff_f_d_alt(2, 500);
                func_8023d0dc(0, 1000);
                func_8023d0dc(1, 1000);
                func_8023b77c(1000);
            }
            if (*(s16 *)(item + 0x10) != 0x18) {
                winMgrCloseAutoDelete(*(s32 *)(lbl_805adfe0 + 0x10));
                if (*(s32 *)(lbl_805adfe0 + 0x60) != -1) {
                    pausewinDelete(*(s32 *)(lbl_805adfe0 + 0x60));
                }
            }
            {
                s32 sw = *(s32 *)(item + 0x2c);
                if (sw != 0) {
                    if (sw >= -130000000 && sw <= -120000000) {
                        swSet(sw + 130000000);
                    } else if (sw >= -110000000 && sw <= -100000000) {
                        _swSet(sw + 110000000);
                    }
                }
            }
            if (!camCheck3d(5)) {
                s32 i;
                u8 *other = *(u8 **)(lbl_805adfe0 + 4);
                for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0); i++, other += 0x88) {
                    if ((*(u32 *)other & 1) && item != other &&
                        *(s16 *)(item + 0x10) == *(s16 *)(other + 0x10) &&
                        *(f32 *)(item + 0x14) == *(f32 *)(other + 0x14) &&
                        *(f32 *)(item + 0x18) == *(f32 *)(other + 0x18)) {
                        itemDelete((const char *)(other + 4));
                    }
                }
            }
            if (*(void **)(item + 0x30) != 0) {
                evtEntry(*(void **)(item + 0x30), 0, 0);
            }
            if (*(s16 *)(item + 0x10) >= 0x11a && *(s16 *)(item + 0x10) < 0x21a &&
                !evtGetValue(0, -129999601)) {
                evtSetValue(0, -129999601, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x23f), 0, 0);
                *(u16 *)(item + 0x36) = 2;
                break;
            }
            itemDelete((const char *)(item + 4));
            effSoftDelete(*(void **)(lbl_805adfe0 + 8));
            func_801528d4();
            if (!(*(u32 *)(mario + 0) & 0x00030000U) &&
                *(u16 *)(mario + 0x2c) != 0xd &&
                *(u16 *)(mario + 0x2c) != 4) {
                func_801299f8();
            } else {
                func_80126688();
            }
            spmarioSystemLevel(0);
            marioCtrlOn();
            marioKeyOn();
            return 1;
        }
        case 2: {
            if (windowCheckID(*(s32 *)(lbl_805adfe0 + 0x64))) {
                break;
            }
            itemDelete((const char *)(item + 4));
            effSoftDelete(*(void **)(lbl_805adfe0 + 8));
            func_801528d4();
            if (!(*(u32 *)(mario + 0) & 0x00030000U) &&
                *(u16 *)(mario + 0x2c) != 0xd &&
                *(u16 *)(mario + 0x2c) != 4) {
                func_801299f8();
            } else {
                func_80126688();
            }
            spmarioSystemLevel(0);
            marioCtrlOn();
            marioKeyOn();
            return 1;
        }
        case 3: {
            if (winMgrAction(*(s32 *)(lbl_805adfe0 + 0x10))) {
                break;
            }
            lbl_805ae86c--;
            if (lbl_805ae86c == 0) {
                spsndBGMOff_f_d_alt(2, 500);
                func_8023d0dc(0, 1000);
                func_8023d0dc(1, 1000);
                func_8023b77c(1000);
                lbl_805ae86c = -1;
            }
            if (!(wpadGetButtonsPressed(0) & 0xb00)) {
                break;
            }
            if (lbl_805ae86c >= 0) {
                spsndBGMOff_f_d_alt(2, 500);
                func_8023d0dc(0, 1000);
                func_8023d0dc(1, 1000);
                func_8023b77c(1000);
            }
            winMgrCloseAutoDelete(*(s32 *)(lbl_805adfe0 + 0x10));
            if (*(s32 *)(lbl_805adfe0 + 0x60) != -1) {
                pausewinDelete(*(s32 *)(lbl_805adfe0 + 0x60));
            }
            *(s32 *)(lbl_805adfe0 + 0xc) = func_8003bc78(1, *(s16 *)(item + 0x10), 0x201);
            *(u16 *)(item + 0x36) = 4;
            break;
        }
        case 4: {
            s32 sel = func_8003c8a8(*(s32 *)(lbl_805adfe0 + 0xc));
            s32 ok = func_8003c9d0(*(s32 *)(lbl_805adfe0 + 0xc));
            if (sel == 0) {
                break;
            }
            func_8003c90c(*(s32 *)(lbl_805adfe0 + 0xc));
            if (sel == -1 || ok == 0) {
                if (*(u32 *)(mario + 4) & 0x00400000U) {
                    *(u16 *)(item + 0x34) = 0xc;
                    *(u16 *)(item + 0x36) = 0;
                } else {
                    *(u16 *)(item + 0x34) = 5;
                    *(u16 *)(item + 0x36) = 0;
                    func_8007ce34(item);
                }
                *(u64 *)(item + 0x68) = *(u64 *)(gp + 0xf8);
                *(u64 *)(item + 0x60) = *(u64 *)(gp + 0xf8);
                *(u32 *)(item + 0x5c) = 0;
                *(u32 *)(item + 0x58) = 0;
                *(u32 *)(item + 0x54) = 0;
                *(u32 *)(item + 0x50) = 0;
                *(f32 *)(item + 0x4c) = 0.8f;
                *(u8 *)(item + 0x84) = 0;
                *(u32 *)(item + 0) &= ~0x00400000U;
                if (!(*(u32 *)(item + 0) & 0x60)) {
                    if (camCheck3d(5)) {
                        *(u32 *)(item + 0) |= 0x40;
                    } else {
                        *(u32 *)(item + 0) |= 0x20;
                    }
                }
                if (*(u32 *)(item + 0) & 0x80) {
                    *(f32 *)(item + 0x20) = 0.4f;
                }
                if (*(void **)(item + 0x24) != 0) {
                    iconFlagOff((const char *)(item + 4), 0x100);
                }
                if (*(s32 *)(item + 0x28) != -1) {
                    *(u32 *)(item + 0) &= ~4U;
                }
                *(u32 *)(item + 0) |= 0x600U;
                *(u32 *)(item + 0) |= 0x20000U;
                *(u64 *)(item + 0x70) = 6000;
                *(u32 *)(item + 0) &= ~2U;
                effSoftDelete(*(void **)(lbl_805adfe0 + 8));
                func_801528d4();
                if (!(*(u32 *)(mario + 0) & 0x00030000U) &&
                    *(u16 *)(mario + 0x2c) != 0xd &&
                    *(u16 *)(mario + 0x2c) != 4) {
                    func_801299f8();
                } else {
                    func_80126688();
                }
                spmarioSystemLevel(0);
                marioCtrlOn();
                marioKeyOn();
                return 1;
            } else {
                u8 *dropped;
                s32 sw = *(s32 *)(item + 0x2c);
                if (sw != 0) {
                    if (sw >= -130000000 && sw <= -120000000) {
                        swSet(sw + 130000000);
                    } else if (sw >= -110000000 && sw <= -100000000) {
                        _swSet(sw + 110000000);
                    }
                }
                if (!camCheck3d(5)) {
                    s32 i;
                    u8 *other = *(u8 **)(lbl_805adfe0 + 4);
                    for (i = 0; i < *(s32 *)(lbl_805adfe0 + 0); i++, other += 0x88) {
                        if ((*(u32 *)other & 1) && item != other &&
                            *(s16 *)(item + 0x10) == *(s16 *)(other + 0x10) &&
                            *(f32 *)(item + 0x14) == *(f32 *)(other + 0x14) &&
                            *(f32 *)(item + 0x18) == *(f32 *)(other + 0x18)) {
                            itemDelete((const char *)(other + 4));
                        }
                    }
                }
                if (*(void **)(item + 0x30) != 0) {
                    evtEntry(*(void **)(item + 0x30), 0, 0);
                }
                func_8007ce34(item);
                if (*(u32 *)(mario + 4) & 0x00400000U) {
                    if (camCheck3d(5)) {
                        dropped = itemEntry(0, sel, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 0x10, 0, 0);
                    } else {
                        dropped = itemEntry(0, sel, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 0xf, 0, 0);
                    }
                } else {
                    if (camCheck3d(5)) {
                        dropped = itemEntry(0, sel, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 0xb, 0, 0);
                    } else {
                        dropped = itemEntry(0, sel, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 0xa, 0, 0);
                    }
                }
                *(u32 *)dropped |= *(u32 *)item & 0x80;
                *(u32 *)dropped |= *(u32 *)item & 0xF0000000U;
                *(f32 *)(dropped + 0x20) = *(f32 *)(item + 0x20);
                if (*(u32 *)dropped & 0x80) {
                    *(f32 *)(dropped + 0x20) = 0.4f;
                }
                pouchRemoveItem(sel);
                pouchAddItem(*(s16 *)(item + 0x10));
                itemDelete((const char *)(item + 4));
                effSoftDelete(*(void **)(lbl_805adfe0 + 8));
                func_801528d4();
                if (!(*(u32 *)(mario + 0) & 0x00030000U) &&
                    *(u16 *)(mario + 0x2c) != 0xd &&
                    *(u16 *)(mario + 0x2c) != 4) {
                    func_801299f8();
                } else {
                    func_80126688();
                }
                spmarioSystemLevel(0);
                marioCtrlOn();
                marioKeyOn();
                return 1;
            }
        }
    }
    return 0;
}


extern void func_801502bc(void);
extern f32 func_801318f8(void);
extern void func_800d17c8(s32 a, s32 xp, s32 mult, f32 x, f32 y, f32 z);
extern void swSet(s32 id);
extern void _swSet(s32 id);
extern void swGameCoinSet(s32 id);
extern void swCoinSet(s32 id);
extern void func_80254c5c(s32 a, f32 x, f32 y, f32 z);

s32 itemCollect(s32 idx, u8 *item);

s32 itemCollect(s32 idx, u8 *item) {
    u8 *mario = (u8 *)marioGetPtr();
    switch (*(u16 *)(item + 0x36)) {
        case 0: {
        s16 id = *(s16 *)(item + 0x10);
        if (id == 6) {
            if (evtGetValue(NULL, -130000000 + 392) == 0) {
                evtSetValue(NULL, -130000000 + 392, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x24d), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        } else if (id == 9) {
            if (evtGetValue(NULL, -130000000 + 398) == 0) {
                evtSetValue(NULL, -130000000 + 398, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x25d), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        } else if (id == 10) {
            if (evtGetValue(NULL, -130000000 + 393) == 0) {
                evtSetValue(NULL, -130000000 + 393, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x26b), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        } else if (id == 3) {
            if (evtGetValue(NULL, -130000000 + 394) == 0) {
                evtSetValue(NULL, -130000000 + 394, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x279), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        } else if (id == 4) {
            if (evtGetValue(NULL, -130000000 + 395) == 0) {
                evtSetValue(NULL, -130000000 + 395, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x288), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        } else if (id == 5) {
            if (evtGetValue(NULL, -130000000 + 396) == 0) {
                evtSetValue(NULL, -130000000 + 396, 1);
                *(s32 *)(lbl_805adfe0 + 0x64) = msgWindow_Entry(msgSearch(lbl_80328940 + 0x296), 0, 0);
                *(u16 *)(item + 0x36) = 10;
            }
        }
        if (*(u16 *)(item + 0x36) != 0) {
            spmarioSystemLevel(2);
            marioKeyOff();
            marioCtrlOff();
            func_801502bc();
        }
        } break;
    }
    if (*(u16 *)(item + 0x36) == 10) {
        if (windowCheckID(*(s32 *)(lbl_805adfe0 + 0x64)) != 0) {
            return 1;
        }
        spmarioSystemLevel(0);
        marioCtrlOn();
        marioKeyOn();
    }
    if (*(s16 *)(itemDataTable + *(s16 *)(item + 0x10) * 0x2c + 0x1e) != 0 &&
        !(*(u32 *)item & 0x00008000U)) {
        f32 pos[3];
        s32 mult = 1;
        pos[0] = *(f32 *)(item + 0x14);
        pos[1] = *(f32 *)(item + 0x18);
        pos[2] = *(f32 *)(item + 0x1c);
        pos[1] += func_801318f8() + 5.0f;
        if (*(u32 *)(mario + 0x10) & 0x00000c00U) {
            mult = 3;
        }
        if (*(s16 *)(itemDataTable + *(s16 *)(item + 0x10) * 0x2c + 0x1e) > 0) {
            pouchAddXp(mult * *(s16 *)(itemDataTable + *(s16 *)(item + 0x10) * 0x2c + 0x1e));
        }
        func_800d17c8(1, *(s16 *)(itemDataTable + *(s16 *)(item + 0x10) * 0x2c + 0x1e), mult, pos[0], pos[1], pos[2]);
    }
    {
        f32 pos2[3];
        pos2[0] = *(f32 *)(item + 0x14);
        pos2[1] = *(f32 *)(item + 0x18);
        pos2[2] = *(f32 *)(item + 0x1c);
        itemHandlePickupEffect(pos2, *(s16 *)(item + 0x10));
    }
    if (*(s32 *)(item + 0x2c) != 0) {
        s32 v = *(s32 *)(item + 0x2c);
        if (v >= -130000000 && v <= -120000000) {
            swSet(v + 130000000);
        } else if (v >= -110000000 && v <= -100000000) {
            _swSet(v + 110000000);
        }
    }
    if (*(s16 *)(item + 0x12) == 0 && *(s16 *)(item + 0x10) == 1) {
        swGameCoinSet(*(s32 *)(item + 0x80));
    } else {
        swCoinSet(*(s32 *)(item + 0x80));
    }
    if (camCheck3d(5) == 0) {
        s32 i;
        u8 *other = *(u8 **)(lbl_805adfe0 + 4) + (idx + 1) * 0x88;
        for (i = idx + 1; i < *(s32 *)lbl_805adfe0; i++, other += 0x88) {
            if ((*(u32 *)other & 1U) &&
                *(s16 *)(item + 0x10) == *(s16 *)(other + 0x10) &&
                *(f32 *)(item + 0x14) == *(f32 *)(other + 0x14) &&
                *(f32 *)(item + 0x18) == *(f32 *)(other + 0x18)) {
                if (*(s32 *)(other + 0x2c) != 0) {
                    s32 v = *(s32 *)(other + 0x2c);
                    if (v >= -130000000 && v <= -120000000) {
                        swSet(v + 130000000);
                    } else if (v >= -110000000 && v <= -100000000) {
                        _swSet(v + 110000000);
                    }
                }
                if (*(s16 *)(other + 0x12) == 0 && *(s16 *)(other + 0x10) == 1) {
                    swGameCoinSet(*(s32 *)(other + 0x80));
                } else {
                    swCoinSet(*(s32 *)(other + 0x80));
                }
                itemDelete((const char *)(other + 4));
            }
        }
    }
    if (*(void **)(item + 0x30) != NULL) {
        evtEntry(*(void **)(item + 0x30), 0, 0);
    }
    if (*(s16 *)(item + 0x10) != 1 && *(s16 *)(item + 0x10) != 2) {
        f32 off = (18.0f * *(f32 *)(item + 0x20)) / 2.0f;
        if (*(u32 *)item & 0x10000000U) {
            func_80254c5c(0, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18) + off, *(f32 *)(item + 0x1c));
        } else if (*(u32 *)item & 0x20000000U) {
            func_80254c5c(0, *(f32 *)(item + 0x14), *(f32 *)(item + 0x18) - off, *(f32 *)(item + 0x1c));
        } else if (*(u32 *)item & 0x40000000U) {
            func_80254c5c(0, *(f32 *)(item + 0x14) + off, *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c));
        } else if (*(u32 *)item & 0x80000000U) {
            func_80254c5c(0, *(f32 *)(item + 0x14) - off, *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c));
        }
    }
    func_8007e0e4(item);
    itemDelete((const char *)(item + 4));
    return 1;
}


extern u16 lbl_805ae868;
extern s32 swGet(s32);
extern s32 _swGet(s32);
extern s32 swGetGameCoinId(void);
extern s32 swGameCoinGet(s32);
extern s32 swGetCoinId(void);
extern s32 swCoinGet(s32);
extern void __assert2(const char *, s32, const char *, const char *, ...);
extern u32 strlen(const char *);
extern void iconEntry(const char *, u16);
extern void iconSetPos(const char *, f32, f32, f32);
extern void * iconNameToPtr(const char *);

u8 *itemEntry(const char *name, s32 type, f32 x, f32 y, f32 z, s32 mode, s32 evt, s32 sw) {
    char buf[16];
    u8 *wp;
    u8 *entry;
    s32 i;
    s32 coinId;

    if (sw != 0) {
        if (sw >= -130000000 && sw <= -120000000) {
            if (swGet(sw + 130000000) != 0) {
                return NULL;
            }
        } else if (sw >= -110000000 && sw <= -100000000) {
            if (_swGet(sw + 110000000) != 0) {
                return NULL;
            }
        } else {
            __assert2(lbl_80328940 + 0xb6, 0x37b, lbl_80328940 + 0xc0, lbl_80328940 + 0xc2);
        }
    } else if (mode == 0 && type == 1) {
        coinId = swGetGameCoinId();
        if (swGameCoinGet(coinId) != 0) {
            return NULL;
        }
    } else {
        coinId = swGetCoinId();
        if (swCoinGet(coinId) != 0) {
            return NULL;
        }
    }

    if (name == NULL) {
        lbl_805ae868++;
        sprintf(buf, lbl_80328940 + 0xda, lbl_805ae868);
        name = buf;
    }

    {
        s32 num;
        u8 *e;
        s32 j;
        wp = (u8 *)lbl_805adfe0;
        e = *(u8 **)(wp + 4);
        num = *(s32 *)wp;
        for (j = 0; j < num; j++, e += 0x88) {
            if ((*(u32 *)e & 1U) && strcmp((const char *)(e + 4), name) == 0) {
                break;
            }
        }
        if (j < *(s32 *)wp) {
            __assert2(lbl_80328940 + 0xb6, 0x39d, lbl_80328940 + 0xe1, lbl_80328940 + 0xee, name);
        }
    }

    {
        u8 *wp2 = (u8 *)lbl_805adfe0;
        u8 *base = *(u8 **)(wp2 + 4);
        entry = base;
        for (i = 0; i < *(s32 *)wp2; i++, entry += 0x88) {
            if (!(*(u32 *)entry & 1U)) {
                break;
            }
        }
        if (i >= *(s32 *)lbl_805adfe0) {
            entry = base;
            for (i = 0; i < *(s32 *)wp2; i++, entry += 0x88) {
                if ((*(u32 *)entry & 1U) && (*(u32 *)entry & 0x400U)) {
                    itemDelete((const char *)(entry + 4));
                    break;
                }
            }
            if (i >= *(s32 *)lbl_805adfe0) {
                __assert2(lbl_80328940 + 0xb6, 0x3b1, lbl_80328940 + 0x107, lbl_80328940 + 0x113);
            }
        }
    }

    *(s16 *)(entry + 0x10) = (s16)type;
    *(s16 *)(entry + 0x12) = (s16)mode;
    *(f32 *)(entry + 0x14) = x;
    *(f32 *)(entry + 0x18) = y;
    *(f32 *)(entry + 0x1c) = z;
    *(f32 *)(entry + 0x20) = 1.0f;
    *(s32 *)(entry + 0x2c) = sw;
    *(s32 *)(entry + 0x30) = evt;
    *(u32 *)entry |= 1U;
    if (name != NULL) {
        if (strlen(name) >= 12) {
            __assert2(lbl_80328940 + 0xb6, 0x3c0, lbl_80328940 + 0x122, lbl_80328940 + 0x13f);
        }
        strcpy((char *)(entry + 4), name);
    }

    *(void **)(entry + 0x24) = NULL;
    *(s32 *)(entry + 0x28) = -1;
    *(s32 *)(entry + 0x80) = coinId;
    {
        typedef struct {
            u8 pad[4];
            u16 iconId;
            u8 pad2[2];
            const char *modelName;
            u8 pad3[0x20];
        } ItemDataLocal;
        ItemDataLocal *data = &((ItemDataLocal *)itemDataTable)[type];
        if (data->iconId != 0x1b6) {
            iconEntry(name, data->iconId);
            iconSetPos(name, x, y, z);
            *(void **)(entry + 0x24) = iconNameToPtr(name);
        } else if (data->modelName != NULL) {
            *(s32 *)(entry + 0x28) = animPoseEntry(data->modelName, 0);
            animPoseSetAnim(*(s32 *)(entry + 0x28), lbl_80328940 + 0x14c, 1);
        }
    }

    if (type == 2) {
        *(f32 *)(entry + 0x20) = 3.0f;
    }

    *(s64 *)(entry + 0x68) = *(s64 *)((u8 *)gp + 0xf8);
    *(s64 *)(entry + 0x60) = *(s64 *)((u8 *)gp + 0xf8);
    *(s32 *)(entry + 0x5c) = 0;
    *(s32 *)(entry + 0x58) = 0;
    *(s32 *)(entry + 0x54) = 0;
    *(s32 *)(entry + 0x50) = 0;
    *(s32 *)(entry + 0x78) = 0;
    *(f32 *)(entry + 0x4c) = 1.0f;
    *(u8 *)(entry + 0x84) = 0;

    if (*(u16 *)((u8 *)mapGetWork() + 4) & 6U) {
        iconFlagOn((const char *)(entry + 4), 0x40);
    }

    switch (mode) {
        case 0:
            *(s16 *)(entry + 0x34) = 0;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 1:
            *(u32 *)entry |= 0x20U;
            *(s16 *)(entry + 0x34) = 1;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 2:
            *(u32 *)entry |= 0x00200040U;
            *(s16 *)(entry + 0x34) = 0;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 3:
            *(u32 *)entry |= 0x00200040U;
            *(s16 *)(entry + 0x34) = 1;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 4:
            *(u32 *)entry |= 2U;
            *(s16 *)(entry + 0x34) = 2;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 5:
            *(u32 *)entry |= 0x1022U;
            *(s16 *)(entry + 0x34) = 3;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 6:
            *(u32 *)entry |= 0x1042U;
            *(s16 *)(entry + 0x34) = 3;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 7:
            *(u32 *)entry |= 0x1032U;
            *(s16 *)(entry + 0x34) = 3;
            *(s16 *)(entry + 0x36) = 0;
            break;
        case 8:
            *(u32 *)entry |= 0x1020U;
            *(s16 *)(entry + 0x34) = 4;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 1.0f;
            break;
        case 9:
            *(u32 *)entry |= 0x1040U;
            *(s16 *)(entry + 0x34) = 4;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 1.0f;
            break;
        case 10:
            *(s16 *)(entry + 0x34) = 5;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x20620U;
            *(s32 *)(entry + 0x74) = 6000;
            *(s32 *)(entry + 0x70) = 0;
            break;
        case 11:
            *(s16 *)(entry + 0x34) = 5;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x20640U;
            *(s32 *)(entry + 0x74) = 6000;
            *(s32 *)(entry + 0x70) = 0;
            break;
        case 12:
            *(s16 *)(entry + 0x34) = 6;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            if (camCheck3d(5)) {
                *(u32 *)entry |= 0x20640U;
                *(s32 *)(entry + 0x74) = 6000;
                *(s32 *)(entry + 0x70) = 0;
            } else {
                *(u32 *)entry |= 0x20620U;
                *(s32 *)(entry + 0x74) = 6000;
                *(s32 *)(entry + 0x70) = 0;
            }
            switch (marioGetGravity()) {
                case 0: *(u32 *)entry |= 0x10000000U; break;
                case 1: *(u32 *)entry |= 0x20000000U; break;
                case 2: *(u32 *)entry |= 0x40000000U; break;
                case 3: *(u32 *)entry |= 0x80000000U; break;
            }
            break;
        case 13:
            *(s16 *)(entry + 0x34) = 5;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x422U;
            break;
        case 14:
            *(s16 *)(entry + 0x34) = 5;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x442U;
            break;
        case 15:
            *(s16 *)(entry + 0x34) = 12;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x620U;
            *(s32 *)(entry + 0x74) = 6000;
            *(s32 *)(entry + 0x70) = 0;
            break;
        case 16:
            *(s16 *)(entry + 0x34) = 12;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x640U;
            *(s32 *)(entry + 0x74) = 6000;
            *(s32 *)(entry + 0x70) = 0;
            break;
        case 17:
            *(s16 *)(entry + 0x34) = 12;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x422U;
            break;
        case 18:
            *(s16 *)(entry + 0x34) = 12;
            *(s16 *)(entry + 0x36) = 0;
            *(f32 *)(entry + 0x4c) = 0.8f;
            *(u32 *)entry |= 0x442U;
            break;
    }

    if (type == 0x30 || type == 0x2c) {
        *(u32 *)entry &= ~0x200U;
    }

    return entry;
}

extern f32 func_801317a0(void);
extern void *evtDoorGetActiveDoorDesc(void);
extern s32 seqGetSeq(void);
extern s32 func_8012b39c(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern void shadowEntry(f32 x, f32 y, f32 z, f32 size);
extern void iconSetScale(const char *name, f32 scale);
extern void iconSetAlpha(const char *name, u8 alpha);
extern f32 dispCalcZ(const ItemVec3 *pos);

static inline s32 itemRangeOverlap(f32 aMin, f32 aMax, f32 bMin, f32 bMax) {
    if (aMin < bMin && aMax > bMin) {
        return 1;
    }
    if (aMin < bMax && aMax > bMax) {
        return 1;
    }
    if (bMin < aMin && bMax > aMin) {
        return 1;
    }
    if (bMin < aMax && bMax > aMax) {
        return 1;
    }
    return 0;
}

static inline s32 itemIsRunning(u8 *item) {
    if (spmarioGetSystemLevel() != 0) {
        return 0;
    }
    return !(*(s32 *)item & 0x02000000);
}

static inline s32 itemAnyState8(void) {
    u8 *e = *(u8 **)(lbl_805adfe0 + 4);
    s32 k;
    for (k = 0; k < *(s32 *)lbl_805adfe0; k++, e += 0x88) {
        if ((*(u32 *)e & 1U) && (s32)*(u16 *)(e + 0x34) == 8) {
            break;
        }
    }
    return k < *(s32 *)lbl_805adfe0;
}

void itemMain(void);
void itemMain(void) {
    f32 rotMtx[3][4];
    ItemVec3 gravDown;
    u8 *mario = (u8 *)marioGetPtr();
    ItemVec3 marioMin = { 0.0f, 0.0f, 0.0f };
    ItemVec3 marioMax;
    u8 *item;
    s32 i;

    marioMin.x = -func_801317a0() / 2.0f;
    marioMin.z = -func_801317a0() / 2.0f;
    marioMax.x = func_801317a0() / 2.0f;
    marioMax.y = func_801318bc();
    marioMax.z = func_801317a0() / 2.0f;

    marioGetGravUnitDown(&gravDown.x);
    PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * angleABf(0.0f, 0.0f, gravDown.x, gravDown.y));
    PSMTXMultVec(rotMtx, &marioMin, &marioMin);
    PSMTXMultVec(rotMtx, &marioMax, &marioMax);
    PSVECAdd(&marioMin, (const ItemVec3 *)(mario + 0x5c), &marioMin);
    PSVECAdd(&marioMax, (const ItemVec3 *)(mario + 0x5c), &marioMax);

    if (marioMin.x > marioMax.x) {
        f32 t = marioMin.x;
        marioMin.x = marioMax.x;
        marioMax.x = t;
    }
    if (marioMin.y > marioMax.y) {
        f32 t = marioMin.y;
        marioMin.y = marioMax.y;
        marioMax.y = t;
    }
    if (marioMin.z > marioMax.z) {
        f32 t = marioMin.z;
        marioMin.z = marioMax.z;
        marioMax.z = t;
    }

    item = *(u8 **)(lbl_805adfe0 + 4);
    for (i = 0; i < *(s32 *)lbl_805adfe0; i++, item += 0x88) {
        ItemVec3 itemMin = { -9.0f, 0.0f, -9.0f };
        ItemVec3 itemMax = { 9.0f, 18.0f, 9.0f };
        ItemVec3 pos;
        ItemVec3 camDir;
        ItemVec3 sfxPos;
        s32 canCollect = 0;

        pos.x = *(f32 *)(item + 0x14);
        pos.y = *(f32 *)(item + 0x18);
        pos.z = *(f32 *)(item + 0x1c);

        if (!(*(u32 *)item & 1U)) {
            continue;
        }
        if (*(u32 *)item & 0x00800000U) {
            continue;
        }

        if (*(s16 *)(item + 0x10) == 10 && *(u16 *)(item + 0x34) == 4) {
            *(f32 *)(item + 0x20) += (2.0f - *(f32 *)(item + 0x20)) / 8.0f;
        }

        PSVECScale(&itemMin, &itemMin, *(f32 *)(item + 0x20));
        PSVECScale(&itemMax, &itemMax, *(f32 *)(item + 0x20));

        PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * func_8007d868(item));
        PSMTXMultVec(rotMtx, &itemMin, &itemMin);
        PSMTXMultVec(rotMtx, &itemMax, &itemMax);
        PSVECAdd(&itemMin, &pos, &itemMin);
        PSVECAdd(&itemMax, &pos, &itemMax);

        if (itemMin.x > itemMax.x) {
            f32 t = itemMin.x;
            itemMin.x = itemMax.x;
            itemMax.x = t;
        }
        if (itemMin.y > itemMax.y) {
            f32 t = itemMin.y;
            itemMin.y = itemMax.y;
            itemMax.y = t;
        }
        if (itemMin.z > itemMax.z) {
            f32 t = itemMin.z;
            itemMin.z = itemMax.z;
            itemMax.z = t;
        }

        if (camCheck3d(5)) {
            if (itemRangeOverlap(itemMin.x, itemMax.x, marioMin.x, marioMax.x) &&
                itemRangeOverlap(itemMin.y, itemMax.y, marioMin.y, marioMax.y) &&
                itemRangeOverlap(itemMin.z, itemMax.z, marioMin.z, marioMax.z)) {
                canCollect = 1;
            }
        } else {
            { typedef struct { u32 a, b, c; } U3; *(U3 *)&camDir = *(U3 *)(camGetPtr(5) + 0x74); }
            if (__fabs(camDir.x) < __fabs(camDir.z)) {
                if (itemRangeOverlap(itemMin.x, itemMax.x, marioMin.x, marioMax.x) &&
                    itemRangeOverlap(itemMin.y, itemMax.y, marioMin.y, marioMax.y)) {
                    canCollect = 1;
                }
            } else {
                if (itemRangeOverlap(itemMin.z, itemMax.z, marioMin.z, marioMax.z) &&
                    itemRangeOverlap(itemMin.y, itemMax.y, marioMin.y, marioMax.y)) {
                    canCollect = 1;
                }
            }
        }

        if (itemAnyState8()) {
            canCollect = 0;
        }
        if (camCheck3d(5)) {
            if (*(u32 *)item & 0x00100000U) {
                canCollect = 0;
            }
        } else {
            if (*(u32 *)item & 0x00200000U) {
                canCollect = 0;
            }
        }

        if (evtDoorGetActiveDoorDesc() == NULL && *(s32 *)(camGetPtr(5) + 0x158) == 1) {
            ItemVec3 panePos;
            panePos.x = *(f32 *)(item + 0x14);
            panePos.y = *(f32 *)(item + 0x18);
            panePos.z = *(f32 *)(item + 0x1c);
            if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos(&panePos)) {
                canCollect = 0;
            }
        }

        if (seqGetSeq() != 2) {
            canCollect = 0;
        }

        if ((*(u32 *)item & 0x80U) && !(*(u32 *)mario & 0x02000000U)) {
            canCollect = 0;
        }
        if (!(*(u32 *)item & 0x80U) && (*(u32 *)mario & 0x02000000U)) {
            canCollect = 0;
        }
        if (*(u32 *)item & 0x00020002U) {
            canCollect = 0;
        }
        if (*(u32 *)item & 0x04000000U) {
            canCollect = 0;
        }
        if (*(u32 *)item & 0x00040000U) {
            canCollect = 0;
        }

        if (func_8012b39c() == 0) {
            canCollect = 0;
        }
        if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
            canCollect = 0;
        }
        if (*(u32 *)item & 8U) {
            *(u32 *)item &= ~8U;
            canCollect = 1;
        }
        if (spmarioGetSystemLevel() != 0) {
            canCollect = 0;
        }

        if (canCollect) {
            sfxPos.x = *(f32 *)(item + 0x14);
            sfxPos.y = *(f32 *)(item + 0x18);
            sfxPos.z = *(f32 *)(item + 0x1c);
            if (*(s16 *)(item + 0x10) >= 1 && *(s16 *)(item + 0x10) < 16) {
                *(s16 *)(item + 0x34) = 9;
                *(s16 *)(item + 0x36) = 0;
            } else {
                *(s16 *)(item + 0x34) = 8;
                *(s16 *)(item + 0x36) = 0;
                spsndSFXOn_3D("SFX_ITEM_GET_ITEM1", &sfxPos.x);
            }
        }

        if (!itemIsRunning(item)) {
            s64 now = *(s64 *)(gp + 0xf8);
            *(s64 *)(item + 0x68) = now;
            *(s64 *)(item + 0x58) = 0;
            *(s64 *)(item + 0x50) += *(s64 *)(item + 0x58);
            *(s64 *)(item + 0x60) = now;
        } else {
            s64 now = *(s64 *)(gp + 0xf8);
            s64 delta;
            *(s64 *)(item + 0x68) = now;
            delta = now - *(s64 *)(item + 0x60);
            *(s64 *)(item + 0x58) = delta;
            *(s64 *)(item + 0x50) += delta;
            *(s64 *)(item + 0x60) = now;
        }

        switch (*(u16 *)(item + 0x34)) {
            case 0:
            case 10:
                break;
            case 1:
                func_800795b8(item);
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 11:
                if (func_80079814(item)) {
                    continue;
                }
                break;
            case 3:
                func_80079df4(item);
                break;
            case 7:
                itemDelete((const char *)(item + 4));
                continue;
            case 8:
                if (func_8007a758(item)) {
                    continue;
                }
                break;
            case 9:
                if (itemCollect(i, item)) {
                    continue;
                }
                break;
            case 12:
                if (func_8007a2e0(item)) {
                    continue;
                }
                break;
        }

        if (*(u32 *)item & 0x200U) {
            if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
                *(u32 *)item &= ~0x100U;
            } else {
                s64 ms = *(s64 *)(item + 0x58) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                *(s64 *)(item + 0x70) -= ms;
                if (*(s64 *)(item + 0x70) <= 0) {
                    *(s16 *)(item + 0x34) = 7;
                    *(s16 *)(item + 0x36) = 0;
                } else if (*(s64 *)(item + 0x70) <= 2000) {
                    *(u32 *)item |= 0x100U;
                }
            }
        }

        if (!(*(u32 *)item & 0x01000800U)) {
            shadowEntry(*(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c), 12.5f);
        }

        if (*(void **)(item + 0x24) != NULL) {
            u8 *cam;
            iconSetPos((const char *)(item + 4), *(f32 *)(item + 0x14), *(f32 *)(item + 0x18), *(f32 *)(item + 0x1c));
            iconSetScale((const char *)(item + 4), *(f32 *)(item + 0x20));
            if ((*(u32 *)item & 0x1000U) && !(*(u32 *)item & 0x2000U)) {
                *(f32 *)(*(u8 **)(item + 0x24) + 0x18) += 4.5f;
                if (*(f32 *)(*(u8 **)(item + 0x24) + 0x18) > 360.0f) {
                    *(f32 *)(*(u8 **)(item + 0x24) + 0x18) -= 360.0f;
                }
            }
            if (*(u32 *)item & 0x800U) {
                iconFlagOn((const char *)(item + 4), 2);
            } else if (*(u32 *)item & 0x100U) {
                if ((*(u32 *)(gp + 0x14) >> 2) & 1U) {
                    iconFlagOn((const char *)(item + 4), 2);
                } else {
                    iconFlagOff((const char *)(item + 4), 2);
                }
            } else {
                iconFlagOff((const char *)(item + 4), 2);
            }
            if (*(u32 *)item & 0x08000000U) {
                iconFlagOn((const char *)(item + 4), 0x100000);
            } else {
                iconFlagOff((const char *)(item + 4), 0x100000);
            }
            if (evtDoorGetActiveDoorDesc() == NULL && *(s32 *)(camGetPtr(5) + 0x158) == 1) {
                ItemVec3 panePos2;
                panePos2.x = *(f32 *)(item + 0x14);
                panePos2.y = *(f32 *)(item + 0x18);
                panePos2.z = *(f32 *)(item + 0x1c);
                if (*(s32 *)(mario + 0x1550) != marioGetPaneForPos(&panePos2)) {
                    iconFlagOn((const char *)(item + 4), 2);
                }
            }
            *(f32 *)(*(u8 **)(item + 0x24) + 0x1c) = func_8007d868(item);
            cam = camGetPtr(5);
            if (*(u32 *)item & 0x00200000U) {
                iconSetAlpha((const char *)(item + 4), (u8)(255.0f * *(f32 *)(cam + 0xe8)));
            }
            if (*(u32 *)item & 0x00100000U) {
                iconSetAlpha((const char *)(item + 4), (u8)(255.0f * *(f32 *)(cam + 0xec)));
            }
        }

        if (*(s32 *)(item + 0x28) != -1) {
            s32 hide = 0;
            if (*(u32 *)item & 0x100U) {
                if (((*(u32 *)(gp + 0x14) + (u32)i) >> 3) & 1U) {
                    hide = 1;
                }
            }
            if (!hide) {
                animPoseMain(*(s32 *)(item + 0x28));
                if (*(u32 *)item & 4U) {
                    ItemVec3 dispPos1;
                    dispPos1.x = *(f32 *)(item + 0x14);
                    dispPos1.y = *(f32 *)(item + 0x18);
                    dispPos1.z = *(f32 *)(item + 0x1c);
                    dispEntry(7, 7, dispCalcZ(&dispPos1), (void (*)(s32, void *))func_80077724, item);
                } else {
                    ItemVec3 dispPos2;
                    dispPos2.x = *(f32 *)(item + 0x14);
                    dispPos2.y = *(f32 *)(item + 0x18);
                    dispPos2.z = *(f32 *)(item + 0x1c);
                    dispEntry(5, 7, dispCalcZ(&dispPos2), (void (*)(s32, void *))func_80077724, item);
                }
            }
        }

        if (*(f32 *)(item + 0x18) < -5000.0f) {
            itemDelete((const char *)(item + 4));
        }
    }

    func_8007de50();
}

#ifdef __cplusplus
}
#endif





