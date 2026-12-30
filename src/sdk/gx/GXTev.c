#include <gx_internal.h>

static struct {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 4;
    u32 selb : 4;
    u32 selc : 4;
    u32 seld : 4;
} TEVCOpTableST0[5] = {
    { 192, 0, 0, 1, 0, 0, 15, 8, 10, 15 },
    { 192, 0, 0, 1, 0, 0, 10, 8, 9, 15 },
    { 192, 0, 0, 1, 0, 0, 10, 12, 8, 15 },
    { 192, 0, 0, 1, 0, 0, 15, 15, 15, 8 },
    { 192, 0, 0, 1, 0, 0, 15, 15, 15, 10 },
};

static struct {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 4;
    u32 selb : 4;
    u32 selc : 4;
    u32 seld : 4;
} TEVCOpTableST1[5] = {
    { 192, 0, 0, 1, 0, 0, 15, 8, 0, 15 },
    { 192, 0, 0, 1, 0, 0, 0, 8, 9, 15 },
    { 192, 0, 0, 1, 0, 0, 0, 12, 8, 15 },
    { 192, 0, 0, 1, 0, 0, 15, 15, 15, 8 },
    { 192, 0, 0, 1, 0, 0, 15, 15, 15, 0 },
};

static struct {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 3;
    u32 selb : 3;
    u32 selc : 3;
    u32 seld : 3;
    u32 swap : 2;
    u32 mode : 2;
} TEVAOpTableST0[5] = {
    { 193, 0, 0, 1, 0, 0, 7, 4, 5, 7, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 5, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 4, 5, 7, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 4, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 5, 0, 0 },
};

static struct {
    u32 rid : 8;
    u32 dest : 2;
    u32 shift : 2;
    u32 clamp : 1;
    u32 sub : 1;
    u32 bias : 2;
    u32 sela : 3;
    u32 selb : 3;
    u32 selc : 3;
    u32 seld : 3;
    u32 swap : 2;
    u32 mode : 2;
} TEVAOpTableST1[5] = {
    { 193, 0, 0, 1, 0, 0, 7, 4, 0, 7, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 0, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 4, 0, 7, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 4, 0, 0 },
    { 193, 0, 0, 1, 0, 0, 7, 7, 7, 0, 0, 0 },
};

void GXSetTevOp(s32 id, s32 mode);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevColor(s32 id, GXColor color);
void GXSetTevColorS10(s32 id, GXColorS10 color);
void GXSetTevKColor(s32 id, GXColor color);
void GXSetTevKColorSel(s32 stage, s32 sel);
void GXSetTevKAlphaSel(s32 stage, s32 sel);
void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZTexture(s32 op, s32 fmt, u32 bias);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetNumTevStages(u8 nStages);

void GXSetTevOp(s32 id, s32 mode) {
    u32 *c;
    u32 *a;
    u32 tevReg;

    if (id == 0) {
        c = (u32 *)&TEVCOpTableST0[mode];
        a = (u32 *)&TEVAOpTableST0[mode];
    } else {
        c = (u32 *)&TEVCOpTableST1[mode];
        a = (u32 *)&TEVAOpTableST1[mode];
    }

    tevReg = gx->tevc[id];
    tevReg &= 0xFF000000;
    FAST_FLAG_SET(tevReg, *c, 0, 24);
    GX_WRITE_RAS_REG(tevReg);
    gx->tevc[id] = tevReg;

    tevReg = gx->teva[id];
    tevReg &= 0xFF00000F;
    FAST_FLAG_SET(tevReg, *a >> 4, 4, 20);
    GX_WRITE_RAS_REG(tevReg);
    gx->teva[id] = tevReg;

    gx->bpSentNot = 0;
}

void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 tevReg;

    tevReg = gx->tevc[stage];
    FAST_FLAG_SET(tevReg, a, 12, 4);
    FAST_FLAG_SET(tevReg, b, 8, 4);
    FAST_FLAG_SET(tevReg, c, 4, 4);
    FAST_FLAG_SET(tevReg, d, 0, 4);

    GX_WRITE_RAS_REG(tevReg);
    gx->tevc[stage] = tevReg;
    gx->bpSentNot = 0;
}

void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u32 tevReg;

    tevReg = gx->teva[stage];
    FAST_FLAG_SET(tevReg, a, 13, 3);
    FAST_FLAG_SET(tevReg, b, 10, 3);
    FAST_FLAG_SET(tevReg, c, 7, 3);
    FAST_FLAG_SET(tevReg, d, 4, 3);

    GX_WRITE_RAS_REG(tevReg);
    gx->teva[stage] = tevReg;
    gx->bpSentNot = 0;
}

void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 tevReg;

    tevReg = gx->tevc[stage];
    FAST_FLAG_SET(tevReg, op & 1, 18, 1);

    if (op <= 1) {
        FAST_FLAG_SET(tevReg, scale, 20, 2);
        FAST_FLAG_SET(tevReg, bias, 16, 2);
    } else {
        FAST_FLAG_SET(tevReg, (op >> 1) & 3, 20, 2);
        FAST_FLAG_SET(tevReg, 3, 16, 2);
    }

    FAST_FLAG_SET(tevReg, clamp & 0xFF, 19, 1);
    FAST_FLAG_SET(tevReg, out_reg, 22, 2);

    GX_WRITE_RAS_REG(tevReg);
    gx->tevc[stage] = tevReg;
    gx->bpSentNot = 0;
}

void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg) {
    u32 tevReg;

    tevReg = gx->teva[stage];
    FAST_FLAG_SET(tevReg, op & 1, 18, 1);

    if (op <= 1) {
        FAST_FLAG_SET(tevReg, scale, 20, 2);
        FAST_FLAG_SET(tevReg, bias, 16, 2);
    } else {
        FAST_FLAG_SET(tevReg, (op >> 1) & 3, 20, 2);
        FAST_FLAG_SET(tevReg, 3, 16, 2);
    }

    FAST_FLAG_SET(tevReg, clamp & 0xFF, 19, 1);
    FAST_FLAG_SET(tevReg, out_reg, 22, 2);

    GX_WRITE_RAS_REG(tevReg);
    gx->teva[stage] = tevReg;
    gx->bpSentNot = 0;
}

void GXSetTevColor(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;
    u32 c = *(u32 *)&color;

    regRA = (u32)(0xE0 + id * 2) << 24;
    FAST_FLAG_SET(regRA, c >> 24, 0, 8);
    FAST_FLAG_SET(regRA, c, 12, 8);

    regBG = (u32)(0xE1 + id * 2) << 24;
    FAST_FLAG_SET(regBG, c >> 8, 0, 8);
    FAST_FLAG_SET(regBG, c >> 16, 12, 8);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);

    gx->bpSentNot = 0;
}

void GXSetTevColorS10(s32 id, GXColorS10 color) {
    u32 regRA;
    u32 regBG;
    u32 rg = ((u32 *)&color)[0];
    u32 ba = ((u32 *)&color)[1];

    regRA = (u32)(0xE0 + id * 2) << 24;
    FAST_FLAG_SET(regRA, rg >> 16, 0, 11);
    FAST_FLAG_SET(regRA, ba, 12, 11);

    regBG = (u32)(0xE1 + id * 2) << 24;
    FAST_FLAG_SET(regBG, ba >> 16, 0, 11);
    FAST_FLAG_SET(regBG, rg, 12, 11);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);

    gx->bpSentNot = 0;
}

void GXSetTevKColor(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;
    u32 c = *(u32 *)&color;

    regRA = (u32)(0xE0 + id * 2) << 24;
    FAST_FLAG_SET(regRA, c >> 24, 0, 8);
    FAST_FLAG_SET(regRA, c, 12, 8);
    FAST_FLAG_SET(regRA, 8, 20, 4);

    regBG = (u32)(0xE1 + id * 2) << 24;
    FAST_FLAG_SET(regBG, c >> 8, 0, 8);
    FAST_FLAG_SET(regBG, c >> 16, 12, 8);
    FAST_FLAG_SET(regBG, 8, 20, 4);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);

    gx->bpSentNot = 0;
}

void GXSetTevKColorSel(s32 stage, s32 sel) {
    u32 *Kreg = &gx->tevKsel[stage >> 1];

    if (stage & 1) {
        FAST_FLAG_SET(*Kreg, sel, 14, 5);
    } else {
        FAST_FLAG_SET(*Kreg, sel, 4, 5);
    }

    GX_WRITE_RAS_REG(*Kreg);
    gx->bpSentNot = 0;
}

void GXSetTevKAlphaSel(s32 stage, s32 sel) {
    u32 *Kreg = &gx->tevKsel[stage >> 1];

    if (stage & 1) {
        FAST_FLAG_SET(*Kreg, sel, 19, 5);
    } else {
        FAST_FLAG_SET(*Kreg, sel, 9, 5);
    }

    GX_WRITE_RAS_REG(*Kreg);
    gx->bpSentNot = 0;
}

void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel) {
    FAST_FLAG_SET(gx->teva[stage], ras_sel, 0, 2);
    FAST_FLAG_SET(gx->teva[stage], tex_sel, 2, 2);

    GX_WRITE_RAS_REG(gx->teva[stage]);
    gx->bpSentNot = 0;
}

void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha) {
    u32 *Kreg = &gx->tevKsel[table * 2];

    FAST_FLAG_SET(*Kreg, red, 0, 2);
    FAST_FLAG_SET(*Kreg, green, 2, 2);
    GX_WRITE_RAS_REG(*Kreg);

    Kreg = &gx->tevKsel[table * 2 + 1];
    FAST_FLAG_SET(*Kreg, blue, 0, 2);
    FAST_FLAG_SET(*Kreg, alpha, 2, 2);
    GX_WRITE_RAS_REG(*Kreg);

    gx->bpSentNot = 0;
}

void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1) {
    u32 reg = 0xF3000000;

    FAST_FLAG_SET(reg, ref0, 0, 8);
    FAST_FLAG_SET(reg, ref1, 8, 8);
    FAST_FLAG_SET(reg, comp0, 16, 3);
    FAST_FLAG_SET(reg, comp1, 19, 3);
    FAST_FLAG_SET(reg, op, 22, 2);

    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetZTexture(s32 op, s32 fmt, u32 bias) {
    u32 zenv0;
    u32 zenv1;
    u32 type;

    zenv0 = 0;
    FAST_FLAG_SET(zenv0, bias, 0, 24);
    FAST_FLAG_SET(zenv0, 0xF4, 24, 8);

    zenv1 = 0;
    switch (fmt) {
        case 0x11:
            type = 0;
            break;
        case 0x13:
            type = 1;
            break;
        case 0x16:
            type = 2;
            break;
        default:
            type = 2;
            break;
    }

    FAST_FLAG_SET(zenv1, type, 0, 2);
    FAST_FLAG_SET(zenv1, op, 2, 2);
    FAST_FLAG_SET(zenv1, 0xF5, 24, 8);

    GX_WRITE_RAS_REG(zenv0);
    GX_WRITE_RAS_REG(zenv1);
    gx->bpSentNot = 0;
}

void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color) {
    static int c2r[] = { 0, 1, 0, 1, 0, 1, 7, 5, 6, 0 };

    u32 *ptref = &gx->tref[stage / 2];
    u32 tmap;
    u32 tcoord;

    gx->tMap[stage] = (u32)map;

    tmap = (u32)(map & ~0x100);
    tmap = (tmap >= 8) ? 0 : tmap;

    if (coord >= 8) {
        tcoord = 0;
        gx->tTexMapEnabled &= ~(1 << stage);
    } else {
        tcoord = (u32)coord;
        gx->tTexMapEnabled |= (1 << stage);
    }

    if (stage & 1) {
        FAST_FLAG_SET(*ptref, tmap, 12, 3);
        FAST_FLAG_SET(*ptref, tcoord, 15, 3);
        FAST_FLAG_SET(*ptref, (color == 0xFF) ? 7 : c2r[color], 19, 3);
        FAST_FLAG_SET(*ptref, (map != 0xFF) && !(map & 0x100), 18, 1);
    } else {
        FAST_FLAG_SET(*ptref, tmap, 0, 3);
        FAST_FLAG_SET(*ptref, tcoord, 3, 3);
        FAST_FLAG_SET(*ptref, (color == 0xFF) ? 7 : c2r[color], 7, 3);
        FAST_FLAG_SET(*ptref, (map != 0xFF) && !(map & 0x100), 6, 1);
    }

    GX_WRITE_RAS_REG(*ptref);
    gx->bpSentNot = 0;
    gx->dirtyState |= 1;
}

void GXSetNumTevStages(u8 nStages) {
    FAST_FLAG_SET(gx->genMode, nStages - 1, 10, 4);
    gx->dirtyState |= 4;
}
