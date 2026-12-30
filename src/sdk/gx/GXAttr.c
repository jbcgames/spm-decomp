#include <gx_internal.h>

#define SETVCDATTR(attr, type)                                   \
    do {                                                         \
        switch (attr) {                                          \
            case 0:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 0, 1);            \
                break;                                           \
            case 1:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 1, 1);            \
                break;                                           \
            case 2:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 2, 1);            \
                break;                                           \
            case 3:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 3, 1);            \
                break;                                           \
            case 4:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 4, 1);            \
                break;                                           \
            case 5:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 5, 1);            \
                break;                                           \
            case 6:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 6, 1);            \
                break;                                           \
            case 7:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 7, 1);            \
                break;                                           \
            case 8:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 8, 1);            \
                break;                                           \
            case 9:                                              \
                FAST_FLAG_SET(gx->vcdLo, type, 9, 2);            \
                break;                                           \
            case 10:                                             \
                if (type != 0) {                                 \
                    gx->hasNrms = 1;                             \
                    gx->hasBiNrms = 0;                           \
                    gx->nrmType = (u32)type;                     \
                } else {                                         \
                    gx->hasNrms = 0;                             \
                }                                                \
                break;                                           \
            case 25:                                             \
                if (type != 0) {                                 \
                    gx->hasBiNrms = 1;                           \
                    gx->hasNrms = 0;                             \
                    gx->nrmType = (u32)type;                     \
                } else {                                         \
                    gx->hasBiNrms = 0;                           \
                }                                                \
                break;                                           \
            case 11:                                             \
                FAST_FLAG_SET(gx->vcdLo, type, 13, 2);           \
                break;                                           \
            case 12:                                             \
                FAST_FLAG_SET(gx->vcdLo, type, 15, 2);           \
                break;                                           \
            case 13:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 0, 2);            \
                break;                                           \
            case 14:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 2, 2);            \
                break;                                           \
            case 15:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 4, 2);            \
                break;                                           \
            case 16:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 6, 2);            \
                break;                                           \
            case 17:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 8, 2);            \
                break;                                           \
            case 18:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 10, 2);           \
                break;                                           \
            case 19:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 12, 2);           \
                break;                                           \
            case 20:                                             \
                FAST_FLAG_SET(gx->vcdHi, type, 14, 2);           \
                break;                                           \
            default:                                             \
                break;                                           \
        }                                                        \
    } while (0)

#define SETVAT(va, vb, vc, attr, cnt, type, shft)                \
    do {                                                         \
        switch (attr) {                                          \
            case 9:                                              \
                FAST_FLAG_SET(*(va), cnt, 0, 1);                 \
                FAST_FLAG_SET(*(va), type, 1, 3);                \
                FAST_FLAG_SET(*(va), shft, 4, 5);                \
                break;                                           \
            case 10:                                             \
            case 25:                                             \
                FAST_FLAG_SET(*(va), type, 10, 3);               \
                if (cnt == 2) {                                  \
                    FAST_FLAG_SET(*(va), 1, 9, 1);               \
                    FAST_FLAG_SET(*(va), 1, 31, 1);              \
                } else {                                         \
                    FAST_FLAG_SET(*(va), cnt, 9, 1);             \
                    FAST_FLAG_SET(*(va), 0, 31, 1);              \
                }                                                \
                break;                                           \
            case 11:                                             \
                FAST_FLAG_SET(*(va), cnt, 13, 1);                \
                FAST_FLAG_SET(*(va), type, 14, 3);               \
                break;                                           \
            case 12:                                             \
                FAST_FLAG_SET(*(va), cnt, 17, 1);                \
                FAST_FLAG_SET(*(va), type, 18, 3);               \
                break;                                           \
            case 13:                                             \
                FAST_FLAG_SET(*(va), cnt, 21, 1);                \
                FAST_FLAG_SET(*(va), type, 22, 3);               \
                FAST_FLAG_SET(*(va), shft, 25, 5);               \
                break;                                           \
            case 14:                                             \
                FAST_FLAG_SET(*(vb), cnt, 0, 1);                 \
                FAST_FLAG_SET(*(vb), type, 1, 3);                \
                FAST_FLAG_SET(*(vb), shft, 4, 5);                \
                break;                                           \
            case 15:                                             \
                FAST_FLAG_SET(*(vb), cnt, 9, 1);                 \
                FAST_FLAG_SET(*(vb), type, 10, 3);               \
                FAST_FLAG_SET(*(vb), shft, 13, 5);               \
                break;                                           \
            case 16:                                             \
                FAST_FLAG_SET(*(vb), cnt, 18, 1);                \
                FAST_FLAG_SET(*(vb), type, 19, 3);               \
                FAST_FLAG_SET(*(vb), shft, 22, 5);               \
                break;                                           \
            case 17:                                             \
                FAST_FLAG_SET(*(vb), cnt, 27, 1);                \
                FAST_FLAG_SET(*(vb), type, 28, 3);               \
                FAST_FLAG_SET(*(vc), shft, 0, 5);                \
                break;                                           \
            case 18:                                             \
                FAST_FLAG_SET(*(vc), cnt, 5, 1);                 \
                FAST_FLAG_SET(*(vc), type, 6, 3);                \
                FAST_FLAG_SET(*(vc), shft, 9, 5);                \
                break;                                           \
            case 19:                                             \
                FAST_FLAG_SET(*(vc), cnt, 14, 1);                \
                FAST_FLAG_SET(*(vc), type, 15, 3);               \
                FAST_FLAG_SET(*(vc), shft, 18, 5);               \
                break;                                           \
            case 20:                                             \
                FAST_FLAG_SET(*(vc), cnt, 23, 1);                \
                FAST_FLAG_SET(*(vc), type, 24, 3);               \
                FAST_FLAG_SET(*(vc), shft, 27, 5);               \
                break;                                           \
            default:                                             \
                break;                                           \
        }                                                        \
    } while (0)

#define GET_REG_FIELD(reg, size, shift) (((u32)(reg) >> (shift)) & ((1U << (size)) - 1))

/* Forward prototypes */
void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxDescv(const GXVtxDescList *attrPtr);
void __GXSetVCD(void);
void __GXCalculateVLim(void);
void GXGetVtxDesc(s32 attr, s32 *type);
void GXGetVtxDescv(GXVtxDescList *vcd);
void GXClearVtxDesc(void);
void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
void GXSetVtxAttrFmtv(s32 vtxfmt, const GXVtxAttrFmtList *list);
void __GXSetVAT(void);
void GXGetVtxAttrFmt(s32 fmt, s32 attr, s32 *cnt, s32 *type, u8 *frac);
void GXGetVtxAttrFmtv(s32 fmt, GXVtxAttrFmtList *vat);
void GXSetArray(s32 attr, const void *base_ptr, u8 stride);
void GXInvalidateVtxCache(void);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
void GXSetNumTexGens(u8 nTexGens);

void GXSetVtxDesc(s32 attr, s32 type) {
    SETVCDATTR(attr, type);
    if (gx->hasNrms || gx->hasBiNrms) {
        FAST_FLAG_SET(gx->vcdLo, gx->nrmType, 11, 2);
    } else {
        FAST_FLAG_SET(gx->vcdLo, 0, 11, 2);
    }
    gx->dirtyState |= 8;
}

void GXSetVtxDescv(const GXVtxDescList *attrPtr) {
    while (attrPtr->attr != 0xFF) {
        SETVCDATTR(attrPtr->attr, attrPtr->type);
        attrPtr++;
    }
    if (gx->hasNrms || gx->hasBiNrms) {
        FAST_FLAG_SET(gx->vcdLo, gx->nrmType, 11, 2);
    } else {
        FAST_FLAG_SET(gx->vcdLo, 0, 11, 2);
    }
    gx->dirtyState |= 8;
}

void __GXSetVCD(void) {
    u32 nrms;
    u32 cols;
    u32 texs;
    u32 reg;

    GX_WRITE_U8(8);
    GX_WRITE_U8(0x50);
    GX_WRITE_U32(gx->vcdLo);

    GX_WRITE_U8(8);
    GX_WRITE_U8(0x60);
    GX_WRITE_U32(gx->vcdHi);

    if (gx->hasBiNrms) {
        nrms = 2;
    } else {
        nrms = gx->hasNrms ? 1U : 0U;
    }

    cols = (u32)((33 - __cntlzw((gx->vcdLo >> 13) & 0xF)) >> 1);
    texs = (u32)((33 - __cntlzw(gx->vcdHi & 0xFFFF)) >> 1);
    reg = (texs << 4) | (nrms << 2) | cols;

    GX_WRITE_XF_REG(0x0008, reg);
    gx->bpSentNot = 1;
}

void __GXCalculateVLim(void) {
    static u8 tbl1[] = { 0, 4, 1, 2 };
    static u8 tbl2[] = { 0, 8, 1, 2 };
    static u8 tbl3[] = { 0, 12, 1, 2 };

    u32 vlm;
    u32 b;
    u32 vl;
    u32 vh;
    u32 va;

    if (gx->vNum != 0) {
        vl = gx->vcdLo;
        vh = gx->vcdHi;
        va = gx->vatA[0];

        vlm = GET_REG_FIELD(vl, 1, 0);
        vlm += GET_REG_FIELD(vl, 1, 1);
        vlm += GET_REG_FIELD(vl, 1, 2);
        vlm += GET_REG_FIELD(vl, 1, 3);
        vlm += GET_REG_FIELD(vl, 1, 4);
        vlm += GET_REG_FIELD(vl, 1, 5);
        vlm += GET_REG_FIELD(vl, 1, 6);
        vlm += GET_REG_FIELD(vl, 1, 7);
        vlm += GET_REG_FIELD(vl, 1, 8);
        vlm += tbl3[GET_REG_FIELD(vl, 2, 9)];

        b = (GET_REG_FIELD(va, 1, 9) == 1) ? 3U : 1U;
        vlm += tbl3[GET_REG_FIELD(vl, 2, 11)] * b;
        vlm += tbl1[GET_REG_FIELD(vl, 2, 13)];
        vlm += tbl1[GET_REG_FIELD(vl, 2, 15)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 0)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 2)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 4)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 6)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 8)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 10)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 12)];
        vlm += tbl2[GET_REG_FIELD(vh, 2, 14)];

        gx->vLim = (u16)vlm;
    }
}

void GXGetVtxDesc(s32 attr, s32 *type) {
    u32 cpType;

    switch (attr) {
        case 0:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 0);
            break;
        case 1:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 1);
            break;
        case 2:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 2);
            break;
        case 3:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 3);
            break;
        case 4:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 4);
            break;
        case 5:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 5);
            break;
        case 6:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 6);
            break;
        case 7:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 7);
            break;
        case 8:
            cpType = GET_REG_FIELD(gx->vcdLo, 1, 8);
            break;
        case 9:
            cpType = GET_REG_FIELD(gx->vcdLo, 2, 9);
            break;
        case 10:
            cpType = gx->hasNrms ? GET_REG_FIELD(gx->vcdLo, 2, 11) : 0;
            break;
        case 25:
            cpType = gx->hasBiNrms ? GET_REG_FIELD(gx->vcdLo, 2, 11) : 0;
            break;
        case 11:
            cpType = GET_REG_FIELD(gx->vcdLo, 2, 13);
            break;
        case 12:
            cpType = GET_REG_FIELD(gx->vcdLo, 2, 15);
            break;
        case 13:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 0);
            break;
        case 14:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 2);
            break;
        case 15:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 4);
            break;
        case 16:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 6);
            break;
        case 17:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 8);
            break;
        case 18:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 10);
            break;
        case 19:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 12);
            break;
        case 20:
            cpType = GET_REG_FIELD(gx->vcdHi, 2, 14);
            break;
        default:
            cpType = 0;
            break;
    }

    *type = (s32)cpType;
}

void GXGetVtxDescv(GXVtxDescList *vcd) {
    s32 attr;

    for (attr = 0; attr <= 20; attr++) {
        vcd[attr].attr = attr;
        GXGetVtxDesc(attr, &vcd[attr].type);
    }

    vcd[attr].attr = 25;
    GXGetVtxDesc(25, &vcd[attr].type);

    attr++;
    vcd[attr].attr = 0xFF;
}

void GXClearVtxDesc(void) {
    gx->vcdLo = 0;
    FAST_FLAG_SET(gx->vcdLo, 1, 9, 2);
    gx->vcdHi = 0;
    gx->hasNrms = 0;
    gx->hasBiNrms = 0;
    gx->dirtyState |= 8;
}

void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac) {
    u32 *va = &gx->vatA[vtxfmt];
    u32 *vb = &gx->vatB[vtxfmt];
    u32 *vc = &gx->vatC[vtxfmt];

    SETVAT(va, vb, vc, attr, cnt, type, frac);

    gx->dirtyState |= 0x10;
    gx->dirtyVAT |= (u8)(1 << (u8)vtxfmt);
}

void GXSetVtxAttrFmtv(s32 vtxfmt, const GXVtxAttrFmtList *list) {
    u32 *va = &gx->vatA[vtxfmt];
    u32 *vb = &gx->vatB[vtxfmt];
    u32 *vc = &gx->vatC[vtxfmt];

    while (list->attr != 0xFF) {
        SETVAT(va, vb, vc, list->attr, list->cnt, list->type, list->frac);
        list++;
    }

    gx->dirtyState |= 0x10;
    gx->dirtyVAT |= (u8)(1 << (u8)vtxfmt);
}

void __GXSetVAT(void) {
    s32 i;
    u32 dirty = gx->dirtyVAT;

    i = 0;
    do {
        if (dirty & 1) {
            GX_WRITE_U8(8);
            GX_WRITE_U8(0x70 | i);
            GX_WRITE_U32(gx->vatA[i]);

            GX_WRITE_U8(8);
            GX_WRITE_U8(0x80 | i);
            GX_WRITE_U32(gx->vatB[i]);

            GX_WRITE_U8(8);
            GX_WRITE_U8(0x90 | i);
            GX_WRITE_U32(gx->vatC[i]);
        }
        dirty >>= 1;
        i++;
    } while (dirty != 0);

    GX_WRITE_U8(0);
    gx->dirtyVAT = 0;
}

static u8 GetFracForNrm(s32 type) {
    u8 frac;

    switch (type) {
        case 1:
            frac = 6;
            break;
        case 3:
            frac = 14;
            break;
        default:
        case 2:
            frac = 0;
            break;
    }

    return frac;
}

void GXGetVtxAttrFmt(s32 fmt, s32 attr, s32 *cnt, s32 *type, u8 *frac) {
    u32 *va = &gx->vatA[fmt];
    u32 *vb = &gx->vatB[fmt];
    u32 *vc = &gx->vatC[fmt];

    switch (attr) {
        case 9:
            *cnt = (s32)GET_REG_FIELD(*va, 1, 0);
            *type = (s32)GET_REG_FIELD(*va, 3, 1);
            *frac = (u8)GET_REG_FIELD(*va, 5, 4);
            break;
        case 10:
        case 25:
            *cnt = (s32)GET_REG_FIELD(*va, 1, 9);
            if (*cnt == 1 && GET_REG_FIELD(*va, 1, 31) != 0) {
                *cnt = 2;
            }
            *type = (s32)GET_REG_FIELD(*va, 3, 10);
            *frac = GetFracForNrm(*type);
            break;
        case 11:
            *cnt = (s32)GET_REG_FIELD(*va, 1, 13);
            *type = (s32)GET_REG_FIELD(*va, 3, 14);
            *frac = 0;
            break;
        case 12:
            *cnt = (s32)GET_REG_FIELD(*va, 1, 17);
            *type = (s32)GET_REG_FIELD(*va, 3, 18);
            *frac = 0;
            break;
        case 13:
            *cnt = (s32)GET_REG_FIELD(*va, 1, 21);
            *type = (s32)GET_REG_FIELD(*va, 3, 22);
            *frac = (u8)GET_REG_FIELD(*va, 5, 25);
            break;
        case 14:
            *cnt = (s32)GET_REG_FIELD(*vb, 1, 0);
            *type = (s32)GET_REG_FIELD(*vb, 3, 1);
            *frac = (u8)GET_REG_FIELD(*vb, 5, 4);
            break;
        case 15:
            *cnt = (s32)GET_REG_FIELD(*vb, 1, 9);
            *type = (s32)GET_REG_FIELD(*vb, 3, 10);
            *frac = (u8)GET_REG_FIELD(*vb, 5, 13);
            break;
        case 16:
            *cnt = (s32)GET_REG_FIELD(*vb, 1, 18);
            *type = (s32)GET_REG_FIELD(*vb, 3, 19);
            *frac = (u8)GET_REG_FIELD(*vb, 5, 22);
            break;
        case 17:
            *cnt = (s32)GET_REG_FIELD(*vb, 1, 27);
            *type = (s32)GET_REG_FIELD(*vb, 3, 28);
            *frac = (u8)GET_REG_FIELD(*vc, 5, 0);
            break;
        case 18:
            *cnt = (s32)GET_REG_FIELD(*vc, 1, 5);
            *type = (s32)GET_REG_FIELD(*vc, 3, 6);
            *frac = (u8)GET_REG_FIELD(*vc, 5, 9);
            break;
        case 19:
            *cnt = (s32)GET_REG_FIELD(*vc, 1, 14);
            *type = (s32)GET_REG_FIELD(*vc, 3, 15);
            *frac = (u8)GET_REG_FIELD(*vc, 5, 18);
            break;
        case 20:
            *cnt = (s32)GET_REG_FIELD(*vc, 1, 23);
            *type = (s32)GET_REG_FIELD(*vc, 3, 24);
            *frac = (u8)GET_REG_FIELD(*vc, 5, 27);
            break;
        default:
            *cnt = 1;
            *type = 0;
            *frac = 0;
            break;
    }
}

void GXGetVtxAttrFmtv(s32 fmt, GXVtxAttrFmtList *vat) {
    s32 attr;

    for (attr = 9; attr <= 20; attr++) {
        vat->attr = attr;
        GXGetVtxAttrFmt(fmt, attr, &vat->cnt, &vat->type, &vat->frac);
        vat++;
    }
    vat->attr = 0xFF;
}

void GXSetArray(s32 attr, const void *base_ptr, u8 stride) {
    s32 cpAttr;
    u32 phyAddr;

    if (attr == 25) {
        attr = 10;
    }

    cpAttr = attr - 9;
    phyAddr = (u32)base_ptr & 0x3FFFFFFF;

    GX_WRITE_U8(8);
    GX_WRITE_U8(0xA0 | cpAttr);
    GX_WRITE_U32(phyAddr);

    GX_WRITE_U8(8);
    GX_WRITE_U8(0xB0 | cpAttr);
    GX_WRITE_U32((u32)stride);
}

void GXInvalidateVtxCache(void) {
    GX_WRITE_U8(0x48);
}

void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx) {
    u32 reg = 0;
    u32 row;
    u32 form;
    u32 dualReg;

    form = 0;
    row = 5;

    switch (src_param) {
        case 0:
            row = 0;
            form = 1;
            break;
        case 1:
            row = 1;
            form = 1;
            break;
        case 2:
            row = 3;
            form = 1;
            break;
        case 3:
            row = 4;
            form = 1;
            break;
        case 19:
            row = 2;
            break;
        case 20:
            row = 2;
            break;
        case 4:
            row = 5;
            break;
        case 5:
            row = 6;
            break;
        case 6:
            row = 7;
            break;
        case 7:
            row = 8;
            break;
        case 8:
            row = 9;
            break;
        case 9:
            row = 10;
            break;
        case 10:
            row = 11;
            break;
        case 11:
            row = 12;
            break;
        default:
            break;
    }

    switch (func) {
        case 1:
            reg = 0;
            FAST_FLAG_SET(reg, 0, 1, 1);
            FAST_FLAG_SET(reg, form, 2, 1);
            FAST_FLAG_SET(reg, 0, 4, 3);
            FAST_FLAG_SET(reg, row, 7, 5);
            break;
        case 0:
            reg = 0;
            FAST_FLAG_SET(reg, 1, 1, 1);
            FAST_FLAG_SET(reg, form, 2, 1);
            FAST_FLAG_SET(reg, 0, 4, 3);
            FAST_FLAG_SET(reg, row, 7, 5);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            reg = 0;
            FAST_FLAG_SET(reg, 0, 1, 1);
            FAST_FLAG_SET(reg, form, 2, 1);
            FAST_FLAG_SET(reg, 1, 4, 3);
            FAST_FLAG_SET(reg, row, 7, 5);
            FAST_FLAG_SET(reg, src_param - 12, 12, 3);
            FAST_FLAG_SET(reg, func - 2, 15, 3);
            break;
        case 10:
            reg = 0;
            FAST_FLAG_SET(reg, 0, 1, 1);
            FAST_FLAG_SET(reg, form, 2, 1);
            if (src_param == 19) {
                FAST_FLAG_SET(reg, 2, 4, 3);
            } else {
                FAST_FLAG_SET(reg, 3, 4, 3);
            }
            FAST_FLAG_SET(reg, 2, 7, 5);
            break;
        default:
            break;
    }

    gx->texGen[dst_coord] = reg;
    gx->dirtyState |= (0x10000 << dst_coord);

    dualReg = 0;
    FAST_FLAG_SET(dualReg, pt_texmtx - 64, 0, 6);
    FAST_FLAG_SET(dualReg, normalize, 8, 1);
    gx->dualTexGen[dst_coord] = dualReg;

    switch (dst_coord) {
        case 0:
            FAST_FLAG_SET(gx->matIdxA, mtx, 6, 6);
            break;
        case 1:
            FAST_FLAG_SET(gx->matIdxA, mtx, 12, 6);
            break;
        case 2:
            FAST_FLAG_SET(gx->matIdxA, mtx, 18, 6);
            break;
        case 3:
            FAST_FLAG_SET(gx->matIdxA, mtx, 24, 6);
            break;
        case 4:
            FAST_FLAG_SET(gx->matIdxB, mtx, 0, 6);
            break;
        case 5:
            FAST_FLAG_SET(gx->matIdxB, mtx, 6, 6);
            break;
        case 6:
            FAST_FLAG_SET(gx->matIdxB, mtx, 12, 6);
            break;
        default:
            FAST_FLAG_SET(gx->matIdxB, mtx, 18, 6);
            break;
    }

    gx->dirtyState |= 0x4000000;
}

void GXSetNumTexGens(u8 nTexGens) {
    FAST_FLAG_SET(gx->genMode, nTexGens, 0, 4);
    gx->dirtyState |= 0x2000004;
}
