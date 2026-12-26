#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CamRoadVec {
    f32 x;
    f32 y;
    f32 z;
} CamRoadVec;

typedef struct CamRoadEntry {
    char name[0x30];
    s32 unk30;
    u8 unk34[0x84];
} CamRoadEntry;

typedef struct CamRoadHeader {
    u8 unk00[0xc8];
    s32 count;
    u8 unkCC[0x20];
    CamRoadEntry* entries;
} CamRoadHeader;

typedef struct CamRoadWork {
    CamRoadHeader* header;
    u8 unk04[0xc4];
    s32 unkC8;
    u8 unkCC[0xc];
    s32 unkD8;
    u8 unkDC[0xc0];
    f32 unk19C;
    f32 unk1A0;
    f32 unk1A4;
    f32 unk1A8;
    f32 unk1AC;
    f32 unk1B0;
    f32 unk1B4;
    f32 unk1B8;
    f32 unk1BC;
    f32 unk1C0;
    f32 unk1C4;
    u8 unk1C8[8];
    u32 version;
    u8 unk1D4[0x30];
    s32 unk204;
    s32 unk208;
    s32 unk20C;
} CamRoadWork;

extern CamRoadWork* lbl_805adf68;

extern void* memset(void* dst, s32 val, u32 size);
extern s32 strcmp(const char* a, const char* b);
extern s32 func_800533cc(s32 a, CamRoadVec* pos, CamRoadVec* outA, CamRoadVec* outB);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

void func_8004f654(void);
void func_800512e8(CamRoadVec* a, CamRoadVec* b, CamRoadVec* c, CamRoadVec* out1, CamRoadVec* out2, f32* s1, f32* s2);
CamRoadWork* func_80053198(void);
void func_800531a0(void);
void func_80053214(const char* name);
void func_800532a8(const char* name);
void func_8005333c(void);
void func_80053384(void);
f32 func_80053cc8(CamRoadVec* pos);

void func_8004f654(void) {
    memset(lbl_805adf68, 0, sizeof(CamRoadWork));
    lbl_805adf68->unkC8 = 0;
    lbl_805adf68->unkD8 = 0;
    lbl_805adf68->unkD8 = 0;
    lbl_805adf68->unk19C = 0.005f;
    lbl_805adf68->unk1A0 = 0.0f;
    lbl_805adf68->unk1A4 = 0.004f;
    lbl_805adf68->unk1A8 = 0.008f;
    lbl_805adf68->unk1AC = 1.0f;
    lbl_805adf68->unk1B0 = 1.0f;
    lbl_805adf68->unk1B4 = 2.0f;
    lbl_805adf68->unk1B8 = 1.0f;
    lbl_805adf68->unk1BC = 1.0f;
    lbl_805adf68->unk1C0 = 3.0f;
    lbl_805adf68->unk1C4 = 1.0f;
    lbl_805adf68->unk204 = -1;
    lbl_805adf68->unk208 = 0;
}

void func_800512e8(CamRoadVec* a, CamRoadVec* b, CamRoadVec* c, CamRoadVec* out1, CamRoadVec* out2, f32* s1, f32* s2) {
    f32 t1;
    f32 t2;

    f32 ax;
    f32 az = a->z;
    ax = a->x;
    if (__fabs(az) > __fabs(ax)) {
        t2 = (c->x - a->x * (c->z / a->z)) / (b->x - a->x * (b->z / a->z));
        t1 = (c->z - t2 * b->z) / a->z;
    } else {
        t2 = (c->z - a->z * (c->x / a->x)) / (b->z - a->z * (b->x / a->x));
        t1 = (c->x - t2 * b->x) / a->x;
    }

    out1->x = t1 * a->x;
    out1->z = t1 * a->z;
    out2->x = t2 * b->x;
    out2->z = t2 * b->z;

    if (t1 < 0.0f) {
        *s1 = -1.0f;
    } else {
        *s1 = 1.0f;
    }

    if (t2 < 0.0f) {
        *s2 = -1.0f;
    } else {
        *s2 = 1.0f;
    }
}

CamRoadWork* func_80053198(void) {
    return lbl_805adf68;
}

void func_800531a0(void) {
    s32 saved20C = lbl_805adf68->unk20C;
    s32 saved204 = lbl_805adf68->unk204;
    CamRoadHeader* savedHeader = lbl_805adf68->header;
    u32 savedVer = lbl_805adf68->version;

    func_8004f654();

    lbl_805adf68->unk20C = saved20C;
    lbl_805adf68->unk204 = saved204;
    lbl_805adf68->header = savedHeader;
    lbl_805adf68->version = savedVer;
}

void func_80053214(const char* name) {
    s32 count;
    CamRoadWork* wp = lbl_805adf68;
    CamRoadEntry* e = wp->header->entries;
    if (wp->version == 0x66) {
        count = wp->header->count;
        s32 i;
        for (i = 0; i < count; i++, e++) {
            if (strcmp(e->name, name) == 0) {
                e->unk30 = 0;
                break;
            }
        }
    }
}

void func_800532a8(const char* name) {
    s32 count;
    CamRoadWork* wp = lbl_805adf68;
    CamRoadEntry* e = wp->header->entries;
    if (wp->version == 0x66) {
        count = wp->header->count;
        s32 i;
        for (i = 0; i < count; i++, e++) {
            if (strcmp(e->name, name) == 0) {
                e->unk30 = 1;
                break;
            }
        }
    }
}

void func_8005333c(void) {
    CamRoadWork* wp = lbl_805adf68;
    CamRoadEntry* e = wp->header->entries;
    if (wp->version == 0x66) {
        s32 i;
        for (i = 0; i < lbl_805adf68->header->count; i++, e++) {
            e->unk30 = 0;
        }
    }
}

void func_80053384(void) {
    CamRoadWork* wp = lbl_805adf68;
    CamRoadEntry* e = wp->header->entries;
    if (wp->version == 0x66) {
        s32 i;
        for (i = 0; i < lbl_805adf68->header->count; i++, e++) {
            e->unk30 = 1;
        }
    }
}

f32 func_80053cc8(CamRoadVec* pos) {
    CamRoadVec b;
    CamRoadVec a;
    if (func_800533cc(0, pos, &a, &b) != 0) {
        return angleABf(a.x, a.z, b.x, b.z);
    }
    return 0.0f;
}


extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern void PSMTXRotAxisRad(void *m, const void *axis, f32 rad);
extern void PSMTXMultVec(const void *m, const void *src, void *dst);

void func_8004f88c(u8 *out);
void func_8004f88c(u8 *out) {
    u8 *wp = (u8 *)lbl_805adf68;
    u8 *src = *(u8 **)(*(u8 **)wp + 0xe8);
    *(f32 *)(out + 0) = *(f32 *)(src + 0);
    *(f32 *)(out + 4) = *(f32 *)(src + 4);
    *(f32 *)(out + 8) = *(f32 *)(src + 8);
    if (*(s32 *)((u8 *)lbl_805adf68 + 8) == 0) {
        *(f32 *)(out + 0xc) = 0.0f;
        *(f32 *)(out + 0x10) = 100.0f;
        *(f32 *)(out + 0x14) = 100.0f;
        *(f32 *)(out + 0x18) = 0.0f;
        *(f32 *)(out + 0x1c) = 0.0f;
        *(f32 *)(out + 0x20) = 0.0f;
    } else {
        u8 *w = (u8 *)lbl_805adf68;
        f32 bx = *(f32 *)(w + 0x30);
        f32 by = *(f32 *)(w + 0x34);
        f32 bz = *(f32 *)(w + 0x38);
        f32 ax = *(f32 *)(w + 0x3c);
        f32 az = *(f32 *)(w + 0x44);
        f32 dist = *(f32 *)(w + 0x48);
        f32 rad = 3.1415927f * *(f32 *)(w + 0x4c) / 180.0f;
        f32 pitch = *(f32 *)(w + 0x50);
        f32 dx = ax * dist * (f32)cos(rad);
        f32 dy = dist * (f32)sin(rad);
        f32 dz = az * dist * (f32)cos(rad);
        f32 mtx[3][4];
        CamRoadVec inV, outV, axis;
        *(f32 *)(out + 0xc) = bx + dx;
        *(f32 *)(out + 0x10) = by + dy;
        *(f32 *)(out + 0x14) = bz + dz;
        axis.x = -az;
        axis.y = 0.0f;
        axis.z = ax;
        PSMTXRotAxisRad(mtx, &axis, 0.017453292f * pitch);
        inV.x = -dx;
        inV.y = -dy;
        inV.z = -dz;
        PSMTXMultVec(mtx, &inV, &outV);
        *(f32 *)(out + 0x18) = *(f32 *)(out + 0xc) + outV.x;
        *(f32 *)(out + 0x1c) = *(f32 *)(out + 0x10) + outV.y;
        *(f32 *)(out + 0x20) = *(f32 *)(out + 0x14) + outV.z;
    }
}


extern double cos(double x);
extern double sin(double x);
extern double atan2(double y, double x);

void func_800524d0(s32 flag, u8 *a, u8 *b, s32 unused, u8 *out, f32 t);
void func_800524d0(s32 flag, u8 *a, u8 *b, s32 unused, u8 *out, f32 t) {
    f32 p0 = 0.0f;
    f32 rad0 = 3.1415927410125732f * p0;
    f32 scale = 2.0f / (1.0f + (f32)cos(rad0));
    f32 c0 = (f32)cos(rad0);
    f32 c1 = (f32)cos(rad0 + (3.141592025756836f * t) * (1.0f - p0));
    f32 w = 0.5000010132789612f * (2.0f - (1.0f + scale * (c1 + 0.5f * (1.0f - c0))));
    f32 angA, angB;
    (void)unused;

    if (w > 1.0f) {
        w = 1.0f;
    }
    if (flag != 0) {
        *(f32 *)(out + 0x28) = *(f32 *)(a + 0x28) + w * (*(f32 *)(b + 0x28) - *(f32 *)(a + 0x28));
        *(f32 *)(out + 0x2c) = *(f32 *)(a + 0x2c) + w * (*(f32 *)(b + 0x2c) - *(f32 *)(a + 0x2c));
        *(f32 *)(out + 0x30) = *(f32 *)(a + 0x30) + w * (*(f32 *)(b + 0x30) - *(f32 *)(a + 0x30));
    } else {
        *(f32 *)(out + 0x28) = *(f32 *)(b + 0x28);
        *(f32 *)(out + 0x2c) = *(f32 *)(b + 0x2c);
        *(f32 *)(out + 0x30) = *(f32 *)(b + 0x30);
    }

    angA = (f32)atan2(*(f32 *)(a + 0x34), *(f32 *)(a + 0x3c));
    angB = (f32)atan2(*(f32 *)(b + 0x34), *(f32 *)(b + 0x3c));
    while (angA - angB > 3.1415927410125732f) {
        angA -= 6.2831854820251465f;
    }
    while (angA - angB < -3.1415927410125732f) {
        angA += 6.2831854820251465f;
    }
    angA = angA + w * (angB - angA);
    *(f32 *)(out + 0x34) = (f32)sin(angA);
    *(f32 *)(out + 0x3c) = (f32)cos(angA);
    *(f32 *)(out + 0x38) = *(f32 *)(a + 0x38) + w * (*(f32 *)(b + 0x38) - *(f32 *)(a + 0x38));
    *(f32 *)(out + 0x40) = *(f32 *)(a + 0x40) + w * (*(f32 *)(b + 0x40) - *(f32 *)(a + 0x40));
    *(f32 *)(out + 0x44) = *(f32 *)(a + 0x44) + w * (*(f32 *)(b + 0x44) - *(f32 *)(a + 0x44));
    *(f32 *)(out + 0x48) = *(f32 *)(a + 0x48) + w * (*(f32 *)(b + 0x48) - *(f32 *)(a + 0x48));
    *(f32 *)(out + 0x5c) = *(f32 *)(a + 0x5c) + w * (*(f32 *)(b + 0x5c) - *(f32 *)(a + 0x5c));
}


typedef struct CrVec3 {
    f32 x, y, z;
} CrVec3;

typedef struct CrWork {
    u8 pad0[0x18];
    CrVec3 v18;
    u8 pad24[0x44];
    f32 f68;
    u8 pad6c[0xc];
    CrVec3 v78;
} CrWork;

extern s32 camCheck3d(s32 id);
extern s32 func_8004fa9c(CrVec3 *p, CrVec3 *v0, CrVec3 *v1, CrVec3 *v2, f32 *bestY);
extern s32 func_80050684(s32 a, u8 *entry, CrVec3 *pos, CrWork *wk);
void *func_80053d1c(f32 x, f32 y, f32 z);

void *func_80053d1c(f32 x, f32 y, f32 z) {
    u8 *root = *(u8 **)lbl_805adf68;
    u8 *entry;
    u8 *best;
    f32 bestY;
    CrVec3 pos, pos2;
    s32 i, j, k, m;

    if (root == NULL) {
        return NULL;
    }
    best = NULL;
    entry = *(u8 **)(root + 0xec);
    bestY = -100000000.0f;
    pos.x = pos2.x = x / 10.0f;
    pos.y = pos2.y = y / 10.0f;
    pos.z = pos2.z = z / 10.0f;

    for (i = 0; i < *(s32 *)(root + 0xc8); i++, entry += 0xb8) {
        u8 *grp = *(u8 **)(root + 0xf0) + *(s32 *)(entry + 0xa8) * 0x68;
        u32 mode = *(u32 *)((u8 *)lbl_805adf68 + 0x1d0);
        s32 grpCnt = *(s32 *)(entry + 0xac);
        if (mode == 0x66 && *(s32 *)(entry + 0x30) != 0) {
            continue;
        }
        if (mode == 0x66) {
            u8 *camObj = *(u8 **)((u8 *)lbl_805adf68 + 0x20c);
            s32 camId = (camObj == NULL) ? 5 : *(s32 *)(camObj + 4);
            if (camCheck3d(camId)) {
                if (*(s32 *)(entry + 0x28) != 0) {
                    continue;
                }
            } else {
                if (*(s32 *)(entry + 0x2c) != 0) {
                    continue;
                }
            }
        }
        if (grpCnt == 0) {
            if (*(f32 *)(entry + 0x8c) <= pos.y && *(f32 *)(entry + 0x8c) > bestY) {
                bestY = *(f32 *)(entry + 0x8c);
                best = entry;
            }
        } else {
            CrVec3 p = pos;
            for (j = 0; j < grpCnt; j++, grp += 0x68) {
                u8 *r2 = *(u8 **)lbl_805adf68;
                CrVec3 *verts = (CrVec3 *)(*(u8 **)(r2 + 0xfc) + *(s32 *)(grp + 0x58) * 0xc);
                u8 *polys = *(u8 **)(r2 + 0xf4) + *(s32 *)(grp + 0x60) * 8;
                s32 polyCnt = *(s32 *)(grp + 0x64);
                for (k = 0; k < polyCnt; k++, polys += 8) {
                    u8 *r3 = *(u8 **)lbl_805adf68;
                    s32 *idxBase = (s32 *)(*(u8 **)(r3 + 0x100) + *(s32 *)polys * 4);
                    s32 nVerts = *(s32 *)(polys + 4) - 1;
                    s32 *idxCur = idxBase + 1;
                    for (m = 1; m < nVerts; m++, idxCur++) {
                        CrVec3 v2 = verts[idxCur[1]];
                        CrVec3 v1 = verts[idxCur[0]];
                        CrVec3 v0 = verts[idxBase[0]];
                        CrVec3 pt = p;
                        if (func_8004fa9c(&pt, &v0, &v1, &v2, &bestY) != 0) {
                            best = entry;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (best != NULL) {
        CrWork wk;
        CrVec3 p2 = pos2;
        wk.f68 = -1000000.0f;
        wk.v78.x = 0.0f;
        wk.v78.y = 0.0f;
        wk.v78.z = 0.0f;
        if (func_80050684(0, best, &p2, &wk) == 0) {
            best = NULL;
        }
    }
    if (best != NULL) {
        return best;
    }
    return NULL;
}


extern const char lbl_80326f48[];
extern void func_8005401c(void);

void func_8004f724(u8 *data);
void func_8004f724(u8 *data) {
    func_8004f654();
    func_8005401c();
    *(u8 **)((u8 *)lbl_805adf68) = data;
    if (data != NULL) {
        u8 *p = *(u8 **)((u8 *)lbl_805adf68);
        if (*(u32 *)(p + 0xe8) < (u32)p) {
            *(u32 *)(p + 0xe8) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0xec) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0xf0) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0xf4) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0xf8) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0xfc) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0x100) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0x104) += (u32)p;
            p = *(u8 **)((u8 *)lbl_805adf68);
            *(u32 *)(p + 0x108) += (u32)p;
        }
        {
            const char *ver;
            u8 *wp = ((u8 *)lbl_805adf68);
            ver = (const char *)(*(u8 **)wp + 0x44);
            if (strcmp(ver, lbl_80326f48) == 0) {
                *(s32 *)(wp + 0x1d0) = 0x66;
            } else if (strcmp(ver, lbl_80326f48 + 5) == 0) {
                *(s32 *)(wp + 0x1d0) = 0x65;
            } else {
                *(s32 *)(wp + 0x1d0) = 0x64;
            }
        }
    }
}


static inline CrVec3 crVecSub(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline CrVec3 crVecAdd(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline CrVec3 crVecScale(CrVec3 a, f32 s) {
    CrVec3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline f32 crVecDot(CrVec3 a, CrVec3 b) {
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

static inline CrVec3 crVecCross(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = b.y * a.z - b.z * a.y;
    r.y = b.z * a.x - b.x * a.z;
    r.z = b.x * a.y - b.y * a.x;
    return r;
}

s32 func_8004fa9c(CrVec3 *rayOrig, CrVec3 *v0, CrVec3 *v1, CrVec3 *v2, f32 *outY) {
    CrVec3 dir = { 0.0f, -1.0f, 0.0f };
    CrVec3 a = *v0;
    CrVec3 b = *v1;
    CrVec3 c = *v2;
    CrVec3 e0 = crVecSub(c, a);
    CrVec3 e1 = crVecSub(a, b);
    CrVec3 e2 = crVecSub(b, c);
    CrVec3 n = crVecCross(e1, e0);
    CrVec3 hit;
    f32 d;

    if (n.x == 0.0f && n.y == 0.0f && n.z == 0.0f) {
        return 0;
    }

    {
        CrVec3 p = *rayOrig;
        d = crVecDot(crVecSub(p, a), n);
        if (d > 0.0f) {
            if (crVecDot(dir, n) >= 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e0), crVecSub(p, a)) > 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e1), crVecSub(p, b)) > 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e2), crVecSub(p, c)) > 0.0) {
                return 0;
            }
        } else {
            if (crVecDot(dir, n) <= 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e0), crVecSub(p, a)) < 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e1), crVecSub(p, b)) < 0.0) {
                return 0;
            }
            if (crVecDot(crVecCross(dir, e2), crVecSub(p, c)) < 0.0) {
                return 0;
            }
        }

        hit = crVecAdd(p, crVecScale(dir, -d / crVecDot(dir, n)));
    }
    if (hit.y < *outY) {
        return 0;
    }
    *outY = hit.y;
    return 1;
}


typedef struct CamRoadState52734 {
    s32 f00;
    s32 f04;
    s32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 *f24;
    f32 f28;
    f32 f2c;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3c;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    s64 f50;
    f32 f58;
    f32 f5c;
} CamRoadState52734;

typedef struct CamRoadWork52734 {
    u8 *header;
    u32 unk04;
    CamRoadState52734 entry0;
    CamRoadState52734 entry1;
    s32 unkC8;
    s32 unkCC;
    f32 unkD0;
    f32 unkD4;
    CamRoadState52734 entry2;
    CamRoadState52734 entry3;
    s32 unk198;
    u8 unk19C[0x2c];
    s64 unk1C8;
    u32 version;
    u8 unk1D4[0x18];
    f32 unk1EC;
    f32 unk1F0;
    f32 unk1F4;
    f32 unk1F8;
    f32 unk1FC;
    f32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20C;
} CamRoadWork52734;

extern u8 *gp;
extern void func_800513d0(void *a, void *b, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 f7);
s32 func_80052158(void *a, void *b, f32 *outSpd);

void func_80052734(s32 arg0, u8 *arg1, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7);
void func_80052734(s32 arg0, u8 *arg1, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7) {
    ((CamRoadWork52734 *)lbl_805adf68)->unk20C = arg0;
    {
        f32 inv = 10.0f;
        f32 x1 = f1 / inv;
        ((CamRoadWork52734 *)lbl_805adf68)->unk1EC = f1;
        ((CamRoadWork52734 *)lbl_805adf68)->unk1F0 = f2;
        ((CamRoadWork52734 *)lbl_805adf68)->unk1F4 = f3;
        {
            f32 y1 = f2 / inv;
            ((CamRoadWork52734 *)lbl_805adf68)->unk1F8 = f4;
            ((CamRoadWork52734 *)lbl_805adf68)->unk1FC = f5;
            ((CamRoadWork52734 *)lbl_805adf68)->unk200 = f6;
            func_800513d0(&((CamRoadWork52734 *)lbl_805adf68)->entry1,
                          &((CamRoadWork52734 *)lbl_805adf68)->entry2,
                          x1, y1, f3 / inv, f4 / inv, f5 / inv, f6 / inv, f7);
        }
    }

    if (((CamRoadWork52734 *)lbl_805adf68)->unkC8 != 0) {
        s32 res = func_80052158(&((CamRoadWork52734 *)lbl_805adf68)->entry2,
                                &((CamRoadWork52734 *)lbl_805adf68)->entry1,
                                &((CamRoadWork52734 *)lbl_805adf68)->unkD4);
        if (res != 0) {
            ((CamRoadWork52734 *)lbl_805adf68)->unk198 = res;
            ((CamRoadWork52734 *)lbl_805adf68)->unkC8 = 1;
            ((CamRoadWork52734 *)lbl_805adf68)->unk1C8 = *(s64 *)(gp + 0xf8);
            ((CamRoadWork52734 *)lbl_805adf68)->unkD0 = 0.0f;
            ((CamRoadWork52734 *)lbl_805adf68)->entry3 = ((CamRoadWork52734 *)lbl_805adf68)->entry0;
            ((CamRoadWork52734 *)lbl_805adf68)->entry2 = ((CamRoadWork52734 *)lbl_805adf68)->entry1;
            {
                CamRoadWork52734 *w = (CamRoadWork52734 *)lbl_805adf68;
                if (w->entry2.f08 != 0 || w->entry3.f08 != 0 ||
                    (w->version == 0x66 &&
                     ((w->entry2.f24 != 0 && *(s32 *)(w->entry2.f24 + 0x20) != 0) ||
                      (w->entry3.f24 != 0 && *(s32 *)(w->entry3.f24 + 0x20) != 0))) ||
                    (w->entry2.f24 != 0 && *(f32 *)(w->entry2.f24 + 0x7c)) ||
                    (w->entry3.f24 != 0 && *(f32 *)(w->entry3.f24 + 0x7c))) {
                    w->unkCC = 1;
                } else {
                    w->unkCC = 0;
                }
            }
        } else {
            ((CamRoadWork52734 *)lbl_805adf68)->entry2 = ((CamRoadWork52734 *)lbl_805adf68)->entry1;
        }
    }

    if (((CamRoadWork52734 *)lbl_805adf68)->unkC8 == 0) {
        s32 res = func_80052158(&((CamRoadWork52734 *)lbl_805adf68)->entry1,
                                &((CamRoadWork52734 *)lbl_805adf68)->entry2,
                                &((CamRoadWork52734 *)lbl_805adf68)->unkD4);
        if (res != 0) {
            ((CamRoadWork52734 *)lbl_805adf68)->unk198 = res;
            ((CamRoadWork52734 *)lbl_805adf68)->unkC8 = 1;
            ((CamRoadWork52734 *)lbl_805adf68)->unk1C8 = *(s64 *)(gp + 0xf8);
            ((CamRoadWork52734 *)lbl_805adf68)->unkD0 = 0.0f;
            ((CamRoadWork52734 *)lbl_805adf68)->entry3 = ((CamRoadWork52734 *)lbl_805adf68)->entry2;
            ((CamRoadWork52734 *)lbl_805adf68)->entry2 = ((CamRoadWork52734 *)lbl_805adf68)->entry1;
            {
                CamRoadWork52734 *w = (CamRoadWork52734 *)lbl_805adf68;
                if (w->entry2.f08 != 0 || w->entry3.f08 != 0 ||
                    (w->version == 0x66 &&
                     ((w->entry2.f24 != 0 && *(s32 *)(w->entry2.f24 + 0x20) != 0) ||
                      (w->entry3.f24 != 0 && *(s32 *)(w->entry3.f24 + 0x20) != 0))) ||
                    (w->entry2.f24 != 0 && *(f32 *)(w->entry2.f24 + 0x7c)) ||
                    (w->entry3.f24 != 0 && *(f32 *)(w->entry3.f24 + 0x7c))) {
                    w->unkCC = 1;
                } else {
                    w->unkCC = 0;
                }
            }
        }
    }

    {
        CamRoadWork52734 *w = (CamRoadWork52734 *)lbl_805adf68;
        if (w->unkC8 != 0) {
            f32 spd = w->unkD4;
            u32 msDiv = (*(u32 *)0x800000f8 / 4) / 1000;
            u64 tPrev = (u64)(w->unk1C8 / (s64)msDiv);
            u64 tNow = (u64)(*(s64 *)(gp + 0xf8) / (s64)msDiv);
            u64 diff;
            if (tNow >= tPrev) {
                diff = tNow - tPrev;
            } else {
                diff = ((u64)-1 - tPrev) + tNow;
            }
            w->unkD0 += (60.0f * spd * (f32)diff) / 1000.0f;
            if (((CamRoadWork52734 *)lbl_805adf68)->unkD0 > 1.0f) {
                ((CamRoadWork52734 *)lbl_805adf68)->unkD0 = 1.0f;
            }
            ((CamRoadWork52734 *)lbl_805adf68)->unk1C8 = *(s64 *)(gp + 0xf8);
            func_800524d0(((CamRoadWork52734 *)lbl_805adf68)->unkCC,
                          (u8 *)&((CamRoadWork52734 *)lbl_805adf68)->entry3,
                          (u8 *)&((CamRoadWork52734 *)lbl_805adf68)->entry2,
                          (s32)&((CamRoadWork52734 *)lbl_805adf68)->entry1,
                          (u8 *)&((CamRoadWork52734 *)lbl_805adf68)->entry0,
                          ((CamRoadWork52734 *)lbl_805adf68)->unkD0);
            if (((CamRoadWork52734 *)lbl_805adf68)->unkCC != 0) {
                ((CamRoadWork52734 *)lbl_805adf68)->entry0.f08 = 1;
            } else {
                ((CamRoadWork52734 *)lbl_805adf68)->entry0.f08 = 0;
            }
            if (((CamRoadWork52734 *)lbl_805adf68)->unkD0 == 1.0f) {
                ((CamRoadWork52734 *)lbl_805adf68)->entry0 = ((CamRoadWork52734 *)lbl_805adf68)->entry2;
                ((CamRoadWork52734 *)lbl_805adf68)->unkC8 = 0;
            }
        } else {
            w->entry2 = w->entry1;
            ((CamRoadWork52734 *)lbl_805adf68)->entry0 = w->entry2;
        }
    }

    func_8004f88c(arg1);
    *(f32 *)(arg1 + 0x18) *= 10.0f;
    *(f32 *)(arg1 + 0x1c) *= 10.0f;
    *(f32 *)(arg1 + 0x20) *= 10.0f;
    *(f32 *)(arg1 + 0x0c) *= 10.0f;
    *(f32 *)(arg1 + 0x10) *= 10.0f;
    *(f32 *)(arg1 + 0x14) *= 10.0f;
}

extern f64 acos(f64 x);
extern f64 sqrt(f64 x);

s32 func_80052158(void *a_v, void *b_v, f32 *outSpd) {
    u8 *a = (u8 *)a_v;
    u8 *b = (u8 *)b_v;
    s32 flags = 0;
    f32 maxVal;
    f32 dot;
    f32 ang;
    f32 diff;
    f32 distSq;
    f32 dist;
    f32 tmp;


    if (*(s32 *)b == 0) {
        return 0;
    }
    if (*(u8 **)(a + 0x24) == *(u8 **)(b + 0x24)) {
        if ((*(s32 *)(a + 4) != 1 || *(s32 *)(b + 4) != 0) &&
            (*(s32 *)(a + 4) != 0 || *(s32 *)(b + 8) != 1)) {
            s32 da = (s32)*(f32 *)(a + 0x4c);
            s32 db = (s32)*(f32 *)(b + 0x4c);
            s32 ad = da - db;
            s32 diffAbs = ad >= 0 ? ad : -ad;
            if (diffAbs <= 1) {
                return 0;
            }
            {
                u8 *road = *(u8 **)(a + 0x24);
                s32 span = *(s32 *)(road + 0x44) - *(s32 *)(road + 0x40);
                if (diffAbs >= span - 1) {
                    return 0;
                }
                if (diffAbs >= span - 2) {
                    flags |= 0x20;
                }
            }
        }
    }
    if (*(u8 **)(b + 0x24) != *(u8 **)(a + 0x24)) {
        flags |= 1;
    }
    if (*(s32 *)(a + 4) == 1 && *(s32 *)(b + 4) == 0) {
        flags |= 2;
    }
    if (*(s32 *)(a + 4) == 0 && *(s32 *)(b + 8) == 1) {
        flags |= 4;
    }
    if (!(__fabsf(*(f32 *)(a + 0x4c) - *(f32 *)(b + 0x4c)) <= 1.0)) {
        flags |= 8;
    }

    dot = *(f32 *)(a + 0x34) * *(f32 *)(b + 0x34) + *(f32 *)(a + 0x3c) * *(f32 *)(b + 0x3c);
    if (dot > 1.0f) {
        dot = 1.0f;
    }
    ang = __fabsf(57.295780181884766f * (f32)acos((f64)dot));
    if (ang > 180.0f) {
        ang = 360.0f - ang;
    }
    maxVal = (((6.2831854820251465f * *(f32 *)(a + 0x40)) * ang) / 360.0f) * *(f32 *)((u8 *)lbl_805adf68 + 0x1b4);

    diff = __fabsf(*(f32 *)(a + 0x44) - *(f32 *)(b + 0x44));
    if (diff > 180.0f) {
        diff = 360.0f - diff;
    }
    tmp = (((6.2831854820251465f * *(f32 *)(a + 0x40)) * diff) / 360.0f) * *(f32 *)((u8 *)lbl_805adf68 + 0x1b8);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    diff = __fabsf(*(f32 *)(a + 0x48) - *(f32 *)(b + 0x48));
    if (diff > 180.0f) {
        diff = 360.0f - diff;
    }
    tmp = (((6.2831854820251465f * *(f32 *)(a + 0x40)) * diff) / 360.0f) * *(f32 *)((u8 *)lbl_805adf68 + 0x1bc);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    tmp = __fabsf(*(f32 *)(a + 0x40) - *(f32 *)(b + 0x40)) * *(f32 *)((u8 *)lbl_805adf68 + 0x1c0);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    {
        f32 dx = *(f32 *)(a + 0x28) - *(f32 *)(b + 0x28);
        f32 dy = *(f32 *)(a + 0x2c) - *(f32 *)(b + 0x2c);
        f32 dz = *(f32 *)(a + 0x30) - *(f32 *)(b + 0x30);
        distSq = dx * dx + dy * dy + dz * dz;
        dist = distSq;
        if (distSq != 0.0f) {
            dist = (f32)sqrt((f64)distSq);
        }
    }
    if (maxVal < 0.009999999776482582f && dist < 0.30000001192092896f) {
        return 0;
    }
    tmp = dist * *(f32 *)((u8 *)lbl_805adf68 + 0x1c4);
    if (tmp > maxVal) {
        maxVal = tmp;
    }
    if (maxVal > 90.0f) {
        maxVal = 90.0f;
    }
    if (maxVal < 20.0f) {
        maxVal = 20.0f;
    }
    *outSpd = 1.0f / maxVal;
    if (flags == 0) {
        flags |= 0x10;
    }
    return flags;
}


extern void PSVECSubtract(const void *a, const void *b, void *out);
extern void PSVECAdd(const void *a, const void *b, void *out);
extern void *camGetPtr(s32 id);

typedef struct CrWork33cc {
    f32 t;
    f32 unk04;
    f32 f08;
    CrVec3 pt;
    CrVec3 dir;
    s32 unk24;
    u8 pad28[0x8];
} CrWork33cc;

s32 func_800533cc(s32 a, CamRoadVec* inPos, CamRoadVec* outA, CamRoadVec* outB) {
    s32 i, j, m;
    u8 *entry;
    u8 *best;
    f32 bestY;
    f32 margin;
    CrVec3 pos2, pos;
    CrWork33cc wk;

    if (*(u8 **)lbl_805adf68 == NULL) {
        return 0;
    }

    best = NULL;
    entry = *(u8 **)(*(u8 **)lbl_805adf68 + 0xec);
    bestY = -100000000.0f;
    pos2.x = inPos->x;
    pos2.y = inPos->y;
    pos2.z = inPos->z;
    pos.x = pos2.x /= 10.0f;
    pos.y = pos2.y /= 10.0f;
    pos.z = pos2.z /= 10.0f;

    for (i = 0; i < *(s32 *)(*(u8 **)lbl_805adf68 + 0xc8); i++, entry += 0xb8) {
        s32 grpCnt;
        u8 *grp = *(u8 **)(*(u8 **)lbl_805adf68 + 0xf0) + *(s32 *)(entry + 0xa8) * 0x68;
        u32 mode = *(u32 *)((u8 *)lbl_805adf68 + 0x1d0);
        grpCnt = *(s32 *)(entry + 0xac);
        if (mode == 0x66 && *(s32 *)(entry + 0x30) != 0) {
            continue;
        }
        if (mode == 0x66) {
            if (a != 0) {
                if (*(s32 *)(entry + 0x28) != 0) {
                    continue;
                }
            } else {
                if (*(s32 *)(entry + 0x2c) != 0) {
                    continue;
                }
            }
        }
        if (grpCnt == 0) {
            if (*(f32 *)(entry + 0x8c) > pos.y) {
                continue;
            }
            if (*(f32 *)(entry + 0x8c) > bestY) {
                bestY = *(f32 *)(entry + 0x8c);
                best = entry;
            }
        } else {
            for (j = 0; j < grpCnt; j++, grp += 0x68) {
                u8 *r2 = *(u8 **)lbl_805adf68;
                CrVec3 *verts = (CrVec3 *)(*(u8 **)(r2 + 0xfc) + *(s32 *)(grp + 0x58) * 0xc);
                s32 polyCnt;
                u8 *polys = *(u8 **)(r2 + 0xf4) + *(s32 *)(grp + 0x60) * 8;
                s32 k;
                polyCnt = *(s32 *)(grp + 0x64);
                for (k = 0; k < polyCnt; k++, polys += 8) {
                    u8 *r3 = *(u8 **)lbl_805adf68;
                    s32 *idxBase = (s32 *)(*(u8 **)(r3 + 0x100) + *(s32 *)polys * 4);
                    s32 nVerts = *(s32 *)(polys + 4);
                    for (m = 1; m < nVerts - 1; m++) {
                        if (((s32 (*)(CrVec3, CrVec3, CrVec3, CrVec3, f32 *))func_8004fa9c)(pos, verts[idxBase[0]], verts[idxBase[m]], verts[idxBase[m + 1]], &bestY) != 0) {
                            best = entry;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (best != NULL) {
        wk.f08 = -1000000.0f;
        wk.dir.x = 0.0f;
        wk.dir.y = 0.0f;
        wk.dir.z = 0.0f;
        if (((s32 (*)(s32, u8 *, CrVec3, CrWork33cc *))func_80050684)(0, best, pos2, &wk) == 0) {
            best = NULL;
        }
    }
    if (best == NULL) {
        return 0;
    }

    if (wk.t < 0.0f) {
        wk.t = 0.0f;
    }
    if (wk.t > 1.0f) {
        wk.t = 1.0f;
    }

    {
        f32 px;
        f32 py;
        f32 pz;
        f32 dist = *(f32 *)(best + 0x58);
        f32 elevDeg = *(f32 *)(best + 0x64);
        f32 pitchDeg = *(f32 *)(best + 0x70);
        px = wk.pt.x;
        CrVec3 perp;
        f32 len2;
        f32 nz, nx;
        f32 elevRad;
        f32 offX, offY, offZ;
        CrVec3 q;
        f32 mtx[3][4];
        CrVec3 inV, outV, axis;

        if (*(u32 *)((u8 *)lbl_805adf68 + 0x1d0) == 0x66 && *(s32 *)(best + 0x20) != 0) {
            py = *(f32 *)(best + 0x24);
        } else {
            py = pos2.y;
        }

        {
            f32 unusedIdx = (f32)wk.unk24;
            (void)unusedIdx;
        }
        pz = wk.pt.z;
        {
            f32 vx = -wk.dir.z;
            f32 vy = wk.dir.y;
            f32 vz = wk.dir.x;
            perp.y = vy;
            perp.x = vx;
            perp.z = vz;
        }
        len2 = perp.x * perp.x + perp.z * perp.z;
        if (0.0 != len2) {
            f32 mag = (f32)sqrt(len2);
            perp.x /= mag;
            perp.z /= mag;
            perp.y = 0.0f;
        }
        perp.x *= -1.0f;
        perp.y *= -1.0f;
        perp.z *= -1.0f;

        if (*(s32 *)(best + 0xb4) != 0) {
            u8 *r4 = *(u8 **)lbl_805adf68;
            u8 *sub = *(u8 **)(r4 + 0x104) + *(s32 *)(best + 0xb0) * 0x68;
            q.x = px;
            q.y = 100000000.0f;
            q.z = pz;
            wk.f08 = -1000000.0f;
            if (((s32 (*)(s32, u8 *, CrVec3, CrWork33cc *))func_80050684)(1, sub, q, &wk) != 0) {
                px = wk.pt.x;
                pz = wk.pt.z;
            }
        }

        nx = -perp.x;
        nz = -perp.z;
        elevRad = (3.141592025756836f * elevDeg) / 180.0f;
        offX = (nx * dist) * (f32)cos(elevRad);
        offY = dist * (f32)sin(elevRad);
        offZ = (nz * dist) * (f32)cos(elevRad);

        outA->x = px + offX;
        outA->y = py + offY;
        outA->z = pz + offZ;

        axis.x = -nz;
        axis.y = 0.0f;
        axis.z = nx;
        PSMTXRotAxisRad(mtx, &axis, 0.01745329238474369f * pitchDeg);
        inV.x = -offX;
        inV.y = -offY;
        inV.z = -offZ;
        PSMTXMultVec(mtx, &inV, &outV);

        outB->x = outA->x + outV.x;
        outB->y = outA->y + outV.y;
        outB->z = outA->z + outV.z;

        outA->x *= 10.0f;
        outA->y *= 10.0f;
        outA->z *= 10.0f;
        outB->x *= 10.0f;
        outB->y *= 10.0f;
        outB->z *= 10.0f;

        if (a == 0) {
            CrVec3 diff;
            PSVECSubtract(outA, outB, &diff);
            PSVECAdd(outA, &diff, outA);
        }
    }

    if (a != 0) {
        return 1;
    }

    if ((*(u32 *)camGetPtr(11) & 0x10000000U) && best != NULL && *(s32 *)(best + 0x84) != 0 && *(s32 *)(best + 0x28) != 0) {
        u8 *r3 = *(u8 **)lbl_805adf68;
        const char *mapName;
        s32 idx1, idx2;
        s32 baseIdx;
        s32 halfCnt = *(s32 *)(best + 0xa4) / 2;
        CrVec3 *pts;
        CrVec3 *p2;
        s32 lo, hi;
        baseIdx = *(s32 *)(best + 0xa0);
        pts = (CrVec3 *)(*(u8 **)(r3 + 0xf8) + baseIdx * 0xc);
        p2 = (CrVec3 *)(*(u8 **)(r3 + 0xf8) + (baseIdx + halfCnt) * 0xc);

        for (lo = 0; lo < halfCnt; lo++) {
            if (p2[lo].y >= 0.0f && p2[lo].y <= 1.0f) {
                break;
            }
        }
        idx1 = lo + 1;

        for (hi = halfCnt - 1; hi >= 0; hi--) {
            if (p2[hi].y >= 0.0f && p2[hi].y <= 1.0f) {
                break;
            }
        }
        idx2 = hi - 1;

        if (a == 0) {
            mapName = (const char *)(gp + 0x44);
            f32 minX, maxX;
            margin = 58.0f;
            if (strcmp(mapName, lbl_80326f48 + 0x24) == 0 || strcmp(mapName, lbl_80326f48 + 0x2b) == 0) {
                margin = 84.0f;
            }
            {
                f32 x2 = pts[idx2].x;
                f32 x1 = pts[idx1].x;
                if (__fabsf(x1 - x2) > 1.0f) {
                    minX = 10.0f * x1;
                    maxX = 10.0f * x2;
                    if (strcmp(mapName, lbl_80326f48 + 0x32) == 0) {
                        minX += margin;
                        maxX = minX;
                    } else {
                        if (minX > maxX) {
                            f32 tmp = minX;
                            minX = maxX;
                            maxX = tmp;
                        }
                        minX += margin;
                        maxX -= margin;
                        if (minX > maxX) {
                            f32 tmp = minX;
                            minX = maxX;
                            maxX = tmp;
                        }
                    }
                    if (outB->x < minX) {
                        outA->x = minX;
                        outB->x = minX;
                    }
                    if (outB->x > maxX) {
                        outA->x = maxX;
                        outB->x = maxX;
                    }
                } else if (idx1 == idx2) {
                    s32 prevIdx = idx1 - 1;
                    s32 nextIdx = idx1 + 1;
                    f32 prevX;
                    f32 curX = 10.0f * x1;
                    f32 nextX;
                    prevX = 10.0f * *(f32 *)((u8 *)pts + prevIdx * 0xc);
                    nextX = 10.0f * *(f32 *)((u8 *)pts + nextIdx * 0xc);
                    if (__fabsf(prevX - curX) < __fabsf(curX - nextX)) {
                        curX += margin;
                        if (outB->x < curX) {
                            outA->x = curX;
                            outB->x = curX;
                        }
                    } else {
                        curX -= margin;
                        if (outB->x > curX) {
                            outA->x = curX;
                            outB->x = curX;
                        }
                    }
                }
            }
        }
    }

    return 1;
}

#ifdef __cplusplus
}
#endif
