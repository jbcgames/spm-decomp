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
    CamRoadVec a;
    CamRoadVec b;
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
    f32 cos0 = (f32)cos(rad0);
    f32 c0;
    f32 scale = 2.0f / (1.0f + cos0);
    f32 rem = 1.0f - p0;
    f32 c1;
    f32 u;
    f32 w;
    f32 angA, angB;
    (void)unused;

    c0 = (f32)cos(rad0);
    c1 = (f32)cos(rad0 + (3.141592025756836f * t) * rem);
    u = scale * (c1 + 0.5f * (1.0f - c0));
    w = 0.5000010132789612f * (2.0f - (1.0f + u));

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

    {
        f32 az = *(f32 *)(a + 0x3c);
        f32 ax = *(f32 *)(a + 0x34);
        angA = (f32)atan2(ax, az);
    }
    {
        f32 bz = *(f32 *)(b + 0x3c);
        f32 bx = *(f32 *)(b + 0x34);
        angB = (f32)atan2(bx, bz);
    }
    while (angA - angB > 3.1415927410125732f) {
        angA -= 6.2831854820251465f;
    }
    while (angA - angB < -3.1415927410125732f) {
        angA += 6.2831854820251465f;
    }
    {
        f32 d = angB - angA;
        angA += w * d;
    }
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
    u8 *entry;
    u8 *best;
    f32 bestY;
    CrVec3 pos2, pos;
    s32 i, j, k, m;

    if (*(u8 **)lbl_805adf68 == NULL) {
        return NULL;
    }
    best = NULL;
    entry = *(u8 **)(*(u8 **)lbl_805adf68 + 0xec);
    bestY = -100000000.0f;
    pos.x = pos2.x = x / 10.0f;
    pos.y = pos2.y = y = y / 10.0f;
    pos.z = pos2.z = z / 10.0f;

    for (i = 0; i < *(s32 *)(*(u8 **)lbl_805adf68 + 0xc8); i++, entry += 0xb8) {
        u8 *grp = *(u8 **)(*(u8 **)lbl_805adf68 + 0xf0) + *(s32 *)(entry + 0xa8) * 0x68;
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
            if (*(f32 *)(entry + 0x8c) > y) {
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
                        CrVec3 pt = pos;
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
        struct {
            f32 t;
            f32 unk04;
            f32 f08;
            CrVec3 pt;
            CrVec3 dir;
            s32 unk24;
            u8 pad28[0x8];
        } wk;
        wk.f08 = -1000000.0f;
        wk.dir.x = 0.0f;
        wk.dir.y = 0.0f;
        wk.dir.z = 0.0f;
        {
            CrVec3 p2 = pos2;
            if (func_80050684(0, best, &p2, (CrWork *)&wk) == 0) {
                best = NULL;
            }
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


static inline CrVec3 crVecMul(CrVec3 a, f32 s) {
    CrVec3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline CrVec3 crVecAdd(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline CrVec3 crVecSub(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline CrVec3 crVecCross(CrVec3 a, CrVec3 b) {
    CrVec3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline f32 crVecDot(CrVec3 a, CrVec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

s32 func_8004fa9c(CrVec3 *P, CrVec3 *A, CrVec3 *B, CrVec3 *C, f32 *dist) {
    CrVec3 dir = {0.0f, -1.0f, 0.0f};
    CrVec3 e2, e1, e3;
    CrVec3 n;
    f32 nd, t;
    e2 = crVecSub(*C, *A);
    e1 = crVecSub(*A, *B);
    e3 = crVecSub(*B, *C);
    n = crVecCross(e2, e1);

    if (n.x == 0.0f && n.y == 0.0f && n.z == 0.0f) {
        return 0;
    }
    nd = crVecDot(n, crVecSub(*P, *A));
    if (nd > 0.0f) {
        if (crVecDot(n, dir) >= 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *A), crVecCross(e2, dir)) > 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *B), crVecCross(e1, dir)) > 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *C), crVecCross(e3, dir)) > 0.0) {
            return 0;
        }
    } else {
        if (crVecDot(n, dir) <= 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *A), crVecCross(e2, dir)) < 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *B), crVecCross(e1, dir)) < 0.0) {
            return 0;
        }
        if (crVecDot(crVecSub(*P, *C), crVecCross(e3, dir)) < 0.0) {
            return 0;
        }
    }
    t = -nd / crVecDot(n, dir);

    {
        CrVec3 hit = crVecAdd(*P, crVecMul(dir, t));
        if (hit.y < *dist) {
            return 0;
        }
        *dist = hit.y;
    }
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
    f32 dist;
    f32 tmp;
    f32 dy, dx, dz;


    if (*(s32 *)b == 0) {
        return 0;
    }
    if (*(u8 **)(a + 0x24) == *(u8 **)(b + 0x24)) {
        if ((*(s32 *)(a + 4) != 1 || *(s32 *)(b + 4) != 0) &&
            (*(s32 *)(a + 4) != 0 || *(s32 *)(b + 8) != 1)) {
            s32 da = (s32)*(f32 *)(a + 0x4c);
            s32 db = (s32)*(f32 *)(b + 0x4c);
            s32 d = da - db;
            s32 n;
            if (__abs(d) <= 1) {
                return 0;
            }
            n = *(s32 *)(*(u8 **)(a + 0x24) + 0x44) - *(s32 *)(*(u8 **)(a + 0x24) + 0x40) - 1;
            if (__abs(d) >= n) {
                return 0;
            }
            n = *(s32 *)(*(u8 **)(a + 0x24) + 0x44) - *(s32 *)(*(u8 **)(a + 0x24) + 0x40) - 2;
            if (__abs(d) >= n) {
                flags |= 0x20;
            }
        }
    }
    if (*(u8 **)(a + 0x24) != *(u8 **)(b + 0x24)) {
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
    tmp = 6.2831854820251465f * *(f32 *)(a + 0x40) * ang / 360.0f;
    maxVal = tmp * *(f32 *)((u8 *)lbl_805adf68 + 0x1b4);

    ang = __fabsf(*(f32 *)(a + 0x44) - *(f32 *)(b + 0x44));
    if (ang > 180.0f) {
        ang = 360.0f - ang;
    }
    tmp = 6.2831854820251465f * *(f32 *)(a + 0x40) * ang / 360.0f;
    tmp *= *(f32 *)((u8 *)lbl_805adf68 + 0x1b8);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    ang = __fabsf(*(f32 *)(a + 0x48) - *(f32 *)(b + 0x48));
    if (ang > 180.0f) {
        ang = 360.0f - ang;
    }
    tmp = 6.2831854820251465f * *(f32 *)(a + 0x40) * ang / 360.0f;
    tmp *= *(f32 *)((u8 *)lbl_805adf68 + 0x1bc);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    tmp = __fabsf(*(f32 *)(a + 0x40) - *(f32 *)(b + 0x40));
    tmp *= *(f32 *)((u8 *)lbl_805adf68 + 0x1c0);
    if (tmp > maxVal) {
        maxVal = tmp;
    }

    dx = *(f32 *)(a + 0x28) - *(f32 *)(b + 0x28);
    dy = *(f32 *)(a + 0x2c) - *(f32 *)(b + 0x2c);
    dz = *(f32 *)(a + 0x30) - *(f32 *)(b + 0x30);
    dist = dx * dx;
    dist += dy * dy;
    dist += dz * dz;
    if (dist) {
        dist = (f32)sqrt((f64)dist);
    } else {
        dist = 0.0f;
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

extern double sqrt(double x);
extern double acos(double x);

typedef struct CamRoadHitSPM {
    f32 t;
    f32 f_04;
    f32 y;
    CrVec3 pos;
    CrVec3 dir;
    s32 segment;
    s32 flags;
} CamRoadHitSPM;

s32 func_80050684(s32 mode, u8 *curve, CrVec3 *pos, CrWork *hitPtr) {
    CamRoadHitSPM *hit = (CamRoadHitSPM *)hitPtr;
    f32 lx0;
    f32 ang0, yA, yB, minDist, cx, side;
    f32 dpx, dpz, sgn, s, limA, limB, x0, y0, z0, x1, z1, cz, r0, r1, rp, r0x, r0z, c1;
    f32 u0x, u0z, u1x, u1z, t, c0, ang1, ratio, d, d0, yy, cross, n1x, n1z;
    f32 r1x, r1z;
    f32 lz0, px, pz, qx, qz, dx, dz, su1x, st, dist, dx2, dz2, cr;
    s32 ret;
    s32 i;
    s32 half;
    s32 idxA, idxB;
    s32 flag, isGrp;
    s32 fl;
    s32 ok;
    CrVec3 *pt;
    CrVec3 *nrm;
    CrVec3 tmp0, tmp1;
    minDist = 100000000.0f;
    ret = 0;
    if (mode == 0) {
        u8 *r = *(u8 **)lbl_805adf68;
        s32 vtxOfs = *(s32 *)(curve + 0xa0);
        isGrp = 0;
        half = *(s32 *)(curve + 0xa4) / 2;
        pt = (CrVec3 *)(*(u8 **)(r + 0xf8) + vtxOfs * 0xc);
        nrm = (CrVec3 *)(*(u8 **)(r + 0xf8) + (vtxOfs + half) * 0xc);
        limA = *(f32 *)(curve + 0x48);
        limB = *(f32 *)(curve + 0x4c);
        idxA = *(s32 *)(curve + 0x40);
        idxB = *(s32 *)(curve + 0x44);
        flag = *(s32 *)(curve + 0x84);
    } else {
        u8 *r = *(u8 **)lbl_805adf68;
        s32 stripOfs = *(s32 *)(curve + 0x60);
        idxA = 0;
        idxB = 1;
        half = *(s32 *)(curve + 0x64) / 2;
        limB = limA = 0.0f;
        pt = (CrVec3 *)(*(u8 **)(r + 0xf8) + stripOfs * 0xc);
        nrm = (CrVec3 *)(*(u8 **)(r + 0xf8) + (stripOfs + half) * 0xc);
        flag = 0;
        isGrp = 1;
    }
    yA = nrm[idxA].y;
    yB = nrm[idxB].y;
    if (__fabs(yB - yA) < 0.0001f) {
        yA = yB;
    }
    if (isGrp) {
        flag = 0;
    }
    tmp0 = pt[0];
    for (i = 0; i < half - 1; i++) {
        fl = 0;
        x0 = pt[i].x;
        y0 = pt[i].y;
        z0 = pt[i].z;
        x1 = pt[i + 1].x;
        z1 = pt[i + 1].z;
        n1x = -nrm[i + 1].x;
        n1z = -nrm[i + 1].z;
        if (nrm[i].x * (pos->x - x0) + nrm[i].z * (pos->z - z0) < 0.0f) {
            continue;
        }
        if (n1x * (pos->x - x1) + n1z * (pos->z - z1) < 0.0f) {
            continue;
        }
        u0x = -nrm[i].z;
        u0z = nrm[i].x;
        u1x = n1z;
        u1z = -n1x;
        if (__fabs(u0x - u1x) < 0.01f && __fabs(u0z - u1z) < 0.01f) {
            u0x = u1x = 0.5f * (u0x + u1x);
            u0z = u1z = 0.5f * (u0z + u1z);
        }
        if (u0x != u1x || u0z != u1z) {
            side = sgn = 1.0f;
            if (u1x != 0.0) {
                t = (u1z * ((x0 - x1) / u1x) + z1 - z0) / (u0z - u1z * (u0x / u1x));
            } else if (u1z != 0.0) {
                t = (u1x * ((z0 - z1) / u1z) + x1 - x0) / (u0x - u1x * (u0z / u1z));
            } else {
                t = 0.0f;
            }
            cz = t * u0z + z0;
            cx = t * u0x + x0;
            r0z = z0 - cz;
            r0x = x0 - cx;
            r0 = r0x * r0x + r0z * r0z;
            if (r0 != 0.0) {
                r0 = (f32)sqrt(r0);
            }
            dpz = pos->z - cz;
            dpx = pos->x - cx;
            rp = dpx * dpx + dpz * dpz;
            if (rp != 0.0) {
                rp = (f32)sqrt(rp);
            }
            r1z = z1 - cz;
            r1x = x1 - cx;
            r1 = r1x * r1x + r1z * r1z;
            if (r1 != 0.0) {
                r1 = (f32)sqrt(r1);
            }
            c0 = (r0x * dpx + r0z * dpz) / (r0 * rp);
            c1 = (r1x * dpx + r1z * dpz) / (r1 * rp);
            if (c0 < -1.0f) {
                c0 = -1.0f;
            } else if (c0 > 1.0f) {
                c0 = 1.0f;
            }
            if (c1 < -1.0f) {
                c1 = -1.0f;
            } else if (c1 > 1.0f) {
                c1 = 1.0f;
            }
            ang0 = (f32)acos(c0);
            ang1 = (f32)acos(c1);
            d0 = rp - r0;
            ratio = ang0 / (ang0 + ang1);
            d = ratio * ((rp - r1) - d0) + d0;
            if (d < 0.0f) {
                sgn = -1.0f;
                d = -d;
            }
            if (d >= minDist) {
                continue;
            }
            minDist = d;
            cross = r0x * -(z1 - z0) + r0z * (x1 - x0);
            yy = ratio * (nrm[i + 1].y - nrm[i].y) + nrm[i].y;
            if (flag) {
                if (yy < yA) {
                    if (cross > 0.0) {
                        if (sgn < 0.0f) {
                            if (d > limA) {
                                d = limA;
                                fl |= 2;
                            }
                        } else {
                            if (d > limB) {
                                d = limB;
                                fl |= 2;
                            }
                            d = -d;
                        }
                    } else if (sgn < 0.0f) {
                        if (d > limB) {
                            d = limB;
                            fl |= 2;
                        }
                        d = -d;
                    } else if (d > limA) {
                        d = limA;
                        fl |= 2;
                    }
                    ret = 1;
                    hit->t = yA;
                    hit->pos.x = pt[idxA].x + d * nrm[idxA].z;
                    hit->pos.y = 0.0f;
                    hit->pos.z = pt[idxA].z - d * nrm[idxA].x;
                    hit->dir.x = nrm[idxA].x;
                    hit->dir.y = 0.0f;
                    hit->dir.z = nrm[idxA].z;
                    hit->y = y0;
                    hit->segment = idxA;
                    hit->flags = fl | 1;
                    continue;
                }
                if (yy > yB) {
                    if (cross > 0.0) {
                        if (sgn < 0.0f) {
                            if (d > limA) {
                                d = limA;
                                fl |= 2;
                            }
                        } else {
                            if (d > limB) {
                                d = limB;
                                fl |= 2;
                            }
                            d = -d;
                        }
                    } else if (sgn < 0.0f) {
                        if (d > limB) {
                            d = limB;
                            fl |= 2;
                        }
                        d = -d;
                    } else if (d > limA) {
                        d = limA;
                        fl |= 2;
                    }
                    ret = 1;
                    hit->t = yB;
                    hit->pos.x = pt[idxB].x + d * nrm[idxB].z;
                    hit->pos.y = 0.0f;
                    hit->pos.z = pt[idxB].z - d * nrm[idxB].x;
                    hit->dir.x = nrm[idxB].x;
                    hit->dir.y = 0.0f;
                    hit->dir.z = nrm[idxB].z;
                    hit->y = y0;
                    hit->segment = idxB;
                    hit->flags = fl | 1;
                    continue;
                }
                if (cross > 0.0) {
                    if (sgn < 0.0f) {
                        if (d > limA) {
                            dpx /= rp;
                            dpz /= rp;
                            fl |= 2;
                            rp += d - limA;
                            dpx *= rp;
                            dpz *= rp;
                        }
                    } else if (d > limB) {
                        dpx /= rp;
                        dpz /= rp;
                        fl |= 2;
                        rp -= d - limB;
                        dpx *= rp;
                        dpz *= rp;
                    }
                } else {
                    if (sgn < 0.0f) {
                        if (d > limB) {
                            dpx /= rp;
                            dpz /= rp;
                            fl |= 2;
                            rp += d - limB;
                            dpx *= rp;
                            dpz *= rp;
                        }
                    } else if (d > limA) {
                        dpx /= rp;
                        dpz /= rp;
                        fl |= 2;
                        rp -= d - limA;
                        dpx *= rp;
                        dpz *= rp;
                    }
                    side = -1.0f;
                }
            } else if (isGrp) {
                if (cross > 0.0) {
                    if (!(sgn < 0.0f) && d > 0.0f) {
                        dpx /= rp;
                        dpz /= rp;
                        fl = 3;
                        rp -= d;
                        dpx *= rp;
                        dpz *= rp;
                    }
                } else {
                    if (sgn < 0.0f && d > 0.0f) {
                        dpx /= rp;
                        dpz /= rp;
                        fl = 3;
                        rp += d;
                        dpx *= rp;
                        dpz *= rp;
                    }
                    side = -1.0f;
                }
            } else if (!(cross > 0.0)) {
                side = -1.0f;
            }
            hit->pos.x = cx + dpx;
            hit->pos.y = 0.0f;
            hit->pos.z = cz + dpz;
            if (side < 0.0f) {
                hit->dir.x = -dpz / rp;
                hit->dir.y = 0.0f;
                hit->dir.z = dpx / rp;
            } else {
                hit->dir.x = dpz / rp;
                hit->dir.y = 0.0f;
                hit->dir.z = -dpx / rp;
            }
            hit->t = yy;
            ret = 1;
            hit->y = y0;
            hit->segment = i;
            hit->flags = fl;
        } else {
            tmp1 = pt[i];
            tmp0 = pt[i + 1];
            lz0 = tmp1.z;
            dz = tmp0.z - lz0;
            lx0 = tmp1.x;
            dx = tmp0.x - lx0;
            px = pos->x;
            pz = pos->z;
            su1x = -dz;
            if (__fabs(su1x) > __fabs(dx)) {
                st = (dx * ((lx0 - px) / su1x) + pz - lz0) / (dz - dx * (dx / su1x));
            } else if (dx != 0.0) {
                st = (su1x * ((lz0 - pz) / dx) + px - lx0) / (dx - su1x * (dz / dx));
            } else {
                st = 0.0f;
            }
            qx = st * dx + lx0;
            qz = st * dz + lz0;

            if (__fabs(dx) > __fabs(dz)) {
                s = (qx - lx0) / dx;
                ok = (s < -0.0000001 || s > 1.0000001);
            } else if (dz != 0.0) {
                s = (qz - lz0) / dz;
            }
            dz2 = pz - qz;
            dx2 = px - qx;
            yy = s * (nrm[i + 1].y - nrm[i].y) + nrm[i].y;
            dist = dx2 * dx2 + dz2 * dz2;
            if (dist > 0.0) {
                dist = (f32)sqrt(dist);
            }
            if (dist >= minDist) {
                continue;
            }
            minDist = dist;
            if (flag) {
                if (yy < yA) {
                    cr = dx2 * su1x + dz2 * dx;
                    if (cr < 0.0f) {
                        if (dist > limA) {
                            dist = limA;
                            fl |= 2;
                        }
                    } else {
                        if (dist > limB) {
                            dist = limB;
                            fl |= 2;
                        }
                        dist = -dist;
                    }
                    ret = 1;
                    hit->t = yA;
                    hit->pos.x = pt[idxA].x + dist * nrm[idxA].z;
                    hit->pos.y = 0.0f;
                    hit->pos.z = pt[idxA].z - dist * nrm[idxA].x;
                    hit->dir.x = nrm[idxA].x;
                    hit->dir.y = 0.0f;
                    hit->dir.z = nrm[idxA].z;
                    hit->y = y0;
                    hit->segment = idxA;
                    hit->flags = fl | 1;
                    continue;
                }
                if (yy > yB) {
                    cr = dx2 * su1x + dz2 * dx;
                    if (cr < 0.0f) {
                        if (dist > limA) {
                            dist = limA;
                            fl |= 2;
                        }
                    } else {
                        if (dist > limB) {
                            dist = limB;
                            fl |= 2;
                        }
                        dist = -dist;
                    }
                    ret = 1;
                    hit->t = yB;
                    hit->pos.x = pt[idxB].x + dist * nrm[idxB].z;
                    hit->pos.y = 0.0f;
                    hit->pos.z = pt[idxB].z - dist * nrm[idxB].x;
                    hit->dir.x = nrm[idxB].x;
                    hit->dir.y = 0.0f;
                    hit->dir.z = nrm[idxB].z;
                    hit->y = y0;
                    hit->segment = idxB;
                    hit->flags = fl | 1;
                    continue;
                }
                cr = dx2 * su1x + dz2 * dx;
                if (cr < 0.0f) {
                    if (dist > limA) {
                        dx2 = limA * (dx2 / dist);
                        dz2 = limA * (dz2 / dist);
                        fl |= 2;
                    }
                } else if (dist > limB) {
                    dx2 = limB * (dx2 / dist);
                    dz2 = limB * (dz2 / dist);
                    fl |= 2;
                }
            }
            hit->t = yy;
            hit->pos.x = qx + dx2;
            hit->pos.y = 0.0f;
            hit->pos.z = qz + dz2;
            ret = 1;
            hit->dir.x = s * (nrm[i + 1].x - nrm[i].x) + nrm[i].x;
            hit->dir.y = 0.0f;
            hit->dir.z = s * (nrm[i + 1].z - nrm[i].z) + nrm[i].z;
            hit->y = y0;
            hit->segment = i;
            hit->flags = fl;
        }
    }
    return ret;
}

extern f32 PSVecMag(const void *v);
extern void PSVECScale(const void *src, void *dst, f32 scale);
extern u8 *marioGetPtr(void);

typedef struct CrWork13d0 {
    f32 t;
    f32 unk04;
    f32 f08;
    CrVec3 pt;
    CrVec3 dir;
    s32 unk24;
    s32 unk28;
} CrWork13d0;

void func_800513d0(void *a, void *b, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 f7) {
    CamRoadState52734 *out = (CamRoadState52734 *)a;
    CamRoadState52734 *prev = (CamRoadState52734 *)b;
    u8 *entry = *(u8 **)(*(u8 **)lbl_805adf68 + 0xec);
    u8 *best = NULL;
    u8 *useEntry;
    f32 bestY = -100000000.0f;
    CrVec3 pos1;
    CrVec3 pos2;
    CrWork13d0 wk;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    pos1.x = x1;
    pos1.y = y1;
    pos1.z = z1;
    pos2.x = x2;
    pos2.y = y2;
    pos2.z = z2;

    for (i = 0; i < *(s32 *)(*(u8 **)lbl_805adf68 + 0xc8); i++, entry += 0xb8) {
        u8 *root = *(u8 **)lbl_805adf68;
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
            if (*(f32 *)(entry + 0x8c) > y2) {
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
                        CrVec3 pt = pos2;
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
        wk.f08 = -1000000.0f;
        wk.dir.x = 0.0f;
        wk.dir.y = 0.0f;
        wk.dir.z = 0.0f;
        if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(0, best, pos1, &wk) == 0) {
            best = NULL;
        }
    }

    useEntry = best;
    {
        f32 px;
        f32 py;
        f32 pz;
        f32 dist;
        f32 elev;
        f32 pitch;
        f32 segFloat;
        s32 flags;
        CrVec3 perp;

        if (best == NULL) {
            useEntry = (prev->f00 != 0) ? prev->f24 : NULL;
            if (useEntry == NULL) {
                *(f32 *)((u8 *)lbl_805adf68 + 0x1d4) = x1;
                *(f32 *)((u8 *)lbl_805adf68 + 0x1d8) = y1;
                *(f32 *)((u8 *)lbl_805adf68 + 0x1dc) = z1;
                *(f32 *)((u8 *)lbl_805adf68 + 0x1e0) = x2;
                *(f32 *)((u8 *)lbl_805adf68 + 0x1e4) = y2;
                *(f32 *)((u8 *)lbl_805adf68 + 0x1e8) = z2;
                return;
            }
            px = x1;
            if (*(u32 *)((u8 *)lbl_805adf68 + 0x1d0) == 0x66 && useEntry != NULL && *(s32 *)(useEntry + 0x20) != 0) {
                py = *(f32 *)(useEntry + 0x24);
            } else {
                py = y1;
            }
            pz = z1;
            flags = 0;
            perp.x = -prev->f34;
            perp.y = -prev->f38;
            perp.z = -prev->f3c;
            dist = prev->f40;
            elev = prev->f44;
            pitch = prev->f48;
            segFloat = prev->f4c;
        } else {
            f32 len2;
            if (wk.t < 0.0f) {
                wk.t = 0.0f;
            }
            if (wk.t > 1.0f) {
                wk.t = 1.0f;
            }
            dist = *(f32 *)(best + 0x58);
            elev = *(f32 *)(best + 0x64);
            pitch = *(f32 *)(best + 0x70);
            px = wk.pt.x;
            if (*(u32 *)((u8 *)lbl_805adf68 + 0x1d0) == 0x66 && *(s32 *)(best + 0x20) != 0) {
                py = *(f32 *)(best + 0x24);
            } else {
                py = y1;
            }
            segFloat = (f32)wk.unk24;
            pz = wk.pt.z;
            flags = wk.unk28;
            perp.x = -wk.dir.z;
            perp.y = wk.dir.y;
            perp.z = wk.dir.x;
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
        }

        if (*(s32 *)(useEntry + 0xb4) != 0) {
            u8 *r4 = *(u8 **)lbl_805adf68;
            u8 *sub = *(u8 **)(r4 + 0x104) + *(s32 *)(useEntry + 0xb0) * 0x68;
            CrVec3 q;
            q.x = px;
            q.y = 100000000.0f;
            q.z = pz;
            wk.f08 = -1000000.0f;
            if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(1, sub, q, &wk) != 0) {
                px = wk.pt.x;
                pz = wk.pt.z;
                flags |= wk.unk28;
            }
        }

        if (useEntry != NULL) {
            f32 halfFovRad = 3.141592025756836f * ((*(f32 *)(*(u8 **)(*(u8 **)lbl_805adf68 + 0xe8)) * 0.5f) / 180.0f);
            f32 screenW = 640.0f;
            f32 screenH = 480.0f;
            f32 one = 1.0f;
            if (f7 != 0.0f && best != NULL && prev->f00 != 0) {
                f32 qx, qz;
                {
                    CrWork13d0 wk2;
                    CrVec3 pT1;
                    CrVec3 q1;
                    s32 hit1 = 0;
                    f32 c = (f32)cos(halfFovRad);
                    f32 s = (f32)sin(halfFovRad);
                    f32 halfW = (screenW * ((dist * s) / c)) / screenH;
                    f32 scale = (one * halfW * prev->f58) * 0.01f;
                    f32 dx = scale * (-perp.z);
                    f32 dz = scale * perp.x;
                    q1.x = pos1.x + dx;
                    q1.y = 1000000.0f;
                    q1.z = pos1.z + dz;
                    wk2.f08 = -1000000.0f;
                    wk2.dir.x = 0.0f;
                    wk2.dir.y = 0.0f;
                    wk2.dir.z = 0.0f;
                    if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(0, useEntry, q1, &wk2) != 0) {
                        hit1 = 1;
                        pT1.x = wk2.pt.x;
                        pT1.y = py;
                        pT1.z = wk2.pt.z;
                    }
                    if (*(s32 *)(useEntry + 0xb4) != 0) {
                        u8 *r4 = *(u8 **)lbl_805adf68;
                        u8 *sub = *(u8 **)(r4 + 0x104) + *(s32 *)(useEntry + 0xb0) * 0x68;
                        wk2.f08 = -1000000.0f;
                        if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(1, sub, pT1, &wk2) != 0) {
                            hit1 = 1;
                            pT1.x = wk2.pt.x;
                            pT1.y = py;
                            pT1.z = wk2.pt.z;
                        }
                    }
                    if (hit1 != 0) {
                        qx = pT1.x;
                        qz = pT1.z;
                    } else {
                        qx = px;
                        qz = pz;
                    }
                }
                {
                    CrWork13d0 wk3;
                    CrVec3 pT2;
                    CrVec3 q2;
                    s32 hit2 = 0;
                    f32 c = (f32)cos(halfFovRad);
                    f32 s = (f32)sin(halfFovRad);
                    f32 halfW = (screenW * ((dist * s) / c)) / screenH;
                    f32 scale = (one * halfW * f7) * 0.01f;
                    f32 dx = scale * (-perp.z);
                    f32 dz = scale * perp.x;
                    flags = 0;
                    q2.x = pos1.x + dx;
                    q2.y = 1000000.0f;
                    q2.z = pos1.z + dz;
                    wk3.f08 = -1000000.0f;
                    wk3.dir.x = 0.0f;
                    wk3.dir.y = 0.0f;
                    wk3.dir.z = 0.0f;
                    if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(0, useEntry, q2, &wk3) != 0) {
                        hit2 = 1;
                        flags = wk3.unk28;
                        pT2.x = wk3.pt.x;
                        pT2.y = py;
                        pT2.z = wk3.pt.z;
                    }
                    if (*(s32 *)(useEntry + 0xb4) != 0) {
                        u8 *r4 = *(u8 **)lbl_805adf68;
                        u8 *sub = *(u8 **)(r4 + 0x104) + *(s32 *)(useEntry + 0xb0) * 0x68;
                        wk3.f08 = -1000000.0f;
                        if (((s32 (*)(s32, u8 *, CrVec3, CrWork13d0 *))func_80050684)(1, sub, pT2, &wk3) != 0) {
                            hit2 = 1;
                            flags |= wk3.unk28;
                            pT2.x = wk3.pt.x;
                            pT2.z = wk3.pt.z;
                        }
                    }
                    if (hit2 != 0) {
                        px = pT2.x;
                        pz = pT2.z;
                        if (!(wk3.unk28 & 1) && (prev->f08 & 1)) {
                            *(f32 *)((u8 *)lbl_805adf68 + 0x1ac) = 0.0f;
                        }
                        if (!(wk3.unk28 & 2) && (prev->f08 & 2)) {
                            *(f32 *)((u8 *)lbl_805adf68 + 0x1b0) = 0.0f;
                        }
                    }
                }
                {
                    CrVec3 d1Vec;
                    CrVec3 d2Vec;
                    f32 mag1;
                    f32 mag2;
                    u32 msDiv;
                    u64 tPrev;
                    u64 tNow;
                    u64 diff;
                    u8 *wp;

                    d1Vec.x = qx - prev->f28;
                    d1Vec.y = 0.0f;
                    d1Vec.z = qz - prev->f30;
                    d2Vec.x = px - prev->f28;
                    d2Vec.y = 0.0f;
                    d2Vec.z = pz - prev->f30;
                    mag1 = PSVecMag(&d1Vec);
                    mag2 = PSVecMag(&d2Vec);
                    (void)mag2;

                    wp = (u8 *)lbl_805adf68;
                    msDiv = (*(u32 *)0x800000f8 / 4) / 1000;
                    tPrev = (u64)(prev->f50 / (s64)msDiv);
                    tNow = (u64)(*(s64 *)(gp + 0xf8) / (s64)msDiv);
                    {
                        f32 spd1 = *(f32 *)(wp + 0x19c);
                        if (tNow >= tPrev) {
                            diff = tNow - tPrev;
                        } else {
                            diff = ((u64)-1 - tPrev) + tNow;
                        }
                        mag1 += (60.0f * spd1 * (f32)diff) / 1000.0f;
                        {
                            f32 spd2 = *(f32 *)(wp + 0x1a0);
                            if (tNow >= tPrev) {
                                diff = tNow - tPrev;
                            } else {
                                diff = ((u64)-1 - tPrev) + tNow;
                            }
                            mag2 = (60.0f * spd2 * (f32)diff) / 1000.0f;
                        }
                    }

                    if (*(u16 *)(marioGetPtr() + 0x2c) == 0x49) {
                        mag2 = 0.0f;
                        mag1 = 0.0f;
                    }
                    {
                        f32 w1 = *(f32 *)((u8 *)lbl_805adf68 + 0x1ac);
                        f32 w2 = *(f32 *)((u8 *)lbl_805adf68 + 0x1b0);
                        f32 max1 = mag1 * w1;
                        f32 max2 = mag2 * w1;
                        f32 max1b = mag1 * w2;
                        f32 max2b = mag2 * w2;
                        CamRoadVec axisA;
                        CamRoadVec axisB;
                        CamRoadVec part1;
                        CamRoadVec part2;
                        f32 s1;
                        f32 s2;
                        f32 pm1;
                        f32 pm2;

                        axisA.x = -perp.z;
                        axisA.z = perp.x;
                        axisB.x = -axisA.z;
                        axisB.z = axisA.x;
                        axisA.y = 0.0f;
                        axisB.y = 0.0f;
                        part1.y = 0.0f;
                        part2.y = 0.0f;

                        func_800512e8(&axisA, &axisB, (CamRoadVec *)&d2Vec, &part1, &part2, &s1, &s2);
                        pm1 = PSVecMag(&part1);
                        pm2 = PSVecMag(&part2);
                        if (pm1 > max1 && pm1 > max2) {
                            PSVECScale(&axisA, &part1, max1 * s1);
                        }
                        if (pm2 > max1b && pm2 > max2b) {
                            PSVECScale(&axisB, &part2, max1b * s2);
                        }
                        px = prev->f28 + (part1.x + part2.x);
                        pz = prev->f30 + (part1.z + part2.z);
                    }
                }
            }
            {
                *(f32 *)((u8 *)lbl_805adf68 + 0x1ac) += *(f32 *)((u8 *)lbl_805adf68 + 0x1a4);
                if (*(f32 *)((u8 *)lbl_805adf68 + 0x1ac) > 1.0f) {
                    *(f32 *)((u8 *)lbl_805adf68 + 0x1ac) = 1.0f;
                }
                *(f32 *)((u8 *)lbl_805adf68 + 0x1b0) += *(f32 *)((u8 *)lbl_805adf68 + 0x1a8);
                if (*(f32 *)((u8 *)lbl_805adf68 + 0x1b0) > 1.0f) {
                    *(f32 *)((u8 *)lbl_805adf68 + 0x1b0) = 1.0f;
                }
            }

            out->f00 = 1;
            out->f04 = (best != NULL) ? 1 : 0;
            out->f08 = flags;
            out->f0c = x1;
            out->f10 = y1;
            out->f14 = z1;
            out->f18 = x2;
            out->f1c = y2;
            out->f20 = z2;
            out->f24 = useEntry;
            out->f28 = px;
            out->f2c = py;
            out->f30 = pz;
            out->f34 = -perp.x;
            out->f38 = -perp.y;
            out->f3c = -perp.z;
            out->f40 = dist;
            out->f44 = elev;
            out->f48 = pitch;
            out->f4c = segFloat;
            out->f50 = *(s64 *)(gp + 0xf8);
            out->f58 = f7;
            out->f5c = *(f32 *)(useEntry + 0x7c);
        }
    }
}

#ifdef __cplusplus
}
#endif
