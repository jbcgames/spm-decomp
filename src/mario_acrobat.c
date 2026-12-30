#include <common.h>

#ifdef __cplusplus
extern "C" {
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);
#endif

typedef s32 (*AcrobatCb)(s32);

extern const char* lbl_80426a28[][4];
extern const char* lbl_805ae03c;

extern u8* marioGetPtr(void);
extern s32 irand(s32 max);
extern s32 pouchCheckPixlSelected(s32 id);
extern void spsndSFXOn_3D(const char* name, void* pos);
extern void func_8012db74(void);
extern void* effNameToPtr(const char* name);
extern void effSoftDelete(void* eff);
extern void func_8023b38c(s32 id, s32 fade);
extern void marioEffectFlagOff(s32 flag);

void func_8012dac4(void);
void func_8012f3c0(void);
void func_8012f418(void);
void func_8012f4c0(void);

#pragma dont_inline on
void func_8012dac4(void) {
    u8* mp = marioGetPtr();
    s32 r = irand(10000);
    if (pouchCheckPixlSelected(0xe5) == 0) {
        s32 idx;
        if (r < 2500) {
            idx = 0;
        } else if (r < 5000) {
            idx = 1;
        } else if (r < 7500) {
            idx = 2;
        } else {
            idx = 3;
        }
        spsndSFXOn_3D(lbl_80426a28[*(s8*)(mp + 0x38)][idx], mp + 0x5c);
    }
}
#pragma dont_inline off


extern void * wpadGetWork(void);
extern void * memset(void *, s32, u32);
extern s32 abs(s32);

typedef struct AcrobatVec {
    f32 x;
    f32 y;
    f32 z;
} AcrobatVec;

s32 func_8012e3c0(void);
s32 func_8012e3c0(void) {
    AcrobatVec smooth[60];
    s8 dirX[60];
    s8 dirY[60];
    s8 dirZ[60];
    f32 deltaX[8];
    f32 deltaY[8];
    f32 deltaZ[8];
    AcrobatVec refVec;
    s8 idxX[10];
    s8 idxY[10];
    s8 idxZ[10];

    u8 * mp = marioGetPtr();
    u8 * samples = (u8 *)wpadGetWork() + 0x217c;
    s32 count = *(s32 *)(mp + 0x14b0);
    s32 n;
    s32 i, j;
    s32 cntX, cntY, cntZ;
    s32 zeroX, zeroY, zeroZ;
    s32 gapX, gapY, gapZ;
    s32 numDX, numDY, numDZ;
    f32 maxX, maxY, maxZ;
    s32 limit;

    if (count < 5) {
        return -1;
    }
    n = (count > 60) ? 60 : count;

    for (i = n - 1; i >= 0; i--) {
        f32 sx, sy, sz;
        sx = sy = sz = 0.0f;
        for (j = 2; j >= -2; j--) {
            s32 idx = i + j;
            if (idx < 0) {
                idx = 0;
            } else if (idx >= n) {
                idx = n - 1;
            }
            sx += *(f32 *)(samples + idx * 0x84 + 0xc);
            sy += *(f32 *)(samples + idx * 0x84 + 0x10);
            sz += *(f32 *)(samples + idx * 0x84 + 0x14);
        }
        smooth[i].x = sx / 5.0f;
        smooth[i].y = sy / 5.0f;
        smooth[i].z = sz / 5.0f;
        smooth[i].x = 0.001f * (f32)(s32)(1000.0f * smooth[i].x);
        smooth[i].y = 0.001f * (f32)(s32)(1000.0f * smooth[i].y);
        smooth[i].z = 0.001f * (f32)(s32)(1000.0f * smooth[i].z);
    }

    {
        typedef struct AcrobatVecRaw {
            u32 x;
            u32 y;
            u32 z;
        } AcrobatVecRaw;
        *(AcrobatVecRaw *)&refVec = *(AcrobatVecRaw *)&smooth[0];
    }
    dirZ[0] = 0;
    dirY[0] = 0;
    dirX[0] = 0;
    for (i = 1; i < n; i++) {
        f32 diff, thresh;
        if (dirX[i - 1] == 0) {
            diff = smooth[i].x - refVec.x;
            thresh = 0.1f;
        } else {
            diff = smooth[i].x - smooth[i - 1].x;
            thresh = 0.001f;
        }
        if (__fabsf(diff) < thresh) {
            dirX[i] = 0;
        } else if (diff > 0.0f) {
            dirX[i] = 1;
        } else {
            dirX[i] = -1;
        }

        if (dirY[i - 1] == 0) {
            diff = smooth[i].y - refVec.y;
            thresh = 0.1f;
        } else {
            diff = smooth[i].y - smooth[i - 1].y;
            thresh = 0.001f;
        }
        if (__fabsf(diff) < thresh) {
            dirY[i] = 0;
        } else if (diff > 0.0f) {
            dirY[i] = 1;
        } else {
            dirY[i] = -1;
        }

        if (dirZ[i - 1] == 0) {
            diff = smooth[i].z - refVec.z;
            thresh = 0.1f;
        } else {
            diff = smooth[i].z - smooth[i - 1].z;
            thresh = 0.001f;
        }
        if (__fabsf(diff) < thresh) {
            dirZ[i] = 0;
        } else if (diff > 0.0f) {
            dirZ[i] = 1;
        } else {
            dirZ[i] = -1;
        }

        if (i >= 2) {
            if (dirX[i] != dirX[i - 1] && dirX[i] == dirX[i - 2]) {
                dirX[i - 1] = dirX[i];
            }
            if (dirY[i] != dirY[i - 1] && dirY[i] == dirY[i - 2]) {
                dirY[i - 1] = dirY[i];
            }
            if (dirZ[i] != dirZ[i - 1] && dirZ[i] == dirZ[i - 2]) {
                dirZ[i - 1] = dirZ[i];
            }
        }
        if (i >= 3) {
            if (dirX[i] != dirX[i - 1] && dirX[i] != dirX[i - 2] && dirX[i] == dirX[i - 3]) {
                dirX[i - 2] = dirX[i - 1] = dirX[i];
            }
            if (dirY[i] != dirY[i - 1] && dirY[i] != dirY[i - 2] && dirY[i] == dirY[i - 3]) {
                dirY[i - 2] = dirY[i - 1] = dirY[i];
            }
            if (dirZ[i] != dirZ[i - 1] && dirZ[i] != dirZ[i - 2] && dirZ[i] == dirZ[i - 3]) {
                dirZ[i - 2] = dirZ[i - 1] = dirZ[i];
            }
        }
        if (dirX[i] != dirX[i - 1]) {
            refVec.x = smooth[i].x;
        }
        if (dirY[i] != dirY[i - 1]) {
            refVec.y = smooth[i].y;
        }
        if (dirZ[i] != dirZ[i - 1]) {
            refVec.z = smooth[i].z;
        }
    }

    memset(idxX, -1, 10);
    memset(idxY, -1, 10);
    memset(idxZ, -1, 10);
    cntZ = 0;
    idxZ[0] = (s8)cntZ;
    idxY[0] = (s8)cntZ;
    idxX[0] = (s8)cntZ;
    cntY = 0;
    cntX = 0;
    zeroZ = 0;
    zeroY = 0;
    zeroX = 0;
    for (i = 1; i < n; i++) {
        if (cntX < 9) {
            s8 prev = dirX[idxX[cntX]];
            if (prev == 0) {
                if (dirX[i] != 0) {
                    idxX[++cntX] = (s8)i;
                }
            } else if (zeroX > 0) {
                if (dirX[i] == 0) {
                    zeroX++;
                    if (zeroX > 4) {
                        idxX[++cntX] = (s8)(i - (zeroX - 1));
                        zeroX = 0;
                    }
                } else {
                    if (dirX[i] != prev) {
                        idxX[++cntX] = (s8)i;
                        zeroX = 0;
                    } else {
                        zeroX = 0;
                    }
                }
            } else {
                if (dirX[i] == 0) {
                    zeroX = 1;
                } else if (dirX[i] * prev < 0) {
                    idxX[++cntX] = (s8)i;
                }
            }
        }
        if (cntY < 9) {
            s8 prev = dirY[idxY[cntY]];
            if (prev == 0) {
                if (dirY[i] != 0) {
                    idxY[++cntY] = (s8)i;
                }
            } else if (zeroY > 0) {
                if (dirY[i] == 0) {
                    zeroY++;
                    if (zeroY > 4) {
                        idxY[++cntY] = (s8)(i - (zeroY - 1));
                        zeroY = 0;
                    }
                } else {
                    if (dirY[i] != prev) {
                        idxY[++cntY] = (s8)i;
                        zeroY = 0;
                    } else {
                        zeroY = 0;
                    }
                }
            } else {
                if (dirY[i] == 0) {
                    zeroY = 1;
                } else if (dirY[i] * prev < 0) {
                    idxY[++cntY] = (s8)i;
                }
            }
        }
        if (cntZ < 9) {
            s8 prev = dirZ[idxZ[cntZ]];
            if (prev == 0) {
                if (dirZ[i] != 0) {
                    idxZ[++cntZ] = (s8)i;
                }
            } else if (zeroZ > 0) {
                if (dirZ[i] == 0) {
                    zeroZ++;
                    if (zeroZ > 4) {
                        idxZ[++cntZ] = (s8)(i - (zeroZ - 1));
                        zeroZ = 0;
                    }
                } else {
                    if (dirZ[i] != prev) {
                        idxZ[++cntZ] = (s8)i;
                        zeroZ = 0;
                    } else {
                        zeroZ = 0;
                    }
                }
            } else {
                if (dirZ[i] == 0) {
                    zeroZ = 1;
                } else if (dirZ[i] * prev < 0) {
                    idxZ[++cntZ] = (s8)i;
                }
            }
        }
    }

    if (cntX < 9) {
        *(s8 *)((s32)idxX + (s32)(cntX + 1)) = (s8)(n - 1);
    }
    if (cntY < 9) {
        *(s8 *)((s32)idxY + (s32)(cntY + 1)) = (s8)(n - 1);
    }
    if (cntZ < 9) {
        *(s8 *)((s32)idxZ + (s32)(cntZ + 1)) = (s8)(n - 1);
    }

    gapX = idxX[1] - idxX[0];
    gapY = idxY[1] - idxY[0];
    gapZ = idxZ[1] - idxZ[0];
    if (gapX >= 15 && gapY >= 15 && gapZ >= 15) {
        return -1;
    }

    numDX = 0;
    for (i = 1; idxX[i] > 0 && i < 10; i++) {
        if (idxX[i + 1] < 0) {
            break;
        }
        if (dirX[idxX[i]] == 0) {
            if (idxX[i + 1] - idxX[i] >= 5) {
                break;
            }
        } else {
            deltaX[numDX] = smooth[idxX[i + 1] - 1].x - smooth[idxX[i] - 1].x;
            numDX++;
            if (numDX >= 8) {
                break;
            }
        }
    }
    if (numDX == 0) {
        deltaX[0] = 0.0f;
        numDX = 1;
    }

    numDY = 0;
    for (i = 1; idxY[i] > 0 && i < 10; i++) {
        if (idxY[i + 1] < 0) {
            break;
        }
        if (dirY[idxY[i]] == 0) {
            if (idxY[i + 1] - idxY[i] >= 5) {
                break;
            }
        } else {
            deltaY[numDY] = smooth[idxY[i + 1] - 1].y - smooth[idxY[i] - 1].y;
            numDY++;
            if (numDY >= 8) {
                break;
            }
        }
    }
    if (numDY == 0) {
        deltaY[0] = 0.0f;
        numDY = 1;
    }

    numDZ = 0;
    for (i = 1; idxZ[i] > 0 && i < 10; i++) {
        if (idxZ[i + 1] < 0) {
            break;
        }
        if (dirZ[idxZ[i]] == 0) {
            if (idxZ[i + 1] - idxZ[i] >= 5) {
                break;
            }
        } else {
            deltaZ[numDZ] = smooth[idxZ[i + 1] - 1].z - smooth[idxZ[i] - 1].z;
            numDZ++;
            if (numDZ >= 8) {
                break;
            }
        }
    }
    if (numDZ == 0) {
        deltaZ[0] = 0.0f;
        numDZ = 1;
    }

    maxX = deltaX[0];
    limit = (numDX >= 3) ? 3 : numDX;
    for (i = 1; i < limit; i++) {
        if (__fabsf(maxX) < __fabsf(deltaX[i])) {
            maxX = deltaX[i];
        }
    }
    maxY = deltaY[0];
    limit = (numDY >= 3) ? 3 : numDY;
    for (i = 1; i < limit; i++) {
        if (__fabsf(maxY) < __fabsf(deltaY[i])) {
            maxY = deltaY[i];
        }
    }
    maxZ = deltaZ[0];
    limit = (numDZ >= 3) ? 3 : numDZ;
    for (i = 1; i < limit; i++) {
        if (__fabsf(maxZ) < __fabsf(deltaZ[i])) {
            maxZ = deltaZ[i];
        }
    }

    if (gapY < 10 && __fabsf(maxY) > 0.35f) {
        if (gapX >= 5 && gapX < 10 && gapY >= 5) {
            if (__fabsf(maxX) > 0.5f) {
                if (numDY >= 2 && __fabsf(deltaY[0]) > 0.5f && __fabsf(deltaY[1]) > 0.5f) {
                    return -1;
                }
                if (numDZ >= 3) {
                    for (i = 0; i < numDZ; i++) {
                        if (__fabsf(deltaZ[i]) >= 1.0f) {
                            break;
                        }
                    }
                    if (i < numDZ) {
                        return -1;
                    }
                }
                if (maxX < 0.0f) {
                    return 1;
                } else {
                    return 0;
                }
            } else if (__fabsf(maxX) > 0.1f && __fabsf(smooth[0].x) > 0.5f) {
                return (smooth[0].x > 0.0f) ? 1 : 0;
            }
        }
        if (gapZ >= 5 && gapZ < 10 && gapY >= 5 && __fabsf(maxZ) > 0.5f) {
            return (maxZ < 0.0f) ? 2 : 3;
        }
    } else if (__fabsf(maxY) > 0.3f) {
        if (gapX >= 5 && gapX < 10) {
            if (maxX > 0.5f) {
                return 0;
            }
            if (maxX < -0.5f) {
                return 1;
            }
        }
        if (gapX > 0 && gapX < 10 && numDX > 0 && numDX <= 2 && __fabsf(maxX) > 0.7f) {
            return (maxX > 0.0f) ? 0 : 1;
        }
        if (gapZ > 0 && gapZ < 10 && numDZ > 0 && numDZ <= 2 && __fabsf(maxZ) > 0.7f && __fabsf(maxZ) < 1.0f && numDY > 0 && numDY <= 2) {
            return (maxZ < 0.0f) ? 2 : 3;
        }
    } else if (__fabsf(maxY) > 0.1f && gapX >= 5 && gapX < 10 && maxX > 0.5f) {
        return 0;
    }

    if (gapY < 5) {
        if (numDZ > 0 && numDY >= 2 && numDY < 5) {
            for (i = 0; i < numDZ; i++) {
                if (__fabsf(deltaZ[i]) >= 1.0f) {
                    break;
                }
            }
            if (i == numDZ) {
                if (numDY == 2) {
                    if (deltaY[0] > 0.75f && deltaY[1] < -1.0f) {
                        return 6;
                    }
                    if (deltaY[0] < -0.75f && deltaY[1] > 1.0f) {
                        return 7;
                    }
                } else {
                    if (deltaY[0] > 0.75f && deltaY[1] < -1.0f && deltaY[2] > 0.75f) {
                        return 6;
                    }
                    if (deltaY[0] < -0.75f && deltaY[1] > 1.0f && deltaY[2] < -0.75f) {
                        return 7;
                    }
                }
            }
        }
        if (numDZ >= 5 && numDY >= 5) {
            f32 peakZ = 0.0f;
            s32 negCnt = 0;
            s32 posCnt = 0;
            s32 sameSign;
            s32 oppSign;
            for (i = 0; i < cntZ; i++) {
                if (idxZ[i] > 0) {
                    if (__fabsf(smooth[idxZ[i] - 1].z) > peakZ) {
                        peakZ = __fabsf(smooth[idxZ[i] - 1].z);
                    }
                    if (smooth[idxZ[i] - 1].z < -0.2f) {
                        negCnt++;
                    }
                    if (smooth[idxZ[i] - 1].z > 0.2f) {
                        posCnt++;
                    }
                }
            }
            sameSign = 0;
            oppSign = 0;
            for (i = 0; i < n; i++) {
                if (dirY[i] * dirZ[i] > 0) {
                    sameSign++;
                } else if (dirY[i] * dirZ[i] < 0) {
                    oppSign++;
                }
            }
            if (__fabsf(deltaZ[0]) > 1.0f && peakZ > 1.0f) {
                if (__abs(posCnt - negCnt) >= 4) {
                    return (posCnt > negCnt) ? 8 : 9;
                }
                if (deltaZ[0] > 1.0f && negCnt - posCnt >= 1 && oppSign - sameSign > 6) {
                    return 9;
                }
                if (deltaZ[0] < -1.0f && posCnt - negCnt >= 1 && oppSign - sameSign > 6) {
                    return 8;
                }
            }
        }
    }

    return -1;
}

void func_8012f3c0(void) {
    u8* mp = marioGetPtr();
    AcrobatCb cb = *(AcrobatCb*)(mp + 0x14dc);
    if (cb != 0 && cb(1) != 0) {
        *(AcrobatCb*)(mp + 0x14dc) = 0;
    }
    func_8012db74();
}

void func_8012f418(void) {
    u8* mp = marioGetPtr();
    *(s32*)(mp + 0x14b8) = 0;
    *(s32*)(mp + 0x14bc) = 0;
    *(u16*)(mp + 0x1498) &= ~4;
    *(u16*)(mp + 0x1498) |= 1;
    if (*(s8*)(mp + 0x317) < -60) {
        *(s32*)(mp + 0x14c0) = 0x10;
    } else if (*(s8*)(mp + 0x317) > 60) {
        *(s32*)(mp + 0x14c0) = 0x20;
    } else if (*(s8*)(mp + 0x316) < -60) {
        *(s32*)(mp + 0x14c0) = 0x40;
    } else if (*(s8*)(mp + 0x316) > 60) {
        *(s32*)(mp + 0x14c0) = 0x80;
    } else {
        *(s32*)(mp + 0x14c0) = 0;
    }
    *(s32*)(mp + 0x14b0) = 0;
}

void func_8012f4c0(void) {
    u8* mp = marioGetPtr();
    u8* mp2;
    void* eff;
    AcrobatCb cb = *(AcrobatCb*)(mp + 0x14dc);
    if (cb != 0) {
        cb(2);
        *(AcrobatCb*)(mp + 0x14dc) = 0;
    }
    eff = effNameToPtr(lbl_805ae03c);
    if (eff != 0) {
        effSoftDelete(eff);
    }
    mp2 = marioGetPtr();
    {
        s32 sfx = *(s32*)(mp2 + 0x14a8);
        if ((u32)sfx != 0xffffffffU) {
            func_8023b38c(sfx, 300);
            *(s32*)(mp2 + 0x14a8) = -1;
        }
    }
    *(s32*)(mp + 0x14b8) = 0;
    *(s32*)(mp + 0x14bc) = 0;
    *(u16*)(mp + 0x1498) = 0;
    *(f32*)(mp + 0x149c) = 0.0f;
    *(s32*)(mp + 0x14a0) = 0;
    *(s32*)(mp + 0x14a4) = 0;
    *(s32*)(mp + 0x14ac) = 0;
    *(f32*)(mp + 0x14b4) = 0.0f;
    marioEffectFlagOff(2);
}


extern void marioChgPose(const char *);
extern void marioEffectFlagOn(s32);
extern const char lbl_80333f20[];
s32 func_8012f90c(s32 state);
s32 func_8012fa0c(s32 state);

s32 func_8012f90c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x56);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x47);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
            }
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            break;
        case 2:
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
    }
    return 0;
}

s32 func_8012fa0c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x56);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x60);
                    break;
            }
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            break;
        case 2:
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
    }
    return 0;
}

#ifdef __cplusplus
typedef struct MaVec3 {
    f32 x;
    f32 y;
    f32 z;
} MaVec3;

extern const char lbl_80333f20[];
extern void marioChgPose(const char *pose);
extern void marioEffectFlagOn(s32 flag);
s32 func_8012f584(s32 dir, s32 count, f32 speed);

s32 func_8012fb0c(s32 state);
s32 func_8012fcb4(s32 state);
s32 func_8012fe5c(s32 state);
s32 func_8012ffe0(s32 state);
s32 func_80130164(s32 state);
s32 func_801302e8(s32 state);
s32 func_8013046c(s32 state);
s32 func_80130638(s32 state);
s32 func_8013075c(s32 state);
s32 func_80130884(s32 state);

s32 func_8012fb0c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x65);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x6a);
                    break;
            }
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                MaVec3 rot = {0.0f, 180.0f, 0.0f};
                *(MaVec3 *)(mp + 0xb0) = rot;
            }
            *(f32 *)(mp + 0x14b4) = 30.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(f32 *)(mp + 0x14b4) == 0.0f) {
                MaVec3 zero = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xb0) = zero;
            }
            break;
        case 2: {
            MaVec3 zero = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = zero;
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_8012fcb4(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x65);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x6a);
                    break;
            }
            if (*(f32 *)(mp + 0x184) == 180.0f) {
                MaVec3 rot = {0.0f, 180.0f, 0.0f};
                *(MaVec3 *)(mp + 0xb0) = rot;
            }
            *(f32 *)(mp + 0x14b4) = 30.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(f32 *)(mp + 0x14b4) == 0.0f) {
                MaVec3 zero = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xb0) = zero;
            }
            break;
        case 2: {
            MaVec3 zero = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = zero;
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_8012fe5c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x6f);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x4c);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
            }
            *(s32 *)(mp + 0x14e0) = 0;
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) == 0) {
                if (func_8012f584(2, 1, 24.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 1;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_8012ffe0(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x6f);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x4c);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
            }
            *(s32 *)(mp + 0x14e0) = 0;
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) == 0) {
                if (func_8012f584(3, 1, 24.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 1;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_80130164(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x5b);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x6f);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x47);
                    break;
            }
            *(s32 *)(mp + 0x14e0) = 0;
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                if (func_8012f584(5, 1, 24.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 0x63;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_801302e8(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    marioChgPose(lbl_80333f20 + 0x60);
                    break;
                case 1:
                    marioChgPose(lbl_80333f20 + 0x60);
                    break;
                case 2:
                    marioChgPose(lbl_80333f20 + 0x51);
                    break;
                case 3:
                    marioChgPose(lbl_80333f20 + 0x6f);
                    break;
            }
            *(s32 *)(mp + 0x14e0) = 0;
            *(f32 *)(mp + 0x14b4) = 36.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                if (func_8012f584(6, 1, 24.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 0x63;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_8013046c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            marioChgPose(lbl_80333f20 + 0x56);
            if (*(s32 *)(mp + 0x14c4) == 0x80) {
                *(s32 *)(mp + 0x14e0) = 0;
            } else {
                *(s32 *)(mp + 0x14e0) = 10;
            }
            *(f32 *)(mp + 0x14b4) = 102.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                s32 dir;
                switch (*(s32 *)(mp + 0x14e0)) {
                    case 0: dir = 2; break;
                    case 1: dir = 0; break;
                    case 2: dir = 3; break;
                    case 3: dir = 1; break;
                    case 10: dir = 3; break;
                    case 11: dir = 0; break;
                    case 12: dir = 2; break;
                    case 13: dir = 1; break;
                    default:
                        __assert2(lbl_80333f20, 0xa3f, lbl_80333f20 + 0x74, lbl_80333f20 + 0x76);
                        break;
                }
                if (func_8012f584(dir, 1, 22.5f) != 0) {
                    if (*(s32 *)(mp + 0x14e0) == 3 || *(s32 *)(mp + 0x14e0) == 13) {
                        *(s32 *)(mp + 0x14e0) = 0x63;
                    } else {
                        *(s32 *)(mp + 0x14e0) += 1;
                    }
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_80130638(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            marioChgPose(lbl_80333f20 + 0x56);
            *(s32 *)(mp + 0x14e0) = *(s32 *)(mp + 0x14c4);
            *(f32 *)(mp + 0x14b4) = 102.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                if (func_8012f584((*(s32 *)(mp + 0x14e0) == 0x40) ? 3 : 2, 4, 90.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 0x63;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_8013075c(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            marioChgPose(lbl_80333f20 + 0x56);
            *(s32 *)(mp + 0x14e0) = *(s32 *)(mp + 0x14c4);
            *(f32 *)(mp + 0x14b4) = 102.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                if (func_8012f584((*(s32 *)(mp + 0x14e0) == 0x40) ? 2 : 3, 4, 90.0f) != 0) {
                    *(s32 *)(mp + 0x14e0) = 0x63;
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

s32 func_80130884(s32 state) {
    u8 *mp = marioGetPtr();
    switch (state) {
        case 0:
            marioChgPose(lbl_80333f20 + 0x60);
            if (*(s32 *)(mp + 0x14c4) == 0x80) {
                *(s32 *)(mp + 0x14e0) = 0;
            } else {
                *(s32 *)(mp + 0x14e0) = 10;
            }
            *(f32 *)(mp + 0x14b4) = 102.0f;
            marioEffectFlagOn(2);
            break;
        case 1:
            if (*(s32 *)(mp + 0x14e0) != 0x63) {
                s32 dir;
                switch (*(s32 *)(mp + 0x14e0)) {
                    case 0: dir = 2; break;
                    case 1: dir = 0; break;
                    case 2: dir = 3; break;
                    case 3: dir = 1; break;
                    case 10: dir = 3; break;
                    case 11: dir = 0; break;
                    case 12: dir = 2; break;
                    case 13: dir = 1; break;
                    default:
                        __assert2(lbl_80333f20, 0xadf, lbl_80333f20 + 0x74, lbl_80333f20 + 0x76);
                        break;
                }
                if (func_8012f584(dir, 1, 22.5f) != 0) {
                    if (*(s32 *)(mp + 0x14e0) == 3 || *(s32 *)(mp + 0x14e0) == 13) {
                        *(s32 *)(mp + 0x14e0) = 0x63;
                    } else {
                        *(s32 *)(mp + 0x14e0) += 1;
                    }
                }
            }
            break;
        case 2: {
            MaVec3 z1 = {0.0f, 0.0f, 0.0f};
            *(MaVec3 *)(mp + 0xb0) = z1;
            {
                MaVec3 z2 = {0.0f, 0.0f, 0.0f};
                *(MaVec3 *)(mp + 0xa4) = z2;
            }
            *(f32 *)(mp + 0x14b4) = 0.0f;
            marioEffectFlagOff(2);
            break;
        }
    }
    return 0;
}

extern f32 marioGameGetSpeedScale(void);
extern s32 strcmp(const char *a, const char *b);
extern f32 func_801318f8(void);
extern f32 func_801318bc(void);
extern void PSVECScale(const void *src, void *dst, f32 scale);

s32 func_8012f584(s32 dir, s32 count, f32 speed) {
    u8 *mp = marioGetPtr();
    f32 totalAngle = 360.0f * (f32)count;
    f32 step = (totalAngle / speed) * marioGameGetSpeedScale();
    f32 scale;
    s32 done;

    {
        s8 chr = *(s8 *)(mp + 0x38);
        if (chr == 2 && strcmp(*(const char **)(mp + 0x1c), lbl_80333f20 + 0x47) == 0) {
            scale = 0.6f * func_801318f8();
        } else if (chr == 0 && strcmp(*(const char **)(mp + 0x1c), lbl_80333f20 + 0x4c) == 0) {
        scale = 0.57f * func_801318bc();
        } else {
            scale = 0.5f * func_801318bc();
        }
    }

    done = 0;
    switch (dir) {
        case 0:
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0xb0) += step;
                if (*(f32 *)(mp + 0xb0) >= totalAngle) {
                    *(f32 *)(mp + 0xb0) = 0.0f;
                    done = 1;
                }
            } else {
                *(f32 *)(mp + 0xb0) -= step;
                if (*(f32 *)(mp + 0xb0) <= -totalAngle) {
                    *(f32 *)(mp + 0xb0) = 0.0f;
                    done = 1;
                }
            }
            PSVECScale(mp + 0x1370, mp + 0xa4, scale);
            break;
        case 1:
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0xb0) -= step;
                if (*(f32 *)(mp + 0xb0) <= -totalAngle) {
                    *(f32 *)(mp + 0xb0) = 0.0f;
                    done = 1;
                }
            } else {
                *(f32 *)(mp + 0xb0) += step;
                if (*(f32 *)(mp + 0xb0) >= totalAngle) {
                    *(f32 *)(mp + 0xb0) = 0.0f;
                    done = 1;
                }
            }
            PSVECScale(mp + 0x1370, mp + 0xa4, scale);
            break;
        case 2:
            *(f32 *)(mp + 0xb4) += step;
            if (*(f32 *)(mp + 0xb4) >= totalAngle) {
                *(f32 *)(mp + 0xb4) = 0.0f;
                done = 1;
            }
            break;
        case 3:
            *(f32 *)(mp + 0xb4) -= step;
            if (*(f32 *)(mp + 0xb4) <= -totalAngle) {
                *(f32 *)(mp + 0xb4) = 0.0f;
                done = 1;
            }
            break;
        case 4:
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0xb4) -= step;
                if (*(f32 *)(mp + 0xb4) <= -totalAngle) {
                    *(f32 *)(mp + 0xb4) = 0.0f;
                    done = 1;
                }
            } else {
                *(f32 *)(mp + 0xb4) += step;
                if (*(f32 *)(mp + 0xb4) >= totalAngle) {
                    *(f32 *)(mp + 0xb4) = 0.0f;
                    done = 1;
                }
            }
            break;
        case 5:
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0xb8) -= step;
                if (*(f32 *)(mp + 0xb8) <= -totalAngle) {
                    *(f32 *)(mp + 0xb8) = 0.0f;
                    done = 1;
                }
            } else {
                *(f32 *)(mp + 0xb8) += step;
                if (*(f32 *)(mp + 0xb8) >= totalAngle) {
                    *(f32 *)(mp + 0xb8) = 0.0f;
                    done = 1;
                }
            }
            PSVECScale(mp + 0x1370, mp + 0xa4, scale);
            break;
        case 6:
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0xb8) += step;
                if (*(f32 *)(mp + 0xb8) >= totalAngle) {
                    *(f32 *)(mp + 0xb8) = 0.0f;
                    done = 1;
                }
            } else {
                *(f32 *)(mp + 0xb8) -= step;
                if (*(f32 *)(mp + 0xb8) <= -totalAngle) {
                    *(f32 *)(mp + 0xb8) = 0.0f;
                    done = 1;
                }
            }
            PSVECScale(mp + 0x1370, mp + 0xa4, scale);
            break;
    }
    return done;
}



extern u8 lbl_80426840[];
extern const char *lbl_805ae038;
extern u8 *gp;
extern f32 marioGameGetSpeedScale(void);
extern void pouchRegisterStylishCombo(s32 combo);
extern void pouchAddXp(s32 xp);
extern void effDelete(void *eff);
extern void *func_800cc01c(s32 id, f32 x, f32 y, f32 z, f32 scale);
extern void effSetName(void *eff, const char *name);
extern u8 *animPoseGetAnimBaseDataPtr(s32 animId);
extern void func_8012b7f8(AcrobatVec *out, f32 x, f32 y);
extern void func_800d17c8(s32 a, s32 xp, s32 mult, f32 x, f32 y, f32 z);
extern void *func_800cf3c4(s32 rank, s32 frames, f32 x, f32 y, f32 z);
extern void func_800cfe74(void *eff, s32 delta);
extern void *camGetPtr(s32 id);
extern f32 reviseAngle(f32 ang);
extern void sincosf(f32 ang, f32 *s, f32 *c);
extern f32 frand(f32 max);
extern void effSpmConfetti(s32 type, s32 count, f32 x, f32 y, f32 z);
extern s32 spsndSFXOn(const char *name);
extern s32 spsndSFXOn_UnkEffect(const char *name, s32 fade);

typedef struct AcrobatEntry {
    u32 pattern;
    s32 len;
    f32 mult;
    AcrobatCb cb;
} AcrobatEntry;

void func_8012db74(void) {
    u8 *tbl = lbl_80426840;
    u8 *mp = marioGetPtr();
    AcrobatEntry **list;
    AcrobatEntry *e;


    if (!(*(u16 *)(mp + 0x1498) & 1U)) {
        return;
    }

    {
        s32 cancel = 0;
        if (*(s32 *)(mp + 0x1c4) != 0 || (*(u32 *)(mp + 4) & 0x00000100U)) {
            cancel = 1;
        } else {
            u16 mot = *(u16 *)(mp + 0x2c);
            if (mot == 0x24 || mot == 0x0e || mot == 0x2a) {
                *(s32 *)(mp + 0x14b8) = 0;
                *(s32 *)(mp + 0x14bc) = 0;
                *(u16 *)(mp + 0x1498) |= 4;
                return;
            }
            if (mot != 9 && mot != 10 && mot != 0x4a) {
                cancel = 1;
            }
        }
        if (cancel) {
            func_8012f4c0();
            return;
        }
    }

    if (*(u16 *)(mp + 0x1498) & 4U) {
        return;
    }

    if (*(s32 *)(mp + 0x14bc) > 0) {
        *(f32 *)(mp + 0x14c8) -= marioGameGetSpeedScale();
        if (*(f32 *)(mp + 0x14c8) <= 0.0f) {
            *(s32 *)(mp + 0x14b8) = 0;
            *(s32 *)(mp + 0x14bc) = 0;
        }
    }

    switch (func_8012e3c0()) {
        case 0:
            *(s32 *)(mp + 0x14b8) = 0;
            *(s32 *)(mp + 0x14c4) = 0x10;
            *(s32 *)(mp + 0x14bc) = 2;
            break;
        case 1:
            *(s32 *)(mp + 0x14b8) = 0x12;
            *(s32 *)(mp + 0x14c4) = 0x20;
            *(s32 *)(mp + 0x14bc) = 2;
            break;
        case 2:
            *(s32 *)(mp + 0x14b8) = 0x10;
            *(s32 *)(mp + 0x14c4) = 0x20;
            *(s32 *)(mp + 0x14bc) = 2;
            break;
        case 3:
            *(s32 *)(mp + 0x14b8) = 2;
            *(s32 *)(mp + 0x14c4) = 0x10;
            *(s32 *)(mp + 0x14bc) = 2;
            break;
        case 4:
            *(s32 *)(mp + 0x14b8) = 0x49;
            *(s32 *)(mp + 0x14c4) = 0x80;
            *(s32 *)(mp + 0x14bc) = 3;
            break;
        case 5:
            *(s32 *)(mp + 0x14b8) = 0xdb;
            *(s32 *)(mp + 0x14c4) = 0x40;
            *(s32 *)(mp + 0x14bc) = 3;
            break;
        case 6:
            *(s32 *)(mp + 0x14b8) = 4;
            *(s32 *)(mp + 0x14c4) = 0;
            *(s32 *)(mp + 0x14bc) = 1;
            break;
        case 7:
            *(s32 *)(mp + 0x14b8) = 5;
            *(s32 *)(mp + 0x14c4) = 0;
            *(s32 *)(mp + 0x14bc) = 1;
            break;
        case 8:
            *(s32 *)(mp + 0x14b8) = 0x659;
            *(s32 *)(mp + 0x14c4) = 0x40;
            *(s32 *)(mp + 0x14bc) = 4;
            break;
        case 9:
            *(s32 *)(mp + 0x14b8) = 0x2cb;
            *(s32 *)(mp + 0x14c4) = 0x80;
            *(s32 *)(mp + 0x14bc) = 4;
            break;
        default:
            *(s32 *)(mp + 0x14c4) = 0;
            break;
    }

    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            list = (AcrobatEntry **)(tbl + 0x150);
            break;
        case 1:
            list = (AcrobatEntry **)(tbl + 0x15c);
            break;
        case 2:
            list = (AcrobatEntry **)(tbl + 0x168);
            break;
        case 3:
        default:
            list = (AcrobatEntry **)(tbl + 0x174);
            break;
    }

    s32 *bgmIdxTbl = (s32 *)(tbl + 0x1c0);
    const char **bgmTbl = (const char **)(tbl + 0x1a8);
    s32 *effIdTbl = (s32 *)(tbl + 0x228);
    const char **sfxTbl = (const char **)(tbl + 0x180);
    while ((e = *list) != NULL) {
        while (e->len != 0) {
            if (*(s32 *)(mp + 0x14bc) >= e->len &&
                ((*(u32 *)(mp + 0x14b8) >> ((*(s32 *)(mp + 0x14bc) - e->len) * 3)) == e->pattern)) {
                s32 mult;
                s32 xp;
                s32 prevRank, rank;
                void *eff;
                u8 *effWork;
                s32 digits, p10;
                AcrobatVec scorePos;
                s32 confettiType, confettiCount, i;
                u8 *m2;

                if (*(AcrobatCb *)(mp + 0x14dc) != NULL) {
                    (*(AcrobatCb *)(mp + 0x14dc))(2);
                }
                {
                    AcrobatCb cb = e->cb;
                    *(AcrobatCb *)(mp + 0x14dc) = cb;
                    if (cb(0) != 0) {
                        *(AcrobatCb *)(mp + 0x14dc) = NULL;
                    }
                }
                *(u16 *)(mp + 0x1498) |= 4;
                *(s32 *)(mp + 0x14b8) = 0;
                *(s32 *)(mp + 0x14bc) = 0;
                *(s32 *)(mp + 0x14ac) += 1;
                pouchRegisterStylishCombo(*(s32 *)(mp + 0x14ac));

                mult = 1;
                if (*(u32 *)(mp + 0x10) & 0x00000c00U) {
                    mult = 3;
                }
                xp = (s32)((f32)*(s32 *)(mp + 0x14a0) * e->mult + (f32)*(s32 *)(mp + 0x14a4));
                *(s32 *)(mp + 0x14a4) = xp;
                pouchAddXp(xp * mult);

                prevRank = (s32)(*(f32 *)(mp + 0x149c) - 1.0f);
                *(f32 *)(mp + 0x149c) += e->mult;
                if (*(f32 *)(mp + 0x149c) >= 5.0f) {
                    *(f32 *)(mp + 0x149c) = 5.0f;
                }
                rank = (s32)(*(f32 *)(mp + 0x149c) - 1.0f);
                {
                    s32 ok = 0;
                    if (rank >= 0 && rank < 5) {
                        ok = 1;
                    }
                    if (!ok) {
                        __assert2(lbl_80333f20, 0x3bd, lbl_80333f20 + 0x10, lbl_80333f20 + 0x22);
                    }
                }

                eff = effNameToPtr(lbl_805ae038);
                if (eff != NULL) {
                    effDelete(eff);
                }
                eff = func_800cc01c(effIdTbl[rank], 0.0f, 0.0f, 0.0f, 1.3f);
                effSetName(eff, lbl_805ae038);
                effWork = *(u8 **)((u8 *)eff + 0xc);
                if (*(s32 *)(effWork + 0x30) != -1) {
                    u8 *ad = animPoseGetAnimBaseDataPtr(*(s32 *)(effWork + 0x30));
                    f32 dx = __fabsf(*(f32 *)(ad + 0xd0) - *(f32 *)(ad + 0xdc)) * 1.3f * 8.0f;
                    f32 dy = __fabsf(*(f32 *)(ad + 0xd4) - *(f32 *)(ad + 0xe0)) * 1.3f * 8.0f;
                    *(f32 *)(effWork + 4) -= 0.5f * dx;
                    *(f32 *)(effWork + 8) -= 0.5f * dy;
                }

                digits = 1;
                p10 = 10;
                while (1) {
                    if (*(s32 *)(mp + 0x14a4) < p10) {
                        break;
                    }
                    p10 *= 10;
                    digits++;
                }
                func_8012b7f8(&scorePos, -(((f32)digits * 16.0f) * 0.5f), 48.0f + *(f32 *)(effWork + 8));
                func_800d17c8(1, *(s32 *)(mp + 0x14a4), mult, scorePos.x, scorePos.y, scorePos.z);

                eff = effNameToPtr(lbl_805ae03c);
                if (eff == NULL) {
                    effSetName(func_800cf3c4(rank, 1000, 0.0f, 0.0f, 0.0f), lbl_805ae03c);
                } else {
                    func_800cfe74(eff, rank - prevRank);
                }

                if (rank < 2) {
                    confettiType = 2;
                } else {
                    confettiType = (rank < 4) ? 3 : 4;
                }
                confettiCount = rank / 2 + 1;
                for (i = 0; i < confettiCount; i++) {
                    AcrobatVec cpos;
                    camGetPtr(5);
                    if (i == 0) {
                        cpos.x = *(f32 *)(mp + 0x5c);
                        cpos.y = *(f32 *)(mp + 0x60);
                        cpos.z = *(f32 *)(mp + 0x64);
                    } else {
                        f32 s1, c1, s2, c2, dist;
                        sincosf(reviseAngle(90.0f + *(f32 *)(mp + 0x170)), &s1, &c1);
                        if ((*(u32 *)(gp + 0x14) + i) & 1U) {
                            sincosf(10.0f * frand(12.0f) + 210.0f, &s2, &c2);
                        } else {
                            sincosf(10.0f * frand(12.0f) + 30.0f, &s2, &c2);
                        }
                        dist = 50.0f + frand(50.0f);
                        cpos.x = *(f32 *)(mp + 0x5c) + (s1 * dist) * s2;
                        cpos.y = *(f32 *)(mp + 0x60) * c2;
                        cpos.z = *(f32 *)(mp + 0x64) + (c1 * dist) * s2;
                    }
                    effSpmConfetti(confettiType, 10, cpos.x, cpos.y, cpos.z);
                }

                m2 = marioGetPtr();
                spsndSFXOn_3D(sfxTbl[rank], m2 + 0x5c);
                if (*(u32 *)(m2 + 0x14a8) == 0xffffffffU) {
                    *(s32 *)(m2 + 0x14a8) = spsndSFXOn(bgmTbl[bgmIdxTbl[rank]]);
                } else {
                    s32 newBgm = bgmIdxTbl[rank];
                    if (newBgm != bgmIdxTbl[prevRank]) {
                        func_8023b38c(*(s32 *)(m2 + 0x14a8), 750);
                        *(s32 *)(m2 + 0x14a8) = spsndSFXOn_UnkEffect(bgmTbl[newBgm], 750);
                    }
                }
                func_8012dac4();
                break;
            }
            e++;
        }
        list++;
    }

    *(s32 *)(mp + 0x14b0) += 1;
    if (*(s32 *)(mp + 0x14b0) > 1000) {
        *(s32 *)(mp + 0x14b0) = 1000;
    }
}

}
#endif
