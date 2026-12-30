#include <gx_internal.h>

void GXBegin(u32 type, u32 vtxfmt, u16 nverts);
void GXSetLineWidth(u8 width, s32 texOffsets);
void GXSetPointSize(u8 pointSize, s32 texOffsets);
void GXEnableTexOffsets(u32 coord, u8 line_enable, u8 point_enable);
void GXSetCullMode(s32 mode);
void GXGetCullMode(s32 *mode);
void GXSetCoPlanar(u8 enable);

static inline void __GXSetGenMode(void) {
    GX_WRITE_RAS_REG(gx->genMode);
    gx->bpSentNot = 0;
}

static inline void __GXSetAmbMat(u32 dirty) {
    if (dirty & 0x100) {
        GX_WRITE_XF_REG(0xA, gx->ambColor[0]);
    }
    if (dirty & 0x200) {
        GX_WRITE_XF_REG(0xB, gx->ambColor[1]);
    }
    if (dirty & 0x400) {
        GX_WRITE_XF_REG(0xC, gx->matColor[0]);
    }
    if (dirty & 0x800) {
        GX_WRITE_XF_REG(0xD, gx->matColor[1]);
    }
}

static inline void __GXSetLightChan(u32 dirty) {
    u32 addr = 0x100E;
    u32 i;

    if (dirty & 0x01000000) {
        u32 nChans = (gx->genMode >> 4) & 7;
        GX_WRITE_XF_REG(9, nChans);
    }

    dirty = (dirty & 0xF000) >> 12;
    i = 0;
    while (dirty != 0) {
        if (dirty & 1) {
            GX_WRITE_U8(0x10);
            GX_WRITE_U32(addr);
            GX_WRITE_U32(gx->chanCtrl[i]);
        }
        dirty >>= 1;
        i++;
        addr++;
    }
}

static inline void __GXSetTexGen(u32 dirty) {
    u32 addr = 0x1040;
    u32 i;

    if (dirty & 0x02000000) {
        u32 nTexGens = gx->genMode & 0xF;
        GX_WRITE_XF_REG(0x3F, nTexGens);
    }

    dirty = (dirty & 0x00FF0000) >> 16;
    i = 0;
    while (dirty != 0) {
        if (dirty & 1) {
            GX_WRITE_U8(0x10);
            GX_WRITE_U32(addr);
            GX_WRITE_U32(gx->texGen[i]);
            GX_WRITE_U8(0x10);
            GX_WRITE_U32(addr + 0x10);
            GX_WRITE_U32(gx->dualTexGen[i]);
        }
        dirty >>= 1;
        addr++;
        i++;
    }
}

void __GXSetDirtyState(void) {
    u32 dState = gx->dirtyState;

    if (dState & 1) {
        __GXSetSUTexRegs();
    }
    if (dState & 2) {
        __GXUpdateBPMask();
    }
    if (dState & 4) {
        __GXSetGenMode();
    }
    if (dState & 8) {
        __GXSetVCD();
    }
    if (dState & 0x10) {
        __GXSetVAT();
    }
    if (dState & 0x18) {
        __GXCalculateVLim();
    }

    dState &= ~0xFFU;
    if (dState != 0) {
        u32 dStateLocal;

        dStateLocal = dState & 0xF00;
        if (dStateLocal != 0) {
            __GXSetAmbMat(dStateLocal);
        }

        dStateLocal = dState & 0x0100F000;
        if (dStateLocal != 0) {
            __GXSetLightChan(dStateLocal);
        }

        dStateLocal = dState & 0x02FF0000;
        if (dStateLocal != 0) {
            __GXSetTexGen(dStateLocal);
        }

        if (dState & 0x04000000) {
            __GXSetMatrixIndex(0);
            __GXSetMatrixIndex(5);
        }
        if (dState & 0x10000000) {
            __GXSetViewport();
        }
        if (dState & 0x08000000) {
            __GXSetProjection();
        }

        gx->bpSentNot = 1;
    }

    gx->dirtyState = 0;
}

void GXBegin(u32 type, u32 vtxfmt, u16 nverts) {
    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    if (*(u32 *)&gx->vNumNot == 0) {
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

void __GXSendFlushPrim(void) {
    u32 i;
    u32 numD = (u32)(gx->vNum * gx->vLim);

    GX_WRITE_U8(0x98);
    GX_WRITE_U16(gx->vNum);
    for (i = 0; i < numD; i += 4) {
        GX_WRITE_U32(0);
    }
    gx->bpSentNot = 1;
}

void GXSetLineWidth(u8 width, s32 texOffsets) {
    FAST_FLAG_SET(gx->lpSize, width, 0, 8);
    FAST_FLAG_SET(gx->lpSize, texOffsets, 16, 3);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXSetPointSize(u8 pointSize, s32 texOffsets) {
    FAST_FLAG_SET(gx->lpSize, pointSize, 8, 8);
    FAST_FLAG_SET(gx->lpSize, texOffsets, 19, 3);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXEnableTexOffsets(u32 coord, u8 line_enable, u8 point_enable) {
    FAST_FLAG_SET(gx->suTs0[coord], line_enable, 18, 1);
    FAST_FLAG_SET(gx->suTs0[coord], point_enable, 19, 1);
    GX_WRITE_RAS_REG(gx->suTs0[coord]);
    gx->bpSentNot = 0;
}

void GXSetCullMode(s32 mode) {
    s32 hwMode = mode;
    switch (mode) {
        case 1:
        case 2:
        default:
            break;
    }
    {
        u32 cm = (u32)hwMode;
        u32 m = ((cm >> 1) & 1);
        m = (u32)__rlwimi((int)m, (int)cm, 1, 30, 30);
        FAST_FLAG_SET(gx->genMode, m, 14, 2);
    }
    gx->dirtyState |= 4;
}

void GXGetCullMode(s32 *mode) {
    s32 hwMode = (s32)((gx->genMode >> 14) & 3);
    *mode = ((hwMode & 2) >> 1) | ((hwMode & 1) << 1);
}

void GXSetCoPlanar(u8 enable) {
    FAST_FLAG_SET(gx->genMode, enable, 19, 1);
    GX_WRITE_RAS_REG(0xFE080000);
    GX_WRITE_RAS_REG(gx->genMode);
}
