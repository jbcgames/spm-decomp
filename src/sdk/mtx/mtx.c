#include <common.h>

typedef struct Vec { f32 x, y, z; } Vec;
typedef struct Quaternion { f32 x, y, z, w; } Quaternion;
typedef f32 Mtx[3][4];

extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern f64 tan(f64 x);
extern void PSVECNormalize(const Vec *src, Vec *unit);
extern void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);

extern f32 lbl_805ae2a0[2];
extern const f32 lbl_805b7010;
extern const f32 lbl_805b7014;
extern const f32 lbl_805b7018;
extern const f32 lbl_805b701c;

void PSMTXIdentity(Mtx m);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
u32 PSMTXInverse(const Mtx src, Mtx inv);
u32 PSMTXInvXpose(const Mtx src, Mtx invX);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);
void __PSMTXRotAxisRadInternal(Mtx m, const Vec *axis, f32 sinA, f32 cosA);
void PSMTXRotAxisRad(Mtx m, const Vec *axis, f32 rad);
void PSMTXTrans(Mtx m, f32 xT, f32 yT, f32 zT);
void PSMTXTransApply(const Mtx src, Mtx dst, f32 xT, f32 yT, f32 zT);
void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS);
void PSMTXScaleApply(const Mtx src, Mtx dst, f32 xS, f32 yS, f32 zS);
void PSMTXQuat(Mtx m, const Quaternion *q);
void C_MTXLookAt(Mtx m, const Vec *camPos, const Vec *camUp, const Vec *target);
void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);

asm void PSMTXIdentity(register Mtx m) {
    nofralloc
    lfs f0, lbl_805b7014
    lfs f1, lbl_805b7010
    psq_st f0, 0x8(r3), 0, 0
    ps_merge10 f2, f1, f0
    ps_merge01 f1, f0, f1
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f2, 0x0(r3), 0, 0
    psq_st f2, 0x28(r3), 0, 0
    blr
}

asm void PSMTXCopy(register const Mtx src, register Mtx dst) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_st f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_st f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_st f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    blr
}

asm void PSMTXConcat(register const Mtx a, register const Mtx b, register Mtx ab) {
    nofralloc
    stwu r1, -0x40(r1)
    psq_l f0, 0x0(r3), 0, 0
    stfd f14, 0x8(r1)
    psq_l f6, 0x0(r4), 0, 0
    lis r6, lbl_805ae2a0@ha
    psq_l f7, 0x8(r4), 0, 0
    stfd f15, 0x10(r1)
    addi r6, r6, lbl_805ae2a0@l
    stfd f31, 0x28(r1)
    psq_l f8, 0x10(r4), 0, 0
    ps_muls0 f12, f6, f0
    psq_l f2, 0x10(r3), 0, 0
    ps_muls0 f13, f7, f0
    psq_l f31, 0x0(r6), 0, 0
    ps_muls0 f14, f6, f2
    psq_l f9, 0x18(r4), 0, 0
    ps_muls0 f15, f7, f2
    psq_l f1, 0x8(r3), 0, 0
    ps_madds1 f12, f8, f0, f12
    psq_l f3, 0x18(r3), 0, 0
    ps_madds1 f14, f8, f2, f14
    psq_l f10, 0x20(r4), 0, 0
    ps_madds1 f13, f9, f0, f13
    psq_l f11, 0x28(r4), 0, 0
    ps_madds1 f15, f9, f2, f15
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    ps_madds0 f12, f10, f1, f12
    ps_madds0 f13, f11, f1, f13
    ps_madds0 f14, f10, f3, f14
    ps_madds0 f15, f11, f3, f15
    psq_st f12, 0x0(r5), 0, 0
    ps_muls0 f2, f6, f4
    ps_madds1 f13, f31, f1, f13
    ps_muls0 f0, f7, f4
    psq_st f14, 0x10(r5), 0, 0
    ps_madds1 f15, f31, f3, f15
    psq_st f13, 0x8(r5), 0, 0
    ps_madds1 f2, f8, f4, f2
    ps_madds1 f0, f9, f4, f0
    ps_madds0 f2, f10, f5, f2
    lfd f14, 0x8(r1)
    psq_st f15, 0x18(r5), 0, 0
    ps_madds0 f0, f11, f5, f0
    psq_st f2, 0x20(r5), 0, 0
    ps_madds1 f0, f31, f5, f0
    lfd f15, 0x10(r1)
    psq_st f0, 0x28(r5), 0, 0
    lfd f31, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

asm u32 PSMTXInverse(register const Mtx src, register Mtx inv) {
    nofralloc
    psq_l f0, 0x0(r3), 1, 0
    psq_l f1, 0x4(r3), 0, 0
    psq_l f2, 0x10(r3), 1, 0
    ps_merge10 f6, f1, f0
    psq_l f3, 0x14(r3), 0, 0
    psq_l f4, 0x20(r3), 1, 0
    ps_merge10 f7, f3, f2
    psq_l f5, 0x24(r3), 0, 0
    ps_mul f11, f3, f6
    ps_mul f13, f5, f7
    ps_merge10 f8, f5, f4
    ps_msub f11, f1, f7, f11
    ps_mul f12, f1, f8
    ps_msub f13, f3, f8, f13
    ps_mul f10, f3, f4
    ps_msub f12, f5, f6, f12
    ps_mul f9, f0, f5
    ps_mul f8, f1, f2
    ps_sub f6, f6, f6
    ps_msub f10, f2, f5, f10
    ps_mul f7, f0, f13
    ps_msub f9, f1, f4, f9
    ps_madd f7, f2, f12, f7
    ps_msub f8, f0, f3, f8
    ps_madd f7, f4, f11, f7
    ps_cmpo0 cr0, f7, f6
    bne @L_8027A410
    li r3, 0x0
    blr
@L_8027A410:
    fres f0, f7
    ps_add f6, f0, f0
    ps_mul f5, f0, f0
    ps_nmsub f0, f7, f5, f6
    lfs f1, 0xc(r3)
    ps_muls0 f13, f13, f0
    lfs f2, 0x1c(r3)
    ps_muls0 f12, f12, f0
    lfs f3, 0x2c(r3)
    ps_muls0 f11, f11, f0
    ps_merge00 f5, f13, f12
    ps_muls0 f10, f10, f0
    ps_merge11 f4, f13, f12
    ps_muls0 f9, f9, f0
    psq_st f5, 0x0(r4), 0, 0
    ps_mul f6, f13, f1
    psq_st f4, 0x10(r4), 0, 0
    ps_muls0 f8, f8, f0
    ps_madd f6, f12, f2, f6
    psq_st f10, 0x20(r4), 1, 0
    ps_nmadd f6, f11, f3, f6
    psq_st f9, 0x24(r4), 1, 0
    ps_mul f7, f10, f1
    ps_merge00 f5, f11, f6
    psq_st f8, 0x28(r4), 1, 0
    ps_merge11 f4, f11, f6
    psq_st f5, 0x8(r4), 0, 0
    ps_madd f7, f9, f2, f7
    psq_st f4, 0x18(r4), 0, 0
    ps_nmadd f7, f8, f3, f7
    li r3, 0x1
    psq_st f7, 0x2c(r4), 1, 0
    blr
}

asm u32 PSMTXInvXpose(register const Mtx src, register Mtx invX) {
    nofralloc
    psq_l f0, 0x0(r3), 1, 0
    psq_l f1, 0x4(r3), 0, 0
    psq_l f2, 0x10(r3), 1, 0
    ps_merge10 f6, f1, f0
    psq_l f3, 0x14(r3), 0, 0
    psq_l f4, 0x20(r3), 1, 0
    ps_merge10 f7, f3, f2
    psq_l f5, 0x24(r3), 0, 0
    ps_mul f11, f3, f6
    ps_merge10 f8, f5, f4
    ps_mul f13, f5, f7
    ps_msub f11, f1, f7, f11
    ps_mul f12, f1, f8
    ps_msub f13, f3, f8, f13
    ps_msub f12, f5, f6, f12
    ps_mul f10, f3, f4
    ps_mul f9, f0, f5
    ps_mul f8, f1, f2
    ps_msub f10, f2, f5, f10
    ps_msub f9, f1, f4, f9
    ps_msub f8, f0, f3, f8
    ps_mul f7, f0, f13
    ps_sub f1, f1, f1
    ps_madd f7, f2, f12, f7
    ps_madd f7, f4, f11, f7
    ps_cmpo0 cr0, f7, f1
    bne @L_8027A508
    li r3, 0x0
    blr
@L_8027A508:
    fres f0, f7
    psq_st f1, 0xc(r4), 1, 0
    ps_add f6, f0, f0
    ps_mul f5, f0, f0
    psq_st f1, 0x1c(r4), 1, 0
    ps_nmsub f0, f7, f5, f6
    psq_st f1, 0x2c(r4), 1, 0
    ps_muls0 f13, f13, f0
    ps_muls0 f12, f12, f0
    ps_muls0 f11, f11, f0
    psq_st f13, 0x0(r4), 0, 0
    psq_st f12, 0x10(r4), 0, 0
    ps_muls0 f10, f10, f0
    ps_muls0 f9, f9, f0
    psq_st f11, 0x20(r4), 0, 0
    psq_st f10, 0x8(r4), 1, 0
    ps_muls0 f8, f8, f0
    li r3, 0x1
    psq_st f9, 0x18(r4), 1, 0
    psq_st f8, 0x28(r4), 1, 0
    blr
}

void PSMTXRotRad(Mtx m, char axis, f32 rad) {
    f32 sinA, cosA;
    sinA = (f32)sin(rad);
    cosA = (f32)cos(rad);
    PSMTXRotTrig(m, axis, sinA, cosA);
}

asm void PSMTXRotTrig(register Mtx m, register char axis, register f32 sinA, register f32 cosA) {
    nofralloc
    frsp f5, f1
    ori r0, r4, 0x20
    frsp f4, f2
    cmplwi r0, 0x78
    lfs f0, lbl_805b7014
    ps_neg f2, f5
    lfs f1, lbl_805b7010
    beq @L_8027A60C
    cmplwi r0, 0x79
    beq @L_8027A634
    cmplwi r0, 0x7a
    beq @L_8027A660
    blr
@L_8027A60C:
    ps_merge00 f3, f5, f4
    psq_st f1, 0x0(r3), 1, 0
    ps_merge00 f1, f4, f2
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0xc(r3), 0, 0
    psq_st f0, 0x1c(r3), 0, 0
    psq_st f0, 0x2c(r3), 1, 0
    psq_st f3, 0x24(r3), 0, 0
    psq_st f1, 0x14(r3), 0, 0
    blr
@L_8027A634:
    ps_merge00 f3, f4, f0
    psq_st f0, 0x18(r3), 0, 0
    ps_merge00 f1, f0, f1
    ps_merge00 f2, f2, f0
    ps_merge00 f0, f5, f0
    psq_st f3, 0x0(r3), 0, 0
    psq_st f3, 0x28(r3), 0, 0
    psq_st f1, 0x10(r3), 0, 0
    psq_st f0, 0x8(r3), 0, 0
    psq_st f2, 0x20(r3), 0, 0
    blr
@L_8027A660:
    ps_merge00 f3, f5, f4
    psq_st f0, 0x8(r3), 0, 0
    ps_merge00 f2, f4, f2
    ps_merge00 f1, f1, f0
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f3, 0x10(r3), 0, 0
    psq_st f2, 0x0(r3), 0, 0
    psq_st f1, 0x28(r3), 0, 0
    blr
}

asm void __PSMTXRotAxisRadInternal(register Mtx m, register const Vec *axis, register f32 sinA, register f32 cosA) {
    nofralloc
    psq_l f3, 0x0(r4), 0, 0
    frsp f11, f2
    lfs f10, lbl_805b7018
    frsp f12, f1
    ps_mul f4, f3, f3
    lfs f2, 0x8(r4)
    fadds f8, f10, f10
    lfs f9, lbl_805b701c
    fsubs f1, f10, f10
    ps_madd f5, f2, f2, f4
    fsubs f0, f8, f11
    ps_merge00 f11, f11, f11
    ps_sum0 f6, f5, f2, f4
    frsqrte f7, f6
    fmuls f4, f7, f7
    fmuls f5, f7, f10
    fnmsubs f4, f4, f6, f9
    fmuls f7, f4, f5
    ps_muls0 f3, f3, f7
    ps_muls0 f2, f2, f7
    ps_muls0 f6, f3, f0
    ps_muls0 f7, f2, f0
    ps_muls0 f10, f3, f12
    ps_muls1 f5, f6, f3
    ps_muls0 f4, f6, f3
    ps_muls0 f6, f6, f2
    fnmsubs f0, f2, f12, f5
    ps_neg f3, f10
    fmadds f8, f2, f12, f5
    ps_sum0 f4, f4, f0, f11
    ps_sum0 f0, f3, f1, f6
    ps_muls0 f7, f7, f2
    ps_sum0 f9, f6, f1, f10
    psq_st f4, 0x0(r3), 0, 0
    ps_sum0 f3, f6, f6, f3
    ps_sum1 f5, f11, f8, f5
    psq_st f0, 0x18(r3), 0, 0
    ps_sum0 f7, f7, f1, f11
    ps_sum1 f6, f10, f3, f6
    psq_st f9, 0x8(r3), 0, 0
    psq_st f5, 0x10(r3), 0, 0
    psq_st f6, 0x20(r3), 0, 0
    psq_st f7, 0x28(r3), 0, 0
    blr
}

void PSMTXRotAxisRad(Mtx m, const Vec *axis, f32 rad) {
    f32 sinA, cosA;
    sinA = (f32)sin(rad);
    cosA = (f32)cos(rad);
    __PSMTXRotAxisRadInternal(m, axis, sinA, cosA);
}

asm void PSMTXTrans(register Mtx m, register f32 xT, register f32 yT, register f32 zT) {
    nofralloc
    lfs f0, lbl_805b7014
    lfs f4, lbl_805b7010
    stfs f1, 0xc(r3)
    stfs f2, 0x1c(r3)
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    stfs f0, 0x10(r3)
    stfs f4, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f4, 0x28(r3)
    stfs f3, 0x2c(r3)
    stfs f4, 0x0(r3)
    blr
}

asm void PSMTXTransApply(register const Mtx src, register Mtx dst, register f32 xT, register f32 yT, register f32 zT) {
    nofralloc
    psq_l f4, 0x0(r3), 0, 0
    frsp f1, f1
    psq_l f5, 0x8(r3), 0, 0
    frsp f2, f2
    psq_l f7, 0x18(r3), 0, 0
    frsp f3, f3
    psq_l f8, 0x28(r3), 0, 0
    psq_st f4, 0x0(r4), 0, 0
    ps_sum1 f5, f1, f5, f5
    psq_l f6, 0x10(r3), 0, 0
    psq_st f5, 0x8(r4), 0, 0
    ps_sum1 f7, f2, f7, f7
    psq_l f9, 0x20(r3), 0, 0
    psq_st f6, 0x10(r4), 0, 0
    ps_sum1 f8, f3, f8, f8
    psq_st f7, 0x18(r4), 0, 0
    psq_st f9, 0x20(r4), 0, 0
    psq_st f8, 0x28(r4), 0, 0
    blr
}

asm void PSMTXScale(register Mtx m, register f32 xS, register f32 yS, register f32 zS) {
    nofralloc
    lfs f0, lbl_805b7014
    stfs f1, 0x0(r3)
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0xc(r3), 0, 0
    stfs f2, 0x14(r3)
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    stfs f3, 0x28(r3)
    stfs f0, 0x2c(r3)
    blr
}

asm void PSMTXScaleApply(register const Mtx src, register Mtx dst, register f32 xS, register f32 yS, register f32 zS) {
    nofralloc
    frsp f1, f1
    psq_l f4, 0x0(r3), 0, 0
    frsp f2, f2
    psq_l f5, 0x8(r3), 0, 0
    frsp f3, f3
    ps_muls0 f4, f4, f1
    psq_l f6, 0x10(r3), 0, 0
    ps_muls0 f5, f5, f1
    psq_l f7, 0x18(r3), 0, 0
    ps_muls0 f6, f6, f2
    psq_l f8, 0x20(r3), 0, 0
    psq_st f4, 0x0(r4), 0, 0
    ps_muls0 f7, f7, f2
    psq_l f2, 0x28(r3), 0, 0
    psq_st f5, 0x8(r4), 0, 0
    ps_muls0 f8, f8, f3
    psq_st f6, 0x10(r4), 0, 0
    ps_muls0 f2, f2, f3
    psq_st f7, 0x18(r4), 0, 0
    psq_st f8, 0x20(r4), 0, 0
    psq_st f2, 0x28(r4), 0, 0
    blr
}

asm void PSMTXQuat(register Mtx m, register const Quaternion *q) {
    nofralloc
    psq_l f4, 0x0(r4), 0, 0
    psq_l f5, 0x8(r4), 0, 0
    ps_mul f6, f4, f4
    lfs f1, lbl_805b7010
    ps_merge10 f9, f4, f4
    fsubs f0, f1, f1
    ps_madd f8, f5, f5, f6
    ps_muls1 f10, f5, f5
    fadds f2, f1, f1
    psq_st f0, 0xc(r3), 1, 0
    ps_sum0 f3, f8, f8, f8
    ps_mul f7, f5, f5
    psq_st f0, 0x2c(r3), 1, 0
    ps_madd f12, f4, f9, f10
    fres f13, f3
    ps_nmsub f3, f3, f13, f2
    ps_muls1 f11, f9, f5
    ps_msub f10, f4, f9, f10
    ps_mul f3, f13, f3
    ps_madds0 f9, f4, f5, f11
    ps_sum1 f8, f7, f8, f6
    fmuls f3, f3, f2
    ps_nmsub f11, f11, f2, f9
    ps_sum0 f6, f6, f6, f6
    ps_mul f9, f9, f3
    ps_mul f11, f11, f3
    ps_nmsub f8, f8, f3, f1
    ps_mul f12, f12, f3
    psq_st f9, 0x8(r3), 1, 0
    ps_mul f10, f10, f3
    ps_merge10 f7, f11, f0
    ps_merge00 f5, f12, f8
    ps_merge10 f4, f8, f10
    ps_merge01 f13, f11, f9
    psq_st f7, 0x18(r3), 0, 0
    ps_nmsub f6, f6, f3, f1
    psq_st f5, 0x10(r3), 0, 0
    psq_st f6, 0x28(r3), 1, 0
    psq_st f4, 0x0(r3), 0, 0
    psq_st f13, 0x20(r3), 0, 0
    blr
}


void C_MTXLookAt(Mtx m, const Vec *camPos, const Vec *camUp, const Vec *target) {
    Vec vLook;
    Vec vRight;
    Vec vUp;

    vLook.x = camPos->x - target->x;
    vLook.y = camPos->y - target->y;
    vLook.z = camPos->z - target->z;
    PSVECNormalize(&vLook, &vLook);

    PSVECCrossProduct(camUp, &vLook, &vRight);
    PSVECNormalize(&vRight, &vRight);

    PSVECCrossProduct(&vLook, &vRight, &vUp);

    m[0][0] = vRight.x;
    m[0][1] = vRight.y;
    m[0][2] = vRight.z;
    m[0][3] = -(camPos->x * vRight.x + camPos->y * vRight.y + camPos->z * vRight.z);

    m[1][0] = vUp.x;
    m[1][1] = vUp.y;
    m[1][2] = vUp.z;
    m[1][3] = -(camPos->x * vUp.x + camPos->y * vUp.y + camPos->z * vUp.z);

    m[2][0] = vLook.x;
    m[2][1] = vLook.y;
    m[2][2] = vLook.z;
    m[2][3] = -(camPos->x * vLook.x + camPos->y * vLook.y + camPos->z * vLook.z);
}

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = ((2.0f * n) * tmp) * scaleS;
    m[0][1] = 0.0f;
    m[0][2] = (((r + l) * tmp) * scaleS) - transS;
    m[0][3] = 0.0f;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = ((2.0f * n) * tmp) * scaleT;
    m[1][2] = (((t + b) * tmp) * scaleT) - transT;
    m[1][3] = 0.0f;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 angle;
    f32 cot;

    angle = fovY * 0.5f;
    angle = angle * (3.14159265358979323846f / 180.0f);
    cot = 1.0f / (f32)tan(angle);

    m[0][0] = (cot / aspect) * scaleS;
    m[0][1] = 0.0f;
    m[0][2] = -transS;
    m[0][3] = 0.0f;

    m[1][0] = 0.0f;
    m[1][1] = cot * scaleT;
    m[1][2] = -transT;
    m[1][3] = 0.0f;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = (2.0f * tmp * scaleS);
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = ((-(r + l) * tmp) * scaleS) + transS;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = (2.0f * tmp) * scaleT;
    m[1][2] = 0.0f;
    m[1][3] = ((-(t + b) * tmp) * scaleT) + transT;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 1.0f;
}
