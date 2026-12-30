#include <gx_internal.h>

void GXSetTevIndirect(s32 tev_stage, s32 ind_stage, s32 format, s32 bias_sel, s32 matrix_sel, s32 wrap_s, s32 wrap_t, u8 add_prev, u8 utc_lod, s32 alpha_sel);
void GXSetIndTexMtx(s32 mtx_id, const f32 offset[2][3], s8 scale_exp);
void GXSetIndTexCoordScale(s32 ind_state, s32 scale_s, s32 scale_t);
void GXSetIndTexOrder(s32 ind_stage, s32 tex_coord, s32 tex_map);
void GXSetNumIndStages(u8 nIndStages);
void GXSetTevDirect(s32 tev_stage);
void GXSetTevIndWarp(s32 tev_stage, s32 ind_stage, u8 signed_offset, u8 replace_mode, s32 matrix_sel);
void __GXUpdateBPMask(void);
void __GXSetIndirectMask(u32 mask);
void __GXFlushTextureState(void);

#pragma dont_inline on
void GXSetTevIndirect(s32 tev_stage, s32 ind_stage, s32 format, s32 bias_sel, s32 matrix_sel, s32 wrap_s, s32 wrap_t, u8 add_prev, u8 utc_lod, s32 alpha_sel) {
    u32 reg = 0;

    FAST_FLAG_SET(reg, ind_stage, 0, 2);
    FAST_FLAG_SET(reg, format, 2, 2);
    FAST_FLAG_SET(reg, bias_sel, 4, 3);
    FAST_FLAG_SET(reg, alpha_sel, 7, 2);
    FAST_FLAG_SET(reg, matrix_sel, 9, 4);
    FAST_FLAG_SET(reg, wrap_s, 13, 3);
    FAST_FLAG_SET(reg, wrap_t, 16, 3);
    FAST_FLAG_SET(reg, utc_lod, 19, 1);
    FAST_FLAG_SET(reg, add_prev, 20, 1);
    FAST_FLAG_SET(reg, tev_stage + 16, 24, 8);

    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}
#pragma dont_inline reset

void GXSetIndTexMtx(s32 mtx_id, const f32 offset[2][3], s8 scale_exp) {
    s32 mtx[6];
    u32 id;
    u32 reg;
    s32 sexp;

    switch (mtx_id) {
        case 1:
        case 2:
        case 3:
            id = (u32)(mtx_id - 1);
            break;
        case 5:
        case 6:
        case 7:
            id = (u32)(mtx_id - 5);
            break;
        case 9:
        case 10:
        case 11:
            id = (u32)(mtx_id - 9);
            break;
        default:
            id = 0;
            break;
    }

    mtx[0] = (s32)(1024.0f * offset[0][0]) & 0x7FF;
    mtx[1] = (s32)(1024.0f * offset[1][0]) & 0x7FF;
    sexp = scale_exp + 17;

    reg = 0;
    FAST_FLAG_SET(reg, mtx[0], 0, 11);
    FAST_FLAG_SET(reg, mtx[1], 11, 11);
    FAST_FLAG_SET(reg, sexp, 22, 2);
    FAST_FLAG_SET(reg, id * 3 + 6, 24, 8);
    GX_WRITE_RAS_REG(reg);

    mtx[2] = (s32)(1024.0f * offset[0][1]) & 0x7FF;
    mtx[3] = (s32)(1024.0f * offset[1][1]) & 0x7FF;

    reg = 0;
    FAST_FLAG_SET(reg, mtx[2], 0, 11);
    FAST_FLAG_SET(reg, mtx[3], 11, 11);
    FAST_FLAG_SET(reg, sexp >> 2, 22, 2);
    FAST_FLAG_SET(reg, id * 3 + 7, 24, 8);
    GX_WRITE_RAS_REG(reg);

    mtx[4] = (s32)(1024.0f * offset[0][2]) & 0x7FF;
    mtx[5] = (s32)(1024.0f * offset[1][2]) & 0x7FF;

    reg = 0;
    FAST_FLAG_SET(reg, mtx[4], 0, 11);
    FAST_FLAG_SET(reg, mtx[5], 11, 11);
    FAST_FLAG_SET(reg, sexp >> 4, 22, 2);
    FAST_FLAG_SET(reg, id * 3 + 8, 24, 8);
    GX_WRITE_RAS_REG(reg);

    gx->bpSentNot = 0;
}

void GXSetIndTexCoordScale(s32 ind_state, s32 scale_s, s32 scale_t) {
    switch (ind_state) {
        case 0:
            FAST_FLAG_SET(gx->IndTexScale0, scale_s, 0, 4);
            FAST_FLAG_SET(gx->IndTexScale0, scale_t, 4, 4);
            FAST_FLAG_SET(gx->IndTexScale0, 0x25, 24, 8);
            GX_WRITE_RAS_REG(gx->IndTexScale0);
            break;
        case 1:
            FAST_FLAG_SET(gx->IndTexScale0, scale_s, 8, 4);
            FAST_FLAG_SET(gx->IndTexScale0, scale_t, 12, 4);
            FAST_FLAG_SET(gx->IndTexScale0, 0x25, 24, 8);
            GX_WRITE_RAS_REG(gx->IndTexScale0);
            break;
        case 2:
            FAST_FLAG_SET(gx->IndTexScale1, scale_s, 0, 4);
            FAST_FLAG_SET(gx->IndTexScale1, scale_t, 4, 4);
            FAST_FLAG_SET(gx->IndTexScale1, 0x26, 24, 8);
            GX_WRITE_RAS_REG(gx->IndTexScale1);
            break;
        case 3:
            FAST_FLAG_SET(gx->IndTexScale1, scale_s, 8, 4);
            FAST_FLAG_SET(gx->IndTexScale1, scale_t, 12, 4);
            FAST_FLAG_SET(gx->IndTexScale1, 0x26, 24, 8);
            GX_WRITE_RAS_REG(gx->IndTexScale1);
            break;
        default:
            break;
    }

    gx->bpSentNot = 0;
}

void GXSetIndTexOrder(s32 ind_stage, s32 tex_coord, s32 tex_map) {
    if (tex_map == 0xFF) {
        tex_map = 0;
    }
    if (tex_coord == 0xFF) {
        tex_coord = 0;
    }

    switch (ind_stage) {
        case 0:
            FAST_FLAG_SET(gx->iref, tex_map, 0, 3);
            FAST_FLAG_SET(gx->iref, tex_coord, 3, 3);
            break;
        case 1:
            FAST_FLAG_SET(gx->iref, tex_map, 6, 3);
            FAST_FLAG_SET(gx->iref, tex_coord, 9, 3);
            break;
        case 2:
            FAST_FLAG_SET(gx->iref, tex_map, 12, 3);
            FAST_FLAG_SET(gx->iref, tex_coord, 15, 3);
            break;
        case 3:
            FAST_FLAG_SET(gx->iref, tex_map, 18, 3);
            FAST_FLAG_SET(gx->iref, tex_coord, 21, 3);
            break;
        default:
            break;
    }

    GX_WRITE_RAS_REG(gx->iref);
    gx->dirtyState |= 3;
    gx->bpSentNot = 0;
}

void GXSetNumIndStages(u8 nIndStages) {
    FAST_FLAG_SET(gx->genMode, nIndStages, 16, 3);
    gx->dirtyState |= 6;
}

void GXSetTevDirect(s32 tev_stage) {
    GXSetTevIndirect(tev_stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void GXSetTevIndWarp(s32 tev_stage, s32 ind_stage, u8 signed_offset, u8 replace_mode, s32 matrix_sel) {
    s32 wrap = replace_mode ? 6 : 0;

    GXSetTevIndirect(tev_stage, ind_stage, 0, signed_offset ? 7 : 0, matrix_sel, wrap, wrap, 0, 0, 0);
}

void __GXUpdateBPMask(void) {
}

void __GXSetIndirectMask(u32 mask) {
    FAST_FLAG_SET(gx->bpMask, mask, 0, 8);
    GX_WRITE_RAS_REG(gx->bpMask);
    gx->bpSentNot = 0;
}

void __GXFlushTextureState(void) {
    GX_WRITE_RAS_REG(gx->bpMask);
    gx->bpSentNot = 0;
}
