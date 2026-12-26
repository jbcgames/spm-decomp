#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    f32 x, y, z;
} LadderVec3;

extern s32 func_8011b208(u8 *mp);
extern f32 reviseAngle(f32 ang);
extern void marioChgMot(s32 mot);
extern f32 compAngle(f32 a, f32 b);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void sincosf(f32 ang, f32 *s, f32 *c);
extern void func_8011ae80(void);
extern s32 func_801515a4(void);
extern void marioSetFallPara(void);
extern f32 func_801317a0(void);
extern f32 func_801318bc(void);
extern void *func_8013d408(LadderVec3 *pos, f32 *outF, LadderVec3 *outN, s32 a, s32 b, f32 f1, f32 f2);
extern void *func_8013dc60(LadderVec3 *pos, f32 *outF, LadderVec3 *outN, s32 a, s32 b, f32 f1, f32 f2);
extern void func_801510a4(f32 *ang, f32 *mag);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_8011b490(u8 *mp);
s32 func_8011afd0(u8 *mp);

s32 func_8011b490(u8 *mp) {
    f32 sx;
    f32 ladderAng = *(f32 *)(mp + 0x21c);
    s32 hitType = func_8011b208(mp);
    s32 moveState;
    if (hitType == 0) {
        f32 stickAng = *(f32 *)(mp + 0x16c);
        *(s32 *)(mp + 0x1c0) = 0;
        *(f32 *)(mp + 0x174) = stickAng;
        *(f32 *)(mp + 0x178) = stickAng;
        *(f32 *)(mp + 0x1b4) = stickAng;
        if (reviseAngle(stickAng - *(f32 *)(mp + 0x170)) > 180.0f) {
            *(f32 *)(mp + 0x180) = 0.0f;
        } else {
            *(f32 *)(mp + 0x180) = 180.0f;
        }
        *(f32 *)(mp + 0x184) = *(f32 *)(mp + 0x180);
        marioChgMot(0);
        return 99;
    }
    moveState = 0;
    if (*(f32 *)(mp + 0x168)) {
        f32 diff = compAngle(180.0f + *(f32 *)(mp + 0x16c), ladderAng);
        sx = (f32)sin(0.017453292f * diff);
        f32 cy = (f32)cos(0.017453292f * diff);
        f32 s, c;
        if (cy > 0.0f) {
            if (*(s32 *)(mp + 0x1d4) == 0 && hitType == 1) {
                *(f32 *)(mp + 0x138) += cy;
            }
        } else {
            *(f32 *)(mp + 0x138) += cy;
        }
        sincosf(90.0f + ladderAng, &s, &c);
        moveState = 2;
        *(f32 *)(mp + 0x134) += s * sx;
        *(f32 *)(mp + 0x13c) += c * sx;
        if (__fabsf(cy) > 0.1f) {
            moveState = 1;
        }
        if (moveState != 0) {
            func_8011ae80();
            *(u16 *)(mp + 0x24) += 1;
        }
    }
    if (func_801515a4() != 0 && moveState == 0) {
        marioSetFallPara();
        marioChgMot(10);
        return 99;
    }
    return 0;
}

s32 func_8011afd0(u8 *mp) {
    s32 onLadder;
    s32 moveState;
    {
        LadderVec3 outN;
        f32 outF;
        LadderVec3 pos;
        f32 h;
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        h = func_801317a0();
        *(void **)(mp + 0x1f8) = func_8013d408(&pos, &outF, &outN, 1, 1, func_801318bc(), h);
        if (*(void **)(mp + 0x1f8) != NULL) {
            onLadder = 1;
        } else {
            pos.x = *(f32 *)(mp + 0x5c);
            pos.y = *(f32 *)(mp + 0x60);
            pos.z = *(f32 *)(mp + 0x64);
            h = func_801317a0();
            *(void **)(mp + 0x1f4) = func_8013dc60(&pos, &outF, &outN, 1, 1, func_801318bc(), h);
            if (*(void **)(mp + 0x1f4) != NULL) {
                onLadder = 1;
            } else {
                onLadder = 0;
            }
        }
    }
    if (!onLadder) {
        f32 stickAng = *(f32 *)(mp + 0x16c);
        *(f32 *)(mp + 0x174) = stickAng;
        *(f32 *)(mp + 0x178) = stickAng;
        *(f32 *)(mp + 0x1b4) = stickAng;
        if (reviseAngle(stickAng - *(f32 *)(mp + 0x170)) > 180.0f) {
            *(f32 *)(mp + 0x180) = 0.0f;
        } else {
            *(f32 *)(mp + 0x180) = 180.0f;
        }
        *(f32 *)(mp + 0x184) = *(f32 *)(mp + 0x180);
        marioChgMot(0);
        return 99;
    }
    {
        f32 mag, ang;
        moveState = 0;
        func_801510a4(&ang, &mag);
        if (mag) {
        f32 sx = (f32)sin(0.017453292f * ang);
        f32 cy = (f32)cos(0.017453292f * ang);
        if (cy > 0.0f) {
            if (*(s32 *)(mp + 0x1d4) == 0) {
                *(f32 *)(mp + 0x138) += cy;
            }
        } else {
            *(f32 *)(mp + 0x138) += cy;
        }
        moveState = 2;
        *(f32 *)(mp + 0x134) += sx;
        if (__fabsf(cy) > 0.1f) {
            moveState = 1;
        }
            *(f32 *)(mp + 0x178) = angleABf(0.0f, 0.0f, sx, 0.0f);
        }
    }
    if (moveState != 0) {
        func_8011ae80();
        *(u16 *)(mp + 0x24) += 1;
    }
    if (func_801515a4() != 0 && moveState == 0) {
        marioSetFallPara();
        marioChgMot(10);
        return 99;
    }
    return 0;
}


extern const char lbl_80333268[];
extern u8 *marioGetPtr(void);
extern s32 spsndSFXOn_3D(const char *name, void *pos);

void func_8011ae80(void);
void func_8011ae80(void) {
    u8 *mp = marioGetPtr();
    u16 timer = *(u16 *)(mp + 0x24);
    if (timer % 30 == 0) {
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                spsndSFXOn_3D(lbl_80333268 + 0x145, mp + 0x5c);
                break;
            case 1:
                spsndSFXOn_3D(lbl_80333268 + 0x15a, mp + 0x5c);
                break;
            case 3:
                spsndSFXOn_3D(lbl_80333268 + 0x16f, mp + 0x5c);
                break;
        }
    } else if (timer % 15 == 0) {
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                spsndSFXOn_3D(lbl_80333268 + 0x184, mp + 0x5c);
                break;
            case 1:
                spsndSFXOn_3D(lbl_80333268 + 0x199, mp + 0x5c);
                break;
            case 3:
                spsndSFXOn_3D(lbl_80333268 + 0x1ae, mp + 0x5c);
                break;
        }
    }
}


extern f32 func_801504e8(f32 a);
extern void *func_80139dd4(void *pos, f32 dist, f32 angle, f32 radius, f32 *outX, f32 *outZ, f32 *outY);
extern u32 hitGetAttr(void *hit);

s32 func_8011b208(u8 *mp);
static inline s32 checkLadderHeight(f32 y) {
    u8 *m = marioGetPtr();
    if (y > (0.4f * func_801318bc() + *(f32 *)(m + 0x60))) {
        return 1;
    }
    return 0;
}

s32 func_8011b208(u8 *mp) {
    f32 rad = func_801317a0();
    f32 half = 0.5f * rad;
    f32 outX, outZ, outY;
    f32 s, c;
    f32 dx, dz, dir;
    void *hit;
    LadderVec3 pos;

    sincosf(func_801504e8(90.0f + *(f32 *)(mp + 0x21c)), &s, &c);
    dx = s * half;
    dz = c * half;
    dir = func_801504e8(180.0f + *(f32 *)(mp + 0x21c));

    {
        LadderVec3 p;
        p.x = *(f32 *)(mp + 0x5c);
        p.y = *(f32 *)(mp + 0x60);
        p.z = *(f32 *)(mp + 0x64);
        pos = p;
        hit = func_80139dd4(&pos, 5.0f, dir, rad, &outX, &outZ, &outY);
        if (hit != NULL && (hitGetAttr(hit) & 0x400U)) {
            if (checkLadderHeight(outY)) {
                return 1;
            } else {
                return 2;
            }
        }
    }
    {
        LadderVec3 p;
        p.x = *(f32 *)(mp + 0x5c) + dx;
        p.y = *(f32 *)(mp + 0x60);
        p.z = *(f32 *)(mp + 0x64) + dz;
        pos = p;
        hit = func_80139dd4(&pos, 5.0f, dir, rad, &outX, &outZ, &outY);
        if (hit != NULL && (hitGetAttr(hit) & 0x400U)) {
            if (checkLadderHeight(outY)) {
                return 1;
            } else {
                return 2;
            }
        }
    }
    {
        LadderVec3 p;
        p.x = *(f32 *)(mp + 0x5c) - dx;
        p.y = *(f32 *)(mp + 0x60);
        p.z = *(f32 *)(mp + 0x64) - dz;
        pos = p;
        hit = func_80139dd4(&pos, 5.0f, dir, rad, &outX, &outZ, &outY);
        if (hit != NULL && (hitGetAttr(hit) & 0x400U)) {
            if (checkLadderHeight(outY)) {
                return 1;
            } else {
                return 2;
            }
        }
    }
    return 0;
}


extern void marioClearJumpPara(void *p);
extern void marioChgPoseTime(const char *pose, s32 time);
extern void func_80150478(void);
extern void func_801504b0(void);
extern s32 marioCheck3d(void);
extern s32 func_80126618(void);
extern void animPoseSetLocalTime(s32 poseId, f32 time);
extern void func_801444d0(void *p);
extern void marioChgPose(const char *pose);
extern s32 marioIsAnimFinished(void);
extern void evtSetValue(void *evt, s32 var, s32 val);
extern u8 *evtEntryType(void *script, s32 a, s32 b, s32 c);
extern void spmarioSystemLevel(s32 lvl);
extern void marioKeyOff(void);
extern void func_801502bc(void);
extern s32 evtCheckID(s32 id);
extern void marioKeyOn(void);
extern u8 lbl_80426528[];

void func_8011b67c(u8 *mp);

void func_8011b67c(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        LadderVec3 zero1 = {0.0f, 0.0f, 0.0f};
        LadderVec3 zero2 = {0.0f, 0.0f, 0.0f};
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0) &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        marioClearJumpPara(mp + 0xcd8);
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(u16 *)(mp + 0x24) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(LadderVec3 *)(mp + 0xb0) = zero1;
        *(LadderVec3 *)(mp + 0xa4) = zero2;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(u32 *)(mp + 0) &= ~0x000000c0U;
        *(u32 *)(mp + 4) &= ~0x30000000U;
        if (*(s8 *)(mp + 0x38) != 2) {
            f32 diff = compAngle(*(f32 *)(marioGetPtr() + 0x170), *(f32 *)(mp + 0x21c));
            f32 adiff = (f32)__fabs(diff);
            s32 dir;
            if (adiff > 160.0f) {
                dir = 1;
            } else if (adiff > 20.0f) {
                if (diff >= 0.0f) {
                    dir = 2;
                } else {
                    dir = 3;
                }
            } else {
                dir = 0;
            }
            switch (dir) {
            case 0:
                if (*(f32 *)(mp + 0x184) >= 90.0f && *(f32 *)(mp + 0x184) <= 270.0f) {
                    *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184) = 180.0f;
                } else {
                    *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184) = 0.0f;
                }
                if (*(u8 *)(mp + 0x38) == 1) {
                    marioChgPoseTime("C_1", 0);
                } else {
                    marioChgPoseTime("C_2", 0);
                }
                break;
            case 1:
                if (*(f32 *)(mp + 0x184) >= 90.0f && *(f32 *)(mp + 0x184) <= 270.0f) {
                    *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184) = 180.0f;
                } else {
                    *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184) = 0.0f;
                }
                if (*(u8 *)(mp + 0x38) == 1) {
                    marioChgPoseTime("C_1", 0);
                } else {
                    marioChgPoseTime("C_2", 0);
                }
                break;
            case 2:
                func_80150478();
                marioChgPoseTime("C_3", 0);
                break;
            case 3:
                func_801504b0();
                marioChgPoseTime("C_3", 0);
                break;
            }
        } else {
            *(s32 *)(mp + 0x3c) = 50;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
    case 0:
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x178) = 0.0f;
        if (!marioCheck3d()) {
            *(s32 *)(mp + 0x3c) = func_8011afd0(mp);
        } else {
            *(s32 *)(mp + 0x3c) = func_8011b490(mp);
        }
        if (*(s32 *)(mp + 0x3c) != 99) {
            animPoseSetLocalTime(*(s32 *)(mp + 0x24c + func_80126618() * 4), (f32)*(u16 *)(mp + 0x24));
        }
        break;
    case 1:
        if (*(s32 *)(mp + 0x1d4) != 0) {
            *(s32 *)(mp + 0x3c) = 0;
        } else {
            s32 stop = 0;
            if (!marioCheck3d()) {
                LadderVec3 pos;
                f32 hitY;
                LadderVec3 outN;
                s32 hitOk;
                pos.x = *(f32 *)(mp + 0x5c);
                pos.y = *(f32 *)(mp + 0x60);
                pos.z = *(f32 *)(mp + 0x64);
                *(void **)(mp + 0x1f8) = func_8013d408(&pos, &hitY, &outN, 1, 1, func_801318bc(), func_801317a0());
                if (*(void **)(mp + 0x1f8) != NULL) {
                    hitOk = 1;
                } else {
                    pos.x = *(f32 *)(mp + 0x5c);
                    pos.y = *(f32 *)(mp + 0x60);
                    pos.z = *(f32 *)(mp + 0x64);
                    *(void **)(mp + 0x1f4) = func_8013dc60(&pos, &hitY, &outN, 1, 1, func_801318bc(), func_801317a0());
                    hitOk = (*(void **)(mp + 0x1f4) != NULL);
                }
                if (!hitOk) {
                    stop = 1;
                } else if (!checkLadderHeight(hitY)) {
                    stop = 1;
                }
            } else {
                s32 ht = func_8011b208(mp);
                if (ht == 0 || ht == 2) {
                    stop = 1;
                }
            }
            if (stop) {
                *(s32 *)(mp + 0x3c) = 0;
            } else {
                func_801444d0(mp + 0xcd8);
                *(f32 *)(mp + 0x60) += *(f32 *)(mp + 0xce0);
                if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
                    *(s32 *)(mp + 0x3c) = 0;
                }
            }
        }
        break;
    case 50:
        marioChgPose("C_4");
        *(s32 *)(mp + 0x3c) += 1;
        break;
    case 51:
        if (marioIsAnimFinished() != 0) {
            evtSetValue(NULL, -130000000 + 23824, 1);
            *(s32 *)(mp + 0x368) = *(s32 *)(evtEntryType(lbl_80426528, 0, 0, 0) + 0x158);
            spmarioSystemLevel(2);
            marioKeyOff();
            func_801502bc();
            *(s32 *)(mp + 0x3c) += 1;
        }
        break;
    case 52:
        if (!evtCheckID(*(s32 *)(mp + 0x368))) {
            spmarioSystemLevel(0);
            marioKeyOn();
            marioChgMot(0);
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
