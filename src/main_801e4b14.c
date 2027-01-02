#include <common.h>
#include <wii/mtx.h>
#include <msl/math.h>

extern "C" {
s32 evtGetValue(void * evt, s32 expr);
void * marioGetPtr(void);
s32 marioCheck3d(void);
f32 PSVecMag(const Vec3 * v);
s32 func_80176a10(void);
void hitGetMapEntryBbox(s32 id, Vec3 * min, Vec3 * max);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
f32 reviseAngle(f32 angle);
s32 irand(s32 max);
s32 func_801e4b14(void * evt, s32 firstCall);
}

static inline void safeNormalize(const Vec3 * in, Vec3 * out) {
    if (0.0f == PSVecMag(in)) {
        *out = (Vec3){ 0.0f, 0.0f, 0.0f };
    } else {
        PSVECNormalize(in, out);
    }
}

s32 func_801e4b14(void * evt, s32 firstCall) {
    u8 * npc = *(u8 **)((u8 *)evt + 0x168);
    s32 * args = *(s32 **)((u8 *)evt + 0x14);
    u8 * mario1;
    u8 * mario2;
    Vec3 targetPos;
    Vec3 targetDir;
    Vec3 steer;
    Vec3 savedTargetDir;
    Vec3 vel;
    Vec3 velDir;
    Vec3 curVel;
    Vec3 desiredVel;
    Vec3 toMario;
    Vec3 bboxMin;
    Vec3 bboxMax;
    Vec3 oldVel;
    f32 speed;
    s32 state;
    f32 curAngle;
    f32 diff;
    f32 maxTurn;
    f32 targetAngle;

    (void)firstCall;
    evtGetValue(evt, args[0]);
    mario1 = (u8 *)marioGetPtr();
    mario2 = (u8 *)marioGetPtr();

    oldVel = *(Vec3 *)(npc + 0x514);
    vel = oldVel;
    speed = PSVecMag(&vel);

    PSVECSubtract((Vec3 *)(mario2 + 0x5c), (Vec3 *)(npc + 0x2a0), &toMario);
    toMario.y = 0.0f;
    if (!marioCheck3d()) {
        toMario.z = 0.0f;
    }

    if (*(s32 *)(npc + 0x52c) == 3) {
        if (PSVecMag(&toMario) > 150.0f) {
            *(s32 *)(npc + 0x52c) = 1;
        }
    } else if (*(s32 *)(npc + 0x52c) == 4) {
        if (PSVecMag(&toMario) > 150.0f) {
            *(s32 *)(npc + 0x52c) = 2;
        }
    }

    state = *(s32 *)(npc + 0x52c);
    if (state == 0 && (func_80176a10() || (*(u32 *)(mario2 + 0x0) & 0x02000000))) {
        if (*(f32 *)(npc + 0x2a0) < *(f32 *)(mario1 + 0x5c)) {
            state = 2;
        } else {
            state = 1;
        }
    }

    switch (state) {
        case 0:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.y -= 20.0f;
            break;
        case 1:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.x -= 140.0f;
            targetPos.y += 150.0f;
            break;
        case 2:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.x += 140.0f;
            targetPos.y += 150.0f;
            break;
        case 3:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.x -= 200.0f;
            targetPos.y = *(f32 *)(npc + 0x2a4) - 10.0f;
            break;
        case 4:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.x = 200.0f;
            targetPos.y = *(f32 *)(npc + 0x2a4) - 10.0f;
            break;
        default:
            targetPos = *(Vec3 *)(mario1 + 0x5c);
            targetPos.x += 1000.0f;
            targetPos.y = 400.0f;
            break;
    }

    *(s32 *)(npc + 0x52c) = state;
    PSVECSubtract(&targetPos, (Vec3 *)(npc + 0x2a0), &targetPos);
    safeNormalize(&targetPos, &targetDir);
    savedTargetDir = targetDir;
    safeNormalize(&vel, &velDir);

    curVel = velDir;
    PSVECScale(&curVel, &curVel, speed);
    desiredVel = targetDir;
    PSVECScale(&desiredVel, &desiredVel, 350.0f);
    PSVECSubtract(&desiredVel, &curVel, &steer);
    safeNormalize(&steer, &steer);
    if (0.0f == PSVecMag(&steer)) {
        steer = targetDir;
    }

    PSVECScale(&steer, &steer, 350.0f * *(f32 *)(npc + 0x444));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&vel, &steer, &vel);
    if (PSVecMag(&vel) > 300.0f) {
        safeNormalize(&vel, &vel);
        PSVECScale(&vel, &vel, 300.0f);
    }

    *(f32 *)(npc + 0x514) = vel.x;
    *(f32 *)(npc + 0x518) = vel.y;
    *(f32 *)(npc + 0x51c) = vel.z;
    *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x514) * *(f32 *)(npc + 0x444);
    *(f32 *)(npc + 0x3f4) += *(f32 *)(npc + 0x518) * *(f32 *)(npc + 0x444);
    *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x51c) * *(f32 *)(npc + 0x444);

    if (state != 5) {
        hitGetMapEntryBbox(0, &bboxMin, &bboxMax);
        if (*(f32 *)(npc + 0x2a0) + *(f32 *)(npc + 0x3f0) - *(f32 *)(npc + 0x3a0) / 2.0f < bboxMin.x &&
            *(f32 *)(npc + 0x2a0) - *(f32 *)(npc + 0x3a0) / 2.0f >= bboxMin.x) {
            *(f32 *)(npc + 0x3f0) = 0.0f;
        } else if (*(f32 *)(npc + 0x2a0) + *(f32 *)(npc + 0x3f0) + *(f32 *)(npc + 0x3a0) / 2.0f > bboxMax.x &&
                   *(f32 *)(npc + 0x2a0) + *(f32 *)(npc + 0x3a0) / 2.0f <= bboxMax.x) {
            *(f32 *)(npc + 0x3f0) = 0.0f;
        }

        if (*(f32 *)(npc + 0x2a4) + *(f32 *)(npc + 0x3f4) < bboxMin.y &&
            *(f32 *)(npc + 0x2a4) >= bboxMin.y) {
            *(f32 *)(npc + 0x3f4) = 0.0f;
        } else if (*(f32 *)(npc + 0x2a4) + *(f32 *)(npc + 0x3f4) + *(f32 *)(npc + 0x39c) > bboxMax.y &&
                   *(f32 *)(npc + 0x2a4) + *(f32 *)(npc + 0x39c) <= bboxMax.y) {
            *(f32 *)(npc + 0x3f4) = 0.0f;
        }

        if (*(f32 *)(npc + 0x2a8) + *(f32 *)(npc + 0x3f8) - *(f32 *)(npc + 0x3a4) / 2.0f < bboxMin.z &&
            *(f32 *)(npc + 0x2a8) - *(f32 *)(npc + 0x3a4) / 2.0f >= bboxMin.z) {
            *(f32 *)(npc + 0x3f8) = 0.0f;
        } else if (*(f32 *)(npc + 0x2a8) + *(f32 *)(npc + 0x3f8) + *(f32 *)(npc + 0x3a4) / 2.0f > bboxMax.z &&
                   *(f32 *)(npc + 0x2a8) + *(f32 *)(npc + 0x3a4) / 2.0f <= bboxMax.z) {
            *(f32 *)(npc + 0x3f8) = 0.0f;
        }

        if (0.0f == *(f32 *)(npc + 0x3f0)) {
            *(s32 *)(npc + 0x540) = 1;
            *(f32 *)(npc + 0x514) = -*(f32 *)(npc + 0x514);
        }
    }

    maxTurn = 270.0f * *(f32 *)(npc + 0x444);
    curAngle = *(f32 *)(npc + 0x538);
    targetAngle = reviseAngle(-(90.0f + angleABf(0.0f, 0.0f, savedTargetDir.x, savedTargetDir.z)));
    diff = targetAngle - curAngle;
    if (fabsf(diff) > maxTurn) {
        if (diff > 0.0f) {
            targetAngle = reviseAngle(curAngle + maxTurn);
        } else {
            targetAngle = reviseAngle(curAngle - maxTurn);
        }
    }
    *(f32 *)(npc + 0x538) = targetAngle;

    if (*(s32 *)(npc + 0x52c) != 5) {
        if ((fabsf(diff) > 90.0f && *(s32 *)(npc + 0x534) == 0) || *(s32 *)(npc + 0x540) != 0) {
            *(s32 *)(npc + 0x540) = 0;
            *(s32 *)(npc + 0x530) -= 1;
            *(s32 *)(npc + 0x534) = 1;
            if (*(s32 *)(npc + 0x530) <= 0) {
                *(s32 *)(npc + 0x530) = irand(2) + 3;
                *(s32 *)(npc + 0x52c) = 0;
            } else {
                switch (*(s32 *)(npc + 0x52c)) {
                    case 1:
                    case 3:
                        *(s32 *)(npc + 0x52c) = 2;
                        break;
                    case 2:
                    case 4:
                        *(s32 *)(npc + 0x52c) = 1;
                        break;
                    case 0:
                        if (diff >= 0.0f) {
                            *(s32 *)(npc + 0x52c) = 2;
                        } else {
                            *(s32 *)(npc + 0x52c) = 1;
                        }
                        break;
                }
            }
        } else if (fabsf(diff) <= 45.0f && *(s32 *)(npc + 0x534) == 1) {
            *(s32 *)(npc + 0x534) = 0;
        }
    }

    return 2;
}
