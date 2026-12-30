#include <common.h>

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;


void PSVECAdd(const Vec *a, const Vec *b, Vec *ab);
void PSVECSubtract(const Vec *a, const Vec *b, Vec *a_b);
void PSVECScale(const Vec *src, Vec *dst, f32 scale);
void PSVECNormalize(const Vec *src, Vec *unit);
f32 PSVecSquareMag(const Vec *v);
f32 PSVecMag(const Vec *v);
f32 PSVECDotProduct(const Vec *a, const Vec *b);
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);
void VECHalfAngle(const Vec *a, const Vec *b, Vec *half);
void VECReflect(const Vec *src, const Vec *normal, Vec *dst);
f32 PSVECSquareDistance(const Vec *a, const Vec *b);
f32 PSVECDistance(const Vec *a, const Vec *b);

#define R_HALF 0.5f
#define R_THREE 3.0f

asm void PSVECAdd(register const Vec *a, register const Vec *b, register Vec *ab) {
    nofralloc
    psq_l f2, 0(a), 0, 0
    psq_l f4, 0(b), 0, 0
    ps_add f6, f2, f4
    psq_st f6, 0(ab), 0, 0
    psq_l f3, 8(a), 1, 0
    psq_l f5, 8(b), 1, 0
    ps_add f7, f3, f5
    psq_st f7, 8(ab), 1, 0
    blr
}

asm void PSVECSubtract(register const Vec *a, register const Vec *b, register Vec *a_b) {
    nofralloc
    psq_l f2, 0(a), 0, 0
    psq_l f4, 0(b), 0, 0
    ps_sub f6, f2, f4
    psq_st f6, 0(a_b), 0, 0
    psq_l f3, 8(a), 1, 0
    psq_l f5, 8(b), 1, 0
    ps_sub f7, f3, f5
    psq_st f7, 8(a_b), 1, 0
    blr
}

asm void PSVECScale(register const Vec *src, register Vec *dst, register f32 scale) {
    nofralloc
    psq_l f0, 0(src), 0, 0
    psq_l f2, 8(src), 1, 0
    ps_muls0 f0, f0, f1
    ps_muls0 f1, f2, f1
    psq_st f0, 0(dst), 0, 0
    psq_st f1, 8(dst), 1, 0
    blr
}

asm void PSVECNormalize(register const Vec *src, register Vec *unit) {
    nofralloc
    psq_l f2, 0(src), 0, 0
    psq_l f3, 8(src), 1, 0
    ps_mul f5, f2, f2
    lfs f0, R_HALF
    lfs f1, R_THREE
    ps_madd f4, f3, f3, f5
    ps_sum0 f4, f4, f3, f5
    frsqrte f5, f4
    fmuls f6, f5, f5
    fmuls f0, f5, f0
    fnmsubs f6, f6, f4, f1
    fmuls f5, f6, f0
    ps_muls0 f2, f2, f5
    ps_muls0 f3, f3, f5
    psq_st f2, 0(unit), 0, 0
    psq_st f3, 8(unit), 1, 0
    blr
}

asm f32 PSVecSquareMag(register const Vec *v) {
    nofralloc
    psq_l f0, 0(v), 0, 0
    lfs f1, 8(v)
    ps_mul f0, f0, f0
    ps_madd f1, f1, f1, f0
    ps_sum0 f1, f1, f0, f0
    blr
}

asm f32 PSVecMag(register const Vec *v) {
    nofralloc
    psq_l f0, 0(v), 0, 0
    lfs f4, R_HALF
    ps_mul f0, f0, f0
    lfs f1, 8(v)
    fsubs f2, f4, f4
    ps_madd f1, f1, f1, f0
    ps_sum0 f1, f1, f0, f0
    fcmpu cr0, f1, f2
    beqlr
    frsqrte f0, f1
    lfs f3, R_THREE
    fmuls f2, f0, f0
    fmuls f0, f0, f4
    fnmsubs f2, f2, f1, f3
    fmuls f0, f2, f0
    fmuls f1, f1, f0
    blr
}

asm f32 PSVECDotProduct(register const Vec *a, register const Vec *b) {
    nofralloc
    psq_l f2, 4(a), 0, 0
    psq_l f3, 4(b), 0, 0
    ps_mul f2, f2, f3
    psq_l f5, 0(a), 0, 0
    psq_l f4, 0(b), 0, 0
    ps_madd f3, f5, f4, f2
    ps_sum0 f1, f3, f2, f2
    blr
}

asm void PSVECCrossProduct(register const Vec *a, register const Vec *b, register Vec *axb) {
    nofralloc
    psq_l f1, 0(b), 0, 0
    lfs f2, 8(a)
    psq_l f0, 0(a), 0, 0
    ps_merge10 f6, f1, f1
    lfs f3, 8(b)
    ps_mul f4, f1, f2
    ps_muls0 f7, f1, f0
    ps_msub f5, f0, f3, f4
    ps_msub f8, f0, f6, f7
    ps_merge11 f9, f5, f5
    ps_merge01 f10, f5, f8
    psq_st f9, 0(axb), 1, 0
    ps_neg f10, f10
    psq_st f10, 4(axb), 0, 0
    blr
}

void VECHalfAngle(const Vec *a, const Vec *b, Vec *half) {
    Vec aTmp;
    Vec bTmp;
    Vec hTmp;

    aTmp.x = -a->x;
    aTmp.y = -a->y;
    aTmp.z = -a->z;

    bTmp.x = -b->x;
    bTmp.y = -b->y;
    bTmp.z = -b->z;

    PSVECNormalize(&aTmp, &aTmp);
    PSVECNormalize(&bTmp, &bTmp);
    PSVECAdd(&aTmp, &bTmp, &hTmp);

    if (PSVECDotProduct(&hTmp, &hTmp) > 0.0f) {
        PSVECNormalize(&hTmp, half);
    } else {
        *half = hTmp;
    }
}

void VECReflect(const Vec *src, const Vec *normal, Vec *dst) {
    Vec a;
    Vec b;
    f32 dot;

    a.x = -src->x;
    a.y = -src->y;
    a.z = -src->z;

    PSVECNormalize(&a, &a);
    PSVECNormalize(normal, &b);

    dot = PSVECDotProduct(&a, &b);
    dst->x = 2.0f * b.x * dot - a.x;
    dst->y = 2.0f * b.y * dot - a.y;
    dst->z = 2.0f * b.z * dot - a.z;
    PSVECNormalize(dst, dst);
}

asm f32 PSVECSquareDistance(register const Vec *a, register const Vec *b) {
    nofralloc
    psq_l f0, 4(a), 0, 0
    psq_l f1, 4(b), 0, 0
    psq_l f2, 0(a), 0, 0
    ps_sub f3, f0, f1
    psq_l f0, 0(b), 0, 0
    ps_sub f0, f2, f0
    ps_mul f3, f3, f3
    ps_madd f1, f0, f0, f3
    ps_sum0 f1, f1, f3, f3
    blr
}

asm f32 PSVECDistance(register const Vec *a, register const Vec *b) {
    nofralloc
    psq_l f0, 4(a), 0, 0
    psq_l f1, 4(b), 0, 0
    lfs f3, R_HALF
    ps_sub f2, f0, f1
    psq_l f0, 0(a), 0, 0
    psq_l f1, 0(b), 0, 0
    fsubs f4, f3, f3
    ps_mul f2, f2, f2
    ps_sub f0, f0, f1
    ps_madd f1, f0, f0, f2
    ps_sum0 f1, f1, f2, f2
    fcmpu cr0, f4, f1
    beqlr
    frsqrte f0, f1
    lfs f4, R_THREE
    fmuls f2, f0, f0
    fmuls f0, f0, f3
    fnmsubs f2, f2, f1, f4
    fmuls f0, f2, f0
    fmuls f1, f1, f0
    blr
}
