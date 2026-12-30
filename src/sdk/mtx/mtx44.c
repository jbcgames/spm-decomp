#include <common.h>

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef f32 Mtx44[4][4];

extern f64 tan(f64 x);

void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void PSMTX44Copy(const Mtx44 src, Mtx44 dst);
void PSMTX44MultVec(const Mtx44 m, const Vec *src, Vec *dst);
void PSMTX44MultVecArray(const Mtx44 m, const Vec *srcBase, Vec *dstBase, u32 count);

void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = (2.0f * n) * tmp;
    m[0][1] = 0.0f;
    m[0][2] = (r + l) * tmp;
    m[0][3] = 0.0f;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = (2.0f * n) * tmp;
    m[1][2] = (t + b) * tmp;
    m[1][3] = 0.0f;

    tmp = 1.0f / (f - n);
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -(n) * tmp;
    m[2][3] = -(f * n) * tmp;

    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = -1.0f;
    m[3][3] = 0.0f;
}

void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 angle;
    f32 cot;
    f32 tmp;

    angle = fovY * 0.5f;
    angle = angle * (3.14159265358979323846f / 180.0f);
    cot = 1.0f / (f32)tan(angle);

    m[0][0] = cot / aspect;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;

    m[1][0] = 0.0f;
    m[1][1] = cot;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;

    tmp = 1.0f / (f - n);
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -(n) * tmp;
    m[2][3] = -(f * n) * tmp;

    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = -1.0f;
    m[3][3] = 0.0f;
}

void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = 2.0f * tmp;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = -(r + l) * tmp;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = 2.0f * tmp;
    m[1][2] = 0.0f;
    m[1][3] = -(t + b) * tmp;

    tmp = 1.0f / (f - n);
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f * tmp;
    m[2][3] = -(f) * tmp;

    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

asm void PSMTX44Copy(register const Mtx44 src, register Mtx44 dst) {
    nofralloc
    psq_l f1, 0(src), 0, 0
    psq_st f1, 0(dst), 0, 0
    psq_l f1, 8(src), 0, 0
    psq_st f1, 8(dst), 0, 0
    psq_l f1, 16(src), 0, 0
    psq_st f1, 16(dst), 0, 0
    psq_l f1, 24(src), 0, 0
    psq_st f1, 24(dst), 0, 0
    psq_l f1, 32(src), 0, 0
    psq_st f1, 32(dst), 0, 0
    psq_l f1, 40(src), 0, 0
    psq_st f1, 40(dst), 0, 0
    psq_l f1, 48(src), 0, 0
    psq_st f1, 48(dst), 0, 0
    psq_l f1, 56(src), 0, 0
    psq_st f1, 56(dst), 0, 0
    blr
}

asm void PSMTX44MultVec(register const Mtx44 m, register const Vec *src, register Vec *dst) {
    nofralloc
    psq_l f0, 0(src), 0, 0
    psq_l f2, 48(m), 0, 0
    psq_l f1, 8(src), 1, 0
    ps_mul f4, f0, f2
    psq_l f3, 56(m), 0, 0
    ps_madd f5, f1, f3, f4
    ps_merge11 f12, f1, f1
    ps_sum0 f13, f5, f5, f5
    psq_l f4, 0(m), 0, 0
    ps_merge00 f13, f13, f13
    psq_l f5, 8(m), 0, 0
    ps_div f13, f12, f13
    psq_l f6, 16(m), 0, 0
    psq_l f7, 24(m), 0, 0
    psq_l f8, 32(m), 0, 0
    psq_l f9, 40(m), 0, 0
    ps_mul f4, f0, f4
    ps_madd f2, f1, f5, f4
    ps_mul f6, f0, f6
    ps_madd f3, f1, f7, f6
    ps_mul f8, f0, f8
    ps_sum0 f2, f2, f2, f2
    ps_madd f9, f1, f9, f8
    ps_sum1 f2, f3, f2, f3
    ps_sum0 f3, f9, f9, f9
    ps_mul f2, f2, f13
    psq_st f2, 0(dst), 0, 0
    ps_mul f3, f3, f13
    psq_st f3, 8(dst), 1, 0
    blr
}

asm void PSMTX44MultVecArray(register const Mtx44 m, register const Vec *srcBase, register Vec *dstBase, register u32 count) {
    nofralloc
    stwu r1, -16(r1)
    subi count, count, 1
    psq_l f6, 48(m), 0, 0
    mtctr count
    psq_l f8, 0(srcBase), 0, 0
    subi dstBase, dstBase, 4
    psq_l f7, 56(m), 0, 0
    psq_lu f9, 8(srcBase), 1, 0
    ps_mul f13, f6, f8
    psq_l f0, 0(m), 0, 0
    stfd f14, 8(r1)
    ps_madd f13, f7, f9, f13
    psq_l f2, 16(m), 0, 0
    ps_merge11 f14, f9, f9
    ps_mul f10, f0, f8
    psq_l f4, 32(m), 0, 0
    ps_mul f11, f2, f8
    psq_l f1, 8(m), 0, 0
    ps_mul f12, f4, f8
    psq_l f3, 24(m), 0, 0
    ps_sum0 f13, f13, f13, f13
    psq_l f5, 40(m), 0, 0
@loop:
    ps_madd f10, f1, f9, f10
    ps_madd f11, f3, f9, f11
    ps_madd f12, f5, f9, f12
    ps_sum0 f10, f10, f10, f10
    ps_sum0 f11, f11, f11, f11
    ps_sum0 f12, f12, f12, f12
    ps_div f13, f14, f13
    psq_lu f8, 4(srcBase), 0, 0
    psq_lu f9, 8(srcBase), 1, 0
    ps_mul f10, f10, f13
    psq_stu f10, 4(dstBase), 1, 0
    ps_mul f11, f11, f13
    psq_stu f11, 4(dstBase), 1, 0
    ps_mul f12, f12, f13
    psq_stu f12, 4(dstBase), 1, 0
    ps_mul f13, f6, f8
    ps_mul f10, f0, f8
    ps_mul f11, f2, f8
    ps_madd f13, f7, f9, f13
    ps_mul f12, f4, f8
    ps_sum0 f13, f13, f13, f13
    bdnz @loop
    ps_madd f10, f1, f9, f10
    ps_madd f11, f3, f9, f11
    ps_madd f12, f5, f9, f12
    ps_sum0 f10, f10, f10, f10
    ps_sum0 f11, f11, f11, f11
    ps_sum0 f12, f12, f12, f12
    ps_div f13, f14, f13
    ps_mul f10, f10, f13
    psq_st f10, 4(dstBase), 1, 0
    ps_mul f11, f11, f13
    psq_st f11, 8(dstBase), 1, 0
    ps_mul f12, f12, f13
    psq_st f12, 12(dstBase), 1, 0
    lfd f14, 8(r1)
    addi r1, r1, 16
    blr
}
