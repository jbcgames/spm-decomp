#define PSVECAdd _orig_PSVECAdd
#define PSVECSubtract _orig_PSVECSubtract
#define PSVECScale _orig_PSVECScale
#define PSVECNormalize _orig_PSVECNormalize
#define PSVECDotProduct _orig_PSVECDotProduct
#include <common.h>
#include <wii/mtx.h>
#undef PSVECAdd
#undef PSVECSubtract
#undef PSVECScale
#undef PSVECNormalize
#undef PSVECDotProduct
#ifdef __cplusplus
extern "C" {
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
#endif
extern void PSVECAdd(const void *, const void *, void *);
extern void PSVECSubtract(const void *, const void *, void *);
extern void PSVECScale(const void *, void *, f32);
extern void PSVECNormalize(const void *, void *);
extern f32 PSVECDotProduct(const void *, const void *);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 func_80132d7c(void * a, void * b);
extern void * marioGetPtr(void);
extern u32 hitGetAttr(void * hit);
extern void marioChgMotSub(s32 mot, s32 flag);
extern void func_80130d64(s32 a, s32 b);
extern void func_80176918(void);
extern void func_8012f4c0(void);
extern void marioDropCatch(void);
extern s32 func_80134dd8(void * a, void * b, void * c, f32 f1, f32 f2);

extern void * func_8013e24c(Vec3 * pos, void * out);
extern void * caseCheckHitObj(void * hit);
extern void func_8017684c(void);
extern void func_8016ccc0(void);
extern s32 func_8013ec8c(void * entry);
extern void * func_8009ecc8(s32 a, f32 x, f32 y, f32 z);
extern void func_8009ee04(void * eff);
extern void func_8009ee5c(void * eff, f32 scale);
extern void * func_800bb3f0(s32 charId, f32 x, f32 y, f32 z, f32 s);
extern void func_800bb520(void * eff);
extern void func_800bb6f0(void * eff, f32 scale);
extern s32 func_8013e68c(void * entry);
extern s32 func_8013e98c(u8 *node, s32 sfxType);
extern void func_80142e24(void * mp, void * arg);
extern f32 func_8014465c(f32 a, f32 b, f32 c, f32 d);
extern s32 func_80176c64(void);
extern s32 func_80117d18(void);
extern const char * mobjGetModelName(void * mobj);
extern s32 strcmp(const char * a, const char * b);
extern s32 spsndSFXOn_3D(const char * sfx, Vec3 * pos);
extern s32 func_80133000(Vec3 * p1, Vec3 * p2, Vec3 * out, Vec3 * norm, f32 * dist);
extern s32 func_80171dc4(void);
extern s32 func_8016bba4(void);
extern void * func_800a8a80(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_800a8c70(void * eff);

extern const char * lbl_80426ba8[];
extern s32 lbl_805ae044;

typedef struct HitCopy72 {
    u32 d[15];
    f32 f;
    u32 d2[2];
} HitCopy72;

// Forward prototypes
s32 func_80132eb0(void * a, void * b);
void func_80132610(Vec3 * dst, const Vec3 * src);
f32 func_80131ad4(void);
f32 func_80131c24(void);
s32 func_8013d0d4(void * a, void * hit);
#pragma dont_inline on
void func_80142c58(void);
f32 func_801318bc(void);
void func_80142c90(f32 val);
f32 func_801317a0(void);
void func_80143330(void);
s32 func_80133c58(void * a, u8 * b);
s32 func_80132eb4(void * a, void * hit);
s32 func_801361ac(void * a, f32 val);
s32 func_8013d084(void * a, void * hit);
void func_8013e1f8(void);
s32 func_80131d28(void);
s32 func_80141b98(void * a, u8 * hit);
s32 func_8013c01c(u8 * a, void * hit);
s32 func_80140f40(u8 * a, u8 * hit);
void func_80131690(void);
s32 func_80132f88(void * a, void * hit);
void func_801432b8(void);
void func_80131614(void);
void func_8013ec0c(u8 * work);
void func_801424e0(void);
s32 func_80132f04(u8 * a, void * hit);
void func_80142314(void);
void func_8013e600(u8 * work);
void func_80142f30(void * arg);
void func_80131488(void);
s32 func_8013e498(u8 * a, u8 * hit);
s32 func_8013262c(void);
f32 func_8015051c(f32);
void sincosf(f32, f32 *, f32 *);
f32 reviseAngle(f32);
s32 marioCheck3d(void);
s32 func_80141afc(void * a, u8 * hit);
void func_80131700(void);
void func_80142fc4(void * arg);
s32 func_8013810c(void);
s32 func_801381b4(void);
void func_80142ba4(Vec3 * pos, u8 * hit);
void func_80134ba8(HitCopy72 * dst, const HitCopy72 * src);
s32 func_80141d74(u8 * a, u8 * hit);
s32 func_801333b8(const Vec3 * pos, f32 * outY);
s32 func_8013f360(u8 * a, u8 * hit);
f32 func_80131c5c(void);
s32 func_8013e530(u8 * a, u8 * hit);
s32 func_80140e70(u8 * a, u8 * hit);
f32 func_801317e0(void);
void func_80142560(void);

s32 func_80132eb0(void * a, void * b) {
    return func_80132d7c(a, b);
}
#pragma dont_inline off


void func_80132610(Vec3 * dst, const Vec3 * src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

f32 func_80131ad4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 w = *(f32 *)(mp + 0x19c);
    if (*(u32 *)(mp + 0x0) & 0x02000000U) {
        w = 0.4f * w;
    }
    return w;
}

f32 func_80131c24(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 w = *(f32 *)(mp + 0x1a0);
    if (*(u32 *)(mp + 0x0) & 0x02000000U) {
        w = 0.4f * w;
    }
    return w;
}

s32 func_8013d0d4(void * a, void * hit) {
    u32 attr;
    (void)a;
    attr = hitGetAttr(hit);
    if (attr & 0x20000000U) {
        return 0;
    } else {
        return (attr & 0x00000400U) ? 1 : 0;
    }
}

#pragma dont_inline on
void func_80142c58(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        marioChgMotSub(0, 1);
    }
}
#pragma dont_inline off

#pragma dont_inline on
f32 func_801318bc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 h = *(f32 *)(mp + 0x198);
    if (*(u32 *)(mp + 0x4) & 0x00004000U) {
        return h;
    }
    return h * *(f32 *)(mp + 0xc0);
}
#pragma dont_inline reset

void func_80142c90(f32 val) {
    u8 * mp = (u8 *)marioGetPtr();
    *(f32 *)(mp + 0x380) = val;
    marioChgMotSub(7, 1);
}

f32 func_801317a0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 0x4) & 0x00004000U) {
        return *(f32 *)(mp + 0x194);
    }
    return *(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc);
}

void func_80143330(void) {
    func_80130d64(3, 0xb);
    func_80176918();
    func_8012f4c0();
    marioDropCatch();
    marioChgMotSub(0, 1);
}

s32 func_80133c58(void * a, u8 * b) {
    u32 attr = *(u32 *)(b + 4);
    (void)a;
    if (attr & 0x20000000U) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x80000000U) {
        return 0;
    }
    return !((*(u16 *)(b + 0) & 0x0020U) != 0);
}

s32 func_80132eb4(void * a, void * hit) {
    if (!func_80132d7c(a, hit)) {
        return 0;
    }
    return !(hitGetAttr(hit) & 4U) ? 1 : 0;
}

s32 func_801361ac(void * a, f32 val) {
    s32 dummy1;
    s32 dummy2;
    marioGetPtr();
    return func_80134dd8(a, &dummy1, &dummy2, val, val);
}

s32 func_8013cf9c(void * unused, void * hit_v);

s32 func_8013d084(void * a, void * hit) {
    if (!func_8013cf9c(a, hit)) {
        return 0;
    }
    return !(hitGetAttr(hit) & 4U) ? 1 : 0;
}

void func_8013e1f8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 pos;
    pos.x = *(f32 *)(mp + 0x5c);
    pos.y = *(f32 *)(mp + 0x60);
    pos.z = *(f32 *)(mp + 0x64);
    *(void **)(mp + 0x204) = func_8013e24c(&pos, mp + 0x22c);
}

s32 func_80131d28(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 flags0 = *(u32 *)(mp + 0x0);
    if (flags0 & 0x40000000U) {
        return 1;
    }
    if (*(u32 *)(mp + 0x4) & 0x00004000U) {
        return 1;
    }
    if (*(u16 *)(mp + 0x2c) == 0x27) {
        return 1;
    }
    if (flags0 & 0x00100000U) {
        return 1;
    }
    return 0;
}

s32 func_80141b98(void * a, u8 * hit) {
    if (func_80141afc(a, hit)) {
        return 1;
    }
    return !(hitGetAttr(hit) & 0x80000000U) ? 0 : (s32)((**(u32 **)(hit + 0x100) >> 11) & 1U);
}

s32 func_8013c01c(u8 * a, void * hit) {
    u32 attr = hitGetAttr(hit);
    if (attr & *(u32 *)(a + 4)) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    return (attr & *(u32 *)(a + 8)) != 0;
}

s32 func_80140f40(u8 * a, u8 * hit) {
    if (!func_80140e70(a, hit)) {
        return 0;
    }
    if (hitGetAttr(hit) & 0x80000000U) {
        if (!(**(u32 **)(hit + 0x100) & 0x00000800U)) {
            return 0;
        }
    }
    return 1;
}

void func_80131690(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 i;
    *(u32 *)(mp + 0x1e0) = 0;
    for (i = 0; i < 16; i++) {
        ((u32 *)(mp + 0xafc))[i] = 0;
    }
    *(u32 *)(mp + 0xb7c) = 0;
    *(u32 *)(mp + 0x1e8) = 0;
}

s32 func_80132f88(void * a, void * hit) {
    u8 * c = (u8 *)caseCheckHitObj(hit);
    if (c != NULL && *(s32 *)(c + 4) == 0xe) {
        return 0;
    }
    if (!func_80132d7c(a, hit)) {
        return 0;
    }
    return 1;
}

void func_801432b8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 0x0) & 0x00100000U) {
        func_8017684c();
        *(u32 *)(mp + 0xc) |= 0x10U;
    } else if (*(u32 *)(mp + 0x4) & 0x00800000U) {
        *(u32 *)(mp + 0xc) |= 0x10U;
        func_8016ccc0();
    } else {
        marioChgMotSub(0x13, 1);
    }
}

void func_80131614(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 i;
    *(u32 *)(mp + 0x1d4) = 0;
    for (i = 0; i < 21; i++) {
        ((u32 *)(mp + 0x9b8))[i] = 0;
    }
}

void func_8013ec0c(u8 * work) {
    u8 * entry = work + 0x18;
    s32 i = 0;
    while (i < *(s32 *)(work + 0x14)) {
        u32 flags = *(u32 *)(entry + 0);
        if ((flags & 1U) && !(flags & 4U) && *(s32 *)(entry + 0xb0) == 0) {
            func_8013ec8c(entry);
        }
        i++;
        entry += 0xb8;
    }
}

void func_801424e0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    void * eff = func_8009ecc8(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
    func_8009ee04(eff);
    if (*(u32 *)(mp + 0x0) & 0x02000000U) {
        func_8009ee5c(eff, 0.6f);
    }
    if (*(u32 *)(mp + 0x4) & 0x00004000U) {
        func_8009ee5c(eff, 0.35f);
    }
}

s32 func_80132f04(u8 * a, void * hit) {
    if (!((*(u32 *)(a + 4) & 0x60000000U) & hitGetAttr(hit))) {
        if (hitGetAttr(hit) & 0x00000200U) {
            return 1;
        }
    }
    if (!func_80132d7c(a, hit)) {
        return 0;
    }
    return 1;
}

void func_80142314(void) {
    u8 * mp = (u8 *)marioGetPtr();
    void * eff = func_800bb3f0(*(s8 *)(mp + 0x38), 0.0f, 0.0f, 0.0f, 1.0f);
    func_800bb520(eff);
    if (*(u32 *)(mp + 0x0) & 0x02000000U) {
        func_800bb6f0(eff, 0.6f);
    }
    if (*(u32 *)(mp + 0x4) & 0x00004000U) {
        func_800bb6f0(eff, 0.35f);
    }
}

void func_8013e600(u8 * work) {
    u8 * entry = work + 0x18;
    s32 i = 0;
    while (i < *(s32 *)(work + 0x14)) {
        u32 flags = *(u32 *)(entry + 0);
        if ((flags & 1U) && !(flags & 4U) && *(s32 *)(entry + 0xb0) == 0) {
            func_8013e68c(entry);
            func_8013e98c((u8 *)entry, (s32)*(u32 *)(work + 0));
        }
        i++;
        entry += 0xb8;
    }
}

static inline void set_jump_para_0(f32 a, f32 b, f32 c, f32 d) {
    u8 * mp = (u8 *)marioGetPtr();
    *(f32 *)(mp + 0xcf4) = a;
    *(f32 *)(mp + 0xce4) = a;
    *(f32 *)(mp + 0xcf8) = b;
    *(f32 *)(mp + 0xce8) = b;
    *(f32 *)(mp + 0xcfc) = c;
    *(f32 *)(mp + 0xcec) = c;
    *(f32 *)(mp + 0xd00) = d;
    *(f32 *)(mp + 0xcf0) = d;
    *(f32 *)(mp + 0xcd8) = 0.0f;
    *(f32 *)(mp + 0xce0) = 0.0f;
    *(f32 *)(mp + 0xd08) = 0.0f;
    *(f32 *)(mp + 0xcdc) = func_8014465c(a, b, c, d);
}

void func_80142f30(void * arg) {
    u8 * mp = (u8 *)marioGetPtr();
    func_80142e24(mp, arg);
    set_jump_para_0(6.51f, -0.638f, 0.0f, 0.0f);
    *(f32 *)(mp + 0x148) = 1.6f;
}

void func_80131488(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 i;
    if (*(u32 *)(mp + 0xc) & 0x40000000U) {
        return;
    }
    *(u32 *)(mp + 0x1c4) = 0;
    for (i = 0; i < 25; i++) {
        ((u32 *)(mp + 0x3ec))[i] = 0;
    }
}

s32 func_8013e498(u8 * a, u8 * hit) {
    u32 mask;
    u32 attr = *(u32 *)(hit + 4);
    mask = *(u32 *)(a + 4);
    if ((attr & 0x60000000U) & mask) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x80000000U) {
        u8 * mobj = *(u8 **)(hit + 0x100);
        if (*(u32 *)(mobj + 4) & 0x00000200U) {
            return 0;
        }
        if (*(u32 *)(mobj + 0) & 0x00040000U) {
            return 0;
        }
        if (*(u32 *)(mobj + 0) & 0x00000800U) {
            return 0;
        }
    }
    {
        s32 ret = 0;
        if (!((attr & mask) & ~0x60000000U) || (attr & *(u32 *)(a + 8))) {
            ret = 1;
        }
        return ret;
    }
}

s32 func_8013262c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(s8 *)(mp + 0x38) != 2) {
        return 1;
    }
    if (*(u32 *)(mp + 0x0) & 0x40000000U) {
        return 3;
    }
    return func_80131d28() ? 1 : 2;
}

s32 func_80141afc(void * a, u8 * hit) {
    u32 attr;
    (void)a;
    marioGetPtr();
    attr = *(u32 *)(hit + 4);
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x00000200U) {
        return 0;
    }
    if (attr & 1U) {
        return 0;
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    {
        u8 * mobj = *(u8 **)(hit + 0x100);
        if (*(u32 *)(mobj + 4) & 0x00000200U) {
            return 0;
        }
        return (*(u32 *)(mobj + 0) & 0x00040100U) == 0;
    }
}

void func_80131700(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 i;
    for (i = 0; i < 31; i++) {
        ((u32 *)(mp + 0xc44))[i] = 0;
    }
}

void func_80142fc4(void * arg) {
    u8 * mp = (u8 *)marioGetPtr();
    func_80142e24(mp, arg);
    set_jump_para_0(6.5f, -0.638f, 0.0f, 0.0f);
    *(f32 *)(mp + 0x148) = 1.6f;
    *(u32 *)(mp + 0xc) |= 0x00040000U;
}

#pragma dont_inline on
s32 func_8013810c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46 && mot != 0x12) {
        return 0;
    }
    if (mot == 0x12 && !func_80176c64()) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3a4) != 0) {
        return 0;
    }
    return !((*(u32 *)(mp + 0x0) & 0x40000000U) != 0);
}
#pragma dont_inline reset

s32 func_801381b4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot;
    if (*(f32 *)(mp + 0x168) == 0.0f) {
        return 0;
    }
    mot = *(u16 *)(mp + 0x2c);
    if (mot == 0xd) {
        return 0;
    }
    if (mot == 5) {
        return 0;
    }
    if (mot == 0x4c) {
        return 0;
    }
    if (mot == 0x24) {
        return 0;
    }
    if (mot == 0x2a) {
        return 0;
    }
    if (mot == 0x46 && !func_80117d18()) {
        return 0;
    }
    return 1;
}

void func_80142ba4(Vec3 * pos, u8 * hit) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 attr;
    if (hit == NULL) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return;
    }
    attr = hitGetAttr(hit);
    if (attr & 0x00002000U) {
        return;
    }
    if (attr & 0x00100000U) {
        return;
    }
    if (attr & 0x80000000U) {
        if (strcmp(mobjGetModelName(*(void **)(hit + 0x100)), "MOBJ_ta3_kaze_aka") == 0) {
            return;
        }
    }
    spsndSFXOn_3D(lbl_80426ba8[*(s8 *)(mp + 0x38)], pos);
}

void func_80134ba8(HitCopy72 * dst, const HitCopy72 * src) {
    *dst = *src;
}

s32 func_80141d74(u8 * a, u8 * hit) {
    u32 attr = hitGetAttr(hit);
    u8 * mobj;
    if (attr & *(u32 *)(a + 4)) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    mobj = *(u8 **)(hit + 0x100);
    if (*(u32 *)(mobj + 4) & 0x00000200U) {
        return 0;
    }
    if (*(u32 *)(mobj + 0) & 0x00000100U) {
        return 0;
    }
    if (*(u32 *)((u8 *)marioGetPtr() + 0) & 0x02000000U) {
        return (s32)((*(u32 *)(mobj + 0) >> 11) & 1U);
    }
    return 1;
}

s32 func_801333b8(const Vec3 * pos, f32 * outY) {
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    f32 dist = 1000.0f;
    Vec3 v0 = { 0.0f, -1.0f, 0.0f };
    s32 ret;
    start.x = pos->x;
    start.y = pos->y + 20.0f;
    start.z = pos->z;
    dir = v0;
    ret = func_80133000(&start, &dir, &hitPos, 0, &dist);
    if (ret) {
        *outY = hitPos.y;
    } else {
        *outY = -3000.0f;
    }
    return ret;
}

s32 func_8013f360(u8 * a, u8 * hit) {
    u32 attr;
    marioGetPtr();
    attr = *(u32 *)(hit + 4);
    if ((attr & 0x60000000U) & *(u32 *)(a + 4)) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x00000200U) {
        return 0;
    }
    if (attr & 1U) {
        return 0;
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    {
        u8 * mobj = *(u8 **)(hit + 0x100);
        if (*(u32 *)(mobj + 4) & 0x00000200U) {
            return 0;
        }
        return (*(u32 *)(mobj + 0) & 0x00040100U) == 0;
    }
}

f32 func_80131c5c(void) {
    marioGetPtr();
    if (func_8013262c() > 1) {
        return 63.0f;
    }
    return func_80131c24();
}

s32 func_8013e530(u8 * a, u8 * hit) {
    u32 attr;
    marioGetPtr();
    attr = *(u32 *)(hit + 4);
    if ((attr & 0x60000000U) & *(u32 *)(a + 4)) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 1U) {
        return 0;
    }
    if (attr & 0x00000200U) {
        return 0;
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    {
        u8 * mobj = *(u8 **)(hit + 0x100);
        if (*(u32 *)(mobj + 4) & 0x00000200U) {
            return 0;
        }
        if (*(u32 *)(mobj + 0) & 0x00040100U) {
            return 0;
        }
        return !((*(u32 *)(mobj + 0) & 0x00000800U) != 0);
    }
}

s32 func_80140e70(u8 * a, u8 * hit) {
    u32 attr;
    marioGetPtr();
    attr = *(u32 *)(hit + 4);
    if ((attr & 0x60000000U) & *(u32 *)(a + 4)) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x00000200U) {
        return 0;
    }
    if (attr & 1U) {
        return 0;
    }
    if (attr & 0x00000080U) {
        return 0;
    }
    if (!(attr & 0x80000000U)) {
        return 1;
    }
    {
        u8 * mobj = *(u8 **)(hit + 0x100);
        if (*(u32 *)(mobj + 4) & 0x00000200U) {
            return 0;
        }
        return (*(u32 *)(mobj + 0) & 0x00040100U) == 0;
    }
}

f32 func_801317e0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 h = func_801317a0();
    s8 charId = *(s8 *)(mp + 0x38);
    if (charId == 0 || charId == 3) {
        switch (*(u16 *)(mp + 0x2c)) {
            case 3:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                h += 10.0f;
                break;
            case 14:
                if (func_80171dc4()) {
                    h += 10.0f;
                }
                break;
        }
    }
    if (func_8016bba4()) {
        h *= 1.5f;
    }
    return h;
}

void func_80142560(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(f32 *)(mp + 0x58) && *(s32 *)(mp + 0x20c) == 0 && *(u8 **)(mp + 0x1c4) != NULL) {
        if (*(u32 *)(mp + 0xc) & 0x00020000U) {
            *(u32 *)(mp + 0xc) &= ~0x00020000U;
        } else if (!(*(u16 *)(*(u8 **)(mp + 0x1c4)) & 2U)) {
            f32 x = *(f32 *)(mp + 0x5c);
            f32 y = *(f32 *)(mp + 0x60);
            f32 z = *(f32 *)(mp + 0x64);
            func_800a8c70(func_800a8a80(0, x, y, z, 1.0f));
        }
    } else if (*(u16 *)(mp + 0x2c) != 2) {
        lbl_805ae044 = 0xd;
    } else {
        if (lbl_805ae044++ > 0xc) {
            f32 x = *(f32 *)(mp + 0x5c);
            f32 y = *(f32 *)(mp + 0x60);
            f32 z = *(f32 *)(mp + 0x64);
            lbl_805ae044 = 0;
            func_800a8c70(func_800a8a80(0, x, y, z, 1.0f));
        }
    }
}


/* === Added clean functions batch === */
extern s32 func_8012b2c4(s32 a);
extern void marioChgMot(s32 mot);
extern void func_80160914(f32 y);
extern void marioGravityDotProduct(Vec3* in, Vec3* out);
extern s32 marioCheck3d(void);
extern f32 func_80150378(void);
extern void* func_80133478(void);
extern s32 func_80146448(void);

void func_80131520(void);
s32 func_80132c98(u8* a, u8* b);
void func_80133a34(void);
void func_801360b8(void);
s32 func_8013e114(u8* a, u8* b);

void func_80131520(void) {
    u8* mp = (u8*)marioGetPtr();
    s32 i;
    *(void**)(mp + 0x1c0) = 0;
    for (i = 0; i < 51; i++) {
        ((void**)(mp + 0x694))[i] = 0;
    }
}

s32 func_80132c98(u8* a, u8* b) {
    u8* mp = (u8*)marioGetPtr();
    u32 b4 = *(u32*)(b + 4);
    if ((b4 & *(u32*)(a + 4)) & 0x60000000U) {
        return 0;
    }
    if (b4 & 0x200U) {
        return 0;
    }
    if (b4 & 0x00080000U) {
        return 0;
    }
    if (b4 & 0x80000000U) {
        u8* obj = *(u8**)(b + 0x100);
        if (*(u32*)(obj + 4) & 0x200U) {
            return 0;
        }
        if (*(u32*)(obj + 0) & 0x00060000U) {
            return 0;
        }
        if ((*(u32*)(mp + 0) & 0x02000000U) && !(*(u32*)(obj + 0) & 0x800U)) {
            return 0;
        }
    }
    {
        s32 ret = 0;
        if ((b4 & 0x9fffffffU) & *(u32*)(a + 4)) {
            if (b4 & *(u32*)(a + 8)) {
                ret = 1;
            }
        }
        return ret;
    }
}

void func_80133a34(void) {
    u8* mp = (u8*)marioGetPtr();
    *(void**)(mp + 0x1d8) = func_80133478();
    if (!(*(u32*)(mp + 0) & 0x00010000U)) {
        Vec3 hitPos;
        f32 f1, f2;
        void* hit = (void*)func_80134dd8(&hitPos, &f1, &f2, 0.1f, *(f32*)(mp + 0xce0));
        if (hit != 0) {
            f32 d1 = PSVECDotProduct((Vec3*)(mp + 0x1370), &hitPos);
            f32 d2 = PSVECDotProduct((Vec3*)(mp + 0x1370), (Vec3*)(mp + 0x5c));
            f32 diff = d2 - d1;
            if (diff < 0.0f && diff >= -10.0f) {
                u16 mot;
                *(void**)(mp + 0x1c4) = hit;
                *(f32*)(mp + 0x5c) = hitPos.x;
                *(f32*)(mp + 0x60) = hitPos.y;
                *(f32*)(mp + 0x64) = hitPos.z;
                *(u32*)(mp + 0) &= ~0xc0U;
                *(f32*)(mp + 0x50) = 0.0f;
                *(f32*)(mp + 0x54) = 0.0f;
                mot = *(u16*)(mp + 0x2c);
                if ((u16)(mot + 0xfff2) > 1) {
                    if (func_80146448() == 0) {
                        marioChgMot(0);
                    }
                }
            }
        }
    }
}

void func_801360b8(void) {
    u8* mp = (u8*)marioGetPtr();
    if (*(u16*)(mp + 0x2c) == 0x15) {
        return;
    }
    if (func_8012b2c4(0) != 2) {
        return;
    }
    if (*(void**)(mp + 0x1c0) != 0 && (hitGetAttr(*(void**)(mp + 0x1c0)) & 4U)) {
        if (*(f32*)(mp + 0x220) < 0.5f * *(f32*)(mp + 0x194)) {
            f32 y = *(f32*)(mp + 0x60);
            marioChgMot(0x15);
            func_80160914(y);
        }
    }
    if (*(void**)(mp + 0x1d0) != 0 && (hitGetAttr(*(void**)(mp + 0x1d0)) & 4U)) {
        f32 y = *(f32*)(mp + 0x60);
        marioChgMot(0x15);
        func_80160914(y);
    }
    if (*(void**)(mp + 0x1d4) != 0 && (hitGetAttr(*(void**)(mp + 0x1d4)) & 4U)) {
        f32 y = *(f32*)(mp + 0x60);
        marioChgMot(0x15);
        func_80160914(y);
    }
}

s32 func_8013cf9c(void* unused, void* hit_v) {
    u8* hit = (u8*)hit_v;
    u8* mp = (u8*)marioGetPtr();
    u32 attr = hitGetAttr(hit);
    (void)unused;
    if (attr & 0x20000000U) {
        return 0;
    }
    if (attr & 0x00080000U) {
        return 0;
    }
    if (attr & 0x80000000U) {
        u8* obj = *(u8**)(hit + 0x100);
        u32 f4 = *(u32*)(obj + 4);
        if (f4 & 0x200U) {
            return 0;
        }
        if ((*(u32*)(mp + 0) & 0x02000000U) && !(*(u32*)(obj + 0) & 0x800U)) {
            return 0;
        }
        if ((u32)(obj == 0 ? 0 : !(f4 & 1U)) == 1U) {
            return 1;
        }
        return (s32)((attr >> 27) & 1U);
    } else {
        if (attr & 0x400U) {
            return 1;
        }
    }
    return 1;
}

s32 func_8013e114(u8* a, u8* b) {
    u8* mp = (u8*)marioGetPtr();
    u32 fb = *(u32*)(b + 4);
    if ((fb & 0x60000000U) & *(u32*)(a + 4)) {
        return 0;
    }
    if (fb & 0x00080000U) {
        return 0;
    }
    if (fb & 0x200U) {
        return 0;
    }
    if (fb & 1U) {
        return 0;
    }
    if (!(fb & 0x80000000U)) {
        return 1;
    }
    {
        u8* obj = *(u8**)(b + 0x100);
        u32 f0;
        if (*(u32*)(obj + 4) & 0x200U) {
            return 0;
        }
        f0 = *(u32*)(obj + 0);
        if (f0 & 0x00060100U) {
            return 0;
        }
        if ((*(u32*)(mp + 0) & 0x02000000U) && !(f0 & 0x800U)) {
            return 0;
        }
    }
    return 1;
}

void func_80142e24(void* mp_v, void* pos_v) {
    u8* mp = (u8*)mp_v;
    Vec3* pos = (Vec3*)pos_v;
    Vec3 a;
    Vec3 b;
    *(u32*)(mp + 0xc) |= 0x10000U;
    marioChgMotSub(0x1b, 1);
    *(u32*)(mp + 0) |= 0x80U;
    *(void**)(mp + 0x1c8) = *(void**)(mp + 0x1c4);
    *(void**)(mp + 0x1c4) = 0;
    marioGravityDotProduct((Vec3*)(mp + 0x5c), &a);
    marioGravityDotProduct(pos, &b);
    if (marioCheck3d() == 0) {
        if (a.x == b.x) {
            *(f32*)(mp + 0x178) = func_80150378();
        } else {
            *(f32*)(mp + 0x178) = angleABf(b.x, 0.0f, a.x, 0.0f);
        }
    } else {
        if (a.x == b.x && a.z == b.z) {
            *(f32*)(mp + 0x178) = func_80150378();
        } else {
            *(f32*)(mp + 0x178) = angleABf(b.x, b.z, a.x, a.z);
        }
    }
    *(f32*)(mp + 0x3cc) = 0.0f;
    *(f32*)(mp + 0x3d0) = 0.0f;
}


extern s32 func_80171e10(void);
extern u8 * gp;
extern f32 func_801440f4(void);
extern f32 func_80144908(f32 a, f32 b, f32 c, f32 d, f32 e);

f32 func_80131b0c(void);
void * func_80133478(void);
void func_8014239c(void);
void func_80142ccc(void);
void func_80131d88(void);

f32 func_80131b0c(void) {
    u8 * mp;
    s32 type;
    marioGetPtr();
    mp = (u8 *)marioGetPtr();
    if (*(s8 *)(mp + 0x38) != 2) {
        type = 1;
    } else if (*(u32 *)mp & 0x40000000U) {
        type = 3;
    } else {
        type = (func_80131d28() != 0) ? 1 : 2;
    }
    if (type > 1) {
        f32 base = 16.0f + __fabsf(-18.0f);
        u8 * mp3 = (u8 *)marioGetPtr();
        f32 w = (*(u32 *)(mp3 + 4) & 0x4000U) ? *(f32 *)(mp3 + 0x194) : (*(f32 *)(mp3 + 0x194) * *(f32 *)(mp3 + 0xbc));
        w = 0.5f * w;
        return base + w;
    } else {
        u8 * mp3 = (u8 *)marioGetPtr();
        f32 r = *(f32 *)(mp3 + 0x19c);
        if (*(u32 *)mp3 & 0x02000000U) {
            r = 0.4f * r;
        }
        return r;
    }
}

s32 func_80132d7c(void * a_v, void * b_v) {
    u8 * a = (u8 *)a_v;
    u8 * b = (u8 *)b_v;
    u8 * mp = (u8 *)marioGetPtr();
    u32 attrB = *(u32 *)(b + 4);
    u32 attrA = *(u32 *)(a + 4);
    if ((attrB & 0x60000000U) & attrA) {
        return 0;
    }
    if (attrB & 0x00080000U) {
        return 0;
    }
    if (attrB & 0x00000200U) {
        return 0;
    }
    if (attrB & 1U) {
        return 0;
    }
    if (!(attrB & 0x80000000U)) {
        return 1;
    }
    {
        u32 flags = *(u32 *)mp;
        if (flags & 0x40000000U) {
            if (__fabsf(*(f32 *)(mp + 0x5c) - *(f32 *)(b + 0xf0)) > 300.0f) {
                return 0;
            }
        } else {
            if (__fabsf(*(f32 *)(mp + 0x5c) - *(f32 *)(b + 0xf0)) > 150.0f) {
                return 0;
            }
        }
        {
            u8 * mapObj = *(u8 **)(b + 0x100);
            if (*(u32 *)(mapObj + 4) & 0x200U) {
                return 0;
            }
            if (*(u32 *)mapObj & 0x00060100U) {
                return 0;
            }
            if ((flags & 0x02000000U) && !(*(u32 *)mapObj & 0x800U)) {
                return 0;
            }
        }
    }
    return 1;
}

static inline f32 getH_133478(void) {
    u8 * mp2 = (u8 *)marioGetPtr();
    f32 h = *(f32 *)(mp2 + 0x198);
    if (*(u32 *)(mp2 + 4) & 0x4000U) {
        return h;
    }
    return h * *(f32 *)(mp2 + 0xc0);
}
void * func_80133478(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 h = getH_133478();
    f32 dist;
    Vec3 start, dir, hitPos, hitNorm;
    void * hit;
    dist = 2000.0f;
    PSVECScale((Vec3 *)(mp + 0x1370), &start, h);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(&start, (Vec3 *)(mp + 0x5c), &start);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(&start, (Vec3 *)(mp + 0x68), &start);
    PSVECScale((Vec3 *)(mp + 0x1370), &dir, -1.0f);
    hit = (void *)func_80133000(&start, &dir, &hitPos, &hitNorm, &dist);
    if (hit != NULL && ((*(u32 *)mp & 0x00010000U) || func_80171e10() == 1)) {
        if (dist < h) {
            if (*(void **)(mp + 0x214) == NULL) {
                *(void **)(mp + 0x214) = hit;
            }
        } else if (*(void **)(mp + 0x214) == hit) {
            *(void **)(mp + 0x208) = hit;
            *(void **)(mp + 0x214) = NULL;
        } else {
            *(void **)(mp + 0x208) = NULL;
            *(void **)(mp + 0x214) = NULL;
        }
    } else {
        *(void **)(mp + 0x208) = NULL;
        *(void **)(mp + 0x214) = NULL;
    }
    return hit;
}

void func_8014239c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * hitObj = *(u8 **)(mp + 0x1c4);
    if (hitObj == NULL) {
        return;
    }
    if (*(u32 *)(mp + 0xc) & 0x00020000U) {
        *(u32 *)(mp + 0xc) &= ~0x00020000U;
        return;
    }
    if (*(u16 *)hitObj & 2U) {
        return;
    }
    if (hitGetAttr(hitObj) & 0x100U) {
        u8 * mp2 = (u8 *)marioGetPtr();
        u16 mot = *(u16 *)(mp2 + 0x2c);
        if (mot == 2 || mot == 1 || (s32)mot == 0) {
            if (mot == 1 || mot == 2) {
                if (*(u32 *)(gp + 0x14) % 20 == 0) {
                    func_800a8c70(func_800a8a80(1, *(f32 *)(mp2 + 0x5c), *(f32 *)(mp2 + 0x60), *(f32 *)(mp2 + 0x64), 1.0f));
                }
            }
        }
    } else {
        void * eff = func_800bb3f0(*(s8 *)(mp + 0x38), 0.0f, 0.0f, 0.0f, 1.0f);
        func_800bb520(eff);
        if (*(u32 *)mp & 0x02000000U) {
            func_800bb6f0(eff, 0.6f);
        }
        if (*(u32 *)(mp + 4) & 0x4000U) {
            func_800bb6f0(eff, 0.35f);
        }
    }
}

void func_80142ccc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 term;
    f32 v0, g;
    *(u32 *)(mp + 0xc) |= 0x10000U;
    marioChgMotSub(3, 1);
    *(u32 *)mp |= 0x80U;
    v0 = 7.0f;
    g = -0.7f;
    *(void **)(mp + 0x1c8) = *(void **)(mp + 0x1c4);
    *(void **)(mp + 0x1c4) = NULL;
    if (*(u32 *)mp & 0x02000000U) {
        v0 *= 0.48f;
        g *= 0.48f;
    }
    mp = (u8 *)marioGetPtr();
    if (v0 > 0.0f) {
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = 0.0f;
        *(f32 *)(mp + 0xcec) = 0.0f;
        *(f32 *)(mp + 0xd00) = 0.0f;
        *(f32 *)(mp + 0xcf0) = 0.0f;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_8014465c(v0, g, 0.0f, 0.0f);
    } else {
        term = func_801440f4();
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = 0.0f;
        *(f32 *)(mp + 0xcec) = 0.0f;
        *(f32 *)(mp + 0xd00) = 0.0f;
        *(f32 *)(mp + 0xcf0) = 0.0f;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_80144908(v0, g, 0.0f, 0.0f, term);
        *(f32 *)(mp + 0xd04) = term;
    }
}

void func_80131d88(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 instant = 0;
    u32 flags0;
    f32 step;
    u32 flags4;
    if (*(u16 *)(mp + 0x2c) == 0x47 || *(u16 *)(mp + 0x2c) == 0x48) {
        instant = 1;
    }
    flags0 = *(u32 *)mp;
    step = 1.0f;
    if (flags0 & 0x40000000U) {
        step = 10.0f;
    }
    flags4 = *(u32 *)(mp + 4);
    if (flags4 & 0x4000U) {
        *(f32 *)(mp + 0x1a4) = *(f32 *)(mp + 0x194);
    } else if (flags4 & 0x00800000U) {
        f32 target;
        if (*(s8 *)(mp + 0x38) == 2) {
            target = *(f32 *)(mp + 0x194);
        } else {
            target = 36.0f;
            if (*(f32 *)(mp + 0xbc) < 1.0f) {
                target = *(f32 *)(mp + 0x194);
            }
            if (flags0 & 0x02000000U) {
                target = 0.4f * target;
            }
        }
        target *= *(f32 *)(mp + 0xbc);
        if (instant == 0) {
            *(f32 *)(mp + 0x1a4) += step;
            if (!(*(f32 *)(mp + 0x1a4) > target)) {
                return;
            }
        }
        *(f32 *)(mp + 0x1a4) = target;
    } else if (!(flags0 & 0x00100000U)) {
        f32 target = *(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc);
        if (instant == 0) {
            *(f32 *)(mp + 0x1a4) += step;
            if (!(*(f32 *)(mp + 0x1a4) > target)) {
                return;
            }
        }
        *(f32 *)(mp + 0x1a4) = target;
    } else {
        f32 target = 6.0f;
        if (*(f32 *)(mp + 0x1a4) > target) {
            *(f32 *)(mp + 0x1a4) -= step;
            if (*(f32 *)(mp + 0x1a4) < target) {
                *(f32 *)(mp + 0x1a4) = target;
            }
        }
        if (*(f32 *)(mp + 0x1a4) < target) {
            *(f32 *)(mp + 0x1a4) += step;
            if (*(f32 *)(mp + 0x1a4) > target) {
                *(f32 *)(mp + 0x1a4) = target;
            }
        }
    }
}

extern void marioApplyGravity(const void *, void *);
extern s32 func_80071f44(void *, s32, void *, s32, f32, f32, f32, f32);
extern s32 lbl_805ae904;
extern f64 sin(f64);
extern f64 cos(f64);
extern void func_80096720(s32, f32, f32, f32, f32);
extern s32 lbl_805ae04c;
extern void * func_800ba858(s32, f32, f32, f32, f32);
extern void func_800ba9d0(void *);
extern void func_800babf4(void *, f32);
extern s32 func_80173834(void);
extern void * func_80137974(Vec3 *, f32 *, s32 *, f32);
extern f32 func_8015051c(f32);
extern void sincosf(f32, f32 *, f32 *);
extern void * hitCheckVecFilter(void *, s32 (*)(u8 *, u8 *));

void * func_80134c64(Vec3 * outPos, f32 * outDist, f32 * outAngle, f32 offset);
void func_80141bf8(u8 * work);
void func_8014263c(void);
void func_801429fc(void);
f32 func_80136fac(s32 * outFlag, f32 * outDist);
void * func_801402c8(u8 * work, Vec3 * outPos, f32 extra, f32 maxH);

static inline f32 mario_hit_get_height(void) {
    u8 * m = (u8 *)marioGetPtr();
    f32 h = *(f32 *)(m + 0x198);
    if (*(u32 *)(m + 4) & 0x4000U) {
        return h;
    }
    return h * *(f32 *)(m + 0xc0);
}

void * func_80134c64(Vec3 * outPos, f32 * outDist, f32 * outAngle, f32 offset) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 dist;
    Vec3 v2, v3, hitPos, hitNorm, g1, g2, v1;
    void * hit;
    dist = 1.0f + (mario_hit_get_height() + __fabsf(offset));
    PSVECScale(mp + 0x1370, &v1, mario_hit_get_height() + __fabsf(offset));
    PSVECAdd(mp + 0x5c, &v1, &v2);
    PSVECAdd(&v2, mp + 0x68, &v2);
    PSVECScale(mp + 0x1370, &v3, -1.0f);
    hit = (void *)func_80133000(&v2, &v3, &hitPos, &hitNorm, &dist);
    if (hit != NULL && (hitGetAttr(hit) & 4U)) {
        marioGravityDotProduct((Vec3 *)(mp + 0x5c), &g1);
        marioGravityDotProduct(&hitPos, &g2);
        *outAngle = angleABf(g1.x, g1.z, g2.x, g2.z);
        g1.y = g2.y;
        marioApplyGravity(&g1, outPos);
        *outDist = dist;
        return hit;
    }
    return NULL;
}

void func_80141bf8(u8 * work) {
    struct LocalMpHits { u8 pad[0xc44]; void * hits[30]; s32 hitCount; };
    struct LocalMpHits * mp = (struct LocalMpHits *)marioGetPtr();
    Vec3 v2, v1;
    void * cb;
    void * hits[30];
    s32 isZero, n, i;
    PSVECScale((u8 *)mp + 0x1370, &v1, 12.5f);
    PSVECAdd(work + 0x34, &v1, &v2);
    isZero = (*(s16 *)(work + 2) == 0);
    cb = (*(u16 *)work & 0x800U) ? (void *)func_80141b98 : (void *)func_80141afc;
    n = func_80071f44(cb, isZero, hits, 30, v2.x, v2.y, v2.z, *(f32 *)(work + 0x28));
    for (i = 0; i < n; i++) {
        mp->hits[i] = hits[i];
    }
    mp->hitCount = n;
}

void func_8014263c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot;
    if (*(u32 *)(mp + 4) & 0x200U) {
        lbl_805ae904 = 0;
    }
    mot = *(u16 *)(mp + 0x2c);
    if (mot == 1 || mot == 2 || mot == 0x45) {
        if (lbl_805ae904 > 0x5a) {
            lbl_805ae904 = 0x97;
        }
    }
    if (lbl_805ae904++ > 0x96) {
        f32 x, y, z, s;
        s8 ch;
        lbl_805ae904 = 0;
        x = *(f32 *)(mp + 0x5c);
        y = *(f32 *)(mp + 0x60) + 0.7f * func_801318bc();
        z = *(f32 *)(mp + 0x64);
        ch = *(s8 *)(mp + 0x38);
        if (ch == 1 || ch == 3) {
            y = *(f32 *)(mp + 0x60) + 0.9f * func_801318bc();
        } else if (ch == 2) {
            f32 rad = 0.017453292f * (*(f32 *)(mp + 0x180) - 90.0f);
            x = *(f32 *)(mp + 0x5c) + 0.4f * (*(f32 *)(mp + 0x194) * (f32)sin(rad));
            y = *(f32 *)(mp + 0x60) + func_801318bc();
            z = *(f32 *)(mp + 0x64) + 0.4f * (*(f32 *)(mp + 0x194) * (f32)cos(rad));
        }
        s = (*(u32 *)(mp + 4) & 0x4000U) ? 0.5f : 1.0f;
        func_80096720(0, x, y, z, s);
    }
}

void func_801429fc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * m = (u8 *)marioGetPtr();
    s32 sliding;
    if (*(u16 *)(m + 0x2c) != 5) {
        sliding = 0;
    } else if (*(void **)(m + 0x1c4) == NULL) {
        sliding = 0;
    } else {
        sliding = *(f32 *)(m + 0x148) != 0.0f;
    }
    if (*(f32 *)(mp + 0x58) && *(s32 *)(mp + 0x20c) == 0 && *(void **)(mp + 0x1c4) != NULL) {
        if (*(u32 *)(mp + 0xc) & 0x20000U) {
            *(u32 *)(mp + 0xc) &= ~0x20000U;
            return;
        }
        if (*(u16 *)(*(u8 **)(mp + 0x1c4)) & 2U) {
            return;
        }
        {
            void * eff = func_800bb3f0(*(s8 *)(mp + 0x38), 0.0f, 0.0f, 0.0f, 1.0f);
            func_800bb520(eff);
            if (*(u32 *)mp & 0x02000000U) {
                func_800bb6f0(eff, 0.6f);
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                func_800bb6f0(eff, 0.35f);
            }
        }
    } else {
        if (*(u16 *)(mp + 0x2c) != 2 && sliding == 0) {
            lbl_805ae04c = 7;
        } else if (lbl_805ae04c++ > 6) {
            f32 z = 0.0f;
            s8 ch = *(s8 *)(mp + 0x38);
            void * eff;
            f32 one;
            lbl_805ae04c = 0;
            one = 1.0f;
            eff = func_800ba858(ch, z, z, z, one);
            func_800ba9d0(eff);
            if (*(u32 *)mp & 0x02000000U) {
                func_800babf4(eff, 0.6f);
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                func_800babf4(eff, 0.35f);
            }
        }
    }
}

f32 func_80136fac(s32 * outFlag, f32 * outDist) {
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 pos, g1, g2, scaled;
    f32 dist;
    *outFlag = 0;
    *outDist = -1.0f;
    pos = *(Vec3 *)(mp + 0x5c);
    dist = mario_hit_get_height();
    marioGravityDotProduct((Vec3 *)(mp + 0x5c), &g1);
    if (func_80173834() == 0) {
        f32 arg;
        s32 hitFlag;
        f32 extra = 5.0f;
        dist = extra + mario_hit_get_height();
        arg = (func_80171e10() == 1) ? *(f32 *)(mp + 0xce0) : 0.0f;
        *(void **)(mp + 0x1d4) = func_80137974(&pos, &dist, &hitFlag, arg);
    }
    marioGravityDotProduct(&pos, &g2);
    PSVECScale(mp + 0x1364, &scaled, g2.x - g1.x);
    PSVECAdd(mp + 0x5c, &scaled, mp + 0x5c);
    if (*(void **)(mp + 0x1d4) != NULL) {
        *(u32 *)mp |= 0x08000000U;
        g2.y = (g2.y - mario_hit_get_height()) - 0.1f;
        if (*(u16 *)(mp + 0x2c) == 3) {
            marioChgMot(0);
        }
    } else if (dist > 0.0f) {
        *outDist = dist;
        *(u32 *)mp |= 0x08000000U;
    } else {
        *(u32 *)mp &= ~0x08000000U;
    }
    return g2.y;
}

typedef struct {
    u32 unk0;
    u32 mask;
    u32 unk8;
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    u32 unk40;
} MarioHitCheck;

void * func_801402c8(u8 * work, Vec3 * outPos, f32 extra, f32 maxH) {
    f32 h = *(f32 *)(work + 0x74);
    f32 radius = extra + 0.5f * (0.75f * *(f32 *)(work + 0x70));
    f32 s, c;
    Vec3 tmp;
    MarioHitCheck hc;
    void * hit;
    sincosf((*(f32 *)(work + 0x50)) ? *(f32 *)(work + 0x54) : func_8015051c(*(f32 *)(work + 0x58)), &s, &c);
    PSVECScale(work + 0x7c, &tmp, s * radius);
    PSVECAdd(work + 0x14, &tmp, &hc.pos);
    PSVECScale(work + 0x88, &tmp, h);
    PSVECAdd(&hc.pos, &tmp, &hc.pos);
    PSVECScale(work + 0x94, &tmp, c * radius);
    PSVECAdd(&hc.pos, &tmp, &hc.pos);
    PSVECScale(work + 0x88, &hc.dir, -1.0f);
    hc.dist = 0.1f + h;
    hc.mask = (marioCheck3d() == 0) ? 0x20000000U : 0x40000000U;
    hit = hitCheckVecFilter(&hc, func_8013f360);
    if (hit != NULL) {
        f32 d1 = PSVECDotProduct(work + 0x88, work + 0x14);
        f32 d2 = PSVECDotProduct(work + 0x88, &hc.hitPos);
        if (d2 > d1 && (d2 - d1) < maxH) {
            *outPos = hc.hitPos;
            return hit;
        }
    }
    *outPos = *(Vec3 *)(work + 0x14);
    return NULL;
}

extern void * func_80138b38(Vec3 *, f32 *, f32 *, f32 *, f32, f32, f32);
s32 func_8013a9ac(Vec3 *pos, f32 unused_f1, f32 startAng, f32 width, f32 height);
extern f32 reviseAngle(f32);
extern void * func_800710b4(void *, s32, s32 (*)(u8 *, u8 *), f32);
extern void func_8009ee3c(void *);
extern s32 lbl_805ae048;

void func_801384f8(f32 val);
void * func_80140754(u8 * work, Vec3 * outPos, Vec3 * outNorm);
void func_801427d0(void);

void func_801384f8(f32 val) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 w, out1, out2, out3;
    Vec3 pos;
    mp[0x3b] = 0;
    if (*(u32 *)mp & 0x00100000U) {
        w = 0.0f;
    } else {
        u8 * m = (u8 *)marioGetPtr();
        if (*(u32 *)(m + 4) & 0x4000U) {
            w = *(f32 *)(m + 0x194);
        } else {
            w = *(f32 *)(m + 0x194) * *(f32 *)(m + 0xbc);
        }
        if (w > 20.0f) {
            w = 20.0f;
        }
        w *= 0.5f;
    }
    pos = *(Vec3 *)(mp + 0x5c);
    *(void **)(mp + 0x1c0) = func_80138b38(&pos, &out1, &out2, &out3, w, *(f32 *)(mp + 0x178), *(f32 *)(mp + 0x1a4));
    if (*(void **)(mp + 0x1c0) == NULL) {
        f32 ang = func_8015051c(*(f32 *)(mp + 0x180));
        pos = *(Vec3 *)(mp + 0x5c);
        *(void **)(mp + 0x1c0) = func_80138b38(&pos, &out1, &out2, &out3, w, ang, *(f32 *)(mp + 0x1a4));
    }
    if (*(void **)(mp + 0x1c0) != NULL) {
        *(f32 *)(mp + 0x220) = out1;
        *(f32 *)(mp + 0x218) = out2;
        if (hitGetAttr(*(void **)(mp + 0x1c0)) & 0x400U) {
            *(f32 *)(mp + 0x230) = out3;
        }
    }
    if (func_8013810c() != 0) {
        *(void **)(mp + 0x1bc) = *(void **)(mp + 0x1c0);
    }
    pos = *(Vec3 *)(mp + 0x5c);
    func_8013a9ac(&pos, 0.0f, val, *(f32 *)(mp + 0x1a4), mario_hit_get_height());
    *(Vec3 *)(mp + 0x5c) = pos;
}

typedef struct {
    u32 unk0;
    u32 mask;
    u32 unk8;
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    u32 unk40;
    void * hit;
} MarioHitCheckMulti;

void * func_80140754(u8 * work, Vec3 * outPos, Vec3 * outNorm) {
    u32 mask;
    s32 i;
    f32 s, c;
    Vec3 dir, tmp;
    MarioHitCheckMulti hc[4];
    marioGetPtr();
    if (marioCheck3d() == 0) {
        mask = 0x20000000U;
    } else {
        mask = 0x40000000U;
    }
    sincosf(reviseAngle(180.0f + *(f32 *)(work + 0x54)), &s, &c);
    PSVECScale(work + 0x7c, &dir, s);
    PSVECScale(work + 0x94, &tmp, c);
    PSVECAdd(&dir, &tmp, &dir);
    for (i = 0; i < 2; i++) {
        switch (i) {
            case 0:
                PSVECScale(work + 0x88, &tmp, -1.0f);
                PSVECAdd(work + 0x14, &tmp, &hc[i].pos);
                break;
            case 1:
                PSVECScale(work + 0x88, &tmp, -5.0f);
                PSVECAdd(work + 0x14, &tmp, &hc[i].pos);
                break;
        }
        hc[i].dir = dir;
        hc[i].dist = 5.0f + *(f32 *)(work + 0x70);
        hc[i].mask = mask;
    }
    func_800710b4(hc, 2, func_8013f360, 10.0f);
    for (i = 0; i < 2; i++) {
        if (hc[i].hit != NULL) {
            *outPos = hc[i].hitPos;
            *outNorm = hc[i].hitNorm;
            return hc[i].hit;
        }
    }
    return NULL;
}

void func_801427d0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * m = (u8 *)marioGetPtr();
    s32 sliding;
    if (*(u16 *)(m + 0x2c) != 5) {
        sliding = 0;
    } else if (*(void **)(m + 0x1c4) == NULL) {
        sliding = 0;
    } else {
        sliding = 0.0f != *(f32 *)(m + 0x148);
    }
    if (*(f32 *)(mp + 0x58) && *(s32 *)(mp + 0x20c) == 0 && *(void **)(mp + 0x1c4) != NULL) {
        if (*(u32 *)(mp + 0xc) & 0x20000U) {
            *(u32 *)(mp + 0xc) &= ~0x20000U;
            return;
        }
        if (*(u16 *)(*(u8 **)(mp + 0x1c4)) & 2U) {
            return;
        }
        {
            f32 x = *(f32 *)(mp + 0x5c);
            f32 y = *(f32 *)(mp + 0x60);
            f32 z = *(f32 *)(mp + 0x64);
            void * eff = func_8009ecc8(1, x, y, z);
            func_8009ee04(eff);
            if (*(u32 *)mp & 0x02000000U) {
                func_8009ee5c(eff, 0.6f);
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                func_8009ee5c(eff, 0.35f);
            }
            eff = func_8009ecc8(1, x, y, z);
            func_8009ee04(eff);
            func_8009ee3c(eff);
            if (*(u32 *)mp & 0x02000000U) {
                func_8009ee5c(eff, 0.6f);
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                func_8009ee5c(eff, 0.35f);
            }
        }
    } else {
        if (*(u16 *)(mp + 0x2c) != 2 && sliding == 0) {
            lbl_805ae048 = 7;
        } else if (lbl_805ae048++ > 6) {
            void * eff;
            f32 x = *(f32 *)(mp + 0x5c);
            f32 y = *(f32 *)(mp + 0x60);
            f32 z = *(f32 *)(mp + 0x64);
            lbl_805ae048 = 0;
            eff = func_8009ecc8(1, x, y, z);
            func_8009ee04(eff);
            if (*(u32 *)mp & 0x02000000U) {
                func_8009ee5c(eff, 0.6f);
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                func_8009ee5c(eff, 0.35f);
            }
        }
    }
}



void *func_8013f7e8(u8 *work, Vec3 *outPos, Vec3 *outNorm);
void *func_80140fa8(Vec3 *pos, s32 is3d, s32 flag, f32 width, f32 downDist, f32 upDist);
void *func_8013f020(void *unused, Vec3 *pos, f32 dist, f32 angle);
void func_8013d938(void);
void func_8013d10c(void);
extern s32 camCheck3d(s32 id);
extern f32 PSVecMag(const Vec3 *v);
extern f32 func_8015122c(void);
extern void *func_8013dc60(Vec3 *pos, f32 *outDist, Vec3 *outPos, s32 flag, s32 unused, f32 h, f32 w);
extern void *func_8013d408(Vec3 *pos, f32 *outDist, Vec3 *outPos, s32 flag, s32 unused, f32 h, f32 w);
extern s32 func_80176a10(void);
extern s32 marioCtrlOnChk(void);
extern s32 marioChkKey(void);

void *func_8013f7e8(u8 *work, Vec3 *outPos, Vec3 *outNorm) {
    f32 bestDist, dist, bestDot, halfW, halfH, s, c, step, baseDot;
    u32 flags, mask;
    s32 cnt, i;
    void *bestHit;
    Vec3 basePos, downDir, sideDir, bestNorm, tmp;
    f32 offsets[16];
    MarioHitCheckMulti hc[16];
    marioGetPtr();
    halfW = 0.5f * (0.75f * *(f32 *)(work + 0x70));
    flags = *(u32 *)work;
    halfH = 0.5f * *(f32 *)(work + 0x74);
    if (flags & 0x40U) {
        f32 spd = *(f32 *)(work + 0x50) * *(f32 *)(work + 0x68);
        if (spd > -1.0f) {
            dist = 1.0f + halfH;
        } else {
            dist = halfH + __fabsf(spd);
        }
    } else {
        dist = halfH + ((flags & 0x10U) ? __fabsf(*(f32 *)(work + 0xf0)) : 10.0f);
    }
    PSVECScale(work + 0x88, &tmp, halfH);
    PSVECAdd(work + 0x14, &tmp, &basePos);
    PSVECScale(work + 0x88, &downDir, -1.0f);
    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
    sincosf(*(f32 *)(work + 0x54), &s, &c);
    PSVECScale(work + 0x7c, &sideDir, s);
    PSVECScale(work + 0x94, &tmp, c);
    PSVECAdd(&sideDir, &tmp, &sideDir);
    offsets[0] = 0.0f;
    cnt = 1;
    for (step = 25.0f; step < halfW; step += 25.0f) {
        offsets[cnt] = step;
        offsets[cnt + 1] = -step;
        cnt += 2;
    }
    offsets[cnt] = halfW;
    offsets[cnt + 1] = -halfW;
    for (i = 0; i < cnt + 2; i++) {
        PSVECScale(&sideDir, &tmp, offsets[i]);
        PSVECAdd(&basePos, &tmp, &hc[i].pos);
        hc[i].dir = downDir;
        hc[i].dist = dist;
        hc[i].mask = mask;
    }
    func_800710b4(hc, cnt + 2, func_8013f360, halfW);
    baseDot = PSVECDotProduct(work + 0x88, work + 0x14);
    bestDist = 10000.0f;
    bestHit = NULL;
    for (i = 0; i < cnt + 2; i++) {
        if (hc[i].hit != NULL) {
            f32 d = PSVECDotProduct(work + 0x88, &hc[i].hitPos);
            s32 ok = 0;
            if (*(u32 *)work & 0x10U) {
                if (__fabsf(baseDot - d) < __fabsf(*(f32 *)(work + 0xf0))) {
                    ok = 1;
                }
            } else {
                if (__fabsf(baseDot - d) < 10.0f) {
                    ok = 1;
                }
            }
            if (ok && bestDist > hc[i].dist) {
                bestDot = d;
                bestDist = hc[i].dist;
                bestNorm = hc[i].hitNorm;
                bestHit = hc[i].hit;
            }
        }
    }
    if (bestHit != NULL) {
        PSVECScale(work + 0x88, &tmp, bestDot - baseDot);
        PSVECAdd(outPos, &tmp, outPos);
        *outNorm = bestNorm;
        return bestHit;
    }
    return NULL;
}

void *func_80140fa8(Vec3 *pos, s32 is3d, s32 flag, f32 width, f32 downDist, f32 upDist) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 up = 5.0f + __fabsf(upDist);
    f32 down = __fabsf(downDist) + 0.01f;
    f32 halfW = 0.375f * width;
    u32 mask;
    f32 totalDist;
    s32 i, j;
    f32 bestY, bestDist;
    void *bestHit;
    Vec3 downDir, basePos, gPos, gHit, tmp;
    MarioHitCheckMulti hc[8];
    PSVECScale(mp + 0x1370, &tmp, up);
    PSVECAdd(pos, &tmp, &basePos);
    PSVECScale(mp + 0x1370, &downDir, -1.0f);
    mask = (is3d == 1) ? 0x40000000U : 0x20000000U;
    totalDist = up + down;
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            hc[i].pos = basePos;
            break;
        case 1:
            PSVECScale(mp + 0x1364, &tmp, halfW);
            PSVECAdd(&basePos, &tmp, &hc[i].pos);
            break;
        case 2:
            PSVECScale(mp + 0x1364, &tmp, -halfW);
            PSVECAdd(&basePos, &tmp, &hc[i].pos);
            break;
        case 3:
            PSVECScale(mp + 0x137c, &tmp, halfW);
            PSVECAdd(&basePos, &tmp, &hc[i].pos);
            break;
        case 4:
            PSVECScale(mp + 0x137c, &tmp, -halfW);
            PSVECAdd(&basePos, &tmp, &hc[i].pos);
            break;
        }
        hc[i].dir = downDir;
        hc[i].dist = totalDist;
        hc[i].unk40 = 0;
        hc[i].mask = mask;
    }
    marioGravityDotProduct(pos, &gPos);
    func_800710b4(hc, i, flag ? func_80140f40 : func_80140e70, width);
    bestY = gPos.y;
    bestDist = 10000.0f;
    bestHit = NULL;
    for (j = 0; j < i; j++) {
        void *hit = hc[j].hit;
        if (hit != NULL) {
            marioGravityDotProduct(&hc[j].hitPos, &gHit);
            if (gHit.y < gPos.y && __fabsf(gHit.y - gPos.y) >= 2.0f) {
                if (__fabsf(gHit.y - gPos.y) <= __fabsf(upDist) && hc[j].dist < bestDist) {
                    bestY = gHit.y;
                    bestHit = hit;
                    bestDist = hc[j].dist;
                }
            } else {
                if (__fabsf(gHit.y - gPos.y) <= 11.0f && hc[j].dist < bestDist) {
                    bestY = gHit.y;
                    bestHit = hit;
                    bestDist = hc[j].dist;
                }
            }
        }
    }
    if (bestHit != NULL) {
        Vec3 v;
        v.x = gPos.x;
        v.z = gPos.z;
        v.y = bestY;
        marioApplyGravity(&v, pos);
    }
    return bestHit;
}

void *func_8013f020(void *unused, Vec3 *pos, f32 dist, f32 angle) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 s, c, checkDist;
    MarioHitCheck hc;
    void *hit;
    (void)unused;
    sincosf(angle, &s, &c);
    checkDist = 10.0f + dist;
    {
        Vec3 start;
        Vec3 dir = {0.0f, 0.0f, 0.0f};
        start.x = pos->x;
    start.y = 8.0f + pos->y;
    start.z = pos->z;
    dir.x = s;
    dir.z = c;
    hc.pos = start;
    hc.dir = dir;
        hc.dist = checkDist;
    }
    hc.mask = camCheck3d(*(s32 *)(mp + 0x120)) ? 0x40000000U : 0x20000000U;
    hit = hitCheckVecFilter(&hc, func_8013e530);
    if (hit != NULL) {
        f32 dx = s * dist;
        f32 dz = c * dist;
        f32 dot = dx * hc.hitNorm.x + dz * hc.hitNorm.z;
        f32 slideX = 0.5f * (dx - dot * hc.hitNorm.x);
        f32 slideZ = 0.5f * (dz - dot * hc.hitNorm.z);
        f32 origDist = hc.dist;
        Vec3 slide = {0.0f, 0.0f, 0.0f};
        slide.x = slideX;
        slide.z = slideZ;
        hc.dir = slide;
        hc.dist = 1.0f + PSVecMag(&hc.dir);
        if (hc.dist != 0.0f) {
            PSVECNormalize(&hc.dir, &hc.dir);
            if (hitCheckVecFilter(&hc, func_8013e530) == NULL) {
                if (origDist > 10.0f) {
                    f32 rem = origDist - 10.0f;
                    slideX += s * rem;
                    slideZ += c * rem;
                }
                pos->x += slideX;
                pos->z += slideZ;
            }
        }
        return hit;
    } else {
        f32 s2, c2;
        sincosf(45.0f + angle, &s2, &c2);
        {
            Vec3 d2 = {0.0f, 0.0f, 0.0f};
            Vec3 p2;
            p2.x = pos->x;
            p2.y = 8.0f + pos->y;
            p2.z = pos->z;
            d2.x = s2;
            d2.z = c2;
            hc.pos = p2;
            hc.dir = d2;
            hc.dist = checkDist;
            if (hitCheckVecFilter(&hc, func_8013e530) != NULL) {
                sincosf(angle - 45.0f, &s2, &c2);
                {
                    Vec3 d3 = {0.0f, 0.0f, 0.0f};
                    Vec3 p3;
                    p3.x = pos->x;
                    p3.y = 8.0f + pos->y;
                    p3.z = pos->z;
                    d3.x = s2;
                    d3.z = c2;
                    hc.pos = p3;
                    hc.dir = d3;
                    hc.dist = checkDist;
                    if (hitCheckVecFilter(&hc, func_8013e530) != NULL) {
                        return NULL;
                    }
                }
            }
        }
        pos->x += dist * s;
        pos->z += dist * c;
        return NULL;
    }
}

void func_8013d938(void) {
    u8 *mp = (u8 *)marioGetPtr();
    void *hit;
    u32 attr;
    u32 bit;
    s32 flag;
    f32 w, h, dist;
    Vec3 pos;
    *(void **)(mp + 0x1f4) = NULL;
    if (*(u16 *)(mp + 0x2c) == 0xd || marioCheck3d() == 1 || !marioChkKey() || !marioCtrlOnChk()) return;
    if (*(u32 *)mp & 0x40000000U) return;
    if (*(u32 *)(mp + 4) & 0x00800000U) return;
    if (*(s32 *)(mp + 0x3a4) != 0) return;
    switch (*(u16 *)(mp + 0x2c)) {
    case 3:
    case 0xa:
        if (func_8015122c() > 60.0f) {
            flag = 1;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 0x12:
    case 0x45:
    case 0x46:
        flag = 0;
        break;
    default:
        return;
    }
    if (*(u16 *)(mp + 0x2c) != 0x46 && func_8015122c() < -60.0f) {
        flag = 1;
    }
    if ((s32)*(u8 *)(mp + 0x38) != 2) {
        pos = *(Vec3 *)(mp + 0x5c);
        {
            u8 *m = (u8 *)marioGetPtr();
            w = (*(u32 *)(m + 4) & 0x4000U) ? *(f32 *)(m + 0x194) : (*(f32 *)(m + 0x194) * *(f32 *)(m + 0xbc));
        }
    } else {
        u8 *m = (u8 *)marioGetPtr();
        s32 sp;
        if (*(u32 *)m & 0x40000000U) sp = 1;
        else if (*(u32 *)(m + 4) & 0x4000U) sp = 1;
        else if (*(u16 *)(m + 0x2c) == 0x27) sp = 1;
        else sp = (*(u32 *)m & 0x00100000U) != 0;
        if (sp) {
            pos = *(Vec3 *)(mp + 0x5c);
            {
                u8 *m2 = (u8 *)marioGetPtr();
                w = (*(u32 *)(m2 + 4) & 0x4000U) ? *(f32 *)(m2 + 0x194) : (*(f32 *)(m2 + 0x194) * *(f32 *)(m2 + 0xbc));
            }
        } else {
            f32 s, c;
            Vec3 tmp;
            w = 30.0f;
            sincosf(func_8015051c(*(f32 *)(mp + 0x184)), &s, &c);
            PSVECScale(mp + 0x1364, &tmp, (0.5f * w) * s);
            PSVECAdd(mp + 0x5c, &tmp, &pos);
        }
    }
    h = mario_hit_get_height();
    {
        hit = func_8013dc60(&pos, &dist, (Vec3 *)(mp + 0x228), flag, 0, h, w);
        *(void **)(mp + 0x1f4) = hit;
        if (hit != NULL) {
            attr = hitGetAttr(hit);
            bit = attr & 0x400U;
            if (bit) {
                void *other = *(void **)(mp + 0x1f8);
                if (other == NULL || !(hitGetAttr(other) & 0x400U)) {
                    *(f32 *)(mp + 0x230) = dist;
                }
            }
            if (*(u32 *)(mp + 8) & 0x01000000U) {
                if (!(attr & 0x10U)) {
                    *(void **)(mp + 0x1f4) = NULL;
                }
            } else if (!bit) {
                u16 mot = *(u16 *)(mp + 0x2c);
                if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
                    *(void **)(mp + 0x1f4) = NULL;
                }
            }
        }
    }
}

void func_8013d10c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 flag;
    f32 w, h, dist;
    Vec3 pos;
    *(void **)(mp + 0x1f8) = NULL;
    if (*(u16 *)(mp + 0x2c) == 0xd || marioCheck3d() == 1 || !marioChkKey() || !marioCtrlOnChk()) return;
    if (*(s32 *)(mp + 0x3a4) != 0) return;
    if (*(u32 *)mp & 0x40000000U) return;
    if ((*(u32 *)(mp + 8) & 0x01000000U) && !(*(u32 *)mp & 0x00100000U)) return;
    if (func_80176a10()) return;
    flag = 0;
    switch (*(u16 *)(mp + 0x2c)) {
    case 3:
    case 0xa:
        if (func_8015122c() > 60.0f) {
            flag = 1;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 0x12:
    case 0x45:
    case 0x46:
        break;
    default:
        return;
    }
    if (*(u16 *)(mp + 0x2c) != 0x46 && func_8015122c() < -60.0f) {
        flag = 1;
    }
    if ((s32)*(u8 *)(mp + 0x38) != 2) {
        pos = *(Vec3 *)(mp + 0x5c);
        {
            u8 *m = (u8 *)marioGetPtr();
            w = (*(u32 *)(m + 4) & 0x4000U) ? *(f32 *)(m + 0x194) : (*(f32 *)(m + 0x194) * *(f32 *)(m + 0xbc));
        }
    } else {
        u8 *m = (u8 *)marioGetPtr();
        s32 sp;
        if (*(u32 *)m & 0x40000000U) sp = 1;
        else if (*(u32 *)(m + 4) & 0x4000U) sp = 1;
        else if (*(u16 *)(m + 0x2c) == 0x27) sp = 1;
        else sp = (*(u32 *)m & 0x00100000U) != 0;
        if (sp) {
            pos = *(Vec3 *)(mp + 0x5c);
            {
                u8 *m2 = (u8 *)marioGetPtr();
                w = (*(u32 *)(m2 + 4) & 0x4000U) ? *(f32 *)(m2 + 0x194) : (*(f32 *)(m2 + 0x194) * *(f32 *)(m2 + 0xbc));
            }
        } else {
            f32 s, c;
            Vec3 tmp;
            w = 30.0f;
            sincosf(func_8015051c(*(f32 *)(mp + 0x184)), &s, &c);
            PSVECScale(mp + 0x1364, &tmp, (0.5f * w) * s);
            PSVECAdd(mp + 0x5c, &tmp, &pos);
        }
    }
    h = mario_hit_get_height();
    {
        void *hit = func_8013d408(&pos, &dist, (Vec3 *)(mp + 0x224), flag, 0, h, w);
        *(void **)(mp + 0x1f8) = hit;
        if (hit != NULL) {
            u32 bit = hitGetAttr(hit) & 0x400U;
            if (bit) {
                *(f32 *)(mp + 0x230) = dist;
            }
            if (!bit) {
                u16 mot = *(u16 *)(mp + 0x2c);
                if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46 && mot != 0x12) {
                    *(void **)(mp + 0x1f8) = NULL;
                }
            }
        }
    }
}


extern void *func_8013fb48(u8 *work, Vec3 *pos, f32 *outDist, f32 a, f32 b);
extern s32 spmarioGetSystemLevel(void);
extern s32 lbl_805ae040;
extern s32 lbl_805ae900;
extern void *func_8006f47c(void *filter, Vec3 *dir, s32 flag, f32 x, f32 y, f32 z, f32 dist);
extern s32 guideCanSearch(void);
extern s32 fairyGetNumExtra(void);
extern s32 fairyGetNum(void);
extern f32 func_801215f0(void);
extern f32 func_8011d3bc(void);

void *func_8013ffd8(u8 *work, Vec3 *outPos);
void func_8014209c(void);
void *func_80141e30(Vec3 *dir, s32 flag, s32 is2d, f32 x, f32 y, f32 z, f32 dist);

void *func_8013ffd8(u8 *work, Vec3 *outPos) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 delta, tmp, hitPos;
    f32 mag, checkDist, h, bestDist;
    u32 mask;
    s32 cnt, i;
    s32 flag;
    MarioHitCheckMulti hc[4];
    PSVECSubtract(work + 0x20, mp + 0x5c, &delta);
    if (!marioCheck3d()) {
        delta.z = 0.0f;
    }
    mag = PSVecMag(&delta);
    if (0.0f == mag) {
        *outPos = *(Vec3 *)(mp + 0x5c);
        return NULL;
    }
    PSVECNormalize(&delta, &delta);
    checkDist = 0.5f * *(f32 *)(work + 0x70) + mag;
    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
    cnt = 0;
    for (h = 5.0f; cnt < 4 && h < *(f32 *)(work + 0x74); h += 25.0f, cnt++) {
        PSVECScale(mp + 0x1370, &tmp, h);
        PSVECAdd(mp + 0x5c, &tmp, &hc[cnt].pos);
        hc[cnt].dir = delta;
        hc[cnt].dist = checkDist;
        hc[cnt].mask = mask;
    }
    if (cnt < 4) {
        PSVECScale(mp + 0x1370, &tmp, *(f32 *)(work + 0x74));
        PSVECAdd(mp + 0x5c, &tmp, &hc[cnt].pos);
        hc[cnt].dir = delta;
        hc[cnt].dist = checkDist;
        hc[cnt].mask = mask;
        cnt++;
    }
    func_800710b4(hc, cnt, func_8013f360, *(f32 *)(work + 0x74));
    bestDist = 10000.0f;
    for (i = 0; i < cnt; i++) {
        if (hc[i].hit != NULL && hc[i].dist < bestDist) {
            bestDist = hc[i].dist;
        }
    }
    if (bestDist >= 10000.0f) {
        hitPos = *(Vec3 *)(work + 0x20);
    } else {
        PSVECScale(&delta, &tmp, bestDist - 0.5f * *(f32 *)(work + 0x70));
        PSVECAdd(mp + 0x5c, &tmp, &hitPos);
    }
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        *outPos = hitPos;
        if (*(u32 *)mp & 0x02000000U) {
            outPos->z += 0.5f * *(f32 *)(work + 0x70);
        }
        return NULL;
    }
    {
        void *res = func_8013fb48(work, &hitPos, (f32 *)&flag, 10.0f, 10.0f);
        *outPos = hitPos;
        return res;
    }
}

void func_8014209c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u32 attr = 0;
    if (spmarioGetSystemLevel() != 0) return;
    if (!marioCtrlOnChk()) return;
    if (*(u32 *)(mp + 8) & 0x20000000U) return;
    if (*(u32 *)mp & 0x40000000U) return;
    if (*(u32 *)(mp + 4) & 0x100U) {
        func_8014263c();
        return;
    }
    if (*(void **)(mp + 0x208) != NULL && (hitGetAttr(*(void **)(mp + 0x208)) & 0x00100000U)) {
        u8 *m = (u8 *)marioGetPtr();
        void *eff = func_8009ecc8(0, *(f32 *)(m + 0x5c), *(f32 *)(m + 0x60), *(f32 *)(m + 0x64));
        func_8009ee04(eff);
        if (*(u32 *)m & 0x02000000U) {
            func_8009ee5c(eff, 0.6f);
        }
        if (*(u32 *)(m + 4) & 0x4000U) {
            func_8009ee5c(eff, 0.35f);
        }
    }
    if (*(u16 *)(mp + 0x2c) != 3) {
        if (*(void **)(mp + 0x1c4) != NULL) {
            attr = hitGetAttr(*(void **)(mp + 0x1c4));
        }
    } else {
        if (*(void **)(mp + 0x1c8) != NULL) {
            attr = hitGetAttr(*(void **)(mp + 0x1c8));
        }
    }
    if (attr & 0x2000U) return;
    if ((*(u32 *)(mp + 4) & 0x4000U) && (attr & 0x200U)) {
        func_80142560();
        return;
    }
    if ((*(u32 *)(mp + 4) & 0x00800000U) && (attr & 0x200U)) return;
    if (attr & 0x100U) {
        u8 *m = (u8 *)marioGetPtr();
        u16 mot = *(u16 *)(m + 0x2c);
        if (mot != 2 && mot != 1 && mot != 0) return;
        if (mot == 1 || mot == 2) {
            if ((*(u32 *)((u8 *)gp + 0x14) % 20U) == 0) {
                func_800a8c70(func_800a8a80(1, *(f32 *)(m + 0x5c), *(f32 *)(m + 0x60), *(f32 *)(m + 0x64), 1.0f));
            }
        }
    } else if (attr & 0x20U) {
        u8 *m = (u8 *)marioGetPtr();
        u16 mot = *(u16 *)(m + 0x2c);
        if (mot != 2 && mot != 1) {
            lbl_805ae040 = 8;
        } else if (lbl_805ae040++ > 8) {
            f32 c, s;
            f32 ang = *(f32 *)(m + 0x178);
            lbl_805ae040 = 0;
            sincosf(0.017453292519943295f * reviseAngle(-ang), &s, &c);
            lbl_805ae900 = !lbl_805ae900;
        }
    } else if (attr & 0x00100000U) {
        func_801427d0();
    } else {
        func_801429fc();
    }
}

void *func_80141e30(Vec3 *dir, s32 flag, s32 is2d, f32 x, f32 y, f32 z, f32 dist) {
    u8 *mp = (u8 *)marioGetPtr();
    void *hit = func_8006f47c((void *)func_80141d74, dir, is2d, x, y, z, dist);
    if (hit == NULL) if (flag != 0) goto body; return hit;
body:
    {
        u32 mask;
        Vec3 d, p, tmp, p0;
        MarioHitCheckMulti hc[9];
        MarioHitCheckMulti *ptr;
        s32 cnt, i;
        f32 step;
        d = *dir;
        mask = (is2d != 0) ? 0x20000000U : 0x40000000U;
        p0.x = x;
        p0.y = y;
        p0.z = z;
        p = p0;
        PSVECScale(&d, &tmp, -0.5f * dist);
        PSVECAdd(&p, &d, &p);
        hc[0].pos = p;
        hc[0].dir = d;
        hc[0].dist = dist;
        hc[0].mask = mask;
        cnt = 1;
        ptr = &hc[1];
        for (step = 25.0f; step < dist && cnt < 9; step += 25.0f, ptr += 2, cnt += 2) {
            PSVECScale(mp + 0x1370, &tmp, step);
            PSVECAdd(&p, &tmp, &ptr[0].pos);
            ptr[0].dir = d;
            ptr[0].dist = dist;
            ptr[0].mask = mask;
            PSVECSubtract(&p, &tmp, &ptr[1].pos);
            PSVECAdd(&p, &tmp, &ptr[1].pos);
            ptr[1].dir = d;
            ptr[1].dist = dist;
            ptr[1].mask = mask;
        }
        func_800710b4(hc, cnt, func_80141d74, dist);
        for (i = 0, ptr = hc; i < cnt; i++, ptr++) {
            if (ptr->hit != NULL) {
                return ptr->hit;
            }
        }
    }
    return NULL;
}

void *func_8013e24c(Vec3 *pos, void *outDist) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 s, c;
    Vec3 dir, tmp;
    u32 mask;
    s32 canSearch, numFairies;
    f32 bestDist;
    void *bestHit;
    sincosf(func_80150378(), &s, &c);
    PSVECScale(mp + 0x1364, &dir, s);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&dir, &tmp, &dir);
    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
    canSearch = guideCanSearch();
    {
        s32 n1 = fairyGetNumExtra();
        s32 n2 = fairyGetNum();
        numFairies = n2 + n1;
    }
    if (canSearch && numFairies > 0) {
        MarioHitCheckMulti hc[2];
        PSVECScale(mp + 0x1370, &tmp, func_801215f0());
        PSVECAdd(pos, &tmp, &hc[0].pos);
        hc[0].dir = dir;
        hc[0].dist = 10000.0f;
        hc[0].mask = mask;
        PSVECScale(mp + 0x1370, &tmp, func_8011d3bc());
        PSVECAdd(pos, &tmp, &hc[1].pos);
        hc[1].dir = dir;
        hc[1].dist = 10000.0f;
        hc[1].mask = mask;
        func_800710b4(hc, 2, func_8013e114, 50.0f);
        bestHit = NULL;
        bestDist = 10000.0f;
        {
            s32 i;
            for (i = 0; i < 2; i++) {
                if (hc[i].hit != NULL && bestDist > hc[i].dist) {
                    bestHit = hc[i].hit;
                    bestDist = hc[i].dist;
                }
            }
        }
    } else if (!canSearch && numFairies <= 0) {
        bestDist = 10000.0f;
        bestHit = NULL;
    } else {
        MarioHitCheck hc;
        if (guideCanSearch()) {
            PSVECScale(mp + 0x1370, &tmp, func_801215f0());
        } else {
            PSVECScale(mp + 0x1370, &tmp, func_8011d3bc());
        }
        PSVECAdd(pos, &tmp, &hc.pos);
        hc.dir = dir;
        hc.dist = 10000.0f;
        hc.mask = mask;
        bestHit = hitCheckVecFilter(&hc, func_8013e114);
        if (bestHit != NULL) {
            bestDist = hc.dist;
        } else {
            bestDist = 10000.0f;
        }
    }
    *(f32 *)outDist = bestDist;
    return bestHit;
}

/* Wave MH3 */
extern void * camGetPtr(s32);
extern f64 sqrt(f64);


void * func_8013d408(Vec3 * pos, f32 * outY, Vec3 * outDistPtr, s32 flag, s32 filterFlag, f32 h, f32 w) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 hw = 0.375f * w;
    u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
    f32 s, c;
    Vec3 dir, vBase, vTmp;
    MarioHitCheckMulti hc[10];
    s32 cnt;
    s32 i, j;
    void * bestHit;
    f32 * outDist = (f32 *)outDistPtr;
    MarioHitCheckMulti * p;

    sincosf((f32)(s32)(0.5f + *(f32 *)(cam + 0x180)), &s, &c);
    {
        Vec3 z = {0.0f, 0.0f, 0.0f};
        z.x = s;
        z.z = c;
        dir = z;
    }

    if (flag == 0 || (*(u32 *)(mp + 4) & 0x4000)) {
        if (*(u32 *)(mp + 4) & 0x4000) {
            PSVECScale(mp + 0x1370, &vTmp, 0.5f * h);
        } else {
            PSVECScale(mp + 0x1370, &vTmp, 19.5f * *(f32 *)(mp + 0xc0));
        }
        PSVECAdd(pos, &vTmp, &vBase);
        cnt = 3;
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                hc[0].pos = vBase;
                break;
            case 1:
                PSVECScale(mp + 0x1364, &vTmp, hw);
                PSVECAdd(&vBase, &vTmp, &hc[i].pos);
                break;
            case 2:
                PSVECScale(mp + 0x1364, &vTmp, -hw);
                PSVECAdd(&vBase, &vTmp, &hc[i].pos);
                break;
            }
            hc[i].dir = dir;
            hc[i].dist = 1000.0f;
            hc[i].mask = 0x400;
            hc[i].unk40 = 0;
        }
    } else {
        cnt = 9;
        p = hc;
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                PSVECScale(mp + 0x1370, &vTmp, 0.5f);
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            case 1:
                PSVECScale(mp + 0x1370, &vTmp, 19.5f * *(f32 *)(mp + 0xc0));
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            case 2:
                PSVECScale(mp + 0x1370, &vTmp, h);
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            }
            for (j = 0; j < 3; j++, p++) {
                switch (j) {
                case 0:
                    p->pos = vBase;
                    break;
                case 1:
                    PSVECScale(mp + 0x1364, &vTmp, hw);
                    PSVECAdd(&vBase, &vTmp, &p->pos);
                    break;
                case 2:
                    PSVECScale(mp + 0x1364, &vTmp, -hw);
                    PSVECAdd(&vBase, &vTmp, &p->pos);
                    break;
                }
                p->dir = dir;
                p->dist = 1000.0f;
                p->mask = 0x400;
                p->unk40 = 0;
            }
        }
    }

    if (filterFlag != 0) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013d0d4, h);
    } else if (func_80176a10()) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013d084, h);
    } else {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013cf9c, h);
    }

    *outDist = 10000.0f;
    *outY = -10000.0f;
    bestHit = NULL;

    for (i = 0; i < cnt; i++) {
        if (hc[i].hit != NULL) {
            s32 update = 0;
            if (bestHit == NULL) {
                update = 1;
            } else {
                if (__fabsf(*outDist - hc[i].dist) < 1.0f) {
                    if (!(hitGetAttr(bestHit) & 0x08000400) && (hitGetAttr(hc[i].hit) & 0x08000400)) {
                        update = 1;
                    }
                } else if (*outDist > hc[i].dist) {
                    update = 1;
                }
            }
            if (update) {
                bestHit = hc[i].hit;
                *outDist = hc[i].dist;
            }
            if (hitGetAttr(hc[i].hit) & 0x400) {
                if (*outY < hc[i].hitPos.y) {
                    *outY = hc[i].hitPos.y;
                }
            }
        }
    }

    return bestHit;
}

void * func_8013dc60(Vec3 * pos, f32 * outY, Vec3 * outDistPtr, s32 flag, s32 filterFlag, f32 h, f32 w) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 hw = 0.375f * w;
    u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
    f32 s, c;
    Vec3 dir, vBase, vTmp;
    MarioHitCheckMulti hc[10];
    s32 cnt;
    s32 i, j;
    void * bestHit;
    f32 * outDist;
    MarioHitCheckMulti * p;

    sincosf(reviseAngle((f32)(s32)(0.5f + *(f32 *)(cam + 0x180)) + 180.0f), &s, &c);
    {
        Vec3 z = {0.0f, 0.0f, 0.0f};
        z.x = s;
        z.z = c;
        dir = z;
    }

    if (flag == 0 || (*(u32 *)(mp + 4) & 0x4000)) {
        if (*(u32 *)(mp + 4) & 0x4000) {
            PSVECScale(mp + 0x1370, &vTmp, 0.5f * h);
        } else {
            PSVECScale(mp + 0x1370, &vTmp, 19.5f);
        }
        PSVECAdd(pos, &vTmp, &vBase);
        cnt = 3;
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                hc[0].pos = vBase;
                break;
            case 1:
                PSVECScale(mp + 0x1364, &vTmp, hw);
                PSVECAdd(&vBase, &vTmp, &hc[i].pos);
                break;
            case 2:
                PSVECScale(mp + 0x1364, &vTmp, -hw);
                PSVECAdd(&vBase, &vTmp, &hc[i].pos);
                break;
            }
            hc[i].dir = dir;
            hc[i].dist = 1000.0f;
            hc[i].mask = 0x400;
            hc[i].unk40 = 0;
        }
    } else {
        cnt = 9;
        {
            p = hc;
            for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                PSVECScale(mp + 0x1370, &vTmp, 0.5f);
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            case 1:
                PSVECScale(mp + 0x1370, &vTmp, 19.5f);
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            case 2:
                PSVECScale(mp + 0x1370, &vTmp, h);
                PSVECAdd(pos, &vTmp, &vBase);
                break;
            }
            for (j = 0; j < 3; j++, p++) {
                switch (j) {
                case 0:
                    p->pos = vBase;
                    break;
                case 1:
                    PSVECScale(mp + 0x1364, &vTmp, hw);
                    PSVECAdd(&vBase, &vTmp, &p->pos);
                    break;
                case 2:
                    PSVECScale(mp + 0x1364, &vTmp, -hw);
                    PSVECAdd(&vBase, &vTmp, &p->pos);
                    break;
                }
                p->dir = dir;
                p->dist = 1000.0f;
                p->mask = 0x400;
                p->unk40 = 0;
            }
        }
        }
    }

    if (filterFlag != 0) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013d0d4, h);
    } else if (func_80176a10()) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013d084, h);
    } else {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013cf9c, h);
    }

    outDist = (f32 *)outDistPtr;
    *outDist = 10000.0f;
    *outY = -10000.0f;
    bestHit = NULL;

    for (i = 0; i < cnt; i++) {
        if (hc[i].hit != NULL) {
            if (*outDist > hc[i].dist) {
                bestHit = hc[i].hit;
                *outDist = hc[i].dist;
            }
            if (hitGetAttr(hc[i].hit) & 0x400) {
                if (*outY < hc[i].hitPos.y) {
                    *outY = hc[i].hitPos.y;
                }
            }
        }
    }

    return bestHit;
}

/* Wave MH4 */
extern f32 distABf(f32, f32, f32, f32);
extern f32 marioGetHitboxHeightRaw(void);
extern f32 func_8016c648(void);
extern f32 func_80150688(f32);
void *func_801416a8(Vec3 *pos, s32 is3d, s32 filterSel, s32 checkSlope, f32 width, f32 height, f32 moveDist, f32 angle);
f32 func_8013b218(void);

void *func_8013fb48(u8 *obj, Vec3 *outPos, f32 *outDist, f32 f1, f32 f2) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 totalDist = f1 + f2;
    Vec3 startPos;
    Vec3 downDir;
    Vec3 stepDir;
    Vec3 p1, p2;
    Vec3 tmp;
    u32 mask;
    f32 t;
    f32 dist;
    s32 i;
    MarioHitCheckMulti hc[8];
    void *bestHit;

    PSVECScale(mp + 0x1370, &tmp, f1);
    PSVECAdd(outPos, &tmp, &startPos);
    if (*(u32 *)mp & 0x02000000U) {
        startPos.z += 0.5f * *(f32 *)(obj + 0x70);
    }
    PSVECScale(mp + 0x1370, &downDir, -1.0f);
    mask = (marioCheck3d() == 0) ? 0x20000000U : 0x40000000U;
    marioGravityDotProduct(outPos, &p1);
    marioGravityDotProduct((Vec3 *)(mp + 0x5c), &p2);
    if (!marioCheck3d()) {
        Vec3 v;
        sincosf(*(f32 *)(mp + 0x170), &v.x, &v.z);
        v.y = 0.0f;
        PSVECSubtract(&p2, &p1, &tmp);
        PSVECScale(&v, &tmp, PSVECDotProduct(&v, &tmp));
        PSVECAdd(&p1, &tmp, &p1);
    }
    if (p1.x == p2.x && p1.z == p2.z) {
        p1.z -= 1.0f;
    }
    {
        f32 s, c;
        sincosf(angleABf(p1.x, p1.z, p2.x, p2.z), &s, &c);
        PSVECScale(mp + 0x1364, &stepDir, s);
        PSVECScale(mp + 0x137c, &tmp, c);
        PSVECAdd(&stepDir, &tmp, &stepDir);
    }
    stepDir.x = (f32)(s32)(1000.0f * stepDir.x + (stepDir.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    stepDir.y = (f32)(s32)(1000.0f * stepDir.y + (stepDir.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    stepDir.z = (f32)(s32)(1000.0f * stepDir.z + (stepDir.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    dist = distABf(p1.x, p1.z, p2.x, p2.z);

    t = 0.0f;
    i = 0;
    while (t < dist && i < 8) {
        PSVECScale(&stepDir, &tmp, t);
        PSVECAdd(&startPos, &tmp, &hc[i].pos);
        hc[i].dir = downDir;
        hc[i].dist = totalDist;
        hc[i].mask = mask;
        t += 25.0f;
        i++;
    }
    func_800710b4(hc, i, func_8013f360, dist);
    *outDist = 10000.0f;
    bestHit = NULL;
    {
        s32 j;
        for (j = 0; j < i; j++) {
            void *hit = hc[j].hit;
            if (hit != NULL) {
                f32 d = (f32)(s32)(1000.0f * hc[j].dist + (hc[j].dist >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
                if (*outDist > d) {
                    bestHit = hit;
                    *outPos = hc[j].hitPos;
                    *outDist = d;
                }
            }
        }
    }
    if (bestHit != NULL) {
        return bestHit;
    }
    *outPos = *(Vec3 *)(mp + 0x5c);
    if (*(u32 *)mp & 0x02000000U) {
        outPos->z += 0.5f * *(f32 *)(obj + 0x70);
    }
    return NULL;
}

void *func_801416a8(Vec3 *pos, s32 is3d, s32 filterSel, s32 checkSlope, f32 width, f32 height, f32 moveDist, f32 angle) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 s, c;
    f32 h[3];
    f32 rayDist;
    Vec3 dir, tmp;
    u32 mask;
    MarioHitCheckMulti hc[4];
    s32 i;
    void *bestHit;
    Vec3 bestNorm;

    sincosf(angle, &s, &c);
    rayDist = 0.5f * width + moveDist;
    h[0] = 0.72f * height;
    h[1] = 8.0f;
    h[2] = 2.0f;
    {
        u8 *mp2 = (u8 *)marioGetPtr();
        PSVECScale(mp2 + 0x1364, &dir, s);
        PSVECScale(mp2 + 0x137c, &tmp, c);
        PSVECAdd(&dir, &tmp, &dir);
    }
    dir.x = (f32)(s32)(10000.0f * dir.x + (dir.x > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.y = (f32)(s32)(10000.0f * dir.y + (dir.y > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.z = (f32)(s32)(10000.0f * dir.z + (dir.z > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    mask = 0x40000000U;
    if (!is3d) {
        mask = 0x20000000U;
    }

    for (i = 0; i < 3; i++) {
        PSVECScale(mp + 0x1370, &tmp, h[i]);
        PSVECAdd(pos, &tmp, &hc[i].pos);
        hc[i].dir = dir;
        hc[i].dist = rayDist;
        hc[i].unk40 = 0;
        hc[i].mask = mask;
    }
    func_800710b4(hc, 3, filterSel ? func_80140f40 : func_80140e70, __fabsf(h[2] - h[0]));

    bestHit = NULL;
    for (i = 0; i < 3; i++) {
        void *hit = hc[i].hit;
        if (hit != NULL) {
            if (checkSlope) {
                Vec3 n;
                f32 ang;
                marioGravityDotProduct(&hc[i].hitNorm, &n);
                ang = angleABf(0.0f, 0.0f, (f32)sqrt(n.z * n.z + n.x * n.x), -n.y);
                if (!(ang > 50.0f)) {
                    continue;
                }
            }
            if (bestHit == NULL || hc[i].dist < rayDist) {
                bestHit = hit;
                bestNorm = hc[i].hitNorm;
                rayDist = hc[i].dist;
            }
        }
    }
    if (bestHit != NULL) {
        f32 nx = PSVECDotProduct(mp + 0x1364, &bestNorm);
        f32 nz = PSVECDotProduct(mp + 0x137c, &bestNorm);
        f32 vx = s * moveDist;
        f32 vz = c * moveDist;
        f32 dot = vx * nx + vz * nz;
        f32 sx = 0.5f * (vx - dot * nx);
        f32 sz = 0.5f * (vz - dot * nz);
        PSVECScale(mp + 0x1364, &tmp, sx);
        PSVECAdd(pos, &tmp, pos);
        PSVECScale(mp + 0x137c, &tmp, sz);
        PSVECAdd(pos, &tmp, pos);
        return bestHit;
    } else {
        PSVECScale(mp + 0x1364, &tmp, moveDist * s);
        PSVECAdd(pos, &tmp, pos);
        PSVECScale(mp + 0x137c, &tmp, moveDist * c);
        PSVECAdd(pos, &tmp, pos);
        return NULL;
    }
}

f32 func_8013b218(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 angles[4] = { 0.0f, 180.0f, 90.0f, 270.0f };
    f32 h = marioGetHitboxHeightRaw();
    f32 maxDist = 1000.0f;
    Vec3 tmp, lowPos, highPos, dir;
    s32 numDirs;
    u32 mask;
    f32 baseAngle;
    s32 i, count;
    MarioHitCheckMulti hc[16];
    f32 minSum;

    if (h * *(f32 *)(mp + 0xc0) < 11.0f) {
        PSVECScale(mp + 0x1370, &tmp, 1.0f);
    } else {
        f32 off = (*(u32 *)mp & 0x00030000U) ? 0.1f : 11.0f;
        PSVECScale(mp + 0x1370, &tmp, off);
    }
    PSVECAdd(mp + 0x5c, &tmp, &lowPos);
    PSVECAdd(&lowPos, mp + 0x68, &lowPos);

    PSVECScale(mp + 0x1370, &tmp, h - 1.0f);
    PSVECAdd(mp + 0x5c, &tmp, &highPos);
    PSVECAdd(&highPos, mp + 0x68, &highPos);

    if (!marioCheck3d()) {
        numDirs = 4;
        mask = 0x20000000U;
    } else {
        numDirs = 4;
        mask = 0x40000000U;
    }

    if (*(u16 *)(mp + 0x2c) == 0x2b) {
        baseAngle = func_80150688(func_8016c648());
    } else {
        baseAngle = func_80150688(*(f32 *)(mp + 0x184));
    }

    count = 0;
    for (i = 0; i < numDirs; i++) {
        f32 s, c;
        sincosf(baseAngle + angles[i], &s, &c);
        PSVECScale(mp + 0x1364, &dir, s);
        PSVECScale(mp + 0x137c, &tmp, c);
        PSVECAdd(&dir, &tmp, &dir);
        dir.x = (f32)(s32)(1000.0f * dir.x + (dir.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dir.y = (f32)(s32)(1000.0f * dir.y + (dir.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dir.z = (f32)(s32)(1000.0f * dir.z + (dir.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;

        hc[count].pos = lowPos;
        hc[count].dir = dir;
        hc[count].dist = maxDist;
        hc[count].mask = mask;
        hc[count + 1].pos = highPos;
        hc[count + 1].dir = dir;
        hc[count + 1].dist = maxDist;
        hc[count + 1].mask = mask;
        count += 2;
    }
    func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132d7c, h);

    minSum = 10000.0f;
    for (i = 0; i < numDirs / 2; i++) {
        f32 d1 = 10000.0f;
        f32 d2 = 10000.0f;
        if (hc[i * 4 + 0].hit != NULL && hc[i * 4 + 0].dist < d1) {
            d1 = hc[i * 4 + 0].dist;
        }
        if (hc[i * 4 + 1].hit != NULL && hc[i * 4 + 1].dist < d1) {
            d1 = hc[i * 4 + 1].dist;
        }
        if (hc[i * 4 + 2].hit != NULL && hc[i * 4 + 2].dist < d2) {
            d2 = hc[i * 4 + 2].dist;
        }
        if (hc[i * 4 + 3].hit != NULL && hc[i * 4 + 3].dist < d2) {
            d2 = hc[i * 4 + 3].dist;
        }
        if (minSum > d1 + d2) {
            minSum = d1 + d2;
        }
    }
    return minSum;
}



extern f32 func_8015051c(f32 a);
extern f32 func_801504e8(f32 a);
extern double sin(double x);
extern double cos(double x);
extern double sqrt(double x);
void *func_8013a150(Vec3 *outPos, f32 *outDist, f32 *outAng1, f32 *outAng2);
void *func_8013a150(Vec3 *outPos, f32 *outDist, f32 *outAng1, f32 *outAng2) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 halfH = 0.5f * *(f32 *)(mp + 0x198);
    f32 ang, dx, dz, dist, r;
    Vec3 start, dir, hitPos, hitNrm, gravHit, gravPos, gravNrm, tmp;
    void *hit;

    outPos->x = *(f32 *)(mp + 0x5c);
    outPos->y = *(f32 *)(mp + 0x60);
    outPos->z = *(f32 *)(mp + 0x64);
    *outDist = -1.0f;

    if (*(f32 *)(mp + 0x148) != 0.0f) {
        ang = *(f32 *)(mp + 0x178);
    } else {
        ang = *(f32 *)(mp + 0x180);
    }
    ang = func_801504e8((f32)(s32)(0.5f + func_8015051c(ang)));
    r = 0.4f * *(f32 *)(mp + 0x194);
    dx = r * (f32)sin((3.1415927410125732f * ang) / 180.0f);
    dz = r * -(f32)cos((3.1415927410125732f * ang) / 180.0f);
    dist = (11.0f + halfH) + 0.10000000149011612f;

    ((void (*)(const void *, void *, f32))PSVECScale)((mp + 0x1370), &tmp, halfH);
    ((void (*)(const void *, const void *, void *))PSVECAdd)((mp + 0x5c), &tmp, &start);
    ((void (*)(const void *, void *, f32))PSVECScale)((mp + 0x1364), &tmp, dx);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(&start, &tmp, &start);
    ((void (*)(const void *, void *, f32))PSVECScale)((mp + 0x137c), &tmp, dz);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(&start, &tmp, &start);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(&start, (const Vec3 *)(mp + 0x68), &start);
    ((void (*)(const void *, void *, f32))PSVECScale)((mp + 0x1370), &dir, -1.0f);

    ((void (*)(const void *, void *))marioGravityDotProduct)(mp + 0x5c, &gravPos);
    *outAng2 = 0.0f;
    hit = ((void *(*)(const void *, const void *, void *, void *, f32 *))func_80133000)(&start, &dir, &hitPos, &hitNrm, &dist);
    if (hit != NULL) {
        ((void (*)(const void *, void *))marioGravityDotProduct)(&hitNrm, &gravNrm);
        *outAng2 = angleABf(0.0f, 0.0f, (f32)sqrt(gravNrm.x * gravNrm.x + gravNrm.z * gravNrm.z), -gravNrm.y);
        ((void (*)(const void *, void *))marioGravityDotProduct)(&hitPos, &gravHit);
        if (gravHit.y < gravPos.y && __fabsf(gravHit.y - gravPos.y) >= 2.0f) {
            *outDist = gravPos.y - gravHit.y;
            *outAng1 = angleABf(gravPos.x, gravPos.z, gravHit.x, gravHit.z);
            return NULL;
        }
        tmp.x = gravPos.x;
        tmp.z = gravPos.z;
        tmp.y = gravHit.y;
        ((void (*)(const void *, void *))marioApplyGravity)(&tmp, outPos);
        ((void (*)(const void *, const void *, void *))PSVECSubtract)(outPos, (const Vec3 *)(mp + 0x68), outPos);
        *outDist = 0.0f;
        *outAng1 = angleABf(gravPos.x, gravPos.z, gravHit.x, gravHit.z);
        return hit;
    }
    return NULL;
}




void *func_801386d4(f32 *outDist, Vec3 *pos, f32 angle, f32 maxDist);
void func_80133288(void);
void *func_80133ca0(Vec3 *pos, Vec3 *outPos, f32 maxDist);

void *func_801386d4(f32 *outDist, Vec3 *pos, f32 angle, f32 maxDist) {
    Vec3 start;
    Vec3 d;
    Vec3 hitPos;
    Vec3 hitNorm;
    Vec3 dir = {0.0f, 0.0f, 0.0f};
    f32 dist;
    f32 s, c;
    void *hit;

    sincosf(angle, &s, &c);
    s = (f32)(s32)(1000.0f * s + (s >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    c = (f32)(s32)(1000.0f * c + (c >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    dir.x = s;
    dir.z = c;
    start = *pos;
    d = dir;
    dist = maxDist;
    hit = (void *)func_80133000(&start, &d, &hitPos, &hitNorm, &dist);
    if (hit != NULL && dist <= maxDist) {
        *outDist = distABf(pos->x, pos->z, hitPos.x, hitPos.z);
        return hit;
    }
    *outDist = -1.0f;
    return NULL;
}

void func_80133288(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(s32 *)(mp + 0x1360) == 0 && *(s32 *)(mp + 0x3ec) != 0) {
        *(f32 *)(mp + 0x1a8) = (f32)(s32)(100.0f * *(f32 *)(mp + 0x60) + 0.5f) / 100.0f;
        *(void **)(mp + 0x1dc) = *(void **)(mp + 0x1c4);
        return;
    }
    {
        Vec3 start;
        Vec3 dir = {0.0f, -1.0f, 0.0f};
        Vec3 hitPos;
        Vec3 d2;
        Vec3 s2;
        f32 dist = 1000.0f;
        void *hit;
        start.x = *(f32 *)(mp + 0x5c);
        start.y = *(f32 *)(mp + 0x60) + 20.0f;
        start.z = *(f32 *)(mp + 0x64);
        s2 = start;
        d2 = dir;
        hit = (void *)func_80133000(&s2, &d2, &hitPos, 0, &dist);
        *(f32 *)(mp + 0x1a8) = (hit != NULL) ? hitPos.y : -3000.0f;
        *(void **)(mp + 0x1dc) = hit;
    }
}

void *func_80133ca0(Vec3 *pos, Vec3 *outPos, f32 maxDist) {
    struct {
        u8 pad[0xc];
        Vec3 start;
        Vec3 dir;
        Vec3 hitPos;
        Vec3 hitNorm;
        f32 dist;
        s32 pad2;
    } hc;
    Vec3 dir = {0.0f, -1.0f, 0.0f};
    Vec3 start;
    void *hit;

    start.x = pos->x;
    start.y = 5.0f + pos->y;
    start.z = pos->z;
    hc.start = start;
    hc.dir = dir;
    hc.dist = maxDist;
    hit = hitCheckVecFilter(&hc, (s32 (*)(u8 *, u8 *))func_80133c58);
    if (hit != NULL) {
        Vec3 norm;
        marioGravityDotProduct(&hc.hitNorm, &norm);
        if (angleABf(0.0f, 0.0f, (f32)sqrt(norm.x * norm.x + norm.z * norm.z), -norm.y) >= 89.0f) {
            hit = NULL;
        } else {
            *outPos = hc.hitPos;
        }
    }
    return hit;
}



typedef struct HitCheck72 {
    u32 unk_0x00;
    u32 mask;
    u32 unk_0x08;
    Vec3 start;
    Vec3 dir;
    Vec3 unk_0x24;
    Vec3 unk_0x30;
    f32 dist;
    u32 unk_0x40;
    u32 unk_0x44;
} HitCheck72;

s32 func_80137180(u8 *mp, HitCheck72 *out, Vec3 *basePos, f32 f1, f32 f2, f32 f3);
s32 func_80137180(u8 *mp, HitCheck72 *out, Vec3 *basePos, f32 f1, f32 f2, f32 f3) {
    HitCheck72 hc;
    Vec3 center;
    Vec3 posPos;
    Vec3 posNeg;
    Vec3 fwd;
    Vec3 tmp;
    f32 s, c;
    f32 ang;
    s32 is3d;
    s32 count;
    f32 step;

    if (*(f32 *)(mp + 0x148) != 0.0f) {
        ang = *(f32 *)(mp + 0x178);
    } else {
        ang = func_8015051c(*(f32 *)(mp + 0x180));
    }

    PSVECScale(mp + 0x1370, &tmp, 0.5f * f2);
    PSVECAdd(basePos, &tmp, &center);
    PSVECAdd(&center, mp + 0x68, &center);

    sincosf(ang - 90.0f, &s, &c);
    if (f1 > 25.0f) {
        s *= 25.0f;
        c *= 25.0f;
    } else {
        s *= f1;
        c *= f1;
    }

    if (!marioCheck3d() || (*(u32 *)(mp + 0) & 0x40000000U)) {
        is3d = 0;
    } else {
        is3d = 1;
    }

    PSVECScale(mp + 0x1364, &tmp, s);
    PSVECAdd(&center, &tmp, &posPos);
    PSVECSubtract(&center, &tmp, &posNeg);

    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&posPos, &tmp, &posPos);
    PSVECSubtract(&posNeg, &tmp, &posNeg);

    hc.dir.x = *(f32 *)(mp + 0x1370);
    hc.dir.y = *(f32 *)(mp + 0x1374);
    hc.dir.z = *(f32 *)(mp + 0x1378);
    hc.dist = f3;
    hc.mask = (marioCheck3d() == 0) ? 0x20000000U : 0x40000000U;
    hc.unk_0x08 = 0;
    hc.unk_0x40 = 0;

    sincosf(ang, &s, &c);
    PSVECScale(mp + 0x1364, &fwd, s);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&fwd, &tmp, &fwd);

    for (step = 0.0f, count = 0; step < f1; step += 25.0f) {
        PSVECScale(&fwd, &tmp, step);
        PSVECAdd(&center, &tmp, &hc.start);
        out[count++] = hc;
        if (is3d) {
            PSVECAdd(&posPos, &tmp, &hc.start);
            out[count++] = hc;
            PSVECAdd(&posNeg, &tmp, &hc.start);
            out[count++] = hc;
        }
        if (step > 0.0f) {
            PSVECSubtract(&center, &tmp, &hc.start);
            out[count++] = hc;
            if (is3d) {
                PSVECSubtract(&posPos, &tmp, &hc.start);
                out[count++] = hc;
                PSVECSubtract(&posNeg, &tmp, &hc.start);
                out[count++] = hc;
            }
        }
    }

    PSVECScale(&fwd, &tmp, f1);
    PSVECAdd(&center, &tmp, &hc.start);
    out[count++] = hc;
    PSVECSubtract(&center, &tmp, &hc.start);
    out[count++] = hc;
    return count;
}


extern void func_80117840(void *vec, s32 a, void *b, f32 f1, f32 f2);
extern s32 func_801515f4(void);
extern f32 func_80119000(void);
extern f32 func_80118fc0(void);
extern f32 func_80118f80(void);


typedef struct MhCheckEntry {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    u8 pad30[0xc];
    f32 dist;
    u8 pad40[4];
    void *hitObj;
} MhCheckEntry; // size 0x48

void func_80143064(Vec3 *vec, s32 a, u8 *npc, f32 f1, f32 f2);
void *func_801404a0(u8 *param, Vec3 *outPos, f32 extraH);

void func_80143064(Vec3 *vec, s32 a, u8 *npc, f32 f1, f32 f2) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        func_80117840(vec, a, npc, f1, f2);
        return;
    }
    if (*(u16 *)(mp + 0x2c) == 0xe && func_80171dc4() == 0 && func_801515f4() != 0) {
        *(u32 *)(mp + 4) |= 0x20000U;
    }
    marioChgMotSub(9, 1);
    if (npc != NULL && (u32)(*(s32 *)(npc + 0x49c) - 0x14e) <= 1U) {
        *(u32 *)(mp + 4) |= 0x02000000U;
    }
    if (a != 0) {
        Vec3 norm;
        Vec3 grav;
        if (PSVecSquareMag(vec)) {
            PSVECNormalize(vec, &norm);
        } else {
            Vec3 def = {1.0f, 0.0f, 0.0f};
            norm = def;
        }
        marioGravityDotProduct(&norm, &grav);
        *(f32 *)(mp + 0x148) = f1 + f2;
        if (*(f32 *)(mp + 0x148) < func_80119000()) {
            *(f32 *)(mp + 0x15c) = func_80119000();
            if (*(f32 *)(mp + 0x148) > func_80118fc0()) {
                f32 base = func_80118fc0();
                f32 span = func_80119000() - base;
                f32 val = 1440.0f * ((*(f32 *)(mp + 0x148) - func_80118fc0()) / span) + 480.0f;
                *(f32 *)(mp + 0x3d0) = val;
                if (val > 1440.0f) {
                    *(f32 *)(mp + 0x3d0) = 1440.0f;
                }
            } else {
                *(f32 *)(mp + 0x3d0) = 480.0f * (*(f32 *)(mp + 0x148) / func_80118fc0());
                if (*(f32 *)(mp + 0x3d0) > 480.0f) {
                    *(f32 *)(mp + 0x3d0) = 480.0f;
                }
            }
        } else {
            *(f32 *)(mp + 0x15c) = *(f32 *)(mp + 0x148);
            *(f32 *)(mp + 0x3d0) = 1440.0f;
        }
        {
            f32 ang = angleABf(0.0f, 0.0f, grav.x, grav.z);
            *(f32 *)(mp + 0x178) = ang;
            ang = (f32)(f64)ang;
            *(f32 *)(mp + 0x174) = ang;
            *(f32 *)(mp + 0x3c8) = ang;
            *(f32 *)(mp + 0x3c4) = ang;
        }
    } else {
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x15c) = func_80118f80();
        *(f32 *)(mp + 0x3d0) = 0.0f;
    }
}

void *func_801404a0(u8 *param, Vec3 *outPos, f32 extraH) {
    MhCheckEntry checks[16];
    f32 offsets[16];
    Vec3 basePos;
    Vec3 downDir;
    Vec3 fwdDir;
    Vec3 bestPos;
    Vec3 tmp;
    f32 s, c;
    f32 rayLen;
    f32 halfH;
    f32 bestDist;
    f32 radius;
    u32 mask;
    void *bestObj;
    s32 i;
    s32 count;
    f32 baseDot;

    marioGetPtr();
    radius = 0.5f * (0.75f * *(f32 *)(param + 0x70));
    halfH = 0.5f * *(f32 *)(param + 0x74);
    rayLen = 0.1f + (halfH + extraH);
    PSVECScale((const Vec3 *)(param + 0x88), &tmp, halfH);
    PSVECAdd((const Vec3 *)(param + 0x14), &tmp, &basePos);
    PSVECScale((const Vec3 *)(param + 0x88), &downDir, -1.0f);
    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;

    sincosf(reviseAngle(180.0f + *(f32 *)(param + 0x54)), &s, &c);
    PSVECScale((const Vec3 *)(param + 0x7c), &fwdDir, s);
    PSVECScale((const Vec3 *)(param + 0x94), &tmp, c);
    PSVECAdd(&fwdDir, &tmp, &fwdDir);

    offsets[0] = 0.0f;
    count = 1;
    {
        f32 d = 25.0f;
        while (d < radius) {
            offsets[count] = d;
            d += 25.0f;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        PSVECScale(&fwdDir, &tmp, offsets[i]);
        PSVECAdd(&basePos, &tmp, &checks[i].start);
        checks[i].dir = downDir;
        checks[i].dist = rayLen;
        checks[i].flags = mask;
    }
    func_800710b4(checks, count, (s32 (*)(u8 *, u8 *))func_8013f360, radius);

    baseDot = PSVECDotProduct((const Vec3 *)(param + 0x88), (const Vec3 *)(param + 0x14));
    bestDist = 10000.0f;
    bestObj = NULL;
    for (i = 0; i < count; i++) {
        if (checks[i].hitObj != NULL) {
            f32 diff = baseDot - PSVECDotProduct((const Vec3 *)(param + 0x88), &checks[i].hitPos);
            if (diff > 5.0f && diff < extraH && bestDist > checks[i].dist) {
                bestDist = checks[i].dist;
                bestPos = checks[i].hitPos;
                bestObj = checks[i].hitObj;
            }
        }
    }
    if (bestObj != NULL) {
        *outPos = bestPos;
        return bestObj;
    }
    *outPos = *(Vec3 *)(param + 0x14);
    return NULL;
}


extern void __assert2(const char *, s32, const char *, const char *, ...);
extern const char lbl_80334174[];
extern f32 marioGameGetSpeedScale(void);
extern void *func_80135708(void *, void *, void *, f32, f32);
extern void func_80131ee8(void);
extern s32 func_8012b4ac(void);
extern f32 func_80118f40(void);

typedef struct {
    u8 pad[0x3c];
    f32 dist;
    u8 pad2[4];
    void *hitObj;
} MHCheckEntry;

f32 func_8013bf1c(void);
f32 func_8013bf1c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 pos;
    MHCheckEntry checks[20];
    f32 rad;
    s32 count;
    s32 i;
    f32 best;
    rad = 0.5f * (0.3f * *(f32 *)(mp + 0x1a4));
    pos.x = *(f32 *)(mp + 0x5c);
    pos.y = *(f32 *)(mp + 0x60);
    pos.z = *(f32 *)(mp + 0x64);
    {
        f32 base = 50.0f;
        count = func_80137180(mp, (HitCheck72 *)checks, &pos, rad, 1.0f, base + 1000.0f);
    }
    if (count > 20) {
        __assert2(lbl_80334174, 0x16e1, lbl_80334174 + 0x18c, lbl_80334174 + 0x175, count);
    }
    func_800710b4((void *)checks, count, (s32 (*)(u8 *, u8 *))func_80132f88, rad);
    best = 10000.0f;
    for (i = 0; i < count; i++) {
        if (checks[i].hitObj != NULL && best > checks[i].dist) {
            best = checks[i].dist;
        }
    }
    return best;
}

void func_80133b48(void);
void func_80133b48(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 isMap = (strcmp((const char *)((u8 *)gp + 0x44), lbl_80334174 + 0x73) == 0);
    f32 vy = *(f32 *)(mp + 0x14f0) + (*(f32 *)(mp + 0x1358) * *(f32 *)(mp + 0x148) + *(f32 *)(mp + 0x14e8));
    vy *= marioGameGetSpeedScale();
    Vec3 outPos;
    f32 out1;
    f32 out2;
    void *hit;
    if (vy > -1.0f) {
        vy = -1.0f;
    }
    if (isMap != 0) {
        hit = (void *)func_80135708(&outPos, &out1, &out2, 1.0f, vy);
    } else {
        hit = (void *)func_80134dd8(&outPos, &out1, &out2, 1.0f, vy);
    }
    if (hit != NULL) {
        *(void **)(mp + 0x1c4) = hit;
        if (isMap == 0 && *(f32 *)(mp + 0x1358) <= 0.0f) {
            *(f32 *)(mp + 0x60) = outPos.y;
        }
        if (isMap != 0) {
            *(f32 *)(mp + 0x60) = outPos.y;
        }
    }
}

static inline s32 mh_get_count(void) {
    u8 *m = (u8 *)marioGetPtr();
    if ((s32)*(u8 *)(m + 0x38) != 2) {
        return 1;
    }
    if (*(u32 *)m & 0x40000000U) {
        return 3;
    }
    {
        u8 *m2 = (u8 *)marioGetPtr();
        s32 flag;
        if (*(u32 *)m2 & 0x40000000U) {
            flag = 1;
        } else if (*(u32 *)(m2 + 4) & 0x4000U) {
            flag = 1;
        } else if (*(u16 *)(m2 + 0x2c) == 0x27) {
            flag = 1;
        } else {
            flag = (*(u32 *)m2 & 0x00100000U) != 0;
        }
        return flag ? 1 : 2;
    }
}

f32 func_80132b48(s32 idx);
f32 func_80132b48(s32 idx) {
    u8 *mp = (u8 *)marioGetPtr();
    if (idx >= mh_get_count()) {
        __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
    }
    switch (idx) {
        case 0: {
            u8 *m = (u8 *)marioGetPtr();
            f32 h = *(f32 *)(m + 0x198);
            if (*(u32 *)(m + 4) & 0x4000U) {
                return h;
            }
            return h * *(f32 *)(m + 0xc0);
        }
        case 1: {
            u32 f = *(u32 *)mp;
            f32 h;
            if (f & 0x40000000U) {
                h = 220.0f;
            } else {
                h = 35.0f * *(f32 *)(mp + 0xc0);
            }
            if (f & 0x02000000U) {
                h = 0.4f * h;
            }
            return h;
        }
        default:
            return 160.0f;
    }
}

f32 func_801318f8(void);
f32 func_801318f8(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (mh_get_count() > 1) {
        f32 d;
        func_80131ee8();
        d = PSVECDotProduct(mp + 0x1370, mp + 0x74);
        {
            u8 *mp2 = (u8 *)marioGetPtr();
            f32 h;
            if (mh_get_count() <= 1) {
                __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
            }
            {
                u32 f = *(u32 *)mp2;
                if (f & 0x40000000U) {
                    h = 220.0f;
                } else {
                    h = 35.0f * *(f32 *)(mp2 + 0xc0);
                }
                if (f & 0x02000000U) {
                    h = 0.4f * h;
                }
            }
            return d + h;
        }
    }
    {
        u8 *m = (u8 *)marioGetPtr();
        f32 h = *(f32 *)(m + 0x198);
        if (*(u32 *)(m + 4) & 0x4000U) {
            return h;
        }
        return h * *(f32 *)(m + 0xc0);
    }
}

f32 func_8013294c(s32 idx);
f32 func_8013294c(s32 idx) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 w;
    if (idx >= mh_get_count()) {
        __assert2(lbl_80334174, 0x36f, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
    }
    switch (idx) {
        case 0: {
            u8 *m1 = (u8 *)marioGetPtr();
            u8 *m2 = (u8 *)marioGetPtr();
            if (*(u32 *)(m2 + 4) & 0x4000U) {
                w = *(f32 *)(m2 + 0x194);
            } else {
                w = *(f32 *)(m2 + 0x194) * *(f32 *)(m2 + 0xbc);
            }
            if (*(s8 *)(m1 + 0x38) == 0 || *(s8 *)(m1 + 0x38) == 3) {
                switch (*(u16 *)(m1 + 0x2c)) {
                    case 3:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                        w += 10.0f;
                        break;
                    case 0xe:
                        if (func_80171dc4() != 0) {
                            w += 10.0f;
                        }
                        break;
                }
            }
            if (func_8016bba4() != 0) {
                w *= 1.5f;
            }
            break;
        }
        case 1: {
            u32 f = *(u32 *)mp;
            if (f & 0x40000000U) {
                w = 250.0f;
            } else {
                w = 32.0f * *(f32 *)(mp + 0xbc);
            }
            if (f & 0x02000000U) {
                w = 0.4f * w;
            }
            if (func_8016bba4() != 0) {
                w *= 1.5f;
            }
            break;
        }
        default:
            w = 130.0f;
            break;
    }
    return w;
}

f32 func_801341cc(u8 *mp, u8 *outFlag);
f32 func_801341cc(u8 *mp, u8 *outFlag) {
    f32 res;
    *outFlag = 0;
    if (*(u32 *)mp & 0x00100000U) {
        res = 0.425f * (*(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc));
    } else if (*(u32 *)(mp + 4) & 0x00800000U) {
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            res = 0.375f * (*(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc));
        } else {
            res = 0.375f * (36.0f * *(f32 *)(mp + 0xbc));
        }
        *outFlag = 1;
    } else if (*(u32 *)mp & 0x40000000U) {
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            res = 100.0f;
        } else {
            res = 75.0f;
        }
    } else if (func_8012b4ac() != 0 && !(*(u32 *)(mp + 4) & 0x4000U)) {
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                res = 5.0f;
                break;
            case 1:
                res = 4.5f;
                break;
            case 2:
                res = 9.5f;
                break;
            case 3:
                res = 4.0f;
                break;
        }
        if (*(u32 *)mp & 0x02000000U) {
            res = 0.4f * res;
        }
    } else {
        res = 0.375f * (*(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc));
        if (res < 12.5f && !(*(u32 *)(mp + 4) & 0x4000U) && !(*(f32 *)(mp + 0x50)) && !(*(u32 *)mp & 0x02000000U)) {
            f32 scale = 60.0f / (f32)(*(s32 *)((u8 *)gp + 4));
            f32 spd;
            if (*(u32 *)(mp + 8) & 0x01000000U) {
                spd = 0.5f * (1.0f + *(f32 *)(mp + 0x14c));
            } else {
                spd = 1.0f + func_80118f40();
            }
            if (*(f32 *)(mp + 0x11c) > spd * scale) {
                res = 12.5f;
                *outFlag = 1;
            }
        }
    }
    return res;
}


extern const char *hitGetName(void *);
extern char *strstr(const char *, const char *);
extern s32 strncmp(const char *, const char *, u32);
extern void func_8009461c(s32, f32, f32, f32, f32, f32, f32);
extern void spsndSFX_pit(s32, s32);

static inline f32 mh_get_height_inline(s32 idx) {
    u8 *mp = (u8 *)marioGetPtr();
    if (idx >= mh_get_count()) {
        __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
    }
    switch (idx) {
        case 0: {
            u8 *m = (u8 *)marioGetPtr();
            f32 h = *(f32 *)(m + 0x198);
            if (*(u32 *)(m + 4) & 0x4000U) {
                return h;
            }
            return h * *(f32 *)(m + 0xc0);
        }
        case 1: {
            u32 f = *(u32 *)mp;
            f32 h;
            if (f & 0x40000000U) {
                h = 220.0f;
            } else {
                h = 35.0f * *(f32 *)(mp + 0xc0);
            }
            if (f & 0x02000000U) {
                h = 0.4f * h;
            }
            return h;
        }
        default:
            return 160.0f;
    }
}

void func_801326c8(s32 idx, Vec3 *out);
void func_801326c8(s32 idx, Vec3 *out) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 base;
    Vec3 up;
    if (idx >= mh_get_count()) {
        __assert2(lbl_80334174, 0x351, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
    }
    switch (idx) {
        case 0:
            PSVECAdd(mp + 0x5c, mp + 0x68, &base);
            break;
        case 1:
            PSVECAdd(mp + 0x5c, mp + 0x74, &base);
            break;
        default:
            PSVECAdd(mp + 0x5c, mp + 0x80, &base);
            break;
    }
    PSVECScale(mp + 0x1370, &up, 0.5f * mh_get_height_inline(idx));
    PSVECAdd(&base, &up, out);
}

typedef struct {
    u32 unk_00;
    u32 flags;
    u32 unk_08;
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    s32 unk_40;
    void *unk_44;
} MHVecFilter;

s32 func_80133000(Vec3 *pos, Vec3 *dir, Vec3 *outPos, Vec3 *outNorm, f32 *outDist);
s32 func_80133000(Vec3 *pos, Vec3 *dir, Vec3 *outPos, Vec3 *outNorm, f32 *outDist) {
    u8 *mp = (u8 *)marioGetPtr();
    MHVecFilter f;
    s32 hit;
    f.pos = *pos;
    f.dir = *dir;
    f.dist = *outDist;
    if (camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
        f.flags = 0x40000000U;
    } else {
        f.flags = 0x20000000U;
    }
    if (func_80176a10() != 0) {
        hit = (s32)hitCheckVecFilter(&f, (s32 (*)(u8 *, u8 *))func_80132eb4);
    } else {
        hit = (s32)hitCheckVecFilter(&f, (s32 (*)(u8 *, u8 *))func_80132d7c);
    }
    if (hit == 0) {
        return 0;
    }
    *outDist = (f32)(s32)(1000.0f * f.dist + (f.dist >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    if (outPos != NULL) {
        *outPos = f.hitPos;
        outPos->x = (f32)(s32)(1000.0f * outPos->x + (outPos->x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        outPos->y = (f32)(s32)(1000.0f * outPos->y + (outPos->y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        outPos->z = (f32)(s32)(1000.0f * outPos->z + (outPos->z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
    }
    if (outNorm != NULL) {
        *outNorm = f.hitNorm;
    }
    return hit;
}

void func_80138260(f32 spd, f32 dir);
void func_80138260(f32 spd, f32 dir) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 rawSpd = spd / marioGameGetSpeedScale();
    *(f32 *)(mp + 0x220) = 1000.0f;
    if (rawSpd) {
        if (*(f32 *)(mp + 0x1b0) < rawSpd) {
            *(f32 *)(mp + 0x1b0) = rawSpd;
            if (func_801381b4() != 0) {
                *(f32 *)(mp + 0x1b4) = *(f32 *)(mp + 0x16c);
            }
            *(f32 *)(mp + 0x1b8) = 14.0f;
        } else {
            *(f32 *)(mp + 0x1b8) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x1b8) <= 0.0f) {
                *(f32 *)(mp + 0x1b8) = 0.0f;
                *(f32 *)(mp + 0x1b0) = rawSpd;
                if (func_801381b4() != 0) {
                    *(f32 *)(mp + 0x1b4) = *(f32 *)(mp + 0x16c);
                }
            }
        }
        *(f32 *)(mp + 0x174) = *(f32 *)(mp + 0x1b4);
    } else {
        *(f32 *)(mp + 0x1b0) = 0.0f;
    }
    if (!spd) {
        func_801384f8(dir);
        return;
    }
    {
        Vec3 pos;
        f32 outDist;
        f32 outAngle;
        f32 outAttr;
        void *hit;
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        *(void **)(mp + 0x210) = NULL;
        hit = func_80138b38(&pos, &outDist, &outAngle, &outAttr, spd, dir, *(f32 *)(mp + 0x1a4));
        if (hit != NULL) {
            if (*(void **)(mp + 0x210) != NULL) {
                *(void **)(mp + 0x1c0) = *(void **)(mp + 0x210);
            } else {
                *(void **)(mp + 0x1c0) = hit;
            }
            *(f32 *)(mp + 0x220) = outDist;
            *(f32 *)(mp + 0x218) = outAngle;
            *(void **)(mp + 0x1d0) = hit;
            if (hitGetAttr(*(void **)(mp + 0x1c0)) & 0x400U) {
                *(f32 *)(mp + 0x230) = outAttr;
            }
            {
                const char *pat = lbl_80334174 + 0x186;
                strstr(hitGetName(hit), pat);
            }
            {
                s32 limit = (*(s32 *)((u8 *)gp + 4) * 20) / 60;
                s8 cnt = (s8)(*(s8 *)(mp + 0x3b) + 1);
                *(s8 *)(mp + 0x3b) = cnt;
                if (cnt >= limit) {
                    *(s8 *)(mp + 0x3b) = (s8)limit;
                }
            }
            *(void **)(mp + 0x1cc) = hit;
            *(f32 *)(mp + 0x5c) = pos.x;
            *(f32 *)(mp + 0x60) = pos.y;
            *(f32 *)(mp + 0x64) = pos.z;
        } else {
            *(f32 *)(mp + 0x5c) = pos.x;
            *(f32 *)(mp + 0x60) = pos.y;
            *(f32 *)(mp + 0x64) = pos.z;
            *(s8 *)(mp + 0x3b) = 0;
        }
        if (func_8013810c() != 0) {
            *(void **)(mp + 0x1bc) = *(void **)(mp + 0x1c0);
        }
        {
            u8 *m2 = (u8 *)marioGetPtr();
            f32 h = *(f32 *)(m2 + 0x198);
            if (!(*(u32 *)(m2 + 4) & 0x4000U)) {
                h *= *(f32 *)(m2 + 0xc0);
            }
            func_8013a9ac((Vec3 *)(mp + 0x5c), spd, dir, *(f32 *)(mp + 0x1a4), h);
        }
    }
}

static inline f32 mh_get_mario_h(void) {
    u8 *m = (u8 *)marioGetPtr();
    f32 h = *(f32 *)(m + 0x198);
    if (*(u32 *)(m + 4) & 0x4000U) {
        return h;
    }
    return h * *(f32 *)(m + 0xc0);
}

f32 func_80138894(f32 *arr, s32 maxCnt, s32 *outCnt);
f32 func_80138894(f32 *arr, s32 maxCnt, s32 *outCnt) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 cnt = 2;
    if (*(u32 *)mp & 0x40000000U) {
        arr[0] = 11.0f;
        cnt = 1;
    } else if (*(u16 *)(mp + 0x2c) == 4) {
        arr[0] = 0.72f * mh_get_mario_h();
        arr[1] = 11.0f;
        if (*(u32 *)mp & 0x02000000U) {
            arr[0] = 0.4f * arr[0];
            arr[1] = 0.4f * arr[1];
        }
        if (*(f32 *)(mp + 0x50) || *(u16 *)(mp + 0x2c) == 0x45) {
            *outCnt = 3;
            arr[2] = 2.0f;
        }
    } else if (*(u32 *)(mp + 4) & 0x4000U) {
        arr[0] = mh_get_mario_h();
        arr[1] = 2.0f;
    } else {
        arr[0] = 28.08f;
        arr[1] = 11.0f;
        if (*(u32 *)mp & 0x02000000U) {
            arr[0] = 0.4f * arr[0];
            arr[1] = 0.4f * arr[1];
        }
        if (mh_get_mario_h() < 11.0f || *(f32 *)(mp + 0x50) ||
            *(u16 *)(mp + 0x2c) == 0x45 || *(u16 *)(mp + 0x2c) == 0xd ||
            *(u16 *)(mp + 0x2c) == 0x46 || *(u16 *)(mp + 0x2c) == 0x4a ||
            (*(u16 *)(mp + 0x2c) == 0x4c && strncmp(*(const char **)(mp + 0x1c), lbl_80334174 + 0x6b, 3) == 0)) {
            arr[2] = 2.0f;
            cnt = 3;
        }
    }
    {
        f32 y = arr[0] + 25.0f;
        f32 base = arr[cnt - 1];
        s32 i;
        for (i = cnt; i < maxCnt; i++) {
            if (y > mh_get_mario_h()) {
                break;
            }
            arr[i] = y;
            y += 25.0f;
            cnt++;
        }
        *outCnt = cnt;
        return arr[cnt - 1] - base;
    }
}

static inline f32 mh_get_part2_h_b12(u8 *mp) {
    u8 *m = (u8 *)marioGetPtr();
    u32 f = *(u32 *)m;
    f32 mh;
    if (f & 0x40000000U) {
        mh = 220.0f;
    } else {
        mh = 35.0f;
        if (f & 0x02000000U) {
            mh = 0.4f * mh;
        }
    }
    return *(f32 *)(mp + 0xc0) * mh;
}

extern f32 compAngle(f32, f32);
void * func_80138b38(Vec3 * pos, f32 * outDist, f32 * outAngle, f32 * outY, f32 speed, f32 angle, f32 width) {
    u8 * mp = (u8 *)marioGetPtr();
    void * hitAny = NULL;
    s32 useMoveVec = 1;
    void * firstHit = NULL;
    s32 isSlim;
    f32 sinA, cosA;
    Vec3 dir;
    u32 mask;
    s32 part;
    f32 moveX[3];
    f32 moveZ[3];
    f32 offsets[16];
    s32 cnt;
    MarioHitCheckMulti hc[16];

    if (mh_get_count() > 1) {
        if (__fabsf(compAngle(func_8015051c(*(f32 *)(mp + 0x180)), angle)) < 90.0f) {
            useMoveVec = 0;
        }
    }

    isSlim = func_80176a10();
    sincosf(angle, &sinA, &cosA);
    {
        f32 c = cosA;
        f32 s = sinA;
        u8 * m = (u8 *)marioGetPtr();
        Vec3 tmp;
        PSVECScale((Vec3 *)(m + 0x1364), &dir, s);
        PSVECScale((Vec3 *)(m + 0x137c), &tmp, c);
        PSVECAdd(&dir, &tmp, &dir);
    }
    dir.x = (f32)(s32)(10000.0f * dir.x + (dir.x > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.y = (f32)(s32)(10000.0f * dir.y + (dir.y > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.z = (f32)(s32)(10000.0f * dir.z + (dir.z > 0.0f ? 0.5f : -0.5f)) / 10000.0f;

    mask = camCheck3d(*(s32 *)(mp + 0x120)) ? 0x40000000U : 0x20000000U;

    for (part = 3; part > 0; part--) {
        f32 margin, halfH;
        Vec3 partOff, basePos;
        f32 rayDist;
        s32 i;
        void * bestHit;
        f32 bestDist;
        Vec3 bestNorm;
        void * sideHit;

        moveX[part - 1] = 0.0f;
        moveZ[part - 1] = 0.0f;

        if (part == 3) {
            f32 y;
            if (mh_get_count() < 3) {
                continue;
            }
            if (*(f32 *)(mp + 0x1a4) > *(f32 *)(mp + 0x194)) {
                margin = 65.0f;
            } else {
                margin = 0.5f * ((130.0f * *(f32 *)(mp + 0x1a4)) / *(f32 *)(mp + 0x194));
            }
            cnt = 0;
            y = 0.0f;
            while (cnt < 16 && y <= 160.0f) {
                offsets[cnt] = y;
                cnt++;
                y += 25.0f;
            }
            halfH = 0.5f * y;
            partOff = *(Vec3 *)(mp + 0x80);
        } else if (part == 2) {
            f32 y;
            f32 h;
            if (mh_get_count() < 2) {
                continue;
            }
            if (*(f32 *)(mp + 0x1a4) > *(f32 *)(mp + 0x194)) {
                u8 * m = (u8 *)marioGetPtr();
                u32 f = *(u32 *)m;
                if (f & 0x40000000U) {
                    h = 250.0f;
                } else {
                    h = 32.0f;
                    if (f & 0x02000000U) {
                        h = 0.4f * h;
                    }
                }
                margin = 0.5f * h;
            } else {
                u8 * m = (u8 *)marioGetPtr();
                u32 f = *(u32 *)m;
                if (f & 0x40000000U) {
                    h = 250.0f;
                } else {
                    h = 32.0f;
                    if (f & 0x02000000U) {
                        h = 0.4f * h;
                    }
                }
                margin = 0.5f * ((*(f32 *)(mp + 0x1a4) * h) / *(f32 *)(mp + 0x194));
            }
            cnt = 0;
            y = 0.0f;
            while (cnt < 16 && y <= mh_get_part2_h_b12(mp)) {
                offsets[cnt] = y;
                cnt++;
                y += 25.0f;
            }
            halfH = 0.5f * y;
            partOff = *(Vec3 *)(mp + 0x74);
        } else {
            margin = 0.5f * width;
            halfH = 0.5f * func_80138894(offsets, 16, &cnt);
            partOff = *(Vec3 *)(mp + 0x68);
        }

        PSVECAdd(pos, &partOff, &basePos);
        rayDist = margin + speed;
        for (i = 0; i < cnt; i++) {
            Vec3 upOff;
            PSVECScale((Vec3 *)(mp + 0x1370), &upOff, offsets[i]);
            PSVECAdd(&basePos, &upOff, &hc[i].pos);
            hc[i].dir = dir;
            hc[i].dist = rayDist;
            hc[i].unk40 = 0;
            hc[i].mask = mask;
        }
        if (func_80176a10() != 0) {
            func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132eb4, halfH);
        } else {
            func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132d7c, halfH);
        }
        *(s32 *)(mp + 0x75c) = cnt;
        bestHit = NULL;
        *outY = -10000.0f;
        {
            u8 * pHit = mp;
            u8 * pPos = mp;
            for (i = 0; i < cnt; i++, pHit += 4, pPos += 0xc) {
                void * hit = hc[i].hit;
                if (hit != NULL) {
                    Vec3 gNorm;
                    marioGravityDotProduct(&hc[i].hitNorm, &gNorm);
                    if (angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y) < 50.0f &&
                        !(*(u32 *)(mp + 4) & 0x00400000U)) {
                        hit = NULL;
                    }
                }
                if (isSlim != 0 && hit != NULL) {
                    hit = NULL;
                }
                if ((*(u32 *)(mp + 4) & 0x00004000U) && hit != NULL && (hitGetAttr(hit) & 0x10U)) {
                    hit = NULL;
                }
                if (firstHit == NULL) {
                    *(void **)(pHit + 0x694) = hit;
                    *(Vec3 *)(pPos + 0x760) = hc[i].pos;
                }
                if (hit != NULL && (bestHit == NULL || hc[i].dist < bestDist)) {
                    bestHit = hit;
                    bestNorm = hc[i].hitNorm;
                    bestDist = hc[i].dist;
                    if ((hitGetAttr(hit) & 0x400U) && *outY < hc[i].hitPos.y) {
                        *outY = hc[i].hitPos.y;
                    }
                }
            }
        }
        if (bestHit != NULL) {
            f32 nx = PSVECDotProduct((Vec3 *)(mp + 0x1364), &bestNorm);
            f32 nz = PSVECDotProduct((Vec3 *)(mp + 0x137c), &bestNorm);
            f32 vx, vz, dot, rx, rz;
            *outAngle = angleABf(0.0f, 0.0f, nx, nz);
            vx = sinA * speed;
            vz = cosA * speed;
            dot = vx * nx + vz * nz;
            rx = 0.5f * (vx - dot * nx);
            rz = 0.5f * (vz - dot * nz);
            if (bestDist > margin) {
                f32 rem = bestDist - margin;
                rx += sinA * rem;
                rz += cosA * rem;
            }
            moveX[part - 1] = rx;
            moveZ[part - 1] = rz;
        }
        {
            f32 s2, c2;
            Vec3 sideDir, tmp;
            sincosf(45.0f + angle, &s2, &c2);
            PSVECScale((Vec3 *)(mp + 0x1364), &sideDir, s2);
            PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c2);
            PSVECAdd(&sideDir, &tmp, &sideDir);
            for (i = 0; i < cnt; i++) {
                hc[i].dir = sideDir;
                hc[i].dist = margin;
            }
            sideHit = func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132d7c, halfH);
            if (sideHit != NULL) {
                sincosf(angle - 45.0f, &s2, &c2);
                PSVECScale((Vec3 *)(mp + 0x1364), &sideDir, s2);
                PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c2);
                PSVECAdd(&sideDir, &tmp, &sideDir);
                for (i = 0; i < cnt; i++) {
                    hc[i].dir = sideDir;
                    hc[i].dist = margin;
                }
                sideHit = func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132d7c, halfH);
            }
            if (isSlim != 0) {
                sideHit = NULL;
            }
            if (sideHit != NULL && hitAny == NULL) {
                hitAny = sideHit;
            }
        }
        if (bestHit != NULL) {
            if (sideHit == NULL) {
                *outDist = margin;
            } else {
                *outDist = 0.0f;
            }
            if (firstHit == NULL) {
                firstHit = bestHit;
            }
        }
    }

    if (firstHit != NULL) {
        f32 dx = moveX[0] + moveX[1] + moveX[2];
        f32 dz = moveZ[0] + moveZ[1] + moveZ[2];
        f32 dsq;
        dx = (f32)(s32)(1000.0f * dx + (dx >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dz = (f32)(s32)(1000.0f * dz + (dz >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dsq = dx * dx + dz * dz;
        if (((f32)(s32)(1000.0f * dsq + (dsq >= 0.0f ? 0.5f : -0.5f)) / 1000.0f) != 0.0f && hitAny == NULL) {
            f32 len = (f32)sqrt(dsq);
            f32 moveAng = angleABf(0.0f, 0.0f, dx, dz);
            f32 limit;
            if (useMoveVec == 0) {
                f32 s, c;
                Vec3 fdir, tmp, base, diff;
                u8 * m;
                u8 * m2;
                u32 f;
                f32 h;
                sincosf(angle, &s, &c);
                PSVECScale((Vec3 *)(mp + 0x1364), &fdir, s);
                PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c);
                PSVECAdd(&fdir, &tmp, &fdir);
                m = (u8 *)marioGetPtr();
                if (mh_get_count() <= 1) {
                    __assert2(lbl_80334174, 0x351, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
                }
                PSVECAdd((Vec3 *)(m + 0x5c), (Vec3 *)(m + 0x74), &base);
                m2 = (u8 *)marioGetPtr();
                if (mh_get_count() <= 1) {
                    __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
                }
                f = *(u32 *)m2;
                if (f & 0x40000000U) {
                    h = 220.0f;
                } else {
                    h = 35.0f * *(f32 *)(m2 + 0xc0);
                }
                if (f & 0x02000000U) {
                    h = 0.4f * h;
                }
                PSVECScale((Vec3 *)(m + 0x1370), &tmp, 0.5f * h);
                PSVECAdd(&base, &tmp, &diff);
                PSVECSubtract(&diff, pos, &diff);
                limit = __fabsf(PSVECDotProduct(&diff, &fdir)) + 0.5f * func_8013294c(1);
            } else {
                limit = moveX[0] * moveX[0] + moveZ[0] * moveZ[0];
                if (limit != 0.0f) {
                    limit = (f32)sqrt(limit);
                }
            }
            if (__fabsf(compAngle(moveAng, angle)) < 90.0f && len > limit) {
                f32 scale = limit / len;
                dx *= scale;
                dz *= scale;
            }
            {
                MarioHitCheckMulti ray;
                Vec3 upOff;
                PSVECScale((Vec3 *)(mp + 0x1370), &upOff, offsets[0]);
                PSVECAdd(pos, &upOff, &ray.pos);
                ray.dir.x = dx;
                ray.dir.y = 0.0f;
                ray.dir.z = dz;
                ray.dist = PSVecMag(&ray.dir);
                if (ray.dist != 0.0f) {
                    PSVECNormalize(&ray.dir, &ray.dir);
                    ray.mask = marioCheck3d() == 0 ? 0x20000000U : 0x40000000U;
                    if (hitCheckVecFilter(&ray, (s32 (*)(u8 *, u8 *))func_80132d7c) == NULL) {
                        Vec3 step;
                        PSVECScale((Vec3 *)(mp + 0x1364), &step, dx);
                        PSVECAdd(pos, &step, pos);
                        PSVECScale((Vec3 *)(mp + 0x137c), &step, dz);
                        PSVECAdd(pos, &step, pos);
                    }
                }
            }
        }
        return firstHit;
    }

    if (hitAny != NULL) {
        return NULL;
    }
    {
        Vec3 step;
        PSVECScale((Vec3 *)(mp + 0x1364), &step, speed * sinA);
        PSVECAdd(pos, &step, pos);
        PSVECScale((Vec3 *)(mp + 0x137c), &step, speed * cosA);
        PSVECAdd(pos, &step, pos);
    }
    return NULL;
}

typedef struct {
    u32 unk_00;
    u32 flags1;
    u32 flags2;
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    s32 marioId;
    void *hitObj;
} MHCheckFull;

s32 func_8013e98c(u8 *node, s32 sfxType);
s32 func_8013e98c(u8 *node, s32 sfxType) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 down = {0.0f, -1.0f, 0.0f};
    u32 mask;
    u8 *head = node;
    s32 count = 0;
    f32 heights[20];
    MHCheckFull checks[20];
    s32 i;
    if (camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
        mask = 0x40000000U;
    } else {
        mask = 0x20000000U;
    }
    while (count < 20 && node != NULL) {
        Vec3 start;
        if (*(u32 *)node & 0x30U) {
            f32 h = *(f32 *)(node + 0x78);
            heights[count] = (h >= 0.0f) ? h : -h;
        } else {
            heights[count] = 0.0f;
        }
        start.x = *(f32 *)(node + 0x14);
        start.y = 10.0f + *(f32 *)(node + 0x18);
        start.z = *(f32 *)(node + 0x1c);
        checks[count].start = start;
        checks[count].dir = down;
        checks[count].dist = 20.0f;
        checks[count].marioId = *(s32 *)(mp + 0x18);
        checks[count].flags1 = mask;
        checks[count].flags2 = 0x200;
        count++;
        node = *(u8 **)(node + 0xb4);
    }
    func_800710b4(checks, count, (s32 (*)(u8 *, u8 *))func_8013c01c, 30.0f);
    node = head;
    for (i = 0; i < count; i++, node = *(u8 **)(node + 0xb4)) {
        if (checks[i].hitObj != NULL) {
            if (checks[i].hitPos.y - *(f32 *)(node + 0x18) < 0.0f) {
                *(u32 *)node &= ~0x200U;
            } else if (checks[i].dist <= 10.0f + heights[i]) {
                if (!(*(u32 *)node & 0x200U)) {
                    s32 sfx;
                    func_8009461c(0, *(f32 *)(node + 0x14), checks[i].hitPos.y, *(f32 *)(node + 0x1c), 0.5f, 0.5f, 0.5f);
                    if (sfxType == 2) {
                        sfx = spsndSFXOn_3D(lbl_80334174 + 0x1df, (Vec3 *)(node + 0x14));
                    } else {
                        sfx = spsndSFXOn_3D(lbl_80334174 + 0x1af, (Vec3 *)(node + 0x14));
                    }
                    spsndSFX_pit(sfx, 0x1000);
                    *(u32 *)node |= 0x200U;
                }
            } else {
                *(u32 *)node &= ~0x200U;
            }
        } else {
            *(u32 *)node &= ~0x200U;
        }
    }
    return count;
}

extern s32 func_80134404(u8 *mp, HitCheck72 *checks, u8 flag, Vec3 *dir, f32 radius, f32 dist2, f32 dist1);
extern s32 func_8016a794(void);
extern void *func_80135c50(f32 *outY, f32 *outUnk, f32 *outAng, f32 f1);
extern void marioSetFallPara(void);
extern s32 func_8012b218(s32 arg0);
extern void marioChgPose(const char *name);
extern void func_80113524(void);

s32 func_8013a464(HitCheck72 *checks, s32 maxChecks, s32 numAngles, f32 *heights, s32 numHeights, Vec3 *basePos, s32 buildDirs, Vec3 *outPush, f32 startAng, f32 rayDist);
void *func_8014093c(u8 *work, Vec3 *pos, Vec3 *outNorm, f32 f1, f32 ang, f32 stepH);
void *func_801361fc(Vec3 *outPos, f32 f1, f32 f2);
void func_801335bc(void);

static inline void mhCalcSlope(Vec3 *norm, u8 *mpOut) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 g;
    marioGravityDotProduct(norm, &g);
    *(f32 *)(mp + 0x23c) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.z, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
    *(f32 *)(mp + 0x240) = 0.0f;
    *(f32 *)(mp + 0x244) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.x, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
    *(f32 *)(mpOut + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(g.z * g.z + g.x * g.x)), -g.y);
}

void *func_80135708(void *outPosPtr, void *outUnkPtr, void *outAngPtr, f32 f1, f32 f2) {
    Vec3 *outPos = (Vec3 *)outPosPtr;
    f32 *outUnk = (f32 *)outUnkPtr;
    f32 *outAng = (f32 *)outAngPtr;
    u8 *mp = (u8 *)marioGetPtr();
    *(f32 *)(mp + 0x23c) = 0.0f;
    *(f32 *)(mp + 0x240) = 0.0f;
    *(f32 *)(mp + 0x244) = 0.0f;
    *(f32 *)(mp + 0x238) = 0.0f;

    if ((*(u32 *)(mp + 0) & 0x300U) || *(s32 *)(mp + 0x3b0) != 0) {
        *outPos = *(Vec3 *)(mp + 0x5c);
        return NULL;
    }

    {
        f32 dist1 = 0.01f + __fabsf(f1);
        f32 dist2 = __fabsf(f2) + 5.0f;
        u8 flag;
        f32 radius = func_801341cc(mp, &flag);
        HitCheck72 checks[24];
        Vec3 dir;
        Vec3 posAdd;
        Vec3 posGrav;
        s32 count;
        s32 i;
        void *ret;
        s32 setSlope;
        f32 minDist;

        count = func_80134404(mp, checks, flag, &dir, radius, dist2, dist1);
        *(s32 *)(mp + 0x44c) = count;
        if (count >= 0x18) {
            __assert2(lbl_80334174, 0xa71, lbl_80334174 + 0x7a, lbl_80334174 + 0xaf, count);
        }

        *(s32 *)(mp + 0x570) = *(s32 *)(mp + 0x44c);
        {
            u8 *pDst = mp;
            for (i = 0; i < *(s32 *)(mp + 0x44c); i++, pDst += 0xc) {
                *(Vec3 *)(pDst + 0x574) = checks[i].start;
            }
        }

        PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(mp + 0x68), &posAdd);
        marioGravityDotProduct(&posAdd, &posGrav);

        if (func_80176a10()) {
            func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132eb4, radius);
        } else if ((*(u32 *)(mp + 4) & 0x00800000U) || func_8016a794()) {
            func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132f04, radius);
        } else {
            func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132d7c, radius);
        }

        *outPos = *(Vec3 *)(mp + 0x5c);
        *outUnk = -1.0f;
        ret = NULL;
        setSlope = 0;
        minDist = 10000.0f;

        {
            u8 *pHit = mp;
            u8 *pPos = mp;
            for (i = 0; i < *(s32 *)(mp + 0x44c); i++, pHit += 4, pPos += 0xc) {
                if ((*(u32 *)(mp + 4) & 0x4000U) && checks[i].unk_0x44 != 0 &&
                    (hitGetAttr((void *)checks[i].unk_0x44) & 0x10U)) {
                    checks[i].unk_0x44 = 0;
                }
                *(u32 *)(pHit + 0x3ec) = checks[i].unk_0x44;
                *(Vec3 *)(pPos + 0x450) = checks[i].start;
            if (checks[i].unk_0x44 != 0) {
                Vec3 hitGrav;
                if (i == 0) {
                    mhCalcSlope(&checks[i].unk_0x30, mp);
                    setSlope = 1;
                }
                marioGravityDotProduct(&checks[i].unk_0x24, &hitGrav);
                if (minDist > checks[i].dist) {
                    Vec3 tmp;
                    tmp.x = posGrav.x;
                    tmp.y = hitGrav.y;
                    tmp.z = posGrav.z;
                    marioApplyGravity(&tmp, outPos);
                    PSVECSubtract(outPos, (Vec3 *)(mp + 0x68), outPos);
                    *outUnk = 0.0f;
                    *outAng = angleABf(posGrav.x, posGrav.z, hitGrav.x, hitGrav.z);
                    ret = (void *)checks[i].unk_0x44;
                    minDist = checks[i].dist;
                    if (!setSlope) {
                        mhCalcSlope(&checks[i].unk_0x30, mp);
                    }
                }
            }
        }
        }
        return ret;
    }
}

s32 func_8013a464(HitCheck72 *checks, s32 maxChecks, s32 numAngles, f32 *heights, s32 numHeights, Vec3 *basePos, s32 buildDirs, Vec3 *outPush, f32 startAng, f32 rayDist) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 stepAng = 360.0f / (f32)numAngles;
    s32 count = 0;
    s32 i, j;
    s32 hitAny;
    HitCheck72 *p;

    if (buildDirs != 0) {
        f32 ang = startAng;
        u32 mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
        p = checks;
        for (i = 0; i < numAngles; i++, ang += stepAng) {
            u8 *mp2;
            Vec3 dir, tmp;
            f32 s, c;
            f32 sv, cv;
            sincosf(ang, &s, &c);
            cv = c;
            sv = s;
            mp2 = (u8 *)marioGetPtr();
            PSVECScale((Vec3 *)(mp2 + 0x1364), &dir, sv);
            PSVECScale((Vec3 *)(mp2 + 0x137c), &tmp, cv);
            PSVECAdd(&dir, &tmp, &dir);
            dir.x = (f32)(s32)(10000.0f * dir.x + (dir.x > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
            dir.y = (f32)(s32)(10000.0f * dir.y + (dir.y > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
            dir.z = (f32)(s32)(10000.0f * dir.z + (dir.z > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
            for (j = 0; j < numHeights; j++) {
                Vec3 off;
                if (count >= maxChecks) return 0;
                PSVECScale((Vec3 *)(mp + 0x1370), &off, heights[j]);
                PSVECAdd(basePos, &off, &p->start);
                p->dist = rayDist;
                p->unk_0x40 = 0;
                p->dir = dir;
                p->mask = mask;
                count++;
                p++;
            }
        }
    } else {
        p = checks;
        for (i = 0; i < numAngles; i++) {
            for (j = 0; j < numHeights; j++) {
                Vec3 off;
                if (count >= maxChecks) return 0;
                PSVECScale((Vec3 *)(mp + 0x1370), &off, heights[j]);
                PSVECAdd(basePos, &off, &p->start);
                p->dist = rayDist;
                count++;
                p++;
            }
        }
    }

    if (func_80176a10()) {
        func_800710b4(checks, count, (s32 (*)(u8 *, u8 *))func_80132eb4, __fabsf(heights[numHeights - 1] - heights[0]));
    } else {
        func_800710b4(checks, count, (s32 (*)(u8 *, u8 *))func_80132d7c, __fabsf(heights[numHeights - 1] - heights[0]));
    }

    hitAny = 0;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        *outPush = zero;
    }
    p = checks;
    for (i = 0; i < numAngles; i++, startAng += stepAng) {
        f32 minDist = 10000.0f;
        for (j = 0; j < numHeights; j++, p++) {
            if (p->unk_0x44 != 0) {
                Vec3 nGrav;
                f32 angN;
                marioGravityDotProduct(&p->unk_0x30, &nGrav);
                angN = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(nGrav.z * nGrav.z + nGrav.x * nGrav.x)), -nGrav.y);
                if (angN < 50.0f && !(*(u32 *)(mp + 4) & 0x00400000U)) continue;
                if ((*(u32 *)(mp + 4) & 0x4000U) && p->unk_0x44 != 0 && (hitGetAttr((void *)p->unk_0x44) & 0x10U)) continue;
                if (p->dist < minDist) {
                    minDist = p->dist;
                }
            }
        }
        if (minDist < 10000.0f) {
            f32 s, c;
            Vec3 push;
            sincosf(180.0f + startAng, &s, &c);
            PSVECScale((Vec3 *)(mp + 0x1364), &push, s * __fabsf(rayDist - minDist));
            PSVECAdd(outPush, &push, outPush);
            PSVECScale((Vec3 *)(mp + 0x137c), &push, c * __fabsf(rayDist - minDist));
            PSVECAdd(outPush, &push, outPush);
            hitAny = 1;
        }
    }
    return hitAny;
}

void *func_8014093c(u8 *work, Vec3 *pos, Vec3 *outNorm, f32 f1, f32 ang, f32 stepH) {
    HitCheck72 checks[16];
    f32 heights[16];
    f32 bestX;
    Vec3 dir;
    Vec3 bestNorm;
    Vec3 tmp;
    f32 bestZ;
    f32 bestY;
    f32 s, c;
    s32 count;
    f32 h;
    f32 rayDist;
    u32 mask;
    s32 i;
    s32 allLowHit;
    void *bestHit;

    marioGetPtr();
    sincosf(ang, &s, &c);
    heights[0] = 8.0f;
    count = 1;
    h = 25.0f + heights[0];
    while (h < *(f32 *)(work + 0x74)) {
        heights[count] = h;
        h += 25.0f;
        count++;
    }

    rayDist = 0.5f * *(f32 *)(work + 0x70) + f1;
    PSVECScale((Vec3 *)(work + 0x7c), &dir, s);
    PSVECScale((Vec3 *)(work + 0x94), &tmp, c);
    PSVECAdd(&dir, &tmp, &dir);
    dir.x = (f32)(s32)(10000.0f * dir.x + (dir.x > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.y = (f32)(s32)(10000.0f * dir.y + (dir.y > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
    dir.z = (f32)(s32)(10000.0f * dir.z + (dir.z > 0.0f ? 0.5f : -0.5f)) / 10000.0f;

    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
    for (i = 0; i < count; i++) {
        PSVECScale((Vec3 *)(work + 0x88), &tmp, heights[i]);
        PSVECAdd(pos, &tmp, &checks[i].start);
        checks[i].dir = dir;
        checks[i].dist = rayDist;
        checks[i].unk_0x40 = 0;
        checks[i].mask = mask;
    }

    func_800710b4(checks, count, (s32 (*)(u8 *, u8 *))func_8013f360, __fabsf(heights[count - 1] - heights[0]));

    allLowHit = 0;
    for (i = 0; i < count; i++) {
        if (heights[i] < stepH) {
            if (checks[i].unk_0x44 == 0) {
                break;
            }
        } else {
            allLowHit = 1;
            break;
        }
    }
    if (i >= count) {
        allLowHit = 1;
    }

    if (!allLowHit && !(*(u32 *)work & 0x40U)) {
        for (i = 0; i < count; i++) {
            if (heights[i] >= stepH) {
                break;
            }
            checks[i].unk_0x44 = 0;
        }
    }

    bestHit = NULL;
    for (i = 0; i < count; i++) {
        if (checks[i].unk_0x44 != 0) {
            if (bestHit == NULL || checks[i].dist < rayDist) {
                bestHit = (void *)checks[i].unk_0x44;
                bestX = checks[i].unk_0x24.x;
                bestY = checks[i].unk_0x24.y;
                bestZ = checks[i].unk_0x24.z;
                bestNorm = checks[i].unk_0x30;
                rayDist = checks[i].dist;
            }
        }
    }

    if (allLowHit && !(*(u32 *)work & 0x80000060U)) {
        *pos = checks[0].unk_0x24;
        *outNorm = checks[0].unk_0x30;
        return (void *)checks[0].unk_0x44;
    }

    if (bestHit != NULL) {
        f32 dotX = PSVECDotProduct((Vec3 *)(work + 0x7c), &bestNorm);
        f32 dotZ = PSVECDotProduct((Vec3 *)(work + 0x94), &bestNorm);
        f32 vx = s * f1;
        f32 vz = c * f1;
        f32 dot = vx * dotX + vz * dotZ;
        f32 sx = 0.5f * (vx - dot * dotX);
        f32 sz = 0.5f * (vz - dot * dotZ);
        PSVECScale((Vec3 *)(work + 0x7c), &tmp, sx);
        PSVECAdd(pos, &tmp, pos);
        PSVECScale((Vec3 *)(work + 0x94), &tmp, sz);
        PSVECAdd(pos, &tmp, pos);
        {
            Vec3 zero = {0.0f, 0.0f, 0.0f};
            *outNorm = zero;
        }
        return bestHit;
    }

    PSVECScale((Vec3 *)(work + 0x7c), &tmp, s * f1);
    PSVECAdd(pos, &tmp, pos);
    PSVECScale((Vec3 *)(work + 0x94), &tmp, c * f1);
    PSVECAdd(pos, &tmp, pos);
    return NULL;
}

void *func_801361fc(Vec3 *outPos, f32 f1, f32 f2) {
    u8 *mp = (u8 *)marioGetPtr();
    u32 mask;
    mask = (!marioCheck3d()) ? 0x20000000U : 0x40000000U;
    *(f32 *)(mp + 0x23c) = 0.0f;
    *(f32 *)(mp + 0x240) = 0.0f;
    *(f32 *)(mp + 0x244) = 0.0f;
    *(f32 *)(mp + 0x238) = 0.0f;

    if ((*(u32 *)(mp + 0) & 0x300U) || *(s32 *)(mp + 0x3b0) != 0) {
        *outPos = *(Vec3 *)(mp + 0x5c);
        return NULL;
    }

    {
        f32 dist = 0.1f + __fabsf(f1);
        f32 halfH = 0.5f * *(f32 *)(mp + 0x198);
        f32 yaw;
        if (*(f32 *)(mp + 0x148)) {
            yaw = *(f32 *)(mp + 0x178);
        } else {
            yaw = func_8015051c(*(f32 *)(mp + 0x180));
        }
        f32 dx = 0.25f * (*(f32 *)(mp + 0x194) * (f32)sin((f64)(3.1415927f * yaw / 180.0f)));
        f32 dz = 0.25f * (*(f32 *)(mp + 0x194) * -(f32)cos((f64)(3.1415927f * yaw / 180.0f)));
        typedef struct HitCheck68 {
            u32 unk_0x00;
            u32 mask;
            u32 unk_0x08;
            Vec3 start;
            Vec3 dir;
            Vec3 unk_0x24;
            Vec3 unk_0x30;
            f32 dist;
            u32 unk_0x40;
        } HitCheck68;
        Vec3 base, gravBase, down, tmp;
        HitCheck68 hc;
        s32 i;

        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, f2);
        PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, &base);
        PSVECAdd(&base, (Vec3 *)(mp + 0x68), &base);
        PSVECScale((Vec3 *)(mp + 0x1370), &down, -1.0f);
        marioGravityDotProduct(&base, &gravBase);
        dist = halfH + dist;

        for (i = 0; i < 5; i++) {
            f32 ox, oz;
            void *hit;
            if (i == 0) {
                ox = 0.0f; oz = 0.0f;
            } else if (i == 1) {
                ox = dx; oz = dz;
            } else if (i == 2) {
                ox = -dz; oz = dz;
            } else if (i == 3) {
                ox = dz; oz = -dx;
            } else if (i == 4) {
                ox = -dx; oz = -dz;
            }
            PSVECScale((Vec3 *)(mp + 0x1364), &tmp, ox);
            PSVECAdd(&base, &tmp, &hc.start);
            PSVECScale((Vec3 *)(mp + 0x137c), &tmp, oz);
            PSVECAdd(&hc.start, &tmp, &hc.start);
            PSVECScale((Vec3 *)(mp + 0x1370), &tmp, halfH);
            PSVECAdd(&hc.start, &tmp, &hc.start);
            hc.dir = down;
            hc.dist = dist;
            hc.mask = mask;

            if (func_80176a10()) {
                hit = hitCheckVecFilter(&hc, (s32 (*)(u8 *, u8 *))func_80132eb4);
            } else if ((*(u32 *)(mp + 4) & 0x00800000U) ||
                       ((*(u32 *)(mp + 4) & 0x4000U) != 0 && (*(u32 *)(mp + 4) & 0x100U) == 0)) {
                hit = hitCheckVecFilter(&hc, (s32 (*)(u8 *, u8 *))func_80132f04);
            } else {
                hit = hitCheckVecFilter(&hc, (s32 (*)(u8 *, u8 *))func_80132d7c);
            }

            if (hit != NULL) {
                f32 hitY;
                f32 delta;
                {
                    u8 *m2 = (u8 *)marioGetPtr();
                    Vec3 g;
                    marioGravityDotProduct(&hc.unk_0x30, &g);
                    *(f32 *)(m2 + 0x23c) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.z, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
                    *(f32 *)(m2 + 0x240) = 0.0f;
                    *(f32 *)(m2 + 0x244) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.x, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
                    *(f32 *)(mp + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(g.x * g.x + g.z * g.z)), -g.y);
                }
                hitY = PSVECDotProduct((Vec3 *)(mp + 0x1370), &hc.unk_0x24);
                delta = (f32)(s32)(100.0f * ((gravBase.y + halfH - hitY) - hc.dist) + 0.5f) / 100.0f;
                if (__fabsf(delta) < 0.1f) {
                    tmp.x = gravBase.x;
                    tmp.z = gravBase.z;
                    tmp.y = hitY;
                    marioApplyGravity(&tmp, outPos);
                    PSVECSubtract(outPos, (Vec3 *)(mp + 0x68), outPos);
                    return hit;
                }
            }
        }
        return NULL;
    }
}

void func_801335bc(void) {
    u8 *mp = (u8 *)marioGetPtr();
    {
        u8 *mp2 = (u8 *)marioGetPtr();
        if (!(*(u32 *)(mp2 + 0xc) & 0x40000000U)) {
            s32 i;
            *(u32 *)(mp2 + 0x1c4) = 0;
            for (i = 0; i < 24; i++) {
                *(u32 *)(mp2 + 0x3ec + i * 4) = 0;
            }
            *(u32 *)(mp2 + 0x44c) = 0;
        }
    }

    *(void **)(mp + 0x1d8) = func_80133478();
    if (*(u32 *)(mp + 0) & 0x30000U) return;

    {
        u8 *mp2 = (u8 *)marioGetPtr();
        s32 ok;
        if (*(u32 *)(mp2 + 0) & 0x20000100U) {
            ok = 0;
        } else {
            ok = (*(s32 *)(mp2 + 0x3b0) == 0);
        }
        if (!ok) return;
    }

    {
        Vec3 newPos;
        f32 unk;
        f32 y;
        f32 ang;
        if (!(*(u32 *)(mp + 0) & 0x200U)) {
            if (*(u16 *)(mp + 0x2c) == 0xd) {
                void *hit = func_80135c50(&y, &unk, &ang, 10.0f);
                newPos = *(Vec3 *)(mp + 0x5c);
                newPos.y = y;
                if (hit != NULL) {
                    *(void **)(mp + 0x1c4) = hit;
                }
            } else {
                void *hit = (void *)func_80134dd8(&newPos, &unk, &ang, 11.0f, *(f32 *)(mp + 0xce0));
                if (hitGetAttr(hit) & 0x200U) {
                    if ((*(u32 *)(mp + 4) & 0x4000U) || (*(u32 *)(mp + 4) & 0x00800000U)) {
                        *(void **)(mp + 0x1c4) = hit;
                    }
                } else if (hit != NULL) {
                    *(void **)(mp + 0x1c4) = hit;
                }
            }
        } else {
            newPos = *(Vec3 *)(mp + 0x5c);
            if (*(f32 *)(mp + 0x50) == 0.0f) {
                if (*(u32 *)(mp + 4) & 0x100U) {
                    marioChgMot(0x45);
                } else {
                    marioChgMot(0xa);
                }
                marioSetFallPara();
                return;
            }
        }

        if (*(void **)(mp + 0x1c4) != NULL &&
            (hitGetAttr(*(void **)(mp + 0x1c4)) & 4U) &&
            func_8012b218(0) == 2) {
            f32 y = *(f32 *)(mp + 0x60);
            marioChgMot(0x15);
            func_80160914(y);
            return;
        }

        if (!*(f32 *)(mp + 0x50)) {
            Vec3 ledgePos;
            f32 ledgeDist, ledgeAng1, ledgeAng2;
            void *ledgeHit = func_8013a150(&ledgePos, &ledgeDist, &ledgeAng1, &ledgeAng2);
            f32 curH = PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x5c));
            f32 ledgeH = PSVECDotProduct((Vec3 *)(mp + 0x1370), &ledgePos);
            f32 diff = ledgeH - curH;
            if (ledgeHit != NULL && diff <= 11.0f && diff >= 5.0f && ledgeAng2 <= 30.0f) {
                *(f32 *)(mp + 0x1ac) = ledgeH;
                if (*(f32 *)(mp + 0x148)) {
                    if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
                        marioChgMot(0xc);
                    } else {
                        marioChgMotSub(0xc, 0);
                    }
                    return;
                }
            }
        }

        *(Vec3 *)(mp + 0x5c) = newPos;
        if (*(void **)(mp + 0x1c4) != NULL) {
            if (*(u16 *)(mp + 0x2c) == 0xd) {
                marioChgPose(lbl_80334174 + 0x6f);
                marioChgMot(0);
            }
            return;
        }

        {
            u16 mot = *(u16 *)(mp + 0x2c);
            switch (mot) {
                case 0xd:
                case 0x49:
                    return;
            }
            if (*(u32 *)(mp + 0) & 0x20000U) return;
            if ((*(u32 *)(mp + 4) & 0x100U) &&
                *(s32 *)(mp + 0x3a4) == 0 &&
                !(*(u32 *)(mp + 0) & 0x100000U) &&
                !(*(u32 *)(mp + 4) & 0x00800000U) &&
                mot != 0x2b && mot != 0x4b) {
                func_80113524();
                return;
            }

            switch (mot) {
                case 4:
                case 5:
                case 0x1c:
                case 0x20:
                case 0x21:
                case 0x2b:
                case 0x30:
                case 0x4b:
                    *(u32 *)(mp + 0) |= 0x20000U;
                    marioSetFallPara();
                    *(Vec3 *)(mp + 0x104) = *(Vec3 *)(mp + 0x5c);
                    return;
            }

            if (unk < 0.0f) {
                marioChgMot(0xa);
                marioSetFallPara();
            }
            if (unk > 0.0f) {
                marioChgMot(0xb);
                marioSetFallPara();
            }
        }
    }
}

/* === Batch mario_hit 1 === */
extern f32 func_801450f8(void);
extern void func_8015ad00(void *, s32);
extern void func_8014503c(void *);

void * func_80139dd4(Vec3 * pos, f32 distArg, f32 angleArg, f32 radiusArg, f32 * outDist, f32 * outAng, f32 * outY);
void * func_801412f8(Vec3 * pos, f32 width, f32 height, f32 extraDist, s32 is3d, s32 altFilter);
void * func_8013f420(u8 * work, Vec3 * pos);

s32 func_8013e68c(void * entryArg) {
    u8 * entry = (u8 *)entryArg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * head = entry;
    f32 spdScale = marioGameGetSpeedScale();
    f32 f30 = func_801450f8() * spdScale;
    f32 f31 = 11.0f * marioGameGetSpeedScale();
    Vec3 dir;
    u32 mask;
    f32 ys[20];
    MarioHitCheckMulti hc[20];
    s32 cnt;
    s32 i;

    marioGameGetSpeedScale();
    f30 = 5.0f + __fabsf(f30);
    {
        Vec3 down = { 0.0f, -1.0f, 0.0f };
        dir = down;
    }
    mask = camCheck3d(*(s32 *)(mp + 0x120)) ? 0x40000000U : 0x20000000U;
    cnt = 0;
    while (cnt < 20 && entry != 0) {
        Vec3 start;
        if (*(u32 *)entry & 0x30U) {
            ys[cnt] = *(f32 *)(entry + 0x78);
        } else {
            ys[cnt] = 10.0f;
        }
        start.x = *(f32 *)(entry + 0x14);
        start.y = *(f32 *)(entry + 0x18) + f30;
        start.z = *(f32 *)(entry + 0x1c);
        hc[cnt].pos = start;
        hc[cnt].dir = dir;
        hc[cnt].dist = 5.01f + f30;
        hc[cnt].unk40 = *(u32 *)(mp + 0x18);
        hc[cnt].mask = mask;
        cnt++;
        entry = *(u8 **)(entry + 0xb4);
    }
    func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013e530, 30.0f);
    entry = head;
    for (i = 0; i < cnt; i++, entry = *(u8 **)(entry + 0xb4)) {
        void * hit = hc[i].hit;
        void * res = 0;
        Vec3 hitPos;
        if (hit != 0) {
            hitPos = hc[i].hitPos;
            if (hitPos.y < *(f32 *)(entry + 0x18) && __fabsf(hitPos.y - *(f32 *)(entry + 0x18)) >= 2.0f) {
                if (__fabsf(hitPos.y - *(f32 *)(entry + 0x18)) <= __fabsf(ys[i])) {
                    res = hit;
                }
            } else if (__fabsf(hitPos.y - *(f32 *)(entry + 0x18)) <= f31) {
                res = hit;
            }
        }
        *(void **)(entry + 0x50) = res;
        if ((*(u32 *)entry & 0x40U) && (hitGetAttr(res) & 0x04000000U)) {
            continue;
        }
        if (*(u32 *)entry & 0x30U) {
            if (*(u32 *)entry & 0x10U) {
                *(void **)(entry + 0x50) = 0;
            } else if (res != 0) {
                *(f32 *)(entry + 0x18) = hitPos.y;
                *(u32 *)entry &= ~0x30U;
                func_8015ad00(entry, 0);
            }
        } else if (res != 0) {
            *(f32 *)(entry + 0x18) = hitPos.y;
            *(u32 *)entry &= ~0x30U;
        } else if (!(*(u32 *)entry & 0x60U)) {
            *(u32 *)entry = (*(u32 *)entry & ~0x10U) | 0x20U;
            func_8014503c(entry);
            func_8015ad00(entry, 3);
        }
    }
    return cnt;
}

void * func_80139dd4(Vec3 * pos, f32 distArg, f32 angleArg, f32 radiusArg, f32 * outDist, f32 * outAng, f32 * outY) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 s, c;
    f32 offsets[16];
    s32 cnt;
    f32 halfRad, halfH, totalDist;
    Vec3 dir, bestNorm, basePos;
    u32 mask;
    MarioHitCheckMulti hc[16];
    s32 i;
    void * bestHit;

    sincosf(angleArg, &s, &c);
    halfH = func_80138894(offsets, 16, &cnt) / 2.0f;
    halfRad = 0.5f * radiusArg;
    {
        Vec3 d = { 0.0f, 0.0f, 0.0f };
        d.x = s;
        d.z = c;
        dir = d;
    }
    totalDist = halfRad + distArg;
    mask = camCheck3d(*(s32 *)(mp + 0x120)) ? 0x40000000U : 0x20000000U;
    PSVECAdd(pos, (Vec3 *)(mp + 0x68), &basePos);
    for (i = 0; i < cnt; i++) {
        Vec3 start;
        start.x = basePos.x;
        start.y = basePos.y + offsets[i];
        start.z = basePos.z;
        hc[i].pos = start;
        hc[i].dir = dir;
        hc[i].dist = totalDist;
        hc[i].unk40 = 0;
        hc[i].mask = mask;
    }
    if (func_80176a10() != 0) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132eb4, halfH);
    } else {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_80132d7c, halfH);
    }
    *outDist = -1.0f;
    *outY = -10000.0f;
    bestHit = 0;
    for (i = 0; i < cnt; i++) {
        void * hit = hc[i].hit;
        if (hit != 0) {
            if (bestHit == 0 || hc[i].dist < totalDist) {
                bestHit = hit;
                bestNorm = hc[i].hitNorm;
                totalDist = hc[i].dist;
            }
            if ((hitGetAttr(hit) & 0x400U) && *outY < hc[i].hitPos.y) {
                *outY = hc[i].hitPos.y;
            }
        }
    }
    if (bestHit != 0) {
        *outDist = totalDist;
        *outAng = angleABf(0.0f, 0.0f, bestNorm.x, bestNorm.z);
    }
    return bestHit;
}

s32 func_8013ec8c(void * entryArg) {
    u8 * entry = (u8 *)entryArg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * head = entry;
    f32 f24 = 10.0f + 10.0f * marioGameGetSpeedScale();
    u32 mask = camCheck3d(*(s32 *)(mp + 0x120)) ? 0x40000000U : 0x20000000U;
    f32 ys[10];
    MarioHitCheckMulti hc[10];
    s32 cnt = 0;
    s32 i;

    while (cnt < 10 && entry != 0) {
        Vec3 start;
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        if (*(u32 *)entry & 0x10U) {
            ys[cnt] = 10.0f + __fabsf(*(f32 *)(entry + 0x78));
        } else {
            ys[cnt] = 10.0f;
        }
        start.x = *(f32 *)(entry + 0x14);
        start.y = 5.0f + *(f32 *)(entry + 0x18);
        start.z = *(f32 *)(entry + 0x1c);
        hc[cnt].pos = start;
        hc[cnt].dir = up;
        hc[cnt].dist = f24;
        hc[cnt].unk40 = *(u32 *)(mp + 0x18);
        hc[cnt].mask = mask;
        hc[cnt].unk8 = 0;
        cnt++;
        entry = *(u8 **)(entry + 0xb4);
    }
    if (!(*(u32 *)head & 0x20U)) {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013e498, 30.0f);
    } else {
        func_800710b4(hc, cnt, (s32 (*)(u8 *, u8 *))func_8013e530, 30.0f);
    }
    entry = head;
    for (i = 0; i < cnt; i++, entry = *(u8 **)(entry + 0xb4)) {
        void * hit = hc[i].hit;
        Vec3 norm;
        f32 ang;
        marioGravityDotProduct(&hc[i].hitNorm, &norm);
        ang = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(norm.x * norm.x + norm.z * norm.z)), -norm.y);
        if (ang <= 130.0f && ang >= 50.0f) {
            hit = 0;
        }
        if (hit != 0) {
            Vec3 hp;
            f32 y;
            hp.x = hc[i].hitPos.x;
            hp.z = hc[i].hitPos.z;
            y = (f32)(s32)(100.0f * hc[i].hitPos.y + 5.0f) / 100.0f;
            hp.y = y;
            if (*(f32 *)(entry + 0x18) + ys[i] >= y) {
                u32 fl = *(u32 *)entry;
                y = (f32)(s32)(10.0f * (y - 10.0f) + 0.5f) / 10.0f - 1.0f;
                hp.y = y;
                if (!(fl & 0x20U) && y < *(f32 *)(entry + 0xa8)) {
                    hp.y = *(f32 *)(entry + 0xa8);
                }
                if (!(fl & 0x20U)) {
                    *(f32 *)(entry + 0x18) = hp.y;
                    *(u32 *)entry = (*(u32 *)entry & ~0x10U) | 0x20U;
                    func_8014503c(entry);
                }
                *(void **)(entry + 0x58) = hit;
            } else {
                *(void **)(entry + 0x58) = 0;
            }
        } else {
            *(void **)(entry + 0x58) = 0;
        }
    }
    return cnt;
}

void * func_801412f8(Vec3 * pos, f32 width, f32 height, f32 extraDist, s32 is3d, s32 altFilter) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 checkDist = height + extraDist;
    f32 rad = 0.5f * (0.8f * width - 0.5f);
    u32 mask = (is3d == 1) ? 0x40000000U : 0x20000000U;
    Vec3 tmp, center, gPos;
    MarioHitCheckMulti hc[8];
    s32 i, j;
    f32 bestDist, bestY;
    void * bestHit;

    PSVECScale((Vec3 *)(mp + 0x1370), &tmp, 0.5f * height);
    PSVECAdd(pos, &tmp, &center);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            hc[i].pos = center;
            break;
        case 1:
            PSVECScale((Vec3 *)(mp + 0x1364), &tmp, rad);
            PSVECAdd(&center, &tmp, &hc[i].pos);
            break;
        case 2:
            PSVECScale((Vec3 *)(mp + 0x1364), &tmp, -rad);
            PSVECAdd(&center, &tmp, &hc[i].pos);
            break;
        case 3:
            PSVECScale((Vec3 *)(mp + 0x137c), &tmp, rad);
            PSVECAdd(&center, &tmp, &hc[i].pos);
            break;
        case 4:
            PSVECScale((Vec3 *)(mp + 0x137c), &tmp, -rad);
            PSVECAdd(&center, &tmp, &hc[i].pos);
            break;
        }
        hc[i].dir = *(Vec3 *)(mp + 0x1370);
        hc[i].dist = checkDist;
        hc[i].unk40 = 0;
        hc[i].mask = mask;
        hc[i].unk8 = 0;
    }
    marioGravityDotProduct(pos, &gPos);
    func_800710b4(hc, i, altFilter ? (s32 (*)(u8 *, u8 *))func_80140f40 : (s32 (*)(u8 *, u8 *))func_80140e70, width);
    bestDist = -1.0f;
    bestY = gPos.y;
    bestHit = 0;
    for (j = 0; j < i; j++) {
        void * hit = hc[j].hit;
        if (hit != 0) {
            Vec3 hp, norm;
            f32 ang, y;
            marioGravityDotProduct(&hc[j].hitPos, &hp);
            marioGravityDotProduct(&hc[j].hitNorm, &norm);
            ang = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(norm.x * norm.x + norm.z * norm.z)), -norm.y);
            if (ang <= 130.0f && ang >= 50.0f) {
                continue;
            }
            y = (f32)(s32)(100.0f * hp.y + 0.5f * height) / 100.0f;
            hp.y = y;
            if (gPos.y + height >= y) {
                bestY = y;
                bestDist = 0.0f;
                bestHit = hit;
            } else {
                f32 gap = (y - gPos.y) - height;
                if (bestHit == 0 && (bestDist < 0.0f || bestDist > gap)) {
                    bestDist = gap;
                }
            }
        }
    }
    gPos.y = bestY;
    marioApplyGravity(&gPos, pos);
    return bestHit;
}

void * func_8013f420(u8 * work, Vec3 * pos) {
    f32 spd, halfW, h, checkDist;
    Vec3 tmp, center, dir, sideDir, gPos;
    u32 mask;
    f32 s, c;
    f32 offsets[16];
    s32 cnt, i;
    f32 step;
    MarioHitCheckMulti hc[16];
    f32 bestDist, bestY;
    void * bestHit;

    marioGetPtr();
    if (!(*(u32 *)work & 0x40U)) {
        return 0;
    }
    spd = *(f32 *)(work + 0x50) * *(f32 *)(work + 0x68);
    halfW = 0.5f * *(f32 *)(work + 0x70);
    h = *(f32 *)(work + 0x74);
    if (spd < 1.0f) {
        checkDist = 1.0f + h;
    } else {
        checkDist = h + __fabsf(spd);
    }
    PSVECScale((Vec3 *)(work + 0x88), &tmp, 0.5f * h);
    PSVECAdd((Vec3 *)(work + 0x14), &tmp, &center);
    dir = *(Vec3 *)(work + 0x88);
    mask = 0x40000000U;
    if (!marioCheck3d()) {
        mask = 0x20000000U;
    }
    sincosf(*(f32 *)(work + 0x54), &s, &c);
    PSVECScale((Vec3 *)(work + 0x7c), &sideDir, s);
    PSVECScale((Vec3 *)(work + 0x94), &tmp, c);
    PSVECAdd(&sideDir, &tmp, &sideDir);

    offsets[0] = 0.0f;
    cnt = 1;
    for (step = 25.0f; step < halfW; step += 25.0f) {
        f32 *p = &offsets[cnt];
        p[0] = step;
        p[1] = -step;
        cnt += 2;
    }
    {
        s32 idx = cnt + 1;
        offsets[cnt] = halfW;
        offsets[idx] = -halfW;
    }

    for (i = 0; i < cnt + 2; i++) {
        PSVECScale(&sideDir, &tmp, offsets[i]);
        PSVECAdd(&center, &tmp, &hc[i].pos);
        hc[i].dir = dir;
        hc[i].dist = checkDist;
        hc[i].mask = mask;
    }
    marioGravityDotProduct(pos, &gPos);
    func_800710b4(hc, cnt + 2, (s32 (*)(u8 *, u8 *))func_8013f360, halfW);
    bestDist = -1.0f;
    bestY = gPos.y;
    bestHit = 0;
    for (i = 0; i < cnt + 2; i++) {
        void * hit = hc[i].hit;
        if (hit != 0) {
            Vec3 hp, norm;
            f32 ang, y;
            marioGravityDotProduct(&hc[i].hitPos, &hp);
            marioGravityDotProduct(&hc[i].hitNorm, &norm);
            ang = angleABf(0.0f, 0.0f, (f32)sqrt((f64)(norm.x * norm.x + norm.z * norm.z)), -norm.y);
            if (ang <= 130.0f && ang >= 50.0f) {
                continue;
            }
            y = (f32)(s32)(100.0f * hp.y + 0.5f * h) / 100.0f;
            hp.y = y;
            if (gPos.y + h >= y) {
                bestY = y;
                bestDist = 0.0f;
                bestHit = hit;
            } else {
                f32 gap = (y - gPos.y) - h;
                if (bestHit == 0 && (bestDist < 0.0f || bestDist > gap)) {
                    bestDist = gap;
                }
            }
        }
    }
    gPos.y = bestY;
    marioApplyGravity(&gPos, pos);
    return bestHit;
}

static inline f32 mh_get_height_3dbc(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (mh_get_count() > 1) {
        f32 d;
        func_80131ee8();
        d = PSVECDotProduct(mp + 0x1370, mp + 0x74);
        {
            u8 *mp2 = (u8 *)marioGetPtr();
            f32 h;
            if (mh_get_count() <= 1) {
                __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
            }
            {
                u32 f = *(u32 *)mp2;
                if (f & 0x40000000U) {
                    h = 220.0f;
                } else {
                    h = 35.0f * *(f32 *)(mp2 + 0xc0);
                }
                if (f & 0x02000000U) {
                    h = 0.4f * h;
                }
            }
            return d + h;
        }
    }
    {
        u8 *m = (u8 *)marioGetPtr();
        f32 h = *(f32 *)(m + 0x198);
        if (*(u32 *)(m + 4) & 0x4000U) {
            return h;
        }
        return h * *(f32 *)(m + 0xc0);
    }
}

void func_80133dbc(void);
typedef struct {
    u32 unk0[3];
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    s32 unk_40;
} MHVecFilter44;

void func_80133dbc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    MHVecFilter44 hc;
    Vec3 scaled;
    PSVECScale((Vec3 *)(mp + 0x1370), &scaled, mh_get_height_3dbc());
    PSVECAdd((Vec3 *)(mp + 0x5c), &scaled, &hc.pos);
    hc.dir.x = -*(f32 *)(mp + 0x1370);
    hc.dir.y = -*(f32 *)(mp + 0x1374);
    hc.dir.z = -*(f32 *)(mp + 0x1378);
    hc.dist = 5.0f + mh_get_height_3dbc();
    if (hitCheckVecFilter(&hc, (s32 (*)(u8 *, u8 *))func_80132d7c) != NULL) {
        *(f32 *)(mp + 0x5c) = hc.hitPos.x;
        *(f32 *)(mp + 0x60) = hc.hitPos.y;
        *(f32 *)(mp + 0x64) = hc.hitPos.z;
    }
}

void * func_80135c50(f32 * outY, f32 * outUnk, f32 * outAng, f32 dist);
void * func_80135c50(f32 * outY, f32 * outUnk, f32 * outAng, f32 dist) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 mask;
    f32 checkDist;
    f32 radius;
    Vec3 nextPos;
    MHVecFilter checks[8];
    s32 i;
    f32 minDist;
    void * bestHit;

    mask = 0x40000000U;
    if (!marioCheck3d()) {
        mask = 0x20000000U;
    }
    checkDist = 5.0f + dist;
    {
        u8 * m = (u8 *)marioGetPtr();
        f32 w = (*(u32 *)(m + 4) & 0x4000U) ? *(f32 *)(m + 0x194) : (*(f32 *)(m + 0x194) * *(f32 *)(m + 0xbc));
        radius = 0.375f * w;
    }
    PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(mp + 0x68), &nextPos);

    for (i = 0; i < 5; i++) {
        switch (i) {
            case 0: {
                Vec3 p;
                p.x = nextPos.x;
                p.y = nextPos.y + 5.0f;
                p.z = nextPos.z;
                checks[i].pos = p;
                break;
            }
            case 1: {
                Vec3 p;
                p.x = nextPos.x + radius;
                p.y = nextPos.y + 5.0f;
                p.z = nextPos.z;
                checks[i].pos = p;
                break;
            }
            case 2: {
                Vec3 p;
                p.x = nextPos.x - radius;
                p.y = nextPos.y + 5.0f;
                p.z = nextPos.z;
                checks[i].pos = p;
                break;
            }
            case 3: {
                Vec3 p;
                p.x = nextPos.x;
                p.y = nextPos.y + 5.0f;
                p.z = nextPos.z + radius;
                checks[i].pos = p;
                break;
            }
            case 4: {
                Vec3 p;
                p.x = nextPos.x;
                p.y = nextPos.y + 5.0f;
                p.z = nextPos.z - radius;
                checks[i].pos = p;
                break;
            }
        }
        {
            Vec3 dir = {0.0f, -1.0f, 0.0f};
            checks[i].dir = dir;
        }
        checks[i].dist = checkDist;
        checks[i].flags = mask;
        checks[i].unk_40 = *(s32 *)(mp + 0x18);
    }

    *(s32 *)(mp + 0x44c) = i;
    func_800710b4(checks, i, (s32 (*)(u8 *, u8 *))func_80132d7c, radius);

    *outY = *(f32 *)(mp + 0x60);
    *outUnk = -1.0f;
    minDist = 10000.0f;
    bestHit = NULL;

    for (i = 0; i < 5; i++) {
        *(void **)(mp + 0x3ec + i * 4) = checks[i].unk_44;
        *(Vec3 *)(mp + 0x450 + i * 0xc) = checks[i].pos;
        if (checks[i].unk_44 != NULL && minDist > checks[i].dist && (nextPos.y - checks[i].hitPos.y) < 0.0f) {
            Vec3 norm = checks[i].hitNorm;
            Vec3 g;
            u8 * m2;
            minDist = checks[i].dist;
            bestHit = checks[i].unk_44;
            m2 = (u8 *)marioGetPtr();
            marioGravityDotProduct(&norm, &g);
            *(f32 *)(m2 + 0x23c) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.z, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
            *(f32 *)(m2 + 0x240) = 0.0f;
            *(f32 *)(m2 + 0x244) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * g.x, 100.0f * g.y) - 180.0f) + 0.5f) / 100.0f;
            *(f32 *)(mp + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt(g.x * g.x + g.z * g.z), -g.y);
            *outY = checks[i].hitPos.y - *(f32 *)(mp + 0x6c);
            *outUnk = 0.0f;
            *outAng = angleABf(nextPos.x, nextPos.z, checks[i].hitPos.x, checks[i].hitPos.z);
        }
    }
    return bestHit;
}

extern f32 lbl_80426b98[];
extern s32 func_80174880(void);
extern void func_80144ebc(void *p);
extern s32 func_8013c6f0(f32 *outY, f32 *outDist, f32 height, f32 margin, s32 flag);
extern void func_80113da8(void);
extern void func_8015fee4(s32 type, Vec3 pos, u32 flag);
extern void func_8011372c(void);

static void mh_play_bonk_sfx1(u8 *mp) {
    switch ((s32)*(s8 *)(mp + 0x38)) {
    case 0:
        spsndSFXOn_3D(lbl_80334174 + 0x1af, (Vec3 *)(mp + 0x5c));
        break;
    case 1:
        spsndSFXOn_3D(lbl_80334174 + 0x1c7, (Vec3 *)(mp + 0x5c));
        break;
    case 2:
        spsndSFXOn_3D(lbl_80334174 + 0x1df, (Vec3 *)(mp + 0x5c));
        break;
    case 3:
        spsndSFXOn_3D(lbl_80334174 + 0x1f7, (Vec3 *)(mp + 0x5c));
        break;
    }
}

static void mh_play_bonk_sfx2(u8 *mp) {
    switch ((s32)*(s8 *)(mp + 0x38)) {
    case 0:
        spsndSFXOn_3D(lbl_80334174 + 0x20f, (Vec3 *)(mp + 0x5c));
        break;
    case 1:
        spsndSFXOn_3D(lbl_80334174 + 0x227, (Vec3 *)(mp + 0x5c));
        break;
    case 2:
        spsndSFXOn_3D(lbl_80334174 + 0x23f, (Vec3 *)(mp + 0x5c));
        break;
    case 3:
        spsndSFXOn_3D(lbl_80334174 + 0x257, (Vec3 *)(mp + 0x5c));
        break;
    }
}

void func_8013c084(s32 param);
void func_8013c084(s32 param) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 height;
    f32 margin;
    f32 stepHeight;
    s32 canAct;
    f32 outY;
    f32 outDist;

    if (*(u32 *)(mp + 4) & 0x4000U) {
        stepHeight = 1.0f;
    } else {
        stepHeight = lbl_80426b98[(s32)*(s8 *)(mp + 0x38)];
    }

    {
        u8 *m = (u8 *)marioGetPtr();
        if (*(s32 *)(m + 0x3a4) != 0) {
            canAct = 0;
        } else if (*(u32 *)m & 0x00100000U) {
            canAct = 0;
        } else {
            canAct = !(*(u32 *)(m + 4) & 0x00800000U);
        }
    }

    {
        u8 *m = (u8 *)marioGetPtr();
        height = *(f32 *)(m + 0x1a0);
        if (*(u32 *)m & 0x02000000U) {
            height = 0.4000000059604645f * height;
        }
    }

    margin = 10.0f;
    if (((*(u32 *)mp & 0x00010000U) && func_80174880() != 0) || func_80171e10() == 1) {
        func_80144ebc(mp + 0xcd8);
        margin += __fabsf(*(f32 *)(mp + 0xcf4));
    } else if (param != 0) {
        margin += __fabsf(*(f32 *)(mp + 0x60) - *(f32 *)(mp + 0xe4));
    }

    if (func_8013c6f0(&outY, &outDist, height, margin, 1) != 0) {
        f32 edge = 10.0f;
        if (*(u32 *)(mp + 4) & 0x4000U) {
            edge = 0.0f;
        }
        if (outDist < 0.0f) {
            if (*(u16 *)(mp + 0x2c) == 0x11 && (*(u32 *)(mp + 4) & 0x100U)) {
                func_80113da8();
            }
            *(u32 *)(mp + 4) &= ~0x100U;
            *(u32 *)(mp + 4) &= ~0x400U;
            return;
        }
        if (outDist < (height - stepHeight - edge)) {
            *(u32 *)(mp + 4) |= 0x400U;
            if (*(u16 *)(mp + 0x2c) == 0x45) {
                *(u32 *)(mp + 4) |= 0x200U;
            }
            return;
        }
        {
            s32 hitHead = 0;
            if (func_8016a794() != 0) {
                hitHead = 0;
            } else if (!(*(u32 *)(mp + 4) & 0x100U)) {
                hitHead = 1;
            } else if ((*(u32 *)(mp + 4) & 0x10U) && (*(u32 *)mp & 0x00020000U)) {
                hitHead = 1;
            }
            if (hitHead != 0) {
                Vec3 pos;
                pos.x = *(f32 *)(mp + 0x5c);
                pos.y = outY;
                pos.z = *(f32 *)(mp + 0x64);
                func_8015fee4(0, pos, *(u32 *)mp & 0x02000000U);
                mh_play_bonk_sfx1(mp);
                if (*(u16 *)(mp + 0x2c) != 0x21) {
                    if (canAct != 0) {
                        if (*(s32 *)(mp + 0x1c4) == 0) {
                            func_80113524();
                        }
                    } else if (*(s32 *)(mp + 0x1c4) == 0) {
                        *(u32 *)(mp + 4) |= 0x100U;
                        marioSetFallPara();
                        marioChgMot(0xa);
                    }
                }
            }
        }
        if (outDist < height - stepHeight) {
            *(u32 *)(mp + 4) |= 0x200U;
        } else {
            *(u32 *)(mp + 4) &= ~0x200U;
        }
        *(u32 *)(mp + 4) |= 0x400U;
        if (func_8016a794() == 0) {
            *(u32 *)(mp + 4) |= 0x100U;
            *(f32 *)(mp + 0x234) = outY;
            return;
        }
    }
    *(u32 *)(mp + 4) &= ~0x600U;

    {
        u8 *m = (u8 *)marioGetPtr();
        height = *(f32 *)(m + 0x1a0);
        if (*(u32 *)m & 0x02000000U) {
            height = 0.4000000059604645f * height;
        }
    }

    if (func_8013c6f0(&outY, &outDist, height, 10.0f, 0) != 0) {
        f32 thresh = 0.20000000298023224f;
        if ((*(u32 *)(mp + 4) & 0x4000U) && *(u16 *)(mp + 0x2c) == 0x11) {
            thresh = height;
            thresh *= 0.4000000059604645f;
        }
        if (outDist < thresh) {
            if ((*(u32 *)mp & 0x00010000U) || func_80171e10() == 1) {
                if (*(u16 *)(mp + 0x2c) != 0x45 && *(u16 *)(mp + 0x2c) != 0x49) {
                    if (canAct != 0) {
                        func_8011372c();
                    }
                    if (!(*(u32 *)(mp + 4) & 0x100U)) {
                        Vec3 pos;
                        pos.x = *(f32 *)(mp + 0x5c);
                        pos.y = outY;
                        pos.z = *(f32 *)(mp + 0x64);
                        func_8015fee4(2, pos, *(u32 *)mp & 0x02000000U);
                        mh_play_bonk_sfx1(mp);
                    }
                }
            }
            *(u32 *)(mp + 4) |= 0x100U;
            *(f32 *)(mp + 0x234) = outY;
            return;
        }
        if ((*(u32 *)(mp + 4) & 0x100U) && (*(u32 *)mp & 0x00020000U)) {
            Vec3 pos;
            pos.x = *(f32 *)(mp + 0x5c);
            pos.y = outY;
            pos.z = *(f32 *)(mp + 0x64);
            *(u32 *)(mp + 4) &= ~0x100U;
            marioChgMot(0xa);
            marioSetFallPara();
            func_8015fee4(3, pos, *(u32 *)mp & 0x02000000U);
            mh_play_bonk_sfx2(mp);
            return;
        }
    }
    *(u32 *)(mp + 4) &= ~0x100U;
}

#ifdef __cplusplus
}
#endif


extern "C" {
extern s32 func_8011a76c(void);
extern s32 func_801767ac(void);
extern s32 func_80113cb0(void);
extern void func_801765e0(void);
extern void func_801765a4(void);
extern s32 func_801513a4(void);
extern void marioClearJumpPara(void *p);

static inline f32 get_mario_height_8013672c(void) {
    u8 *p = (u8 *)marioGetPtr();
    f32 h = *(f32 *)(p + 0x198);
    if (*(u32 *)(p + 4) & 0x00004000U) {
        return h;
    }
    return h * *(f32 *)(p + 0xc0);
}

static inline s32 is_special_mobj_8013672c(void *hit) {
    const char *name;
    if (hit == NULL) {
        return 0;
    }
    if (!(hitGetAttr(hit) & 0x80000000U)) {
        return 0;
    }
    name = mobjGetModelName(*(void **)((u8 *)hit + 0x100));
    if (strcmp(name, lbl_80334174 + 0xc0) == 0 ||
        strcmp(name, lbl_80334174 + 0xd2) == 0 ||
        strcmp(name, lbl_80334174 + 0xe1) == 0 ||
        strcmp(name, lbl_80334174 + 0xf4) == 0) {
        return 1;
    }
    return 0;
}

f32 func_8013672c(void);
f32 func_8013672c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 pos;
    Vec3 gravPos;
    Vec3 hitPos;
    Vec3 prevPos;
    Vec3 tmp;
    f32 dist;
    f32 outH = -10000.0f;

    if (*(u32 *)mp & 0x00002000U) {
        return *(f32 *)(mp + 0x60);
    }

    if (*(u16 *)(mp + 0x2c) == 0x11) {
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        dist = get_mario_height_8013672c();
        if (func_80173834() == 0) {
            f32 extra = (*(u32 *)mp & 0x00010000U) ? *(f32 *)(mp + 0xce0) : 0.0f;
            dist = 5.0f + get_mario_height_8013672c();
            *(void **)(mp + 0x1d4) = func_80137974(&pos, &dist, (s32 *)&outH, extra);
        }
    } else if (*(u32 *)(mp + 4) & 0x00400000U) {
        f32 extra = *(f32 *)(mp + 0x1358) * *(f32 *)(mp + 0x148) + *(f32 *)(mp + 0x14e8) * *(f32 *)(mp + 0x14f0);
        if (extra < 1.0f) {
            extra = 1.0f;
        }
        dist = get_mario_height_8013672c();
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        *(void **)(mp + 0x1d4) = func_80137974(&pos, &dist, (s32 *)&outH, extra);
    } else {
        f32 extra;
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        if (func_8011a76c() == 2) {
            u8 *p = (u8 *)marioGetPtr();
            f32 h = *(f32 *)(p + 0x1a0);
            if (*(u32 *)p & 0x02000000U) {
                h = 0.4f * h;
            }
            dist = *(f32 *)(mp + 0xc0) * h;
        } else {
            dist = get_mario_height_8013672c();
        }
        extra = (*(u32 *)mp & 0x00010000U) ? *(f32 *)(mp + 0xce0) : 0.0f;
        *(void **)(mp + 0x1d4) = func_80137974(&pos, &dist, (s32 *)&outH, extra);
    }

    marioGravityDotProduct((Vec3 *)(mp + 0x5c), &gravPos);
    marioGravityDotProduct(&pos, &hitPos);
    if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
        tmp.x = hitPos.x;
        tmp.y = gravPos.y;
        tmp.z = hitPos.z;
        marioApplyGravity(&tmp, mp + 0x5c);
    }
    gravPos.x = hitPos.x;
    gravPos.z = hitPos.z;

    if (*(void **)(mp + 0x1d4) != NULL) {
        if (-10000.0f != outH) {
            hitPos.y = (f32)(s32)(10.0f * (hitPos.y - outH) + 0.5f) / 10.0f - 1.0f;
        } else {
            hitPos.y = (f32)(s32)(10.0f * (hitPos.y - get_mario_height_8013672c()) + 0.5f) / 10.0f - 1.0f;
        }

        if (func_8011a76c() == 2) {
            return *(f32 *)(mp + 0x60);
        }

        if (is_special_mobj_8013672c(*(void **)(mp + 0x1d4)) != 0) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(volatile u32 *)mp |= 0x00000080U;
        }
        *(u32 *)mp |= 0x08000000U;

        if (*(u32 *)(mp + 4) & 0x00400000U) {
            return hitPos.y;
        }

        if ((*(u32 *)mp & 0x40000000U) && (hitGetAttr(*(void **)(mp + 0x1d4)) & 0x80000000U)) {
            const char *name = mobjGetModelName(*(void **)((u8 *)*(void **)(mp + 0x1d4) + 0x100));
            if (strcmp(name, lbl_80334174 + 0x110) == 0 ||
                strcmp(name, lbl_80334174 + 0x11d) == 0 ||
                strcmp(name, lbl_80334174 + 0x12e) == 0) {
                return hitPos.y;
            }
        }

        if (*(u16 *)(mp + 0x2c) == 0xd) {
            tmp.x = gravPos.x;
            tmp.z = gravPos.z;
            tmp.y = hitPos.y;
            marioApplyGravity(&tmp, mp + 0x5c);
            return *(f32 *)(mp + 0x60);
        }

        marioGravityDotProduct((Vec3 *)(mp + 0xf8), &prevPos);
        if (!(*(u32 *)mp & 0x00020000U) && hitPos.y < prevPos.y) {
            hitPos.y = prevPos.y;
            if (func_801767ac() == 0) {
                u16 mot = *(u16 *)(mp + 0x2c);
                if (mot == 0x45) {
                    if (func_80113cb0() == 0) {
                        func_80113524();
                    }
                    return *(f32 *)(mp + 0x60);
                }
                if (mot == 0x21) {
                    tmp.x = gravPos.x;
                    tmp.z = gravPos.z;
                    tmp.y = hitPos.y;
                    marioApplyGravity(&tmp, mp + 0x5c);
                    return *(f32 *)(mp + 0x60);
                }
                if (mot != 0x1b && mot != 4) {
                    if (*(u32 *)mp & 0x00100000U) {
                        if (0.0f == *(f32 *)(mp + 0x148) && 0.0f == *(f32 *)(mp + 0x168)) {
                            func_801765e0();
                        } else {
                            func_801765a4();
                        }
                        *(u32 *)mp &= ~0x000f0000U;
                        *(u32 *)(mp + 4) &= ~1U;
                        *(f32 *)(mp + 0x50) = 0.0f;
                        *(f32 *)(mp + 0x54) = 0.0f;
                        tmp.x = gravPos.x;
                        tmp.z = gravPos.z;
                        tmp.y = hitPos.y;
                        marioApplyGravity(&tmp, mp + 0x5c);
                        return *(f32 *)(mp + 0x60);
                    }
                    if ((*(u32 *)(mp + 4) & 0x00000100U) && mot == 0x49) {
                        return *(f32 *)(mp + 0x60);
                    }
                    if (mot == 0x4b || mot == 0x4c) {
                        tmp.x = gravPos.x;
                        tmp.z = gravPos.z;
                        tmp.y = hitPos.y;
                        marioApplyGravity(&tmp, mp + 0x5c);
                        return hitPos.y;
                    }
                    if (0.0f == *(f32 *)(mp + 0x148)) {
                        if (mot != 0) {
                            func_80142c58();
                        }
                    } else if (func_801513a4() != 0) {
                        if (*(u16 *)(mp + 0x2c) != 2) {
                            marioChgMot(2);
                        }
                    } else {
                        if (*(u16 *)(mp + 0x2c) != 1) {
                            marioChgMot(1);
                        }
                    }
                    tmp.x = gravPos.x;
                    tmp.z = gravPos.z;
                    tmp.y = hitPos.y;
                    marioApplyGravity(&tmp, mp + 0x5c);
                    return hitPos.y;
                }
            }
        }

        {
            u16 mot = *(u16 *)(mp + 0x2c);
            s32 doFall;
            s32 isFallMot;
            if (mot == 0x45 && !(*(u32 *)mp & 0x00020000U)) {
                if (func_80113cb0() == 0) {
                    func_80113524();
                }
                return *(f32 *)(mp + 0x60);
            }
            doFall = 0;
            isFallMot = 0;
            if (mot == 3 || mot == 7 || mot == 9) {
                doFall = 1;
                isFallMot = 1;
            } else if ((*(u32 *)mp & 0x00010000U) && (mot == 4 || mot == 0x24 || mot == 0x2a || mot == 0x1b)) {
                doFall = 1;
                isFallMot = 0;
            }
            if (doFall != 0) {
                marioClearJumpPara(mp + 0xcd8);
                *(u32 *)mp &= ~0x000f0000U;
                *(u32 *)(mp + 4) &= ~1U;
                tmp.x = gravPos.x;
                tmp.z = gravPos.z;
                tmp.y = hitPos.y;
                marioApplyGravity(&tmp, mp + 0x5c);
                if (isFallMot == 0) {
                    *(u32 *)mp |= 0x00020000U;
                    *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                    *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                    *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
                } else {
                    marioChgMot(10);
                }
                marioSetFallPara();
                *(f32 *)(mp + 0x148c) = 60.0f;
            }
        }
    } else {
        if (dist >= 0.0f && dist <= 5.0f) {
            *(u32 *)mp |= 0x08000000U;
        } else {
            *(u32 *)mp &= ~0x08000000U;
        }
    }

    return hitPos.y;
}

extern s32 func_80126618(void);
extern f32 animPoseGetLoopTimes(s32 id);

void func_80131ee8(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 off0X;
    f32 off0Y;
    f32 off1X;
    f32 off1Y;
    f32 off2X;
    f32 off2Y;
    Vec3 tmp;
    f32 sinVal;
    f32 cosVal;
    f32 ang;
    f32 scaleX;

    off2X = off2Y = 0.0f;
    { Vec3 z = {0.0f, 0.0f, 0.0f}; *(Vec3 *)(mp + 0x68) = z; }
    { Vec3 z = {0.0f, 0.0f, 0.0f}; *(Vec3 *)(mp + 0x74) = z; }
    { Vec3 z = {0.0f, 0.0f, 0.0f}; *(Vec3 *)(mp + 0x80) = z; }

    if ((*(u32 *)mp & 0x00100000U) || (*(u32 *)(mp + 4) & 0x00004000U)) {
        return;
    }

    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            off0X = 0.0f;
            off0Y = 0.0f;
            off1X = 0.0f;
            off1Y = 0.0f;
            if (*(u16 *)(mp + 0x2c) == 0x45) {
                off0X = -2.0f;
                off0Y = 3.0f;
            } else if (*(u16 *)(mp + 0x2c) == 0x46 && *(s32 *)(mp + 0x3a4) == 0 && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                if (*(u32 *)(mp + 4) & 0x00200000U) {
                    off0X = -4.0f;
                } else {
                    off0X = -2.0f;
                }
                off0Y = 3.0f;
            }
            if (*(u32 *)mp & 0x02000000U) {
                off0X = 0.4f * off0X;
                off0Y = 0.4f * off0Y;
                off1X = 0.4f * off1X;
                off1Y = 0.4f * off1Y;
            }
            break;
        case 3:
            off0X = 0.0f;
            off0Y = 0.0f;
            off1X = 0.0f;
            off1Y = 0.0f;
            if (*(u16 *)(mp + 0x2c) == 0x45) {
                off0Y = 5.0f;
            } else if (*(u16 *)(mp + 0x2c) == 0x46 && *(s32 *)(mp + 0x3a4) == 0 && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                if (*(u32 *)(mp + 4) & 0x00200000U) {
                    off0X = -5.0f;
                } else {
                    off0X = -1.0f;
                }
                off0Y = 5.0f;
            }
            if (*(u32 *)mp & 0x02000000U) {
                off0X = 0.4f * off0X;
                off0Y = 0.4f * off0Y;
                off1X = 0.4f * off1X;
                off1Y = 0.4f * off1Y;
            }
            break;
        case 1:
            if (*(u32 *)mp & 0x40000000U) {
                off0X = -12.5f;
                off0Y = 0.0f;
                off1X = 0.0f;
                off1Y = 0.0f;
            } else {
                off0X = 1.0f;
                off0Y = 0.0f;
                off1X = 0.0f;
                off1Y = 0.0f;
                if (*(u16 *)(mp + 0x2c) == 0x45) {
                    off0Y = 2.0f;
                } else if (*(u16 *)(mp + 0x2c) == 0x46 && *(s32 *)(mp + 0x3a4) == 0 && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                    off0Y = 2.0f;
                    if (*(u32 *)(mp + 4) & 0x00200000U) {
                        off0X = -2.0f;
                    }
                }
                if (*(u32 *)mp & 0x02000000U) {
                    off0X = 0.4f * off0X;
                    off0Y = 0.4f * off0Y;
                    off1X = 0.4f * off1X;
                    off1Y = 0.4f * off1Y;
                }
            }
            break;
        case 2:
            if (*(u32 *)mp & 0x40000000U) {
                off0X = 110.0f;
                off0Y = 0.0f;
                off1X = -140.0f;
                off1Y = 202.0f;
                off2X = -80.0f;
                off2Y = 95.0f;
            } else {
                off0X = 3.5f;
                off0Y = 0.0f;
                if (*(u16 *)(mp + 0x2c) == 0x4c) {
                    const char *animName = *(const char **)(mp + 0x1c);
                    s32 flag = 0;
                    if (strcmp(animName, lbl_80334174 + 0x53) == 0 || strcmp(animName, lbl_80334174 + 0x59) == 0) {
                        if (animPoseGetLoopTimes(*(s32 *)(mp + 0x24c + func_80126618() * 4)) > 0.5f) {
                            flag = 1;
                        }
                    } else if (strcmp(animName, lbl_80334174 + 0x5f) == 0 || strcmp(animName, lbl_80334174 + 0x65) == 0) {
                        flag = 1;
                    }
                    if (flag != 0) {
                        off1X = -27.0f;
                        off1Y = 2.0f;
                        if (strncmp(*(const char **)(mp + 0x1c), lbl_80334174 + 0x6b, 3) == 0) {
                            off0Y += 5.0f;
                            off1X = -21.0f;
                            off1Y = 15.0f;
                        }
                    } else {
                        off1X = -18.0f;
                        off1Y = 28.0f;
                        if (strncmp(*(const char **)(mp + 0x1c), lbl_80334174 + 0x6b, 3) == 0) {
                            off0Y += 5.0f;
                            off1Y += 5.0f;
                        }
                    }
                } else if (*(u16 *)(mp + 0x2c) == 4) {
                    off1X = -22.0f;
                    off1Y = 12.0f;
                } else if (*(u16 *)(mp + 0x2c) == 5) {
                    off1X = -18.0f;
                    off1Y = 24.0f;
                } else if (*(u16 *)(mp + 0x2c) == 0x27) {
                    off1X = 0.0f;
                    off1Y = 0.0f;
                } else {
                    off1X = -18.0f;
                    off1Y = 28.0f;
                    if (*(u16 *)(mp + 0x2c) == 0x45) {
                        off0Y += 5.0f;
                        off1Y += 5.0f;
                    } else if (*(u16 *)(mp + 0x2c) == 0x46 && *(s32 *)(mp + 0x3a4) == 0 && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                        off0Y += 5.0f;
                        off1Y += 5.0f;
                    }
                }
                if (*(u32 *)mp & 0x02000000U) {
                    off0X = 0.4f * off0X;
                    off0Y = 0.4f * off0Y;
                    off1X = 0.4f * off1X;
                    off1Y = 0.4f * off1Y;
                }
            }
            break;
    }

    if (*(u16 *)(mp + 0x2c) == 0x2b) {
        ang = func_8016c648();
    } else {
        ang = reviseAngle(*(f32 *)(mp + 0x180));
    }

    if (ang >= 90.0f && ang <= 270.0f) {
        f32 t = __fabsf(ang - 180.0f) / 90.0f;
        off0X = -off0X * (1.0f - t);
        off1X = -off1X * (1.0f - t);
        off2X = -off2X * (1.0f - t);
    } else if (ang < 90.0f) {
        f32 t = 1.0f - ang / 90.0f;
        off0X *= t;
        off1X *= t;
        off2X *= t;
    } else {
        f32 t = ang - 270.0f;
        off0X = (off0X * t) / 90.0f;
        off1X = (off1X * t) / 90.0f;
        off2X = (off2X * t) / 90.0f;
    }

    if (*(f32 *)(mp + 0x1a4) > *(f32 *)(mp + 0x194)) {
        scaleX = 1.0f;
    } else {
        scaleX = *(f32 *)(mp + 0x1a4) / *(f32 *)(mp + 0x194);
    }

    off0X *= scaleX;
    off1X *= scaleX;
    off2X *= scaleX;
    off0Y *= *(f32 *)(mp + 0xc0);
    off1Y *= *(f32 *)(mp + 0xc0);
    off2Y *= *(f32 *)(mp + 0xc0);

    sincosf(reviseAngle(*(f32 *)(mp + 0x170) + 90.0f), &sinVal, &cosVal);

    PSVECScale(mp + 0x1364, &tmp, off0X * sinVal);
    PSVECAdd(mp + 0x68, &tmp, mp + 0x68);
    PSVECScale(mp + 0x1370, &tmp, off0Y);
    PSVECAdd(mp + 0x68, &tmp, mp + 0x68);
    PSVECScale(mp + 0x137c, &tmp, off0X * cosVal);
    PSVECAdd(mp + 0x68, &tmp, mp + 0x68);

    PSVECScale(mp + 0x1364, &tmp, off1X * sinVal);
    PSVECAdd(mp + 0x74, &tmp, mp + 0x74);
    PSVECScale(mp + 0x1370, &tmp, off1Y);
    PSVECAdd(mp + 0x74, &tmp, mp + 0x74);
    PSVECScale(mp + 0x137c, &tmp, off1X * cosVal);
    PSVECAdd(mp + 0x74, &tmp, mp + 0x74);

    if ((s32)*(u8 *)(mp + 0x38) == 2 && (*(u32 *)mp & 0x40000000U)) {
        PSVECScale(mp + 0x1364, &tmp, off2X * sinVal);
        PSVECAdd(mp + 0x80, &tmp, mp + 0x80);
        PSVECScale(mp + 0x1370, &tmp, off2Y);
        PSVECAdd(mp + 0x80, &tmp, mp + 0x80);
        PSVECScale(mp + 0x137c, &tmp, off2X * cosVal);
        PSVECAdd(mp + 0x80, &tmp, mp + 0x80);
    }
}

#pragma dont_inline on
struct HitCheck72;
void func_80132610(Vec3 * dst, const Vec3 * src);
f32 func_801317a0(void);
s32 func_8013262c(void);
s32 func_80134404(u8 *mp, struct HitCheck72 *checks, u8 flag, Vec3 *outExtraIdx_v, f32 radius, f32 upOff, f32 downLen);

extern s32 func_8012b4ac(void);

typedef struct {
    u32 unk_00;
    u32 flags;
    u32 unk_08;
    Vec3 origin;
    Vec3 dir;
    u8 pad_24[0x18];
    f32 len;
    s32 unk_40;
    u32 unk_44;
} MarioHitRay72;

s32 func_80134404(u8 *mp, struct HitCheck72 *checks, u8 flag, Vec3 *outExtraIdx_v, f32 radius, f32 upOff, f32 downLen) {
    HitCopy72 *outArr = (HitCopy72 *)checks;
    s32 *outExtraIdx = (s32 *)outExtraIdx_v;
    MarioHitRay72 ray;
    Vec3 base;
    Vec3 sideA;
    Vec3 sideB;
    Vec3 fwdDir;
    Vec3 tmp;
    f32 s1, c1;
    f32 s2, c2;
    f32 ang;
    s32 count;
    s32 is3d;
    f32 d;
    f32 step;

    if (*(u32 *)mp & 0x40000000U) {
        flag = 0;
    }

    PSVECScale(mp + 0x1370, &tmp, upOff);
    PSVECAdd(mp + 0x5c, &tmp, &base);
    PSVECAdd(&base, mp + 0x68, &base);

    if (func_8012b4ac() != 0 && !(*(u32 *)(mp + 4) & 0x4000U)) {
        f32 off;
        sincosf(func_8015051c(180.0f + *(f32 *)(mp + 0x184)), &s1, &c1);
        switch (*(s8 *)(mp + 0x38)) {
            case 0: off = 4.0f; break;
            case 1: off = 4.5f; break;
            case 2: off = 8.5f; break;
            case 3: off = 4.0f; break;
        }
        if (*(u32 *)mp & 0x02000000U) {
            off = 0.4f * off;
        }
        PSVECScale(mp + 0x1364, &tmp, off * s1);
        PSVECAdd(&base, &tmp, &base);
        PSVECScale(mp + 0x137c, &tmp, off * c1);
        PSVECAdd(&base, &tmp, &base);
    }

    {
        if (*(f32 *)(mp + 0x148)) {
        ang = *(f32 *)(mp + 0x178);
    } else {
        f32 baseAng;
        reviseAngle(*(f32 *)(mp + 0x180));
        if (*(f32 *)(mp + 0x180) >= 90.0f && *(f32 *)(mp + 0x180) <= 270.0f) {
            baseAng = 180.0f;
        } else {
            baseAng = 0.0f;
        }
        ang = func_8015051c(baseAng);
        }
    }

    if (marioCheck3d() == 0) {
        is3d = 0;
    } else {
        is3d = 1;
        if (radius > 25.0f) {
            sincosf(reviseAngle(ang - 90.0f), &s1, &c1);
            s1 *= 25.0f;
            c1 *= 25.0f;
        } else {
            sincosf(reviseAngle(ang - 90.0f), &s1, &c1);
            s1 *= radius;
            c1 *= radius;
        }
        PSVECScale(mp + 0x1364, &tmp, s1);
        PSVECAdd(&base, &tmp, &sideA);
        PSVECSubtract(&base, &tmp, &sideB);
        PSVECScale(mp + 0x137c, &tmp, c1);
        PSVECAdd(&sideA, &tmp, &sideA);
        PSVECSubtract(&sideB, &tmp, &sideB);
    }

    PSVECScale(mp + 0x1370, &ray.dir, -1.0f);
    ray.len = upOff + downLen;
    ray.flags = (marioCheck3d() == 0) ? 0x20000000U : 0x40000000U;
    ray.unk_40 = 0;

    sincosf(ang, &s1, &c1);
    PSVECScale(mp + 0x1364, &fwdDir, s1);
    PSVECScale(mp + 0x137c, &tmp, c1);
    PSVECAdd(&fwdDir, &tmp, &fwdDir);

    step = 25.0f;
    if (*(s8 *)(mp + 0x38) == 2 && func_8013262c() == 2) {
        step = 12.5f;
    }

    count = 0;
    for (d = 0.0f; d < radius; d += step) {
        PSVECScale(&fwdDir, &tmp, d);
        PSVECAdd(&base, &tmp, &ray.origin);
        func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
        count++;
        if (is3d != 0) {
            PSVECAdd(&sideA, &tmp, &ray.origin);
            func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
            PSVECAdd(&sideB, &tmp, &ray.origin);
            func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
            count += 2;
        }
        if (d > 0.0f) {
            PSVECSubtract(&base, &tmp, &ray.origin);
            func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
            count++;
            if (is3d != 0) {
                PSVECSubtract(&sideA, &tmp, &ray.origin);
                func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
                PSVECSubtract(&sideB, &tmp, &ray.origin);
                func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
                count += 2;
            }
        }
    }

    PSVECScale(&fwdDir, &tmp, radius);
    PSVECAdd(&base, &tmp, &ray.origin);
    func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
    count++;
    if (flag != 0 && is3d != 0) {
        PSVECAdd(&sideA, &tmp, &ray.origin);
        func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
        PSVECAdd(&sideB, &tmp, &ray.origin);
        func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
        count += 2;
    }
    PSVECSubtract(&base, &tmp, &ray.origin);
    func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
    count++;
    if (flag != 0 && is3d != 0) {
        PSVECSubtract(&sideA, &tmp, &ray.origin);
        func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
        PSVECSubtract(&sideB, &tmp, &ray.origin);
        func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
        count += 2;
    }

    *outExtraIdx = -1;
    if (flag != 0) {
        *outExtraIdx = count;
        radius = 0.375f * func_801317a0();
        sincosf(reviseAngle(ang - 90.0f), &s2, &c2);
        s2 *= radius;
        c2 *= radius;
        PSVECScale(mp + 0x1364, &tmp, s2);
        PSVECAdd(&base, &tmp, &sideA);
        PSVECSubtract(&base, &tmp, &sideB);
        PSVECScale(mp + 0x137c, &tmp, c2);
        PSVECAdd(&sideA, &tmp, &sideA);
        PSVECSubtract(&sideB, &tmp, &sideB);
        if (is3d != 0) {
            func_80132610(&ray.origin, &sideA);
            func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
            func_80132610(&ray.origin, &sideB);
            func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
            count += 2;
        }
        PSVECScale(&fwdDir, &tmp, radius);
        PSVECAdd(&base, &tmp, &ray.origin);
        func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
        count++;
        if (is3d != 0) {
            PSVECAdd(&sideA, &tmp, &ray.origin);
            func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
            PSVECAdd(&sideB, &tmp, &ray.origin);
            func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
            count += 2;
        }
        PSVECSubtract(&base, &tmp, &ray.origin);
        func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
        count++;
        if (is3d != 0) {
            PSVECSubtract(&sideA, &tmp, &ray.origin);
            func_80134ba8(&outArr[count], (const HitCopy72 *)&ray);
            PSVECSubtract(&sideB, &tmp, &ray.origin);
            func_80134ba8(&outArr[count + 1], (const HitCopy72 *)&ray);
            count += 2;
        }
    }

    return count;
}
#pragma dont_inline off


static inline f32 mh_get_height_b668(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (mh_get_count() > 1) {
        f32 d;
        func_80131ee8();
        d = PSVECDotProduct(mp + 0x1370, mp + 0x74);
        {
            u8 *mp2 = (u8 *)marioGetPtr();
            f32 h;
            if (mh_get_count() <= 1) {
                __assert2(lbl_80334174, 0x392, lbl_80334174 + 0xc, lbl_80334174 + 0x2a);
            }
            {
                u32 f = *(u32 *)mp2;
                if (f & 0x40000000U) {
                    h = 220.0f;
                } else {
                    h = 35.0f * *(f32 *)(mp2 + 0xc0);
                }
                if (f & 0x02000000U) {
                    h = 0.4f * h;
                }
            }
            return d + h;
        }
    }
    {
        u8 *m = (u8 *)marioGetPtr();
        f32 h = *(f32 *)(m + 0x198);
        if (*(u32 *)(m + 4) & 0x4000U) {
            return h;
        }
        return h * *(f32 *)(m + 0xc0);
    }
}

f32 func_8013b668(void);
f32 func_8013b668(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 angles[4] = { 0.0f, 180.0f, 90.0f, 270.0f };
    s32 bestIdx[2][2] = { { -1, -1 }, { -1, -1 } };
    f32 rayDist = 1000.0f;
    u8 rays[24][0x48];
    Vec3 offsets[4];
    Vec3 basePos;
    Vec3 dir;
    Vec3 tmp;
    f32 h = mh_get_height_b668();
    u32 mask;
    s32 totalRays;
    s32 i;
    s32 dirCount;
    s32 numSteps;
    f32 baseAng;
    s32 j;
    f32 minDist;

    PSVECScale((Vec3 *)(mp + 0x1370), &tmp, 0.1f);
    PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, &basePos);
    if (marioCheck3d() == 0) {
        dirCount = 4;
        mask = 0x20000000U;
    } else {
        dirCount = 4;
        mask = 0x40000000U;
    }
    numSteps = (s32)((12.5f + h) / 25.0f);
    if (numSteps == 0) {
        numSteps = 1;
    }
    numSteps++;
    if (numSteps > 24 / dirCount) {
        numSteps = 24 / dirCount;
    }
    if (*(u16 *)(mp + 0x2c) == 0x2b) {
        baseAng = func_80150688(func_8016c648());
    } else {
        baseAng = func_80150688(*(f32 *)(mp + 0x184));
    }
    if (mh_get_count() >= 2) {
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x68)));
        PSVECSubtract((Vec3 *)(mp + 0x68), &tmp, &offsets[0]);
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x74)));
        PSVECSubtract((Vec3 *)(mp + 0x74), &tmp, &offsets[1]);
        {
            Vec3 z0 = {0};
            Vec3 z1 = {0};
            offsets[2] = z0;
            offsets[3] = z1;
        }
    } else {
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x68)));
        PSVECSubtract((Vec3 *)(mp + 0x68), &tmp, &offsets[0]);
        {
            Vec3 z0 = {0};
            Vec3 z1 = {0};
            Vec3 z2 = {0};
            offsets[0] = z0;
            offsets[2] = z1;
            offsets[3] = z2;
        }
    }

    for (i = 0, totalRays = 0; i < dirCount; i++) {
        f32 s, c;
        sincosf(baseAng + angles[i], &s, &c);
        PSVECScale((Vec3 *)(mp + 0x1364), &dir, s);
        PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c);
        PSVECAdd(&dir, &tmp, &dir);
        dir.x = (f32)(s32)(1000.0f * dir.x + (dir.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dir.y = (f32)(s32)(1000.0f * dir.y + (dir.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        dir.z = (f32)(s32)(1000.0f * dir.z + (dir.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        for (j = 0; j < numSteps - 1; j++) {
            PSVECScale((Vec3 *)(mp + 0x1370), &tmp, 25.0f * (f32)j);
            PSVECAdd(&basePos, &tmp, (Vec3 *)(rays[totalRays] + 0xc));
            PSVECAdd((Vec3 *)(rays[totalRays] + 0xc), &offsets[i], (Vec3 *)(rays[totalRays] + 0xc));
            *(Vec3 *)(rays[totalRays] + 0x18) = dir;
            *(f32 *)(rays[totalRays] + 0x3c) = rayDist;
            *(u32 *)(rays[totalRays] + 4) = mask;
            totalRays++;
        }
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, h);
        PSVECAdd(&basePos, &tmp, (Vec3 *)(rays[totalRays] + 0xc));
        PSVECAdd((Vec3 *)(rays[totalRays] + 0xc), &offsets[i], (Vec3 *)(rays[totalRays] + 0xc));
        *(Vec3 *)(rays[totalRays] + 0x18) = dir;
        *(f32 *)(rays[totalRays] + 0x3c) = rayDist;
        *(u32 *)(rays[totalRays] + 4) = mask;
        totalRays++;
    }

    func_800710b4(rays, totalRays, (s32 (*)(u8 *, u8 *))func_80132d7c, h);

    minDist = 10000.0f;
    {
        s32 idx;
        for (i = 0, idx = 0; i < dirCount; i++) {
            for (j = 0; j < numSteps; j++, idx++) {
                if (*(void **)(rays[idx] + 0x44) != NULL) {
                    if (((s32 *)bestIdx)[i] < 0) {
                        ((s32 *)bestIdx)[i] = idx;
                    } else if (*(f32 *)(rays[((s32 *)bestIdx)[i]] + 0x3c) > *(f32 *)(rays[idx] + 0x3c)) {
                        ((s32 *)bestIdx)[i] = idx;
                    }
                }
            }
        }
    }
    for (i = 0; i < dirCount / 2; i++) {
        s32 a = bestIdx[i][0];
        if (a >= 0) {
            s32 b = bestIdx[i][1];
            if (b >= 0) {
                u8 *ra = rays[a];
                u8 *rb = rays[b];
                if (*(void **)(ra + 0x44) != NULL && *(void **)(rb + 0x44) != NULL) {
                    Vec3 diff;
                    f32 d;
                    PSVECSubtract((Vec3 *)(ra + 0x24), (Vec3 *)(rb + 0x24), &diff);
                    PSVECScale((Vec3 *)(mp + 0x1370), &tmp, PSVECDotProduct((Vec3 *)(mp + 0x1370), &diff));
                    PSVECSubtract(&diff, &tmp, &diff);
                    d = PSVecMag(&diff);
                    if (minDist > d) {
                        minDist = d;
                    }
                }
            }
        }
    }
    return minDist;
}


s32 func_8013c6f0(f32 *outY, f32 *outDist, f32 height, f32 margin, s32 flag) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 angle;
    f32 h;
    f32 startY;
    f32 radius;
    f32 s;
    f32 c;
    f32 dz;
    f32 dx;
    Vec3 left;
    Vec3 right;
    HitCheck72 param;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 scSin;
    f32 scCos;
    HitCheck72 hc[24];
    s32 count;
    f32 step;
    s32 i;

    if (*(u32 *)(mp + 0) & 0x00000300U) {
        *outY = *(f32 *)(mp + 0x60);
        return 0;
    }

    *outY = *(f32 *)(mp + 0x60);
    *outDist = -10000.0f;

    if (*(f32 *)(mp + 0x148) != 0.0f) {
        angle = *(f32 *)(mp + 0x178);
    } else {
        angle = func_8015051c(*(f32 *)(mp + 0x180));
    }

    h = 10.0f + height;
    if (flag != 0) {
        startY = *(f32 *)(mp + 0x60) + h;
    } else {
        startY = *(f32 *)(mp + 0x60) - 10.0f;
    }
    startY += *(f32 *)(mp + 0x6c);

    if (*(u32 *)(mp + 0) & 0x00100000U) {
        radius = 0.425f * (*(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc));
    } else {
        radius = 0.375f * (*(f32 *)(mp + 0x194) * *(f32 *)(mp + 0xbc));
    }

    s = (f32)sin(0.01745329238474369f * angle);
    c = (f32)cos(0.01745329238474369f * angle);
    dz = radius * s;
    dx = radius * (-c);

    left = (Vec3){ *(f32 *)(mp + 0x5c) - dx, startY, *(f32 *)(mp + 0x64) + dz };
    right = (Vec3){ *(f32 *)(mp + 0x5c) + dx, startY, *(f32 *)(mp + 0x64) - dz };

    PSVECAdd(&left, (Vec3 *)(mp + 0x68), &left);
    PSVECAdd(&right, (Vec3 *)(mp + 0x68), &right);

    if (flag != 0) {
        param.dir = (Vec3){ 0.0f, -1.0f, 0.0f };
    } else {
        param.dir = (Vec3){ 0.0f, 1.0f, 0.0f };
    }

    param.dist = h + margin;
    param.mask = marioCheck3d() ? 0x40000000U : 0x20000000U;
    param.unk_0x08 = 0x200;
    param.unk_0x40 = 0;

    cx = *(f32 *)(mp + 0x5c) + *(f32 *)(mp + 0x68);
    cy = *(f32 *)(mp + 0x60) + *(f32 *)(mp + 0x6c);
    cz = *(f32 *)(mp + 0x64) + *(f32 *)(mp + 0x70);

    sincosf(angle, &scSin, &scCos);

    count = 0;
    for (step = 0.0f; step < radius; step += 25.0f) {
        f32 ox = scSin * step;
        f32 oz = scCos * step;
        param.start = (Vec3){ cx + ox, startY, cz + oz };
        hc[count++] = param;
        if (!(*(u32 *)mp & 0x40000000U)) {
            param.start = (Vec3){ left.x + ox, startY, left.z + oz };
            hc[count++] = param;
            param.start = (Vec3){ right.x + ox, startY, right.z + oz };
            hc[count++] = param;
        }
        if (step > 0.0f) {
            ox = -ox;
            oz = -oz;
            param.start = (Vec3){ cx + ox, startY, cz + oz };
            hc[count++] = param;
            if (!(*(u32 *)mp & 0x40000000U)) {
                param.start = (Vec3){ left.x + ox, startY, left.z + oz };
                hc[count++] = param;
                param.start = (Vec3){ right.x + ox, startY, right.z + oz };
                hc[count++] = param;
            }
        }
    }

    {
        f32 ex = scSin * radius;
        f32 ez = scCos * radius;
        param.start = (Vec3){ cx + ex, startY, cz + ez };
        hc[count++] = param;
        param.start = (Vec3){ cx - ex, startY, cz - ez };
        hc[count++] = param;
    }

    func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_8013c01c, radius);
    for (i = 0; i < count; i++) {
        if (hc[i].unk_0x44 != 0) {
            *outY = hc[i].unk_0x24.y;
            *outDist = hc[i].unk_0x24.y - cy;
            return (s32)hc[i].unk_0x44;
        }
    }
    return 0;
}

}

static inline f32 mh_get_w_7974(u8 *mp) {
    u32 f = *(u32 *)marioGetPtr();
    f32 w;
    if (f & 0x40000000U) {
        w = 250.0f;
    } else {
        w = 32.0f;
        if (f & 0x02000000U) {
            w = 0.4f * w;
        }
    }
    if (*(f32 *)(mp + 0x1a4) > *(f32 *)(mp + 0x194)) {
        return w;
    }
    return (w * *(f32 *)(mp + 0x1a4)) / *(f32 *)(mp + 0x194);
}

void *func_80137974(Vec3 *pos, f32 *outY, s32 *outH_raw, f32 extraY) {
    typedef struct { u8 pad0[0x9b8]; void *hits[20]; s32 cnt; Vec3 starts[20]; } MpHitArr;
    u8 *mp = (u8 *)marioGetPtr();
    s32 isSlim = func_80176a10();
    f32 *outH = (f32 *)outH_raw;
    void *hit;
    void *hitResult;
    s32 count;
    s32 i;
    s32 pass;
    HitCheck72 hc[20];
    Vec3 gravBase;
    Vec3 gHit;
    Vec3 norm;
    Vec3 tmpVec;
    Vec3 savedOff;
    Vec3 gNorm;

    *outH = mh_get_mario_h();

    for (pass = 2; pass > 0; pass--) {
        f32 width;
        f32 h;
        f32 minGap;

        savedOff = *(Vec3 *)(mp + 0x68);
        if (pass == 2) {
            if (mh_get_count() < 2) {
                continue;
            }
            width = mh_get_w_7974(mp);
            width *= 0.15f;
            {
                u32 f = *(u32 *)marioGetPtr();
                f32 bh;
                if (f & 0x40000000U) {
                    bh = 220.0f;
                } else {
                    bh = 35.0f;
                    if (f & 0x02000000U) {
                        bh = 0.4f * bh;
                    }
                }
                h = *(f32 *)(mp + 0xc0) * bh;
            }
            *(Vec3 *)(mp + 0x68) = *(Vec3 *)(mp + 0x74);
        } else {
            h = *outY;
            width = 0.5f * (0.3f * *(f32 *)(mp + 0x1a4));
        }

        count = func_80137180(mp, hc, pos, width, h, h + extraY);
        *(s32 *)(mp + 0xa08) = count;
        if (count > 20) {
            __assert2(lbl_80334174, 0xe7e, lbl_80334174 + 0x13f, lbl_80334174 + 0x175, count);
        }

        if (*(u16 *)(mp + 0x2c) != 0x11) {
            if (!(*(u32 *)mp & 0x00020000U)) {
                func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132c98, width);
            } else if (func_80176a10() != 0) {
                func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132eb4, width);
            } else {
                func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132d7c, width);
            }
        } else {
            if (func_80171e10() == 1) {
                func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132c98, width);
            } else {
                func_800710b4(hc, count, (s32 (*)(u8 *, u8 *))func_80132d7c, width);
            }
        }

        PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(mp + 0x68), &tmpVec);
        marioGravityDotProduct(&tmpVec, &gravBase);
        minGap = -1.0f;
        hitResult = NULL;

        for (i = 0; i < count; i++) {
            ((MpHitArr *)mp)->hits[i] = NULL;
            ((MpHitArr *)mp)->starts[i] = hc[i].start;
            if (isSlim != 0) {
                hc[i].unk_0x44 = 0;
            }
            hit = (void *)hc[i].unk_0x44;
            if (hit == NULL) {
                continue;
            }
            {
                u8 *m2;
                f32 slopeAng;
                f32 maxSlope;
                norm = hc[i].unk_0x30;
                m2 = (u8 *)marioGetPtr();
                marioGravityDotProduct(&norm, &gNorm);
                *(f32 *)(m2 + 0x23c) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * gNorm.z, 100.0f * gNorm.y) - 180.0f) + 0.5f) / 100.0f;
                *(f32 *)(m2 + 0x240) = 0.0f;
                *(f32 *)(m2 + 0x244) = (f32)(s32)(100.0f * (angleABf(0.0f, 0.0f, 100.0f * gNorm.x, 100.0f * gNorm.y) - 180.0f) + 0.5f) / 100.0f;
                slopeAng = angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y);
                maxSlope = (*(u32 *)(mp + 8) & 0x01000000U) ? 75.0f : 50.0f;
                if (slopeAng <= 180.0f - maxSlope && slopeAng >= maxSlope) {
                    PSVECScale((Vec3 *)(mp + 0x1364), &tmpVec, 1.2f * PSVECDotProduct((Vec3 *)(mp + 0x1364), &norm));
                    PSVECAdd(pos, &tmpVec, pos);
                    PSVECScale((Vec3 *)(mp + 0x137c), &tmpVec, 1.2f * PSVECDotProduct((Vec3 *)(mp + 0x137c), &norm));
                    PSVECAdd(pos, &tmpVec, pos);
                    continue;
                }
            }
            marioGravityDotProduct(&hc[i].unk_0x24, &gHit);
            gHit.y = (f32)(s32)(100.0f * gHit.y + 0.5f * h) / 100.0f;
            {
                s32 ok;
                if (*(f32 *)(mp + 0xce0) / marioGameGetSpeedScale() < -10.0f) {
                    ok = 0;
                } else {
                    ok = (gravBase.y + (h + extraY) >= gHit.y);
                }
                if (ok) {
                    if (hitResult == NULL) {
                        tmpVec.x = gravBase.x - PSVECDotProduct((Vec3 *)(mp + 0x1364), (Vec3 *)(mp + 0x68));
                        tmpVec.z = gravBase.z - PSVECDotProduct((Vec3 *)(mp + 0x137c), (Vec3 *)(mp + 0x68));
                        tmpVec.y = gHit.y;
                        marioApplyGravity(&tmpVec, pos);
                        if (pass == 2) {
                            u32 f = *(u32 *)marioGetPtr();
                            f32 bh;
                            if (f & 0x40000000U) {
                                bh = 220.0f;
                            } else {
                                bh = 35.0f;
                                if (f & 0x02000000U) {
                                    bh = 0.4f * bh;
                                }
                            }
                            *outH = *(f32 *)(mp + 0xc0) * bh + PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x68));
                        } else {
                            *outH = mh_get_mario_h() + PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x68));
                        }
                        minGap = 0.0f;
                        hitResult = hit;
                    }
                } else {
                    f32 gap = (gHit.y - gravBase.y) - h;
                    if (hitResult == NULL) {
                        if (minGap < 0.0f || minGap > gap) {
                            minGap = gap;
                        }
                    }
                    hit = NULL;
                }
            }
            ((MpHitArr *)mp)->hits[i] = hit;
        }

        *(Vec3 *)(mp + 0x68) = savedOff;
        if (pass != 2 || hitResult != NULL) {
            *outY = minGap;
            return hitResult;
        }
    }
    return NULL;
}

extern "C" void *memset(void *, int, u32);
extern "C" f32 func_8013b668(void);
extern "C" f32 func_80150688(f32);
extern "C" f32 PSVecMag(const Vec3 *);

static inline s32 mh_a9ac_1d28(void) {
    u8 *mp2 = (u8 *)marioGetPtr();
    if (*(u32 *)mp2 & 0x40000000U) {
        return 1;
    }
    if (*(u32 *)(mp2 + 4) & 0x4000U) {
        return 1;
    }
    if (*(u16 *)(mp2 + 0x2c) == 0x27) {
        return 1;
    }
    return (*(u32 *)mp2 & 0x00100000U) ? 1 : 0;
}

static inline s32 mh_a9ac_262c(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(s8 *)(mp + 0x38) != 2) {
        return 1;
    }
    if (*(u32 *)mp & 0x40000000U) {
        return 3;
    }
    return mh_a9ac_1d28() != 0 ? 1 : 2;
}

static inline f32 mh_a9ac_1b0c(void) {
    marioGetPtr();
    if (mh_a9ac_262c() > 1) {
        f32 base = 16.0f + __fabsf(-18.0f);
        u8 *mp3 = (u8 *)marioGetPtr();
        f32 w = (*(u32 *)(mp3 + 4) & 0x4000U) ? *(f32 *)(mp3 + 0x194) : (*(f32 *)(mp3 + 0x194) * *(f32 *)(mp3 + 0xbc));
        f32 halfW = 0.5f * w;
        return base + halfW;
    } else {
        u8 *mp3 = (u8 *)marioGetPtr();
        f32 r = *(f32 *)(mp3 + 0x19c);
        if (*(u32 *)mp3 & 0x02000000U) {
            r = 0.4f * r;
        }
        return r;
    }
}

static inline f32 mh_a9ac_bowser_w(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u32 f0 = *(u32 *)mp;
    if (f0 & 0x40000000U) {
        return 250.0f;
    }
    {
        f32 w = 32.0f;
        if (f0 & 0x02000000U) {
            w = 0.4f * w;
        }
        return w;
    }
}

static inline f32 mh_a9ac_bowser_h(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u32 f0 = *(u32 *)mp;
    if (f0 & 0x40000000U) {
        return 220.0f;
    }
    {
        f32 h = 35.0f;
        if (f0 & 0x02000000U) {
            h = 0.4f * h;
        }
        return h;
    }
}

s32 func_8013a9ac(Vec3 *pos, f32 unused_f1, f32 startAng, f32 width, f32 height) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 numHeights;
    s32 numAngles = 8;
    s32 pass;
    HitCheck72 checks[24];
    HitCheck72 ray;
    Vec3 pushHistory[2];
    f32 heights[3];
    Vec3 push;
    Vec3 firstPush;
    Vec3 off;
    Vec3 basePos;
    Vec3 savedPos;
    f32 bufX[3];
    Vec3 zeroVec;
    f32 bufZ[3];
    f32 bufY[3];
    f32 rayDist;
    (void)unused_f1;

    if (func_80176a10() != 0) {
        return 0;
    }

    if (*(s8 *)(mp + 0x38) == 2 && mh_a9ac_262c() == 2) {
        f32 d = func_8013b668();
        if (d < mh_a9ac_1b0c()) {
            return 0;
        }
    }

    memset(pushHistory, 0, sizeof(pushHistory));
    bufX[0] = pos->x;
    bufY[1] = pos->y;
    bufZ[2] = pos->z;

    if (!marioCheck3d()) {
        numAngles = 2;
    }

    for (pass = 2; pass > 0; pass--) {
        savedPos = *pos;
        if (pass == 2) {
            if (mh_a9ac_262c() < 2) {
                continue;
            }
            if (*(f32 *)(mp + 0x1a4) > *(f32 *)(mp + 0x194)) {
                rayDist = 0.5f * mh_a9ac_bowser_w();
            } else {
                rayDist = 0.5f * (*(f32 *)(mp + 0x1a4) * mh_a9ac_bowser_w() / *(f32 *)(mp + 0x194));
            }
            if (*(f32 *)(mp + 0xc0) * mh_a9ac_bowser_h() > 25.0f) {
                heights[0] = 0.0f;
                heights[1] = 25.0f;
                heights[2] = *(f32 *)(mp + 0xc0) * mh_a9ac_bowser_h() - 1.0f;
                if (heights[2] < 0.0f) {
                    heights[2] = 0.0f;
                }
                numHeights = 3;
            } else {
                heights[0] = 0.0f;
                heights[1] = *(f32 *)(mp + 0xc0) * mh_a9ac_bowser_h() - 1.0f;
                if (heights[1] < 0.0f) {
                    heights[1] = 0.0f;
                }
                numHeights = 2;
            }
            off = *(Vec3 *)(mp + 0x74);
        } else {
            rayDist = 0.5f * width;
            if (*(u32 *)(mp + 4) & 0x4000U) {
                heights[0] = 1.0f;
            } else {
                heights[0] = 11.0f;
            }
            heights[1] = height - 1.0f;
            numHeights = 2;
            off = *(Vec3 *)(mp + 0x68);
        }

        PSVECAdd(pos, &off, &basePos);
        if (func_8013a464(checks, 24, numAngles, heights, numHeights, &basePos, 1, &push, startAng, rayDist) != 0) {
            f32 maxPush = 0.125f * width;
            u16 mot;
            firstPush = push;
            pushHistory[pass - 1] = push;

            mot = *(u16 *)(mp + 0x2c);
            if (mot == 0xa || mot == 0xb) {
                maxPush = 0.25f * width;
            }
            if (*(u32 *)(mp + 4) & 0x4000U) {
                maxPush = 0.5f * width;
            }
            if (*(u32 *)(mp + 0) & 0x00100000U) {
                maxPush = 0.5f * width;
                if (maxPush > 3.0f) {
                    maxPush = 3.0f;
                }
            }
            if (*(u32 *)(mp + 0x10) & 0x00000400U) {
                maxPush *= *(f32 *)(gp + 0x1c);
            }
            if (maxPush < 1.0f) {
                maxPush = 1.0f;
            }

            {
                f32 mag = PSVecMag(&push);
                if (mag > maxPush) {
                    PSVECScale(&push, &push, maxPush / mag);
                }
            }
            PSVECAdd(pos, &push, pos);
            basePos = *pos;

            if (func_8013a464(checks, 24, numAngles, heights, numHeights, &basePos, 0, &push, startAng, rayDist) != 0) {
                if (!(PSVECDotProduct(&firstPush, &push) >= 0.0f)) {
                    if (!marioCheck3d()) {
                        *(u32 *)&zeroVec.x = 0;
                        *(u32 *)&zeroVec.y = 0;
                        *(u32 *)&zeroVec.z = 0;
                        *pos = savedPos;
                        pushHistory[pass - 1] = zeroVec;
                    } else {
                        PSVECScale(&push, &push, 0.5f);
                        PSVECAdd(pos, &push, pos);
                    }
                }
            }
        }
    }

    if (*(s8 *)(mp + 0x38) == 2 && (*(u32 *)(mp + 0) & 0x40000000U)) {
        f32 s, c;
        sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
        f32 maxDist = 50.0f + width;
        ray.start.x = 0.5f * (s * width) + (pos->x + *(f32 *)(mp + 0x68));
        ray.start.y = 12.5f + (pos->y + *(f32 *)(mp + 0x6c));
        ray.start.z = 0.5f * (c * width) + (pos->z + *(f32 *)(mp + 0x70));
        ray.dir.x = -s;
        ray.dir.y = 0.0f;
        ray.dir.z = -c;
        ray.dist = maxDist;
        ray.mask = 0x20000000U;
        if (hitCheckVecFilter(&ray, (s32 (*)(u8 *, u8 *))func_80132d7c) != 0) {
            if (ray.dist < 0.5f * width) {
                f32 step = 0.25f * width;
                pos->x += s * step;
                pos->z += c * step;
            }
        }
    }

    return 0;
}

extern "C" s32 func_8016c694(void);

s32 func_80134dd8(void * outPos_v, void * outDist_v, void * outAngle_v, f32 f1, f32 f2) {
    Vec3 * outPos = (Vec3 *)outPos_v;
    f32 * outDist = (f32 *)outDist_v;
    f32 * outAngle = (f32 *)outAngle_v;
    u8 * mp;
    f32 savedAngle;
    f32 downLen;
    f32 upOff;
    f32 radius;
    u8 flag;
    s32 extraIdx;
    s32 count;
    s32 i;
    Vec3 sumPos;
    Vec3 gCurPos;
    HitCheck72 checks[24];
    f32 angles[24];
    s32 bestHit;
    s32 slopeSet;
    f32 bestY;

    mp = (u8 *)marioGetPtr();
    savedAngle = *(f32 *)(mp + 0x238);
    *(f32 *)(mp + 0x23c) = 0.0f;
    *(f32 *)(mp + 0x240) = 0.0f;
    *(f32 *)(mp + 0x244) = 0.0f;
    *(f32 *)(mp + 0x238) = 0.0f;

    if ((*(u32 *)(mp + 0x0) & 0x00000300U) || *(u32 *)(mp + 0x3b0) != 0) {
        outPos->x = *(f32 *)(mp + 0x5c);
        outPos->y = *(f32 *)(mp + 0x60);
        outPos->z = *(f32 *)(mp + 0x64);
        return 0;
    }

    {
        s32 res = (s32)func_80134c64(outPos, outDist, outAngle, f2);
        if (res != 0) {
            return res;
        }
    }

    downLen = __fabsf(f1) + 0.01f;
    upOff = 5.0f + __fabsf(f2);
    if (savedAngle > 50.0f && func_8016c694()) {
        if (*(f32 *)(mp + 0x148) > func_80119000()) {
            upOff += 5.0f;
        }
    }

    radius = func_801341cc(mp, &flag);
    count = func_80134404(mp, checks, flag, (Vec3 *)&extraIdx, radius, upOff, downLen);
    *(s32 *)(mp + 0x44c) = count;
    if (count >= 24) {
        __assert2(lbl_80334174, 0x98d, lbl_80334174 + 0x7a, lbl_80334174 + 0xaf, count);
    }

    *(s32 *)(mp + 0x570) = *(s32 *)(mp + 0x44c);
    {
        u8 * pDst = mp;
        for (i = 0; i < *(s32 *)(mp + 0x44c); i++, pDst += 0xc) {
            *(Vec3 *)(pDst + 0x574) = checks[i].start;
        }
    }

    PSVECAdd(mp + 0x5c, mp + 0x68, &sumPos);
    marioGravityDotProduct(&sumPos, &gCurPos);

    if (func_80176a10()) {
        func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132eb4, radius);
    } else if ((!(*(u32 *)(mp + 0x4) & 0x00000100U) && (*(u32 *)(mp + 0x4) & 0x00800000U)) || func_8016a794()) {
        func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132f04, radius);
    } else {
        func_800710b4(checks, *(s32 *)(mp + 0x44c), (s32 (*)(u8 *, u8 *))func_80132d7c, radius);
    }

    outPos->x = *(f32 *)(mp + 0x5c);
    outPos->y = *(f32 *)(mp + 0x60);
    outPos->z = *(f32 *)(mp + 0x64);
    *outDist = -1.0f;

    bestHit = 0;
    slopeSet = 0;
    bestY = 10000.0f;
    {
        u8 * pHit = mp;
        u8 * pPos = mp;
        for (i = 0; i < *(s32 *)(mp + 0x44c); i++, pHit += 4, pPos += 0xc) {
            angles[i] = 0.0f;
            if ((*(u32 *)(mp + 0x4) & 0x00004000U) && checks[i].unk_0x44 != 0) {
                if (hitGetAttr((void *)checks[i].unk_0x44) & 0x00000010U) {
                    checks[i].unk_0x44 = 0;
                }
            }

            *(u32 *)(pHit + 0x3ec) = checks[i].unk_0x44;
            *(Vec3 *)(pPos + 0x450) = checks[i].start;

            if (checks[i].unk_0x44 != 0) {
                if (flag != 0 && i > 0 && i < extraIdx) {
                    Vec3 gNorm;
                    marioGravityDotProduct(&checks[i].unk_0x30, &gNorm);
                    if (angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y) > 5.0f) {
                        checks[i].unk_0x44 = 0;
                        *(u32 *)(pHit + 0x3ec) = 0;
                        continue;
                    }
                }

                if (i == 0) {
                    u8 * mp2 = (u8 *)marioGetPtr();
                    Vec3 gNorm;
                    marioGravityDotProduct(&checks[i].unk_0x30, &gNorm);
                    *(f32 *)(mp2 + 0x23c) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.z, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                    *(f32 *)(mp2 + 0x240) = 0.0f;
                    *(f32 *)(mp2 + 0x244) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.x, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                    *(f32 *)(mp + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y);
                    slopeSet = 1;
                }

                {
                    Vec3 gNorm;
                    f32 len;
                    marioGravityDotProduct(&checks[i].unk_0x30, &gNorm);
                    f32 dot = 0.70710677f * gNorm.x + 0.70710677f * gNorm.z;
                    len = (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z);
                    if (dot < 0.0f) {
                        len = -len;
                    }
                    angles[i] = angleABf(0.0f, 0.0f, len, -gNorm.y);
                    if (angles[i] > 180.0f) {
                        angles[i] -= 360.0f;
                    }
                }

                {
                    Vec3 gHitPos;
                    marioGravityDotProduct(&checks[i].unk_0x24, &gHitPos);
                    if (gHitPos.y < gCurPos.y && __fabsf(gHitPos.y - gCurPos.y) <= 2.0f) {
                        f32 diff = __fabsf(gHitPos.y - gCurPos.y);
                        if (diff > __fabsf(f2)) {
                            *outDist = diff;
                            *outAngle = angleABf(gCurPos.x, gCurPos.z, gHitPos.x, gHitPos.z);
                            if (hitGetAttr((void *)checks[i].unk_0x44) & 0x04000000U) {
                                *(u32 *)(pHit + 0x3ec) = 0;
                            }
                        } else if (bestY > checks[i].unk_0x30.y) {
                            Vec3 newGPos;
                            newGPos.x = gCurPos.x;
                            newGPos.y = gHitPos.y;
                            newGPos.z = gCurPos.z;
                            marioApplyGravity(&newGPos, outPos);
                            PSVECSubtract(outPos, mp + 0x68, outPos);
                            *outDist = 0.0f;
                            *outAngle = angleABf(gCurPos.x, gCurPos.z, gHitPos.x, gHitPos.z);
                            bestHit = (s32)checks[i].unk_0x44;
                            bestY = checks[i].unk_0x30.y;
                            if (!slopeSet) {
                                u8 * mp2 = (u8 *)marioGetPtr();
                                Vec3 gNorm;
                                marioGravityDotProduct(&checks[i].unk_0x30, &gNorm);
                                *(f32 *)(mp2 + 0x23c) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.z, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                                *(f32 *)(mp2 + 0x240) = 0.0f;
                                *(f32 *)(mp2 + 0x244) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.x, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                                *(f32 *)(mp + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y);
                            }
                        }
                    } else if (__fabsf(gHitPos.y - gCurPos.y) <= 11.0f) {
                        if (bestY > checks[i].unk_0x30.y) {
                            Vec3 newGPos;
                            newGPos.x = gCurPos.x;
                            newGPos.y = gHitPos.y;
                            newGPos.z = gCurPos.z;
                            marioApplyGravity(&newGPos, outPos);
                            PSVECSubtract(outPos, mp + 0x68, outPos);
                            *outDist = 0.0f;
                            *outAngle = angleABf(gCurPos.x, gCurPos.z, gHitPos.x, gHitPos.z);
                            bestHit = (s32)checks[i].unk_0x44;
                            bestY = checks[i].unk_0x30.y;
                            if (!slopeSet) {
                                u8 * mp2 = (u8 *)marioGetPtr();
                                Vec3 gNorm;
                                marioGravityDotProduct(&checks[i].unk_0x30, &gNorm);
                                *(f32 *)(mp2 + 0x23c) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.z, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                                *(f32 *)(mp2 + 0x240) = 0.0f;
                                *(f32 *)(mp2 + 0x244) = (f32)((s32)((angleABf(0.0f, 0.0f, 100.0f * gNorm.x, 100.0f * gNorm.y) - 180.0f) * 100.0f + 0.5f)) / 100.0f;
                                *(f32 *)(mp + 0x238) = angleABf(0.0f, 0.0f, (f32)sqrt(gNorm.x * gNorm.x + gNorm.z * gNorm.z), -gNorm.y);
                            }
                        }
                    }
                }
            }
        }
    }

    {
        s32 posCount = 0;
        s32 negCount = 0;
        for (i = 0; i < *(s32 *)(mp + 0x44c); i++) {
            if (angles[i] > 0.0f) {
                posCount++;
            } else if (angles[i] < 0.0f) {
                negCount++;
            }
        }
        if (posCount > 0 && negCount > 0) {
            *(f32 *)(mp + 0x238) = 0.0f;
            *(f32 *)(mp + 0x244) = 0.0f;
            *(f32 *)(mp + 0x240) = 0.0f;
            *(f32 *)(mp + 0x23c) = 0.0f;
        }
    }

    return bestHit;
}
