#include <gx_internal.h>

void GXAdjustForOverscan(const GXRenderModeObj *rmin, GXRenderModeObj *rmout, u16 hor, u16 ver);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap);
void GXSetDispCopyFrame2Field(s32 mode);
void GXSetCopyClamp(s32 clamp);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
u32 GXSetDispCopyYScale(f32 vscale);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]);
void GXSetDispCopyGamma(s32 gamma);
void GXCopyDisp(void *dest, u8 clear);
void GXCopyTex(void *dest, u8 clear);
void GXClearBoundingBox(void);
void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom);

static u32 __GXGetNumXfbLines(u32 efbHeight, u32 yScale) {
    u32 count = (((u32)(efbHeight - 1) << 8) / yScale) + 1;
    u32 realHt = efbHeight;
    if (yScale > 0x80 && yScale < 0x100) {
        while ((yScale & 1) == 0) {
            yScale >>= 1;
        }
        if ((realHt % yScale) == 0) {
            count++;
        }
    }
    if (count > 0x400) {
        count = 0x400;
    }
    return count;
}

void GXAdjustForOverscan(const GXRenderModeObj *rmin, GXRenderModeObj *rmout, u16 hor, u16 ver) {
    u16 hor2 = (u16)(hor * 2);
    u16 ver2 = (u16)(ver * 2);
    u32 reg;

    if (rmin != rmout) {
        *rmout = *rmin;
    }

    rmout->fbWidth = (u16)(rmin->fbWidth - hor2);
    reg = rmin->viTVmode & 3;
    rmout->efbHeight = (u16)(rmin->efbHeight - (u32)(ver2 * rmin->efbHeight) / rmin->xfbHeight);
    if (rmin->xFBmode == 0 && reg == 0) {
        rmout->xfbHeight = (u16)(rmin->xfbHeight - (ver2 >> 1));
    } else {
        rmout->xfbHeight = (u16)(rmin->xfbHeight - ver2);
    }

    rmout->viWidth = (u16)(rmin->viWidth - hor2);
    if (reg == 1) {
        rmout->viHeight = (u16)(rmin->viHeight - ver2 * 2);
    } else {
        rmout->viHeight = (u16)(rmin->viHeight - ver2);
    }

    rmout->viXOrigin = (u16)(rmin->viXOrigin + hor);
    rmout->viYOrigin = (u16)(rmin->viYOrigin + ver);
}

void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    u32 reg = 0;
    FAST_FLAG_SET(reg, left, 0, 10);
    FAST_FLAG_SET(reg, top, 10, 10);
    FAST_FLAG_SET(reg, 0x49, 24, 8);
    gx->cpDispSrc = reg;

    reg = 0;
    FAST_FLAG_SET(reg, wd - 1, 0, 10);
    FAST_FLAG_SET(reg, ht - 1, 10, 10);
    FAST_FLAG_SET(reg, 0x4A, 24, 8);
    gx->cpDispSize = reg;
}

void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    u32 reg = 0;
    FAST_FLAG_SET(reg, left, 0, 10);
    FAST_FLAG_SET(reg, top, 10, 10);
    FAST_FLAG_SET(reg, 0x49, 24, 8);
    gx->cpTexSrc = reg;

    reg = 0;
    FAST_FLAG_SET(reg, wd - 1, 0, 10);
    FAST_FLAG_SET(reg, ht - 1, 10, 10);
    FAST_FLAG_SET(reg, 0x4A, 24, 8);
    gx->cpTexSize = reg;
}

void GXSetDispCopyDst(u16 wd, u16 ht) {
    u16 stride = (u16)(wd * 2);
    (void)ht;
    gx->cpDispStride = 0;
    FAST_FLAG_SET(gx->cpDispStride, (s32)stride >> 5, 0, 10);
    FAST_FLAG_SET(gx->cpDispStride, 0x4D, 24, 8);
}

void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap) {
    u32 rowTiles, colTiles, cmpTiles;
    u32 peTexFmt = (u32)fmt & 0xF;
    u32 peTexFmtH;

    gx->cpTexZ = 0;
    if (fmt == 0x13) {
        peTexFmt = 0xB;
    }

    switch (fmt) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 0x26:
            FAST_FLAG_SET(gx->cpTex, 3, 15, 2);
            break;
        default:
            FAST_FLAG_SET(gx->cpTex, 2, 15, 2);
            break;
    }

    gx->cpTexZ = (u8)((fmt & 0x10) == 0x10);
    peTexFmtH = (peTexFmt >> 3) & 1;
    FAST_FLAG_SET(gx->cpTex, peTexFmtH, 3, 1);

    __GetImageTileCount(fmt, wd, ht, &rowTiles, &colTiles, &cmpTiles);

    gx->cpTexStride = 0;
    FAST_FLAG_SET(gx->cpTexStride, rowTiles * cmpTiles, 0, 10);
    FAST_FLAG_SET(gx->cpTexStride, 0x4D, 24, 8);

    FAST_FLAG_SET(gx->cpTex, mipmap, 9, 1);
    FAST_FLAG_SET(gx->cpTex, peTexFmt, 4, 3);
}

void GXSetDispCopyFrame2Field(s32 mode) {
    FAST_FLAG_SET(gx->cpDisp, mode, 12, 2);
    FAST_FLAG_SET(gx->cpTex, 0, 12, 2);
}

void GXSetCopyClamp(s32 clamp) {
    u8 clmpT = (u8)(clamp & 1);
    u8 clmpB = (u8)((clamp & 2) == 2);
    FAST_FLAG_SET(gx->cpDisp, clmpT, 0, 1);
    FAST_FLAG_SET(gx->cpDisp, clmpB, 1, 1);
    FAST_FLAG_SET(gx->cpTex, clmpT, 0, 1);
    FAST_FLAG_SET(gx->cpTex, clmpB, 1, 1);
}

f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight) {
    f32 fScale = (f32)xfbHeight / (f32)efbHeight;
    u32 iScale = (u32)(256.0f / fScale) & 0x1FF;
    u32 realHt = __GXGetNumXfbLines(efbHeight, iScale);
    u32 tgtHt = xfbHeight;
    f32 yScale;

    while (realHt > xfbHeight) {
        tgtHt--;
        fScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / fScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    yScale = fScale;
    while (realHt < xfbHeight) {
        yScale = fScale;
        tgtHt++;
        fScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / fScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    return yScale;
}

u32 GXSetDispCopyYScale(f32 vscale) {
    u32 scale = (u32)(256.0f / vscale) & 0x1FF;
    u32 reg = 0;
    u8 enable;
    u32 ht;

    FAST_FLAG_SET(reg, scale, 0, 9);
    FAST_FLAG_SET(reg, 0x4E, 24, 8);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;

    enable = (u8)(scale != 0x100);
    FAST_FLAG_SET(gx->cpDisp, enable, 10, 1);
    ht = ((gx->cpDispSize >> 10) & 0x3FF) + 1;
    return __GXGetNumXfbLines(ht, scale);
}

void GXSetCopyClear(GXColor clear_clr, u32 clear_z) {
    u32 reg;

    reg = 0;
    FAST_FLAG_SET(reg, clear_clr.r, 0, 8);
    FAST_FLAG_SET(reg, clear_clr.a, 8, 8);
    FAST_FLAG_SET(reg, 0x4F, 24, 8);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    FAST_FLAG_SET(reg, clear_clr.b, 0, 8);
    FAST_FLAG_SET(reg, clear_clr.g, 8, 8);
    FAST_FLAG_SET(reg, 0x50, 24, 8);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    FAST_FLAG_SET(reg, clear_z, 0, 24);
    FAST_FLAG_SET(reg, 0x51, 24, 8);
    GX_WRITE_RAS_REG(reg);

    gx->bpSentNot = 0;
}

void GXSetCopyFilter(u8 aa, const u8 sample_pattern[12][2], u8 vf, const u8 vfilter[7]) {
    u32 msLoc[4];
    u32 coeff0, coeff1;

    if (aa) {
        msLoc[0] = 0;
        FAST_FLAG_SET(msLoc[0], sample_pattern[0][0], 0, 4);
        FAST_FLAG_SET(msLoc[0], sample_pattern[0][1], 4, 4);
        FAST_FLAG_SET(msLoc[0], sample_pattern[1][0], 8, 4);
        FAST_FLAG_SET(msLoc[0], sample_pattern[1][1], 12, 4);
        FAST_FLAG_SET(msLoc[0], sample_pattern[2][0], 16, 4);
        FAST_FLAG_SET(msLoc[0], sample_pattern[2][1], 20, 4);
        FAST_FLAG_SET(msLoc[0], 1, 24, 8);

        msLoc[1] = 0;
        FAST_FLAG_SET(msLoc[1], sample_pattern[3][0], 0, 4);
        FAST_FLAG_SET(msLoc[1], sample_pattern[3][1], 4, 4);
        FAST_FLAG_SET(msLoc[1], sample_pattern[4][0], 8, 4);
        FAST_FLAG_SET(msLoc[1], sample_pattern[4][1], 12, 4);
        FAST_FLAG_SET(msLoc[1], sample_pattern[5][0], 16, 4);
        FAST_FLAG_SET(msLoc[1], sample_pattern[5][1], 20, 4);
        FAST_FLAG_SET(msLoc[1], 2, 24, 8);

        msLoc[2] = 0;
        FAST_FLAG_SET(msLoc[2], sample_pattern[6][0], 0, 4);
        FAST_FLAG_SET(msLoc[2], sample_pattern[6][1], 4, 4);
        FAST_FLAG_SET(msLoc[2], sample_pattern[7][0], 8, 4);
        FAST_FLAG_SET(msLoc[2], sample_pattern[7][1], 12, 4);
        FAST_FLAG_SET(msLoc[2], sample_pattern[8][0], 16, 4);
        FAST_FLAG_SET(msLoc[2], sample_pattern[8][1], 20, 4);
        FAST_FLAG_SET(msLoc[2], 3, 24, 8);

        msLoc[3] = 0;
        FAST_FLAG_SET(msLoc[3], sample_pattern[9][0], 0, 4);
        FAST_FLAG_SET(msLoc[3], sample_pattern[9][1], 4, 4);
        FAST_FLAG_SET(msLoc[3], sample_pattern[10][0], 8, 4);
        FAST_FLAG_SET(msLoc[3], sample_pattern[10][1], 12, 4);
        FAST_FLAG_SET(msLoc[3], sample_pattern[11][0], 16, 4);
        FAST_FLAG_SET(msLoc[3], sample_pattern[11][1], 20, 4);
        FAST_FLAG_SET(msLoc[3], 4, 24, 8);
    } else {
        msLoc[0] = 0x01666666;
        msLoc[1] = 0x02666666;
        msLoc[2] = 0x03666666;
        msLoc[3] = 0x04666666;
    }

    GX_WRITE_RAS_REG(msLoc[0]);
    GX_WRITE_RAS_REG(msLoc[1]);
    GX_WRITE_RAS_REG(msLoc[2]);
    GX_WRITE_RAS_REG(msLoc[3]);

    coeff0 = 0;
    FAST_FLAG_SET(coeff0, 0x53, 24, 8);
    coeff1 = 0;
    FAST_FLAG_SET(coeff1, 0x54, 24, 8);

    if (vf) {
        FAST_FLAG_SET(coeff0, vfilter[0], 0, 6);
        FAST_FLAG_SET(coeff0, vfilter[1], 6, 6);
        FAST_FLAG_SET(coeff0, vfilter[2], 12, 6);
        FAST_FLAG_SET(coeff0, vfilter[3], 18, 6);
        FAST_FLAG_SET(coeff1, vfilter[4], 0, 6);
        FAST_FLAG_SET(coeff1, vfilter[5], 6, 6);
        FAST_FLAG_SET(coeff1, vfilter[6], 12, 6);
    } else {
        FAST_FLAG_SET(coeff0, 0, 0, 6);
        FAST_FLAG_SET(coeff0, 0, 6, 6);
        FAST_FLAG_SET(coeff0, 21, 12, 6);
        FAST_FLAG_SET(coeff0, 22, 18, 6);
        FAST_FLAG_SET(coeff1, 21, 0, 6);
        FAST_FLAG_SET(coeff1, 0, 6, 6);
        FAST_FLAG_SET(coeff1, 0, 12, 6);
    }

    GX_WRITE_RAS_REG(coeff0);
    GX_WRITE_RAS_REG(coeff1);
    gx->bpSentNot = 0;
}

void GXSetDispCopyGamma(s32 gamma) {
    FAST_FLAG_SET(gx->cpDisp, gamma, 7, 2);
}

void GXCopyDisp(void *dest, u8 clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    u8 changePeCtrl;

    if (clear) {
        reg = gx->zmode;
        FAST_FLAG_SET(reg, 1, 0, 1);
        FAST_FLAG_SET(reg, 7, 1, 3);
        GX_WRITE_RAS_REG(reg);

        reg = gx->cmode0;
        FAST_FLAG_SET(reg, 0, 0, 1);
        FAST_FLAG_SET(reg, 0, 1, 1);
        GX_WRITE_RAS_REG(reg);
    }

    changePeCtrl = 0;
    if (clear || (gx->peCtrl & 7) == 3) {
        if (((gx->peCtrl >> 6) & 1) == 1) {
            changePeCtrl = 1;
            tempPeCtrl = gx->peCtrl;
            FAST_FLAG_SET(tempPeCtrl, 0, 6, 1);
            GX_WRITE_RAS_REG(tempPeCtrl);
        }
    }

    GX_WRITE_RAS_REG(gx->cpDispSrc);
    GX_WRITE_RAS_REG(gx->cpDispSize);
    GX_WRITE_RAS_REG(gx->cpDispStride);

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    FAST_FLAG_SET(reg, phyAddr >> 5, 0, 24);
    FAST_FLAG_SET(reg, 0x4B, 24, 8);
    GX_WRITE_RAS_REG(reg);

    FAST_FLAG_SET(gx->cpDisp, clear, 11, 1);
    FAST_FLAG_SET(gx->cpDisp, 1, 14, 1);
    FAST_FLAG_SET(gx->cpDisp, 0x52, 24, 8);
    GX_WRITE_RAS_REG(gx->cpDisp);

    if (clear) {
        GX_WRITE_RAS_REG(gx->zmode);
        GX_WRITE_RAS_REG(gx->cmode0);
    }
    if (changePeCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
    }
    gx->bpSentNot = 0;
}

void GXCopyTex(void *dest, u8 clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    u8 changePeCtrl;

    if (clear) {
        reg = gx->zmode;
        FAST_FLAG_SET(reg, 1, 0, 1);
        FAST_FLAG_SET(reg, 7, 1, 3);
        GX_WRITE_RAS_REG(reg);

        reg = gx->cmode0;
        FAST_FLAG_SET(reg, 0, 0, 1);
        FAST_FLAG_SET(reg, 0, 1, 1);
        GX_WRITE_RAS_REG(reg);
    }

    changePeCtrl = 0;
    tempPeCtrl = gx->peCtrl;
    if (gx->cpTexZ && (tempPeCtrl & 7) != 3) {
        changePeCtrl = 1;
        FAST_FLAG_SET(tempPeCtrl, 3, 0, 3);
    }

    if (clear || (tempPeCtrl & 7) == 3) {
        if (((tempPeCtrl >> 6) & 1) == 1) {
            changePeCtrl = 1;
            FAST_FLAG_SET(tempPeCtrl, 0, 6, 1);
        }
    }

    if (changePeCtrl) {
        GX_WRITE_RAS_REG(tempPeCtrl);
    }

    GX_WRITE_RAS_REG(gx->cpTexSrc);
    GX_WRITE_RAS_REG(gx->cpTexSize);
    GX_WRITE_RAS_REG(gx->cpTexStride);

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    FAST_FLAG_SET(reg, phyAddr >> 5, 0, 24);
    FAST_FLAG_SET(reg, 0x4B, 24, 8);
    GX_WRITE_RAS_REG(reg);

    FAST_FLAG_SET(gx->cpTex, clear, 11, 1);
    FAST_FLAG_SET(gx->cpTex, 0, 14, 1);
    FAST_FLAG_SET(gx->cpTex, 0x52, 24, 8);
    GX_WRITE_RAS_REG(gx->cpTex);

    if (clear) {
        GX_WRITE_RAS_REG(gx->zmode);
        GX_WRITE_RAS_REG(gx->cmode0);
    }
    if (changePeCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
    }
    gx->bpSentNot = 0;
}

void GXClearBoundingBox(void) {
    GX_WRITE_RAS_REG(0x550003FF);
    GX_WRITE_RAS_REG(0x560003FF);
    gx->bpSentNot = 0;
}

void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom) {
    *left = __peReg[8];
    *top = __peReg[10];
    *right = __peReg[9];
    *bottom = __peReg[11];
}
