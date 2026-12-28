#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void *gp;
extern u8 lbl_805120e8[];

extern s32 strncmp(const char *s1, const char *s2, u32 n);
extern f32 PSVECDotProduct(const void *a, const void *b);
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);

extern u8 *marioGetPtr(void);
extern f32 func_80153854(void);
extern s32 marioChkKey(void);
extern void effSoftDelete(void *eff);
extern u8 *caseCheckHitObj2(void *hit);
extern u8 *func_801c3bb8(s32 a);
extern s32 func_8014680c(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void *func_800c98d8(s32 dir, void *npc);
extern u32 wpadGetButtonsHeld(s32 chan);
extern u32 wpadGetButtonsPressed(s32 chan);
extern u32 wpadGetButtonsReleased(s32 chan);
extern u32 wpadGetButtonsHeldRepeat(s32 chan);
extern u32 func_802376e4(s32 chan);
extern s32 func_8012b4f8(void);
extern void func_80237710(s32 chan);
extern f64 sqrt(f64 x);
extern s32 abs(s32 x);

extern s32 marioCheck3d(void);
extern s32 marioGetGravity(void);
extern f32 marioGameGetSpeedScale(void);
extern void marioChgMot(s32 mot);
extern u8 *camGetPtr(s32 id);
extern f32 reviseAngle(f32 angle);
extern f32 func_8015051c(f32 angle);
extern void func_80152fec(s32 id);

extern void GXTexModeSync(void);
extern void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
extern void GXSetNumChans(u8 nChans);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);

extern void func_8004f5c8(s32 arg0);
extern void func_8008f2a4(s32 arg0);
extern void func_8002d8a8(s32 arg0);
extern void func_801c37e4(s32 arg0);
extern void func_80074f80(s32 arg0);
extern void func_80063374(s32 arg0);
extern void func_8004f5f0(s32 arg0);
extern void func_8008f324(s32 arg0);
extern void func_8002d914(s32 arg0);
extern void func_801c3848(s32 arg0);
extern void func_80074fe8(s32 arg0);
extern void func_8006339c(s32 arg0);

void func_801501c4(void);
void func_80150250(void);
void func_80150288(f32 val);
void func_801502b8(void);
void func_801502bc(void);
f32 func_80150350(void);
void func_80150478(void);
void func_801504b0(void);
f32 func_801504e8(f32 angle);
f32 func_80150688(f32 angle);
void func_80150ad4(void);
void func_80150b44(f32 a, f32 b, f32 c);
s32 func_80151354(void);
s32 func_801513a4(void);
s32 func_80151524(void);
s32 func_8015157c(void);
s32 func_801515a4(void);
s32 func_801515f4(void);
s32 func_8015161c(void);
s32 func_8015166c(void);
s32 func_80152000(void);
s32 func_80152028(void);
s32 func_80152194(void);
s32 func_801521e4(void);
void func_801521ec(void);
void func_80152218(void);
s32 func_801522c8(void);
s32 func_801522ec(void);
void func_801522f4(void);
void func_80152334(void);
s32 func_80152390(void);
void func_801528d4(void);
void func_80152900(s32 val);
void func_8015293c(void);
void func_80152940(void);
void *func_80152944(s32 id);
void *func_801529c4(s32 id);
void func_8015314c(void);
s32 func_80153364(const void *a, const void *b);
void func_801534e0(void);
void func_801537a0(void);
void func_801537a4(void);
void func_80154bf4(s32 arg0, s32 arg1);

void func_801501c4(void) {
    u8 *mp = marioGetPtr();
    if (strncmp((const char *)((u8 *)gp + 0x44), "sp4", 3) == 0) {
        if (PSVECDotProduct((const void *)(mp + 0x5c), (const void *)(mp + 0x1370)) > -2000.0f) {
            return;
        }
    } else {
        if (*(f32 *)(mp + 0x60) > -2000.0f) {
            return;
        }
    }
    if (*(u16 *)(mp + 0x2c) != 0x19) {
        marioChgMot(0x19);
    }
}

void func_80150250(void) {
    *(f32 *)(marioGetPtr() + 0x248) = 1.0f;
}

void func_80150288(f32 val) {
    u8 *mp = marioGetPtr();
    *(f32 *)(mp + 0x248) = val;
}

void func_801502b8(void) {
}

void func_801502bc(void) {
    u8 *mp = marioGetPtr();
    if (*(f32 *)(mp + 0x180) >= 90.0f && *(f32 *)(mp + 0x180) <= 270.0f) {
        *(f32 *)(mp + 0x174) = func_8015051c(180.0f); *(f32 *)(mp + 0x178) = (f32)(f64)*(f32 *)(mp + 0x174);
        *(f32 *)(mp + 0x180) = 180.0f;
        *(f32 *)(mp + 0x184) = 180.0f;
    } else {
        *(f32 *)(mp + 0x174) = func_8015051c(0.0f); *(f32 *)(mp + 0x178) = (f32)(f64)*(f32 *)(mp + 0x174);
        *(f32 *)(mp + 0x180) = 0.0f;
        *(f32 *)(mp + 0x184) = 0.0f;
    }
}

f32 func_80150350(void) {
    u8 *mp = marioGetPtr();
    return func_8015051c(*(f32 *)(mp + 0x180));
}

void func_80150478(void) {
    u8 *mp = marioGetPtr();
    *(f32 *)(mp + 0x174) = 270.0f;
    *(f32 *)(mp + 0x178) = 270.0f;
    *(f32 *)(mp + 0x180) = 0.0f;
    *(f32 *)(mp + 0x184) = 0.0f;
}

void func_801504b0(void) {
    u8 *mp = marioGetPtr();
    *(f32 *)(mp + 0x174) = 90.0f;
    *(f32 *)(mp + 0x178) = 90.0f;
    *(f32 *)(mp + 0x180) = 180.0f;
    *(f32 *)(mp + 0x184) = 180.0f;
}

f32 func_801504e8(f32 angle) {
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

f32 func_80150688(f32 angle) {
    u8 *mp = marioGetPtr();
    f32 round = ((270.0f - angle) + *(f32 *)(mp + 0x170) >= 0.0f) ? 0.5f : -0.5f;
    angle = (f32)(s32)(1000.0f * ((270.0f - angle) + *(f32 *)(mp + 0x170)) + round) / 1000.0f;
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}

void func_80150ad4(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)mp & 0x10U) {
        f32 scale = marioGameGetSpeedScale();
        *(f32 *)(mp + 0x4c) -= scale;
        if (*(f32 *)(mp + 0x4c) <= 0.0f) {
            *(f32 *)(mp + 0x4c) = 0.0f;
            *(u32 *)mp &= ~0x30U;
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
    }
}

void func_80150b44(f32 a, f32 b, f32 c) {
    u8 *mp = marioGetPtr();
    *(u32 *)mp |= 0x10U;
    *(f32 *)(mp + 0x174) = b;
    *(f32 *)(mp + 0x178) = b;
    *(f32 *)(mp + 0x4c) = a;
    *(f32 *)(mp + 0x148) = c;
    if (*(u16 *)(mp + 0x2c) != 0x12) {
        s32 mot;
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            mot = 0x46;
        } else if (c > *(f32 *)(mp + 0x14c)) {
            mot = 2;
        } else {
            mot = 1;
        }
        if (*(u16 *)(mp + 0x2c) != mot) {
            marioChgMot(mot);
        }
        *(f32 *)(mp + 0x174) = b;
        *(f32 *)(mp + 0x178) = b;
        *(f32 *)(mp + 0x4c) = a;
        *(f32 *)(mp + 0x148) = c;
    }
}

s32 func_80151354(void) {
    u8 *mp = marioGetPtr();
    if (!*(f32 *)(mp + 0x328)) {
        return 0;
    }
    if (*(f32 *)(mp + 0x328) > 0.95f) {
        return 2;
    }
    return 1;
}

s32 func_801513a4(void) {
    u8 *mp = marioGetPtr();
    return *(f32 *)(mp + 0x328) > 0.95f;
}

s32 func_80151524(void) {
    s32 ret = 0;
    if (!marioCheck3d()) {
        u8 *mp = marioGetPtr();
        if (*(s8 *)(mp + 0x317) < -30) {
            ret = 1;
        }
    } else {
        ret = 1;
    }
    return ret;
}

s32 func_8015157c(void) {
    u8 *mp = marioGetPtr();
    return (*(u16 *)(mp + 0x30c) >> 8) & 1;
}

s32 func_801515a4(void) {
    u8 *mp = marioGetPtr();
    s16 v1 = *(s16 *)(mp + 0x320);
    s32 ret = 0;
    s16 v2 = *(s16 *)(mp + 0x31e);
    if (v1 == 2) {
        if (v2 < 0) {
            ret = 1;
        }
        if (v2 >= 3) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_801515f4(void) {
    u8 *mp = marioGetPtr();
    return (*(u16 *)(mp + 0x30c) >> 9) & 1;
}

s32 func_8015161c(void) {
    u8 *mp = marioGetPtr();
    s16 v1 = *(s16 *)(mp + 0x31e);
    s32 ret = 0;
    s16 v2 = *(s16 *)(mp + 0x320);
    if (v1 == 3) {
        if (v2 < 0) {
            ret = 1;
        }
        if (v2 >= 2) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_8015166c(void) {
    u8 *mp = marioGetPtr();
    return (*(u16 *)(mp + 0x30e) >> 8) & 1;
}

s32 func_80152000(void) {
    u8 *mp = marioGetPtr();
    return (*(u16 *)(mp + 0x30c) >> 8) & 1;
}

s32 func_80152028(void) {
    return 0;
}

s32 func_80152194(void) {
    u8 *mp = marioGetPtr();
    s16 v1 = *(s16 *)(mp + 0x320);
    s32 ret = 0;
    s16 v2 = *(s16 *)(mp + 0x31e);
    if (v1 == 2) {
        if (v2 < 0) {
            ret = 1;
        }
        if (v2 >= 3) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_801521e4(void) {
    return 0;
}

void func_801521ec(void) {
    u8 *mp = marioGetPtr();
    *(s16 *)(mp + 0x31e) = -1;
    *(s16 *)(mp + 0x320) = -1;
}

void func_80152218(void) {
    u8 *mp = marioGetPtr();
    if (*(s16 *)(mp + 0x31e) < 0) {
        if (*(u16 *)(mp + 0x30e) & 0x200U) {
            *(s16 *)(mp + 0x31e) = 0;
        }
    } else {
        if (*(s16 *)(mp + 0x31e) < 100) {
            *(s16 *)(mp + 0x31e) += 1;
        }
        if (!(*(u16 *)(mp + 0x30c) & 0x200U)) {
            *(s16 *)(mp + 0x31e) = -1;
        }
    }
    if (*(s16 *)(mp + 0x320) < 0) {
        if (*(u16 *)(mp + 0x30e) & 0x100U) {
            *(s16 *)(mp + 0x320) = 0;
        }
    } else {
        if (*(s16 *)(mp + 0x320) < 100) {
            *(s16 *)(mp + 0x320) += 1;
        }
        if (!(*(u16 *)(mp + 0x30c) & 0x100U)) {
            *(s16 *)(mp + 0x320) = -1;
        }
    }
}

s32 func_801522c8(void) {
    marioGetPtr();
    return 1;
}

s32 func_801522ec(void) {
    return 0;
}

void func_801522f4(void) {
    u8 *mp = marioGetPtr();
    if (!(*(u32 *)(mp + 4) & 0x3000U) && *(u8 *)(mp + 0x31b) >= 140) {
        *(u32 *)(mp + 4) |= 0x1000U;
    }
}

void func_80152334(void) {
    u8 *mp = marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x1000U) {
        if (*(u8 *)(mp + 0x31b) < 140) {
            *(u32 *)(mp + 4) |= 0x2000U;
        }
        if (!(*(u16 *)(mp + 0x30c) & 0x20U)) {
            u8 *mp2 = marioGetPtr();
            *(u32 *)(mp2 + 4) &= ~0x3000U;
        }
    }
}

s32 func_80152390(void) {
    u8 *mp;
    u8 *cam;
    f32 ang;
    if (!marioCheck3d()) {
        return 0;
    }
    mp = marioGetPtr();
    cam = camGetPtr(*(s32 *)(mp + 0x120));
    { f32 cy = *(f32 *)(cam + 0x180); ang = reviseAngle(*(f32 *)(mp + 0x218) - cy); }
    if (ang < 45.0f || ang > 315.0f) {
        if (marioGetGravity() == 1) {
            return 0;
        }
        return 1;
    }
    if (ang < 135.0f) {
        return 2;
    }
    if (ang < 225.0f) {
        return marioGetGravity() == 1;
    }
    return 3;
}

void func_801528d4(void) {
    u8 *mp = marioGetPtr();
    *(u32 *)(mp + 8) &= ~0x80U;
}

void func_80152900(s32 val) {
    u8 *mp = marioGetPtr();
    *(u32 *)(mp + 8) |= 0x80U;
    *(s32 *)(mp + 0x124) = val;
}

void func_8015293c(void) {
}

void func_80152940(void) {
}

void *func_80152944(s32 id) {
    if (!((0 <= id && id < 4) ? 1 : 0)) {
        __assert2("mario_sbr.c", 0x92c, "0 <= id && id < EXT_MAX", "id:%d", id);
    }
    return *(void **)((u8 *)lbl_805120e8 + id * 0x44 + 0xc);
}

void *func_801529c4(s32 id) {
    if (!((0 <= id && id < 4) ? 1 : 0)) {
        __assert2("mario_sbr.c", 0x92c, "0 <= id && id < EXT_MAX", "id:%d", id);
    }
    return *(void **)((u8 *)lbl_805120e8 + id * 0x44 + 8);
}

void func_8015314c(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_80152fec(i);
    }
}

s32 func_80153364(const void *a, const void *b) {
    if (*(const f32 *)((const u8 *)a + 4) > *(const f32 *)((const u8 *)b + 4)) {
        return 1;
    }
    return -(*(const f32 *)((const u8 *)a + 4) < *(const f32 *)((const u8 *)b + 4));
}

void func_801534e0(void) {
    GXSetBlendMode(0, 1, 0, 0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    GXSetZMode(1, 3, 1);
}

void func_801537a0(void) {
    GXTexModeSync();
}

void func_801537a4(void) {
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
}

void func_80154bf4(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        func_8004f5c8(arg0);
        func_8008f2a4(arg0);
        func_8002d8a8(arg0);
        func_801c37e4(arg0);
        func_80074f80(arg0);
        func_80063374(arg0);
    } else {
        func_8004f5f0(arg0);
        func_8008f324(arg0);
        func_8002d914(arg0);
        func_801c3848(arg0);
        func_80074fe8(arg0);
        func_8006339c(arg0);
    }
}


extern u32 hitGetAttr(u8 * hit);
extern u8 * caseCheckHitObj(u8 * hit);
extern f32 func_8016c648(void);

s32 func_801527e0(u8 * hit);
f32 func_80150378(void);

s32 func_801527e0(u8 * hit) {
    u8 * mp = marioGetPtr();
    u32 attr;
    if (hit == NULL) {
        return 0;
    }
    attr = hitGetAttr(hit);
    if (attr & 0x80000000U) {
        u32 flags;
        u8 * mobj = *(u8 **)(hit + 0x100);
        flags = *(u32 *)(mobj + 0);
        if (flags & 0x80U) {
            return 0;
        }
        if (flags & 0x00400000U) {
            return 2;
        }
        if (mobj == NULL ? 0 : (s32)!(*(u32 *)(mobj + 4) & 1U)) {
            return 3;
        }
    } else if (attr & 0x08000000U) {
        u8 * caseObj = caseCheckHitObj(hit);
        if (caseObj != NULL) {
            if (!(*(u32 *)(mp + 4) & 0x4000U)) {
                if (*(u16 *)(caseObj + 0) & 0x40U) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

f32 func_80150378(void) {
    u8 * mp = marioGetPtr();
    if (!marioCheck3d()) {
        if (*(u32 *)(mp + 0) & 0x00100000U) {
            return reviseAngle(180.0f + *(f32 *)(mp + 0x178));
        }
        if (*(u16 *)(mp + 0x2c) == 0x2b) {
            return func_8015051c(180.0f + func_8016c648());
        }
        return func_8015051c(180.0f + *(f32 *)(mp + 0x184));
    } else {
        s32 moving = 1;
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            if (*(f32 *)(mp + 0x1354) == 0.0f && *(f32 *)(mp + 0x135c) == 0.0f) {
                moving = 0;
            }
        } else {
            if (*(f32 *)(mp + 0x148) == 0.0f) {
                moving = 0;
            }
        }
        if (moving) {
            return reviseAngle(180.0f + *(f32 *)(mp + 0x178));
        }
        return reviseAngle(180.0f + *(f32 *)(mp + 0x174));
    }
}


static inline f32 _sbrGetStickY(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 ret;
    if (!marioCheck3d()) {
        switch (*(s32 *)(mp + 0x1360)) {
        case 0: ret = (f32)*(s8 *)(mp + 0x317); break;
        case 1: ret = (f32)-*(s8 *)(mp + 0x317); break;
        case 2: ret = (f32)-*(s8 *)(mp + 0x316); break;
        case 3: ret = (f32)*(s8 *)(mp + 0x316); break;
        }
    } else {
        ret = (f32)*(s8 *)(mp + 0x317);
    }
    return ret;
}

static inline s32 _sbrCheckStickUp(void) {
    if (!marioCheck3d()) {
        return _sbrGetStickY() > 30.0f;
    }
    return 0;
}

s32 func_80151800(void);
s32 func_80151c00(void);

s32 func_80151800(void) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (*(s8 *)(mp + 0x38)) {
    case 0:
        if (*(u16 *)(mp + 0x30c) & 0x800U) {
            return 1;
        }
        break;
    case 1:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    case 2:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    case 3:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_80151c00(void) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (*(s8 *)(mp + 0x38)) {
    case 0:
        if (*(u16 *)(mp + 0x30e) & 0x800U) {
            return 1;
        }
        break;
    case 1:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    case 2:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    case 3:
        if (_sbrCheckStickUp()) {
            return 1;
        }
        break;
    }
    return 0;
}


static inline f32 _sbrWrap360(f32 a) {
    while (a < 0.0f) a += 360.0f;
    while (a >= 360.0f) a -= 360.0f;
    return a;
}

f32 func_80150764(f32 angle, f32 delta);

f32 func_80150764(f32 angle, f32 delta) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 cur;
    if (*(u32 *)mp & 0x00100000U) {
        if (280.0f == *(f32 *)(mp + 0x180) || 460.0f == *(f32 *)(mp + 0x180)) {
            angle = 0.0f;
        } else if (260.0f == *(f32 *)(mp + 0x180) || 440.0f == *(f32 *)(mp + 0x180)) {
            angle = 180.0f;
        } else if (_sbrWrap360(*(f32 *)(mp + 0x180)) >= 180.0f) {
            angle = 0.0f;
        } else {
            angle = 180.0f;
        }
    }
    cur = (f32)(s32)(1000.0f * (270.0f - angle + *(f32 *)(mp + 0x170)) + ((270.0f - angle + *(f32 *)(mp + 0x170) >= 0.0f) ? 0.5f : -0.5f)) / 1000.0f;
    cur = _sbrWrap360(cur);
    if (_sbrWrap360(cur - *(f32 *)(mp + 0x170)) >= 180.0f) {
        delta = -delta;
    }
    return _sbrWrap360(cur + delta);
}


void func_80154378(s32 x, s32 y, s32 w, s32 h, s32 *outX, s32 *outY);
void func_80154378(s32 x, s32 y, s32 w, s32 h, s32 *outX, s32 *outY) {
    u8 *mp = marioGetPtr();
    f32 headOff, fx, fy;
    {
        u8 *m = marioGetPtr();
        headOff = 8.0f * *(f32 *)(m + 0xc0);
        if (*(u32 *)(m + 0) & 0x02000000U) {
            headOff = 0.4f * headOff;
        }
    }
    switch (*(s32 *)(mp + 0x1360)) {
    case 0:
        fx = (f32)x - 0.5f * (f32)w;
        fy = (f32)y - ((f32)h - headOff);
        break;
    case 1:
        fx = (f32)x - 0.5f * (f32)w;
        fy = (f32)y - headOff;
        break;
    case 2:
        if (!marioCheck3d()) {
            fx = (f32)x - headOff;
            fy = (f32)y - 0.5f * (f32)h;
        } else {
            fx = (f32)x - 0.5f * (f32)w;
            fy = (f32)y - 0.5f * (f32)h;
        }
        break;
    case 3:
        if (!marioCheck3d()) {
            fx = (f32)x - ((f32)w - headOff);
            fy = (f32)y - 0.5f * (f32)h;
        } else {
            fx = (f32)x - 0.5f * (f32)w;
            fy = (f32)y - 0.5f * (f32)h;
        }
        break;
    }
    {
        f32 extra = func_80153854();
        if (*(u32 *)(mp + 0) & 0x02000000U) {
            extra = 0.4f * extra + 2.0f * *(f32 *)(mp + 0xbc);
        }
        fx += extra;
    }
    *outX = (s32)fx;
    *outY = (s32)fy;
}

static inline void marioClearInteractBubble(void) {
    u8 *m = marioGetPtr();
    if (*(u32 *)(m + 8) & 0x02000000U) {
        *(u32 *)(m + 8) &= ~0x02000000U;
        effSoftDelete(*(void **)(m + 0x32c));
        *(void **)(m + 0x32c) = NULL;
        *(void **)(m + 0x330) = NULL;
        *(s32 *)(m + 0x334) = -1;
    }
}

static inline s32 marioChkHitObjInteract(void *hit) {
    u8 *m = marioGetPtr();
    if (hit == NULL) {
        return 0;
    }
    if (hitGetAttr((u8 *)hit) & 0x08000000U) {
        u8 *c = caseCheckHitObj2(hit);
        if (c != NULL) {
            if (!(*(u32 *)(m + 4) & 0x4000U) && (*(u16 *)(c + 0) & 0x40U)) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

static inline s32 marioChkInteractTarget(void) {
    u8 *m = marioGetPtr();
    s32 r;
    r = func_801527e0(*(u8 **)(m + 0x1bc));
    if (r != 0) return r;
    r = marioChkHitObjInteract(*(void **)(m + 0x1c4));
    if (r != 0) return r;
    r = func_801527e0(*(u8 **)(m + 0x1f8));
    if (r != 0) return r;
    r = func_801527e0(*(u8 **)(m + 0x1f4));
    return r;
}

void func_80152454(void);
void func_80152454(void) {
    u8 *mp = marioGetPtr();
    u8 *npc;
    s32 dir;
    s32 show = 0;
    if (!marioChkKey()) {
        marioClearInteractBubble();
        return;
    }
    {
        s32 r = marioChkInteractTarget();
        if (r != 0 && (u32)(r - 1) <= 1U) {
            dir = func_80152390();
            show = 1;
        }
    }
    npc = func_801c3bb8(*(s32 *)(mp + 0x18));
    if (npc != NULL && func_8014680c()) {
        if (!marioCheck3d()) {
            dir = 0;
        } else {
            u8 *m = marioGetPtr();
            f32 camRot = *(f32 *)(camGetPtr(*(s32 *)(m + 0x120)) + 0x180);
            f32 ang = reviseAngle(angleABf(*(f32 *)(m + 0x5c), *(f32 *)(m + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8)) - camRot);
            if (ang < 45.0f || ang > 315.0f) {
                dir = 0;
            } else if (ang < 135.0f) {
                dir = 3;
            } else if (ang < 225.0f) {
                dir = 1;
            } else {
                dir = 2;
            }
        }
        show = 1;
        if (*(u8 **)(mp + 0x330) != npc || *(s32 *)(mp + 0x334) != dir) {
            marioClearInteractBubble();
        }
    } else {
        npc = NULL;
        if (*(void **)(mp + 0x330) != NULL) {
            marioClearInteractBubble();
        }
    }
    if (*(f32 *)(mp + 0x50) || *(s32 *)(mp + 0x3b0) != 0 ||
        (*(u16 *)(mp + 0x2c) != 0 && *(u16 *)(mp + 0x2c) != 1 && *(u16 *)(mp + 0x2c) != 2 && *(u16 *)(mp + 0x2c) != 0x46 && *(u16 *)(mp + 0x2c) != 0x12)) {
        show = 0;
    }
    if (show) {
        u8 *m = marioGetPtr();
        if (!(*(u32 *)(m + 8) & 0x02000000U)) {
            *(u32 *)(m + 8) |= 0x02000000U;
            *(void **)(m + 0x32c) = func_800c98d8(dir, npc);
            *(u8 **)(m + 0x330) = npc;
            *(s32 *)(m + 0x334) = dir;
            if (!marioCheck3d()) {
                *(s32 *)(*(u8 **)(*(u8 **)(m + 0x32c) + 0xc) + 0x20) = 7;
            }
        }
    } else {
        marioClearInteractBubble();
    }
}

void func_80150c1c(void);
void func_80150c1c(void) {
    u8 *mp = marioGetPtr();
    u32 held = wpadGetButtonsHeld(0);
    u32 pressed = wpadGetButtonsPressed(0);
    u32 released = wpadGetButtonsReleased(0);
    u32 repeat = wpadGetButtonsHeldRepeat(0);
    u32 unkBtn = func_802376e4(0);
    u32 mask;
    if (!func_8012b4f8() && !(*(u32 *)(mp + 0x10) & 0x10U)) {
        if ((held & 0xcU) == 8U) {
            *(s8 *)(mp + 0x316) = -0x7f;
        } else if ((held & 0xcU) == 4U) {
            *(s8 *)(mp + 0x316) = 0x7f;
        } else {
            *(s8 *)(mp + 0x316) = 0;
        }
        if ((held & 3U) == 2U) {
            *(s8 *)(mp + 0x317) = -0x7f;
        } else if ((held & 3U) == 1U) {
            *(s8 *)(mp + 0x317) = 0x7f;
        } else {
            *(s8 *)(mp + 0x317) = 0;
        }
        *(u16 *)(mp + 0x322) = (u16)(pressed & 0xfU);
        *(u16 *)(mp + 0x324) = (u16)(held & 0xfU);
    } else {
        if ((held & 0xcU) == 8U) {
            *(s8 *)(mp + 0x316) = 0x7f;
        } else if ((held & 0xcU) == 4U) {
            *(s8 *)(mp + 0x316) = -0x7f;
        } else {
            *(s8 *)(mp + 0x316) = 0;
        }
        if ((held & 3U) == 2U) {
            *(s8 *)(mp + 0x317) = 0x7f;
        } else if ((held & 3U) == 1U) {
            *(s8 *)(mp + 0x317) = -0x7f;
        } else {
            *(s8 *)(mp + 0x317) = 0;
        }
        *(u16 *)(mp + 0x322) = 0;
        if (pressed & 8U) *(u16 *)(mp + 0x322) |= 4U;
        if (pressed & 4U) *(u16 *)(mp + 0x322) |= 8U;
        if (pressed & 1U) *(u16 *)(mp + 0x322) |= 2U;
        if (pressed & 2U) *(u16 *)(mp + 0x322) |= 1U;
        *(u16 *)(mp + 0x324) = 0;
        if (held & 8U) *(u16 *)(mp + 0x324) |= 4U;
        if (held & 4U) *(u16 *)(mp + 0x324) |= 8U;
        if (held & 1U) *(u16 *)(mp + 0x324) |= 2U;
        if (held & 2U) *(u16 *)(mp + 0x324) |= 1U;
    }
    *(s8 *)(mp + 0x318) = 0;
    *(s8 *)(mp + 0x319) = 0;
    *(s8 *)(mp + 0x31a) = 0;
    *(s8 *)(mp + 0x31b) = 0;
    *(s8 *)(mp + 0x31c) = 0;
    *(s8 *)(mp + 0x31d) = 0;
    mask = 0xffffffffU;
    if (*(u32 *)(mp + 0x358) != 0) {
        mask = *(u32 *)(mp + 0x358);
    }
    *(u16 *)(mp + 0x30c) = (u16)(held & mask);
    *(u16 *)(mp + 0x30e) = (u16)(pressed & mask);
    *(u16 *)(mp + 0x310) = (u16)(repeat & mask);
    *(u16 *)(mp + 0x312) = (u16)(released & mask);
    *(u16 *)(mp + 0x314) = (u16)(unkBtn & mask);
    if (!(*(u32 *)(mp + 0) & 0xaU)) {
        if (*(u32 *)(mp + 0xc) & 0x08000000U) {
            *(s8 *)(mp + 0x316) = 0;
            *(s8 *)(mp + 0x317) = 0;
            *(u16 *)(mp + 0x322) &= ~0xfU;
            *(u16 *)(mp + 0x324) &= ~0xfU;
        }
        if (*(u32 *)(mp + 0xc) & 0x04000000U) {
            *(s8 *)(mp + 0x318) = 0;
            *(s8 *)(mp + 0x319) = 0;
            *(u16 *)(mp + 0x322) &= ~0xf00U;
            *(u16 *)(mp + 0x324) &= ~0xf00U;
        }
        if (*(u32 *)(mp + 0xc) & 0x02000000U) {
            *(s8 *)(mp + 0x31a) = 0;
            *(s8 *)(mp + 0x31b) = 0;
        }
        if (*(u32 *)(mp + 0xc) & 0x01000000U) {
            *(s8 *)(mp + 0x31c) = 0;
            *(s8 *)(mp + 0x31d) = 0;
        }
    }
    if ((*(u32 *)(mp + 0) & 0xaU) || !marioChkKey()) {
        *(s8 *)(mp + 0x316) = 0;
        *(s8 *)(mp + 0x317) = 0;
        *(s8 *)(mp + 0x318) = 0;
        *(s8 *)(mp + 0x319) = 0;
        *(s8 *)(mp + 0x31a) = 0;
        *(s8 *)(mp + 0x31b) = 0;
        *(s8 *)(mp + 0x31c) = 0;
        *(s8 *)(mp + 0x31d) = 0;
        *(u16 *)(mp + 0x322) = 0;
        *(u16 *)(mp + 0x324) = 0;
        if (*(u32 *)(mp + 0x358) == 0) {
            *(u16 *)(mp + 0x30c) = 0;
            *(u16 *)(mp + 0x30e) = 0;
            *(u16 *)(mp + 0x310) = 0;
            *(u16 *)(mp + 0x312) = 0;
            *(u16 *)(mp + 0x314) = 0;
            func_80237710(0);
        }
    }
    if (*(s8 *)(mp + 0x316) == 0 && *(s8 *)(mp + 0x317) == 0) {
        *(f32 *)(mp + 0x328) = 0.0f;
    } else {
        s32 sy = *(s8 *)(mp + 0x317);
        s32 sx = *(s8 *)(mp + 0x316);
        f32 ay, ax;
        ax = (f32)(sx < 0 ? -sx : sx);
        ay = (f32)(sy < 0 ? -sy : sy);
        {
            f32 mag = (f32)sqrt((f32)(sx * sx + sy * sy));
            f32 norm = mag / (f32)sqrt(ax * ax + ay * ay);
            *(f32 *)(mp + 0x328) = norm;
            *(f32 *)(mp + 0x328) = (f32)(s32)(100.0f * norm + 0.5f) / 100.0f;
        }
    }
}


extern s32 camUnusedCheck(void);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
void func_801510a4(f32 *angleOut, f32 *distOut);
f32 func_8015122c(void);
s32 func_801513d8(void);

void func_801510a4(f32 *angleOut, f32 *distOut) {
    u8 * mp = marioGetPtr();
    f32 d;
    f32 ang;

    if (*(u32 *)mp & 0x10U) {
        *angleOut = *(f32 *)(mp + 0x178);
        *distOut = *(f32 *)(mp + 0x148);
        return;
    }
    if (camUnusedCheck()) {
        *distOut = 0.0f;
        return;
    }
    d = distABf(0.0f, 0.0f, (f32)*(s8 *)(mp + 0x316), (f32)*(s8 *)(mp + 0x317));
    if (d >= 70.0f) {
        d = 70.0f;
    }
    ang = angleABf(0.0f, 0.0f, (f32)*(s8 *)(mp + 0x316), (f32)*(s8 *)(mp + 0x317));
    if (d) {
        ang += *(f32 *)(mp + 0x170);
        while (ang < 0.0f) {
            ang += 360.0f;
        }
        while (ang >= 360.0f) {
            ang -= 360.0f;
        }
    } else {
        ang = *(f32 *)(mp + 0x174);
    }
    *angleOut = ang;
    *distOut = d;
}

f32 func_8015122c(void) {
    u8 * mp = marioGetPtr();
    f32 ret;

    if (!marioCheck3d()) {
        switch (*(s32 *)(mp + 0x1360)) {
            case 0:
                ret = (f32)*(s8 *)(mp + 0x317);
                break;
            case 1:
                ret = (f32)(-(s32)*(s8 *)(mp + 0x317));
                break;
            case 2:
                ret = (f32)(-(s32)*(s8 *)(mp + 0x316));
                break;
            case 3:
                ret = (f32)*(s8 *)(mp + 0x316);
                break;
        }
    } else {
        ret = (f32)*(s8 *)(mp + 0x317);
    }
    return ret;
}

s32 func_801513d8(void) {
    if (!marioCheck3d()) {
        return func_8015122c() > 30.0f;
    }
    return 0;
}

f32 func_80150964(f32 a, f32 b);
s32 func_80151694(void);
s32 func_80152030(void);

f32 func_80150964(f32 a, f32 b) {
    u8 * mp = marioGetPtr();
    f32 roundOff = ((270.0f - a) + *(f32 *)(mp + 0x170) >= 0.0f) ? 0.5f : -0.5f;
    f32 diff;

    a = (f32)(s32)(1000.0f * ((270.0f - a) + *(f32 *)(mp + 0x170)) + roundOff) / 1000.0f;
    while (a < 0.0f) {
        a += 360.0f;
    }
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    diff = a - *(f32 *)(mp + 0x170);
    while (diff < 0.0f) {
        diff += 360.0f;
    }
    while (diff >= 360.0f) {
        diff -= 360.0f;
    }
    if (diff >= 180.0f) {
        b = -b;
    }
    a += b;
    while (a < 0.0f) {
        a += 360.0f;
    }
    while (a >= 360.0f) {
        a -= 360.0f;
    }
    return a;
}

s32 func_80151694(void) {
    u8 ch = *(u8 *)(marioGetPtr() + 0x38);
    if ((u8)(ch - 1) <= 2) {
        return 0;
    }
    return func_801513d8();
}

s32 func_80152030(void) {
    marioGetPtr();
    if (func_801513d8()) {
        return 1;
    }
    return 0;
}


f32 func_8015051c(f32 ang);

f32 func_8015051c(f32 ang) {
    u8 *mp = marioGetPtr();
    f32 roundOff;
    f32 res;

    if (*(u32 *)mp & 0x00100000U) {
        f32 d;
        if (280.0f == *(f32 *)(mp + 0x180) || 460.0f == *(f32 *)(mp + 0x180)) {
            ang = 0.0f;
        } else if (260.0f == *(f32 *)(mp + 0x180) || 440.0f == *(f32 *)(mp + 0x180)) {
            ang = 180.0f;
        } else {
            d = *(f32 *)(mp + 0x180);
            while (d < 0.0f) {
                d += 360.0f;
            }
            while (d >= 360.0f) {
                d -= 360.0f;
            }
            ang = 180.0f;
            if (d >= 180.0f) {
                ang = 0.0f;
            }
        }
    }

    if (270.0f - ang + *(f32 *)(mp + 0x170) >= 0.0f) {
        roundOff = 0.5f;
    } else {
        roundOff = -0.5f;
    }

    res = (f32)(s32)(1000.0f * (270.0f - ang + *(f32 *)(mp + 0x170)) + roundOff) / 1000.0f;
    while (res < 0.0f) {
        res += 360.0f;
    }
    while (res >= 360.0f) {
        res -= 360.0f;
    }
    return res;
}


typedef struct SbrCharSize { f32 w, h; } SbrCharSize;
extern SbrCharSize lbl_80427680[];
extern u8 *camGetPtr(s32 id);
extern s32 camCheck3d(s32 id);
extern s32 marioCheck3d(void);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 (*a)[4], const f32 (*b)[4], f32 (*ab)[4]);
extern void PSMTXMultVec(const f32 (*m)[4], const void *src, void *dst);
extern f64 fmod(f64 x, f64 y);

typedef struct SbrVec3 {
    f32 x, y, z;
} SbrVec3;

extern void marioGetScreenPos(SbrVec3 pos, f32 *x, f32 *y, f32 *z);
void func_80153f4c(s32 *outX, s32 *outY, s32 *outW, s32 *outH);

void func_80153f4c(s32 *outX, s32 *outY, s32 *outW, s32 *outH) {
    u8 *mp = (u8 *)marioGetPtr();
    s8 ch = *(s8 *)(mp + 0x38);
    f32 h, w;
    u8 *cam;
    f32 camScale;
    f32 extraH;
    f32 sx, sy, sz;
    SbrVec3 pos;
    f32 m[3][4];
    f32 sMtx[3][4];
    f32 tMtx[3][4];
    SbrVec3 pts[4];
    f32 minX, maxX, minY, maxY;
    s32 i;

    w = *(f32 *)(mp + 0xbc) * lbl_80427680[ch].w;
    h = *(f32 *)(mp + 0xc0) * lbl_80427680[ch].h;
    cam = camGetPtr(5);
    camScale = (camCheck3d(5) ? 315.8f : 660.0f) / *(f32 *)(cam + 0x184);

    w *= camScale;
    h *= camScale;
    {
        u8 *m2 = (u8 *)marioGetPtr();
        extraH = 8.0f * *(f32 *)(m2 + 0xc0);
        if (*(u32 *)m2 & 0x02000000U) {
            extraH = 0.4f * extraH;
        }
    }
    pos.x = *(f32 *)(mp + 0x1318);
    pos.y = *(f32 *)(mp + 0x1328);
    pos.z = *(f32 *)(mp + 0x1338);
    marioGetScreenPos(pos, &sx, &sy, &sz);

    pts[0].x = 0.5f * -w; pts[0].y = -h;   pts[0].z = 0.0f;
    pts[1].x = 0.5f * w;  pts[1].y = -h;   pts[1].z = 0.0f;
    pts[2].x = 0.5f * w;  pts[2].y = 0.0f; pts[2].z = 0.0f;
    pts[3].x = 0.5f * -w; pts[3].y = 0.0f; pts[3].z = 0.0f;

    m[0][0] = *(f32 *)(mp + 0x1364); m[1][0] = *(f32 *)(mp + 0x1368); m[2][0] = *(f32 *)(mp + 0x136c);
    m[0][1] = *(f32 *)(mp + 0x1370); m[1][1] = *(f32 *)(mp + 0x1374); m[2][1] = *(f32 *)(mp + 0x1378);
    m[0][2] = *(f32 *)(mp + 0x137c); m[1][2] = *(f32 *)(mp + 0x1380); m[2][2] = *(f32 *)(mp + 0x1384);
    m[0][3] = 0.0f;                  m[1][3] = 0.0f;                  m[2][3] = 0.0f;

    PSMTXScale(sMtx, -1.0f, 1.0f, 1.0f);
    PSMTXConcat(sMtx, m, m);
    PSMTXTrans(tMtx, sx, sy, 0.0f);
    PSMTXConcat(tMtx, m, m);

    PSMTXMultVec(m, &pts[0], &pts[0]);
    PSMTXMultVec(m, &pts[1], &pts[1]);
    PSMTXMultVec(m, &pts[2], &pts[2]);
    PSMTXMultVec(m, &pts[3], &pts[3]);

    maxX = minX = pts[0].x;
    maxY = minY = pts[0].y;
    for (i = 1; i < 4; i++) {
        if (pts[i].x < minX) minX = pts[i].x;
        if (pts[i].x > maxX) maxX = pts[i].x;
        if (pts[i].y < minY) minY = pts[i].y;
        if (pts[i].y > maxY) maxY = pts[i].y;
    }

    if (!marioCheck3d()) {
        w = maxX - minX;
        extraH += maxY - minY;
    } else {
        w = maxX - minX;
        extraH += maxY - minY;
        minX = sx - 0.5f * w;
    }

    w += 2.0f;
    extraH += 2.0f;
    minX -= (f32)fmod(minX, 4.0);
    minY -= (f32)fmod(minY, 4.0);
    w -= (f32)fmod(w, 4.0);
    extraH -= (f32)fmod(extraH, 4.0);

    *outX = (s32)minX;
    *outY = (s32)minY;
    *outW = (s32)w;
    *outH = (s32)extraH;
}


extern const char lbl_80334be0[];
extern s32 strcmp(const char *, const char *);
extern void GXInvalidateTexAll(void);
extern s32 GXGetTexObjFmt(void *obj);
extern u16 GXGetTexObjHeight(void *obj);
extern u16 GXGetTexObjWidth(void *obj);
extern u32 GXGetTexBufferSize(u16 w, u16 h, s32 fmt, u8 mip, u8 maxLod);
extern void GXInitTexPreLoadRegion(void *reg, u32 tmemEven, u32 sizeEven, u32 tmemOdd, u32 sizeOdd);
extern void *smartTexObj(void *obj, void *sh);
extern void GXPreLoadEntireTexture(void *obj, void *reg);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 post);
extern void __memFree(s32 heap, void *ptr);
extern void smartFree(void *ptr);
extern void *memset(void *dst, s32 val, u32 size);

void func_80153628(s32 idx);
void func_80153628(s32 idx) {
    s32 fmt;
    u8 *entry;
    u8 *tex;
    s32 i;
    u32 offset;

    if (!((idx >= 0 && idx < 4) ? 1 : 0)) {
        __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, idx);
    }
    entry = lbl_805120e8 + idx * 0x44;
    tex = *(u8 **)(entry + 0x14);
    offset = 0;
    GXInvalidateTexAll();
    for (i = 0; i < *(s32 *)(entry + 0x10); i++, tex += 0x34) {
        fmt = GXGetTexObjFmt(tex + 4);
        u16 h = GXGetTexObjHeight(tex + 4);
        u16 w = GXGetTexObjWidth(tex + 4);
        u32 nextOff;
        u32 size;
        size = GXGetTexBufferSize(w, h, fmt, 0, 0);
        nextOff = offset + size;
        if (nextOff >= 0x100000U) {
            __assert2(lbl_80334be0 + 4, 0xada, lbl_80334be0 + 0xbb, lbl_80334be0 + 0xd7);
        }
        if (offset < 0x80000U && nextOff >= 0x80000U) {
            offset = 0x80000U;
        }
        GXInitTexPreLoadRegion(tex + 0x24, offset, size, 0, 0);
        GXPreLoadEntireTexture(smartTexObj(tex + 4, *(void **)tex), tex + 0x24);
        offset += size;
    }
    *(u32 *)(entry + 0x3c) = offset;
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
}

void func_80152fec(s32 idx);
void func_80152fec(s32 idx) {
    u8 *entry;
    if (!((idx >= 0 && idx < 4) ? 1 : 0)) {
        __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, idx);
    }
    entry = lbl_805120e8 + idx * 0x44;
    if (*(void **)(entry + 0xc) != NULL) {
        __memFree(3, *(void **)(entry + 0xc));
    }
    if (*(void **)(entry + 0x14) != NULL) {
        s32 off;
        s32 i;
        for (i = 0, off = 0; i < *(s32 *)(entry + 0x10); off += 0x34, i++) {
            void *sh = *(void **)(*(u8 **)(entry + 0x14) + off);
            if (sh != NULL) {
                smartFree(sh);
            }
        }
        __memFree(3, *(void **)(entry + 0x14));
    }
    if (*(void **)(entry + 0x18) != NULL) {
        __memFree(3, *(void **)(entry + 0x18));
    }
    if (*(void **)(entry + 0x1c) != NULL) {
        __memFree(3, *(void **)(entry + 0x1c));
    }
    if (*(void **)(entry + 0x2c) != NULL) {
        __memFree(3, *(void **)(entry + 0x2c));
    }
    if (*(void **)(entry + 0x24) != NULL) {
        __memFree(3, *(void **)(entry + 0x24));
    }
    if (*(void **)(entry + 0x28) != NULL) {
        __memFree(3, *(void **)(entry + 0x28));
    }
    memset(entry, 0, 0x44);
}

extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 fmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetArray(s32 attr, void *base, u8 stride);
extern void GXSetCullMode(s32 mode);

void func_80153538(s32 idx);
void func_80153538(s32 idx) {
    u8 *entry;
    if (((idx >= 0 && idx < 4) ? 1 : 0) == 0) {
        __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, idx);
    }
    entry = lbl_805120e8 + idx * 0x44;
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetArray(9, *(void **)(entry + 0x1c), 0xc);
    GXSetVtxDesc(0xd, 3);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    GXSetArray(0xd, *(void **)(entry + 0x20), 8);
    GXSetCullMode(0);
}


extern void GXLoadTexObjPreLoaded(void *, void *, s32);
extern u8 *camGetCurPtr(void);
extern void GXLoadPosMtxImm(void *, u32);
extern void GXSetCurrentMtx(u32);
extern void GXSetZScaleOffset(f32, f32);
extern void GXCallDisplayList(void *, u32);
void func_8015338c(s32 idx, s32 partIdx);

void func_8015338c(s32 idx, s32 partIdx) {
    u8 *slot;
    u8 *part;
    s32 texIdx;
    f32 mtx[3][4];
    if (!((idx >= 0 && idx < 4) ? 1 : 0)) {
        __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, idx);
    }
    slot = lbl_805120e8 + idx * 0x44;
    part = *(u8 **)(slot + 0xc) + partIdx * 0x10;
    texIdx = *(s32 *)(part + 8);
    if (*(s32 *)(slot + 0x38) != texIdx) {
        u8 *tex = *(u8 **)(slot + 0x14) + texIdx * 0x34;
        GXLoadTexObjPreLoaded(smartTexObj(tex + 4, *(void **)tex), tex + 0x24, 0);
        *(s32 *)(slot + 0x38) = texIdx;
    }
    PSMTXConcat((f32 (*)[4])(camGetCurPtr() + 0x54), (f32 (*)[4])*(void **)(part + 4), mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (*(u32 *)part & 1U) {
        GXSetZScaleOffset(0.1f, 0.0f);
    }
    GXCallDisplayList(*(u8 **)(slot + 0x24) + (*(s32 *)(part + 8) << 7), (*(u32 **)(slot + 0x28))[*(s32 *)(part + 8)]);
    if (*(u32 *)part & 1U) {
        GXSetZScaleOffset(1.0f, 0.0f);
    }
}


extern void *__memAlloc(s32, u32);
extern void DCInvalidateRange(void *, u32);
extern void dispEntry(s32, s32, f32, void *, void *);
extern void func_80152cac(s32 unused, u8 * work);
extern u8 lbl_80427660[];
s32 func_80152a44(s32 maxParts, void *texTbl, void (*initCb)(s32), void *cb1, void *cb2);

s32 func_80152a44(s32 maxParts, void *texTbl, void (*initCb)(s32), void *cb1, void *cb2) {
    u8 *slot = 0;
    s32 i, nTex, j;
    u8 *p;
    for (i = 0; i < 4; i++) {
        if (!((i >= 0 && i < 4) ? 1 : 0)) {
            __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, i);
        }
        slot = lbl_805120e8 + i * 0x44;
        if (slot[0] == 0) {
            break;
        }
    }
    if (i >= 4) {
        __assert2(lbl_80334be0 + 4, 0x96c, lbl_80334be0 + 0x2e, lbl_80334be0 + 0x3a);
    }
    p = (u8 *)texTbl;
    nTex = 0;
    while (*(s32 *)p != 0) {
        p += 0xc;
        nTex++;
    }
    *(s32 *)(slot + 4) = 0;
    *(void **)(slot + 0xc) = __memAlloc(3, (u32)(maxParts * 0x10));
    *(s32 *)(slot + 8) = maxParts;
    *(void **)(slot + 0x14) = __memAlloc(3, (u32)(nTex * 0x34));
    *(s32 *)(slot + 0x10) = nTex;
    cb1 = (cb1 != 0) ? cb1 : (void *)func_8015293c;
    *(void **)(slot + 0x30) = cb1;
    cb2 = (cb2 != 0) ? cb2 : (void *)func_80152940;
    *(void **)(slot + 0x34) = cb2;
    *(void **)(slot + 0x18) = __memAlloc(3, (u32)(maxParts * 0x30));
    *(void **)(slot + 0x1c) = __memAlloc(3, (u32)((nTex * 0xc) << 2));
    *(void **)(slot + 0x20) = lbl_80427660;
    *(void **)(slot + 0x24) = __memAlloc(3, (u32)(nTex << 7));
    DCInvalidateRange(*(void **)(slot + 0x24), (u32)(nTex << 7));
    *(void **)(slot + 0x28) = __memAlloc(3, (u32)(nTex * 4));
    *(void **)(slot + 0x2c) = __memAlloc(3, (u32)(maxParts * 8));
    memset(*(void **)(slot + 0xc), 0, (u32)(*(s32 *)(slot + 8) * 0x10));
    for (j = 0; j < *(s32 *)(slot + 8); j++) {
        *(s32 *)(*(u8 **)(slot + 0x2c) + j * 8) = j;
        *(void **)(*(u8 **)(slot + 0xc) + j * 0x10 + 4) = *(u8 **)(slot + 0x18) + j * 0x30;
    }
    *(void **)(slot + 0x40) = texTbl;
    dispEntry(0, 7, 0.0f, (void *)func_80152cac, slot);
    if (initCb != 0) {
        initCb(i);
    }
    slot[0] = 1;
    return i;
}


extern u32 spmarioGetSystemLevel(void);
extern void sincosf(f32 deg, f32 *s, f32 *c);
extern void qqsort(void *base, s32 num, s32 size, s32 (*cmp)(const void *, const void *));

void func_80153188(void);
void func_80153188(void) {
    u8 *entry = lbl_805120e8;
    s32 i;
    for (i = 0; i < 4; i++, entry += 0x44) {
        if (!((i >= 0 && i < 4) ? 1 : 0)) {
            __assert2(lbl_80334be0 + 4, 0x92c, lbl_80334be0 + 0x10, lbl_80334be0 + 0x28, i);
        }
        if (*(u8 *)entry != 0) {
            if (spmarioGetSystemLevel() <= *(u32 *)(entry + 4)) {
                (*(void (**)(void))(entry + 0x30))();
                (*(void (**)(void))(entry + 0x34))();
            }
            {
                u8 *p = *(u8 **)(entry + 0xc);
                u8 *q = *(u8 **)(entry + 0x2c);
                s32 j;
                for (j = 0; j < *(s32 *)(entry + 8); j++, p += 0x10, q += 8) {
                    *(f32 *)(q + 4) = (f32)*(s32 *)(p + 8);
                }
            }
            {
                u8 *p = *(u8 **)(entry + 0xc);
                f32 camAngle = *(f32 *)((u8 *)camGetPtr(5) + 0x180);
                s32 j;
                for (j = 0; j < *(s32 *)(entry + 8); j++, p += 0x10) {
                    if (!(*(u32 *)p & 2U)) {
                        f32 s, c;
                        sincosf(*(f32 *)(p + 0xc) - camAngle, &s, &c);
                        *(f32 *)(*(u8 **)(p + 4) + 0x28) = *(f32 *)(*(u8 **)(p + 4) + 0) = -c;
                        *(f32 *)(*(u8 **)(p + 4) + 8) = s;
                        *(f32 *)(*(u8 **)(p + 4) + 0x20) = -s;
                    }
                }
            }
            if (*(s32 *)(entry + 8) != 0) {
                qqsort(*(void **)(entry + 0x2c), *(s32 *)(entry + 8), 8, func_80153364);
            }
            *(s32 *)(entry + 0x38) = -1;
            *(s32 *)(entry + 0x3c) = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern f32 lbl_804276a0[];
extern const char lbl_80334be0[];
extern s32 strcmp(const char *, const char *);

f32 func_80153854(void) {
    u8 *mp = (u8 *)marioGetPtr();
    const char *pose = *(const char **)(mp + 0x1c);
    f32 res = 0.0f;
    if (pose != NULL) {
        s8 ch = *(s8 *)(mp + 0x38);
        s32 idx = -1;
        if (ch == 2) {
            if (strcmp(pose, lbl_80334be0 + 0xfa) == 0) {
                idx = 0;
            }
        } else {
            if (strcmp(pose, lbl_80334be0 + 0xff) == 0) {
                idx = 0;
            } else if (strcmp(pose, lbl_80334be0 + 0x104) == 0) {
                idx = 1;
            }
        }
        if (idx >= 0) {
            res = *(f32 *)(mp + 0xbc) * lbl_804276a0[ch];
            if (idx == 1 && ch == 0) {
                res += 2.0f * *(f32 *)(mp + 0xbc);
            }
            if (*(f32 *)(mp + 0x184) > 90.0f && *(f32 *)(mp + 0x184) < 270.0f) {
                res = -res;
            }
        }
    }
    return res;
}

extern s32 lbl_805ae7b0;
extern void animPoseDisp_MakeExtTexture(s32 a, s32 b, void * c, void * d, s32 * out0, s32 * out1, s32 * out2, s32 * out3, f32 f0, f32 f1);
extern void GXBeginDisplayList(void * list, u32 size);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
extern u32 GXEndDisplayList(void);
extern void __assert(const char * file, s32 line, const char * cond);
extern u8 * fairyItemIdToPtr(s32 id);
extern s32 camCheck3d(s32 id);
extern f64 fmod(f64 x, f64 y);
extern f32 lbl_804276b0[12][2];
extern f32 lbl_80427710[12];

void func_80152cac(s32 unused, u8 * work);
void func_80154694(s32 itemId, s32 screenX, s32 screenY, s32 * outX, s32 * outY, s32 * outW, s32 * outH);
void func_80153978(s32 ch, s32 mode, s32 * outX, s32 * outY, s32 * outW, s32 * outH, s32 align);

void func_80152cac(s32 unused, u8 * work) {
    u8 * entry = *(u8 **)(work + 0x40);
    u8 * texObj = *(u8 **)(work + 0x14);
    s32 i;
    s32 vtxIdx;
    s32 dlOff;
    s32 lenIdx;

    (void)unused;
    lbl_805ae7b0 = 0;
    vtxIdx = 0;
    dlOff = 0;
    lenIdx = 0;
    for (i = 0; i < *(s32 *)(work + 0x10); i++, entry += 0xc, texObj += 0x34) {
        s32 x0, y0, x1, y1;
        f32 * vtx;
        s32 vi;

        animPoseDisp_MakeExtTexture(*(s32 *)(entry + 0), *(s32 *)(entry + 4), texObj + 4, texObj, &x0, &y0, &x1, &y1, *(f32 *)(entry + 8), 4.0f);
        vi = vtxIdx;
        vtx = *(f32 **)(work + 0x1c);
        vtx[vi] = 0.5f * (f32)x0;
        vi++;
        *(f32 **)(work + 0x1c) = vtx;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)(-y0);
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.0f;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)x1;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)(-y0);
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.0f;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)x1;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)(-y1);
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.0f;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)x0;
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.5f * (f32)(-y1);
        vi++;
        (*(f32 **)(work + 0x1c))[vi] = 0.0f;

        GXBeginDisplayList(*(u8 **)(work + 0x24) + dlOff, 0x80);
        GXBegin(0x80, 0, 4);
        *(volatile u16 *)0xcc008000 = (u16)(lenIdx);
        *(volatile u16 *)0xcc008000 = 0;
        *(volatile u16 *)0xcc008000 = (u16)(lenIdx + 1);
        *(volatile u16 *)0xcc008000 = 1;
        *(volatile u16 *)0xcc008000 = (u16)(lenIdx + 2);
        *(volatile u16 *)0xcc008000 = 2;
        *(volatile u16 *)0xcc008000 = (u16)(lenIdx + 3);
        *(volatile u16 *)0xcc008000 = 3;
        (*(u32 **)(work + 0x28))[i] = GXEndDisplayList();
        if ((*(u32 **)(work + 0x28))[i] >= 0x80U) {
            __assert(lbl_80334be0 + 4, 0x9ee, lbl_80334be0 + 0x55);
        }
        vtxIdx += 12;
        dlOff += 0x80;
        lenIdx += 4;
    }
    if (lbl_805ae7b0 >= 0x80000) {
        __assert2(lbl_80334be0 + 4, 0x9f1, lbl_80334be0 + 0x72, lbl_80334be0 + 0x8f, lbl_805ae7b0);
    }
}

void func_80154694(s32 itemId, s32 screenX, s32 screenY, s32 * outX, s32 * outY, s32 * outW, s32 * outH) {
    u8 * mp = marioGetPtr();
    f32 margin;
    f32 w, h, xOff;
    f32 x, y, rw, rh;
    u8 * fairy;
    u8 * cam;
    f32 refDist;

    if (((itemId >= 0xdc && itemId < 0xe8) ? 1 : 0) == 0) {
        __assert(lbl_80334be0 + 4, 0xcf1, lbl_80334be0 + 0x108);
    }
    {
        s32 idx = itemId - 0xdc;
        w = lbl_804276b0[idx][0];
        h = lbl_804276b0[idx][1];
        xOff = lbl_80427710[idx];
    }
    fairy = fairyItemIdToPtr(itemId);
    if (fairy != 0) {
        if (*(f32 *)(fairy + 0x7c) > 90.0f && *(f32 *)(fairy + 0x7c) < 270.0f) {
            xOff = -xOff;
        }
    }
    cam = camGetPtr(5);
    refDist = camCheck3d(5) ? 315.8f : 660.0f;
    w *= refDist / *(f32 *)(cam + 0x184);
    h *= refDist / *(f32 *)(cam + 0x184);
    if (*(u32 *)(mp + 0) & 0x02000000) {
        w = 0.4f * w;
        h = 0.4f * h;
        xOff = 0.4f * xOff + 2.0f;
    }
    if (*(u32 *)camGetPtr(0xb) & 0x10000000) {
        switch (*(s32 *)(mp + 0x1360)) {
            case 0:
            case 1:
                w *= 0.75f;
                w = (2.0f + w) - (f32)fmod(2.0f + w, 4.0);
                break;
            default:
                if (marioCheck3d() == 0) {
                    h *= 0.75f;
                    h = (2.0f + h) - (f32)fmod(2.0f + h, 4.0);
                } else {
                    w *= 0.75f;
                    w = (2.0f + w) - (f32)fmod(2.0f + w, 4.0);
                }
                break;
        }
    }
    if (w < 8.0f) {
        w = 8.0f;
    }
    if (h < 8.0f) {
        h = 8.0f;
    }
    {
        u8 * mp2 = marioGetPtr();
        margin = 8.0f * *(f32 *)(mp2 + 0xc0);
        if (*(u32 *)(mp2 + 0) & 0x02000000) {
            margin = 0.4f * margin;
        }
    }
    switch (*(s32 *)(mp + 0x1360)) {
        case 0:
            x = (f32)screenX - 0.5f * w;
            y = (f32)screenY - h;
            rw = w;
            rh = h + margin;
            break;
        case 1:
            x = (f32)screenX - 0.5f * w;
            y = (f32)screenY - margin;
            rw = w;
            rh = h + margin;
            break;
        case 2:
            if (marioCheck3d() == 0) {
                x = (f32)screenX - margin;
                y = (f32)screenY - 0.5f * w;
                rw = h + margin;
                rh = w;
            } else {
                h *= 0.5f;
                x = (f32)screenX - 0.5f * w;
                y = (f32)screenY - 0.5f * h;
                rw = w;
                {
                    u8 * mp2 = marioGetPtr();
                    f32 m = 8.0f * *(f32 *)(mp2 + 0xc0);
                    if (*(u32 *)(mp2 + 0) & 0x02000000) {
                        m = 0.4f * m;
                    }
                    rh = h + m;
                }
            }
            break;
        case 3:
            if (marioCheck3d() == 0) {
                x = (f32)screenX - h;
                y = (f32)screenY - 0.5f * w;
                rw = h + margin;
                rh = w;
            } else {
                h *= 0.5f;
                x = (f32)screenX - 0.5f * w;
                y = (f32)screenY - 0.5f * h;
                rw = w;
                rh = h + margin;
            }
            break;
    }
    x += xOff;
    rw += 2.0f;
    rh += 2.0f;
    x = x - (f32)fmod(x, 4.0);
    y = y - (f32)fmod(y, 4.0);
    rw = rw - (f32)fmod(rw, 4.0);
    rh = rh - (f32)fmod(rh, 4.0);
    *outX = (s32)x;
    *outY = (s32)y;
    *outW = (s32)rw;
    *outH = (s32)rh;
}

void func_80153978(s32 ch, s32 mode, s32 * outX, s32 * outY, s32 * outW, s32 * outH, s32 align) {
    u8 * mp = marioGetPtr();
    f32 margin;
    f32 w, h, xOff;
    f32 x, y, rw, rh;

    if (*(u32 *)(mp + 0) & 0x40000000) {
        w = 360.0f;
        h = 440.0f;
    } else if (*(u32 *)(mp + 4) & 0x00800000) {
        w = *(f32 *)(mp + 0xbc) * lbl_80427680[ch].w;
        if (w < 110.0f) {
            w = 110.0f;
        }
        h = *(f32 *)(mp + 0xc0) * (1.5f * PSVECDotProduct(mp + 0x1370, mp + 0x8c) + lbl_80427680[ch].h);
    } else {
        w = *(f32 *)(mp + 0xbc) * lbl_80427680[ch].w;
        h = *(f32 *)(mp + 0xc0) * lbl_80427680[ch].h;
    }
    xOff = func_80153854();
    if (mode > 0) {
        u8 * cam = camGetPtr(5);
        f32 refDist = camCheck3d(5) ? 315.8f : 660.0f;
        if (mode != 2 || !(refDist < *(f32 *)(cam + 0x184))) {
            f32 scale = refDist / *(f32 *)(cam + 0x184);
            w *= scale;
            h *= scale;
        }
    }
    if (*(u32 *)(mp + 0) & 0x02000000) {
        w = 0.4f * w;
        h = 0.4f * h;
        xOff = 0.4f * xOff + 2.0f * *(f32 *)(mp + 0xbc);
    }
    if (*(u32 *)camGetPtr(0xb) & 0x10000000) {
        switch (*(s32 *)(mp + 0x1360)) {
            case 0:
            case 1:
                w *= 0.75f;
                w = (2.0f + w) - (f32)fmod(2.0f + w, 4.0);
                break;
            default:
                if (marioCheck3d() == 0) {
                    h *= 0.75f;
                    h = (2.0f + h) - (f32)fmod(2.0f + h, 4.0);
                } else {
                    w *= 0.75f;
                    w = (2.0f + w) - (f32)fmod(2.0f + w, 4.0);
                }
                break;
        }
    }
    if (w < 8.0f) {
        w = 8.0f;
    }
    if (h < 8.0f) {
        h = 8.0f;
    }
    {
        u8 * mp2 = marioGetPtr();
        margin = 8.0f * *(f32 *)(mp2 + 0xc0);
        if (*(u32 *)(mp2 + 0) & 0x02000000) {
            margin = 0.4f * margin;
        }
    }
    switch (*(s32 *)(mp + 0x1360)) {
        case 0:
            x = (f32)*(s32 *)(mp + 0x128) - 0.5f * w;
            y = (f32)*(s32 *)(mp + 0x12c) - h;
            rw = w;
            rh = h + margin;
            break;
        case 1:
            x = (f32)*(s32 *)(mp + 0x128) - 0.5f * w;
            y = (f32)*(s32 *)(mp + 0x12c) - margin;
            rw = w;
            rh = h + margin;
            break;
        case 2:
            if (marioCheck3d() == 0) {
                x = (f32)*(s32 *)(mp + 0x128) - margin;
                y = (f32)*(s32 *)(mp + 0x12c) - 0.5f * w;
                rw = h + margin;
                rh = w;
            } else {
                h *= 0.5f;
                x = (f32)*(s32 *)(mp + 0x128) - 0.5f * w;
                y = (f32)*(s32 *)(mp + 0x12c) - 0.5f * h;
                rw = w;
                rh = h + margin;
            }
            break;
        case 3:
            if (marioCheck3d() == 0) {
                x = (f32)*(s32 *)(mp + 0x128) - h;
                y = (f32)*(s32 *)(mp + 0x12c) - 0.5f * w;
                rw = h + margin;
                rh = w;
            } else {
                h *= 0.5f;
                x = (f32)*(s32 *)(mp + 0x128) - 0.5f * w;
                y = (f32)*(s32 *)(mp + 0x12c) - 0.5f * h;
                rw = w;
                {
                    u8 * mp2 = marioGetPtr();
                    f32 m = 8.0f * *(f32 *)(mp2 + 0xc0);
                    if (*(u32 *)(mp2 + 0) & 0x02000000) {
                        m = 0.4f * m;
                    }
                    rh = h + m;
                }
            }
            break;
    }
    x += xOff;
    if (align != 0) {
        rw += 2.0f;
        rh += 2.0f;
        x = x - (f32)fmod(x, 4.0);
        y = y - (f32)fmod(y, 4.0);
        rw = rw - (f32)fmod(rw, 4.0);
        rh = rh - (f32)fmod(rh, 4.0);
    }
    *outX = (s32)x;
    *outY = (s32)y;
    *outW = (s32)rw;
    *outH = (s32)rh;
}

}
