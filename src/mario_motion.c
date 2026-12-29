#include <common.h>
#define PSVECDotProduct _orig_PSVECDotProduct
#define PSVECScale _orig_PSVECScale
#define PSVECAdd _orig_PSVECAdd
#define PSVECSubtract _orig_PSVECSubtract
#define PSVecMag _orig_PSVecMag
#define PSVECNormalize _orig_PSVECNormalize
#include <wii/mtx.h>
#undef PSVECDotProduct
#undef PSVECScale
#undef PSVECAdd
#undef PSVECSubtract
#undef PSVecMag
#undef PSVECNormalize

#ifdef __cplusplus
extern "C" {
#endif
extern f32 PSVecMag(const void *);
extern void PSVECNormalize(const void *, void *);

extern void * marioGetPtr(void);
extern s32 func_801513a4(void);
extern void func_80148c28(void *mp, s32 a, s32 b);
extern void func_80131488(void);
extern s32 func_8015157c(void);
extern void *func_801361ac(void *outPos, f32 y);
extern void marioLandon(void);

extern void func_800c7610(void *eff, void *out);
extern void func_80149f90(void *out);
extern void func_800c7744(void *eff, void *mtx);
extern f32 func_800c7848(void *eff, s32 idx, void *mtxIn, void *mtxOut);
extern void *func_80141e30(void *pos, s32 a, s32 b, f32 x, f32 y, f32 z, f32 r);
extern void func_800c75c8(void *eff, s32 idx);
extern void func_80250e78(s32 a, f32 x, f32 y, f32 z, f32 scale);
extern s32 func_801641e4(void *pos, void *out, f32 r);
extern void func_801644d8(void);
extern void PSVECSubtract(const void *a, const void *b, void *out);
extern f32 func_80150378(void);
extern void func_80173c98(void);
extern void marioGravityDotProduct(void *in, void *out);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

extern s32 camUnusedCheck(void);
extern s32 evtGetValue(void *evt, s32 var);
extern s32 func_800583b4(void);

extern void marioChgMotSub(s32 mot, s32 flag);
extern void * memset(void * dst, s32 val, u32 size);
extern void func_80126688(void);
extern void func_8012662c(void);
extern s32 func_80151c00(void);
extern s32 func_801484fc(void);
extern s32 func_801470d8(void);
extern void acDelete(void * ac);
extern void * acEntry(s32 type);
extern s32 func_8003f5d8(void * ac);
extern f32 func_80112af8(void);
extern f32 func_8014465c(f32 a, f32 b, f32 c, f32 d);
extern f32 func_80144908(f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_801522f4(void);
extern void func_80131690(void);
extern void func_80176918(void);
extern void marioReset(void);
extern void * effNameToPtr(const char * name);
extern void effSoftDelete(void * eff);
extern void spsndSFXOff(s32 sfx);
extern const char lbl_803345e0[];
extern void __assert(const char * file, s32 line, const char * cond);
extern void __assert2(const char * file, s32 line, const char * cond, const char * fmt, ...);
extern void _marioChangeCharacter(s32 charMode);
extern s32 func_80176c64(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 fairyGetNum(void);
extern void * fairyIdToPtr(s32 id);
extern void marioGetScreenPos(Vec3 * pos, f32 * sx, f32 * sy, f32 * sz);
extern s32 marioChkInScreen(s32 x, s32 y);

typedef struct MotFuncEntry {
    void (*main)(void *);
    void (*post)(void *);
} MotFuncEntry;

extern MotFuncEntry lbl_80426bb8[];
extern f32 lbl_80426e28[4][15];
extern f32 lbl_80426f18[15];

// Forward prototypes
void mot_dummy(void);
void marioChgMot(s32 mot);
void marioClearJumpPara(void * p);
f32 func_801450f8(void);
void mot_31_post(u8 * mp);
void mot_28_post(u8 * mp);
s32 func_80146e00(void);
s32 func_801487b0(void);
s32 func_801472b4(void);
void func_801435a0(f32 * a, f32 * b, f32 * c, f32 * d);
void mot_32_post(u8 * mp);
s32 func_80149680(void);
f32 func_8014acbc(void);
f32 func_801440a0(void);
s32 func_8014651c(void);
void func_80144de4(u8 * jp, f32 a, f32 b, f32 c, f32 d);
void mot_75_post(u8 * mp);
void marioMotion(void);
void func_80145108(u8 * mp);
void marioChgMot2(u16 mot);
void func_80144e44(u8 * jp, f32 a, f32 b, f32 c, f32 d, f32 e);
void mot_23(u8 * mp);
void mot_34_post(u8 * mp);
f32 marioGetJumpParaDef(s32 paramType);
void func_8014be7c(u8 * mp);
void func_80144ebc(u8 * jp);
void marioChgMotCharAbility(void);
void * func_8014ab68(s32 idx);
void marioChangeCharacter(s32 charMode);
s32 func_80148928(void);
s32 func_80148870(void);
void func_8014503c(u8 * mp);
s32 func_8014680c(void);
s32 func_8014701c(void);
s32 func_8014abf8(void);
s32 func_801471e8(void);
s32 func_80146448(void);
void mot_31(u8 * mp);

void mot_dummy(void) {
}

void marioChgMot(s32 mot) {
    marioChgMotSub(mot, 1);
}

void marioClearJumpPara(void * p) {
    memset(p, 0, 0x34);
}

f32 func_801450f8(void) {
    return lbl_80426e28[0][13];
}

void mot_31_post(u8 * mp) {
    *(u32 *)(mp + 0) &= ~0x00000180U;
    *(u32 *)(mp + 4) &= ~0x30000000U;
    func_80126688();
}

void mot_28_post(u8 * mp) {
    *(u32 *)(mp + 8) &= ~2U;
    *(u32 *)(mp + 4) &= ~0x30000000U;
    *(u32 *)(mp + 4) &= ~0x00040000U;
}

s32 func_80146e00(void) {
    marioGetPtr();
    return 0;
}

s32 func_801487b0(void) {
    if (func_80151c00()) {
        return func_801484fc();
    }
    return 0;
}

s32 func_801472b4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 4U) {
        return 0;
    }
    return func_801470d8();
}

void func_801435a0(f32 * a, f32 * b, f32 * c, f32 * d) {
    f32 s = 0.48f;
    *a *= s;
    *b *= 0.75f;
    *c *= 0.75f;
    *d *= 0.75f;
}

void mot_32_post(u8 * mp) {
    u8 * ac;
    if (*(u32 *)(mp + 0xc) & 1U) {
        return;
    }
    *(u32 *)(mp + 0) &= ~0x80U;
    *(u32 *)(mp + 4) &= ~0x30000000U;
    ac = *(u8 **)(mp + 0x368);
    if (ac != NULL && (*(u16 *)(ac + 0) & 1U)) {
        acDelete(ac);
    }
}

s32 func_80149680(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x4b) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) < 0x1e;
}

f32 func_8014acbc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x4c) {
        return 0.0f;
    }
    if (*(u32 *)(mp + 0xc) & 1U) {
        return 0.0f;
    }
    return *(f32 *)(mp + 0x378);
}

f32 func_801440a0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    switch ((s32)*(u16 *)(mp + 0x2c)) {
        case 0x45:
            return func_80112af8();
    }
    return lbl_80426e28[*(s8 *)(mp + 0x38)][12];
}

s32 func_8014651c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x45) {
        return 1;
    }
    if ((*(u32 *)(mp + 4) & 0x00000100U) && (*(u32 *)(mp + 4) & 0x00000020U)) {
        return 1;
    }
    return 0;
}

void func_80144de4(u8 * jp, f32 a, f32 b, f32 c, f32 d) {
    *(f32 *)(jp + 0x1c) = a;
    *(f32 *)(jp + 0x0c) = a;
    *(f32 *)(jp + 0x20) = b;
    *(f32 *)(jp + 0x10) = b;
    *(f32 *)(jp + 0x24) = c;
    *(f32 *)(jp + 0x14) = c;
    *(f32 *)(jp + 0x28) = d;
    *(f32 *)(jp + 0x18) = d;
    *(f32 *)(jp + 0x00) = 0.0f;
    *(f32 *)(jp + 0x08) = 0.0f;
    *(f32 *)(jp + 0x30) = 0.0f;
    *(f32 *)(jp + 0x04) = func_8014465c(a, b, c, d);
}

void mot_75_post(u8 * mp) {
    *(u32 *)(mp + 0) &= ~0x80U;
    *(u32 *)(mp + 4) &= ~0x20000000U;
    *(u32 *)(mp + 4) &= ~0x00000020U;
    *(u32 *)(mp + 4) &= ~0x00100000U;
    *(u32 *)(mp + 4) &= ~0x10000000U;
    *(f32 *)(mp + 0x1490) = 0.0f;
    if (*(u16 *)(mp + 0x2c) != 0x45 && *(u16 *)(mp + 0x2c) != 3 && *(u16 *)(mp + 0x2c) != 0xa) {
        *(u32 *)(mp + 0) &= ~0x00030000U;
    }
    if (*(s32 *)(mp + 0x3c) < 0x1e) {
        func_801522f4();
    }
}

void marioMotion(void) {
    u8 * mp = (u8 *)marioGetPtr();
    func_80131690();
    *(u32 *)(mp + 0x1fc) = 0;
    do {
        lbl_80426bb8[*(u16 *)(mp + 0x2c)].main(mp);
    } while (*(u32 *)(mp + 0xc) & 1U);
}

void func_80145108(u8 * mp) {
    func_80144de4(mp + 0x70, 7.5f, -0.2f, -0.003f, 0.0f);
}

void marioChgMot2(u16 mot) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 prev;
    if (*(u32 *)(mp + 0) & 0x10000000U) {
        return;
    }
    prev = *(u16 *)(mp + 0x2c);
    *(u16 *)(mp + 0x2e) = prev;
    *(u16 *)(mp + 0x2c) = mot;
    *(u32 *)(mp + 0xc) &= ~1U;
    if (lbl_80426bb8[prev].post != NULL) {
        lbl_80426bb8[prev].post(mp);
    }
}

void func_80144e44(u8 * jp, f32 a, f32 b, f32 c, f32 d, f32 e) {
    *(f32 *)(jp + 0x1c) = a;
    *(f32 *)(jp + 0x0c) = a;
    *(f32 *)(jp + 0x20) = b;
    *(f32 *)(jp + 0x10) = b;
    *(f32 *)(jp + 0x24) = c;
    *(f32 *)(jp + 0x14) = c;
    *(f32 *)(jp + 0x28) = d;
    *(f32 *)(jp + 0x18) = d;
    *(f32 *)(jp + 0x00) = 0.0f;
    *(f32 *)(jp + 0x08) = 0.0f;
    *(f32 *)(jp + 0x30) = 0.0f;
    *(f32 *)(jp + 0x04) = func_80144908(a, b, c, d, e);
    *(f32 *)(jp + 0x2c) = e;
}

void mot_23(u8 * mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(s32 *)(mp + 0x3c) = 0;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            func_80176918();
            marioChgMotSub(0, 1);
            *(s32 *)(mp + 0x3c) = 1;
            break;
        case 1:
            marioReset();
            break;
    }
}

void mot_34_post(u8 * mp) {
    void * eff;
    *(u32 *)(mp + 0) &= ~0x80U;
    *(u32 *)(mp + 4) &= ~0x30000000U;
    eff = effNameToPtr(lbl_803345e0 + 0x301);
    if (eff != NULL) {
        effSoftDelete(eff);
    }
    if (!(*(u32 *)(mp + 0xc) & 1U)) {
        s32 sfx = *(s32 *)(mp + 0x368);
        if ((u32)sfx != 0xffffffffU) {
            spsndSFXOff(sfx);
        }
    }
    func_80126688();
}

f32 marioGetJumpParaDef(s32 paramType) {
    u8 * mp;
    if (!((paramType >= 0 && paramType < 15) ? 1 : 0)) {
        __assert(lbl_803345e0 + 0x12, 0x58e, lbl_803345e0 + 0x21);
    }
    mp = (u8 *)marioGetPtr();
    return lbl_80426e28[*(s8 *)(mp + 0x38)][paramType];
}

void func_8014be7c(u8 * mp) {
    u8 * ac;
    void * eff;
    if (*(u32 *)(mp + 0xc) & 1U) {
        return;
    }
    func_80126688();
    *(u32 *)(mp + 0) &= ~0x80U;
    *(u32 *)(mp + 4) &= ~0x30000000U;
    ac = *(u8 **)(mp + 0x368);
    if (ac != NULL && (*(u16 *)(ac + 0) & 1U)) {
        acDelete(ac);
    }
    eff = *(void **)(mp + 0x36c);
    if (eff != NULL) {
        effSoftDelete(eff);
        *(void **)(mp + 0x36c) = NULL;
    }
}

void func_80144ebc(u8 * jp) {
    f32 t = *(f32 *)(jp + 0x00);
    f32 a = *(f32 *)(jp + 0x0c);
    f32 b = *(f32 *)(jp + 0x10);
    f32 c = *(f32 *)(jp + 0x14);
    f32 d = *(f32 *)(jp + 0x18);
    f32 dt = d * t;
    *(f32 *)(jp + 0x24) = dt + c;
    *(f32 *)(jp + 0x28) = d;
    *(f32 *)(jp + 0x20) = b + t * c + 0.5f * ((1.0f + t) * (d * t));
    *(f32 *)(jp + 0x1c) = a + 0.1666667f * (t * (6.0f * b + 3.0f * c + 2.0f * d))
                        + 0.5f * (t * (t * (c + d)))
                        + 0.1666667f * (t * (t * (d * t)));
}

void marioChgMotCharAbility(void) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            marioChgMotSub(0x49, 1);
            break;
        case 3:
            marioChgMotSub(0x11, 1);
            break;
        case 1:
            marioChgMotSub(0x4b, 1);
            break;
        case 2:
            marioChgMotSub(0x4c, 1);
            break;
    }
}

void * func_8014ab68(s32 idx) {
    u8 * mp = (u8 *)marioGetPtr();
    const char * name;
    if (!((idx >= 0 && idx < 2) ? 1 : 0)) {
        __assert(lbl_803345e0 + 0x12, 0x166c, lbl_803345e0 + 0x2a3);
    }
    name = (const char *)(mp + 0x1509 + idx * 0x20);
    if (*name == '\0') {
        return NULL;
    }
    return effNameToPtr(name);
}

void marioChangeCharacter(s32 charMode) {
    u8 * mp = (u8 *)marioGetPtr();
    if (!((charMode >= 0 && charMode < 4) ? 1 : 0)) {
        __assert2(lbl_803345e0 + 0x12, 0xd3f, lbl_803345e0 + 0xa7, lbl_803345e0 + 0xdb, charMode);
    }
    if (*(s8 *)(mp + 0x38) != charMode) {
        _marioChangeCharacter(charMode);
    }
}

s32 func_80148928(void) {
    if (!func_801484fc()) {
        return 0;
    }
    marioChgMotCharAbility();
    return 1;
}

s32 func_80148870(void) {
    if (!func_801487b0()) {
        return 0;
    }
    marioChgMotCharAbility();
    return 1;
}

void func_8014503c(u8 * mp) {
    u8 * m = (u8 *)marioGetPtr();
    const f32 * tbl = (*(f32 *)(m + 0x248) == 1.0f) ? lbl_80426e28[0] : lbl_80426f18;
    {
        f32 a = tbl[4];
        f32 b = tbl[5];
        f32 c = tbl[6];
        f32 d = tbl[7];
        func_80144e44(mp + 0x70, a, b, c, d, lbl_80426e28[0][13]);
    }
}

s32 func_8014680c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    s32 ret = 0;
    switch (mot) {
        case 0:
        case 1:
        case 2:
        case 0x12:
        case 0x46:
            if (!(*(u32 *)(mp + 0xc) & 1U)
                && !(*(u32 *)(mp + 0) & 0x02000000U)
                && *(s32 *)(mp + 0x3a4) == 0) {
                if (mot == 0x12 && !func_80176c64()) {
                    return 0;
                }
                if (!(*(u32 *)(mp + 4) & 0x00004000U)) {
                    ret = 1;
                }
            }
            break;
    }
    return ret;
}

s32 func_8014701c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot;
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    mot = *(u16 *)(mp + 0x2c);
    if (mot == 0x23) {
        return 0;
    }
    if (mot == 0x26) {
        return 0;
    }
    if (mot == 0x47 || mot == 0x48 || mot == 0x49) {
        return 0;
    }
    if (mot == 0x19 || mot == 0x18 || mot == 0x1e) {
        return 0;
    }
    if (mot == 0x1f || mot == 0x20 || mot == 0x21 || mot == 0x22) {
        return 0;
    }
    return 1;
}

s32 func_8014abf8(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (func_8014ab68(i) != NULL) {
            return 1;
        }
    }
    return 0;
}

s32 func_801471e8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x00010002U) {
        return 0;
    }
    if (!func_801470d8()) {
        return 0;
    }
    if (fairyGetNum() > 0) {
        u8 * fairy = (u8 *)fairyIdToPtr(0);
        if (fairy != NULL) {
            Vec3 pos = *(Vec3 *)(fairy + 0x48);
            f32 sx, sy, sz;
            marioGetScreenPos(&pos, &sx, &sy, &sz);
            if (!marioChkInScreen((s32)sx, (s32)sy)) {
                return 0;
            }
        }
    }
    return 1;
}

s32 func_80146448(void) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (*(u16 *)(mp + 0x2c)) {
        case 4:
        case 0x1b:
        case 0x1c:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x24:
        case 0x2a:
        case 0x2b:
        case 0x30:
        case 0x40:
        case 0x41:
        case 0x4a:
        case 0x4b:
        case 0x4c:
            return 1;
        case 5:
            if (*(u32 *)(mp + 0) & 0x01000000U) {
                return 1;
            }
            break;
    }
    return 0;
}

void mot_31(u8 * mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(u32 *)(mp + 0) |= 0x100U;
        *(u32 *)(mp + 4) &= ~1U;
        *(u32 *)(mp + 0) &= ~0x000f0000U;
        *(u32 *)(mp + 0) |= 0x80U;
        *(u32 *)(mp + 4) |= 0x30000000U;
        func_8012662c();
        *(s32 *)(mp + 0x3c) = 0;
        *(void **)(mp + 0x368) = NULL;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(void **)(mp + 0x368) = acEntry(10);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 1:
            if (func_8003f5d8(*(void **)(mp + 0x368)) >= 3) {
                acDelete(*(void **)(mp + 0x368));
                marioChgMotSub(0, 1);
            }
            break;
    }
}


/* === Added clean functions batch === */

extern f32 func_801440f4(void);
extern s32 func_801522c8(void* mp);
extern u8* func_801c3bc4(void* mp, s32 a, s32 b);
extern void func_8012b370(void);
extern s32 func_80152000(void);
extern void func_80153978(s32 id, s32 a, s32* x, s32* y, s32* w, s32* h, s32 b);
extern void func_801669ac(void);
extern void func_8016e478(void);
extern f32 func_80131c24(void);
extern void* effNameToPtr(const char* name);
extern void effSoftDelete(void* eff);
extern void func_8023b38c(s32 id, s32 fade);

extern void func_8017684c(void);
extern void func_8016ccc0(void);
void func_80144cf4(f32 a, f32 b, f32 c, f32 d);
void func_80144f44(u8* p);
s32 func_80146cf0(void);
s32 func_80146e24(void);
void func_80147748(s32* outX, s32* outY, s32* outW, s32* outH);
void marioChangePixl(s32 a, s32 b);
void mot_fire_post(u8* mp);

void func_80144cf4(f32 a, f32 b, f32 c, f32 d) {
    u8* mp = (u8*)marioGetPtr();
    if (a > 0.0f) {
        *(f32*)(mp + 0xcf4) = a;
        *(f32*)(mp + 0xce4) = a;
        *(f32*)(mp + 0xcf8) = b;
        *(f32*)(mp + 0xce8) = b;
        *(f32*)(mp + 0xcfc) = c;
        *(f32*)(mp + 0xcec) = c;
        *(f32*)(mp + 0xd00) = d;
        *(f32*)(mp + 0xcf0) = d;
        *(f32*)(mp + 0xcd8) = 0.0f;
        *(f32*)(mp + 0xce0) = 0.0f;
        *(f32*)(mp + 0xd08) = 0.0f;
    } else {
        f32 v = func_801440f4();
        *(f32*)(mp + 0xcf4) = a;
        *(f32*)(mp + 0xce4) = a;
        *(f32*)(mp + 0xcf8) = b;
        *(f32*)(mp + 0xce8) = b;
        *(f32*)(mp + 0xcfc) = c;
        *(f32*)(mp + 0xcec) = c;
        *(f32*)(mp + 0xd00) = d;
        *(f32*)(mp + 0xcf0) = d;
        *(f32*)(mp + 0xcd8) = 0.0f;
        *(f32*)(mp + 0xce0) = 0.0f;
        *(f32*)(mp + 0xd08) = 0.0f;
        *(f32*)(mp + 0xd04) = v;
    }
}

void func_80144f44(u8* p) {
    u8* mp = (u8*)marioGetPtr();
    f32* tbl = (*(f32*)(mp + 0x248) == 1.0f) ? lbl_80426e28[0] : lbl_80426f18;
    f32 a, b, c, d;
    if (*(f32*)(mp + 0x3d0) > 480.0f) {
        f32 v0 = tbl[0], v1 = tbl[1], v2 = tbl[2], v3 = tbl[3];
        f32 t = (*(f32*)(mp + 0x3d0) - 480.0f) / 960.0f;
        a = v0 + t * (tbl[8] - v0);
        b = v1 + t * (tbl[9] - v1);
        c = v2 + t * (tbl[10] - v2);
        d = v3 + t * (tbl[11] - v3);
    } else {
        a = tbl[0];
        b = tbl[1];
        c = tbl[2];
        d = tbl[3];
    }
    *(f32*)(p + 0x8c) = a;
    *(f32*)(p + 0x7c) = a;
    *(f32*)(p + 0x90) = b;
    *(f32*)(p + 0x80) = b;
    *(f32*)(p + 0x94) = c;
    *(f32*)(p + 0x84) = c;
    *(f32*)(p + 0x98) = d;
    *(f32*)(p + 0x88) = d;
    *(f32*)(p + 0x70) = 0.0f;
    *(f32*)(p + 0x78) = 0.0f;
    *(f32*)(p + 0xa0) = 0.0f;
    *(f32*)(p + 0x74) = func_8014465c(a, b, c, d);
}

s32 func_80146cf0(void) {
    u8* mp = (u8*)marioGetPtr();
    if ((s32)*(u8*)(mp + 0x38) != 1) {
        return 0;
    }
    if (func_80152000() == 0) {
        return 0;
    }
    if (*(f32*)(mp + 0x148c) > 0.0f) {
        return 0;
    }
    if (*(s32*)(mp + 0x3a4) != 0) {
        return 0;
    }
    if (*(u32*)(mp + 4) & 0x800U) {
        return 0;
    }
    if (*(u32*)(mp + 4) & 0x00800000U) {
        return 0;
    }
    if (*(u32*)(mp + 0) & 0x40000000U) {
        return 0;
    }
    if (*(u32*)(mp + 0x10) & 4U) {
        return 0;
    }
    if (*(f32*)(mp + 0x50) - *(f32*)(mp + 0x54) < 5.0f) {
        return 0;
    }
    if (*(u32*)(mp + 8) & 0x01000000U) {
        return 0;
    }
    marioChgMotSub(0x4a, 1);
    return 1;
}

s32 func_80146e24(void) {
    u8* mp = (u8*)marioGetPtr();
    u8* npc;
    if (!(*(u32*)(mp + 0) & 0x00020000U)) {
        return 0;
    }
    npc = func_801c3bc4(mp, 0, func_801522c8(marioGetPtr()));
    if (npc != 0) {
        *(f32*)(mp + 0x3b4) = *(f32*)(npc + 8);
        *(f32*)(mp + 0x3b8) = *(f32*)(npc + 0xc);
        *(f32*)(mp + 0x3bc) = *(f32*)(npc + 0x10);
        *(u8**)(mp + 0x3b0) = npc;
        *(u32*)(mp + 0) &= ~0x000f0000U;
        *(u32*)(mp + 4) &= ~1U;
        if (*(u16*)(mp + 0x2c) != 4) {
            f32 v0 = *(f32*)(mp + 0x168);
            if (!v0 && !*(f32*)(mp + 0x148)) {
                marioChgMotSub(0, 1);
            } else {
                marioChgMotSub(1, 1);
            }
        }
        return 1;
    }
    func_8012b370();
    return 0;
}

void func_80147748(s32* outX, s32* outY, s32* outW, s32* outH) {
    u8* mp = (u8*)marioGetPtr();
    s32 x1, x2, y1, y2, w1, w2, h1, h2;
    s32 minX, maxX, minY, maxY, r2, b2;
    func_80153978(*(s8*)(mp + 0x38), 1, &x1, &y1, &w1, &h1, 1);
    func_80153978(*(s32*)(mp + 0x1480), 1, &x2, &y2, &w2, &h2, 1);
    minX = x1;
    maxX = x1 + w1;
    minY = y1;
    maxY = y1 + h1;
    r2 = x2 + w2;
    b2 = y2 + h2;
    if (x2 < minX) {
        minX = x2;
    }
    if (r2 > maxX) {
        maxX = r2;
    }
    if (y2 < minY) {
        minY = y2;
    }
    if (b2 > maxY) {
        maxY = b2;
    }
    *outX = minX;
    *outY = minY;
    *outW = maxX - minX;
    *outH = maxY - minY;
}

void marioChangePixl(s32 a, s32 b) {
    u8* mp = (u8*)marioGetPtr();
    *(s32*)(mp + 0x1484) = a;
    *(s32*)(mp + 0x1488) = b;
    if (*(u32*)(mp + 0) & 0x00100000U) {
        func_8017684c();
        *(u32*)(mp + 0xc) |= 0x00200000U;
    } else if (*(u32*)(mp + 4) & 0x00800000U) {
        *(u32*)(mp + 0xc) |= 0x00200000U;
        func_8016ccc0();
    } else if (*(u32*)(mp + 4) & 0x4000U) {
        marioChgMotSub(0x28, 1);
        *(u32*)(mp + 0xc) |= 0x00200000U;
    } else if (*(u16*)(mp + 0x2c) == 0x26) {
        func_801669ac();
        *(u32*)(mp + 0xc) |= 0x00200000U;
    } else if (*(u16*)(mp + 0x2c) == 0x29) {
        func_8016e478();
        *(u32*)(mp + 0xc) |= 0x00200000U;
    } else {
        marioChgMotSub(0x48, 1);
        *(u32*)(mp + 0) |= 0x10000000U;
    }
}

void mot_fire_post(u8* mp) {
    if (!(*(u32*)(mp + 0xc) & 1U)) {
        u8* mp2;
        *(f32*)(mp + 0x198) = func_80131c24();
        mp2 = (u8*)marioGetPtr();
        if (*(s32*)(mp2 + 0x154c) >= 0) {
            const char* name = (const char*)(mp2 + (*(s32*)(mp2 + 0x154c) << 5) + 0x1509);
            if (*name != '\0') {
                void* eff = effNameToPtr(name);
                if (eff != 0) {
                    effSoftDelete(eff);
                }
                *(s32*)(mp2 + 0x154c) = -1;
            }
        }
        mp2 = (u8*)marioGetPtr();
        if (*(u32*)(mp2 + 0x36c) != 0xffffffffU) {
            func_8023b38c(*(s32*)(mp2 + 0x36c), 1000);
            *(s32*)(mp2 + 0x36c) = -1;
        }
        *(u32*)(mp + 4) &= ~0x20U;
        *(s32*)(mp + 0x200) = 0;
        *(u32*)(mp + 4) &= ~0x20000000U;
        *(u32*)(mp + 0) &= ~0x80U;
        *(u32*)(mp + 4) &= ~0x00100000U;
        if (*(s32*)(mp + 0x3c) < 0x1e) {
            func_801522f4();
        }
    }
}


extern s32 func_8012dab0(void);
extern s32 func_80158958(void);
extern s32 func_801767f8(void);
extern s32 func_8016e434(void);
extern s32 func_8017670c(void);
extern s32 func_8016a76c(void);
extern s32 func_801515a4(void);
extern s32 func_80151524(void);
extern void func_80113da8(void);
extern void func_8015af7c(void);
extern f32 func_80112b08(void);
extern u8 lbl_80426fd8[];
extern f32 PSVECDotProduct(const void * a, const void * b);
extern void PSVECScale(const void * src, void * dst, f32 scale);
extern void PSVECAdd(const void * a, const void * b, void * ab);
extern s32 marioCheck3d(void);
extern void sincosf(f32 angle, f32 * outSin, f32 * outCos);
extern f32 func_801317a0(void);
extern void * func_80133000(const void * pos, const void * dir, void * outPos, void * outNorm, f32 * outDist);
extern f32 reviseAngle(f32 angle);
extern u8 * caseCheckHitObj(void * hitObj);
extern s32 func_80151694(void);

s32 func_80146f0c(void);
s32 func_801470d8(void);
void func_80144bbc(f32 v0, f32 g, f32 a2, f32 a3);
s32 func_80146570(void);
f32 func_801440f4(void);
void marioChgMotSub(s32 mot, s32 flag);
void func_801472ec(s32 arg);
s32 func_801466a8(void);

s32 func_80146f0c(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (func_8012dab0() != 0) {
        return 0;
    }
    if (func_80158958() != 0) {
        return 0;
    }
    if (*(u32 *)mp & 0x40000000U) {
        return 0;
    }
    switch (*(u16 *)(mp + 0x2c)) {
        case 0:
        case 1:
        case 2:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x45:
        case 0x46:
            break;
        case 0x12:
            if ((*(u32 *)(mp + 8) & 0x01000000U) && !(*(u32 *)mp & 0x00100000U)) {
                return 0;
            }
            if (func_801767f8() != 0) {
                return 0;
            }
            break;
        case 0x29:
            return func_8016e434() != 0;
        default:
            return 0;
    }
    return 1;
}

s32 func_801470d8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46 && mot != 0x12 && mot != 0x29) {
        return 0;
    }
    if (*(u32 *)(mp + 8) & 0x01000000U) {
        if (!(*(u32 *)mp & 0x00100000U)) {
            return 0;
        }
        if (func_8017670c() == 0) {
            return 0;
        }
    }
    if ((*(u32 *)(mp + 4) & 0x4000U) && func_8016a76c() == 0) {
        return 0;
    }
    if (*(u16 *)(mp + 0x2c) == 0x29 && func_8016e434() == 0) {
        return 0;
    }
    if (*(u32 *)mp & 0x40000000U) {
        return 0;
    }
    return marioChkInScreen(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c)) != 0;
}

void func_80144bbc(f32 v0, f32 g, f32 a2, f32 a3) {
    u8 * mp = (u8 *)marioGetPtr();
    if (v0 > 0.0f) {
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = a2;
        *(f32 *)(mp + 0xcec) = a2;
        *(f32 *)(mp + 0xd00) = a3;
        *(f32 *)(mp + 0xcf0) = a3;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_8014465c(v0, g, a2, a3);
    } else {
        f32 term = func_801440f4();
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = a2;
        *(f32 *)(mp + 0xcec) = a2;
        *(f32 *)(mp + 0xd00) = a3;
        *(f32 *)(mp + 0xcf0) = a3;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_80144908(v0, g, a2, a3, term);
        *(f32 *)(mp + 0xd04) = term;
    }
}

s32 func_80146570(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 mode;
    if (func_801515a4() == 0) {
        return 0;
    }
    if (!(*(u32 *)(mp + 4) & 0x100U)) {
        mode = 0;
    } else {
        u8 * mp2 = (u8 *)marioGetPtr();
        s32 ok;
        if (!(*(u32 *)(mp2 + 4) & 0x100U)) {
            ok = 0;
        } else if (*(s32 *)(mp2 + 0x3a4) != 0) {
            ok = 0;
        } else if (*(u32 *)mp2 & 0x00100000U) {
            ok = 0;
        } else if (*(u32 *)(mp2 + 4) & 0x00800000U) {
            ok = 0;
        } else {
            ok = (*(u16 *)(mp2 + 0x2c) != 0x2b);
        }
        if (ok == 0) {
            if ((*(u32 *)(mp + 4) & 0x400U) && func_80151524() != 0) {
                mode = 1;
            } else {
                mode = 0;
            }
        } else {
            mode = 2;
        }
    }
    switch (mode) {
        case 0:
        case 1:
            if (mode == 1) {
                *(u32 *)(mp + 4) |= 0x10U;
                func_80113da8();
            }
            marioChgMotSub(3, 1);
            func_8015af7c();
            break;
        default:
            marioChgMotSub(0x45, 1);
            break;
    }
    return 1;
}

#pragma dont_inline on
f32 func_801440f4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (*(u16 *)(mp + 0x2c)) {
        case 0x45:
            return func_80112b08();
        case 0x4c:
            if (*(u32 *)(mp + 4) & 0x100U) {
                return func_80112b08();
            }
            return *(f32 *)((u8 *)lbl_80426e28 + *(s8 *)(mp + 0x38) * 0x3c + 0x34);
        case 0x14:
        case 0x15:
        case 0x19:
            return -10.0f;
        case 0x11:
            return -6.0f;
        case 0x0e:
            if (*(u32 *)(mp + 4) & 0x100U) {
                return *(f32 *)((u8 *)lbl_80426fd8 + *(s8 *)(mp + 0x38) * 0x3c + 0x38);
            }
            return *(f32 *)((u8 *)lbl_80426e28 + *(s8 *)(mp + 0x38) * 0x3c + 0x38);
        default:
            if (*(u32 *)(mp + 4) & 0x100U) {
                return func_80112b08();
            }
            return *(f32 *)((u8 *)lbl_80426e28 + *(s8 *)(mp + 0x38) * 0x3c + 0x34);
    }
}
#pragma dont_inline off

typedef void (*MotExitFn)(u8 * mp);

void marioChgMotSub(s32 mot, s32 flag) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)mp & 0x10000000U) {
        return;
    }
    {
        u16 prev = *(u16 *)(mp + 0x2e);
        if ((prev == 0x0e || prev == 0x0f) && (*(u32 *)(mp + 8) & 4U)) {
            *(u32 *)(mp + 8) &= ~4U;
        }
    }
    if ((*(u32 *)(mp + 4) & 0x100U) && (u32)mot <= 2U) {
        f32 tmp[3];
        f32 dot = PSVECDotProduct(mp + 0x1370, mp + 0x68);
        PSVECScale(mp + 0x1370, tmp, dot);
        PSVECAdd(mp + 0x5c, tmp, mp + 0x5c);
    }
    *(u16 *)(mp + 0x2e) = *(u16 *)(mp + 0x2c);
    *(u16 *)(mp + 0x2c) = (u16)mot;
    if (flag != 0) {
        struct MotTbl2 { void *f1; MotExitFn f2; };
        MotExitFn fn = ((struct MotTbl2 *)lbl_80426bb8)[*(u16 *)(mp + 0x2e)].f2;
        if (fn != NULL) {
            fn(mp);
        }
    } else if (*(u16 *)(mp + 0x2e) == 0x11) {
        struct MotTbl2 { void *f1; MotExitFn f2; };
        MotExitFn fn = ((struct MotTbl2 *)lbl_80426bb8)[*(u16 *)(mp + 0x2e)].f2;
        if (fn != NULL) {
            fn(mp);
        }
    }
    *(u32 *)(mp + 0xc) |= 1U;
}

void func_801472ec(s32 arg) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 pos[3], dir[3], hitPos[3];
    f32 dist, s, c;
    f32 halfW;
    if (marioCheck3d() == 1) {
        return;
    }
    if (*(u32 *)mp & 0x02000000U) {
        return;
    }
    if (arg != 0) {
        return;
    }
    pos[0] = *(f32 *)(mp + 0x5c);
    pos[1] = 11.0f + *(f32 *)(mp + 0x60);
    pos[2] = *(f32 *)(mp + 0x64);
    sincosf(*(f32 *)(mp + 0x170), &s, &c);
    dir[0] = s;
    dir[1] = 0.0f;
    dir[2] = c;
    halfW = 0.5f * func_801317a0();
    dist = halfW;
    if (func_80133000(pos, dir, hitPos, NULL, &dist) != NULL) {
        f32 s2, c2;
        sincosf(reviseAngle(180.0f + *(f32 *)(mp + 0x170)), &s2, &c2);
        dir[0] = s2;
        dir[1] = 0.0f;
        dir[2] = c2;
        dist = halfW;
        if (func_80133000(pos, dir, NULL, NULL, &dist) == NULL) {
            *(f32 *)(mp + 0x5c) = -s * halfW + hitPos[0];
            *(f32 *)(mp + 0x64) = -c * halfW + hitPos[2];
        }
    }
}

s32 func_801466a8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)mp & 0x40000000U) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3a4) != 0) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x4000U) {
        return 0;
    }
    if (*(void **)(mp + 0x1c4) != NULL) {
        u8 * c = caseCheckHitObj(*(void **)(mp + 0x1c4));
        if (c != NULL && *(s32 *)(c + 4) == 3) {
            if ((*(u32 *)(mp + 4) & 0x4000U) || !(*(u16 *)c & 0x40U)) {
                return 0;
            }
        }
    }
    if ((*(u32 *)mp & 0x01000000U) && *(u16 *)(mp + 0x2c) == 0) {
        marioChgMotSub(5, 1);
        return 1;
    }
    if (func_80151694() == 0) {
        return 0;
    }
    if (*(u32 *)mp & 0x01000000U) {
        if (*(void **)(mp + 0x1c4) != NULL) {
            marioChgMotSub(5, 1);
        }
    } else if (*(f32 *)(mp + 0x238) >= 10.0f && !(*(u32 *)(mp + 4) & 0x100U)) {
        marioChgMotSub(5, 1);
    } else {
        marioChgMotSub(4, 1);
    }
    return 1;
}

extern f32 marioGameGetSpeedScale(void);
extern void marioDropCatch(void);
extern u32 hitGetAttr(void *);
extern const char * mobjGetModelName(void *);
extern s32 strcmp(const char *, const char *);
extern const char * lbl_80427408[];
extern u8 lbl_80427450[];
extern u8 * evtEntryType(void *, s32, s32, s32);
extern s32 func_801513d8(void);
extern f32 func_80131ad4(void);
extern void * func_8013d408(Vec3 *, f32 *, f32 *, s32, s32, f32, f32);
extern void * func_8013dc60(Vec3 *, f32 *, f32 *, s32, s32, f32, f32);
extern u8 lbl_80426ba8[];
extern void * fairyItemIdToPtr(s32);
extern void func_80154694(s32, s32, s32, s32 *, s32 *, s32 *, s32 *);


f32 func_801444d0(f32 * jp);
void func_8014b518(Vec3 * dir, f32 speed);
void marioLandCamShake(u8 * hit);
s32 func_80146ae8(void);
void marioSetFallPara(void);
void func_801442b4(f32 * jp);
void func_80145174(u8 * work);
void func_80147f14(s32 id1, s32 id2, s32 * outX, s32 * outY, s32 * outW, s32 * outH);

f32 func_801444d0(f32 * jp) {
    f32 prev = jp[12];
    f32 t = jp[0] + marioGameGetSpeedScale();
    f32 tmax = jp[1];
    jp[0] = t;
    if (t >= tmax) {
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        f32 x = tmax;
        jp[12] = (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
    } else {
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        f32 x = t;
        jp[12] = (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
    }
    jp[2] = jp[12] - prev;
    return jp[2];
}

void func_8014b518(Vec3 * dir, f32 speed) {
    u8 * mp = (u8 *)marioGetPtr();
    if (!*(f32 *)(mp + 0x14f0) && !speed) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        if (*(u32 *)mp & 0x10000000U) {
            speed = 0.0f;
        } else if (speed && *(u16 *)(mp + 0x2c) != 0x46) {
            marioChgMotSub(0x46, 1);
        }
    }
    if (speed) {
        if (!*(f32 *)(mp + 0x14f0)) {
            if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                marioChgMotSub(0x1d, 1);
                *(u32 *)mp |= 0x10000000U;
            } else {
                marioDropCatch();
            }
        }
        if (PSVecMag(dir)) {
            PSVECNormalize(dir, mp + 0x14e4);
        } else {
            Vec3 z = {0.0f, 0.0f, 0.0f};
            *(Vec3 *)(mp + 0x14e4) = z;
        }
        *(f32 *)(mp + 0x14f0) = speed / 60.0f;
    } else {
        *(f32 *)(mp + 0x14f0) = 0.0f;
        if (!(*(u32 *)(mp + 4) & 0x00400000U) && *(u16 *)(mp + 0x2c) == 0x1d) {
            *(u32 *)mp &= ~0x10000000U;
            if (*(void **)(mp + 0x1c4) != NULL) {
                marioChgMotSub(0, 1);
            } else {
                marioSetFallPara();
                marioChgMotSub(0xa, 1);
            }
        }
    }
}

static inline s32 _checkCamShakeModel(const char * name) {
    u32 i;
    for (i = 0; i < 0x12U; i++) {
        if (strcmp(name, lbl_80427408[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

void marioLandCamShake(u8 * hit) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 attr = hitGetAttr(hit);
    s32 val1, val2;
    u8 * evt;
    if (attr & 0x80000000U) {
        if (!_checkCamShakeModel(mobjGetModelName(*(void **)(hit + 0x100)))) {
            return;
        }
    }
    if (attr & 0x00100000U) {
        return;
    }
    if (attr & 0x00002000U) {
        return;
    }
    if (*(u32 *)mp & 0x40000000U) {
        val1 = -239998772;
        val2 = 100;
    } else {
        f32 d1, d2, diff;
        if (*(s8 *)(mp + 0x38) != 2) {
            return;
        }
        if (*(u32 *)(mp + 8) & 0x01000000U) {
            return;
        }
        if (*(u32 *)(mp + 4) & 0x4000U) {
            return;
        }
        if (*(u32 *)(mp + 4) & 0x00800000U) {
            return;
        }
        d1 = PSVECDotProduct(mp + 0x1370, mp + 0x104);
        d2 = PSVECDotProduct(mp + 0x1370, mp + 0x5c);
        diff = __fabsf(d1 - d2);
        if (diff <= 25.0f) {
            return;
        }
        if (diff <= 50.0f) {
            if (*(u32 *)mp & 0x02000000U) {
                val1 = -239999898;
            } else {
                val1 = -239999847;
            }
            val2 = 200;
        } else {
            if (*(u32 *)mp & 0x02000000U) {
                val1 = -239999796;
            } else {
                val1 = -239999693;
            }
            val2 = 200;
        }
    }
    evt = evtEntryType(lbl_80427450, 0, 0, 0);
    *(s32 *)(evt + 0x98) = 5;
    *(s32 *)(evt + 0x9c) = val1;
    *(s32 *)(evt + 0xa0) = val2;
}

s32 func_80146ae8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * m;
    s32 ok;
    Vec3 pos;
    f32 out1, out2, ang;
    void * hit;
    if (func_801513d8() == 0) {
        return 0;
    }
    m = (u8 *)marioGetPtr();
    if (*(void **)(m + 0x3a4) != NULL) {
        ok = 0;
    } else if (*(u32 *)(m + 8) & 0x01000000U) {
        ok = 0;
    } else if (*(u32 *)(m + 4) & 0x00800000U) {
        ok = 0;
    } else if (*(u32 *)(m + 4) & 0x4000U) {
        ok = 0;
    } else {
        ok = (*(u32 *)(m + 4) & 0x40000000U) == 0;
    }
    if (!ok) {
        return 0;
    }
    if (*(s8 *)(mp + 0x38) == 2) {
        return 0;
    }
    if (marioCheck3d() == 1) {
        return 0;
    }
    if (*(void **)(mp + 0x1c4) == NULL) {
        return 0;
    }
    if (!(hitGetAttr(*(void **)(mp + 0x1c4)) & 0x400U)) {
        return 0;
    }
    pos.x = *(f32 *)(mp + 0x5c);
    pos.y = *(f32 *)(mp + 0x60) - 5.0f;
    pos.z = *(f32 *)(mp + 0x64);
    {
        f32 h = func_80131ad4();
        f32 w = func_80131c24();
        hit = func_8013d408(&pos, &out1, &out2, 1, 1, w, h);
    }
    if (hit != NULL) {
        *(void **)(mp + 0x1f8) = hit;
        ang = 180.0f;
        *(f32 *)(mp + 0x230) = out1;
    } else {
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60) - 5.0f;
        pos.z = *(f32 *)(mp + 0x64);
        {
            f32 h = func_80131ad4();
            f32 w = func_80131c24();
            hit = func_8013dc60(&pos, &out1, &out2, 1, 1, w, h);
        }
        if (hit == NULL) {
            return 0;
        }
        *(void **)(mp + 0x1f4) = hit;
        ang = 0.0f;
        *(f32 *)(mp + 0x230) = out1;
    }
    *(f32 *)(mp + 0x60) -= 5.0f;
    *(f32 *)(mp + 0x21c) = ang;
    marioChgMotSub(0xd, 1);
    return 1;
}

typedef struct FallTblA { f32 a[4]; f32 fall[4]; f32 rest[7]; } FallTblA;
typedef struct FallTblB { f32 a[4]; f32 fall[4]; f32 rest[4]; } FallTblB;
typedef struct FallTblC { f32 a[4]; f32 fall[4]; } FallTblC;
typedef struct FallParaTables {
    u8 pad_000[0x280];
    FallTblA tbl_280[4];
    FallTblB tbl_370[4];
    FallTblA tbl_430[4];
    u8 pad_520[0x110];
    FallTblC tbl_630[4];
} FallParaTables;

void marioSetFallPara(void) {
    FallParaTables * tbl = (FallParaTables *)lbl_80426ba8;
    u8 * mp = (u8 *)marioGetPtr();
    f32 * p;
    f32 a, b, c, d;
    if (1.0f == *(f32 *)(mp + 0x248)) {
        if (*(u16 *)(mp + 0x2c) == 8) {
            FallTblC * t = tbl->tbl_630;
            p = t[*(s8 *)(mp + 0x38)].fall;
        } else if (*(u32 *)(mp + 4) & 0x100U) {
            FallTblA * t = tbl->tbl_430;
            p = t[*(s8 *)(mp + 0x38)].fall;
        } else {
            FallTblA * t = tbl->tbl_280;
            p = t[*(s8 *)(mp + 0x38)].fall;
        }
    } else {
        FallTblB * t = tbl->tbl_370;
        p = t[*(s8 *)(mp + 0x38)].fall;
    }
    a = p[0];
    b = p[1];
    c = p[2];
    d = p[3];
    if (*(u32 *)mp & 0x40000000U) {
        a *= 1.5f;
        b *= 1.5f;
        c *= 1.5f;
        d *= 1.5f;
    }
    if (*(u32 *)mp & 0x02000000U) {
        a *= 0.47f;
        b *= 0.47f;
        c *= 0.47f;
        d *= 0.47f;
    }
    mp = (u8 *)marioGetPtr();
    if (a > 0.0f) {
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
    } else {
        f32 v = func_801440f4();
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
        *(f32 *)(mp + 0xcdc) = func_80144908(a, b, c, d, v);
        *(f32 *)(mp + 0xd04) = v;
    }
}

void func_801442b4(f32 * jp) {
    f32 prev = jp[12];
    f32 oldT = jp[0];
    f32 t = jp[0] + marioGameGetSpeedScale();
    f32 tmax = jp[1];
    jp[0] = t;
    if (oldT > tmax) {
        f32 spd = jp[11];
        jp[7] = spd;
        jp[12] += spd * marioGameGetSpeedScale();
    } else if (t > tmax) {
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        f32 x = tmax;
        f32 spd = jp[11];
        f32 rem = t - tmax;
        jp[7] = spd;
        jp[12] = spd * rem + (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
    } else {
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        f32 x = t;
        jp[12] = (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
        jp[7] = a +
            (1.0f / 6.0f) * x * (6.0f * b + 3.0f * c + 2.0f * d) +
            0.5f * x * x * (c + d) +
            (1.0f / 6.0f) * x * x * x * d;
    }
    jp[2] = jp[12] - prev;
}

void func_80145174(u8 * work) {
    u8 * p = work + 0x18;
    s32 i;
    for (i = 0; i < *(s32 *)(work + 0x14); i++, p += 0xb8) {
        u32 flags = *(u32 *)p;
        if (!(flags & 1U) || (flags & 0x40U)) {
            continue;
        }
        if (flags & 0x10U) {
            f32 * jp = (f32 *)(p + 0x70);
            f32 prev = jp[12];
            f32 t = jp[0] + marioGameGetSpeedScale();
            f32 tmax;
            jp[0] = t;
            tmax = jp[1];
            if (t >= tmax) {
                f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
                f32 x = tmax;
                jp[12] = (1.0f / 24.0f) * (
                    x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
                    x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
                    x * x * x * (4.0f * c + 6.0f * d) +
                    x * x * x * x * d
                );
            } else {
                f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
                f32 x = jp[0];
                jp[12] = (1.0f / 24.0f) * (
                    x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
                    x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
                    x * x * x * (4.0f * c + 6.0f * d) +
                    x * x * x * x * d
                );
            }
            jp[2] = jp[12] - prev;
        } else if (flags & 0x20U) {
            func_801442b4((f32 *)(p + 0x70));
        }
    }
}

void func_80147f14(s32 id1, s32 id2, s32 * outX, s32 * outY, s32 * outW, s32 * outH) {
    u8 * fairy;
    Vec3 pos;
    f32 sx, sy, sz;
    s32 ix, iy;
    s32 x1, x2, y1, y2, w1, w2, h1, h2;
    s32 r1, b1, r2, b2;
    s32 l, r, t, b;
    marioGetPtr();
    fairy = (u8 *)fairyItemIdToPtr(id1);
    if (fairy == NULL) {
        u8 * mp = (u8 *)marioGetPtr();
        func_80153978(*(s8 *)(mp + 0x38), 1, outX, outY, outW, outH, 1);
        return;
    }
    {
        u32 py = *(u32 *)(fairy + 0x4c);
        u32 px = *(u32 *)(fairy + 0x48);
        *(u32 *)((u8 *)&pos + 0) = px;
        *(u32 *)((u8 *)&pos + 4) = py;
        *(u32 *)((u8 *)&pos + 8) = *(u32 *)(fairy + 0x50);
    }
    marioGetScreenPos(&pos, &sx, &sy, &sz);
    ix = (s32)sx;
    iy = (s32)sy;
    func_80154694(id1, ix, iy, &x1, &y1, &w1, &h1);
    func_80154694(id2, ix, iy, &x2, &y2, &w2, &h2);
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x1 + w1 > 0x260) x1 = 0x260 - w1;
    if (y1 + h1 > 0x1e0) y1 = 0x1e0 - h1;
    if (x2 < 0) x2 = 0;
    if (y2 < 0) y2 = 0;
    if (x2 + w2 > 0x260) x2 = 0x260 - w2;
    if (y2 + h2 > 0x1e0) y2 = 0x1e0 - h2;
    r1 = x1 + w1;
    b1 = y1 + h1;
    r2 = x2 + w2;
    b2 = y2 + h2;
    l = (x2 < x1) ? x2 : x1;
    r = (r2 > r1) ? r2 : r1;
    t = (y2 < y1) ? y2 : y1;
    b = (b2 > b1) ? b2 : b1;
    *outX = l;
    *outY = t;
    *outW = r - l;
    *outH = b - t;
}


s32 func_801484fc(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (camUnusedCheck()) {
        return 0;
    }
    if (*(u32 *)(mp + 0) & 0x40000000U) {
        return 0;
    }
    if (!marioChkInScreen(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c))) {
        return 0;
    }
    if (*(u32 *)(mp + 0x10) & 4U) {
        return 0;
    }
    switch (*(s8 *)(mp + 0x38)) {
    case 0: {
        s32 val = evtGetValue(NULL, -170000000);
        if (val > 0 && val < 0x10) {
            return 0;
        }
        if (func_800583b4()) {
            return 0;
        }
        if (*(u32 *)(mp + 0) & 0x02000000U) {
            return 0;
        }
        break;
    }
    case 3:
        if (*(s32 *)(mp + 0x3a4) != 0) {
            return 0;
        }
        if (*(u32 *)(mp + 4) & 0x40U) {
            return 0;
        }
        if (func_8012dab0()) {
            return 0;
        }
        if (*(void **)(mp + 0x1c4) != NULL) {
            u8 *c = caseCheckHitObj(*(void **)(mp + 0x1c4));
            if (c != NULL && *(s32 *)(c + 4) == 3) {
                if ((*(u32 *)(mp + 4) & 0x4000U) || !(*(u16 *)(c + 0) & 0x40U)) {
                    return 0;
                }
            }
        }
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            return 0;
        }
        break;
    case 1:
        if (*(s32 *)(mp + 0x3a4) != 0) {
            return 0;
        }
        if (*(u32 *)(mp + 4) & 0x40U) {
            return 0;
        }
        if (*(f32 *)(mp + 0x1490) > 0.0f) {
            return 0;
        }
        if (*(void **)(mp + 0x1c4) != NULL) {
            u8 *c = caseCheckHitObj(*(void **)(mp + 0x1c4));
            if (c != NULL && *(s32 *)(c + 4) == 3) {
                if ((*(u32 *)(mp + 4) & 0x4000U) || !(*(u16 *)(c + 0) & 0x40U)) {
                    return 0;
                }
            }
        }
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            return 0;
        }
        break;
    case 2:
        if (*(s32 *)(mp + 0x3a4) != 0) {
            return 0;
        }
        if (*(u32 *)(mp + 4) & 0x40U) {
            return 0;
        }
        if (*(void **)(mp + 0x1c4) != NULL) {
            u8 *c = caseCheckHitObj(*(void **)(mp + 0x1c4));
            if (c != NULL && *(s32 *)(c + 4) == 3) {
                if ((*(u32 *)(mp + 4) & 0x4000U) || !(*(u16 *)(c + 0) & 0x40U)) {
                    return 0;
                }
            }
        }
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            return 0;
        }
        break;
    }
    return 1;
}


typedef struct {
    f32 x, y, z;
} MotVec3;

void func_8014a2bc(void);
void func_8014a2bc(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 is2d = !marioCheck3d();
    s32 i;
    if (*(s8 *)(mp + 0x1509) != 0) {
        *(s32 *)(mp + 0x200) = 0;
    } else if (*(s8 *)(mp + 0x1529) != 0) {
        *(s32 *)(mp + 0x200) = 0;
    }
    for (i = 0; i < 2; i++) {
        u8 *eff;
        s32 flag;
        MotVec3 v24;
        MotVec3 v18;
        f32 mtx60[3][4];
        f32 mtx30[3][4];
        u8 *sub;
        s32 j;
        if (*(s8 *)(mp + 0x1509 + i * 0x20) == 0) {
            continue;
        }
        eff = (u8 *)effNameToPtr((const char *)(mp + 0x1509 + i * 0x20));
        if (eff == NULL) {
            *(s8 *)(mp + 0x1509 + i * 0x20) = 0;
            continue;
        }
        flag = 0;
        if (*(s32 *)(*(u8 **)(eff + 0xc) + 0x1c) < 0x20) {
            flag = 1;
        }
        func_800c7610(eff, &v24);
        if (!flag) {
            func_80149f90(&v18);
            *(f32 *)(*(u8 **)(eff + 0xc) + 4) = v18.x;
            *(f32 *)(*(u8 **)(eff + 0xc) + 8) = v18.y;
            *(f32 *)(*(u8 **)(eff + 0xc) + 0xc) = v18.z;
            if (*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) != NULL) {
                *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) + 0xc) + 4) = v18.x;
                *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) + 0xc) + 8) = v18.y;
                *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) + 0xc) + 0xc) = v18.z;
            }
        }
        sub = *(u8 **)(eff + 0xc);
        func_800c7744(eff, mtx60);
        sub += 0x58;
        for (j = 1; j < *(s32 *)(eff + 8); j++, sub += 0x58) {
            f32 r;
            void *hit;
            if (*(s16 *)(sub + 0x40) != 0) continue;
            if (*(s32 *)(sub + 0x38) <= 0x20) continue;
            r = func_800c7848(eff, j, mtx60, mtx30);
            if (r < 3.0f) continue;
            hit = func_80141e30(&v24, 1, is2d, mtx30[0][3], mtx30[1][3], mtx30[2][3], r);
            if (hit != NULL) {
                u8 *c = caseCheckHitObj(hit);
                if (c != NULL && *(s32 *)(c + 4) != 0xc) {
                    c = NULL;
                }
                if (c == NULL) {
                    f32 scale = 1.0f;
                    func_800c75c8(eff, j);
                    if (*(u32 *)(mp + 0) & 0x02000000U) {
                        scale = 0.4f * scale;
                    }
                    if (*(u32 *)(mp + 4) & 0x4000U) {
                        scale *= 0.1f;
                    }
                    func_80250e78(0, mtx30[0][3], mtx30[1][3], mtx30[2][3], scale);
                }
            }
            if (hit != NULL) {
                if (!flag) {
                    *(void **)(mp + 0x200) = hit;
                }
                break;
            } else {
                MotVec3 pos;
                s32 out8;
                pos.x = mtx30[0][3];
                pos.y = mtx30[1][3];
                pos.z = mtx30[2][3];
                if (func_801641e4(&pos, &out8, r)) {
                    func_801644d8();
                }
            }
        }
    }
}

static inline s32 motChk4b(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x4b) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) < 0x1e;
}

void func_801496cc(void *pos);
void func_801496cc(void *pos) {
    u8 *mp = (u8 *)marioGetPtr();
    if (!motChk4b()) {
        return;
    }
    MotVec3 g1, g2, v;
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        PSVECSubtract(mp + 0x5c, pos, &v);
        if (0.0f != PSVecMag(&v)) {
            PSVECNormalize(&v, &v);
        } else {
            v.x = -*(f32 *)(mp + 0x1354);
            v.y = -*(f32 *)(mp + 0x1358);
            v.z = -*(f32 *)(mp + 0x135c);
            if (0.0f != PSVecMag(&v)) {
                PSVECNormalize(&v, &v);
            } else {
                sincosf(func_80150378(), &v.x, &v.z);
                v.y = 0.0f;
            }
        }
        *(f32 *)(mp + 0x1354) = (f32)(s32)(1000.0f * v.x + (v.x >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        *(f32 *)(mp + 0x1358) = (f32)(s32)(1000.0f * v.y + (v.y >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        *(f32 *)(mp + 0x135c) = (f32)(s32)(1000.0f * v.z + (v.z >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
        *(f32 *)(mp + 0x148) = 1.6f;
        *(f32 *)(mp + 0x36c) = 60.0f;
        *(s32 *)(mp + 0x3c) = 0x19;
    } else {
        u8 *mp2;
        *(u32 *)(mp + 0xc) |= 0x10000U;
        *(u32 *)(mp + 0) |= 0x80U;
        func_80173c98();
        mp2 = (u8 *)marioGetPtr();
        *(f32 *)(mp2 + 0xcf4) = 6.51f;
        *(f32 *)(mp2 + 0xce4) = 6.51f;
        *(f32 *)(mp2 + 0xcf8) = -0.638f;
        *(f32 *)(mp2 + 0xce8) = -0.638f;
        *(f32 *)(mp2 + 0xcfc) = 0.0f;
        *(f32 *)(mp2 + 0xcec) = 0.0f;
        *(f32 *)(mp2 + 0xd00) = 0.0f;
        *(f32 *)(mp2 + 0xcf0) = 0.0f;
        *(f32 *)(mp2 + 0xcd8) = 0.0f;
        *(f32 *)(mp2 + 0xce0) = 0.0f;
        *(f32 *)(mp2 + 0xd08) = 0.0f;
        *(f32 *)(mp2 + 0xcdc) = func_8014465c(6.51f, -0.638f, 0.0f, 0.0f);
        *(u32 *)(mp + 0xc) &= ~0x10000U;
        marioGravityDotProduct(mp + 0x5c, &g1);
        marioGravityDotProduct(pos, &g2);
        if (!marioCheck3d()) {
            *(f32 *)(mp + 0x178) = angleABf(g2.x, 0.0f, g1.x, 0.0f);
        } else {
            *(f32 *)(mp + 0x178) = angleABf(g2.x, g2.z, g1.x, g1.z);
        }
        *(f32 *)(mp + 0x3cc) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(u32 *)(mp + 4) |= 0x10000000U;
        *(f32 *)(mp + 0x148) = 1.6f;
        *(s32 *)(mp + 0x3c) = 0x14;
    }
}


static inline void marioSetJumpParam(f32 a, f32 b, f32 c, f32 d) {
    u8 *mp = (u8 *)marioGetPtr();
    if (a > 0.0f) {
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
    } else {
        f32 t = func_801440f4();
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
        *(f32 *)(mp + 0xcdc) = func_80144908(a, b, c, d, t);
        *(f32 *)(mp + 0xd04) = t;
    }
}

void marioFall(void);
void marioFall(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *jp = mp + 0xcd8;
    if (!(*(u32 *)(mp + 0) & 0x10U) && !marioChkInScreen(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c))) {
        *(u32 *)(mp + 0) |= 0x80U;
        *(f32 *)(mp + 0x148) += 0.1f * -*(f32 *)(mp + 0x148);
    }
    if ((u16)(*(u16 *)(mp + 0x2c) - 0xe) <= 1) {
        return;
    }
    if (!(*(u32 *)(mp + 4) & 0x00100000U) && (!marioKeyOffChk() || !marioCtrlOffChk()) && !(*(u32 *)(mp + 0) & 0x10U)) {
        func_80148c28(mp, func_801513a4() != 0 ? 2 : 1, 1);
    }
    func_80131488();
    if (!func_8015157c() && !(*(u32 *)(mp + 4) & 0x20000000U) && *(u16 *)(mp + 0x2e) != 9) {
        f32 cap = (*(u32 *)(mp + 4) & 0x100U) ? -0.75f : -1.5f;
        f32 t, x0, v0, a0, j0, y;
        if (*(u32 *)(mp + 0) & 0x02000000U) {
            cap *= 0.47f;
        }
        t = *(f32 *)(jp + 0);
        x0 = *(f32 *)(jp + 0xc);
        v0 = *(f32 *)(jp + 0x10);
        a0 = *(f32 *)(jp + 0x14);
        j0 = *(f32 *)(jp + 0x18);
        y = x0 + 0.1666667f * (t * (6.0f * v0 + 3.0f * a0 + 2.0f * j0)) + 0.5f * (t * (t * (a0 + j0))) + 0.1666667f * (t * (t * (j0 * t)));
        *(f32 *)(jp + 0x1c) = y;
        *(f32 *)(jp + 0x20) = v0 + a0 * t + 0.5f * ((1.0f + t) * (j0 * t));
        *(f32 *)(jp + 0x24) = a0 + j0 * t;
        *(f32 *)(jp + 0x28) = j0;
        if (y > cap) {
            marioSetJumpParam(cap, *(f32 *)(jp + 0x20), *(f32 *)(jp + 0x24), *(f32 *)(jp + 0x28));
        }
    }
    if (!(*(u32 *)(mp + 4) & 0x04000000U)) {
        MotVec3 hitPos;
        void *hit;
        func_801442b4((f32 *)jp);
        hit = func_801361ac(&hitPos, *(f32 *)(jp + 8));
        if (hit != NULL) {
            *(void **)(mp + 0x1c4) = hit;
            *(s32 *)(mp + 0x1c8) = 0;
            *(f32 *)(mp + 0x5c) = hitPos.x;
            *(f32 *)(mp + 0x60) = hitPos.y;
            *(f32 *)(mp + 0x64) = hitPos.z;
        } else {
            MotVec3 delta;
            PSVECScale(mp + 0x1370, &delta, *(f32 *)(mp + 0xce0));
            PSVECAdd(mp + 0x5c, &delta, mp + 0x5c);
        }
        if (*(void **)(mp + 0x1c4) != NULL) {
            marioLandon();
        }
    }
}



extern s32 func_801515f4(void);
extern f32 func_80118f40(void);
extern f32 func_80118f80(void);
extern u8 *gp;

void marioSetJumpPara(void);
typedef struct JumpParaTables {
    u8 pad_000[0x280];
    f32 tbl_280[4][15];
    f32 tbl_370[4][12];
    f32 tbl_430[4][15];
    f32 tbl_520[4][4];
    f32 tbl_560[4][4];
    f32 tbl_5a0[12];
    f32 tbl_5d0[12];
    f32 tbl_600[12];
    f32 tbl_630[4][8];
    f32 tbl_6b0[4][4];
    f32 tbl_6f0[4][12];
    f32 tbl_7b0[4][4];
} JumpParaTables;

void marioSetJumpPara(void) {
    JumpParaTables *tbl = (JumpParaTables *)lbl_80426ba8;
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x10U) {
        f32 *p;
        f32 a, b, c, d;
        if (*(u32 *)(mp + 0x10) & 8U) {
            p = tbl->tbl_7b0[*(s8 *)(mp + 0x38)];
        } else {
            p = tbl->tbl_6b0[*(s8 *)(mp + 0x38)];
        }
        a = p[0];
        b = p[1];
        c = p[2];
        d = p[3];
        marioSetJumpParam(a, b, c, d);
        return;
    }

    switch (*(u16 *)(mp + 0x2c)) {
        case 8: {
            f32 *p = tbl->tbl_630[*(s8 *)(mp + 0x38)];
            f32 a = p[0];
            f32 b = p[1];
            f32 c = p[2];
            f32 d = p[3];
            if (*(u32 *)(mp + 0) & 0x02000000U) {
                b *= 0.75f;
                a *= 0.48f;
                c *= 0.75f;
                d *= 0.75f;
            }
            marioSetJumpParam(a, b, c, d);
            break;
        }
        case 9: {
            s32 flag = 0;
            f32 *p;
            if (!(*(u32 *)(mp + 0x10) & 8U)) {
                if (func_8015157c()) {
                    flag = 1;
                } else if (*(u16 *)(mp + 0x2e) == 0xe && func_801515f4()) {
                    flag = 1;
                }
            }
            if (*(u32 *)(mp + 4) & 0x02000000U) {
                flag = 0;
            }
            *(u32 *)(mp + 4) &= ~0x02000000U;
            if (*(f32 *)(mp + 0x248) == 1.0f) {
                if (flag) {
                    if (*(u32 *)(mp + 4) & 0x00800000U) {
                        p = tbl->tbl_5a0;
                    } else {
                        p = tbl->tbl_520[*(s8 *)(mp + 0x38)];
                    }
                } else {
                    p = tbl->tbl_6f0[*(s8 *)(mp + 0x38)];
                }
            } else {
                if (flag) {
                    if (*(u32 *)(mp + 4) & 0x00800000U) {
                        p = tbl->tbl_600;
                    } else {
                        p = tbl->tbl_560[*(s8 *)(mp + 0x38)];
                    }
                } else {
                    p = tbl->tbl_6f0[*(s8 *)(mp + 0x38)];
                }
            }
            {
                f32 a = p[0];
                f32 b = p[1];
                f32 c = p[2];
                f32 d = p[3];
                marioSetJumpParam(a, b, c, d);
            }
            break;
        }
        case 3:
        case 4:
        case 12:
        case 14:
        case 17:
        case 29: {
            if (*(u32 *)(mp + 0xc) & 0x00010000U) {
                f32 *p = tbl->tbl_280[*(s8 *)(mp + 0x38)];
                if (*(u32 *)(mp + 0) & 0x00001000U) {
                    f32 a = 0.5f * p[0];
                    f32 b = 0.5f * p[1];
                    f32 c = 0.5f * p[2];
                    f32 d = 0.5f * p[3];
                    if (*(u32 *)(mp + 4) & 0x00000800U) {
                        a *= 0.6f;
                    }
                    marioSetJumpParam(a, b, c, d);
                }
            } else {
                f32 *p;
                f32 a, b, c, d;
                if (*(f32 *)(mp + 0x248) == 1.0f) {
                    if (*(u32 *)(mp + 4) & 0x00000100U) {
                        if (*(u32 *)(mp + 0x10) & 8U) {
                            p = tbl->tbl_6f0[*(s8 *)(mp + 0x38)];
                        } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                            p = tbl->tbl_5d0;
                        } else {
                            p = tbl->tbl_430[*(s8 *)(mp + 0x38)];
                        }
                    } else {
                        if (*(u32 *)(mp + 0x10) & 8U) {
                            p = tbl->tbl_6f0[*(s8 *)(mp + 0x38)];
                        } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                            p = tbl->tbl_5a0;
                        } else {
                            p = tbl->tbl_280[*(s8 *)(mp + 0x38)];
                        }
                    }
                } else {
                    if (*(u32 *)(mp + 0x10) & 8U) {
                        p = tbl->tbl_6f0[*(s8 *)(mp + 0x38)];
                    } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                        p = tbl->tbl_600;
                    } else {
                        p = tbl->tbl_370[*(s8 *)(mp + 0x38)];
                    }
                }
                if (!(*(u32 *)(mp + 0) & 0x00001000U)) {
                    f32 v0 = *(f32 *)(gp + 0x1c) * func_80118f40();
                    f32 v1 = *(f32 *)(gp + 0x1c) * func_80118f80();
                    f32 spd = *(f32 *)(mp + 0x11c);
                    if (spd > v0) {
                        f32 t;
                        if (*(u32 *)(mp + 8) & 0x01000000U) {
                            t = spd / (0.8f * v0);
                        } else {
                            t = (spd - v0) / (0.8f * v1 - v0);
                        }
                        if (t > 1.0f) {
                            t = 1.0f;
                        }
                        a = t * (p[8] - p[0]) + p[0];
                        b = t * (p[9] - p[1]) + p[1];
                        c = t * (p[10] - p[2]) + p[2];
                        d = t * (p[11] - p[3]) + p[3];
                    } else {
                        a = p[0];
                        b = p[1];
                        c = p[2];
                        d = p[3];
                    }
                } else {
                    a = 0.5f * p[0];
                    b = 0.5f * p[1];
                    c = 0.5f * p[2];
                    d = 0.5f * p[3];
                }
                if (*(u32 *)(mp + 0) & 0x40000000U) {
                    a *= 1.5f;
                    b *= 1.5f;
                    c *= 1.5f;
                    d *= 1.5f;
                }
                if (*(u32 *)(mp + 4) & 0x00004000U) {
                    f32 one = 1.0f;
                    a *= one;
                    b *= one;
                    c *= one;
                    d *= one;
                }
                if (*(u32 *)(mp + 4) & 0x00000800U) {
                    a *= 0.806f;
                }
                if (*(u32 *)(mp + 0) & 0x02000000U) {
                    b *= 0.75f;
                    a *= 0.48f;
                    c *= 0.75f;
                    d *= 0.75f;
                }
                marioSetJumpParam(a, b, c, d);
            }
            break;
        }
    }
}


extern void func_80142ba4(void *pos, void *hit);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern s32 func_8012b218(s32 arg);
extern void func_80160914(f32 y);
extern const char * const lbl_80427478[];
extern void func_801765e0(void);
extern s32 func_801767ac(void);
extern void func_80176638(void);
extern f32 func_801504e8(f32 ang);
extern f32 compAngle(f32 a, f32 b);
extern s32 func_8011ae24(f32 val);

void marioLandon(void);
s32 func_801468c8(void);

void marioLandon(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 prev3ac;
    s32 landFlag;
    s32 hadBit7;
    u32 attr;

    memset(mp + 0xcd8, 0, 0x34);
    *(u32 *)(mp + 4) &= ~1U;
    *(u32 *)(mp + 0) &= ~0x000f0000U;
    *(u32 *)(mp + 0) &= ~0x000000c0U;
    *(u32 *)(mp + 8) &= ~0x00008000U;
    *(f32 *)(mp + 0x50) = 0.0f;
    *(f32 *)(mp + 0x54) = 0.0f;

    prev3ac = *(s32 *)(mp + 0x3ac);
    if (prev3ac == 4) {
        *(s32 *)(mp + 0x3ac) = 0;
    }

    landFlag = 1;
    if (*(u16 *)(*(u8 **)(mp + 0x1c4)) & 2) {
        landFlag = 0;
    }

    hadBit7 = (s32)((*(u32 *)(mp + 4) >> 7) & 1);
    *(u32 *)(mp + 4) &= ~0x80U;

    if (landFlag) {
        u32 pos[3];
        pos[0] = *(u32 *)(mp + 0x5c);
        pos[1] = *(u32 *)(mp + 0x60);
        pos[2] = *(u32 *)(mp + 0x64);
        func_80142ba4(pos, *(void **)(mp + 0x1c4));
    }

    if (*(u16 *)(mp + 0x2c) == 0x1b) {
        *(f32 *)(mp + 0x1478) = 0.0f;
    }

    *(f32 *)(mp + 0x110) = __fabsf(distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), *(f32 *)(mp + 0xf8), *(f32 *)(mp + 0x100)));
    *(f32 *)(mp + 0xf8) = *(f32 *)(mp + 0x5c);
    *(f32 *)(mp + 0xfc) = *(f32 *)(mp + 0x60);
    *(f32 *)(mp + 0x100) = *(f32 *)(mp + 0x64);

    attr = hitGetAttr(*(void **)(mp + 0x1c4));
    if (*(u16 *)(mp + 0x2c) != 0x15 && func_8012b218(0) == 2 && (attr & 4)) {
        f32 y = *(f32 *)(mp + 0x60);
        marioChgMotSub(0x15, 1);
        func_80160914(y);
        return;
    }

    if (landFlag) {
        marioLandCamShake(*(u8 **)(mp + 0x1c4));
    }

    {
        u8 *mp2 = (u8 *)marioGetPtr();
        s32 skip = 0;
        switch (*(u16 *)(mp2 + 0x2c)) {
            case 4:
            case 0x1b:
            case 0x1c:
            case 0x1f:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x24:
            case 0x2a:
            case 0x2b:
            case 0x30:
            case 0x40:
            case 0x41:
            case 0x4a:
            case 0x4b:
            case 0x4c:
                skip = 1;
                break;
            case 5:
                if (*(u32 *)mp2 & 0x01000000U) {
                    skip = 1;
                }
                break;
        }
        if (skip) {
            *(u32 *)(mp + 0) &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            return;
        }
    }

    if (hadBit7) {
        u8 *hit = *(u8 **)(mp + 0x1c4);
        s32 ok;
        if (hit == NULL) {
            ok = 0;
        } else if (!(hitGetAttr(hit) & 0x80000000U)) {
            ok = 1;
        } else {
            const char *mname = mobjGetModelName(*(void **)(hit + 0x100));
            const char * const *p = lbl_80427478;
            ok = 1;
            while (*p != NULL) {
                if (strcmp(mname, *p) == 0) {
                    ok = 0;
                    break;
                }
                p++;
            }
        }
        if (ok) {
            s32 changed;
            if (!func_801484fc()) {
                changed = 0;
            } else {
                switch (*(s8 *)((u8 *)marioGetPtr() + 0x38)) {
                    case 0:
                        marioChgMotSub(0x49, 1);
                        break;
                    case 1:
                        marioChgMotSub(0x4b, 1);
                        break;
                    case 2:
                        marioChgMotSub(0x4c, 1);
                        break;
                    case 3:
                        marioChgMotSub(0x11, 1);
                        break;
                }
                changed = 1;
            }
            if (changed) {
                return;
            }
        }
    }

    if (attr & 0x80000000U) {
        if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
            if (*(f32 *)(mp + 0x3d0) <= 0.0f) {
                *(s32 *)(mp + 0x3ac) = prev3ac;
                marioChgMotSub(0, 1);
            } else {
                marioChgMotSub(1, 1);
            }
        } else if (*(u32 *)(mp + 0) & 0x00100000U) {
            func_801765e0();
        } else if (*(u32 *)(mp + 8) & 0x01000000U) {
            if (!func_801767ac()) {
                func_8017684c();
            }
        }
        return;
    }

    if (*(f32 *)(mp + 0x168) > 0.0f && !(*(u32 *)(mp + 0) & 0x10)) {
        if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
            marioChgMotSub(1, 1);
        } else {
            func_80176638();
        }
        return;
    }

    if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
        if (!(*(u32 *)(mp + 0) & 0x10)) {
            if (*(f32 *)(mp + 0x3d0) <= 0.0f) {
                *(s32 *)(mp + 0x3ac) = prev3ac;
                marioChgMotSub(0, 1);
            } else {
                marioChgMotSub(1, 1);
            }
        } else {
            marioChgMotSub(*(f32 *)(mp + 0x148) > *(f32 *)(mp + 0x14c) ? 2 : 1, 1);
        }
    } else if (*(u32 *)(mp + 0) & 0x00100000U) {
        func_801765e0();
    } else if (*(u32 *)(mp + 8) & 0x01000000U) {
        if (!func_801767ac()) {
            func_8017684c();
        }
    }
}

s32 func_801468c8(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *mp2 = (u8 *)marioGetPtr();
    s32 canGrab;
    void *hit;
    f32 ang;

    if (*(s32 *)(mp2 + 0x3a4) != 0) {
        canGrab = 0;
    } else if (*(u32 *)(mp2 + 8) & 0x01000000U) {
        canGrab = 0;
    } else if (*(u32 *)(mp2 + 4) & 0x00800000U) {
        canGrab = 0;
    } else if (*(u32 *)(mp2 + 4) & 0x00004000U) {
        canGrab = 0;
    } else {
        canGrab = !(*(u32 *)(mp2 + 4) & 0x40000000U);
    }

    if (!canGrab) {
        return 0;
    }

    hit = NULL;
    if (!marioCheck3d()) {
        if (__fabsf((f32)*(s8 *)(mp + 0x317)) > 60.0f) {
            if (*(void **)(mp + 0x1f8) != NULL && (hitGetAttr(*(void **)(mp + 0x1f8)) & 0x400)) {
                hit = *(void **)(mp + 0x1f8);
                ang = 180.0f;
            } else if (*(void **)(mp + 0x1f4) != NULL && (hitGetAttr(*(void **)(mp + 0x1f4)) & 0x400)) {
                hit = *(void **)(mp + 0x1f4);
                ang = 0.0f;
            }
        }
    } else {
        if (*(void **)(mp + 0x1c0) != NULL && *(f32 *)(mp + 0x168)) {
            f32 diff = __fabsf(compAngle(func_801504e8(180.0f + *(f32 *)(mp + 0x16c)), *(f32 *)(mp + 0x218)));
            if (diff < 160.0f) {
                f32 a2 = __fabsf(compAngle(*(f32 *)(mp + 0x218), 0.0f));
                if (a2 < 10.0f || a2 > 170.0f) {
                    return 0;
                }
                if (hitGetAttr(*(void **)(mp + 0x1c0)) & 0x400) {
                    hit = *(void **)(mp + 0x1c0);
                    ang = *(f32 *)(mp + 0x218);
                }
            }
        }
    }

    if (hit != NULL) {
        if ((s32)*(u8 *)(mp + 0x38) == 2 && *(void **)(mp + 0x1c4) == NULL) {
            return 0;
        }
        if (func_8011ae24(*(f32 *)(mp + 0x230))) {
            *(f32 *)(mp + 0x21c) = ang;
            marioChgMotSub(0xd, 1);
            return 1;
        }
    }
    return 0;
}


extern const char lbl_803345e0[];
extern void animPoseRelease(s32 id);
extern s32 func_80126618(void);
extern u32 animPoseGetFlagF0(s32 id);
extern void marioSetAnimGroup(s32 group);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern s32 animPoseEntry(const char *name, s32 type);
extern void marioChgPose(const char *name);
extern void marioUpdateCharProperties(void);
extern void func_80131ee8(void);

void _marioChangeCharacter(s32 ch);
void _marioChangeCharacter(s32 ch) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *p;
    u32 flag = 0;
    u32 saved;
    s32 i;

    if ((s32)*(u8 *)(mp + 0x38) == 3 && *(s32 *)(mp + 0x264) != -1) {
        animPoseRelease(*(s32 *)(mp + 0x264));
        *(s32 *)(mp + 0x264) = -1;
    }
    *(u8 *)(mp + 0x38) = (u8)ch;
    if (*(s32 *)(mp + 0x24c + func_80126618() * 4) != -1) {
        flag = animPoseGetFlagF0(*(s32 *)(mp + 0x24c + func_80126618() * 4));
    }
    marioSetAnimGroup(0);
    p = mp;
    for (i = 0; i < 5; i++, p += 4) {
        if (*(s32 *)(p + 0x24c) != -1) {
            animPoseSetFlagF0On(*(s32 *)(p + 0x24c), flag);
        }
    }
    if ((s32)*(u8 *)(mp + 0x38) == 3 && *(s32 *)(mp + 0x264) <= -1) {
        *(s32 *)(mp + 0x264) = animPoseEntry(lbl_803345e0 + 0x10c, 2);
    }
    {
        saved = *(u32 *)(mp + 8) & 2U;
        *(u32 *)(mp + 8) &= ~2U;
        *(const char **)(mp + 0x1c) = NULL;
        marioChgPose(lbl_803345e0 + 0x116);
        *(u32 *)(mp + 8) |= saved;
    }
    marioUpdateCharProperties();
    func_80131ee8();
}


void func_8014744c(s32 ch);
void func_8014744c(s32 ch) {
    u8 *mp = (u8 *)marioGetPtr();
    if (((ch >= 0 && ch < 4) ? 1 : 0) == 0) {
        __assert2(lbl_803345e0 + 0x12, 0xd08, lbl_803345e0 + 0xa7, lbl_803345e0 + 0xdb, ch);
    }
    if ((s32)*(s8 *)(mp + 0x38) == ch) {
        return;
    }
    *(s32 *)(mp + 0x1480) = ch;
    if (*(u32 *)(mp + 0) & 0x00100000U) {
        func_8017684c();
        *(u32 *)(mp + 0xc) |= 0x00100000U;
    } else if (*(u32 *)(mp + 4) & 0x00800000U) {
        *(u32 *)(mp + 0xc) |= 0x00100000U;
        func_8016ccc0();
    } else if (*(u16 *)(mp + 0x2c) == 0x26) {
        func_801669ac();
        *(u32 *)(mp + 0xc) |= 0x00100000U;
    } else if (*(u16 *)(mp + 0x2c) == 0x29) {
        func_8016e478();
        *(u32 *)(mp + 0xc) |= 0x00100000U;
    } else {
        marioChgMotSub(0x47, 1);
        *(u32 *)(mp + 0) |= 0x10000000U;
    }
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern void marioSetFallPara(void);
extern s32 func_8003f5d8(void *);
extern void acDelete(void *);
extern void marioChgMotSub(s32, s32);
extern void *func_8009d498(s32, f32, f32, f32);
extern void effSetName(void *, const char *);
extern s32 spsndSFXOn_3D(const char *, void *);
extern void func_8012662c(void);
extern void spsndSetSfxPlayerPos(s32, void *);
void mot_32(u8 *mp);
void mot_34(u8 *mp);

void mot_32(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if ((*(u32 *)mp & 0x00010000U) || *(u16 *)(mp + 0x2e) == 0x4a) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            marioSetFallPara();
            *(u32 *)mp |= 0x00020000U;
        }
        *(u32 *)(mp + 4) |= 0x30000000U;
        *(u32 *)mp |= 0x80U;
        marioChgPose(lbl_803345e0 + 0x2da);
        *(s32 *)(mp + 0x3c) = 0;
        *(s32 *)(mp + 0x368) = 0;
    }
    switch (*(s32 *)(mp + 0x3c)) {
    case 0:
        *(void **)(mp + 0x368) = acEntry(9);
        *(s32 *)(mp + 0x3c) += 1;
        break;
    case 1:
        if (func_8003f5d8(*(void **)(mp + 0x368)) >= 3) {
            acDelete(*(void **)(mp + 0x368));
            marioChgMotSub(0, 1);
        }
        break;
    }
}

void mot_34(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if ((*(u32 *)mp & 0x00010000U) || *(u16 *)(mp + 0x2e) == 0x4a) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            *(u32 *)mp |= 0x00020000U;
            marioSetFallPara();
            *(Vec3 *)(mp + 0x104) = *(const Vec3 *)(mp + 0x5c);
        }
        *(u32 *)(mp + 4) |= 0x30000000U;
        *(u32 *)mp |= 0x80U;
        effSetName(func_8009d498(1, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64)), lbl_803345e0 + 0x301);
        *(s32 *)(mp + 0x368) = spsndSFXOn_3D(lbl_803345e0 + 0x30f, mp + 0x5c);
        func_8012662c();
    }
    if (*(u32 *)(mp + 0x368) != 0xffffffffU) {
        spsndSetSfxPlayerPos(*(s32 *)(mp + 0x368), mp + 0x5c);
    }
}

extern s32 strncmp(const char *, const char *, u32);
extern f32 func_80150688(f32);
extern s32 sprintf(char *, const char *, ...);
extern void *func_800c63a0(s32, s32, f32, f32, f32, f32);
extern s32 marioGetGravity(void);
extern u8 lbl_805ae908;
extern void marioSetGravity(s32);
extern s32 marioIsAnimFinished(void);
extern void func_8012b018(s32, f32);
extern void *func_801c3bb8(s32);
extern void func_801502bc(void);
extern void *camGetPtr(s32);
extern f32 func_8015051c(f32);

typedef struct { f32 x, y, z; } MMVec;

void func_80149f90(void *out) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 d1 = 39.0f;
    f32 d2 = 16.5f;
    f32 s, c;
    MMVec tmp;
    if (strncmp(*(const char **)(mp + 0x1c), lbl_803345e0 + 0x221, 3) == 0) {
        d1 -= 6.0f;
        d2 += 10.0f;
    }
    if (*(u32 *)mp & 0x02000000U) {
        d1 = 0.4f * d1;
        d2 = 0.4f * d2;
    }
    sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
    s *= d1;
    c *= d1;
    PSVECScale(mp + 0x1364, &tmp, s * *(f32 *)(mp + 0xbc));
    PSVECAdd(mp + 0x5c, &tmp, out);
    PSVECScale(mp + 0x137c, &tmp, c * *(f32 *)(mp + 0xc4));
    PSVECAdd(out, &tmp, out);
    PSVECScale(mp + 0x1370, &tmp, d2 * *(f32 *)(mp + 0xc0));
    PSVECAdd(out, &tmp, out);
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        PSVECAdd(out, mp + 0x8c, out);
    }
}

void func_8014a0f0(void);
void func_8014a0f0(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *p;
    const char *nm;
    u8 *eff;
    s32 i;
    MMVec pos;
    f32 scale;
    f32 r1, r2;
    nm = (const char *)(mp + 0x1509);
    p = mp;
    for (i = 0; i < 2; i++, p += 0x20, nm += 0x20) {
        if (*(s8 *)(p + 0x1509) == 0) {
            break;
        }
        if (effNameToPtr(nm) == NULL) {
            break;
        }
    }
    if (i >= 2) {
        return;
    }
    sprintf((char *)(mp + 0x1509 + i * 0x20), lbl_803345e0 + 0x225, lbl_805ae908++);
    *(s32 *)(mp + 0x154c) = i;
    func_80149f90(&pos);
    scale = 1.0f;
    if (*(u32 *)mp & 0x02000000U) {
        scale = 0.4f * scale;
    }
    if (*(u32 *)(mp + 4) & 0x4000U) {
        scale *= 0.1f;
    }
    eff = (u8 *)func_800c63a0(8, 0, pos.x, pos.y, pos.z, scale);
    switch (marioGetGravity()) {
        case 2:
            r1 = reviseAngle(180.0f + *(f32 *)(mp + 0x184));
            r2 = 270.0f;
            break;
        case 3:
            r1 = *(f32 *)(mp + 0x184);
            r2 = 90.0f;
            break;
        case 1:
            r1 = reviseAngle(180.0f + *(f32 *)(mp + 0x184));
            r2 = 180.0f;
            break;
        default:
            r1 = *(f32 *)(mp + 0x184);
            r2 = 0.0f;
            break;
    }
    {
        u8 *sub = *(u8 **)(eff + 0xc);
        *(f32 *)(sub + 0x44) = r1;
        sub = *(u8 **)(eff + 0xc);
        if (*(u8 **)(sub + 0x4c) != NULL) {
            u8 *ch = *(u8 **)(sub + 0x4c);
            *(f32 *)(*(u8 **)(ch + 0xc) + 0x44) = r1;
        }
        sub = *(u8 **)(eff + 0xc);
        *(f32 *)(sub + 0x48) = r2;
        sub = *(u8 **)(eff + 0xc);
        if (*(u8 **)(sub + 0x4c) != NULL) {
            u8 *ch = *(u8 **)(sub + 0x4c);
            *(f32 *)(*(u8 **)(ch + 0xc) + 0x48) = r2;
        }
    }
    effSetName(eff, (const char *)(mp + 0x1509 + (*(s32 *)(mp + 0x154c) << 5)));
}

void mot_22(u8 *mp);
void mot_22(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        marioSetGravity(0);
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(f32 *)(mp + 0x5c) = *(f32 *)(mp + 0x3d8);
            *(f32 *)(mp + 0x60) = 100.0f + *(f32 *)(mp + 0x3dc);
            *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x3e0);
            *(u32 *)mp |= 0x80U;
            marioSetFallPara();
            *(s32 *)(mp + 0x3c) = 0xa;
            break;
        case 0xa: {
            void *hit = NULL;
            MMVec hitPos;
            MMVec delta;
            *(void **)(mp + 0x1c4) = NULL;
            func_801442b4((f32 *)(mp + 0xcd8));
            if (*(f32 *)(mp + 0x60) <= 50.0f + *(f32 *)(mp + 0x3dc)) {
                hit = func_801361ac(&hitPos, *(f32 *)(mp + 0xce0));
            }
            if (hit != NULL) {
                *(f32 *)(mp + 0x5c) = hitPos.x;
                *(f32 *)(mp + 0x60) = hitPos.y;
                *(f32 *)(mp + 0x64) = hitPos.z;
                *(void **)(mp + 0x1c4) = hit;
                *(s32 *)(mp + 0x1c8) = 0;
                marioChgPose(lbl_803345e0 + 0x1f8);
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                PSVECScale(mp + 0x1370, &delta, *(f32 *)(mp + 0xce0));
                PSVECAdd(mp + 0x5c, &delta, mp + 0x5c);
            }
            break;
        }
        case 0xb:
            if (marioIsAnimFinished() != 0) {
                *(f32 *)(mp + 0x44) = 18.0f;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 0xc:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (!(*(f32 *)(mp + 0x44) > 0.0f)) {
                *(u32 *)mp &= ~0x80U;
                func_8012b018(0, 180.0f);
                marioChgMotSub(0, 1);
            }
            break;
    }
}

void mot_talk(u8 *mp);
void mot_talk(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        u8 *npc;
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        npc = (u8 *)func_801c3bb8(*(s32 *)(mp + 0x18));
        if (npc == NULL) {
            func_801502bc();
        } else {
            u8 *cam = (u8 *)camGetPtr(5);
            f32 camYaw = *(f32 *)(cam + 0x180);
            f32 diff = angleABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8)) - camYaw;
            f32 ang = func_801504e8(270.0f - (f32)(s32)(10.0f * diff + 0.5f) / 10.0f);
            if (ang >= 90.0f && ang <= 270.0f) {
                *(f32 *)(mp + 0x174) = func_8015051c(90.0f);
                *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x174);
                *(f32 *)(mp + 0x184) = 180.0f;
            } else {
                *(f32 *)(mp + 0x174) = func_8015051c(90.0f);
                *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x174);
                *(f32 *)(mp + 0x184) = 0.0f;
            }
        }
        if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
            marioChgPose(lbl_803345e0 + 0x2c5);
        } else {
            marioChgPose(lbl_803345e0 + 0x2c9);
        }
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            if (marioIsAnimFinished() != 0) {
                if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                    marioChgPose(lbl_803345e0 + 0x116);
                } else {
                    marioChgPose(lbl_803345e0 + 0x2c9);
                }
                *(s32 *)(mp + 0x3c) = 0xa;
            }
            break;
        case 0xa:
            break;
    }
}


typedef struct {
    void (*fn)(void *);
    void (*exitFn)(void);
} MotTableEntry;

extern void func_80113524(void);
extern void *func_800a1260(s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_800a13e4(void *);

void mot_28(u8 *mp);
void mot_28(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        if ((*(u16 *)(mp + 0x2e) == 0xa && (*(u32 *)mp & 0x00010000U)) || *(u16 *)(mp + 0x2e) == 0x4a) {
            marioSetFallPara();
            *(u32 *)mp &= ~0x00010000U;
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
        }
        marioChgPose(lbl_803345e0 + 0x2d6);
        *(u32 *)(mp + 4) |= 0x30000000U;
        *(u32 *)(mp + 8) |= 2U;
        if (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        *(s32 *)(mp + 0x3c) = 0xa;
        *(f32 *)(mp + 0x44) = 0.0f;
    }
    if (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0) {
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0xa:
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (!(*(f32 *)(mp + 0x44) < 30.0f)) {
                if (!(*(u32 *)(mp + 4) & 0x00040000U)) {
                    func_8012b018(0, 180.0f);
                }
                *(u32 *)(mp + 4) &= ~0x00040000U;
                *(u32 *)(mp + 8) &= ~2U;
                *(u32 *)(mp + 4) &= ~0x30000000U;
                if (*(u32 *)(mp + 4) & 0x00400000U) {
                    marioChgMotSub(0x46, 1);
                } else if (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0) {
                    if (*(f32 *)(mp + 0x48) > 0.0f) {
                        *(u32 *)(mp + 8) |= 0x4000U;
                    }
                    marioChgMotSub(0, 1);
                } else if (*(u32 *)(mp + 4) & 0x100U) {
                    func_80113524();
                } else if (*(u32 *)mp & 0x00010000U) {
                    u8 *m2 = (u8 *)marioGetPtr();
                    if (!(*(u32 *)m2 & 0x10000000U)) {
                        u16 old = *(u16 *)(m2 + 0x2c);
                        *(u16 *)(m2 + 0x2e) = old;
                        *(u16 *)(m2 + 0x2c) = 3;
                        *(u32 *)(m2 + 0xc) &= ~1U;
                        {
                            MotTableEntry *tbl = (MotTableEntry *)lbl_80426bb8;
                            if (tbl[old].exitFn != NULL) {
                                tbl[old].exitFn();
                            }
                        }
                    }
                    marioChgPose(lbl_803345e0 + 0x217);
                } else {
                    u8 *m2 = (u8 *)marioGetPtr();
                    if (!(*(u32 *)m2 & 0x10000000U)) {
                        u16 old = *(u16 *)(m2 + 0x2c);
                        *(u16 *)(m2 + 0x2e) = old;
                        *(u16 *)(m2 + 0x2c) = 0xa;
                        *(u32 *)(m2 + 0xc) &= ~1U;
                        {
                            MotTableEntry *tbl = (MotTableEntry *)lbl_80426bb8;
                            if (tbl[old].exitFn != NULL) {
                                tbl[old].exitFn();
                            }
                        }
                    }
                    marioChgPose(lbl_803345e0 + 0x21c);
                    *(f32 *)(mp + 0x148c) = 120.0f;
                }
            }
            break;
    }
}

void mot_33(u8 *mp);
void mot_33(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
            if (*(u32 *)(mp + 4) & 0x100U) {
                u8 *m2 = (u8 *)marioGetPtr();
                u8 *m3;
                *(u32 *)m2 &= ~0x000f0000U;
                *(u32 *)(m2 + 4) &= ~1U;
                m3 = (u8 *)marioGetPtr();
                *(f32 *)(m3 + 0xcf4) = 0.5f;
                *(f32 *)(m3 + 0xce4) = 0.5f;
                *(f32 *)(m3 + 0xcf8) = 0.01f;
                *(f32 *)(m3 + 0xce8) = 0.01f;
                *(f32 *)(m3 + 0xcfc) = 0.0f;
                *(f32 *)(m3 + 0xcec) = 0.0f;
                *(f32 *)(m3 + 0xd00) = 0.0f;
                *(f32 *)(m3 + 0xcf0) = 0.0f;
                *(f32 *)(m3 + 0xcd8) = 0.0f;
                *(f32 *)(m3 + 0xce0) = 0.0f;
                *(f32 *)(m3 + 0xd08) = 0.0f;
                *(u32 *)m2 |= 0x00010000U;
                *(f32 *)(m2 + 0xf8) = *(f32 *)(m2 + 0x5c);
                *(f32 *)(m2 + 0xfc) = *(f32 *)(m2 + 0x60);
                *(f32 *)(m2 + 0x100) = *(f32 *)(m2 + 0x64);
            } else if ((*(u32 *)mp & 0x00010000U) || *(u16 *)(mp + 0x2e) == 0x4a) {
                *(u32 *)mp &= ~0x000f0000U;
                *(u32 *)(mp + 4) &= ~1U;
                marioSetFallPara();
                *(u32 *)mp |= 0x00020000U;
            }
        }
        *(u32 *)(mp + 4) |= 0x30000000U;
        *(u32 *)mp |= 0x80U;
        marioChgPose(lbl_803345e0 + 0x2d6);
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            func_8012662c();
        }
        *(s32 *)(mp + 0x3c) = 0;
        {
            void *eff = func_800a1260(2, 0, 0, 0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
            *(void **)(mp + 0x36c) = eff;
            func_800a13e4(eff);
        }
        spsndSFXOn_3D(lbl_803345e0 + 0x2de, mp + 0x5c);
        *(s32 *)(mp + 0x368) = 0;
    }
    if ((*(u32 *)(mp + 4) & 0x100U) && *(s32 *)(mp + 0x1d4) == 0 && !(*(u32 *)(mp + 4) & 0x200U)) {
        *(f32 *)(mp + 0xcf4) += *(f32 *)(mp + 0xcf8) * marioGameGetSpeedScale();
        if (*(f32 *)(mp + 0xcf4) >= 3.0f) {
            *(f32 *)(mp + 0xcf4) = 3.0f;
        }
        {
            f32 dy = *(f32 *)(mp + 0xcf4) * marioGameGetSpeedScale();
            *(f32 *)(mp + 0xce0) = dy;
            *(f32 *)(mp + 0x60) += dy;
        }
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(void **)(mp + 0x368) = acEntry(0xb);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 1:
            if (func_8003f5d8(*(void **)(mp + 0x368)) >= 3) {
                acDelete(*(void **)(mp + 0x368));
                effSoftDelete(*(void **)(mp + 0x36c));
                *(void **)(mp + 0x36c) = NULL;
                spsndSFXOn_3D(lbl_803345e0 + 0x2f0, mp + 0x5c);
                marioChgMotSub(0, 1);
            }
            break;
    }
}



f32 func_8014465c(f32 y0, f32 v0, f32 a0, f32 jerk);
f32 func_80144908(f32 y0, f32 v0, f32 a0, f32 jerk, f32 targetY);

static inline f32 _calcJumpY(f32 y0, f32 v0, f32 a0, f32 jerk, s32 t) {
    f32 ft = (f32)t;
    return y0
        + 0.1666667f * ((6.0f * v0 + 3.0f * a0 + 2.0f * jerk) * ft)
        + 0.5f * ((a0 + jerk) * ft * ft)
        + 0.1666667f * (jerk * ft * ft * ft);
}

#pragma dont_inline on
f32 func_8014465c(f32 y0, f32 v0, f32 a0, f32 jerk) {
    s32 t = 0;
    do {
        f32 val = y0
            + 0.1666667f * ((6.0f * v0 + 3.0f * a0 + 2.0f * jerk) * (f32)t)
            + 0.5f * ((a0 + jerk) * (f32)t * (f32)t)
            + 0.1666667f * (jerk * (f32)t * (f32)t * (f32)t);
        if (val < 0.0f) {
            goto found;
        }
        t += 10;
        if (t >= 5000) {
            __assert2(lbl_803345e0 + 0x12, 0x5e5, lbl_803345e0 + 0x4c, lbl_803345e0 + 0x57);
        }
    } while (t < 5000);
    return 60.0f;
found:
    if (t == 0) {
        return (f32)t;
    }
    do {
        t--;
    } while (!(y0
        + 0.1666667f * ((6.0f * v0 + 3.0f * a0 + 2.0f * jerk) * (f32)t)
        + 0.5f * ((a0 + jerk) * (f32)t * (f32)t)
        + 0.1666667f * (jerk * (f32)t * (f32)t * (f32)t) >= 0.0f));
    return (f32)t;
}
#pragma dont_inline off

#pragma dont_inline on
f32 func_80144908(f32 y0, f32 v0, f32 a0, f32 jerk, f32 targetY) {
    s32 t = 0;
    do {
        f32 val = y0
            + 0.1666667f * ((6.0f * v0 + 3.0f * a0 + 2.0f * jerk) * (f32)t)
            + 0.5f * ((a0 + jerk) * (f32)t * (f32)t)
            + 0.1666667f * (jerk * (f32)t * (f32)t * (f32)t);
        if (val < targetY) {
            goto found;
        }
        t += 10;
        if (t >= 5000) {
            __assert2(lbl_803345e0 + 0x12, 0x60b, lbl_803345e0 + 0x4c, lbl_803345e0 + 0x7a, y0, v0, a0, jerk);
        }
    } while (t < 5000);
    return 60.0f;
found:
    if (t == 0) {
        return (f32)t;
    }
    do {
        t--;
    } while (!(y0
        + 0.1666667f * ((6.0f * v0 + 3.0f * a0 + 2.0f * jerk) * (f32)t)
        + 0.5f * ((a0 + jerk) * (f32)t * (f32)t)
        + 0.1666667f * (jerk * (f32)t * (f32)t * (f32)t) > targetY));
    return (f32)t;
}
#pragma dont_inline off

extern const char *lbl_805ae050;
extern const char *lbl_805ae054;
extern const char *lbl_805ae058;
extern const char *lbl_805ae05c;
extern const char *lbl_804274d0[][2];
extern void func_80167298(void);
extern void func_80130c80(s32 a);
extern void fairyAllEnterRunMode1(void);
extern void fairyAllEnterRunMode2(void);
extern void fairyReset(void);
extern void offscreenEntry(const char *name);
extern void func_800354d8(const char *name, s32 a);
extern void func_80068358(const char *a, const char *b, const char *c, f32 x, f32 y, f32 w, f32 h);
extern void func_800691c0(const char *a, const char *b);
extern void func_80154bf4(void);
extern void func_80069284(const char *a, void (*cb)(void));
extern u16 *func_80068254(const char *a);
extern u8 *func_800352cc(const char *a);
extern void func_80069050(const char *a, f32 x, f32 y);
extern s32 func_8006966c(const char *a);
extern s32 func_8006958c(const char *a);
extern void func_80069334(const char *a, const char *b);
extern void func_80069420(const char *a);
extern void func_800698ac(const char *a);
extern void func_800353c4(const char *a);
extern void func_801560f0(s32 a);
extern s32 animGroupBaseAsync(const char *name, s32 a, s32 b);
extern void marioChgPoseTime(const char *pose, s32 t);
extern void func_80131c5c(void);
extern s32 func_8012c188(f32 *out);
extern s32 func_8012c0f8(f32 *out);
extern void func_80121db4(void);
extern void func_8011f39c(void);
extern s32 pouchCheckPixlSelected(s32 id);
extern f32 animPoseGetLoopTimes(s32 id);
extern s32 func_80131d28(void);
extern s32 func_80151800(void);

void mot_pixl_change(u8 *mp);
void mot_character_change(u8 *mp);
void mot_fire(u8 *mp);
void mot_parasol_guard(u8 *mp);

void mot_pixl_change(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0x368) = *(u32 *)(mp + 0);
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (*(void **)(mp + 0x1c4) == NULL) {
            *(u32 *)(mp + 0) &= ~0x000f0000U;
            *(u32 *)(mp + 0) |= 0x300U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(u32 *)(mp + 0) |= 0x10002400U;
    }

    switch (*(s32 *)(mp + 0x3c)) {
    case 0:
        func_80167298();
        func_80130c80(7);
        fairyAllEnterRunMode1();
        *(s32 *)(mp + 0x3c) = 10;
        break;
    case 10: {
        s32 x, y, w, h;
        func_80147f14(*(s32 *)(mp + 0x1484), *(s32 *)(mp + 0x1488), &x, &y, &w, &h);
        offscreenEntry(lbl_805ae058);
        func_800354d8(lbl_805ae058, 1);
        func_80068358(lbl_805ae05c, lbl_803345e0 + 0x11a, lbl_803345e0 + 0x122, (f32)x, (f32)y, (f32)w, (f32)h);
        func_800691c0(lbl_805ae05c, lbl_805ae058);
        func_80069284(lbl_805ae05c, func_80154bf4);
        *func_80068254(lbl_805ae05c) |= 0x40;
        {
            u8 *off = func_800352cc(lbl_805ae058);
            *(s32 *)(off + 0x40) = 6;
            *(s32 *)(off + 0x44) = 6;
        }
        spsndSFXOn_3D(lbl_803345e0 + 0x126, (Vec3 *)(mp + 0x5c));
        if (*(u8 *)(mp + 0x38) == 2) {
            marioChgPose(lbl_803345e0 + 0x13e);
        } else {
            marioChgPose(lbl_803345e0 + 0x142);
        }
        *(s32 *)(mp + 0x3c) += 1;
        break;
    }
    case 11: {
        s32 x, y, w, h;
        func_80147f14(*(s32 *)(mp + 0x1484), *(s32 *)(mp + 0x1488), &x, &y, &w, &h);
        func_80069050(lbl_805ae05c, (f32)x, (f32)y);
        if (func_8006966c(lbl_805ae05c)) {
            *(u32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120))) |= 0x800U;
            *(u32 *)(mp + 4) &= ~1U;
            *(u32 *)(mp + 0) = ((*(u32 *)(mp + 0) | 0x100U) & ~0x000f0000U) | 0x200U;
            *func_80068254(lbl_805ae05c) &= ~0x40;
            spsndSFXOn_3D(lbl_803345e0 + 0x146, (Vec3 *)(mp + 0x5c));
            *(s32 *)(mp + 0x3c) += 1;
        }
        break;
    }
    case 12:
        if (func_8006958c(lbl_805ae05c)) {
            if (*(s32 *)(mp + 0x1484) != 0) {
                *(u16 *)fairyItemIdToPtr(*(s32 *)(mp + 0x1484)) |= 2;
            }
            *(s32 *)(mp + 0x3c) = 20;
        }
        break;
    case 20:
        fairyReset();
        fairyAllEnterRunMode2();
        func_80130c80(8);
        func_80069334(lbl_805ae05c, lbl_803345e0 + 0x15e);
        func_80069420(lbl_805ae05c);
        spsndSFXOn_3D(lbl_803345e0 + 0x146, (Vec3 *)(mp + 0x5c));
        *(s32 *)(mp + 0x3c) = 30;
        break;
    case 30:
        if (func_8006958c(lbl_805ae05c)) {
            func_800698ac(lbl_805ae05c);
            func_800353c4(lbl_805ae058);
            *(u32 *)(mp + 0) = ((*(u32 *)(mp + 0) & ~0x10000000U) & ~0x100U) & ~0x2600U;
            *(u32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120))) &= ~0x800U;
            marioChgMotSub(0, 1);
        }
        break;
    }
}

void mot_character_change(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0x368) = *(u32 *)(mp + 0);
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (*(void **)(mp + 0x1c4) == NULL) {
            *(u32 *)(mp + 0) &= ~0x000f0000U;
            *(u32 *)(mp + 0) |= 0x300U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(u32 *)(mp + 0) |= 0x10002400U;
    }

    switch (*(s32 *)(mp + 0x3c)) {
    case 0:
        func_80167298();
        func_80130c80(5);
        func_801560f0(4);
        *(s32 *)(mp + 0x3c) = 10;
        break;
    case 10: {
        s32 x, y, w, h;
        ((void (*)(s32 *, s32 *, s32 *, s32 *))func_80147748)(&x, &y, &w, &h);
        offscreenEntry(lbl_805ae050);
        func_800354d8(lbl_805ae050, 1);
        func_80068358(lbl_805ae054, lbl_803345e0 + 0x11a, lbl_803345e0 + 0x122, (f32)x, (f32)y, (f32)w, (f32)h);
        func_800691c0(lbl_805ae054, lbl_805ae050);
        func_80069284(lbl_805ae054, func_80154bf4);
        *func_80068254(lbl_805ae054) |= 0x40;
        {
            u8 *off = func_800352cc(lbl_805ae050);
            *(s32 *)(off + 0x40) = 6;
            *(s32 *)(off + 0x44) = 6;
        }
        spsndSFXOn_3D(lbl_803345e0 + 0x126, (Vec3 *)(mp + 0x5c));
        if (*(u8 *)(mp + 0x38) == 2) {
            marioChgPose(lbl_803345e0 + 0x13e);
        } else {
            marioChgPose(lbl_803345e0 + 0x142);
        }
        *(s32 *)(mp + 0x3c) += 1;
        break;
    }
    case 11: {
        s32 x, y, w, h;
        s32 ch;
        ((void (*)(s32 *, s32 *, s32 *, s32 *))func_80147748)(&x, &y, &w, &h);
        func_80069050(lbl_805ae054, (f32)x, (f32)y);
        ch = *(s32 *)(mp + 0x1480);
        if (lbl_804274d0[ch][0] != NULL && !animGroupBaseAsync(lbl_804274d0[ch][0], 2, 0)) {
            break;
        }
        if (lbl_804274d0[ch][1] != NULL && !animGroupBaseAsync(lbl_804274d0[ch][1], 2, 0)) {
            break;
        }
        if (func_8006966c(lbl_805ae054)) {
            *(u32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120))) |= 0x800U;
            *(u32 *)(mp + 4) &= ~1U;
            *(u32 *)(mp + 0) = ((*(u32 *)(mp + 0) | 0x100U) & ~0x000f0000U) | 0x200U;
            *func_80068254(lbl_805ae054) &= ~0x40;
            spsndSFXOn_3D(lbl_803345e0 + 0x146, (Vec3 *)(mp + 0x5c));
            *(s32 *)(mp + 0x3c) += 1;
        }
        break;
    }
    case 12:
        if (func_8006958c(lbl_805ae054)) {
            *(s32 *)(mp + 0x3c) = 20;
        }
        break;
    case 20: {
        u8 *m;
        const char *sfx;
        *(u32 *)(mp + 8) = (*(u32 *)(mp + 8) | 1U) & ~0x08000000U;
        ((void (*)(s32))_marioChangeCharacter)(*(s32 *)(mp + 0x1480));
        if (*(u8 *)(mp + 0x38) == 2) {
            marioChgPoseTime(lbl_803345e0 + 0x13e, 6);
        } else {
            marioChgPoseTime(lbl_803345e0 + 0x142, 7);
        }
        ((void (*)(u32))func_801472ec)((*(u32 *)(mp + 0x368) >> 10) & 1U);
        if (!(*(u32 *)(mp + 4) & 0x00004000U)) {
            f32 val;
            func_80131c5c();
            if (func_8012c188(&val)) {
                *(f32 *)(mp + 0xc0) = val;
                *(u32 *)(mp + 0) |= 0x80000000U;
            }
        }
        if (!(*(u32 *)(mp + 4) & 0x00004000U)) {
            f32 val;
            ((void (*)(void))func_80131ad4)();
            if (func_8012c0f8(&val)) {
                *(f32 *)(mp + 0xc4) = val;
                *(f32 *)(mp + 0xbc) = val;
                *(u32 *)(mp + 0) |= 0x80000000U;
            }
        }
        func_80130c80(6);
        func_801560f0(5);
        func_80069334(lbl_805ae054, lbl_803345e0 + 0x15e);
        func_80069420(lbl_805ae054);
        spsndSFXOn_3D(lbl_803345e0 + 0x146, (Vec3 *)(mp + 0x5c));
        m = (u8 *)marioGetPtr();
        switch (*(s8 *)(m + 0x38)) {
        case 0: sfx = lbl_803345e0 + 0x162; break;
        case 1: sfx = lbl_803345e0 + 0x178; break;
        case 2: sfx = lbl_803345e0 + 0x18e; break;
        case 3: sfx = lbl_803345e0 + 0x1a4; break;
        }
        spsndSFXOn_3D(sfx, (Vec3 *)(m + 0x5c));
        *(s32 *)(mp + 0x3c) = 30;
        *(u32 *)(mp + 8) &= ~1U;
        break;
    }
    case 30:
        if (func_8006958c(lbl_805ae054)) {
            func_800698ac(lbl_805ae054);
            func_800353c4(lbl_805ae050);
            *(u32 *)(mp + 0) = ((*(u32 *)(mp + 0) & ~0x10000000U) & ~0x100U) & ~0x2600U;
            *(u32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120))) &= ~0x800U;
            if (*(s8 *)(mp + 0x38) != 0 && marioCheck3d() == 1) {
                marioChgMotSub(0x49, 1);
                break;
            }
            func_80121db4();
            func_8011f39c();
            if (*(f32 *)(mp + 0x3e8) < 30.0f) {
                ((void (*)(s32))func_8012b018)(1);
            }
            if (*(u32 *)(mp + 4) & 0x100U) {
                MotVec3 hitPos;
                if (func_801361ac(&hitPos, 0.0f) != NULL) {
                    marioChgMotSub(0, 1);
                } else {
                    ((void (*)(void))func_80113524)();
                    ((void (*)(void))func_80131ee8)();
                    if (!(*(u32 *)(mp + 4) & 0x00004000U)) {
                        f32 val;
                        func_80131c5c();
                        if (func_8012c188(&val)) {
                            *(f32 *)(mp + 0xc0) = val;
                            *(u32 *)(mp + 0) |= 0x80000000U;
                        }
                    }
                }
            } else {
                marioChgMotSub(0, 1);
            }
        }
        break;
    }
}

void mot_fire(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        u32 f4 = *(u32 *)(mp + 4);
        *(u32 *)(mp + 0xc) &= ~1U;
        if ((f4 & 0x00400000U) || (f4 & 0x100U)) {
            *(u32 *)(mp + 4) |= 0x20U;
        } else if (*(void **)(mp + 0x1c4) == NULL && (f4 & 0x00800000U)) {
            *(u32 *)(mp + 4) = f4 | 0x20U;
        } else {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        ((void (*)(void))func_801502bc)();
        *(u32 *)(mp + 4) |= 0x20100000U;
        *(u32 *)(mp + 0) |= 0x80U;
        *(f32 *)(mp + 0x1b4) = *(f32 *)(mp + 0x174);
        *(s32 *)(mp + 0x3c) = 10;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x36c) = -1;
        *(s32 *)(mp + 0x370) = 0;
        *(f32 *)(mp + 0x378) = 0.0f;
        if ((*(u16 *)(mp + 0x2e) == 0x45 || *(u16 *)(mp + 0x2e) == 0x46) && !(*(u32 *)(mp + 4) & 0x00800000U)) {
            *(s32 *)(mp + 0x374) = 1;
        } else {
            *(s32 *)(mp + 0x374) = 0;
        }
        if (!pouchCheckPixlSelected(0xe5)) {
            spsndSFXOn_3D(lbl_803345e0 + 0x234, (Vec3 *)(mp + 0x5c));
        }
    }

    if (*(u32 *)(mp + 4) & 0x100U) {
        func_80148c28(mp, 0, 0);
    } else if (!(*(u32 *)(mp + 4) & 0x00400000U) && *(f32 *)(mp + 0x148)) {
        if (*(void **)(mp + 0x1c4) != NULL) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        func_80148c28(mp, 0, 0);
    }

    if (*(s32 *)(mp + 0x3c) > 12 && *(s32 *)(mp + 0x3c) < 30) {
        *(f32 *)(mp + 0x378) += marioGameGetSpeedScale();
    }

    switch (*(s32 *)(mp + 0x3c)) {
    case 10:
        if (*(s32 *)(mp + 0x374) != 0) {
            marioChgPose(lbl_803345e0 + 0x248);
        } else {
            marioChgPose(lbl_803345e0 + 0x24e);
        }
        *(s32 *)(mp + 0x3c) += 1;
        break;
    case 11:
        if (marioIsAnimFinished()) {
            if (*(s32 *)(mp + 0x374) != 0) {
                marioChgPose(lbl_803345e0 + 0x254);
            } else {
                marioChgPose(lbl_803345e0 + 0x25a);
            }
            *(s32 *)(mp + 0x3c) += 1;
        }
        break;
    case 12:
        if (animPoseGetLoopTimes(*(s32 *)(mp + 0x24c + ((s32 (*)(void))func_80126618)() * 4)) >= 0.5f) {
            if (!func_80131d28()) {
                *(f32 *)(mp + 0x198) = 48.0f;
                if (*(u32 *)(mp + 0) & 0x02000000U) {
                    *(f32 *)(mp + 0x198) = 0.4f * 48.0f;
                }
            }
            ((void (*)(void))func_8014a0f0)();
            {
                u8 *m = (u8 *)marioGetPtr();
                if (*(s32 *)(m + 0x36c) == -1) {
                    const char *sfx = pouchCheckPixlSelected(0xe5) ? (lbl_803345e0 + 0x260) : (lbl_803345e0 + 0x278);
                    *(s32 *)(m + 0x36c) = spsndSFXOn_3D(sfx, (Vec3 *)(m + 0x5c));
                }
            }
            *(s32 *)(mp + 0x3c) += 1;
        }
        break;
    case 13:
        ((void (*)(s32, Vec3 *))spsndSetSfxPlayerPos)(*(s32 *)(mp + 0x36c), (Vec3 *)(mp + 0x5c));
        if (marioIsAnimFinished()) {
            if (*(s32 *)(mp + 0x374) != 0) {
                marioChgPose(lbl_803345e0 + 0x28b);
            } else {
                marioChgPose(lbl_803345e0 + 0x291);
            }
            *(s32 *)(mp + 0x3c) = 20;
            *(f32 *)(mp + 0x44) = 24.0f;
        }
        break;
    case 20:
        ((void (*)(s32, Vec3 *))spsndSetSfxPlayerPos)(*(s32 *)(mp + 0x36c), (Vec3 *)(mp + 0x5c));
        if (*(f32 *)(mp + 0x44) > 0.0f) {
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
        } else if (*(s32 *)(mp + 0x370) != 0 || !func_80151800()) {
            {
                u8 *m = (u8 *)marioGetPtr();
                s32 idx = *(s32 *)(m + 0x154c);
                if (idx >= 0 && *(s8 *)(m + idx * 0x20 + 0x1509) != 0) {
                    void *eff = effNameToPtr((const char *)(m + idx * 0x20 + 0x1509));
                    if (eff != NULL) {
                        ((void (*)(void *))effSoftDelete)(eff);
                    }
                    *(s32 *)(m + 0x154c) = -1;
                }
            }
            {
                u8 *m = (u8 *)marioGetPtr();
                if (*(s32 *)(m + 0x36c) != -1) {
                    ((void (*)(s32, s32))func_8023b38c)(*(s32 *)(m + 0x36c), 1000);
                    *(s32 *)(m + 0x36c) = -1;
                }
            }
            *(s32 *)(mp + 0x3c) = 30;
        }
        break;
    case 30:
        *(f32 *)(mp + 0x198) = ((f32 (*)(void))func_80131c24)();
        if (*(s32 *)(mp + 0x374) != 0) {
            marioChgPose(lbl_803345e0 + 0x297);
        } else {
            marioChgPose(lbl_803345e0 + 0x29d);
        }
        *(s32 *)(mp + 0x3c) += 1;
        break;
    case 31:
        if (marioIsAnimFinished()) {
            u32 f4 = *(u32 *)(mp + 4);
            if (!(f4 & 0x100U)) {
                marioChgMotSub(0, 1);
            } else if (f4 & 0x00400000U) {
                marioChgMotSub(0x46, 1);
            } else if (*(void **)(mp + 0x1c4) != NULL || *(s32 *)(mp + 0x3b0) != 0 || (f4 & 0x00800000U)) {
                marioChgMotSub(0, 1);
            } else {
                ((void (*)(void))func_80113524)();
            }
        }
        break;
    }
}

void mot_parasol_guard(u8 *mp) {
    s32 done = 0;

    if (*(u32 *)(mp + 0xc) & 1U) {
        f32 t = *(f32 *)(mp + 0xcd8);
        f32 x0 = *(f32 *)(mp + 0xce4);
        f32 v0 = *(f32 *)(mp + 0xce8);
        f32 a0 = *(f32 *)(mp + 0xcec);
        f32 j0 = *(f32 *)(mp + 0xcf0);
        f32 y = x0 + 0.1666667f * (t * (6.0f * v0 + 3.0f * a0 + 2.0f * j0)) + 0.5f * (t * (t * (a0 + j0))) + 0.1666667f * (t * (t * (j0 * t)));
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0xd00) = j0;
        *(f32 *)(mp + 0xcfc) = a0 + j0 * t;
        *(f32 *)(mp + 0xcf4) = y;
        *(f32 *)(mp + 0xcf8) = v0 + a0 * t + 0.5f * ((1.0f + t) * (j0 * t));
        if (*(u16 *)(mp + 0x2e) == 0xa && y <= 0.0f && (*(u32 *)(mp + 0) & 0x00010000U)) {
            ((void (*)(void))marioSetFallPara)();
            *(u32 *)(mp + 0) = (*(u32 *)(mp + 0) & ~0x00010000U) | 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
        }
        *(u32 *)(mp + 4) |= 0x20U;
        *(u32 *)(mp + 0) |= 0x80U;
        *(u32 *)(mp + 4) |= 0x20100000U;
        marioChgPose(lbl_803345e0 + 0x1fc);
        *(s32 *)(mp + 0x3c) = 10;
        spsndSFXOn_3D(lbl_803345e0 + 0x200, (Vec3 *)(mp + 0x5c));
        *(s32 *)(mp + 0x368) = 0;
        *(f32 *)(mp + 0x36c) = 60.0f;
    }

    if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
        func_80148c28(mp, 0, 0);
        switch (*(s32 *)(mp + 0x3c)) {
        case 10:
            if (!func_80151800()) {
                marioChgPose(lbl_803345e0 + 0x213);
                *(s32 *)(mp + 0x3c) = 30;
            }
            break;
        case 20:
            if (*(s32 *)(mp + 0x368) == 0) {
                *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
                if (!func_80151800()) {
                    *(s32 *)(mp + 0x368) = 1;
                }
            }
            *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
            if (*(u32 *)(mp + 4) & 0x100U) {
                if (*(f32 *)(mp + 0x36c) > 0.0f) {
                    *(f32 *)(mp + 0x36c) -= marioGameGetSpeedScale();
                }
                if (*(f32 *)(mp + 0x36c) <= 0.0f && !func_80151800()) {
                    *(s32 *)(mp + 0x368) = 1;
                    done = 1;
                }
            }
            if (*(void **)(mp + 0x1c4) != NULL) {
                done = 1;
            }
            if (done) {
                *(u32 *)(mp + 0) |= 0x80U;
                *(f32 *)(mp + 0x50) = 0.0f;
                if (*(s32 *)(mp + 0x368) != 0) {
                    marioChgPose(lbl_803345e0 + 0x213);
                    *(s32 *)(mp + 0x3c) = 30;
                } else {
                    *(s32 *)(mp + 0x3c) = 10;
                }
                *(u32 *)(mp + 4) &= ~0x10000000U;
            }
            break;
        case 30:
            if (marioIsAnimFinished()) {
                u32 f4 = *(u32 *)(mp + 4);
                if (f4 & 0x00400000U) {
                    marioChgMotSub(0x46, 1);
                } else if (*(void **)(mp + 0x1c4) != NULL || *(s32 *)(mp + 0x3b0) != 0) {
                    if (*(f32 *)(mp + 0x148) > 0.0f) {
                        marioChgMotSub(1, 1);
                    } else {
                        marioChgMotSub(0, 1);
                    }
                } else if ((f4 & 0x100U) && !(f4 & 0x00800000U)) {
                    ((void (*)(void))func_80113524)();
                } else if (*(u32 *)(mp + 0) & 0x00010000U) {
                    {
                        u8 *m = (u8 *)marioGetPtr();
                        if (!(*(u32 *)m & 0x10000000U)) {
                            u16 prev = *(u16 *)(m + 0x2c);
                            *(u16 *)(m + 0x2e) = prev;
                            *(u16 *)(m + 0x2c) = 3;
                            *(u32 *)(m + 0xc) &= ~1U;
                            {
                                void (*exitFn)(void) = *(void (**)(void))((u8 *)lbl_80426bb8 + prev * 8 + 4);
                                if (exitFn != NULL) {
                                    exitFn();
                                }
                            }
                        }
                    }
                    if (*(u32 *)(mp + 4) & 0x00800000U) {
                        marioChgPose(lbl_803345e0 + 0x116);
                    } else {
                        marioChgPose(lbl_803345e0 + 0x217);
                    }
                } else {
                    {
                        u8 *m = (u8 *)marioGetPtr();
                        if (!(*(u32 *)m & 0x10000000U)) {
                            u16 prev = *(u16 *)(m + 0x2c);
                            *(u16 *)(m + 0x2e) = prev;
                            *(u16 *)(m + 0x2c) = 10;
                            *(u32 *)(m + 0xc) &= ~1U;
                            {
                                void (*exitFn)(void) = *(void (**)(void))((u8 *)lbl_80426bb8 + prev * 8 + 4);
                                if (exitFn != NULL) {
                                    exitFn();
                                }
                            }
                        }
                    }
                    if (*(u32 *)(mp + 4) & 0x00800000U) {
                        marioChgPose(lbl_803345e0 + 0x116);
                    } else {
                        marioChgPose(lbl_803345e0 + 0x21c);
                    }
                }
            }
            break;
        }
    } else {
        switch (*(s32 *)(mp + 0x3c)) {
        case 10:
            if (!func_80151800()) {
                marioChgPose(lbl_803345e0 + 0x213);
                *(s32 *)(mp + 0x3c) = 30;
            }
            break;
        case 25:
            *(f32 *)(mp + 0x36c) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x36c) <= 0.0f) {
                *(f32 *)(mp + 0x36c) = 0.0f;
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 30:
            if (marioIsAnimFinished()) {
                marioChgMotSub(0x46, 1);
            }
            break;
        }
    }
}



extern void func_80138260(f32 spd, f32 ang);
extern void func_8013672c(void);
extern void func_80131520(void);
extern void func_80131614(void);
extern void func_80131488(void);

static f32 mot29_calc_jump_y(f32 a, f32 b, f32 c, f32 d, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 t4 = t3 * t;
    f32 term1 = (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) * t;
    f32 term2 = (12.0f * b + 12.0f * c + 11.0f * d) * t2;
    f32 term3 = (4.0f * c + 6.0f * d) * t3;
    f32 term4 = d * t4;
    return 0.041666701436042786f * (term1 + term2 + term3 + term4);
}

void mot_29(u8 *mp);
void mot_29(u8 *mp) {
    s32 fallFlag = 0;
    f32 moveSpd;
    f32 prevY;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        memset(mp + 0xcd8, 0, 0x34);
        *(f32 *)(mp + 0x50) = 0.0f;
        marioDropCatch();
        if (*(f32 *)(mp + 0x168)) {
            *(f32 *)(mp + 0x174) = *(f32 *)(mp + 0x188) = *(f32 *)(mp + 0x1b4) = *(f32 *)(mp + 0x16c);
        }
        if (marioCheck3d() == 0) {
            if (*(f32 *)(mp + 0x14e4) != 0.0f) {
                *(f32 *)(mp + 0x178) = angleABf(0.0f, 0.0f, *(f32 *)(mp + 0x14e4), 0.0f);
            }
        } else {
            if (*(f32 *)(mp + 0x14e4) != 0.0f || *(f32 *)(mp + 0x14ec) != 0.0f) {
                *(f32 *)(mp + 0x178) = angleABf(0.0f, 0.0f, *(f32 *)(mp + 0x14e4), *(f32 *)(mp + 0x14ec));
            }
        }
    }

    moveSpd = *(f32 *)(mp + 0x14f0) * marioGameGetSpeedScale();
    if (*(u32 *)mp & 0x00010000U) {
        if (func_801513a4() != 0 && __fabsf(compAngle(*(f32 *)(mp + 0x16c), *(f32 *)(mp + 0x178))) <= 90.0f) {
            moveSpd *= 0.6000000238418579f;
        }
        if (strncmp(*(const char **)(mp + 0x1c), lbl_803345e0 + 0x217, 4) != 0) {
            marioChgPose(lbl_803345e0 + 0x217);
        }
    } else if (func_801513a4() != 0 && __fabsf(compAngle(*(f32 *)(mp + 0x16c), *(f32 *)(mp + 0x178))) <= 90.0f) {
        f32 base = func_80118f80() - *(f32 *)(mp + 0x14f0);
        if (base < 0.20000000298023224f) {
            moveSpd = 0.20000000298023224f;
        } else {
            moveSpd = 1.2999999523162842f * (base / func_80118f80()) + 0.20000000298023224f;
        }
        *(f32 *)(mp + 0x178) = reviseAngle(180.0f + *(f32 *)(mp + 0x178));
        *(f32 *)(mp + 0x14e8) *= -1.0f;
        if (strncmp(*(const char **)(mp + 0x1c), lbl_803345e0 + 0x2ce, 3) != 0) {
            marioChgPose(lbl_803345e0 + 0x2ce);
        }
    } else {
        marioChgPose(lbl_803345e0 + 0x2d2);
    }

    if (!(*(u32 *)mp & 0x00010000U)) {
        if (*(s32 *)(mp + 0x1c4) != 0 && func_801515a4() != 0) {
            f32 a, b, c, d;
            u8 *m;
            marioSetJumpPara();
            a = 0.8500000238418579f * *(f32 *)(mp + 0xce4);
            b = *(f32 *)(mp + 0xce8);
            c = *(f32 *)(mp + 0xcec);
            d = *(f32 *)(mp + 0xcf0);
            m = (u8 *)marioGetPtr();
            if (d > 0.0f) {
                *(f32 *)(m + 0xcf4) = a;
                *(f32 *)(m + 0xce4) = a;
                *(f32 *)(m + 0xcf8) = b;
                *(f32 *)(m + 0xce8) = b;
                *(f32 *)(m + 0xcfc) = c;
                *(f32 *)(m + 0xcec) = c;
                *(f32 *)(m + 0xd00) = d;
                *(f32 *)(m + 0xcf0) = d;
                *(f32 *)(m + 0xcd8) = 0.0f;
                *(f32 *)(m + 0xce0) = 0.0f;
                *(f32 *)(m + 0xd08) = 0.0f;
                *(f32 *)(m + 0xcdc) = func_8014465c(a, b, c, d);
            } else {
                f32 peak = func_801440f4();
                *(f32 *)(m + 0xcf4) = a;
                *(f32 *)(m + 0xce4) = a;
                *(f32 *)(m + 0xcf8) = b;
                *(f32 *)(m + 0xce8) = b;
                *(f32 *)(m + 0xcfc) = c;
                *(f32 *)(m + 0xcec) = c;
                *(f32 *)(m + 0xd00) = d;
                *(f32 *)(m + 0xcf0) = d;
                *(f32 *)(m + 0xcd8) = 0.0f;
                *(f32 *)(m + 0xce0) = 0.0f;
                *(f32 *)(m + 0xd08) = 0.0f;
                *(f32 *)(m + 0xcdc) = func_80144908(a, b, c, d, peak);
                *(f32 *)(m + 0xd04) = peak;
            }
            *(u32 *)mp |= 0x00010000U;
        }
    } else {
        f32 t;
        prevY = *(f32 *)(mp + 0xd08);
        t = *(f32 *)(mp + 0xcd8) + marioGameGetSpeedScale();
        *(f32 *)(mp + 0xcd8) = t;
        if (t >= *(f32 *)(mp + 0xcdc)) {
            *(f32 *)(mp + 0xd08) = mot29_calc_jump_y(
                *(f32 *)(mp + 0xce4), *(f32 *)(mp + 0xce8),
                *(f32 *)(mp + 0xcec), *(f32 *)(mp + 0xcf0),
                *(f32 *)(mp + 0xcdc));
        } else {
            *(f32 *)(mp + 0xd08) = mot29_calc_jump_y(
                *(f32 *)(mp + 0xce4), *(f32 *)(mp + 0xce8),
                *(f32 *)(mp + 0xcec), *(f32 *)(mp + 0xcf0),
                t);
        }
        *(f32 *)(mp + 0xce0) = *(f32 *)(mp + 0xd08) - prevY;
        if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            memset(mp + 0xcd8, 0, 0x34);
        } else {
            f32 delta[3];
            func_8013672c();
            PSVECScale((const Vec3 *)(mp + 0x1370), (Vec3 *)delta, *(f32 *)(mp + 0xce0));
            PSVECAdd((const Vec3 *)(mp + 0x5c), (const Vec3 *)delta, (Vec3 *)(mp + 0x5c));
        }
    }

    func_80131520();
    *(s32 *)(mp + 0x1bc) = 0;
    *(s32 *)(mp + 0x1cc) = 0;
    *(s32 *)(mp + 0x1d0) = 0;
    if (!(*(u32 *)mp & 0x00010000U)) {
        func_80131614();
    }
    func_80131488();
    if (marioCheck3d() == 0) {
        if (*(f32 *)(mp + 0x14e4) != 0.0f) {
            func_80138260(moveSpd, *(f32 *)(mp + 0x178));
        }
    } else if (*(f32 *)(mp + 0x14e4) != 0.0f || *(f32 *)(mp + 0x14ec) != 0.0f) {
        func_80138260(moveSpd, *(f32 *)(mp + 0x178));
    }

    if (!(*(u32 *)mp & 0x00010000U)) {
        f32 dummy[3];
        void *res;
        func_8013672c();
        res = func_801361ac(dummy, moveSpd * *(f32 *)(mp + 0x14e8));
        *(void **)(mp + 0x1c4) = res;
        if (*(f32 *)(mp + 0x14e8) > 0.0f) {
            if (*(s32 *)(mp + 0x1d4) == 0) {
                fallFlag = 1;
            }
        } else if (res == NULL) {
            fallFlag = 1;
        }
        if (fallFlag != 0) {
            *(f32 *)(mp + 0x60) += moveSpd * *(f32 *)(mp + 0x14e8);
        }
    }
}

extern void func_80112b18(void);
extern s32 pouchCheckPixlSelected(s32 id);
extern s32 marioChkKey(void);
extern s32 marioCtrlOnChk(void);
extern void func_8011372c(void);
extern void func_801706dc(s32 a, s32 b);
extern void func_801502b8(void);
extern void marioSetFallPara(void);
extern void func_8013672c(void);

static inline s32 marioJumpChkHover(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (!(*(u32 *)(mp + 4) & 0x100U)) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3a4) != 0) {
        return 0;
    }
    if (*(u32 *)mp & 0x00100000U) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return 0;
    }
    return *(u16 *)(mp + 0x2c) != 0x2b;
}

static inline void marioJumpUpdateStep(f32 *jp) {
    f32 prev = jp[12];
    jp[0] += marioGameGetSpeedScale();
    if (jp[0] >= jp[1]) {
        f32 x = jp[1];
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        jp[12] = (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
    } else {
        f32 x = jp[0];
        f32 a = jp[3], b = jp[4], c = jp[5], d = jp[6];
        jp[12] = (1.0f / 24.0f) * (
            x * (24.0f * a + 12.0f * b + 8.0f * c + 6.0f * d) +
            x * x * (12.0f * b + 12.0f * c + 11.0f * d) +
            x * x * x * (4.0f * c + 6.0f * d) +
            x * x * x * x * d
        );
    }
    jp[2] = jp[12] - prev;
}

static inline void marioJumpResetPara(f32 v0, f32 g, f32 a2, f32 a3) {
    u8 *mp = (u8 *)marioGetPtr();
    if (v0 > 0.0f) {
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = a2;
        *(f32 *)(mp + 0xcec) = a2;
        *(f32 *)(mp + 0xd00) = a3;
        *(f32 *)(mp + 0xcf0) = a3;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_8014465c(v0, g, a2, a3);
    } else {
        f32 term = func_801440f4();
        *(f32 *)(mp + 0xcf4) = v0;
        *(f32 *)(mp + 0xce4) = v0;
        *(f32 *)(mp + 0xcf8) = g;
        *(f32 *)(mp + 0xce8) = g;
        *(f32 *)(mp + 0xcfc) = a2;
        *(f32 *)(mp + 0xcec) = a2;
        *(f32 *)(mp + 0xd00) = a3;
        *(f32 *)(mp + 0xcf0) = a3;
        *(f32 *)(mp + 0xcd8) = 0.0f;
        *(f32 *)(mp + 0xce0) = 0.0f;
        *(f32 *)(mp + 0xd08) = 0.0f;
        *(f32 *)(mp + 0xcdc) = func_80144908(v0, g, a2, a3, term);
        *(f32 *)(mp + 0xd04) = term;
    }
}

void marioJump(void);
void marioJump(void) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 v;
    f32 oldV;
    switch (*(u16 *)(mp + 0x2c)) {
        case 0xe:
            return;
        case 6:
        case 7:
        case 8:
        case 0x21:
        case 0x45:
            func_8013672c();
            return;
    }
    if (*(s32 *)(mp + 0x3c) < 10) {
        return;
    }
    oldV = *(f32 *)(mp + 0xcf4);
    marioJumpUpdateStep((f32 *)(mp + 0xcd8));
    if (*(u16 *)(mp + 0x2c) != 9 &&
        *(f32 *)(mp + 0xcd8) < *(f32 *)(mp + 0xcdc) &&
        *(f32 *)(mp + 0xcd8) >= 4.0f &&
        func_8015157c() == 0 &&
        !(*(u32 *)(mp + 4) & 1U) &&
        !(*(u32 *)(mp + 4) & 0x20000000U)) {
        f32 grav = (*(u32 *)(mp + 4) & 0x100U) ? -0.263f : -0.526f;
        if (*(u32 *)mp & 0x02000000U) {
            grav *= 0.47f;
        }
        {
            f32 x = *(f32 *)(mp + 0xcd8);
            f32 a = *(f32 *)(mp + 0xce4);
            f32 b = *(f32 *)(mp + 0xce8);
            f32 c = *(f32 *)(mp + 0xcec);
            f32 d = *(f32 *)(mp + 0xcf0);
            *(f32 *)(mp + 0xcf4) = a +
                (1.0f / 6.0f) * x * (6.0f * b + 3.0f * c + 2.0f * d) +
                0.5f * x * x * (c + d) +
                (1.0f / 6.0f) * x * x * x * d;
            *(f32 *)(mp + 0xcf8) = b + c * x + 0.5f * (1.0f + x) * (d * x);
            *(f32 *)(mp + 0xcfc) = c + d * x;
            *(f32 *)(mp + 0xd00) = d;
        }
        func_8013672c();
        if (*(s32 *)(mp + 0x1d4) != 0) {
            return;
        }
        PSVECScale((Vec3 *)(mp + 0x1370), &v, *(f32 *)(mp + 0xce0));
        PSVECAdd((Vec3 *)(mp + 0x5c), &v, (Vec3 *)(mp + 0x5c));
        marioJumpResetPara(*(f32 *)(mp + 0xcf4) + grav, *(f32 *)(mp + 0xcf8) + grav, *(f32 *)(mp + 0xcfc), *(f32 *)(mp + 0xd00));
        if (*(f32 *)(mp + 0xce4) < 0.0f) {
            *(f32 *)(mp + 0xcdc) = 0.0f;
        }
        *(u32 *)(mp + 4) |= 1U;
    }
    if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc) ||
        (!(*(u32 *)(mp + 4) & 0x10U) && (*(u32 *)(mp + 4) & 0x100U) && (*(u32 *)(mp + 4) & 0x200U))) {
        if (oldV > 0.0f) {
            *(f32 *)(mp + 0x54) = *(f32 *)(mp + 0x50);
        }
        PSVECScale((Vec3 *)(mp + 0x1370), &v, *(f32 *)(mp + 0xce0));
        PSVECAdd((Vec3 *)(mp + 0x5c), &v, (Vec3 *)(mp + 0x5c));
        func_801502b8();
        marioSetFallPara();
        switch (*(u16 *)(mp + 0x2c)) {
            case 4:
            case 0x1b:
            case 0x1c:
            case 0x24:
            case 0x2b:
            case 0x30:
            case 0x40:
            case 0x41:
                *(u32 *)mp &= ~0x10000U;
                *(u32 *)mp |= 0x20000U;
                *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
                break;
            case 0x2a:
            case 0x4b:
            case 0x4c:
                *(u32 *)mp &= ~0x10000U;
                *(u32 *)mp |= 0x20000U;
                if (*(u32 *)(mp + 4) & 0x100U) {
                    func_80112b18();
                }
                *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
                break;
            default: {
                s32 flag = 0;
                if ((*(u32 *)(mp + 4) & 0x00020000U) &&
                    pouchCheckPixlSelected(0xe0) != 0 &&
                    marioChkKey() != 0 &&
                    marioCtrlOnChk() != 0) {
                    flag = 1;
                }
                if (marioJumpChkHover()) {
                    func_8011372c();
                } else {
                    marioChgMotSub(0xa, 1);
                }
                if (flag != 0) {
                    func_801706dc(0xe0, 0x400);
                }
                *(u32 *)(mp + 4) &= ~0x00020000U;
                break;
            }
        }
    }
    func_8013672c();
    if (*(s32 *)(mp + 0x1d4) == 0) {
        PSVECScale((Vec3 *)(mp + 0x1370), &v, *(f32 *)(mp + 0xce0));
        PSVECAdd((Vec3 *)(mp + 0x5c), &v, (Vec3 *)(mp + 0x5c));
    }
}


typedef struct MarioAccDecTbl {
    f32 acc;
    f32 dec;
} MarioAccDecTbl;

extern MarioAccDecTbl lbl_804275e8[];
extern f32 func_80113cfc(void);
extern f32 func_80119000(void);
extern f32 func_80118fc0(void);

static inline s32 marioChkSlipInline(void) {
    u8 *m = (u8 *)marioGetPtr();
    if (*(u16 *)(m + 0x2c) == 0x45) {
        return 1;
    }
    if ((*(u32 *)(m + 4) & 0x100U) && (*(u32 *)(m + 4) & 0x20U)) {
        return 1;
    }
    return 0;
}

void func_80148c28(void *mp_, s32 mode, s32 airFlag) {
    u8 *mp = (u8 *)mp_;
    s32 step = 0x20;
    s32 maxVal = 0x1e0;
    s32 accelFlag = 0;
    MarioAccDecTbl *tbl = &lbl_804275e8[*(s8 *)(mp + 0x38)];
    f32 angThresh = 50.0f;
    s32 slowFlag = 0;
    s32 turnFlag = 0;

    if ((*(u32 *)(mp + 4) & 0x10000000U) || (airFlag != 0 && !*(f32 *)(mp + 0x168))) {
        if (*(s32 *)(mp + 0x1c0) != 0 && *(f32 *)(mp + 0x50)) {
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(f32 *)(mp + 0x148) = 0.0f;
        }
        return;
    }

    if (*(u32 *)(mp + 0x10) & 2U) {
        mode = 1;
    }

    if (mode == 2) {
        maxVal = 0x5a0;
        step = 0x40;
    } else if (!*(f32 *)(mp + 0x168) && mode > 0 && *(f32 *)(mp + 0x3d0) > 480.0f) {
        step = 0x40;
    }

    if (mode == 1 && *(f32 *)(mp + 0x3d0) > (f32)maxVal) {
        maxVal = 0x5a0;
        step *= 2;
    }

    if (airFlag != 0) {
        if (*(u16 *)(mp + 0x2c) == 9 || (*(u16 *)(mp + 0x2e) == 9 && *(u16 *)(mp + 0x2c) == 0xa)) {
            step /= 2;
        } else {
            step -= step / 4;
        }
        angThresh = 1.0f;
    } else if (*(u16 *)(mp + 0x2c) == 4) {
        slowFlag = 1;
    }

    *(f32 *)(mp + 0x3c8) = *(f32 *)(mp + 0x3c4);
    *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x16c);

    if (*(u32 *)(mp + 4) & 0x20U) {
        step *= tbl->dec;
    } else if (slowFlag == 0) {
        if (mode == 1 && *(f32 *)(mp + 0x3d0) > 480.0f) {
            if (*(f32 *)(mp + 0x168) && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) >= angThresh) {
                step *= 2.0f * tbl->dec;
            } else {
                step *= tbl->dec;
            }
        } else if (*(f32 *)(mp + 0x168) && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) < angThresh) {
            accelFlag = 1;
            step *= tbl->acc;
        } else if (airFlag != 0 && *(f32 *)(mp + 0x168) && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) < 95.0f) {
            if (*(f32 *)(mp + 0x148)) {
                if (*(f32 *)(mp + 0x3d0) < 480.0f && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) < 30.0f) {
                    step *= 0.5f * tbl->acc;
                } else {
                    turnFlag = 1;
                    step *= 0.5f * tbl->acc;
                }
            }
            accelFlag = 1;
        } else if (*(f32 *)(mp + 0x168)) {
            step *= 2.0f * tbl->dec;
            if (airFlag != 0) {
                step *= 0.75f;
            }
        } else {
            step *= tbl->dec;
            if (airFlag != 0) {
                step *= 0.75f;
            }
        }
    } else {
        if (*(f32 *)(mp + 0x168) && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) < 50.0f) {
            step *= 0.5f * tbl->dec;
        } else {
            step *= tbl->dec;
        }
    }

    step *= marioGameGetSpeedScale();

    if (accelFlag != 0) {
        *(f32 *)(mp + 0x3d0) += (f32)step;
        if (*(f32 *)(mp + 0x3d0) > (f32)maxVal) {
            *(f32 *)(mp + 0x3d0) = (f32)maxVal;
        }
        if (turnFlag != 0) {
            *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x3c8);
        }
    } else {
        if (!*(f32 *)(mp + 0x168) && (*(u16 *)(mp + 0x2c) == 9 || *(u16 *)(mp + 0x2e) == 9)) {
            step *= 0.45f;
        }
        if (*(u16 *)(mp + 0x2c) == 0x45) {
            if (!*(f32 *)(mp + 0x168) && *(u16 *)(mp + 0x2c) == 0x45) {
                step *= 0.45f;
            }
        } else if (marioChkSlipInline()) {
            step *= 0.45f;
        }
        if (airFlag != 0 && (s32)*(u8 *)(mp + 0x38) == 2) {
            step *= 0.4f;
        }
        *(f32 *)(mp + 0x3d0) -= (f32)step;
        if (*(f32 *)(mp + 0x3d0) < 0.0f) {
            *(f32 *)(mp + 0x3d0) = 0.0f;
        } else {
            *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x3c8);
        }
    }

    if (*(s32 *)(mp + 0x1c0) != 0 && *(f32 *)(mp + 0x50) && accelFlag != 0) {
        if (__fabsf(compAngle(*(f32 *)(mp + 0x218), *(f32 *)(mp + 0x178))) >= 170.0f) {
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
    }

    if (turnFlag != 0) {
        f32 cur, target;
        if (*(f32 *)(mp + 0x3c8) < 90.0f && *(f32 *)(mp + 0x16c) > 270.0f) {
            cur = *(f32 *)(mp + 0x3c8);
            target = *(f32 *)(mp + 0x16c) - 360.0f;
        } else if (*(f32 *)(mp + 0x3c8) > 270.0f && *(f32 *)(mp + 0x16c) < 90.0f) {
            cur = *(f32 *)(mp + 0x3c8);
            target = 360.0f + *(f32 *)(mp + 0x16c);
        } else {
            cur = *(f32 *)(mp + 0x3c8);
            target = *(f32 *)(mp + 0x16c);
        }
        *(f32 *)(mp + 0x3c4) += 0.05f * (target - cur);
        if (*(f32 *)(mp + 0x3c4) < 0.0f) {
            *(f32 *)(mp + 0x3c4) += 360.0f;
        }
        if (*(f32 *)(mp + 0x3c4) >= 360.0f) {
            *(f32 *)(mp + 0x3c4) -= 360.0f;
        }
    }

    if (*(f32 *)(mp + 0x3d0) > 0.0f) {
        *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x3c4);
    }

    if (marioChkSlipInline()) {
        *(f32 *)(mp + 0x148) = (*(f32 *)(mp + 0x3d0) * func_80113cfc()) / 1440.0f;
    } else if ((*(u16 *)(mp + 0x2c) == 9 || (*(u16 *)(mp + 0x2e) == 9 && *(u16 *)(mp + 0x2c) == 0xa)) && *(f32 *)(mp + 0x15c) > func_80119000()) {
        *(f32 *)(mp + 0x148) = (*(f32 *)(mp + 0x15c) * *(f32 *)(mp + 0x3d0)) / 1440.0f;
        if (*(f32 *)(mp + 0x148) < func_80119000()) {
            *(f32 *)(mp + 0x15c) = func_80119000();
            if (*(f32 *)(mp + 0x148) > func_80118fc0()) {
                f32 a = func_80118fc0();
                f32 b = func_80119000() - a;
                *(f32 *)(mp + 0x3d0) = 1440.0f * ((*(f32 *)(mp + 0x148) - func_80118fc0()) / b) + 480.0f;
                if (*(f32 *)(mp + 0x3d0) > 1440.0f) {
                    *(f32 *)(mp + 0x3d0) = 1440.0f;
                }
            } else {
                *(f32 *)(mp + 0x3d0) = 480.0f * (*(f32 *)(mp + 0x148) / func_80118fc0());
                if (*(f32 *)(mp + 0x3d0) > 480.0f) {
                    *(f32 *)(mp + 0x3d0) = 480.0f;
                }
            }
        }
    } else if ((*(u32 *)mp & 0x30000U) && *(f32 *)(mp + 0x160) > func_80119000()) {
        *(f32 *)(mp + 0x148) = (*(f32 *)(mp + 0x160) * *(f32 *)(mp + 0x3d0)) / 1440.0f;
        if (*(f32 *)(mp + 0x148) < func_80119000()) {
            *(f32 *)(mp + 0x160) = func_80119000();
            *(f32 *)(mp + 0x3d0) = 1440.0f;
        }
    } else if (*(f32 *)(mp + 0x3d0) <= 480.0f) {
        *(f32 *)(mp + 0x148) = (*(f32 *)(mp + 0x3d0) * func_80118f40()) / 480.0f;
    } else {
        f32 a = func_80118f40();
        f32 d = ((*(f32 *)(mp + 0x3d0) - 480.0f) * (func_80118f80() - a)) / 960.0f;
        f32 base = func_80118f40();
        *(f32 *)(mp + 0x148) = base + d;
    }
}

}
