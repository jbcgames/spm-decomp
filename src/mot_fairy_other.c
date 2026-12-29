#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    f32 x, y, z;
} VecLocal;

extern u8 *marioGetPtr(void);
extern u8 *fairyItemIdToPtr(s32 id);
s32 func_801704bc(f32 *p1, f32 *p2, f32 *halfExt, f32 *outDist, s32 is2d, f32 padXZ, f32 padY);
extern void marioChgMot(s32 mot);
extern void marioChgMotSub(s32 mot, s32 sub);
extern void fairyEnterRunMode(u8 *fairy, s32 mode);
extern void spsndSFXOff(u32 id);
extern void func_8023d0dc(s32 a, s32 b);
extern void marioOfsRotReset(void);
extern void marioClearJumpPara(void *p);
extern void *func_801361ac(f32 *out, f32 val);
extern u32 hitGetAttr(void *hit);
extern s32 func_8012b218(s32 a);
extern void func_80160914(f32 y);

s32 func_801707a8(void);
void func_8016e478(void);
s32 func_8016e434(void);
void func_8016ebb0(u8 *mp);
s32 func_80170690(u8 *mp, const VecLocal *a, s32 b, f32 padXZ, f32 padY);
s32 func_80171dc4(void);
s32 func_8016d8f0(void);
s32 func_8016e4ac(void);
s32 func_8016e3b8(void);
s32 func_801706dc(void);
void func_8016e2e0(u8 *mp);
s32 func_8016ebfc(u8 *a, u8 *b);
void func_80171ca4(u8 *mp);
s32 func_80171b3c(s32 checkOnly);

s32 func_801707a8(void) {
    u8 *mp = marioGetPtr();
    return *(u16 *)(mp + 0x2c) == 0xf;
}

void func_8016e478(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x29) {
        *(s32 *)(mp + 0x374) = 1;
    }
}

s32 func_8016e434(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x29) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) == 0xb;
}

void func_8016ebb0(u8 *mp) {
    u8 *fairy = fairyItemIdToPtr(0xe3);
    *(u32 *)mp &= ~0x00000800U;
    *(u32 *)mp &= ~0x00000180U;
    *(u16 *)fairy &= ~0x10;
}

s32 func_80170690(u8 *mp, const VecLocal *a, s32 b, f32 padXZ, f32 padY) {
    f32 tmp;
    if (*(u16 *)(mp + 0x2c) != 0x10) {
        return 0;
    }
    return func_801704bc((f32 *)a, (f32 *)(mp + 0xcc0), (f32 *)(mp + 0xccc), &tmp, b, padXZ, padY);
}

s32 func_80171dc4(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0xe) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) < 10;
}

s32 func_8016d8f0(void) {
    u8 *mp = marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    marioChgMot(0x29);
    return 1;
}

s32 func_8016e4ac(void) {
    u8 *mp = marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x00004000U) {
        return 0;
    }
    marioChgMot(0x10);
    return 1;
}

s32 func_8016e3b8(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x29) {
        return 0;
    }
    {
        s32 s = *(s32 *)(mp + 0x3c);
        if (s < 10) {
            return 1;
        }
        if (s < 20) {
            return 2;
        }
        if (s < 30) {
            return 3;
        }
        return (*(s32 *)(mp + 0x378) != 0) + 4;
    }
}

s32 func_801706dc(void) {
    u8 *mp = marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0 && *(u16 *)(mp + 0x2c) != 1 && *(u16 *)(mp + 0x2c) != 2 && *(u16 *)(mp + 0x2c) != 3 && *(u16 *)(mp + 0x2c) != 0xa && *(u16 *)(mp + 0x2c) != 0x45 && *(u16 *)(mp + 0x2c) != 0x46) {
        return 0;
    }
    if (*(u32 *)mp & 0x00100000U) {
        return 0;
    }
    if (*(u16 *)(mp + 0x2c) == 3 || *(u16 *)(mp + 0x2c) == 0xa || (*(u16 *)(mp + 0x2c) <= 2 && (*(u32 *)mp & 0x00030000U))) {
        if (!(*(u32 *)mp & 0x00080000U)) {
            return 0;
        }
        if (*(f32 *)(mp + 0x50) < 10.0f) {
            return 0;
        }
    }
    marioChgMot(0xe);
    return 1;
}

void func_8016e2e0(u8 *mp) {
    u8 *fairy = fairyItemIdToPtr(0xe5);
    *(u32 *)mp &= ~0x00000100U;
    *(u32 *)(mp + 0xc) &= ~0x00900000U;
    if (fairy != NULL) {
        *(u16 *)fairy &= ~0x10;
        fairyEnterRunMode(fairy, 2);
    }
    if (*(u32 *)(mp + 0x370) != 0xffffffffU) {
        spsndSFXOff(*(u32 *)(mp + 0x370));
        *(u32 *)(mp + 0x370) = 0xffffffffU;
    }
    func_8023d0dc(0, 0xfa);
    func_8023d0dc(1, 0xfa);
    if ((*(u32 *)(mp + 0xc) & 0x00200000U) && *(u16 *)(mp + 0x2c) != 0x48) {
        *(u32 *)(mp + 0xc) &= ~0x00200000U;
        marioChgMotSub(0x48, 0);
        *(u32 *)mp |= 0x10000000U;
    }
}

s32 func_8016ebfc(u8 *a, u8 *b) {
    u32 fb = *(u32 *)(b + 4);
    u8 *mp = marioGetPtr();
    if (*(u32 *)(a + 4) & fb) {
        return 0;
    }
    if (fb & 0x00080000U) {
        return 0;
    }
    if (fb & 0x00000200U) {
        return 0;
    }
    if (fb & 1U) {
        return 0;
    }
    if (!(fb & 0x80000000U)) {
        return 1;
    }
    {
        u8 *sub = *(u8 **)(b + 0x100);
        if (*(u32 *)(sub + 4) & 0x00000200U) {
            return 0;
        }
        {
            u32 sf = *(u32 *)sub;
            if (sf & 0x00060100U) {
                return 0;
            }
            if ((*(u32 *)mp & 0x02000000U) && !(sf & 0x00000800U)) {
                return 0;
            }
        }
    }
    return 1;
}

void func_80171ca4(u8 *mp) {
    u8 *fairy = fairyItemIdToPtr(0xe0);
    marioOfsRotReset();
    *(f32 *)(mp + 0x50) = 0.0f;
    *(f32 *)(mp + 0x54) = 0.0f;
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~1U;
    marioClearJumpPara(mp + 0xcd8);
    *(u32 *)mp &= ~0x00000080U;
    {
        u8 *m2 = marioGetPtr();
        if (*(u32 *)(m2 + 0x350) != 0xffffffffU) {
            spsndSFXOff(*(u32 *)(m2 + 0x350));
            *(u32 *)(m2 + 0x350) = 0xffffffffU;
        }
        if (*(u32 *)(m2 + 0x354) != 0xffffffffU) {
            spsndSFXOff(*(u32 *)(m2 + 0x354));
            *(u32 *)(m2 + 0x354) = 0xffffffffU;
        }
    }
    *(u16 *)fairy &= ~0x10;
    *(VecLocal *)(fairy + 0x8c) = (VecLocal){0.0f, 0.0f, 0.0f};
    *(VecLocal *)(fairy + 0x98) = (VecLocal){0.0f, 0.0f, 0.0f};
    fairyEnterRunMode(fairy, 2);
}

s32 func_80171b3c(s32 checkOnly) {
    f32 hitPos[3];
    u8 *mp = marioGetPtr();
    void *hit = func_801361ac(hitPos, 1.0f);
    if (hit != NULL) {
    *(void **)(mp + 0x1c4) = hit;
    *(u32 *)(mp + 0x1c8) = 0;
    if (checkOnly != 0) {
        return 2;
    }
    {
        *(f32 *)(mp + 0x5c) = hitPos[0];
        *(f32 *)(mp + 0x60) = hitPos[1];
        *(f32 *)(mp + 0x64) = hitPos[2];
        *(f32 *)(mp + 0x368) = 0.0f;
        { VecLocal z1 = {0}; *(VecLocal *)(mp + 0xa4) = z1; }
        { VecLocal z2 = {0}; *(VecLocal *)(mp + 0x98) = z2; }
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x54) = 0.0f;
        *(u32 *)(mp + 8) &= ~4U;
        *(u32 *)mp &= ~0x80U;
    }
    {
        u32 attr = hitGetAttr(hit);
        s32 flag = 0;
        if ((attr & 4U) && func_8012b218(0) == 2) {
            flag = 1;
        }
        if ((attr & 2U) && func_8012b218(1) == 2) {
            flag = 1;
        }
        if (flag != 0) {
            func_80160914(*(f32 *)(mp + 0x60));
            marioChgMot(0x15);
            return 1;
        }
    }
    return 2;
    }
    return 0;
}


extern void sincosf(f32 deg, f32 *s, f32 *c);
extern void PSVECScale(const void *src, void *dst, f32 scale);
extern void PSVECAdd(const void *a, const void *b, void *ab);

void func_80170070(u8 *mp, u8 *param, s32 idx, VecLocal *out, f32 angle);
void func_80170070(u8 *mp, u8 *param, s32 idx, VecLocal *out, f32 angle) {
    VecLocal pos;
    VecLocal tmp;
    f32 s1, c1;
    f32 s2, c2;
    f32 s3, c3;
    f32 ang2;
    f32 px, py, pz;

    if (idx < 0) idx = 0;
    if (idx > 9) idx = 9;
    ang2 = ((f32 *)param)[idx];
    sincosf(angle, &s1, &c1);
    sincosf(ang2, &s2, &c2);

    px = *(f32 *)(param + 0x28);
    py = *(f32 *)(param + 0x2c);
    pz = *(f32 *)(param + 0x30);
    if (*(u32 *)mp & 0x02000000U) {
        px = 0.4f * px;
        py = 0.4f * py;
        pz = 0.4f * pz;
    }

    PSVECScale(mp + 0x1364, &tmp, *(f32 *)(mp + 0xbc) * (px * s1 + pz * c1));
    PSVECAdd(mp + 0x5c, &tmp, &pos);
    PSVECScale(mp + 0x1370, &tmp, py * *(f32 *)(mp + 0xc0));
    PSVECAdd(&pos, &tmp, &pos);
    PSVECScale(mp + 0x137c, &tmp, *(f32 *)(mp + 0xbc) * (px * c1 + pz * s1));
    PSVECAdd(&pos, &tmp, &pos);

    px = *(f32 *)(param + 0x34);
    if (*(u32 *)mp & 0x02000000U) {
        px = 0.4f * px;
    }
    PSVECScale(mp + 0x1364, &tmp, *(f32 *)(mp + 0xbc) * (s2 * (s1 * px)));
    PSVECAdd(&pos, &tmp, &pos);
    PSVECScale(mp + 0x137c, &tmp, *(f32 *)(mp + 0xbc) * (s2 * (c1 * px)));
    PSVECAdd(&pos, &tmp, &pos);
    PSVECScale(mp + 0x1370, &tmp, *(f32 *)(mp + 0xc0) * (px * -c2));
    PSVECAdd(&pos, &tmp, &pos);

    sincosf(90.0f + ang2, &s3, &c3);
    ang2 = *(f32 *)(param + 0x38);
    if (*(u32 *)mp & 0x02000000U) {
        ang2 = 0.4f * ang2;
    }
    PSVECScale(mp + 0x1364, &tmp, *(f32 *)(mp + 0xbc) * (s3 * (0.5f * (s1 * ang2))));
    PSVECAdd(&pos, &tmp, &pos);
    PSVECScale(mp + 0x137c, &tmp, *(f32 *)(mp + 0xbc) * (s3 * (0.5f * (c1 * ang2))));
    PSVECAdd(&pos, &tmp, &pos);
    PSVECScale(mp + 0x1370, &tmp, *(f32 *)(mp + 0xc0) * ((0.5f * ang2) * -c3));
    PSVECAdd(&pos, &tmp, &pos);

    *out = pos;
}


extern f32 reviseAngle(f32 a);
extern f64 sqrt(f64 x);

s32 func_801704bc(f32 *p1, f32 *p2, f32 *halfExt, f32 *outDist, s32 is2d, f32 padXZ, f32 padY) {
    u8 *mp = marioGetPtr();
    f32 dx = p2[0] - p1[0];
    f32 dy = p2[1] - p1[1];
    f32 dz = p2[2] - p1[2];

    if (is2d != 0) {
        f32 s, c;
        f32 proj;
        f32 limX, limY;
        sincosf(reviseAngle(90.0f + *(f32 *)(mp + 0x170)), &s, &c);
        proj = dx * s + dz * c;
        *outDist = (f32)sqrt(proj * proj + dy * dy);
        limX = 0.5f * padXZ + halfExt[0];
        if (p2[1] < p1[1]) {
            limY = halfExt[1];
        } else {
            limY = halfExt[1] + padY;
        }
        if (__fabsf(proj) < limX && __fabsf(dy) < limY) {
            return 1;
        }
    } else {
        f32 limZ, limY, limX;
        *outDist = (f32)sqrt(dz * dz + (dx * dx + dy * dy));
        limZ = 0.5f * padXZ + halfExt[2];
        if (p2[1] < p1[1]) {
            limY = halfExt[1];
        } else {
            limY = halfExt[1] + padY;
        }
        limX = 0.5f * padXZ + halfExt[0];
        if (__fabsf(dx) < limZ && __fabsf(dy) < limY && __fabsf(dz) < limX) {
            return 1;
        }
    }
    return 0;
}

extern u8 lbl_80427fd8[];
extern const char lbl_803357c0[];
extern void __assert(const char *, s32, const char *);
extern u8 *camGetPtr(s32);
void func_80170384(void);

void func_80170384(void) {
    u8 *tbl = lbl_80427fd8;
    u8 *mp = marioGetPtr();
    s32 frame;
    f32 w, h, wx;

    if (*(u16 *)(mp + 0x2c) != 0x10) {
        return;
    }
    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            tbl += 0xe8;
            break;
        case 1:
            tbl += 0x12c;
            break;
        case 2:
            tbl += 0x170;
            break;
        case 3:
            tbl += 0x1b4;
            break;
        default:
            __assert(lbl_803357c0 + 0x2f, 0x516, lbl_803357c0 + 0x3c);
            break;
    }
    {
        f32 ang = reviseAngle((*(f32 *)(mp + 0x180) - 90.0f) + *(f32 *)(camGetPtr(*(s32 *)(mp + 0x120)) + 0x180));
        frame = *(u16 *)(mp + 0x24);
        if (frame > 10) {
            frame = 9;
        }
        func_80170070(mp, tbl, frame, (VecLocal *)(mp + 0xcc0), ang);
    }
    w = *(f32 *)(tbl + 0x3c);
    h = *(f32 *)(tbl + 0x40);
    if (*(u32 *)mp & 0x02000000U) {
        w = 0.4f * w;
        h = 0.4f * h;
    }
    w = 0.5f * w;
    h = 0.5f * h;
    wx = w * *(f32 *)(mp + 0xbc);
    *(f32 *)(mp + 0xccc) = wx;
    *(f32 *)(mp + 0xcd0) = h * *(f32 *)(mp + 0xc0);
    *(f32 *)(mp + 0xcd4) = wx;
}

extern const char lbl_80335708[];
extern void __assert2(const char *, s32, const char *, const char *, ...);
void func_8016d8d4(void);
void func_8016d8d4(void) {
    __assert2(lbl_80335708, 0x1b6, lbl_80335708 + 0x12, lbl_80335708 + 0x14);
}


extern f32 func_801504e8(f32 a);
extern f64 func_8015051c(f32 a);
extern f32 func_80150764(f32 a, f32 b);
extern s32 func_8016ece4(s32 *outType);
extern void marioChgPose(const char *pose);
extern void fairySetAnim(u8 *fairy, const char *anim);
extern u32 spsndSFXOn_3D(const char *, VecLocal *);
extern s32 marioIsAnimFinished(void);
extern s32 func_80126618(void);
extern void animPoseSetLocalTime(void *pose, f32 t);
extern void func_80058700(s32 a, s32 b, f32 f1, f32 f2, f32 f3);
extern void func_801d1094(void);
extern void func_800c7944(s32 id, f32 x, f32 y, f32 z, f32 s);
extern void func_800c9798(void);

void func_8016e520(u8 *mp);
void func_8016e520(u8 *mp) {
    s32 isInit = 0;
    u8 *fairy = fairyItemIdToPtr(0xe3);

    if (*(u32 *)(mp + 0xc) & 1U) {
        s32 type;
        f32 yaw, ang, dirAng;
        u8 *m;
        isInit = 1;
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 4) &= ~1U;
        *(u32 *)mp = (*(u32 *)mp & ~0x000f0000U) | 0x80U;
        if (*(s32 *)(mp + 0x1c4) == 0) {
            *(u32 *)mp |= 0x100U;
        }

        yaw = *(f32 *)(mp + 0x180);
        m = marioGetPtr();
        ang = 0.0f;
        if (*(u32 *)(m + 8) & 0x80000000U) {
            f32 myaw = *(f32 *)(m + 0x180);
            ang = (myaw >= 90.0f && myaw <= 270.0f) ? 30.0f : -30.0f;
        }
        {
            f32 r;
            if (yaw >= 90.0f && yaw <= 270.0f) {
                r = func_801504e8(180.0f + ang);
            } else {
                r = func_801504e8(ang);
            }
            *(f32 *)(mp + 0x36c) = r;
        }

        *(f32 *)(mp + 0x44) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(s32 *)(mp + 0x1e4) = 0;
        *(s32 *)(mp + 0x1ec) = 0;

        *(s32 *)(mp + 0x1e4) = func_8016ece4(&type);
        if (*(s32 *)(mp + 0x1e4) != 0) {
            f32 yaw2 = *(f32 *)(mp + 0x180);
            f32 off2 = (*(u32 *)(marioGetPtr() + 8) & 0x80000000U) ? -30.0f : 0.0f;
            {
                f32 r;
                if (yaw2 >= 90.0f && yaw2 <= 270.0f) {
                    r = func_80150764(180.0f, off2);
                } else {
                    r = func_80150764(0.0f, off2);
                }
                *(f32 *)(mp + 0x178) = r;
            }

            yaw = *(f32 *)(mp + 0x180);
            m = marioGetPtr();
            ang = 0.0f;
            if (*(u32 *)(m + 8) & 0x80000000U) {
                f32 myaw = *(f32 *)(m + 0x180);
                ang = (myaw >= 90.0f && myaw <= 270.0f) ? 30.0f : -30.0f;
            }
            {
                f32 r;
                if (yaw >= 90.0f && yaw <= 270.0f) {
                    r = func_801504e8(180.0f + ang);
                } else {
                    r = func_801504e8(ang);
                }
                *(f32 *)(mp + 0x36c) = r;
            }

            marioChgPose(lbl_803357c0);
            if (type != 0) {
                *(s32 *)(mp + 0x368) = (type == 7) ? 3 : type;
                *(u32 *)mp |= 0x800U;
            } else {
                *(u32 *)mp &= ~0x800U;
            }
            spsndSFXOn_3D(lbl_803357c0 + 5, (VecLocal *)(marioGetPtr() + 0x5c));
            *(s32 *)(mp + 0x370) = type;
            func_80170384();
            fairySetAnim(fairy, lbl_803357c0 + 0x19);
            *(u16 *)fairy |= 0x10U;
        }

        dirAng = (*(f32 *)(mp + 0x36c) >= 90.0f && *(f32 *)(mp + 0x36c) <= 270.0f) ? 180.0f : 0.0f;
        *(f32 *)(mp + 0x180) = dirAng;
        *(f32 *)(mp + 0x184) = (f32)dirAng;
        {
            f64 dAng = func_8015051c(*(f32 *)(mp + 0x36c));
            *(f32 *)(mp + 0x174) = (f32)dAng;
            *(f32 *)(mp + 0x178) = (f32)dAng;
        }
    }

    if (!isInit) {
        s32 frame = (s32)*(f32 *)(mp + 0x44);
        s32 done = 0;

        if (*(u32 *)mp & 0x800U) {
            if (*(s32 *)(mp + 0x3c) == 0) {
                if (frame >= *(s32 *)(mp + 0x368)) {
                    frame = *(s32 *)(mp + 0x368);
                    done = 1;
                }
            } else {
                frame = *(s32 *)(mp + 0x368);
            }
        } else if (marioIsAnimFinished() != 0 && *(s32 *)(mp + 0x3c) == 0) {
            done = 1;
        }

        animPoseSetLocalTime(*(void **)(mp + 0x24c + func_80126618() * 4), (f32)frame);
        animPoseSetLocalTime(*(void **)(fairy + 0xc), (f32)frame);
        *(s16 *)(mp + 0x24) = (s16)frame;

        if (done) {
            s32 i;
            const f32 *tbl;
            s32 effId = -1;
            f32 ox, oy, rad;

            func_80058700(5, 0x118, 0.0f, 3.0f, 0.0f);
            func_801d1094();
            *(s32 *)(mp + 0x3c) = 1;
            *(s32 *)(mp + 0x1e0) = *(s32 *)(mp + 0x1e4);
            {
                u8 *p = mp;
                for (i = 0; i < *(s32 *)(mp + 0xb80); i++) {
                    *(s32 *)(p + 0xafc) = *(s32 *)(p + 0xb3c);
                    p += 4;
                }
            }
            *(s32 *)(mp + 0xb7c) = *(s32 *)(mp + 0xb80);
            *(s32 *)(mp + 0x1e8) = *(s32 *)(mp + 0x1ec);

            tbl = (const f32 *)((const u8 *)lbl_80427fd8 + *(s8 *)(mp + 0x38) * 0x2c);
            switch (*(s32 *)(mp + 0x370)) {
            case 0:
                effId = 0x16;
                ox = tbl[0] * *(f32 *)(mp + 0xbc);
                oy = tbl[1] * *(f32 *)(mp + 0xc0);
                break;
            case 4:
                effId = 0x15;
                ox = tbl[8] * *(f32 *)(mp + 0xbc);
                oy = tbl[9] * *(f32 *)(mp + 0xc0);
                break;
            case 5:
                effId = 0x15;
                ox = tbl[6] * *(f32 *)(mp + 0xbc);
                oy = tbl[7] * *(f32 *)(mp + 0xc0);
                break;
            case 6:
                effId = 0x15;
                ox = tbl[4] * *(f32 *)(mp + 0xbc);
                oy = tbl[5] * *(f32 *)(mp + 0xc0);
                break;
            case 7:
                effId = 0x16;
                ox = tbl[2] * *(f32 *)(mp + 0xbc);
                oy = tbl[3] * *(f32 *)(mp + 0xc0);
                break;
            }

            rad = func_80150764(*(f32 *)(mp + 0x184), 0.0f);
            if (effId > 0) {
                f32 oz = tbl[10];
                f32 s, c;
                VecLocal tmp, pos;
                if (*(u32 *)mp & 0x02000000U) {
                    ox = 0.4f * ox;
                    oy = 0.4f * oy;
                    oz = 0.4f * oz;
                }
                sincosf(rad, &s, &c);
                PSVECScale(mp + 0x1364, &tmp, ox * s);
                PSVECAdd(mp + 0x5c, &tmp, &pos);
                PSVECScale(mp + 0x1370, &tmp, oy);
                PSVECAdd(&pos, &tmp, &pos);
                PSVECScale(mp + 0x137c, &tmp, ox * c);
                PSVECAdd(&pos, &tmp, &pos);
                func_800c7944(effId, pos.x, pos.y, pos.z, oz);
            }
            func_800c9798();
            spsndSFXOn_3D(lbl_803357c0 + 0x1d, (VecLocal *)(marioGetPtr() + 0x5c));
        }

        *(f32 *)(mp + 0x44) += 1.0f;
        if (*(f32 *)(mp + 0x44) <= 20.0f) {
        } else {
            *(u32 *)mp &= ~0x180U;
            marioChgMot(0);
            *(u16 *)fairy &= ~0x10U;
        }
    }
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern const char lbl_80335708[];
extern void __assert2(const char *, s32, const char *, const char *, ...);
s32 func_8016d898(void);

s32 func_8016d898(void) {
    __assert2(lbl_80335708, 0x1b1, lbl_80335708 + 0x12, lbl_80335708 + 0x14);
    return 0;
}

extern void marioChgPose(const char *);
extern f32 func_80150688(f32);
extern f32 func_801317a0(void);
extern f32 func_801318f8(void);
extern void marioGravityDotProduct(const VecLocal *, VecLocal *);
extern f32 PSVECDotProduct(const VecLocal *, const VecLocal *);
extern void marioApplyGravity(const VecLocal *, VecLocal *);
extern void func_8023cfe8(s32, s32, s32);
extern f32 marioGameGetSpeedScale(void);
extern void fairySetAnim(u8 *, const char *);
extern s32 func_8011ea48(u8 *);
extern s32 seqGetSeq(void);
extern u32 spsndSFXOn_3D(const char *, VecLocal *);
extern s32 func_801487b0(void);
extern s32 func_8015166c(void);
extern void PSVECSubtract(const VecLocal *, const VecLocal *, VecLocal *);
extern s32 spsndSFX_chk(u32);
extern void func_800c015c(s32);
extern void func_801561d4(s32, s32);
extern void marioChgMotCharAbility(void);
void func_8016d950(u8 *mp);
void func_8016d950(u8 *mp) {
    VecLocal tmp2;
    VecLocal tmp;
    VecLocal pos1;
    VecLocal pos2;
    VecLocal targetGrav1;
    VecLocal gravPos1;
    VecLocal targetGrav2;
    VecLocal gravPos2;
    f32 s;
    f32 c;
    f32 dist;
    u8 *fairy;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        if (*(s32 *)(mp + 0x1c4) == 0) {
            *(u32 *)mp |= 0x100U;
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        marioChgPose(lbl_80335708 + 0x23);
        *(s32 *)(mp + 0x3c) = 0;
        *(s32 *)(mp + 0x368) = 0;
        *(s32 *)(mp + 0x370) = -1;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x374) = 0;
        *(s32 *)(mp + 0x378) = 0;
    }

    sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
    dist = 0.4f * func_801317a0();
    PSVECScale((const VecLocal *)(mp + 0x1364), &tmp, -dist * s);
    PSVECAdd((const VecLocal *)(mp + 0x5c), &tmp, &tmp2);
    PSVECScale((const VecLocal *)(mp + 0x1370), &tmp, 1.5f * func_801318f8());
    PSVECAdd(&tmp2, &tmp, &tmp2);
    PSVECScale((const VecLocal *)(mp + 0x137c), &tmp, -dist * c);
    PSVECAdd(&tmp2, &tmp, &pos1);

    sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
    if ((s32)*(u8 *)(mp + 0x38) == 2) {
        dist = 0.6f * func_801317a0();
    } else {
        dist = 0.4f * func_801317a0();
    }
    marioGravityDotProduct((const VecLocal *)(mp + 0x5c), &gravPos1);
    targetGrav1.x = gravPos1.x + dist * s;
    targetGrav1.z = gravPos1.z + dist * c;
    targetGrav1.y = PSVECDotProduct((const VecLocal *)(mp + 0x1370), &pos1);
    marioApplyGravity(&targetGrav1, &pos2);

    fairy = fairyItemIdToPtr(0xe5);
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            fairyEnterRunMode(fairy, 1);
            *(VecLocal *)(fairy + 0xb0) = *(VecLocal *)(fairy + 0x48);
            func_8023cfe8(0, 0x32, 0x1f4);
            func_8023cfe8(1, 0x32, 0x1f4);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 1:
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) >= 10.0f) {
                *(VecLocal *)(fairy + 0x48) = pos1;
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                f32 t = *(f32 *)(mp + 0x44) / 10.0f;
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (pos1.x - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (pos1.y - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (pos1.z - *(f32 *)(fairy + 0xb8));
            }
            break;
        case 2:
            fairySetAnim(fairy, lbl_80335708 + 0x28);
            *(VecLocal *)(fairy + 0x48) = pos1;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 3:
            *(VecLocal *)(fairy + 0x48) = pos1;
            if (func_8011ea48(fairy) != 0) {
                *(s32 *)(mp + 0x3c) = 0xa;
            }
            break;
        case 0xa: {
            const char *sfx;
            fairySetAnim(fairy, lbl_80335708 + 0x2c);
            *(VecLocal *)(fairy + 0xb0) = *(VecLocal *)(fairy + 0x48);
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                dist = 0.6f * func_801317a0();
            } else {
                dist = 0.4f * func_801317a0();
            }
            marioGravityDotProduct((const VecLocal *)(mp + 0x5c), &gravPos2);
            targetGrav2.x = gravPos2.x + dist * s;
            targetGrav2.z = gravPos2.z + dist * c;
            targetGrav2.y = PSVECDotProduct((const VecLocal *)(mp + 0x1370), (const VecLocal *)(fairy + 0xb0));
            marioApplyGravity(&targetGrav2, (VecLocal *)(fairy + 0xbc));
            *(s32 *)(mp + 0x368) = 1;
            *(f32 *)(mp + 0x36c) = 0.0f;
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    *(f32 *)(mp + 0x44) = 290.0f;
                    sfx = lbl_80335708 + 0x30;
                    break;
                case 1:
                    *(f32 *)(mp + 0x44) = 290.0f;
                    sfx = lbl_80335708 + 0x47;
                    break;
                case 2:
                    *(f32 *)(mp + 0x44) = 400.0f;
                    sfx = lbl_80335708 + 0x5e;
                    break;
                case 3:
                    *(f32 *)(mp + 0x44) = 310.0f;
                    sfx = lbl_80335708 + 0x75;
                    break;
            }
            if (seqGetSeq() == 2) {
                *(u32 *)(mp + 0x370) = spsndSFXOn_3D(sfx, (VecLocal *)(mp + 0x5c));
            }
            *(s32 *)(mp + 0x3c) += 1;
            /* fallthrough */
        }
        case 0xb: {
            s32 cancel = 0;
            if (func_801487b0() != 0) {
                cancel = 2;
            } else if (func_8015166c() != 0 || *(s32 *)(mp + 0x374) != 0) {
                cancel = 1;
            }
            if (cancel > 0) {
                *(s32 *)(mp + 0x368) = 0;
                fairySetAnim(fairy, lbl_80335708 + 0x8c);
                spsndSFXOff(*(u32 *)(mp + 0x370));
                *(s32 *)(mp + 0x370) = -1;
                *(s32 *)(mp + 0x378) = 1;
                *(s32 *)(mp + 0x3c) = 0x1e;
                PSVECSubtract((const VecLocal *)(fairy + 0x48), (const VecLocal *)(mp + 0x5c), &tmp);
                *(f32 *)(fairy + 0xb0) = PSVECDotProduct((const VecLocal *)(mp + 0x1364), &tmp);
                *(f32 *)(fairy + 0xb4) = PSVECDotProduct((const VecLocal *)(mp + 0x1370), &tmp);
                *(f32 *)(fairy + 0xb8) = PSVECDotProduct((const VecLocal *)(mp + 0x137c), &tmp);
                if (cancel == 2) {
                    *(u32 *)(mp + 0xc) |= 0x00800000U;
                }
                break;
            }
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f && spsndSFX_chk(*(u32 *)(mp + 0x370)) != 0) {
                break;
            }
            PSVECSubtract((const VecLocal *)(fairy + 0x48), (const VecLocal *)(mp + 0x5c), &tmp);
            *(f32 *)(fairy + 0xb0) = PSVECDotProduct((const VecLocal *)(mp + 0x1364), &tmp);
            *(f32 *)(fairy + 0xb4) = PSVECDotProduct((const VecLocal *)(mp + 0x1370), &tmp);
            *(f32 *)(fairy + 0xb8) = PSVECDotProduct((const VecLocal *)(mp + 0x137c), &tmp);
            *(s32 *)(mp + 0x368) = 0;
            fairySetAnim(fairy, lbl_80335708 + 0x8c);
            *(s32 *)(mp + 0x3c) = 0x14;
            /* fallthrough */
        }
        case 0x14:
            if (seqGetSeq() == 2) {
                func_800c015c(3);
                spsndSFXOn_3D(lbl_80335708 + 0x90, (VecLocal *)(mp + 0x5c));
            }
            *(f32 *)(mp + 0x44) = 60.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0x15:
            PSVECScale((const VecLocal *)(mp + 0x1364), &tmp, *(f32 *)(fairy + 0xb0));
            PSVECAdd((const VecLocal *)(mp + 0x5c), &tmp, (VecLocal *)(fairy + 0x48));
            PSVECScale((const VecLocal *)(mp + 0x1370), &tmp, *(f32 *)(fairy + 0xb4));
            PSVECAdd((const VecLocal *)(fairy + 0x48), &tmp, (VecLocal *)(fairy + 0x48));
            PSVECScale((const VecLocal *)(mp + 0x137c), &tmp, *(f32 *)(fairy + 0xb8));
            PSVECAdd((const VecLocal *)(fairy + 0x48), &tmp, (VecLocal *)(fairy + 0x48));
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            func_801561d4(2, 8);
            func_801561d4(8, 8);
            func_801561d4(4, 8);
            func_801561d4(0x10, 8);
            *(s32 *)(mp + 0x3c) = 0x1e;
            /* fallthrough */
        case 0x1e:
            PSVECScale((const VecLocal *)(mp + 0x1364), &tmp, *(f32 *)(fairy + 0xb0));
            PSVECAdd((const VecLocal *)(mp + 0x5c), &tmp, (VecLocal *)(fairy + 0x48));
            PSVECScale((const VecLocal *)(mp + 0x1370), &tmp, *(f32 *)(fairy + 0xb4));
            PSVECAdd((const VecLocal *)(fairy + 0x48), &tmp, (VecLocal *)(fairy + 0x48));
            PSVECScale((const VecLocal *)(mp + 0x137c), &tmp, *(f32 *)(fairy + 0xb8));
            PSVECAdd((const VecLocal *)(fairy + 0x48), &tmp, (VecLocal *)(fairy + 0x48));
            if (func_8011ea48(fairy) != 0) {
                fairyEnterRunMode(fairy, 2);
                *(u32 *)mp &= ~0x100U;
                if (*(u32 *)(mp + 0xc) & 0x00100000U) {
                    *(u32 *)(mp + 0xc) &= ~0x00100000U;
                    marioChgMot(0x47);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 0xc) & 0x00200000U) {
                    *(u32 *)(mp + 0xc) &= ~0x00200000U;
                    marioChgMot(0x48);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 0xc) & 0x00800000U) {
                    *(u32 *)(mp + 0xc) &= ~0x00800000U;
                    marioChgMotCharAbility();
                } else {
                    marioChgMot(0);
                }
            }
            break;
    }

    if (*(s32 *)(mp + 0x368) > 0) {
        *(VecLocal *)(fairy + 0xb0) = pos1;
        *(VecLocal *)(fairy + 0xbc) = pos2;
    }
    switch (*(s32 *)(mp + 0x368)) {
            case 0:
                break;
            case 1:
                *(f32 *)(mp + 0x36c) += marioGameGetSpeedScale();
                if (*(f32 *)(mp + 0x36c) >= 60.0f) {
                    *(VecLocal *)(fairy + 0x48) = *(VecLocal *)(fairy + 0xbc);
                    *(s32 *)(mp + 0x368) = 2;
                    *(f32 *)(mp + 0x36c) = 60.0f;
                } else {
                    f32 t = *(f32 *)(mp + 0x36c) / 60.0f;
                    *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (*(f32 *)(fairy + 0xbc) - *(f32 *)(fairy + 0xb0));
                    *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (*(f32 *)(fairy + 0xc0) - *(f32 *)(fairy + 0xb4));
                    *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (*(f32 *)(fairy + 0xc4) - *(f32 *)(fairy + 0xb8));
                }
                break;
            case 2:
                *(f32 *)(mp + 0x36c) += marioGameGetSpeedScale();
                if (*(f32 *)(mp + 0x36c) >= 120.0f) {
                    *(VecLocal *)(fairy + 0x48) = *(VecLocal *)(fairy + 0xb0);
                    *(s32 *)(mp + 0x368) = 1;
                    *(f32 *)(mp + 0x36c) = 0.0f;
                } else {
                    f32 t = (*(f32 *)(mp + 0x36c) - 60.0f) / 60.0f;
                    *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xbc) + t * (*(f32 *)(fairy + 0xb0) - *(f32 *)(fairy + 0xbc));
                    *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xc0) + t * (*(f32 *)(fairy + 0xb4) - *(f32 *)(fairy + 0xc0));
                    *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xc4) + t * (*(f32 *)(fairy + 0xb8) - *(f32 *)(fairy + 0xc4));
                }
                break;
    }
}


extern char lbl_80335800[];
extern u8 lbl_804281d0[];
extern u8 lbl_80428238[];
extern void func_801502bc(void);
extern f64 func_8015051c(f32);
extern void func_80173c98(void);
extern void func_80174fec(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801513a4(void);
extern void func_80148c28(void *, s32, s32);
extern void func_801444d0(void *);
extern void func_8013672c(void);
extern void func_80144bbc(f32, f32, f32, f32);
extern f32 marioGetScale(void);
extern void func_801442b4(void *);
extern void * func_80134dd8(void *, void *, void *, f32, f32);
extern void * evtEntryType(void *, s32, s32, s32);
extern void func_801d1064(void);
extern s32 func_8015161c(void);
extern s32 func_801515f4(void);

static inline void mfo_play_sfx_07d8(void) {
    u8 * m = (u8 *)marioGetPtr();
    if (*(u32 *)(m + 0x350) == 0xffffffffU) {
        const char * sfx;
        switch (*(s8 *)(m + 0x38)) {
            case 0: sfx = lbl_80335800 + 5; break;
            case 1: sfx = lbl_80335800 + 0x1f; break;
            case 2: sfx = lbl_80335800 + 0x39; break;
            case 3: sfx = lbl_80335800 + 0x53; break;
        }
        *(u32 *)(m + 0x350) = ((u32 (*)(const char *, void *))spsndSFXOn_3D)(sfx, m + 0x5c);
    }
}

static inline void mfo_exit_07d8(void) {
    u8 * m = (u8 *)marioGetPtr();
    if (*(u32 *)(m + 4) & 0x00400000U) {
        *(u32 *)m &= ~0x000f0000U;
        *(u32 *)(m + 4) &= ~1U;
        marioClearJumpPara(m + 0xcd8);
        marioChgMot(0x46);
    } else {
        u8 * f;
        u8 * m2;
        VecLocal z1 = { 0.0f, 0.0f, 0.0f };
        VecLocal z2 = { 0.0f, 0.0f, 0.0f };
        marioChgMotSub(0, 0);
        f = (u8 *)fairyItemIdToPtr(0xe0);
        marioOfsRotReset();
        *(f32 *)(m + 0x50) = 0.0f;
        *(f32 *)(m + 0x54) = 0.0f;
        *(u32 *)m &= ~0x000f0000U;
        *(u32 *)(m + 4) &= ~1U;
        marioClearJumpPara(m + 0xcd8);
        *(u32 *)m &= ~0x00000080U;
        m2 = (u8 *)marioGetPtr();
        if (*(u32 *)(m2 + 0x350) != 0xffffffffU) {
            ((void (*)(u32))spsndSFXOff)(*(u32 *)(m2 + 0x350));
            *(u32 *)(m2 + 0x350) = 0xffffffffU;
        }
        if (*(u32 *)(m2 + 0x354) != 0xffffffffU) {
            ((void (*)(u32))spsndSFXOff)(*(u32 *)(m2 + 0x354));
            *(u32 *)(m2 + 0x354) = 0xffffffffU;
        }
        *(u16 *)f &= ~0x0010;
        *(f32 *)(f + 0x8c) = z1.x;
        *(f32 *)(f + 0x90) = z1.y;
        *(f32 *)(f + 0x94) = z1.z;
        *(f32 *)(f + 0x98) = z2.x;
        *(f32 *)(f + 0x9c) = z2.y;
        *(f32 *)(f + 0xa0) = z2.z;
        fairyEnterRunMode(f, 2);
    }
}

#pragma warn_implicitconv off
void func_801707d8(void * mpArg);
void func_801707d8(void * mpArg) {
    u8 * jp = (u8 *)mpArg + 0xcd8;
    u8 * fairy;
    u8 * mp = (u8 *)mpArg;
    VecLocal tmpVec;

    if (*(u32 *)(mp + 0xc) & 1U) {
        u8 * m;
        s32 rev;
        *(u32 *)(mp + 0xc) &= ~1U;
        m = (u8 *)marioGetPtr();
        *(u32 *)m = (*(u32 *)m & ~0x000f0000U) | 0x80U;
        *(u32 *)(m + 4) = (*(u32 *)(m + 4) & ~1U) | 0x20000000U;
        func_801502bc();
        rev = 0;
        if (*(f32 *)(m + 0x184) >= 90.0f && *(f32 *)(m + 0x184) <= 270.0f) {
            rev = 1;
        }
        {
            f64 d = func_8015051c(rev ? 180.0f : 0.0f);
            *(f32 *)(m + 0x174) = d;
            *(f32 *)(m + 0x178) = (f32)d;
        }
        m = (u8 *)marioGetPtr();
        *(s32 *)(m + 0x350) = -1;
        *(s32 *)(m + 0x354) = -1;
        if (*(u16 *)(mp + 0x2e) == 0x46) {
            if (*(s32 *)(mp + 0x1c4) != 0) {
                *(s32 *)(mp + 0x3c) = 40;
            } else if (((s32 (*)(s32))func_80171b3c)(1) != 0) {
                *(s32 *)(mp + 0x3c) = 40;
            } else {
                *(s32 *)(mp + 0x3c) = 10;
            }
        } else if (*(u16 *)(mp + 0x2e) == 0x45) {
            *(s32 *)(mp + 0x3c) = 10;
        } else if (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0) {
            *(s32 *)(mp + 0x3c) = 0;
        } else {
            *(s32 *)(mp + 0x3c) = 10;
        }
    }

    fairy = (u8 *)fairyItemIdToPtr(0xe0);

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(u32 *)mp &= ~0x00000080U;
            func_80173c98();
            marioChgPose(lbl_80335800);
            func_80174fec();
            (*(s32 *)(mp + 0x3c))++;
            /* fallthrough */
        case 1:
            if ((marioKeyOffChk() == 0 || marioCtrlOffChk() == 0) && !(*(u32 *)mp & 0x00000010U)) {
                func_80148c28(mp, func_801513a4() != 0 ? 2 : 1, 1);
            }
            func_801444d0(jp);
            *(f32 *)(mp + 0x50) += marioGameGetSpeedScale();
            func_8013672c();
            if (*(f32 *)(jp + 0) >= *(f32 *)(jp + 4) || *(f32 *)(jp + 0x30) >= 75.0f || *(s32 *)(mp + 0x1d4) != 0) {
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, *(f32 *)(jp + 8));
                PSVECAdd((VecLocal *)(mp + 0x5c), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x5c));
                *(u32 *)mp = ((*(u32 *)mp | 0x80U) & ~0x000f0000U) | 0x00020000U;
                *(u32 *)(mp + 4) &= ~1U;
                *(s32 *)(mp + 0x3c) = 10;
            } else {
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, *(f32 *)(jp + 8));
                PSVECAdd((VecLocal *)(mp + 0x5c), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x5c));
            }
            break;
        case 10: {
            f32 v0 = 5.199999809265137f * *(f32 *)(mp + 0xc0);
            f32 acc = -0.41999998688697815f * *(f32 *)(mp + 0xc0);
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            if (*(u32 *)mp & 0x02000000U) {
                v0 = 0.4000000059604645f * v0;
                acc = 0.4000000059604645f * acc;
            }
            func_80144bbc(v0, acc, 0.0f, 0.0f);
            if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, (((-2.0f * marioGetScale()) / 2.0f) * *(f32 *)(mp + 0xc0)));
                PSVECAdd((VecLocal *)(mp + 0x5c), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x5c));
            }
            {
                f32 h;
                if ((s32)*(u8 *)(mp + 0x38) == 2) {
                    h = (22.0f * marioGetScale()) * 0.5f;
                } else {
                    h = (14.0f * marioGetScale()) * 0.5f;
                }
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, h * *(f32 *)(mp + 0xc0));
                *(f32 *)(mp + 0xa4) = tmpVec.x;
                *(f32 *)(mp + 0xa8) = tmpVec.y;
                *(f32 *)(mp + 0xac) = tmpVec.z;
                {
                    VecLocal z = { 0.0f, 0.0f, 0.0f };
                    *(f32 *)(mp + 0x98) = z.x;
                    *(f32 *)(mp + 0x9c) = z.y;
                    *(f32 *)(mp + 0xa0) = z.z;
                }
                *(f32 *)(mp + 0x368) = 0.0f;
            }
            mfo_play_sfx_07d8();
            marioChgPose(lbl_80335800 + 0x6d);
            *(u32 *)mp |= 0x00020000U;
            fairySetAnim(fairy, lbl_80335800 + 0x73);
            *(u16 *)fairy |= 0x0010;
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 11: {
            f32 prevY, t, y;
            *(f32 *)(mp + 0x368) += 20.0f * marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x368) >= 360.0f) {
                *(f32 *)(mp + 0x368) = 360.0f;
            }
            prevY = *(f32 *)(jp + 0x30);
            t = *(f32 *)(jp + 0) + marioGameGetSpeedScale();
            *(f32 *)(jp + 0) = t;
            y = *(f32 *)(jp + 0xc) * t + 0.5f * ((1.0f + t) * (*(f32 *)(jp + 0x10) * t));
            *(f32 *)(jp + 0x30) = y;
            *(f32 *)(jp + 8) = y - prevY;
            if (*(s32 *)(mp + 0x1d4) == 0) {
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, *(f32 *)(jp + 8));
                PSVECAdd((VecLocal *)(mp + 0x98), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x98));
            }
            if (*(f32 *)(mp + 0x368) == 360.0f && *(f32 *)(jp + 0) >= *(f32 *)(jp + 4)) {
                func_80144bbc(2.0f, -1.399999976158142f, 0.0f, 0.0f);
                *(f32 *)(mp + 0x44) = 5.0f;
                (*(s32 *)(mp + 0x3c))++;
            }
            switch (((s32 (*)(s32))func_80171b3c)(0)) {
                case 1:
                    return;
                case 2:
                    mfo_exit_07d8();
                    return;
            }
            break;
        }
        case 12:
            if (*(f32 *)(jp + 0) <= *(f32 *)(jp + 4)) {
                f32 prevY = *(f32 *)(jp + 0x30);
                f32 t = *(f32 *)(jp + 0) + marioGameGetSpeedScale();
                f32 y;
                *(f32 *)(jp + 0) = t;
                y = *(f32 *)(jp + 0xc) * t + 0.5f * ((1.0f + t) * (*(f32 *)(jp + 0x10) * t));
                *(f32 *)(jp + 0x30) = y;
                *(f32 *)(jp + 8) = y - prevY;
                if (*(s32 *)(mp + 0x1d4) == 0) {
                    PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, *(f32 *)(jp + 8));
                    PSVECAdd((VecLocal *)(mp + 0x98), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x98));
                }
            }
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 20;
            }
            switch (((s32 (*)(s32))func_80171b3c)(0)) {
                case 1:
                    return;
                case 2:
                    mfo_exit_07d8();
                    return;
            }
            break;
        case 20:
            *(f32 *)(mp + 0x368) += 22.5f * marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x368) >= 360.0f) {
                *(u32 *)mp = (*(u32 *)mp & ~0x00010000U) | 0x00020000U;
                func_80144bbc(-3.474400043487549f, -3.474400043487549f, 0.47040000557899475f, -1.1904000043869019f);
                *(s32 *)(mp + 0x3c) = 30;
                *(f32 *)(mp + 0x368) = 0.0f;
            }
            switch (((s32 (*)(s32))func_80171b3c)(0)) {
                case 1:
                    return;
                case 2:
                    mfo_exit_07d8();
                    return;
            }
            break;
        case 30:
            *(f32 *)(mp + 0x44) = 12.0f;
            fairyEnterRunMode(fairy, 1);
            *(u16 *)fairy &= ~0x0010;
            fairySetAnim(fairy, lbl_80335800 + 0x77);
            *(u16 *)fairy |= 0x0010;
            (*(s32 *)(mp + 0x3c))++;
            /* fallthrough */
        case 31: {
            VecLocal hitPos;
            s32 unkC, unk8;
            void * hit;
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            func_801442b4(jp);
            hit = func_80134dd8(&hitPos, &unkC, &unk8, *(f32 *)(jp + 8), *(f32 *)(jp + 8));
            if (hit != 0) {
                VecLocal z1 = { 0.0f, 0.0f, 0.0f };
                VecLocal z2 = { 0.0f, 0.0f, 0.0f };
                u32 attr;
                *(u16 *)(mp + 0x2c) = 0xf;
                *(void **)(mp + 0x1c4) = hit;
                *(s32 *)(mp + 0x1c8) = 0;
                *(f32 *)(mp + 0x5c) = hitPos.x;
                *(f32 *)(mp + 0x60) = hitPos.y;
                *(f32 *)(mp + 0x64) = hitPos.z;
                *(f32 *)(mp + 0x368) = 0.0f;
                *(f32 *)(mp + 0x50) = 0.0f;
                *(f32 *)(mp + 0x54) = 0.0f;
                *(f32 *)(mp + 0xa4) = z1.x;
                *(f32 *)(mp + 0xa8) = z1.y;
                *(f32 *)(mp + 0xac) = z1.z;
                *(f32 *)(mp + 0x98) = z2.x;
                *(f32 *)(mp + 0x9c) = z2.y;
                *(f32 *)(mp + 0xa0) = z2.z;
                marioChgPose(lbl_80335800 + 0x7b);
                attr = ((u32 (*)(void *))hitGetAttr)(hit);
                if (attr & 2U) {
                    if (func_8012b218(1) == 2) {
                        func_80160914(*(f32 *)(mp + 0x60));
                        marioChgMot(0x15);
                        return;
                    }
                } else if (attr & 4U) {
                    if (func_8012b218(0) == 2) {
                        func_80160914(*(f32 *)(mp + 0x60));
                        marioChgMot(0x15);
                        return;
                    }
                } else if (!(attr & 0x00002000U) && !(*(u16 *)hit & 2U)) {
                    const char * sfx;
                    u8 * m;
                    void * ev;
                    switch (*(s8 *)(mp + 0x38)) {
                        case 0: sfx = lbl_80335800 + 0x81; break;
                        case 1: sfx = lbl_80335800 + 0x96; break;
                        case 2: sfx = lbl_80335800 + 0xab; break;
                        case 3: sfx = lbl_80335800 + 0xc0; break;
                    }
                    spsndSFXOn_3D(sfx, (VecLocal *)(mp + 0x5c));
                    m = (u8 *)marioGetPtr();
                    {
                        void * scr = lbl_804281d0;
                        if (*(u32 *)m & 0x02000000U) {
                            scr = lbl_80428238;
                        }
                        ev = evtEntryType(scr, 0, 0, 0);
                    }
                    *(s32 *)((u8 *)ev + 0x98) = 5;
                    func_801d1064();
                }
                *(u16 *)fairy &= ~0x0010;
                fairySetAnim(fairy, lbl_80335800 + 0xd5);
                *(u16 *)fairy |= 0x0010;
                *(f32 *)(mp + 0x44) = 20.0f;
                (*(s32 *)(mp + 0x3c))++;
            } else if (func_8015161c() != 0) {
                *(f32 *)(mp + 0x44) = 0.0f;
                (*(s32 *)(mp + 0x3c))++;
            } else {
                PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, *(f32 *)(jp + 8));
                PSVECAdd((VecLocal *)(mp + 0x5c), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0x5c));
                PSVECAdd((VecLocal *)(fairy + 0x48), (VecLocal *)&tmpVec, (VecLocal *)(fairy + 0x48));
            }
            break;
        }
        case 32:
            if (((s32 (*)(s32))func_80171b3c)(0) == 1) {
                return;
            }
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            *(u32 *)(mp + 8) &= ~4U;
            *(u32 *)mp &= ~0x80U;
            mfo_exit_07d8();
            *(u16 *)fairy &= ~0x0010;
            fairyEnterRunMode(fairy, 2);
            if (!(*(u32 *)(mp + 4) & 0x00400000U) && *(s32 *)(mp + 0x1c4) != 0 && func_801515f4() != 0) {
                ((void (*)(s32, s32))func_801706dc)(0xe0, 0x400);
            }
            break;
        case 40: {
            f32 h;
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                h = (22.0f * marioGetScale()) * 0.5f;
            } else {
                h = (14.0f * marioGetScale()) * 0.5f;
            }
            PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)&tmpVec, h * *(f32 *)(mp + 0xc0));
            PSVECAdd((VecLocal *)(mp + 0xa4), (VecLocal *)&tmpVec, (VecLocal *)(mp + 0xa4));
            switch (*(s8 *)(mp + 0x38)) {
                case 0: PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)(mp + 0x98), 6.0f); break;
                case 1: PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)(mp + 0x98), 0.0f); break;
                case 2: PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)(mp + 0x98), 8.0f); break;
                case 3: PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)(mp + 0x98), 5.0f); break;
            }
            *(f32 *)(mp + 0x368) = 0.0f;
            mfo_play_sfx_07d8();
            marioChgPose(lbl_80335800 + 0x6d);
            fairySetAnim(fairy, lbl_80335800 + 0x73);
            *(u16 *)fairy |= 0x0010;
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 41:
            *(f32 *)(mp + 0x368) += 20.0f * marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x368) >= 360.0f) {
                *(f32 *)(mp + 0x368) = 360.0f;
                *(f32 *)(mp + 0x44) = 5.0f;
                (*(s32 *)(mp + 0x3c))++;
            }
            break;
        case 42:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(u32 *)(mp + 8) &= ~4U;
                *(u32 *)mp &= ~0x80U;
                mfo_exit_07d8();
                *(u16 *)fairy &= ~0x0010;
            }
            break;
    }

    if (*(s32 *)(mp + 0x3c) > 10) {
        f32 sc;
        if ((s32)*(u8 *)(mp + 0x38) != 1) {
            if (*(s32 *)(mp + 0x1360) == 1 || *(s32 *)(mp + 0x1360) == 2) {
                *(f32 *)(mp + 0xb8) = -*(f32 *)(mp + 0x368);
            } else {
                *(f32 *)(mp + 0xb8) = *(f32 *)(mp + 0x368);
            }
        } else {
            *(f32 *)(mp + 0xb4) = *(f32 *)(mp + 0x368);
        }
        sc = 12.0f;
        if (*(u32 *)mp & 0x02000000U) {
            sc = 0.4000000059604645f * sc;
        }
        *(f32 *)(fairy + 0x94) = *(f32 *)(mp + 0x368);
        PSVECScale((VecLocal *)(mp + 0x1370), (VecLocal *)(fairy + 0x98), sc);
    }

    if (*(f32 *)(mp + 0x50) != 0.0f) {
        *(f32 *)(mp + 0x134) = 0.0f;
        *(f32 *)(mp + 0x138) = 0.0f;
        *(f32 *)(mp + 0x13c) = 0.0f;
    }
}

typedef struct {
    u32 unk0;
    u32 mask;
    u32 unk8;
    VecLocal pos;
    VecLocal dir;
    VecLocal hitPos;
    VecLocal hitNorm;
    f32 dist;
    u32 flag40;
    void *hitObj;
} MfoHitEntry;

typedef struct {
    u8 pad0[0xb3c];
    void *hitObjs[16];
    s32 countB7C;
    s32 countB80;
    VecLocal hitPos[16];
} MfoMarioHit;

extern f32 lbl_80428088[];
extern f32 lbl_804280a4[];
extern void PSVECNormalize(const VecLocal *src, VecLocal *dst);
extern f32 PSVecMag(const VecLocal *v);
extern f64 cos(f64 x);
extern s32 marioCheck3d(void);
extern f32 func_801318bc(void);
extern void func_800710b4(MfoHitEntry *arr, s32 count, s32 (*cb)(u8 *, u8 *), f32 dist);
extern void hitCheckVecFilter2(MfoHitEntry *arr, s32 count, s32 (*cb)(u8 *, u8 *), VecLocal *vec, f32 dist);

s32 func_8016ece4(s32 *outType) {
    MfoHitEntry arr1[16];
    MfoHitEntry arr2[16];
    VecLocal vPos;
    VecLocal vDir;
    VecLocal vDir2;
    VecLocal vFwd;
    VecLocal vOff;
    VecLocal vTmp;
    f32 sinVal;
    f32 cosVal;
    f32 *tbl;
    void *ret;
    u8 *mp = marioGetPtr();
    MfoMarioHit *mh = (MfoMarioHit *)mp;
    u32 mask;
    s32 i;
    s32 j;
    f32 mag;
    f32 cur;
    f32 step = 25.0f;
    f32 ang;
    f32 deg2;
    f32 rad;
    f32 marioH;
    f32 ox;
    f32 oy;
    f32 oz;
    f32 cAng;
    f32 len;
    s32 count;

    tbl = lbl_80428088;
    if ((s32)*(u8 *)(mp + 0x38) == 2) {
        tbl = lbl_804280a4;
    }

    arr2[0].flag40 = 0;
    arr1[0].flag40 = 0;
    {
        s32 is3d = marioCheck3d();
        mask = 0x40000000U;
        if (is3d == 0) {
            mask = 0x20000000U;
        }
    }
    arr2[0].mask = mask;
    arr1[0].mask = mask;
    for (i = 1; i < 16; i++) {
        arr1[i].flag40 = arr2[i].flag40 = arr1[0].flag40;
        arr1[i].mask = arr2[i].mask = arr1[0].mask;
    }

    ret = NULL;
    *outType = (s32)ret;
    ang = *(f32 *)(mp + 0x180);
    deg2 = (*(u32 *)(marioGetPtr() + 8) & 0x80000000U) ? -20.0f : 0.0f;
    if (ang >= 90.0f && ang <= 270.0f) {
        rad = func_80150764(180.0f, deg2);
    } else {
        rad = func_80150764(0.0f, deg2);
    }
    sincosf(rad, &sinVal, &cosVal);
    PSVECScale((VecLocal *)(mp + 0x1364), &vFwd, sinVal);
    PSVECScale((VecLocal *)(mp + 0x137c), &vTmp, cosVal);
    PSVECAdd(&vFwd, &vTmp, &vFwd);

    marioH = func_801318bc();
    ox = tbl[0] * *(f32 *)(mp + 0xbc);
    oy = tbl[1] * *(f32 *)(mp + 0xc0);
    oz = tbl[2] * *(f32 *)(mp + 0xc4);
    if (*(u32 *)mp & 0x02000000U) {
        ox = 0.4f * ox;
        oy = 0.4f * oy;
        oz = 0.4f * oz;
    }
    PSVECScale((VecLocal *)(mp + 0x1364), &vOff, ox);
    PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, oy);
    PSVECAdd(&vOff, &vTmp, &vOff);
    PSVECScale((VecLocal *)(mp + 0x137c), &vTmp, oz);
    PSVECAdd(&vOff, &vTmp, &vOff);

    {
        f32 d180 = 180.0f;
        cAng = -(f32)cos((3.1415927f * d180) / d180);
    }
    if (*(u32 *)mp & 0x02000000U) {
        len = 0.4f * tbl[3];
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, 1.6f + marioH);
    } else {
        len = tbl[3];
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, 4.0f + marioH);
    }
    PSVECAdd((VecLocal *)(mp + 0x5c), &vTmp, &vPos);
    PSVECAdd(&vPos, &vOff, &vPos);
    PSVECScale(&vFwd, &vDir, len * *(f32 *)(mp + 0xbc));
    PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, *(f32 *)(mp + 0xc0) * (cAng * len));
    PSVECAdd(&vDir, &vTmp, &vDir);
    mag = PSVecMag(&vDir);
    PSVECNormalize(&vDir, &vDir);

    arr1[0].pos = vPos;
    arr1[0].dir = vDir;
    arr1[0].dist = mag;
    cur = step;
    count = 1;
    while (cur < 0.5f * func_801317a0()) {
        PSVECScale(&vFwd, &vTmp, step);
        PSVECAdd(&vPos, &vTmp, &vPos);
        arr1[count].pos = vPos;
        arr1[count].dir = arr1[0].dir;
        arr1[count].dist = arr1[0].dist;
        cur += step;
        count++;
    }

    if (vDir.y == 0.0f) {
        func_800710b4(arr1, count, func_8016ebfc, cur);
    } else {
        hitCheckVecFilter2(arr1, count, func_8016ebfc, &vFwd, cur);
    }

    for (i = 0; i < count; i++) {
        ret = arr1[i].hitObj;
        if (ret != NULL && !(hitGetAttr(ret) & 1U)) {
            *outType = (i > 0) ? 4 : 7;
            for (j = 0; j < count; j++) {
                mh->hitObjs[j] = NULL;
                mh->hitPos[j] = arr1[j].pos;
            }
            mh->hitObjs[0] = ret;
            mh->countB80 = count;
            return (s32)ret;
        }
    }

    {
        f32 fwdOff = 5.0f * *(f32 *)(mp + 0xbc);
        f32 deg = 50.0f;
        len = tbl[4];
        if (*(u32 *)mp & 0x02000000U) {
            fwdOff = 0.4f * fwdOff;
            len = 0.4f * len;
        }
        cAng = (f32)cos((3.1415927f * deg) / 180.0f);
        PSVECScale(&vFwd, &vTmp, fwdOff);
        PSVECAdd((VecLocal *)(mp + 0x5c), &vTmp, &vPos);
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, marioH);
        PSVECAdd(&vPos, &vTmp, &vPos);
        PSVECAdd(&vPos, &vOff, &vPos);
        PSVECScale(&vFwd, &vDir, len * *(f32 *)(mp + 0xbc));
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, *(f32 *)(mp + 0xc0) * (cAng * len));
        PSVECAdd(&vDir, &vTmp, &vDir);
        mag = PSVecMag(&vDir);
        PSVECNormalize(&vDir, &vDir);

        arr1[0].pos = vPos;
        arr1[0].dir = vDir;
        arr1[0].dist = mag;
        if (vDir.y == 0.0f) {
            func_800710b4(arr1, 1, func_8016ebfc, mag);
        } else {
            hitCheckVecFilter2(arr1, 1, func_8016ebfc, &vFwd, mag);
        }
        ret = arr1[0].hitObj;
        if (ret != NULL && !(hitGetAttr(ret) & 1U)) {
            *outType = 4;
            mh->hitObjs[0] = NULL;
            mh->hitPos[0] = arr1[0].pos;
            mh->hitObjs[0] = ret;
            mh->countB80 = 1;
            return (s32)ret;
        }
    }

    {
        f32 fwdOff = 5.0f * *(f32 *)(mp + 0xbc);
        f32 deg = 70.0f;
        len = tbl[5];
        if (*(u32 *)mp & 0x02000000U) {
            fwdOff = 0.4f * fwdOff;
            len = 0.4f * len;
        }
        cAng = (f32)cos((3.1415927f * deg) / 180.0f);
        PSVECScale(&vFwd, &vTmp, fwdOff);
        PSVECAdd((VecLocal *)(mp + 0x5c), &vTmp, &vPos);
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, marioH);
        PSVECAdd(&vPos, &vTmp, &vPos);
        PSVECAdd(&vPos, &vOff, &vPos);
        PSVECScale(&vFwd, &vDir, len * *(f32 *)(mp + 0xbc));
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, *(f32 *)(mp + 0xc0) * (cAng * len));
        PSVECAdd(&vDir, &vTmp, &vDir);
        mag = PSVecMag(&vDir);
        PSVECNormalize(&vDir, &vDir);

        arr1[0].pos = vPos;
        arr1[0].dir = vDir;
        arr1[0].dist = mag;
        if (vDir.y == 0.0f) {
            func_800710b4(arr1, 1, func_8016ebfc, step);
        } else {
            hitCheckVecFilter2(arr1, 1, func_8016ebfc, &vFwd, step);
        }
        ret = arr1[0].hitObj;
        if (ret != NULL && !(hitGetAttr(ret) & 1U)) {
            *outType = 4;
            mh->hitObjs[0] = NULL;
            mh->hitPos[0] = arr1[0].pos;
            mh->hitObjs[0] = ret;
            mh->countB80 = 1;
            return (s32)ret;
        }
    }

    {
        f32 fwdOff;
        f32 thresh;
        f32 yStart;
        f32 curY;
        f32 stepY;
        f32 padY;
        f32 dist4;
        f32 mag4;
        f32 maxY;
        f32 baseDot;
        s32 count2;

        len = tbl[6];
        fwdOff = 5.0f * *(f32 *)(mp + 0xbc);
        thresh = 26.0f;
        if (*(u32 *)mp & 0x02000000U) {
            len = 0.4f * len;
            fwdOff = 0.4f * fwdOff;
            thresh = 0.4f * thresh;
        }
        PSVECScale(&vFwd, &vTmp, fwdOff);
        PSVECAdd((VecLocal *)(mp + 0x5c), &vTmp, &vPos);
        yStart = 11.0f;
        if (*(u32 *)mp & 0x02000000U) {
            yStart = 0.4f * yStart;
        }
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, yStart);
        PSVECAdd(&vPos, &vTmp, &vPos);

        vDir = vFwd;
        arr1[0].pos = vPos;
        arr1[0].dir = vDir;
        arr1[0].dist = len * *(f32 *)(mp + 0xbc);

        cAng = -(f32)cos(1.2217305898666382);
        PSVECScale(&vFwd, &vDir2, len * *(f32 *)(mp + 0xbc));
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, *(f32 *)(mp + 0xc0) * (cAng * len));
        PSVECAdd(&vDir2, &vTmp, &vDir2);
        mag4 = PSVecMag(&vDir2);
        PSVECNormalize(&vDir2, &vDir2);

        arr2[0].pos = vPos;
        arr2[0].dir = vDir2;
        arr2[0].dist = mag4;

        curY = 11.0f;
        stepY = 25.0f;
        padY = 12.5f;
        if (*(u32 *)mp & 0x02000000U) {
            curY = 0.4f * curY;
            stepY = 0.4f * stepY;
            padY = 0.4f * padY;
        }
        dist4 = len * *(f32 *)(mp + 0xbc);
        count2 = 1;
        PSVECScale((VecLocal *)(mp + 0x1370), &vTmp, stepY);
        maxY = marioH + padY;
        while (curY < maxY) {
            PSVECAdd(&vPos, &vTmp, &vPos);
            arr1[count2].pos = vPos;
            arr2[count2].pos = vPos;
            arr1[count2].dir = vDir;
            arr2[count2].dir = vDir2;
            arr1[count2].dist = dist4;
            arr2[count2].dist = mag4;
            curY += stepY;
            count2++;
        }

        if (vDir.y == 0.0f) {
            func_800710b4(arr1, count2, func_8016ebfc, curY);
        } else {
            hitCheckVecFilter2(arr1, count2, func_8016ebfc, &vFwd, curY);
        }

        vDir = *(VecLocal *)(mp + 0x1370);
        if (vDir.y == 0.0f) {
            func_800710b4(arr2, count2, func_8016ebfc, curY);
        } else {
            hitCheckVecFilter2(arr2, count2, func_8016ebfc, &vDir, curY);
        }

        baseDot = PSVECDotProduct((VecLocal *)(mp + 0x1370), (VecLocal *)(mp + 0x5c));
        for (i = count2 - 1; i >= 0; i--) {
            if (i != count2 - 1 && (ret = arr1[i].hitObj) != NULL && !(hitGetAttr(ret) & 1U)) {
                *outType = (PSVECDotProduct((VecLocal *)(mp + 0x1370), &arr1[i].hitPos) - baseDot > thresh) ? 5 : 6;
                for (j = 0; j < count2; j++) {
                    mh->hitObjs[j] = NULL;
                    mh->hitPos[j] = arr1[j].pos;
                }
                mh->hitObjs[0] = ret;
                mh->countB7C = count2;
                return (s32)ret;
            } else if (i > 0) {
                ret = arr2[i].hitObj;
                if (ret != NULL && !(hitGetAttr(ret) & 1U)) {
                    f32 d = PSVECDotProduct((VecLocal *)(mp + 0x1370), &arr2[i].hitPos);
                    s8 ch = *(s8 *)(mp + 0x38);
                    if (ch == 0 || ch == 3) {
                        f32 diff = d - baseDot;
                        if (diff > thresh) {
                            *outType = (diff > 50.0f) ? 4 : 5;
                        } else {
                            *outType = 6;
                        }
                    } else {
                        *outType = (d - baseDot > thresh) ? 5 : 6;
                    }
                    for (j = 0; j < count2; j++) {
                        mh->hitObjs[j] = NULL;
                        mh->hitPos[j] = arr2[j].pos;
                    }
                    mh->hitObjs[0] = ret;
                    mh->countB80 = count2;
                    return (s32)ret;
                }
            } else {
                if (arr2[i].hitObj != NULL && !(hitGetAttr(arr2[i].hitObj) & 1U)) {
                    *(void **)(mp + 0x1ec) = arr2[i].hitObj;
                }
                ret = NULL;
            }
        }

        for (j = 0; j < count2; j++) {
            mh->hitObjs[j] = NULL;
            mh->hitPos[j] = arr1[j].pos;
        }
        mh->countB80 = count2;
        return (s32)ret;
    }
}
}
