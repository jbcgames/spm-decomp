#include <gx_internal.h>

void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetFogRangeAdj(u8 enable, u16 center, const GXFogAdjTable *table);
void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetColorUpdate(u8 update_enable);
void GXSetAlphaUpdate(u8 update_enable);
void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
void GXSetZCompLoc(u8 before_tex);
void GXSetPixelFmt(s32 pix_fmt, s32 z_fmt);
void GXSetDither(u8 dither);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetFieldMask(u8 odd_mask, u8 even_mask);
void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio);

void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fogclr;
    u32 fog0;
    u32 fog1 = 0;
    u32 fog2 = 0;
    u32 fog3;
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 a;
    f32 c;
    u32 B_expn;
    u32 b_m;
    u32 b_s;
    u32 a_hex;
    u32 c_hex;
    u32 fsel;
    u32 proj;

    fsel = (u32)(type & 7);
    proj = (u32)((type >> 3) & 1);

    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            A = 1.0f / (endz - startz);
            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }

        B_mant = B;
        B_expn = 0;

        while (B_mant > 1.0) {
            B_mant *= 0.5f;
            B_expn++;
        }
        while (B_mant > 0.0f && B_mant < 0.5) {
            B_mant *= 2.0f;
            B_expn--;
        }

        a = A / (f32)(1 << (B_expn + 1));
        b_m = (u32)(8388638.0f * B_mant);
        b_s = B_expn + 1;
        c = C;

        fog1 = 0;
        FAST_FLAG_SET(fog1, b_m, 0, 24);
        FAST_FLAG_SET(fog1, 0xEF, 24, 8);

        fog2 = 0;
        FAST_FLAG_SET(fog2, b_s, 0, 5);
        FAST_FLAG_SET(fog2, 0xF0, 24, 8);
    }

    a_hex = *(u32 *)&a;
    c_hex = *(u32 *)&c;

    fog0 = 0;
    FAST_FLAG_SET(fog0, (a_hex >> 12) & 0x7FF, 0, 11);
    FAST_FLAG_SET(fog0, (a_hex >> 23) & 0xFF, 11, 8);
    FAST_FLAG_SET(fog0, (a_hex >> 31) & 1, 19, 1);
    FAST_FLAG_SET(fog0, 0xEE, 24, 8);

    fog3 = 0;
    FAST_FLAG_SET(fog3, (c_hex >> 12) & 0x7FF, 0, 11);
    FAST_FLAG_SET(fog3, (c_hex >> 23) & 0xFF, 11, 8);
    FAST_FLAG_SET(fog3, (c_hex >> 31) & 1, 19, 1);
    FAST_FLAG_SET(fog3, proj, 20, 1);
    FAST_FLAG_SET(fog3, fsel, 21, 3);
    FAST_FLAG_SET(fog3, 0xF1, 24, 8);

    fogclr = 0;
    FAST_FLAG_SET(fogclr, *(u32 *)&color >> 8, 0, 24);
    FAST_FLAG_SET(fogclr, 0xF2, 24, 8);

    GX_WRITE_RAS_REG(fog0);
    GX_WRITE_RAS_REG(fog1);
    GX_WRITE_RAS_REG(fog2);
    GX_WRITE_RAS_REG(fog3);
    GX_WRITE_RAS_REG(fogclr);

    gx->bpSentNot = 0;
}

void GXSetFogRangeAdj(u8 enable, u16 center, const GXFogAdjTable *table) {
    u32 i;
    u32 range_adj;
    u32 range_c;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            range_adj = 0;
            FAST_FLAG_SET(range_adj, table->r[i], 0, 12);
            FAST_FLAG_SET(range_adj, table->r[i + 1], 12, 12);
            FAST_FLAG_SET(range_adj, 0xE9 + (i >> 1), 24, 8);
            GX_WRITE_RAS_REG(range_adj);
        }
    }

    range_c = 0;
    FAST_FLAG_SET(range_c, center + 342, 0, 10);
    FAST_FLAG_SET(range_c, enable, 10, 1);
    FAST_FLAG_SET(range_c, 0xE8, 24, 8);
    GX_WRITE_RAS_REG(range_c);

    gx->bpSentNot = 0;
}

void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op) {
    u32 reg = gx->cmode0;

    FAST_FLAG_SET(reg, (type == 3), 11, 1);
    FAST_FLAG_SET(reg, type & 1, 0, 1);
    FAST_FLAG_SET(reg, (type == 2), 1, 1);
    FAST_FLAG_SET(reg, op, 12, 4);
    FAST_FLAG_SET(reg, src_factor, 8, 3);
    FAST_FLAG_SET(reg, dst_factor, 5, 3);

    GX_WRITE_RAS_REG(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void GXSetColorUpdate(u8 update_enable) {
    u32 reg = gx->cmode0;

    FAST_FLAG_SET(reg, update_enable, 3, 1);
    GX_WRITE_RAS_REG(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void GXSetAlphaUpdate(u8 update_enable) {
    u32 reg = gx->cmode0;

    FAST_FLAG_SET(reg, update_enable, 4, 1);
    GX_WRITE_RAS_REG(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable) {
    u32 reg = gx->zmode;

    FAST_FLAG_SET(reg, compare_enable, 0, 1);
    FAST_FLAG_SET(reg, func, 1, 3);
    FAST_FLAG_SET(reg, update_enable, 4, 1);
    GX_WRITE_RAS_REG(reg);
    gx->zmode = reg;
    gx->bpSentNot = 0;
}

void GXSetZCompLoc(u8 before_tex) {
    FAST_FLAG_SET(gx->peCtrl, before_tex, 6, 1);
    GX_WRITE_RAS_REG(gx->peCtrl);
    gx->bpSentNot = 0;
}

void GXSetPixelFmt(s32 pix_fmt, s32 z_fmt) {
    static u32 p2f[8] = { 0, 1, 2, 3, 4, 4, 4, 5 };

    u32 oldPeCtrl = gx->peCtrl;

    FAST_FLAG_SET(gx->peCtrl, p2f[pix_fmt], 0, 3);
    FAST_FLAG_SET(gx->peCtrl, z_fmt, 3, 3);

    if (oldPeCtrl != gx->peCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
        FAST_FLAG_SET(gx->genMode, (pix_fmt == 2), 9, 1);
        gx->dirtyState |= 4;
    }

    if (p2f[pix_fmt] == 4) {
        FAST_FLAG_SET(gx->cmode1, (pix_fmt - 4) & 3, 9, 2);
        FAST_FLAG_SET(gx->cmode1, 0x42, 24, 8);
        GX_WRITE_RAS_REG(gx->cmode1);
    }

    gx->bpSentNot = 0;
}

void GXSetDither(u8 dither) {
    u32 reg = gx->cmode0;

    FAST_FLAG_SET(reg, dither, 2, 1);
    GX_WRITE_RAS_REG(reg);
    gx->cmode0 = reg;
    gx->bpSentNot = 0;
}

void GXSetDstAlpha(u8 enable, u8 alpha) {
    u32 reg = gx->cmode1;

    FAST_FLAG_SET(reg, alpha, 0, 8);
    FAST_FLAG_SET(reg, enable, 8, 1);
    GX_WRITE_RAS_REG(reg);
    gx->cmode1 = reg;
    gx->bpSentNot = 0;
}

void GXSetFieldMask(u8 odd_mask, u8 even_mask) {
    u32 reg = 0;

    FAST_FLAG_SET(reg, even_mask, 0, 1);
    FAST_FLAG_SET(reg, odd_mask, 1, 1);
    FAST_FLAG_SET(reg, 0x44, 24, 8);

    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio) {
    u32 reg;

    FAST_FLAG_SET(gx->lpSize, half_aspect_ratio, 22, 1);
    GX_WRITE_RAS_REG(gx->lpSize);

    __GXFlushTextureState();

    reg = (u32)field_mode | 0x68000000;
    GX_WRITE_RAS_REG(reg);

    __GXFlushTextureState();
}
