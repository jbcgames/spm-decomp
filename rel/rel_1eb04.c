#include <common.h>

extern "C" {

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

typedef struct GlobalWork {
    u32 f00;
    s32 fps;
} GlobalWork;

typedef struct MarioWork {
    u8 pad_00[0x0c];
    u32 dispFlags;       // 0x00c
    u8 pad_10[0x1c];
    u16 state;           // 0x02c
    u8 pad_2e[0x2e];
    Vec3 pos;            // 0x05c
    u8 pad_68[0x24];
    Vec3 offset;         // 0x08c
    u8 pad_98[0xb0];
    f32 f148;            // 0x148
    u8 pad_14c[0x08];
    f32 f154;            // 0x154
    u8 pad_158[0x6c];
    void * f1c4;         // 0x1c4
    u8 pad_1c8[0x208];
    f32 f3d0;            // 0x3d0
    u8 pad_3d4[0xf90];
    Vec3 basisX;         // 0x1364
    Vec3 basisY;         // 0x1370
    Vec3 basisZ;         // 0x137c
} MarioWork;

typedef struct CartWork {
    s16 active;          // 0x000
    s16 dir;             // 0x002
    Vec3 axisX;          // 0x004
    Vec3 axisY;          // 0x010
    Vec3 axisZ;          // 0x01c
    Vec3 targetX;        // 0x028
    Vec3 targetY;        // 0x034
    Vec3 targetZ;        // 0x040
    Vec3 pos;            // 0x04c
    u8 pad_58[0x14];
    Vec3 vel;            // 0x06c
    f32 speed;           // 0x078
    Vec3 wheelDown[2];   // 0x07c
    Vec3 wheelOffset[2]; // 0x094
    f32 wheelRadius;     // 0x0ac
    f32 wheelRot;        // 0x0b0
    Vec3 pivotOffset;    // 0x0b4
} CartWork;

typedef struct CurveEntry {
    Vec3 v00;            // 0x00
    Vec3 v0c;            // 0x0c
    Vec3 v18;            // 0x18
    f32 f24;             // 0x24
    f32 f28;             // 0x28
    f32 f2c;             // 0x2c
    f32 f30;             // 0x30
    f32 f34;             // 0x34
    f32 f38;             // 0x38
} CurveEntry;

typedef struct HitCheckQuery {
    u32 f00;             // 0x00
    u32 flags;           // 0x04
    u32 f08;             // 0x08
    Vec3 start;          // 0x0c
    Vec3 dir;            // 0x18
    Vec3 hitPos;         // 0x24
    Vec3 hitNormal;      // 0x30
    f32 dist;            // 0x3c
    u32 f40;             // 0x40
} HitCheckQuery;

typedef struct HitTri {
    Vec3 v0;             // 0x00
    Vec3 v1;             // 0x0c
    Vec3 v2;             // 0x18
    Vec3 e0;             // 0x24
    Vec3 e1;             // 0x30
    Vec3 e2;             // 0x3c
    u8 pad_48[0x0c];
} HitTri;

extern GlobalWork * gp;
extern CartWork * lbl_80f65020;
extern CurveEntry lbl_80db94b8[];
extern char lbl_80cd0274[];
extern const f32 lbl_80cd03a8[];

#define F(off) (lbl_80cd03a8[(off) >> 2])

MarioWork * marioGetPtr(void);
void mapGrpFlagOn(s32 mode, const char * name, u32 flag);
void mapGrpFlagOff(s32 mode, const char * name, u32 flag);
f32 marioGameGetSpeedScale(void);
void PSVECScale(const Vec3 * src, Vec3 * dst, f32 scale);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void PSVECSubtract(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void PSVECNormalize(const Vec3 * src, Vec3 * dst);
f32 PSVECDotProduct(const Vec3 * a, const Vec3 * b);
void PSVECCrossProduct(const Vec3 * a, const Vec3 * b, Vec3 * axb);
void PSMTXRotAxisRad(Mtx34 m, const Vec3 * axis, f32 rad);
void PSMTXMultVec(Mtx34 m, const Vec3 * src, Vec3 * dst);
void * hitCheckVecFilter(HitCheckQuery * q, void * cb);
void * func_800717d8(HitCheckQuery * q, void * cb, HitTri * tri);
const char * hitGetName(void * hit);
s32 strcmp(const char * a, const char * b);
void __assert(const char * file, s32 line, const char * expr);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
f32 reviseAngle(f32 angle);
void sincosf(f32 deg, f32 * s, f32 * c);
void func_80c64154(void);
void func_80c636cc(void);
void func_80c63814(void);
void func_80c64214(void * evt, s32 arg);
void hitBindUpdate(const char * name);
void mapCheckAnimation(const char * name, s32 * done, f32 * frame);
void mapPlayAnimationLv(const char * name, s32 a, s32 b);

s32 func_80c64400(void * evt, s32 isFirstCall);

s32 func_80c64400(void * evt, s32 isFirstCall) {
    MarioWork * mp = marioGetPtr();
    if (isFirstCall) {
        mp->f148 = F(0x04);
        mp->f154 = F(0x04);
        mp->f3d0 = F(0x04);
        mp->offset.x = mp->pos.x - lbl_80f65020->pos.x;
        mp->offset.y = F(0x34) + (mp->pos.y - lbl_80f65020->pos.y);
        mp->offset.z = mp->pos.z - lbl_80f65020->pos.z;
        mp->pos.y = lbl_80f65020->pos.y;
        lbl_80f65020->active = 1;
        lbl_80f65020->speed = F(0x04);
        mapGrpFlagOn(0, lbl_80cd0274 + 0x64, 1);
        if (lbl_80f65020->dir == 1) {
            mapGrpFlagOff(0, lbl_80cd0274 + 0x6b, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0x75, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0x7f, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0x89, 1);
        } else {
            mapGrpFlagOff(0, lbl_80cd0274 + 0x93, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0x9d, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0xa7, 1);
            mapGrpFlagOff(0, lbl_80cd0274 + 0xb1, 1);
        }
    }

    if (mp->state == 0x49) {
        return 0;
    }

    if (lbl_80f65020->speed < F(0x38)) {
        lbl_80f65020->speed += F(0x38) / (f32)gp->fps;
        if (lbl_80f65020->speed > F(0x38)) {
            lbl_80f65020->speed = F(0x38);
        }
    }

    HitCheckQuery wheelHit[2];
    HitCheckQuery centerHit;
    HitTri tri;
    Mtx34 rotMtx;
    Vec3 wheelPos[2];
    Vec3 tmpVec;
    Vec3 prevPos;
    f32 step = (F(0x28) * lbl_80f65020->speed) / (f32)gp->fps;
    prevPos = lbl_80f65020->pos;

    PSVECScale(&lbl_80f65020->vel, &tmpVec, step);
    PSVECAdd(&lbl_80f65020->pos, &tmpVec, &lbl_80f65020->pos);

    Vec3 gravVec = { 0.0f, 0.0f, 0.0f };
    gravVec.y = F(0x3c) * marioGameGetSpeedScale();

    s32 wheelHitRes[2];
    for (s32 i = 0; i < 2; i++) {
        wheelPos[i] = lbl_80f65020->pos;
        PSVECScale(&lbl_80f65020->axisX, &tmpVec, lbl_80f65020->wheelOffset[i].x);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);
        PSVECScale(&lbl_80f65020->axisY, &tmpVec, lbl_80f65020->wheelOffset[i].y);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);
        PSVECScale(&lbl_80f65020->axisZ, &tmpVec, lbl_80f65020->wheelOffset[i].z);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);

        wheelHit[i].start = wheelPos[i];
        PSVECScale(&lbl_80f65020->wheelDown[i], &tmpVec, F(0x40));
        PSVECAdd(&wheelHit[i].start, &tmpVec, &wheelHit[i].start);
        wheelHit[i].dir = lbl_80f65020->wheelDown[i];
        wheelHit[i].dist = F(0x44);
        wheelHit[i].flags = 0x40000000;
        wheelHitRes[i] = hitCheckVecFilter(&wheelHit[i], (void *)func_80c64154) != NULL;
    }

    Vec3 gravDir;
    gravDir = (Vec3) { 0.0f, -0.02f, 0.0f };
    s32 anyAir = 0;
    for (s32 i = 0; i < 2; i++) {
        if (wheelHitRes[i]) {
            PSVECScale(&lbl_80f65020->wheelDown[i], &tmpVec, -(lbl_80f65020->wheelRadius - F(0x48)));
            PSVECAdd(&wheelHit[i].hitPos, &tmpVec, &wheelPos[i]);
            lbl_80f65020->wheelDown[i].x = -wheelHit[i].hitNormal.x;
            lbl_80f65020->wheelDown[i].y = -wheelHit[i].hitNormal.y;
            lbl_80f65020->wheelDown[i].z = -wheelHit[i].hitNormal.z;
        } else {
            PSVECAdd(&gravVec, &wheelPos[i], &wheelPos[i]);
            PSVECAdd(&lbl_80f65020->wheelDown[i], &gravDir, &lbl_80f65020->wheelDown[i]);
            PSVECNormalize(&lbl_80f65020->wheelDown[i], &lbl_80f65020->wheelDown[i]);
            anyAir = 1;
        }
    }

    PSVECAdd(&lbl_80f65020->wheelDown[0], &lbl_80f65020->wheelDown[1], &tmpVec);
    PSVECScale(&tmpVec, &lbl_80f65020->targetY, F(0x4c));
    PSVECNormalize(&lbl_80f65020->targetY, &lbl_80f65020->targetY);

    PSVECScale(&lbl_80f65020->axisY, &tmpVec, F(0x50));
    PSVECAdd(&lbl_80f65020->pos, &tmpVec, &centerHit.start);
    PSVECScale(&lbl_80f65020->axisY, &centerHit.dir, F(0x0c));
    centerHit.dist = F(0x44);
    centerHit.flags = 0x40000000;
    void * hitObj = hitCheckVecFilter(&centerHit, (void *)func_80c64154);

    s32 curveIdx = -1;
    if (hitObj != NULL) {
        if (hitObj != NULL) {
            if (strcmp(hitGetName(hitObj), lbl_80cd0274 + 0xbb) == 0) {
                curveIdx = 0;
            } else if (strcmp(hitGetName(hitObj), lbl_80cd0274 + 0xd1) == 0) {
                curveIdx = 1;
            } else if (strcmp(hitGetName(hitObj), lbl_80cd0274 + 0xe7) == 0) {
                curveIdx = 2;
            }
        }
        if (curveIdx >= 0) {
            CurveEntry * ce = &lbl_80db94b8[curveIdx];
            f32 d1 = PSVECDotProduct(&ce->v00, &centerHit.hitPos);
            f32 d2 = PSVECDotProduct(&ce->v00, &ce->v18);
            Vec3 normVec;
            PSVECNormalize(&centerHit.hitNormal, &normVec);
            if (d1 <= d2 && normVec.x < F(0x04)) {
                if (curveIdx == 0 && lbl_80f65020->pos.z < F(0x54)) {
                    // keep curveIdx
                } else if (curveIdx == 1 && lbl_80f65020->pos.z < F(0x2c)) {
                    // keep curveIdx
                } else if (curveIdx == 2 && lbl_80f65020->pos.z > F(0x2c)) {
                    // keep curveIdx
                } else {
                    curveIdx = -1;
                }
            } else if (d1 >= d2) {
                if (__fabs(centerHit.hitPos.z - ce->f28) < F(0x08)) {
                    curveIdx = -1;
                }
            }
        }
    }

    if (curveIdx >= 0) {
        if (!((curveIdx >= 0 && (u32)curveIdx < 3) ? 1 : 0)) {
            __assert(lbl_80cd0274 + 0x25, 0x35a, lbl_80cd0274 + 0xfd);
        }
        CurveEntry * ce = &lbl_80db94b8[curveIdx];
        PSVECSubtract(&centerHit.hitPos, &ce->v18, &tmpVec);
        tmpVec.z = F(0x04);
        f32 baseAng = angleABf(F(0x04), F(0x04), PSVECDotProduct(&ce->v00, &tmpVec), -PSVECDotProduct(&ce->v0c, &tmpVec));
        f32 ang = reviseAngle(baseAng + ce->f34);
        PSVECNormalize(&centerHit.hitNormal, &tmpVec);
        f32 normAng = angleABf(F(0x04), F(0x04), -tmpVec.x, tmpVec.y);
        if (ang > ce->f38 && ang < F(0x58) + ce->f34) {
            ang = ce->f38;
        } else if (normAng > ang) {
            ang = F(0x5c) * (normAng - ang) + ang;
        }

        f32 sinVal;
        f32 cosVal;
        sincosf(reviseAngle(ang - F(0x10)), &sinVal, &cosVal);
        lbl_80f65020->targetX.x = sinVal;
        lbl_80f65020->targetX.y = -cosVal;
        lbl_80f65020->targetX.z = F(0x04);
        sincosf(ang, &sinVal, &cosVal);
        lbl_80f65020->targetY.x = -sinVal;
        lbl_80f65020->targetY.y = cosVal;
        lbl_80f65020->targetY.z = F(0x04);

        f32 bankDeg;
        if (baseAng > F(0x58)) {
            bankDeg = (ce->f24 * (baseAng - F(0x58))) / F(0x58);
        } else {
            bankDeg = (ce->f24 * (F(0x58) - baseAng)) / F(0x58);
        }

        PSMTXRotAxisRad(rotMtx, &lbl_80f65020->targetY, F(0x20) * bankDeg);
        PSMTXMultVec(rotMtx, &lbl_80f65020->targetX, &lbl_80f65020->targetX);
        PSVECNormalize(&lbl_80f65020->targetX, &lbl_80f65020->targetX);
        PSVECCrossProduct(&lbl_80f65020->targetX, &lbl_80f65020->targetY, &lbl_80f65020->targetZ);
        PSVECNormalize(&lbl_80f65020->targetZ, &lbl_80f65020->targetZ);
        lbl_80f65020->axisZ = lbl_80f65020->targetZ;

        f32 midZ = F(0x30) * (ce->f28 + ce->f2c);
        f32 zOut;
        if (baseAng > F(0x58)) {
            if (baseAng <= ce->f30) {
                zOut = ce->f28;
            } else {
                zOut = ce->f28 + ((midZ - ce->f28) * (baseAng - ce->f30)) / (F(0x60) - ce->f30);
            }
        } else {
            zOut = midZ + (baseAng * (ce->f2c - midZ)) / F(0x58);
        }
        lbl_80f65020->pos.z = zOut;
    } else {
        lbl_80f65020->targetZ = (Vec3) { 0.0f, 0.0f, 1.0f };
        PSVECCrossProduct(&lbl_80f65020->targetY, &lbl_80f65020->targetZ, &lbl_80f65020->targetX);
        PSVECNormalize(&lbl_80f65020->targetX, &lbl_80f65020->targetX);
    }

    f32 lerpRate = F(0x64);
    if (curveIdx >= 0) {
        lerpRate = F(0x5c);
    }

    if (__fabs(lbl_80f65020->targetX.x - lbl_80f65020->axisX.x) > F(0x68)) {
        lbl_80f65020->axisX.x += lerpRate * (lbl_80f65020->targetX.x - lbl_80f65020->axisX.x);
    } else {
        lbl_80f65020->axisX.x = lbl_80f65020->targetX.x;
    }
    if (__fabs(lbl_80f65020->targetX.y - lbl_80f65020->axisX.y) > F(0x68)) {
        lbl_80f65020->axisX.y += lerpRate * (lbl_80f65020->targetX.y - lbl_80f65020->axisX.y);
    } else {
        lbl_80f65020->axisX.y = lbl_80f65020->targetX.y;
    }
    if (__fabs(lbl_80f65020->targetX.z - lbl_80f65020->axisX.z) > F(0x68)) {
        lbl_80f65020->axisX.z += lerpRate * (lbl_80f65020->targetX.z - lbl_80f65020->axisX.z);
    } else {
        lbl_80f65020->axisX.z = lbl_80f65020->targetX.z;
    }

    if (__fabs(lbl_80f65020->targetY.x - lbl_80f65020->axisY.x) > F(0x68)) {
        lbl_80f65020->axisY.x += lerpRate * (lbl_80f65020->targetY.x - lbl_80f65020->axisY.x);
    } else {
        lbl_80f65020->axisY.x = lbl_80f65020->targetY.x;
    }
    if (__fabs(lbl_80f65020->targetY.y - lbl_80f65020->axisY.y) > F(0x68)) {
        lbl_80f65020->axisY.y += lerpRate * (lbl_80f65020->targetY.y - lbl_80f65020->axisY.y);
    } else {
        lbl_80f65020->axisY.y = lbl_80f65020->targetY.y;
    }
    if (__fabs(lbl_80f65020->targetY.z - lbl_80f65020->axisY.z) > F(0x68)) {
        lbl_80f65020->axisY.z += lerpRate * (lbl_80f65020->targetY.z - lbl_80f65020->axisY.z);
    } else {
        lbl_80f65020->axisY.z = lbl_80f65020->targetY.z;
    }

    if (__fabs(lbl_80f65020->targetZ.x - lbl_80f65020->axisZ.x) > F(0x68)) {
        lbl_80f65020->axisZ.x += lerpRate * (lbl_80f65020->targetZ.x - lbl_80f65020->axisZ.x);
    } else {
        lbl_80f65020->axisZ.x = lbl_80f65020->targetZ.x;
    }
    if (__fabs(lbl_80f65020->targetZ.y - lbl_80f65020->axisZ.y) > F(0x68)) {
        lbl_80f65020->axisZ.y += lerpRate * (lbl_80f65020->targetZ.y - lbl_80f65020->axisZ.y);
    } else {
        lbl_80f65020->axisZ.y = lbl_80f65020->targetZ.y;
    }
    if (__fabs(lbl_80f65020->targetZ.z - lbl_80f65020->axisZ.z) > F(0x68)) {
        lbl_80f65020->axisZ.z += lerpRate * (lbl_80f65020->targetZ.z - lbl_80f65020->axisZ.z);
    } else {
        lbl_80f65020->axisZ.z = lbl_80f65020->targetZ.z;
    }

    if (anyAir) {
        lbl_80f65020->axisX = lbl_80f65020->targetX;
        lbl_80f65020->axisY = lbl_80f65020->targetY;
        lbl_80f65020->axisZ = lbl_80f65020->targetZ;
    }

    Vec3 newPos;
    newPos = wheelPos[1];
    PSVECAdd(&newPos, &wheelPos[0], &newPos);
    PSVECScale(&newPos, &newPos, F(0x30));

    PSVECScale(&lbl_80f65020->axisX, &tmpVec, -lbl_80f65020->pivotOffset.x);
    PSVECAdd(&newPos, &tmpVec, &newPos);
    PSVECScale(&lbl_80f65020->axisY, &tmpVec, -lbl_80f65020->pivotOffset.y);
    PSVECAdd(&newPos, &tmpVec, &newPos);
    PSVECScale(&lbl_80f65020->axisZ, &tmpVec, -lbl_80f65020->pivotOffset.z);
    PSVECAdd(&newPos, &tmpVec, &newPos);

    lbl_80f65020->pos.x = newPos.x;
    lbl_80f65020->pos.y = newPos.y;

    PSVECScale(&lbl_80f65020->axisY, &tmpVec, F(0x50));
    PSVECAdd(&lbl_80f65020->pos, &tmpVec, &centerHit.start);
    PSVECScale(&lbl_80f65020->axisY, &centerHit.dir, F(0x0c));
    centerHit.dist = F(0x44);
    centerHit.flags = 0x40000000;
    void * triHit = func_800717d8(&centerHit, (void *)func_80c64154, &tri);

    if (curveIdx < 0 && triHit != NULL) {
        mp->f1c4 = triHit;
        mp->dispFlags |= 0x40000000;

        Vec3 pA;
        Vec3 pB;
        Vec3 pC;
        Vec3 n0;
        Vec3 n1;
        Vec3 n2;
        Vec3 mid;
        PSVECNormalize(&tri.e0, &n0);
        PSVECNormalize(&tri.e1, &n1);
        PSVECNormalize(&tri.e2, &n2);
        if (__fabs(n0.x) > __fabs(n1.x)) {
            if (__fabs(n0.x) > __fabs(n2.x)) {
                pA = tri.v2;
                pB = tri.v0;
                pC = tri.v1;
            } else {
                pA = tri.v1;
                pB = tri.v2;
                pC = tri.v0;
            }
        } else {
            if (__fabs(n1.x) > __fabs(n2.x)) {
                pA = tri.v0;
                pB = tri.v1;
                pC = tri.v2;
            } else {
                pA = tri.v1;
                pB = tri.v2;
                pC = tri.v0;
            }
        }

        PSVECSubtract(&pA, &pB, &tmpVec);
        PSVECNormalize(&tmpVec, &tmpVec);

        s32 usePosDir;
        if (lbl_80f65020->dir == 1) {
            if (PSVECDotProduct(&lbl_80f65020->axisX, &tmpVec) > F(0x04)) {
                usePosDir = 1;
            } else {
                usePosDir = 0;
            }
        } else {
            usePosDir = !(PSVECDotProduct(&lbl_80f65020->axisX, &tmpVec) > F(0x04));
        }

        if (usePosDir) {
            lbl_80f65020->vel = tmpVec;
            if (pA.x == pC.x) {
                PSVECAdd(&pC, &pA, &mid);
                PSVECScale(&mid, &mid, F(0x30));
                f32 d1 = PSVECDotProduct(&lbl_80f65020->vel, &pA);
                f32 d2 = PSVECDotProduct(&lbl_80f65020->vel, &lbl_80f65020->pos);
                PSVECScale(&lbl_80f65020->vel, &tmpVec, -__fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65020->pos.z = tmpVec.z;
            } else if (pB.x == pC.x) {
                PSVECAdd(&pB, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x30));
                f32 d1 = PSVECDotProduct(&lbl_80f65020->vel, &pB);
                f32 d2 = PSVECDotProduct(&lbl_80f65020->vel, &lbl_80f65020->pos);
                PSVECScale(&lbl_80f65020->vel, &tmpVec, __fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65020->pos.z = tmpVec.z;
            }
        } else {
            PSVECScale(&tmpVec, &lbl_80f65020->vel, F(0x0c));
            if (pA.x == pC.x) {
                PSVECAdd(&pA, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x30));
                f32 d1 = PSVECDotProduct(&lbl_80f65020->vel, &pA);
                f32 d2 = PSVECDotProduct(&lbl_80f65020->vel, &lbl_80f65020->pos);
                PSVECScale(&lbl_80f65020->vel, &tmpVec, __fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65020->pos.z = tmpVec.z;
            } else if (pB.x == pC.x) {
                PSVECAdd(&pB, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x30));
                f32 d1 = PSVECDotProduct(&lbl_80f65020->vel, &pB);
                f32 d2 = PSVECDotProduct(&lbl_80f65020->vel, &lbl_80f65020->pos);
                PSVECScale(&lbl_80f65020->vel, &tmpVec, -__fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65020->pos.z = tmpVec.z;
            }
        }
    } else {
        if (lbl_80f65020->dir == 1) {
            lbl_80f65020->vel = lbl_80f65020->axisX;
        } else {
            PSVECScale(&lbl_80f65020->axisX, &lbl_80f65020->vel, F(0x0c));
        }
    }

    if (lbl_80f65020->dir == 1) {
        lbl_80f65020->wheelRot -= F(0x6c);
        if (lbl_80f65020->wheelRot < F(0x04)) {
            lbl_80f65020->wheelRot += F(0x60);
        }
    } else {
        lbl_80f65020->wheelRot += F(0x6c);
        if (lbl_80f65020->wheelRot >= F(0x60)) {
            lbl_80f65020->wheelRot -= F(0x60);
        }
    }

    func_80c636cc();
    hitBindUpdate(lbl_80cd0274 + 0x52);
    hitBindUpdate(lbl_80cd0274 + 0x5b);

    mp->pos.x += lbl_80f65020->pos.x - prevPos.x;
    mp->pos.y += lbl_80f65020->pos.y - prevPos.y;
    mp->pos.z += lbl_80f65020->pos.z - prevPos.z;
    mp->basisX = lbl_80f65020->axisX;
    mp->basisY = lbl_80f65020->axisY;
    mp->basisZ = lbl_80f65020->axisZ;

    func_80c63814();

    s32 done = 0;
    s32 exitArg;
    if (lbl_80f65020->dir == 1) {
        if (lbl_80f65020->pos.x >= F(0x70)) {
            done = 1;
            exitArg = 0;
        }
    } else {
        if (lbl_80f65020->pos.x <= F(0x74)) {
            done = 1;
            exitArg = 1;
        }
    }

    if (done) {
        func_80c64214(evt, exitArg);
        return 2;
    }

    s32 animDone;
    f32 animFrame;
    mapCheckAnimation(lbl_80cd0274 + 0x64, &animDone, &animFrame);
    if (animDone) {
        mapPlayAnimationLv(lbl_80cd0274 + 0x64, 0, 0);
    }
    return 0;
}

}
