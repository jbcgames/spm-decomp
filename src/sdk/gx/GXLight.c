#include <gx_internal.h>

void GXInitLightAttn(GXLightObj *lt_obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(GXLightObj *lt_obj, f32 cutoff, s32 spot_func);
void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_distance, f32 ref_brightness, s32 dist_func);
void GXInitLightPos(GXLightObj *lt_obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj *lt_obj, f32 nx, f32 ny, f32 nz);
void GXInitLightColor(GXLightObj *lt_obj, GXColor color);
void GXLoadLightObjImm(const GXLightObj *lt_obj, u32 light);
void GXSetChanAmbColor(s32 chan, GXColor amb_color);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);

extern double cos(double x);

void GXInitLightAttn(GXLightObj *lt_obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    lt_obj->a[0] = a0;
    lt_obj->a[1] = a1;
    lt_obj->a[2] = a2;
    lt_obj->k[0] = k0;
    lt_obj->k[1] = k1;
    lt_obj->k[2] = k2;
}

void GXInitLightSpot(GXLightObj *lt_obj, f32 cutoff, s32 spot_func) {
    f32 r, d, cr;
    f32 a0, a1, a2;

    if (cutoff <= 0.0f || cutoff > 90.0f) {
        spot_func = 0;
    }

    r = (3.1415927f * cutoff) / 180.0f;
    cr = (f32)cos(r);

    switch (spot_func) {
        case 1:
            a0 = -1000.0f * cr;
            a1 = 1000.0f;
            a2 = 0.0f;
            break;
        case 2:
            a1 = 1.0f / (1.0f - cr);
            a0 = -cr * a1;
            a2 = 0.0f;
            break;
        case 3:
            a2 = 1.0f / (1.0f - cr);
            a1 = -cr * a2;
            a0 = 0.0f;
            break;
        case 4:
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a0 = d * (cr * (cr - 2.0f));
            a1 = 2.0f * d;
            a2 = -d;
            break;
        case 5:
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a2 = -4.0f * d;
            a1 = (4.0f * (1.0f + cr)) * d;
            a0 = a2 * cr;
            break;
        case 6:
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a0 = 1.0f - (d * (2.0f * cr * cr));
            a1 = (4.0f * cr) * d;
            a2 = -2.0f * d;
            break;
        case 0:
        default:
            a0 = 1.0f;
            a1 = 0.0f;
            a2 = 0.0f;
            break;
    }

    lt_obj->a[0] = a0;
    lt_obj->a[1] = a1;
    lt_obj->a[2] = a2;
}

void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_distance, f32 ref_brightness, s32 dist_func) {
    f32 k0, k1, k2;

    if (ref_distance < 0.0f) {
        dist_func = 0;
    }
    if (ref_brightness <= 0.0f || ref_brightness >= 1.0f) {
        dist_func = 0;
    }

    switch (dist_func) {
        case 1:
            k0 = 1.0f;
            k1 = (1.0f - ref_brightness) / (ref_brightness * ref_distance);
            k2 = 0.0f;
            break;
        case 2:
            k0 = 1.0f;
            k1 = (0.5f * (1.0f - ref_brightness)) / (ref_brightness * ref_distance);
            k2 = (0.5f * (1.0f - ref_brightness)) / (ref_brightness * ref_distance * ref_distance);
            break;
        case 3:
            k0 = 1.0f;
            k1 = 0.0f;
            k2 = (1.0f - ref_brightness) / (ref_brightness * ref_distance * ref_distance);
            break;
        case 0:
        default:
            k0 = 1.0f;
            k1 = 0.0f;
            k2 = 0.0f;
            break;
    }

    lt_obj->k[0] = k0;
    lt_obj->k[1] = k1;
    lt_obj->k[2] = k2;
}

void GXInitLightPos(GXLightObj *lt_obj, f32 x, f32 y, f32 z) {
    lt_obj->lpos[0] = x;
    lt_obj->lpos[1] = y;
    lt_obj->lpos[2] = z;
}

void GXInitLightDir(GXLightObj *lt_obj, f32 nx, f32 ny, f32 nz) {
    lt_obj->ldir[0] = -nx;
    lt_obj->ldir[1] = -ny;
    lt_obj->ldir[2] = -nz;
}

void GXInitLightColor(GXLightObj *lt_obj, GXColor color) {
    lt_obj->Color = *(u32 *)&color;
}

static inline void PushLight(register const GXLightObj *obj, register volatile void *dest) {
    register u32 zero, color;
    asm {
        lwz color, 12(obj)
        xor zero, zero, zero
        psq_l f5, 16(obj), 0, 0
        psq_l f4, 24(obj), 0, 0
        psq_l f3, 32(obj), 0, 0
        psq_l f2, 40(obj), 0, 0
        psq_l f1, 48(obj), 0, 0
        psq_l f0, 56(obj), 0, 0
        stw zero, 0(dest)
        stw zero, 0(dest)
        stw zero, 0(dest)
        stw color, 0(dest)
        psq_st f5, 0(dest), 0, 0
        psq_st f4, 0(dest), 0, 0
        psq_st f3, 0(dest), 0, 0
        psq_st f2, 0(dest), 0, 0
        psq_st f1, 0(dest), 0, 0
        psq_st f0, 0(dest), 0, 0
    }
}

void GXLoadLightObjImm(const GXLightObj *lt_obj, u32 light) {
    u32 idx = (u32)(31 - __cntlzw(light));
    u32 addr = ((idx & 7) << 4) + 0x600;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | 0x000F0000);
    PushLight(lt_obj, (volatile void *)&GXWGFifo);
    gx->bpSentNot = 1;
}

void GXSetChanAmbColor(s32 chan, GXColor amb_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
        case 0:
            reg = gx->ambColor[0];
            reg = (u32)__rlwimi((int)reg, (int)(*(u32 *)&amb_color), 0, 0, 23);
            colIdx = 0;
            break;
        case 1:
            reg = gx->ambColor[1];
            reg = (u32)__rlwimi((int)reg, (int)(*(u32 *)&amb_color), 0, 0, 23);
            colIdx = 1;
            break;
        case 2:
            reg = gx->ambColor[0];
            FAST_FLAG_SET(reg, amb_color.a, 0, 8);
            colIdx = 0;
            break;
        case 3:
            reg = gx->ambColor[1];
            FAST_FLAG_SET(reg, amb_color.a, 0, 8);
            colIdx = 1;
            break;
        case 4:
            reg = *(u32 *)&amb_color;
            colIdx = 0;
            break;
        case 5:
            reg = *(u32 *)&amb_color;
            colIdx = 1;
            break;
        default:
            return;
    }

    gx->dirtyState |= (0x100U << colIdx);
    gx->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(s32 chan, GXColor mat_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
        case 0:
            reg = gx->matColor[0];
            reg = (u32)__rlwimi((int)reg, (int)(*(u32 *)&mat_color), 0, 0, 23);
            colIdx = 0;
            break;
        case 1:
            reg = gx->matColor[1];
            reg = (u32)__rlwimi((int)reg, (int)(*(u32 *)&mat_color), 0, 0, 23);
            colIdx = 1;
            break;
        case 2:
            reg = gx->matColor[0];
            FAST_FLAG_SET(reg, mat_color.a, 0, 8);
            colIdx = 0;
            break;
        case 3:
            reg = gx->matColor[1];
            FAST_FLAG_SET(reg, mat_color.a, 0, 8);
            colIdx = 1;
            break;
        case 4:
            reg = *(u32 *)&mat_color;
            colIdx = 0;
            break;
        case 5:
            reg = *(u32 *)&mat_color;
            colIdx = 1;
            break;
        default:
            return;
    }

    gx->dirtyState |= (0x400U << colIdx);
    gx->matColor[colIdx] = reg;
}

void GXSetNumChans(u8 nChans) {
    FAST_FLAG_SET(gx->genMode, nChans, 4, 3);
    gx->dirtyState |= 0x01000004;
}

void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn) {
    u32 reg = 0;
    u32 idx = (u32)chan & 3;

    FAST_FLAG_SET(reg, enable, 1, 1);
    FAST_FLAG_SET(reg, mat_src, 0, 1);
    FAST_FLAG_SET(reg, amb_src, 6, 1);
    FAST_FLAG_SET(reg, (attn_fn == 0) ? 0 : diff_fn, 7, 2);
    FAST_FLAG_SET(reg, attn_fn != 2, 9, 1);
    FAST_FLAG_SET(reg, attn_fn != 0, 10, 1);
    FAST_FLAG_SET(reg, light_mask, 2, 4);
    reg = (u32)__rlwimi((int)reg, (int)light_mask, 7, 17, 20);

    gx->chanCtrl[idx] = reg;
    gx->dirtyState |= (0x1000U << idx);

    if (chan == 4) {
        gx->chanCtrl[2] = reg;
        gx->dirtyState |= 0x5000U;
    } else if (chan == 5) {
        gx->chanCtrl[3] = reg;
        gx->dirtyState |= 0xA000U;
    }
}
