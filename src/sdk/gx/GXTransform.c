#include <gx_internal.h>

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

void GXProject(f32 x, f32 y, f32 z, const Mtx mtx, const f32 *pm, const f32 *vp, f32 *sx, f32 *sy, f32 *sz);
void GXSetProjection(const Mtx44 mtx, s32 type);
void GXSetProjectionv(const f32 *ptr);
void GXGetProjectionv(f32 *ptr);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXLoadNrmMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXLoadTexMtxImm(const f32 mtx[][4], u32 id, s32 type);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXGetViewportv(f32 *vp);
void GXSetZScaleOffset(f32 scale, f32 offset);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXGetScissor(u32 *left, u32 *top, u32 *wd, u32 *ht);
void GXSetScissorBoxOffset(s32 x_off, s32 y_off);
void GXSetClipMode(s32 mode);

typedef struct Vec {
    f32 x, y, z;
} Vec;

static inline void WriteMTXPS4x3(register const void *mtx, register volatile void *dest) {
    asm {
        psq_l f5, 0(mtx), 0, 0
        psq_l f4, 8(mtx), 0, 0
        psq_l f3, 16(mtx), 0, 0
        psq_l f2, 24(mtx), 0, 0
        psq_l f1, 32(mtx), 0, 0
        psq_l f0, 40(mtx), 0, 0
        psq_st f5, 0(dest), 0, 0
        psq_st f4, 0(dest), 0, 0
        psq_st f3, 0(dest), 0, 0
        psq_st f2, 0(dest), 0, 0
        psq_st f1, 0(dest), 0, 0
        psq_st f0, 0(dest), 0, 0
    }
}

static inline void WriteMTXPS3x3from3x4(register const void *mtx, register volatile void *dest) {
    asm {
        psq_l f5, 0(mtx), 0, 0
        lfs f4, 8(mtx)
        psq_l f3, 16(mtx), 0, 0
        lfs f2, 24(mtx)
        psq_l f1, 32(mtx), 0, 0
        lfs f0, 40(mtx)
        psq_st f5, 0(dest), 0, 0
        stfs f4, 0(dest)
        psq_st f3, 0(dest), 0, 0
        stfs f2, 0(dest)
        psq_st f1, 0(dest), 0, 0
        stfs f0, 0(dest)
    }
}

static inline void WriteMTXPS4x2(register const void *mtx, register volatile void *dest) {
    asm {
        psq_l f3, 0(mtx), 0, 0
        psq_l f2, 8(mtx), 0, 0
        psq_l f1, 16(mtx), 0, 0
        psq_l f0, 24(mtx), 0, 0
        psq_st f3, 0(dest), 0, 0
        psq_st f2, 0(dest), 0, 0
        psq_st f1, 0(dest), 0, 0
        psq_st f0, 0(dest), 0, 0
    }
}

static inline void Copy6Floats(register const f32 *src, register f32 *dst) {
    asm {
        psq_l f2, 0(src), 0, 0
        psq_l f1, 8(src), 0, 0
        psq_l f0, 16(src), 0, 0
        psq_st f2, 0(dst), 0, 0
        psq_st f1, 8(dst), 0, 0
        psq_st f0, 16(dst), 0, 0
    }
}

void GXProject(f32 x, f32 y, f32 z, const Mtx mtx, const f32 *pm, const f32 *vp, f32 *sx, f32 *sy, f32 *sz) {
    Vec peye;
    f32 xc, yc, zc, wc;

    peye.x = mtx[0][0] * x + mtx[0][1] * y + mtx[0][2] * z + mtx[0][3];
    peye.y = mtx[1][0] * x + mtx[1][1] * y + mtx[1][2] * z + mtx[1][3];
    peye.z = mtx[2][0] * x + mtx[2][1] * y + mtx[2][2] * z + mtx[2][3];

    if (pm[0] == 0.0f) {
        xc = peye.x * pm[1] + peye.z * pm[2];
        yc = peye.y * pm[3] + peye.z * pm[4];
        zc = peye.z * pm[5] + pm[6];
        wc = 1.0f / -peye.z;
    } else {
        xc = peye.x * pm[1] + pm[2];
        yc = peye.y * pm[3] + pm[4];
        zc = peye.z * pm[5] + pm[6];
        wc = 1.0f;
    }

    *sx = ((xc * vp[2]) / 2.0f) * wc + vp[0] + (vp[2] / 2.0f);
    *sy = ((-yc * vp[3]) / 2.0f) * wc + vp[1] + (vp[3] / 2.0f);
    *sz = zc * (vp[5] - vp[4]) * wc + vp[5];
}

void __GXSetProjection(void) {
    register volatile void *dest;
    register const f32 *src;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x61020);
    src = gx->projMtx;
    dest = (volatile void *)&GXWGFifo;
    asm {
        psq_l f2, 0(src), 0, 0
        psq_l f1, 8(src), 0, 0
        psq_l f0, 16(src), 0, 0
        psq_st f2, 0(dest), 0, 0
        psq_st f1, 0(dest), 0, 0
        psq_st f0, 0(dest), 0, 0
    }
    GX_WRITE_U32(gx->projType);
}

void GXSetProjection(const Mtx44 mtx, s32 type) {
    gx->projType = (u32)type;
    gx->projMtx[0] = mtx[0][0];
    gx->projMtx[2] = mtx[1][1];
    gx->projMtx[4] = mtx[2][2];
    gx->projMtx[5] = mtx[2][3];
    if (type == 1) {
        gx->projMtx[1] = mtx[0][3];
        gx->projMtx[3] = mtx[1][3];
    } else {
        gx->projMtx[1] = mtx[0][2];
        gx->projMtx[3] = mtx[1][2];
    }
    gx->dirtyState |= 0x08000000;
}

void GXSetProjectionv(const f32 *ptr) {
    gx->projType = (u32)((ptr[0] == 0.0f) ? 0 : 1);
    Copy6Floats(&ptr[1], gx->projMtx);
    gx->dirtyState |= 0x08000000;
}

void GXGetProjectionv(f32 *ptr) {
    ptr[0] = (gx->projType != 0) ? 1.0f : 0.0f;
    Copy6Floats(gx->projMtx, &ptr[1]);
}

void GXLoadPosMtxImm(const Mtx mtx, u32 id) {
    u32 reg = id * 4;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(reg | 0x000B0000);
    WriteMTXPS4x3(mtx, (volatile void *)&GXWGFifo);
}

void GXLoadNrmMtxImm(const Mtx mtx, u32 id) {
    u32 reg = id * 3 + 0x400;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(reg | 0x00080000);
    WriteMTXPS3x3from3x4(mtx, (volatile void *)&GXWGFifo);
}

void GXSetCurrentMtx(u32 id) {
    FAST_FLAG_SET(gx->matIdxA, id, 0, 6);
    gx->dirtyState |= 0x04000000;
}

void GXLoadTexMtxImm(const f32 mtx[][4], u32 id, s32 type) {
    u32 addr;
    u32 count;

    if (id >= 0x40) {
        addr = (id - 0x40) * 4 + 0x500;
    } else {
        addr = id * 4;
    }
    count = (type == 1) ? 8U : 12U;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | ((count - 1) << 16));
    if (type == 0) {
        WriteMTXPS4x3(mtx, (volatile void *)&GXWGFifo);
    } else {
        WriteMTXPS4x2(mtx, (volatile void *)&GXWGFifo);
    }
}

void __GXSetViewport(void) {
    f32 sx, sy, sz, ox, oy, oz;
    f32 zmin, zmax;

    sx = gx->vpWd / 2.0f;
    sy = -gx->vpHt / 2.0f;
    ox = gx->vpLeft + (gx->vpWd / 2.0f) + 342.0f;
    oy = gx->vpTop + (gx->vpHt / 2.0f) + 342.0f;
    zmin = gx->vpNearz * gx->zScale;
    zmax = gx->vpFarz * gx->zScale;
    sz = zmax - zmin;
    oz = zmax + gx->zOffset;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x5101A);
    GX_WRITE_F32(sx);
    GX_WRITE_F32(sy);
    GX_WRITE_F32(sz);
    GX_WRITE_F32(ox);
    GX_WRITE_F32(oy);
    GX_WRITE_F32(oz);
}

void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field) {
    if (field == 0) {
        top -= 0.5f;
    }
    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = wd;
    gx->vpHt = ht;
    gx->vpNearz = nearz;
    gx->vpFarz = farz;
    gx->dirtyState |= 0x10000000;
}

void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    gx->vpLeft = left;
    gx->vpTop = top;
    gx->vpWd = wd;
    gx->vpHt = ht;
    gx->vpNearz = nearz;
    gx->vpFarz = farz;
    gx->dirtyState |= 0x10000000;
}

void GXGetViewportv(f32 *vp) {
    Copy6Floats(&gx->vpLeft, vp);
}

void GXSetZScaleOffset(f32 scale, f32 offset) {
    gx->zOffset = 16777215.0f * offset;
    gx->zScale = 16777215.0f * scale + 1.0f;
    gx->dirtyState |= 0x10000000;
}

void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht) {
    u32 tp = top + 342;
    u32 lf = left + 342;
    u32 bm = tp + ht - 1;
    u32 rt = lf + wd - 1;

    FAST_FLAG_SET(gx->suScis0, tp, 0, 11);
    FAST_FLAG_SET(gx->suScis0, lf, 12, 11);
    FAST_FLAG_SET(gx->suScis1, bm, 0, 11);
    FAST_FLAG_SET(gx->suScis1, rt, 12, 11);

    GX_WRITE_RAS_REG(gx->suScis0);
    GX_WRITE_RAS_REG(gx->suScis1);
    gx->bpSentNot = 0;
}

void GXGetScissor(u32 *left, u32 *top, u32 *wd, u32 *ht) {
    u32 y0 = gx->suScis0 & 0x7FF;
    u32 x0 = (gx->suScis0 >> 12) & 0x7FF;
    u32 y1 = gx->suScis1 & 0x7FF;
    u32 x1 = (gx->suScis1 >> 12) & 0x7FF;

    *left = x0 - 342;
    *top = y0 - 342;
    *wd = (x1 - x0) + 1;
    *ht = (y1 - y0) + 1;
}

void GXSetScissorBoxOffset(s32 x_off, s32 y_off) {
    u32 reg = 0;
    u32 hx = (u32)(x_off + 342) >> 1;
    u32 hy = (u32)(y_off + 342) >> 1;

    FAST_FLAG_SET(reg, hx, 0, 10);
    FAST_FLAG_SET(reg, hy, 10, 10);
    FAST_FLAG_SET(reg, 0x59, 24, 8);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetClipMode(s32 mode) {
    GX_WRITE_XF_REG(5, (u32)mode);
    gx->bpSentNot = 1;
}

void __GXSetMatrixIndex(s32 matIdx) {
    if (matIdx < 5) {
        GX_WRITE_U8(8);
        GX_WRITE_U8(0x30);
        GX_WRITE_U32(gx->matIdxA);
        GX_WRITE_XF_REG(0x18, gx->matIdxA);
    } else {
        GX_WRITE_U8(8);
        GX_WRITE_U8(0x40);
        GX_WRITE_U32(gx->matIdxB);
        GX_WRITE_XF_REG(0x19, gx->matIdxB);
    }
    gx->bpSentNot = 1;
}
