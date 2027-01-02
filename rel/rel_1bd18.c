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
    u8 pad_158[0x278];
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
    void * triHit;       // 0x07c
    Vec3 wheelDown[2];   // 0x080
    Vec3 wheelOffset[2]; // 0x098
    f32 wheelRadius;     // 0x0b0
    f32 wheelRot;        // 0x0b4
    Vec3 pivotOffset;    // 0x0b8
} CartWork;

typedef struct CurveEntry {
    f32 x;               // 0x00
    f32 y;               // 0x04
    f32 f08;             // 0x08
    f32 f0c;             // 0x0c
    f32 f10;             // 0x10
    f32 f14;             // 0x14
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
extern CartWork * lbl_80f65010;
extern CurveEntry lbl_80db8c00[];
extern char lbl_80ccfde8[];
extern const f32 lbl_80ccff60[];

#define F(off) (lbl_80ccff60[(off) >> 2])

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
void func_80c61368(void);
void func_80c608e4(void);
void func_80c60a2c(void);
void func_80c61428(void * evt, s32 arg);
void hitBindUpdate(const char * name);
void mapCheckAnimation(const char * name, s32 * done, f32 * frame);
void mapPlayAnimationLv(const char * name, s32 a, s32 b);

s32 func_80c61614(void * evt, s32 isFirstCall);

s32 func_80c61614(void * evt, s32 isFirstCall) {
    MarioWork * mp = marioGetPtr();
    if (isFirstCall) {
        mp->f148 = F(0x04);
        mp->f154 = F(0x04);
        mp->f3d0 = F(0x04);
        mp->offset.x = mp->pos.x - lbl_80f65010->pos.x;
        mp->offset.y = F(0x30) + (mp->pos.y - lbl_80f65010->pos.y);
        mp->offset.z = mp->pos.z - lbl_80f65010->pos.z;
        mp->pos.y = lbl_80f65010->pos.y;
        lbl_80f65010->active = 1;
        lbl_80f65010->speed = F(0x04);
        mapGrpFlagOn(0, lbl_80ccfde8 + 0x64, 1);
        if (lbl_80f65010->dir == 0) {
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x6b, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x75, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x7f, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x89, 1);
        } else {
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x93, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0x9d, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0xa7, 1);
            mapGrpFlagOff(0, lbl_80ccfde8 + 0xb1, 1);
        }
    }

    if (mp->state == 0x49) {
        return 0;
    }

    if (lbl_80f65010->speed < F(0x34)) {
        lbl_80f65010->speed += F(0x34) / (f32)gp->fps;
        if (lbl_80f65010->speed > F(0x34)) {
            lbl_80f65010->speed = F(0x34);
        }
    }

    HitCheckQuery wheelHit[2];
    HitCheckQuery centerHit;
    HitTri tri;
    Mtx34 rotMtx;
    Vec3 wheelPos[2];
    Vec3 tmpVec;
    Vec3 prevPos;
    f32 step = (F(0x24) * lbl_80f65010->speed) / (f32)gp->fps;
    prevPos = lbl_80f65010->pos;

    PSVECScale(&lbl_80f65010->vel, &tmpVec, step);
    PSVECAdd(&lbl_80f65010->pos, &tmpVec, &lbl_80f65010->pos);

    Vec3 gravVec = { 0.0f, 0.0f, 0.0f };
    gravVec.y = F(0x38) * marioGameGetSpeedScale();

    s32 wheelHitRes[2];
    s32 isSpecial[2];
    for (s32 i = 0; i < 2; i++) {
        wheelPos[i] = lbl_80f65010->pos;
        PSVECScale(&lbl_80f65010->axisX, &tmpVec, lbl_80f65010->wheelOffset[i].x);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);
        PSVECScale(&lbl_80f65010->axisY, &tmpVec, lbl_80f65010->wheelOffset[i].y);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);
        PSVECScale(&lbl_80f65010->axisZ, &tmpVec, lbl_80f65010->wheelOffset[i].z);
        PSVECAdd(&wheelPos[i], &tmpVec, &wheelPos[i]);

        wheelHit[i].start = wheelPos[i];
        PSVECScale(&lbl_80f65010->wheelDown[i], &tmpVec, F(0x3c));
        PSVECAdd(&wheelHit[i].start, &tmpVec, &wheelHit[i].start);
        wheelHit[i].dir = lbl_80f65010->wheelDown[i];
        wheelHit[i].dist = F(0x40);
        wheelHit[i].flags = 0x40000000;
        void * hit = hitCheckVecFilter(&wheelHit[i], (void *)func_80c61368);
        if ((wheelHit[i].hitPos.x >= F(0x44) && wheelHit[i].hitPos.x <= F(0x48)) ||
            (wheelHit[i].hitPos.x >= F(0x4c) && wheelHit[i].hitPos.x <= F(0x50)) ||
            (wheelHit[i].hitPos.x >= F(0x54) && wheelHit[i].hitPos.x <= F(0x58)) ||
            (wheelHit[i].hitPos.x >= F(0x5c) && wheelHit[i].hitPos.x <= F(0x60))) {
            hit = NULL;
        }
        wheelHitRes[i] = hit != NULL;
        if (hit != NULL && strcmp(hitGetName(hit), lbl_80ccfde8 + 0xbb) == 0) {
            isSpecial[i] = 1;
        } else {
            isSpecial[i] = 0;
        }
    }

    Vec3 gravDir;
    if (wheelHitRes[0] || wheelHitRes[1]) {
        if ((lbl_80f65010->dir == 0 && wheelHitRes[1]) || (lbl_80f65010->dir == 1 && wheelHitRes[0])) {
            gravDir = (Vec3) { 0.0f, -0.045f, 0.0f };
        } else {
            gravDir = (Vec3) { 0.0f, -0.02f, 0.0f };
        }
    } else {
        gravDir = (Vec3) { 0.0f, -0.02f, 0.0f };
    }

    s32 anyAir = 0;
    for (s32 i = 0; i < 2; i++) {
        if (wheelHitRes[i]) {
            if (isSpecial[i]) {
                PSVECScale(&lbl_80f65010->wheelDown[i], &tmpVec, -(lbl_80f65010->wheelRadius - F(0x00)));
            } else {
                PSVECScale(&lbl_80f65010->wheelDown[i], &tmpVec, -(lbl_80f65010->wheelRadius - F(0x64)));
            }
            PSVECAdd(&wheelHit[i].hitPos, &tmpVec, &wheelPos[i]);
            lbl_80f65010->wheelDown[i].x = -wheelHit[i].hitNormal.x;
            lbl_80f65010->wheelDown[i].y = -wheelHit[i].hitNormal.y;
            lbl_80f65010->wheelDown[i].z = -wheelHit[i].hitNormal.z;
        } else {
            PSVECAdd(&gravVec, &wheelPos[i], &wheelPos[i]);
            PSVECAdd(&lbl_80f65010->wheelDown[i], &gravDir, &lbl_80f65010->wheelDown[i]);
            PSVECNormalize(&lbl_80f65010->wheelDown[i], &lbl_80f65010->wheelDown[i]);
            anyAir = 1;
        }
    }

    PSVECAdd(&lbl_80f65010->wheelDown[0], &lbl_80f65010->wheelDown[1], &tmpVec);
    PSVECScale(&tmpVec, &lbl_80f65010->targetY, F(0x68));
    PSVECNormalize(&lbl_80f65010->targetY, &lbl_80f65010->targetY);

    PSVECScale(&lbl_80f65010->axisY, &tmpVec, F(0x6c));
    PSVECAdd(&lbl_80f65010->pos, &tmpVec, &centerHit.start);
    PSVECScale(&lbl_80f65010->axisY, &centerHit.dir, F(0x0c));
    centerHit.dist = F(0x40);
    centerHit.flags = 0x40000000;
    void * hitObj = hitCheckVecFilter(&centerHit, (void *)func_80c61368);

    s32 curveIdx = -1;
    if (hitObj != NULL) {
        if (centerHit.hitPos.x >= F(0x70) && centerHit.hitPos.x <= F(0x74)) {
            if (hitObj != NULL && strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0xd1) == 0) {
                curveIdx = 0;
            }
        } else if (centerHit.hitPos.x >= F(0x78) && centerHit.hitPos.x <= F(0x7c)) {
            if (hitObj != NULL && strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0xe7) == 0) {
                curveIdx = 1;
            }
        } else if (centerHit.hitPos.x >= F(0x80) && centerHit.hitPos.x <= F(0x84)) {
            if (hitObj != NULL && strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0xfd) == 0) {
                curveIdx = 2;
            }
        } else if (centerHit.hitPos.x >= F(0x88) && centerHit.hitPos.x <= F(0x8c)) {
            if (hitObj != NULL) {
                if (strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0x113) == 0) {
                    curveIdx = 3;
                } else if (strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0xbb) == 0) {
                    curveIdx = 3;
                } else if (strcmp(hitGetName(hitObj), lbl_80ccfde8 + 0x129) == 0) {
                    curveIdx = 4;
                }
            }
        }
        if (curveIdx >= 0) {
            CurveEntry * ce = &lbl_80db8c00[curveIdx];
            Vec3 normVec;
            PSVECNormalize(&centerHit.hitNormal, &normVec);
            if (centerHit.hitPos.x >= ce->x && centerHit.hitPos.y < ce->y && normVec.x >= F(0x04)) {
                curveIdx = -1;
            }
        }
    }

    if (curveIdx >= 0) {
        if (!((curveIdx >= 0 && (u32)curveIdx < 5) ? 1 : 0)) {
            __assert(lbl_80ccfde8 + 0x25, 0x37c, lbl_80ccfde8 + 0x13f);
        }
        CurveEntry * ce = &lbl_80db8c00[curveIdx];
        f32 ang = angleABf(F(0x04), F(0x04), centerHit.hitPos.x - ce->x, ce->y - centerHit.hitPos.y);

        f32 sinVal;
        f32 cosVal;
        sincosf(reviseAngle(ang - F(0x10)), &sinVal, &cosVal);
        lbl_80f65010->targetX.x = sinVal;
        lbl_80f65010->targetX.y = -cosVal;
        lbl_80f65010->targetX.z = F(0x04);
        sincosf(ang, &sinVal, &cosVal);
        lbl_80f65010->targetY.x = -sinVal;
        lbl_80f65010->targetY.y = cosVal;
        lbl_80f65010->targetY.z = F(0x04);

        f32 bankDeg;
        if (ang <= F(0x90)) {
            bankDeg = (ce->f08 * (F(0x90) - ang)) / F(0x90);
        } else {
            bankDeg = (ce->f08 * (ang - F(0x90))) / F(0x90);
        }

        PSMTXRotAxisRad(rotMtx, &lbl_80f65010->targetY, F(0x20) * bankDeg);
        PSMTXMultVec(rotMtx, &lbl_80f65010->targetX, &lbl_80f65010->targetX);
        PSVECNormalize(&lbl_80f65010->targetX, &lbl_80f65010->targetX);
        PSVECCrossProduct(&lbl_80f65010->targetX, &lbl_80f65010->targetY, &lbl_80f65010->targetZ);
        PSVECNormalize(&lbl_80f65010->targetZ, &lbl_80f65010->targetZ);
        lbl_80f65010->axisX = lbl_80f65010->targetX;
        lbl_80f65010->axisY = lbl_80f65010->targetY;
        lbl_80f65010->axisZ = lbl_80f65010->targetZ;

        f32 midZ = F(0x2c) * (ce->f0c + ce->f10);
        f32 zOut;
        if (ang <= F(0x90)) {
            if (ang >= ce->f14) {
                zOut = ce->f0c;
            } else {
                zOut = ce->f0c + ((midZ - ce->f0c) * (ce->f14 - ang)) / ce->f14;
            }
        } else {
            zOut = midZ + ((F(0x94) - ang) * (ce->f10 - midZ)) / F(0x90);
        }
        lbl_80f65010->pos.z = zOut;
    } else {
        lbl_80f65010->targetZ = (Vec3) { 0.0f, 0.0f, 1.0f };
        PSVECCrossProduct(&lbl_80f65010->targetY, &lbl_80f65010->targetZ, &lbl_80f65010->targetX);
        PSVECNormalize(&lbl_80f65010->targetX, &lbl_80f65010->targetX);
    }

    if (__fabs(lbl_80f65010->targetX.x - lbl_80f65010->axisX.x) > F(0x98)) {
        lbl_80f65010->axisX.x += F(0x9c) * (lbl_80f65010->targetX.x - lbl_80f65010->axisX.x);
    } else {
        lbl_80f65010->axisX.x = lbl_80f65010->targetX.x;
    }
    if (__fabs(lbl_80f65010->targetX.y - lbl_80f65010->axisX.y) > F(0x98)) {
        lbl_80f65010->axisX.y += F(0x9c) * (lbl_80f65010->targetX.y - lbl_80f65010->axisX.y);
    } else {
        lbl_80f65010->axisX.y = lbl_80f65010->targetX.y;
    }
    if (__fabs(lbl_80f65010->targetX.z - lbl_80f65010->axisX.z) > F(0x98)) {
        lbl_80f65010->axisX.z += F(0x9c) * (lbl_80f65010->targetX.z - lbl_80f65010->axisX.z);
    } else {
        lbl_80f65010->axisX.z = lbl_80f65010->targetX.z;
    }

    if (__fabs(lbl_80f65010->targetY.x - lbl_80f65010->axisY.x) > F(0x98)) {
        lbl_80f65010->axisY.x += F(0x9c) * (lbl_80f65010->targetY.x - lbl_80f65010->axisY.x);
    } else {
        lbl_80f65010->axisY.x = lbl_80f65010->targetY.x;
    }
    if (__fabs(lbl_80f65010->targetY.y - lbl_80f65010->axisY.y) > F(0x98)) {
        lbl_80f65010->axisY.y += F(0x9c) * (lbl_80f65010->targetY.y - lbl_80f65010->axisY.y);
    } else {
        lbl_80f65010->axisY.y = lbl_80f65010->targetY.y;
    }
    if (__fabs(lbl_80f65010->targetY.z - lbl_80f65010->axisY.z) > F(0x98)) {
        lbl_80f65010->axisY.z += F(0x9c) * (lbl_80f65010->targetY.z - lbl_80f65010->axisY.z);
    } else {
        lbl_80f65010->axisY.z = lbl_80f65010->targetY.z;
    }

    if (__fabs(lbl_80f65010->targetZ.x - lbl_80f65010->axisZ.x) > F(0x98)) {
        lbl_80f65010->axisZ.x += F(0x9c) * (lbl_80f65010->targetZ.x - lbl_80f65010->axisZ.x);
    } else {
        lbl_80f65010->axisZ.x = lbl_80f65010->targetZ.x;
    }
    if (__fabs(lbl_80f65010->targetZ.y - lbl_80f65010->axisZ.y) > F(0x98)) {
        lbl_80f65010->axisZ.y += F(0x9c) * (lbl_80f65010->targetZ.y - lbl_80f65010->axisZ.y);
    } else {
        lbl_80f65010->axisZ.y = lbl_80f65010->targetZ.y;
    }
    if (__fabs(lbl_80f65010->targetZ.z - lbl_80f65010->axisZ.z) > F(0x98)) {
        lbl_80f65010->axisZ.z += F(0x9c) * (lbl_80f65010->targetZ.z - lbl_80f65010->axisZ.z);
    } else {
        lbl_80f65010->axisZ.z = lbl_80f65010->targetZ.z;
    }

    if (anyAir) {
        lbl_80f65010->axisX = lbl_80f65010->targetX;
        lbl_80f65010->axisY = lbl_80f65010->targetY;
        lbl_80f65010->axisZ = lbl_80f65010->targetZ;
    }

    Vec3 newPos;
    newPos = wheelPos[1];
    PSVECAdd(&newPos, &wheelPos[0], &newPos);
    PSVECScale(&newPos, &newPos, F(0x2c));

    PSVECScale(&lbl_80f65010->axisX, &tmpVec, -lbl_80f65010->pivotOffset.x);
    PSVECAdd(&newPos, &tmpVec, &newPos);
    PSVECScale(&lbl_80f65010->axisY, &tmpVec, -lbl_80f65010->pivotOffset.y);
    PSVECAdd(&newPos, &tmpVec, &newPos);
    PSVECScale(&lbl_80f65010->axisZ, &tmpVec, -lbl_80f65010->pivotOffset.z);
    PSVECAdd(&newPos, &tmpVec, &newPos);

    lbl_80f65010->pos.x = newPos.x;
    lbl_80f65010->pos.y = newPos.y;

    centerHit.start = lbl_80f65010->pos;
    PSVECScale(&lbl_80f65010->axisY, &centerHit.dir, F(0x0c));
    centerHit.dist = F(0x40);
    centerHit.flags = 0x40000000;
    void * triHit = func_800717d8(&centerHit, (void *)func_80c61368, &tri);
    lbl_80f65010->triHit = triHit;

    if (curveIdx < 0 && triHit != NULL && (centerHit.hitPos.x < F(0xa0) || centerHit.hitPos.x > F(0x44))) {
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
        if (lbl_80f65010->dir == 0) {
            if (PSVECDotProduct(&lbl_80f65010->axisX, &tmpVec) > F(0x04)) {
                usePosDir = 1;
            } else {
                usePosDir = 0;
            }
        } else {
            usePosDir = !(PSVECDotProduct(&lbl_80f65010->axisX, &tmpVec) > F(0x04));
        }

        if (usePosDir) {
            lbl_80f65010->vel = tmpVec;
            if (pA.x == pC.x) {
                PSVECAdd(&pC, &pA, &mid);
                PSVECScale(&mid, &mid, F(0x2c));
                f32 d1 = PSVECDotProduct(&lbl_80f65010->vel, &pA);
                f32 d2 = PSVECDotProduct(&lbl_80f65010->vel, &lbl_80f65010->pos);
                PSVECScale(&lbl_80f65010->vel, &tmpVec, -__fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65010->pos.z = tmpVec.z;
            } else if (pB.x == pC.x) {
                PSVECAdd(&pB, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x2c));
                f32 d1 = PSVECDotProduct(&lbl_80f65010->vel, &pB);
                f32 d2 = PSVECDotProduct(&lbl_80f65010->vel, &lbl_80f65010->pos);
                PSVECScale(&lbl_80f65010->vel, &tmpVec, __fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65010->pos.z = tmpVec.z;
            }
        } else {
            PSVECScale(&tmpVec, &lbl_80f65010->vel, F(0x0c));
            if (pA.x == pC.x) {
                PSVECAdd(&pA, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x2c));
                f32 d1 = PSVECDotProduct(&lbl_80f65010->vel, &pA);
                f32 d2 = PSVECDotProduct(&lbl_80f65010->vel, &lbl_80f65010->pos);
                PSVECScale(&lbl_80f65010->vel, &tmpVec, __fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65010->pos.z = tmpVec.z;
            } else if (pB.x == pC.x) {
                PSVECAdd(&pB, &pC, &mid);
                PSVECScale(&mid, &mid, F(0x2c));
                f32 d1 = PSVECDotProduct(&lbl_80f65010->vel, &pB);
                f32 d2 = PSVECDotProduct(&lbl_80f65010->vel, &lbl_80f65010->pos);
                PSVECScale(&lbl_80f65010->vel, &tmpVec, -__fabsf(d1 - d2));
                PSVECAdd(&mid, &tmpVec, &tmpVec);
                lbl_80f65010->pos.z = tmpVec.z;
            }
        }
    } else {
        if (lbl_80f65010->dir == 0) {
            lbl_80f65010->vel = lbl_80f65010->axisX;
        } else {
            PSVECScale(&lbl_80f65010->axisX, &lbl_80f65010->vel, F(0x0c));
        }
    }

    if (lbl_80f65010->dir == 0) {
        lbl_80f65010->wheelRot -= F(0xa4);
        if (lbl_80f65010->wheelRot < F(0x04)) {
            lbl_80f65010->wheelRot += F(0x94);
        }
    } else {
        lbl_80f65010->wheelRot += F(0xa4);
        if (lbl_80f65010->wheelRot >= F(0x94)) {
            lbl_80f65010->wheelRot -= F(0x94);
        }
    }

    func_80c608e4();
    hitBindUpdate(lbl_80ccfde8 + 0x52);
    hitBindUpdate(lbl_80ccfde8 + 0x5b);

    mp->pos.x += lbl_80f65010->pos.x - prevPos.x;
    mp->pos.y += lbl_80f65010->pos.y - prevPos.y;
    mp->pos.z += lbl_80f65010->pos.z - prevPos.z;
    mp->basisX = lbl_80f65010->axisX;
    mp->basisY = lbl_80f65010->axisY;
    mp->basisZ = lbl_80f65010->axisZ;

    func_80c60a2c();

    s32 done = 0;
    s32 exitArg;
    if (lbl_80f65010->dir == 0) {
        if (lbl_80f65010->pos.x >= F(0xa8)) {
            done = 1;
            exitArg = 1;
        }
    } else {
        if (lbl_80f65010->pos.x <= F(0xac)) {
            done = 1;
            exitArg = 0;
        }
    }

    if (done) {
        func_80c61428(evt, exitArg);
        return 2;
    }

    if ((lbl_80f65010->dir == 0 && wheelHitRes[1]) || (lbl_80f65010->dir == 1 && wheelHitRes[0])) {
        s32 animDone;
        f32 animFrame;
        mapCheckAnimation(lbl_80ccfde8 + 0x64, &animDone, &animFrame);
        if (animDone) {
            mapPlayAnimationLv(lbl_80ccfde8 + 0x64, 0, 0);
        }
    }
    return 0;
}

}
