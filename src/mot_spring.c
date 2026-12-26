#include <common.h>

extern "C" {
extern void *marioGetPtr(void);
extern f32 compAngle(f32, f32);
extern void marioChgPose(const char *);
extern void func_801502bc(void);
extern s32 func_80146570(void);
extern const char *hitGetName(void *);
extern s32 strncmp(const char *, const char *, u32);
extern void marioChgMot(s32);
extern s32 func_80151694(void);
extern f32 func_80118e88(s32, f32);
extern f32 angleABf(f32, f32, f32, f32);
extern f64 cos(f64);
extern u32 hitGetAttr(void *);
extern s32 spsndSFXOn_3D(const char *, void *);
extern f32 func_80131c24(void);
extern f32 func_801318bc(void);
extern const char lbl_80333268[];

void func_8011a7b4(f32 targetSpd, f32 targetAng);
void func_8011a92c(u8 *mp);
void func_8011addc(u8 *mp);
s32 func_8011ae24(f32 y);

void func_8011a7b4(f32 targetSpd, f32 targetAng) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 step = 0x20;
    s32 accel = 0;

    if (*(void **)(mp + 0x1c4) == NULL) {
        step /= 2;
    }
    *(f32 *)(mp + 0x3c8) = *(f32 *)(mp + 0x3c4);
    *(f32 *)(mp + 0x3c4) = targetAng;
    if (targetSpd && __fabsf(compAngle(*(f32 *)(mp + 0x3c4), *(f32 *)(mp + 0x3c8))) < 50.0f) {
        accel = 1;
    } else if (targetSpd) {
        step <<= 1;
    }
    if (accel != 0) {
        *(f32 *)(mp + 0x3d0) += (f32)step;
        if (*(f32 *)(mp + 0x3d0) > 1440.0f) {
            *(f32 *)(mp + 0x3d0) = 1440.0f;
        }
    } else {
        *(f32 *)(mp + 0x3d0) -= (f32)step;
        if (*(f32 *)(mp + 0x3d0) < 0.0f) {
            *(f32 *)(mp + 0x3d0) = 0.0f;
        } else {
            *(f32 *)(mp + 0x3c4) = *(f32 *)(mp + 0x3c8);
        }
    }
    *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x3c4);
    *(f32 *)(mp + 0x148) = (targetSpd * *(f32 *)(mp + 0x3d0)) / 1440.0f;
}

static inline void slideMove1(void) {
    u8 *m = (u8 *)marioGetPtr();
    u8 *m2 = (u8 *)marioGetPtr();
    f32 targetSpd, ang;
    f32 spd = 1.5f * func_80118e88(1, (*(u32 *)(m2 + 4) & 0x00800000U) ? 4.0f : *(f32 *)(m2 + 0x150));
    if (*(void **)(m + 0x1c4) != NULL) {
        if ((*(u32 *)m & 0x01000000U) && *(f32 *)(m + 0x23c) == 0.0f && *(f32 *)(m + 0x244) == 0.0f) {
            ang = *(f32 *)(m + 0x178);
            targetSpd = *(f32 *)(m + 0x148);
        } else {
            f32 rad;
            ang = angleABf(0.0f, 0.0f, -*(f32 *)(m + 0x244), -*(f32 *)(m + 0x23c));
            rad = 0.017453292519943295f * *(f32 *)(m + 0x238);
            targetSpd = spd * (f32)cos(rad);
        }
    } else {
        ang = *(f32 *)(m + 0x178);
        targetSpd = *(f32 *)(m + 0x148);
    }
    func_8011a7b4(targetSpd, ang);
}

static inline void slideMove2(void) {
    u8 *m = (u8 *)marioGetPtr();
    u8 *m2 = (u8 *)marioGetPtr();
    f32 spd = 1.5f * func_80118e88(1, (*(u32 *)(m2 + 4) & 0x00800000U) ? 4.0f : *(f32 *)(m2 + 0x150));
    f32 targetSpd, ang;
    if (*(void **)(m + 0x1c4) != NULL) {
        if ((*(u32 *)m & 0x01000000U) && *(f32 *)(m + 0x23c) == 0.0f && *(f32 *)(m + 0x244) == 0.0f) {
            ang = *(f32 *)(m + 0x178);
            targetSpd = *(f32 *)(m + 0x148);
        } else {
            f32 rad;
            ang = angleABf(0.0f, 0.0f, -*(f32 *)(m + 0x244), -*(f32 *)(m + 0x23c));
            rad = 0.017453292519943295f * *(f32 *)(m + 0x238);
            targetSpd = spd * (f32)cos(rad);
        }
    } else {
        ang = *(f32 *)(m + 0x178);
        targetSpd = *(f32 *)(m + 0x148);
    }
    func_8011a7b4(targetSpd, ang);
}

void func_8011a92c(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        switch (*(s8 *)(mp + 0x38)) {
        case 0: *(f32 *)(mp + 0x198) = 34.0f; break;
        case 1: *(f32 *)(mp + 0x198) = 41.0f; break;
        case 2: *(f32 *)(mp + 0x198) = 50.0f; break;
        case 3: *(f32 *)(mp + 0x198) = 39.0f; break;
        }
        if (*(u32 *)mp & 0x02000000U) {
            *(f32 *)(mp + 0x198) = 0.4f * *(f32 *)(mp + 0x198);
        }
        marioChgPose(lbl_80333268 + 0xef);
        if (!(*(u32 *)mp & 0x01000000U)) {
            *(u32 *)(mp + 8) |= 0x100U;
            func_801502bc();
        }
        *(u32 *)(mp + 4) |= 0x10000000U;
    }

    if (*(void **)(mp + 0x1c4) != NULL && func_80146570() != 0) {
        return;
    }

    if (*(u32 *)mp & 0x01000000U) {
        if ((*(void **)(mp + 0x1d8) == NULL || strncmp(hitGetName(*(void **)(mp + 0x1d8)), lbl_80333268 + 0xf3, 5) != 0) &&
            *(void **)(mp + 0x1c4) == NULL) {
            marioChgMot(0);
            return;
        }
        if (func_80151694() == 0 && *(f32 *)(mp + 0x168)) {
            marioChgMot(1);
            return;
        }
        slideMove1();
        if (*(f32 *)(mp + 0x148)) {
            *(f32 *)(mp + 0x174) = 90.0f;
            *(f32 *)(mp + 0x1b4) = 90.0f;
        }
    } else {
        if (func_80151694() == 0) {
            marioChgMot(0);
            return;
        }
        slideMove2();
        if (*(void **)(mp + 0x1c4) != NULL && *(f32 *)(mp + 0x238) < 10.0f && *(f32 *)(mp + 0x148) < 0.1f) {
            marioChgMot(4);
            return;
        }
    }

    if (*(void **)(mp + 0x1c4) != NULL && !(hitGetAttr(*(void **)(mp + 0x1c4)) & 0x00100000U)) {
        *(f32 *)(mp + 0x44) += 1.0f;
        if (((s32)*(f32 *)(mp + 0x44)) % 12 == 1) {
            switch (*(s8 *)(mp + 0x38)) {
            case 0: spsndSFXOn_3D(lbl_80333268 + 0xf9, mp + 0x5c); break;
            case 1: spsndSFXOn_3D(lbl_80333268 + 0x10c, mp + 0x5c); break;
            case 2: spsndSFXOn_3D(lbl_80333268 + 0x11f, mp + 0x5c); break;
            case 3: spsndSFXOn_3D(lbl_80333268 + 0x132, mp + 0x5c); break;
            }
        }
    }
}

void func_8011addc(u8 *mp) {
    *(u32 *)(mp + 8) &= ~0x100U;
    *(f32 *)(mp + 0x198) = func_80131c24();
    *(u32 *)(mp + 4) &= ~0x10000000U;
}

s32 func_8011ae24(f32 y) {
    u8 *mp = (u8 *)marioGetPtr();
    return y > 0.4f * func_801318bc() + *(f32 *)(mp + 0x60);
}
}
