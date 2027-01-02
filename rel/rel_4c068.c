#include <common.h>


extern "C" {
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];
void PSMTXIdentity(Mtx34 m);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);

typedef struct Min01Player {
    s32 f00;               // 0x000
    s32 poseId;            // 0x004 (work+0x040)
    s32 f08;               // 0x008
    f32 slidePos;          // 0x00c
    Vec3 pos;              // 0x010
    Vec3 offset;           // 0x01c
    f32 rotY;              // 0x028 (work+0x064)
    f32 dir;               // 0x02c (work+0x068)
    u32 flags;             // 0x030
    Vec3 fallStartPos;     // 0x034
    f32 prevFallTime;      // 0x040
    f32 fallTime;          // 0x044
    f32 respawnTime;       // 0x048
    f32 gameOverTime;      // 0x04c
    s32 state;             // 0x050
    u8 pad_54[0x10];       // 0x054
    f32 invulnTimer;       // 0x064
    u32 blinkFrame;        // 0x068
    u8 pad_6c[0x08];       // 0x06c
    void * charData;       // 0x074 (work+0x0b0)
    u8 pad_78[0x10];       // 0x078
    u8 lifeWork[0x224];    // 0x088
    f32 floatVelX;         // 0x2ac
    f32 floatTimer;        // 0x2b0
    f32 floatDur;          // 0x2b4
    f32 sinkTimer;         // 0x2b8
    Vec3 floatPos;         // 0x2bc
    Vec3 floatBasePos;     // 0x2c8
    u8 pad_2d4[0x0c];      // 0x2d4
    Vec3 floatRot;         // 0x2e0
    f32 starAngle;         // 0x2ec
    f32 starTimer;         // 0x2f0
    f32 stunTimer;         // 0x2f4
    u32 starSfxId;         // 0x2f8
    void * starEff;        // 0x2fc
    s32 animId;            // 0x300 (work+0x33c)
    f32 loopTimes;         // 0x304 (work+0x340)
    f32 prevLoopTimes;     // 0x308 (work+0x344)
    u8 pad_30c[0x04];      // 0x30c
    s32 splashed;          // 0x310
} Min01Player;

typedef struct Min01Work {
    u32 state;             // 0x00
    u8 pad_04[0x08];       // 0x04
    f32 f0c;               // 0x0c
    u8 pad_10[0x04];       // 0x10
    f32 f14;               // 0x14
    u8 pad_18[0x18];       // 0x18
    f32 dt;                // 0x30
    f32 tiltAngle;         // 0x34
    u8 pad_38[0x04];       // 0x38
    Min01Player player;    // 0x3c
} Min01Work;

extern const f32 lbl_80cf2248[];
extern const f64 lbl_80cf2398[];
extern char lbl_80cf1e34[];
extern Min01Work * lbl_80f65bbc;

#define F(off) (lbl_80cf2248[(off) >> 2])
#define D(off) (lbl_80cf2398[(off) >> 3])

const char * func_801bfc14(void * charData, s32 animId);
void animPoseSetAnim(s32 poseId, const char * anim, s32 force);
void animPoseMain(s32 poseId);
f32 animPoseGetLoopTimes(s32 poseId);
f32 reviseAngle(f32 angle);
s32 func_80ca3b4c(void * lifeWork);
void func_80ca3aa0(void * lifeWork);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
s32 func_80254c44(void * eff);
void func_80254c50(void * eff, s32 val);
void spsndSFXOff(u32 sfxId);
void spsndSFXOn(const char * name);
void effSoftDelete(void * eff);
void * mapGetMapObj(const char * name);
void mapObjGetPos(const char * name, Vec3 * pos);
void func_802544b0(s32 a, s32 b, f32 x, f32 y, f32 z, f32 sx, f32 sy);
void func_802548f0(void * eff, f32 x, f32 y, f32 z);
void func_80ca7048(s32 val);
void func_80c93edc(Min01Player * p);
f32 frand(f32 max);
s32 irand(s32 max);
void func_80c95f44(void);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80c92b38(s32 camId, void * param);

#define setPlayerAnimCheck(a) do { \
    Min01Work * _w = lbl_80f65bbc; \
    if (_w->player.poseId >= 0 && _w->player.animId != (a)) { \
        animPoseSetAnim(_w->player.poseId, func_801bfc14(_w->player.charData, (a)), 0); \
        _w->player.animId = (a); \
        _w->player.loopTimes = F(0x0c); \
        _w->player.prevLoopTimes = F(0x0c); \
    } \
} while (0)
#define setPlayerAnimForce(a) do { \
    Min01Work * _w = lbl_80f65bbc; \
    if (_w->player.poseId >= 0) { \
        animPoseSetAnim(_w->player.poseId, func_801bfc14(_w->player.charData, (a)), 1); \
        _w->player.animId = (a); \
        _w->player.loopTimes = F(0x0c); \
        _w->player.prevLoopTimes = F(0x0c); \
    } \
} while (0)

void func_80c91964(void);

void func_80c91964(void) {
    Mtx34 mWork;
    Mtx34 mSlide;
    Mtx34 mUp;
    Mtx34 mOff;
    Mtx34 mRot;
    Mtx34 mPivot1;
    Mtx34 mPivot2;

    Min01Player * p = &lbl_80f65bbc->player;
    if (lbl_80f65bbc->dt > F(0x0c)) {
        if ((lbl_80f65bbc->state & 0xff000000) == 0x08000000) {
            if (p->state != 2 && p->state != 6 && p->state != 5 && p->state != 4 && p->state != 3) {
                f32 move = F(0x70) * (-lbl_80f65bbc->tiltAngle * lbl_80f65bbc->dt);
                if (p->starTimer > F(0x0c)) {
                    move *= F(0x7c);
                }
                p->slidePos += move;

                if (lbl_80f65bbc->dt > F(0x0c) && p->starTimer <= F(0x0c)) {
                    f32 maxSpd = F(0x70) * (F(0x80) * lbl_80f65bbc->dt);
                    f64 absMove = __fabs(move);
                    if (absMove > F(0x54) * maxSpd) {
                        setPlayerAnimCheck(0x1c);
                    } else if (absMove > F(0x84) * maxSpd) {
                        setPlayerAnimCheck(0x1b);
                    } else if (absMove > F(0x88) * maxSpd) {
                        setPlayerAnimCheck(0x1a);
                    } else {
                        setPlayerAnimCheck(0x19);
                    }
                }

                if (p->stunTimer <= F(0x0c)) {
                    if ((move < F(0x0c) && p->dir > F(0x0c)) || (move > F(0x0c) && p->dir < F(0x0c))) {
                        p->dir *= F(0x10);
                    }
                    if (p->dir > F(0x0c)) {
                        if (F(0x40) != p->rotY) {
                            p->rotY = reviseAngle(p->rotY - F(0x8c) * lbl_80f65bbc->dt);
                            if (p->rotY < F(0x40)) {
                                p->rotY = F(0x40);
                            }
                        }
                    } else {
                        if (F(0x0c) != p->rotY) {
                            p->rotY = reviseAngle(p->rotY + F(0x8c) * lbl_80f65bbc->dt);
                            if (p->rotY < F(0x40)) {
                                p->rotY = F(0x0c);
                            }
                        }
                    }
                }
            } else if (p->state == 2) {
                p->prevFallTime = p->fallTime;
                p->fallTime += lbl_80f65bbc->dt;
                if (p->fallTime > F(0x90)) {
                    p->fallTime = F(0x90);
                    if (func_80ca3b4c(&p->lifeWork) <= 0) {
                        lbl_80f65bbc->f14 = lbl_80f65bbc->f0c;
                        p->gameOverTime = F(0x0c);
                        p->offset.y = F(0x94);
                        p->state = 6;
                        p->sinkTimer = F(0x0c);
                        p->floatTimer = F(0x0c);
                        p->floatDur = F(0x0c);
                        p->floatPos = p->pos;
                        p->floatBasePos = p->pos;
                        if (!(p->floatPos.x > F(0x0c))) {
                            p->floatPos.x += F(0x98);
                            p->floatBasePos.x += F(0x98);
                        }
                        p->floatRot = (Vec3) { 0.0f, 0.0f, 90.0f };
                        if (p->f00 == 0) {
                            p->flags |= 0x1000;
                        }
                    } else {
                        p->state = 3;
                        p->slidePos = F(0x0c);
                        p->respawnTime = F(0x0c);
                        setPlayerAnimForce(0x1f);
                        p->offset.y = F(0x9c);
                        if (lbl_80f65bbc->player.dir > F(0x0c)) {
                            lbl_80f65bbc->player.rotY = F(0x40);
                        } else {
                            lbl_80f65bbc->player.rotY = F(0x0c);
                        }
                    }
                }
            } else if (p->state == 5) {
                p->prevFallTime = p->fallTime;
                p->fallTime += lbl_80f65bbc->dt;
                if (p->pos.y < F(0xa0)) {
                    if (func_80ca3b4c(&p->lifeWork) <= 0) {
                        lbl_80f65bbc->f14 = lbl_80f65bbc->f0c;
                        p->gameOverTime = F(0x0c);
                        p->state = 6;
                        p->sinkTimer = F(0x0c);
                        p->floatTimer = F(0x0c);
                        p->floatDur = F(0x0c);
                        p->floatPos = p->pos;
                        p->floatBasePos = p->pos;
                        if (!(p->floatPos.x > F(0x0c))) {
                            p->floatPos.x += F(0x98);
                            p->floatBasePos.x += F(0x98);
                        }
                        p->floatRot = (Vec3) { 0.0f, 0.0f, 90.0f };
                        if (p->f00 == 0) {
                            p->flags |= 0x1000;
                        }
                    } else {
                        p->state = 3;
                        p->slidePos = F(0x0c);
                        p->respawnTime = F(0x0c);
                        setPlayerAnimForce(0x1f);
                        p->offset.y = F(0x9c);
                        if (lbl_80f65bbc->player.dir > F(0x0c)) {
                            lbl_80f65bbc->player.rotY = F(0x40);
                        } else {
                            lbl_80f65bbc->player.rotY = F(0x0c);
                        }
                    }
                }
            } else if (p->state == 6) {
                p->gameOverTime += lbl_80f65bbc->dt;
                if (p->gameOverTime > F(0x38)) {
                    lbl_80f65bbc->state = 0x0c000000;
                }
            } else if (p->state == 3) {
                p->respawnTime += lbl_80f65bbc->dt;
                if (p->respawnTime > F(0x48)) {
                    p->respawnTime = F(0x48);
                }
                if (p->respawnTime >= F(0x0c)) {
                    p->offset.y = intplGetValue(2, F(0x3c), F(0x0c), (s32)(F(0x4c) * p->respawnTime), 0x600);
                }
                if (p->respawnTime >= F(0x48)) {
                    p->state = 1;
                    p->invulnTimer = F(0xa4);
                    setPlayerAnimForce(0x19);
                }
            } else if (p->state == 4) {
                p->invulnTimer = F(0x0c);
                p->gameOverTime += lbl_80f65bbc->dt;
                if (p->gameOverTime > F(0x38)) {
                    lbl_80f65bbc->state = 0x0c000000;
                }
            }
        }

        p->blinkFrame++;
        if (p->invulnTimer > F(0x0c)) {
            p->invulnTimer -= lbl_80f65bbc->dt;
            if (p->invulnTimer <= F(0x0c)) {
                p->invulnTimer = F(0x0c);
            }
        }
        if (p->stunTimer > F(0x0c)) {
            p->stunTimer -= lbl_80f65bbc->dt;
            if (p->stunTimer <= F(0x0c)) {
                p->stunTimer = F(0x0c);
            }
        }
        if (p->starTimer > F(0x0c)) {
            p->starTimer -= lbl_80f65bbc->dt;
            if (p->starTimer <= F(0xa8)) {
                if (p->starEff != NULL && func_80254c44(p->starEff) == 0) {
                    func_80254c50(p->starEff, 1);
                }
            }
            if (p->starTimer <= F(0x0c)) {
                p->starTimer = F(0x0c);
                p->starAngle = F(0x0c);
                if (p->starSfxId != 0xffffffffU) {
                    spsndSFXOff(p->starSfxId);
                    p->starSfxId = 0xffffffffU;
                }
                if (p->starEff != NULL) {
                    effSoftDelete(p->starEff);
                    p->starEff = NULL;
                }
            } else if (p->starTimer >= F(0x58)) {
                p->starAngle = reviseAngle(
                    p->starAngle + F(0xb0) * (F(0x60) * lbl_80f65bbc->dt) + F(0xac) * lbl_80f65bbc->dt
                );
            } else {
                f32 spd = lbl_80f65bbc->dt * intplGetValue(0, F(0x0c), F(0xb4), (s32)(F(0x4c) * p->starTimer), 0xc00);
                p->starAngle = reviseAngle(p->starAngle + spd);
            }
        }

        PSMTXTrans(mSlide, p->slidePos, F(0x0c), F(0x0c));
        PSMTXTrans(mUp, F(0x0c), F(0x78), F(0x0c));
        PSMTXRotRad(mRot, 'z', F(0xb8) * lbl_80f65bbc->tiltAngle);
        PSMTXTrans(mPivot1, F(0x0c), F(0xbc), F(0x0c));
        PSMTXTrans(mPivot2, F(0x0c), F(0xc0), F(0x0c));

        if (p->state != 2 && p->state != 6 && p->state != 5) {
            PSMTXIdentity(mWork);
            PSMTXConcat(mSlide, mWork, mWork);
            PSMTXConcat(mPivot1, mWork, mWork);
            PSMTXConcat(mRot, mWork, mWork);
            PSMTXConcat(mPivot2, mWork, mWork);
            PSMTXConcat(mUp, mWork, mWork);
            PSMTXTrans(mOff, p->offset.x, p->offset.y, p->offset.z);
            PSMTXConcat(mOff, mWork, mWork);
            p->pos.x = mWork[0][3];
            p->pos.y = mWork[1][3];
            p->pos.z = mWork[2][3];
        } else {
            f32 t;
            p->pos = p->fallStartPos;
            t = p->fallTime;
            t -= F(0xc4);
            if (t > F(0x5c)) {
                t = F(0x5c);
            }
            if (p->state == 5) {
                if (p->fallTime > F(0x38)) {
                    f32 dtFall = p->fallTime - F(0x38);
                    p->pos.y += (F(0xcc) * dtFall * dtFall) + F(0xc8) * dtFall;
                    if (p->splashed == 0 && mapGetMapObj(lbl_80cf1e34 + 0x11e) != NULL) {
                        Vec3 waterPos;
                        mapObjGetPos(lbl_80cf1e34 + 0x11e, &waterPos);
                        if (p->pos.y <= waterPos.y) {
                            p->splashed = 1;
                            func_802544b0(0, 5, p->pos.x, p->pos.y, p->pos.z, F(0x08), F(0x08));
                            func_80ca7048(200);
                            func_80c93edc(p);
                            spsndSFXOn(lbl_80cf1e34 + 0x126);
                        }
                    }
                }
            } else {
                if (t >= F(0x0c)) {
                    p->pos.y -= intplGetValue(2, F(0x0c), F(0xd0), (s32)(F(0x4c) * t), 0x2cc);
                    if (p->splashed == 0 && mapGetMapObj(lbl_80cf1e34 + 0x11e) != NULL) {
                        Vec3 waterPos;
                        mapObjGetPos(lbl_80cf1e34 + 0x11e, &waterPos);
                        if (p->pos.y <= waterPos.y) {
                            p->splashed = 1;
                            func_802544b0(0, 5, p->pos.x, p->pos.y, p->pos.z, F(0x08), F(0x08));
                            func_80ca7048(200);
                            func_80c93edc(p);
                            spsndSFXOn(lbl_80cf1e34 + 0x126);
                            func_80ca3aa0(&p->lifeWork);
                        }
                    }
                }
            }

            if (p->flags & 0x1000) {
                p->sinkTimer += lbl_80f65bbc->dt;
                if (p->sinkTimer >= F(0xa4)) {
                    f32 prevT;
                    p->sinkTimer = F(0xa4);
                    if (mapGetMapObj(lbl_80cf1e34 + 0x11e) != NULL) {
                        Vec3 waterPos;
                        mapObjGetPos(lbl_80cf1e34 + 0x11e, &waterPos);
                        if (__fabs(p->floatPos.y - waterPos.y) <= F(0xd4) * lbl_80f65bbc->dt) {
                            p->floatPos.y = waterPos.y;
                        } else if (p->floatPos.y > waterPos.y) {
                            p->floatPos.y -= F(0xd4) * lbl_80f65bbc->dt;
                        } else {
                            p->floatPos.y += F(0xd4) * lbl_80f65bbc->dt;
                        }
                    }
                    prevT = p->floatTimer;
                    p->floatTimer += lbl_80f65bbc->dt;
                    if (p->floatTimer >= p->floatDur) {
                        p->floatTimer = p->floatDur;
                    }
                    if (p->floatDur > F(0x0c) && __fabs(p->floatVelX) > D(0x00)) {
                        f32 v0 = intplGetValue(11, F(0x0c), p->floatVelX, (s32)(F(0x4c) * prevT), (s32)(F(0x4c) * p->floatDur));
                        f32 v1 = intplGetValue(11, F(0x0c), p->floatVelX, (s32)(F(0x4c) * p->floatTimer), (s32)(F(0x4c) * p->floatDur));
                        p->floatPos.x += v1 - v0;
                        if (p->floatPos.x > F(0xd8) && p->floatVelX > F(0x0c)) {
                            p->floatPos.x = F(0xd8);
                        }
                        if (p->floatPos.x < F(0xdc) && p->floatVelX < F(0x0c)) {
                            p->floatPos.x = F(0xdc);
                        }
                    }
                    if (p->floatTimer >= p->floatDur) {
                        p->floatTimer = F(0x0c);
                        p->floatDur = F(0x38) + frand(F(0xa4));
                        if (__fabs(p->floatVelX) > D(0x00) && irand(99) < 65) {
                            p->floatVelX = F(0x0c);
                        } else if (irand(99) < 50) {
                            p->floatVelX = frand(F(0xd4) * p->floatDur);
                        } else {
                            p->floatVelX = F(0x10) * frand(F(0xd4) * p->floatDur);
                        }
                    }
                } else {
                    p->floatPos = p->floatBasePos;
                    p->floatPos.y += intplGetValue(5, F(0x0c), -p->floatBasePos.y, (s32)(F(0x4c) * p->sinkTimer), 0x800);
                }
            }
        }

        if (p->state != 2 && p->state != 6 && p->state != 5) {
            if (__fabs(p->slidePos) >= D(0x08)) {
                p->state = 2;
                p->splashed = 0;
                p->fallStartPos = p->pos;
                setPlayerAnimForce(0x1d);
                p->fallTime = F(0x0c);
                p->starTimer = F(0x0c);
                p->stunTimer = F(0x0c);
                p->starAngle = F(0x0c);
                if (p->starSfxId != 0xffffffffU) {
                    spsndSFXOff(p->starSfxId);
                    p->starSfxId = 0xffffffffU;
                }
                if (p->starEff != NULL) {
                    effSoftDelete(p->starEff);
                    p->starEff = NULL;
                }
            }
        }
    }

    if (p->starEff != NULL) {
        func_802548f0(p->starEff, p->pos.x, p->pos.y, p->pos.z);
    }

    if (p->poseId != -1) {
        p->prevLoopTimes = p->loopTimes;
        if (lbl_80f65bbc->dt > F(0x0c)) {
            animPoseMain(p->poseId);
        }
        p->loopTimes = animPoseGetLoopTimes(p->poseId);
        func_80c95f44();
        if (p->invulnTimer <= F(0x0c) || (p->blinkFrame & 2)) {
            dispEntry(5, 4, F(0x0c), (void *)func_80c92b38, NULL);
        }
    }
}

}
