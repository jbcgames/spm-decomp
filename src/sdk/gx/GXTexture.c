#include <gx_internal.h>

extern void *memset(void *dst, int val, u32 n);

static u8 TexMode0Ids[8] = { 0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3 };
static u8 TexMode1Ids[8] = { 0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7 };
static u8 TexImage0Ids[8] = { 0x88, 0x89, 0x8A, 0x8B, 0xA8, 0xA9, 0xAA, 0xAB };
static u8 TexImage1Ids[8] = { 0x8C, 0x8D, 0x8E, 0x8F, 0xAC, 0xAD, 0xAE, 0xAF };
static u8 TexImage2Ids[8] = { 0x90, 0x91, 0x92, 0x93, 0xB0, 0xB1, 0xB2, 0xB3 };
static u8 TexImage3Ids[8] = { 0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7 };
static u8 TexTlutIds[8] = { 0x98, 0x99, 0x9A, 0x9B, 0xB8, 0xB9, 0xBA, 0xBB };
static u8 GX2HWFiltConv[6] = { 0x0, 0x4, 0x1, 0x5, 0x2, 0x6 };

#define GET_REG_FIELD(reg, size, shift) (((u32)(reg) >> (shift)) & ((1U << (size)) - 1))

/* Forward prototypes */
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void __GetImageTileCount(s32 fmt, u16 wd, u16 ht, u32 *rowTiles, u32 *colTiles, u32 *cmpTiles);
void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
void GXInitTexObjCI(GXTexObj *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(GXTexObj *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
void GXInitTexObjData(GXTexObj *obj, void *image_ptr);
void GXInitTexObjWrapMode(GXTexObj *obj, s32 sm, s32 tm);
void GXInitTexObjTlut(GXTexObj *obj, u32 tlut_name);
void GXInitTexObjFilter(GXTexObj *obj, s32 min_filt, s32 mag_filt);
u16 GXGetTexObjWidth(const GXTexObj *to);
u16 GXGetTexObjHeight(const GXTexObj *to);
s32 GXGetTexObjFmt(const GXTexObj *to);
u8 GXGetTexObjMipMap(const GXTexObj *to);
u32 GXGetTexObjTlut(const GXTexObj *to);
void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 id);
void GXLoadTexObj(GXTexObj *obj, s32 id);
void GXInitTlutObj(GXTlutObj *tlut_obj, void *lut, s32 fmt, u16 n_entries);
void GXLoadTlut(GXTlutObj *tlut_obj, u32 tlut_name);
void GXInitTexCacheRegion(GXTexRegion *region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd, s32 size_odd);
void GXInitTexPreLoadRegion(GXTexRegion *region, u32 tmem_even, u32 size_even, u32 tmem_odd, u32 size_odd);
void GXInitTlutRegion(GXTlutRegion *region, u32 tmem_addr, s32 tlut_size);
void GXInvalidateTexAll(void);
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f);
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f);
void GXPreLoadEntireTexture(GXTexObj *tex_obj, GXTexRegion *region);
void __SetSURegs(u32 tmap, u32 tcoord);
void __GXSetSUTexRegs(void);
void __GXSetTmemConfig(u32 config);

static inline void __GXGetTexTileShift(s32 fmt, u32 *rowTileS, u32 *colTileS) {
    switch (fmt) {
        case 0:
        case 8:
        case 14:
        case 0x20:
        case 0x30:
            *rowTileS = 3;
            *colTileS = 3;
            break;
        case 1:
        case 2:
        case 9:
        case 0x11:
        case 0x22:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x39:
        case 0x3A:
            *rowTileS = 3;
            *colTileS = 2;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 10:
        case 0x13:
        case 0x16:
        case 0x23:
        case 0x26:
        case 0x2B:
        case 0x2C:
        case 0x3C:
            *rowTileS = 2;
            *colTileS = 2;
            break;
        default:
            *rowTileS = 0;
            *colTileS = 0;
            break;
    }
}

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod) {
    u32 tileShiftX;
    u32 tileShiftY;
    u32 tileBytes;
    u32 bufferSize;
    u32 nx;
    u32 ny;
    u32 level;

    __GXGetTexTileShift((s32)format, &tileShiftX, &tileShiftY);

    if (format == 6 || format == 0x16) {
        tileBytes = 64;
    } else {
        tileBytes = 32;
    }

    if (mipmap == 1) {
        bufferSize = 0;
        for (level = 0; level < max_lod; level++) {
            nx = (u32)(width + (1 << tileShiftX) - 1) >> tileShiftX;
            ny = (u32)(height + (1 << tileShiftY) - 1) >> tileShiftY;
            bufferSize += tileBytes * (nx * ny);
            if (width == 1 && height == 1) {
                break;
            }
            width = (u16)((width > 1) ? (width >> 1) : 1);
            height = (u16)((height > 1) ? (height >> 1) : 1);
        }
    } else {
        nx = (u32)(width + (1 << tileShiftX) - 1) >> tileShiftX;
        ny = (u32)(height + (1 << tileShiftY) - 1) >> tileShiftY;
        bufferSize = tileBytes * (nx * ny);
    }

    return bufferSize;
}

void __GetImageTileCount(s32 fmt, u16 wd, u16 ht, u32 *rowTiles, u32 *colTiles, u32 *cmpTiles) {
    u32 texRowShift;
    u32 texColShift;

    __GXGetTexTileShift(fmt, &texRowShift, &texColShift);
    if (wd == 0) {
        wd = 1;
    }
    if (ht == 0) {
        ht = 1;
    }

    *rowTiles = (u32)(wd + (1 << texRowShift) - 1) >> texRowShift;
    *colTiles = (u32)(ht + (1 << texColShift) - 1) >> texColShift;
    *cmpTiles = (fmt == 6 || fmt == 0x16) ? 2U : 1U;
}

void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap) {
    u32 imageBase;
    u32 maxLOD;
    u16 rowT;
    u16 colT;
    u32 rowC;
    u32 colC;
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    memset(t, 0, sizeof(__GXTexObjInt));

    FAST_FLAG_SET(t->mode0, wrap_s, 0, 2);
    FAST_FLAG_SET(t->mode0, wrap_t, 2, 2);
    FAST_FLAG_SET(t->mode0, 1, 4, 1);

    if (mipmap) {
        u8 lmax;
        t->flags |= 1;
        if (format == 8 || format == 9 || format == 10) {
            FAST_FLAG_SET(t->mode0, 5, 5, 3);
        } else {
            FAST_FLAG_SET(t->mode0, 6, 5, 3);
        }

        if (width > height) {
            maxLOD = (u32)(31 - __cntlzw(width));
        } else {
            maxLOD = (u32)(31 - __cntlzw(height));
        }
        lmax = (u8)(16.0f * (f32)maxLOD);
        FAST_FLAG_SET(t->mode1, lmax, 8, 8);
    } else {
        FAST_FLAG_SET(t->mode0, 4, 5, 3);
    }

    t->fmt = (u32)format;
    FAST_FLAG_SET(t->image0, width - 1, 0, 10);
    FAST_FLAG_SET(t->image0, height - 1, 10, 10);
    FAST_FLAG_SET(t->image0, format & 0xF, 20, 4);

    imageBase = ((u32)image_ptr >> 5) & 0x01FFFFFF;
    FAST_FLAG_SET(t->image3, imageBase, 0, 24);

    switch (format & 0xF) {
        case 0:
        case 8:
            t->loadFmt = 1;
            rowT = 3;
            colT = 3;
            break;
        case 1:
        case 2:
        case 9:
            t->loadFmt = 2;
            rowT = 3;
            colT = 2;
            break;
        case 3:
        case 4:
        case 5:
        case 10:
            t->loadFmt = 2;
            rowT = 2;
            colT = 2;
            break;
        case 6:
            t->loadFmt = 3;
            rowT = 2;
            colT = 2;
            break;
        case 14:
            t->loadFmt = 0;
            rowT = 3;
            colT = 3;
            break;
        default:
            t->loadFmt = 2;
            rowT = 2;
            colT = 2;
            break;
    }

    rowC = (u32)(width + (1 << rowT) - 1) >> rowT;
    colC = (u32)(height + (1 << colT) - 1) >> colT;
    t->loadCnt = (u16)((rowC * colC) & 0x7FFF);
    t->flags |= 2;
}

void GXInitTexObjCI(GXTexObj *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap, u32 tlut_name) {
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    GXInitTexObj(obj, image_ptr, width, height, format, wrap_s, wrap_t, mipmap);
    t->flags &= ~2;
    t->tlutName = tlut_name;
}

void GXInitTexObjLOD(GXTexObj *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso) {
    u8 lbias;
    u8 lmin;
    u8 lmax;
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    if (lod_bias < -4.0f) {
        lod_bias = -4.0f;
    } else if (lod_bias >= 4.0f) {
        lod_bias = 3.99f;
    }

    lbias = (u8)(32.0f * lod_bias);
    FAST_FLAG_SET(t->mode0, lbias, 9, 8);
    FAST_FLAG_SET(t->mode0, mag_filt == 1 ? 1 : 0, 4, 1);
    FAST_FLAG_SET(t->mode0, GX2HWFiltConv[min_filt], 5, 3);
    FAST_FLAG_SET(t->mode0, do_edge_lod ? 0 : 1, 8, 1);
    FAST_FLAG_SET(t->mode0, 0, 17, 2);
    FAST_FLAG_SET(t->mode0, max_aniso, 19, 2);
    FAST_FLAG_SET(t->mode0, bias_clamp, 21, 1);

    if (min_lod < 0.0f) {
        min_lod = 0.0f;
    } else if (min_lod > 10.0f) {
        min_lod = 10.0f;
    }
    lmin = (u8)(16.0f * min_lod);

    if (max_lod < 0.0f) {
        max_lod = 0.0f;
    } else if (max_lod > 10.0f) {
        max_lod = 10.0f;
    }
    lmax = (u8)(16.0f * max_lod);

    FAST_FLAG_SET(t->mode1, lmin, 0, 8);
    FAST_FLAG_SET(t->mode1, lmax, 8, 8);
}

void GXInitTexObjData(GXTexObj *obj, void *image_ptr) {
    u32 imageBase;
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    imageBase = ((u32)image_ptr >> 5) & 0x01FFFFFF;
    FAST_FLAG_SET(t->image3, imageBase, 0, 24);
}

void GXInitTexObjWrapMode(GXTexObj *obj, s32 sm, s32 tm) {
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    FAST_FLAG_SET(t->mode0, sm, 0, 2);
    FAST_FLAG_SET(t->mode0, tm, 2, 2);
}

void GXInitTexObjTlut(GXTexObj *obj, u32 tlut_name) {
    __GXTexObjInt *t = (__GXTexObjInt *)obj;
    t->tlutName = tlut_name;
}

void GXInitTexObjFilter(GXTexObj *obj, s32 min_filt, s32 mag_filt) {
    __GXTexObjInt *t = (__GXTexObjInt *)obj;

    FAST_FLAG_SET(t->mode0, mag_filt == 1 ? 1 : 0, 4, 1);
    FAST_FLAG_SET(t->mode0, GX2HWFiltConv[min_filt], 5, 3);
}

u16 GXGetTexObjWidth(const GXTexObj *to) {
    const __GXTexObjInt *t = (const __GXTexObjInt *)to;
    return (u16)(GET_REG_FIELD(t->image0, 10, 0) + 1);
}

u16 GXGetTexObjHeight(const GXTexObj *to) {
    const __GXTexObjInt *t = (const __GXTexObjInt *)to;
    return (u16)(GET_REG_FIELD(t->image0, 10, 10) + 1);
}

s32 GXGetTexObjFmt(const GXTexObj *to) {
    const __GXTexObjInt *t = (const __GXTexObjInt *)to;
    return (s32)t->fmt;
}

u8 GXGetTexObjMipMap(const GXTexObj *to) {
    const __GXTexObjInt *t = (const __GXTexObjInt *)to;
    return (u8)(t->flags & 1);
}

u32 GXGetTexObjTlut(const GXTexObj *to) {
    const __GXTexObjInt *t = (const __GXTexObjInt *)to;
    return t->tlutName;
}

void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 id) {
    __GXTlutRegionInt *tlr;
    __GXTexObjInt *t = (__GXTexObjInt *)obj;
    __GXTexRegionInt *r = (__GXTexRegionInt *)region;

    FAST_FLAG_SET(t->mode0, TexMode0Ids[id], 24, 8);
    FAST_FLAG_SET(t->mode1, TexMode1Ids[id], 24, 8);
    FAST_FLAG_SET(t->image0, TexImage0Ids[id], 24, 8);
    FAST_FLAG_SET(r->image1, TexImage1Ids[id], 24, 8);
    FAST_FLAG_SET(r->image2, TexImage2Ids[id], 24, 8);
    FAST_FLAG_SET(t->image3, TexImage3Ids[id], 24, 8);

    GX_WRITE_RAS_REG(t->mode0);
    GX_WRITE_RAS_REG(t->mode1);
    GX_WRITE_RAS_REG(t->image0);
    GX_WRITE_RAS_REG(r->image1);
    GX_WRITE_RAS_REG(r->image2);
    GX_WRITE_RAS_REG(t->image3);

    if (!(t->flags & 2)) {
        tlr = (__GXTlutRegionInt *)gx->tlutRegionCallback(t->tlutName);
        FAST_FLAG_SET(tlr->tlutObj.tlut, TexTlutIds[id], 24, 8);
        GX_WRITE_RAS_REG(tlr->tlutObj.tlut);
    }

    gx->tImage0[id] = t->image0;
    gx->tMode0[id] = t->mode0;
    gx->dirtyState |= 1;
    gx->bpSentNot = 0;
}

void GXLoadTexObj(GXTexObj *obj, s32 id) {
    GXTexRegion *r;

    r = gx->texRegionCallback(obj, id);
    GXLoadTexObjPreLoaded(obj, r, id);
}

void GXInitTlutObj(GXTlutObj *tlut_obj, void *lut, s32 fmt, u16 n_entries) {
    __GXTlutObjInt *t = (__GXTlutObjInt *)tlut_obj;

    t->tlut = 0;
    FAST_FLAG_SET(t->tlut, fmt, 10, 2);
    FAST_FLAG_SET(t->loadTlut0, ((u32)lut >> 5) & 0x01FFFFFF, 0, 24);
    FAST_FLAG_SET(t->loadTlut0, 0x64, 24, 8);
    t->numEntries = n_entries;
}

void GXLoadTlut(GXTlutObj *tlut_obj, u32 tlut_name) {
    __GXTlutRegionInt *r;
    u32 tlut_offset;
    __GXTlutObjInt *t = (__GXTlutObjInt *)tlut_obj;

    r = (__GXTlutRegionInt *)gx->tlutRegionCallback(tlut_name);
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(t->loadTlut0);
    GX_WRITE_RAS_REG(r->loadTlut1);
    __GXFlushTextureState();

    tlut_offset = r->loadTlut1 & 0x3FF;
    FAST_FLAG_SET(t->tlut, tlut_offset, 0, 10);
    r->tlutObj = *t;
}

void GXInitTexCacheRegion(GXTexRegion *region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd, s32 size_odd) {
    u32 WidthExp2;
    __GXTexRegionInt *t = (__GXTexRegionInt *)region;

    switch (size_even) {
        case 0:
            WidthExp2 = 3;
            break;
        case 1:
            WidthExp2 = 4;
            break;
        case 2:
            WidthExp2 = 5;
            break;
        default:
            break;
    }

    t->image1 = 0;
    FAST_FLAG_SET(t->image1, tmem_even >> 5, 0, 15);
    FAST_FLAG_SET(t->image1, WidthExp2, 15, 3);
    FAST_FLAG_SET(t->image1, WidthExp2, 18, 3);
    FAST_FLAG_SET(t->image1, 0, 21, 1);

    switch (size_odd) {
        case 0:
            WidthExp2 = 3;
            break;
        case 1:
            WidthExp2 = 4;
            break;
        case 2:
            WidthExp2 = 5;
            break;
        case 3:
            WidthExp2 = 0;
            break;
        default:
            break;
    }

    t->image2 = 0;
    FAST_FLAG_SET(t->image2, tmem_odd >> 5, 0, 15);
    FAST_FLAG_SET(t->image2, WidthExp2, 15, 3);
    FAST_FLAG_SET(t->image2, WidthExp2, 18, 3);

    t->is32bMipmap = is_32b_mipmap;
    t->isCached = 1;
}

void GXInitTexPreLoadRegion(GXTexRegion *region, u32 tmem_even, u32 size_even, u32 tmem_odd, u32 size_odd) {
    __GXTexRegionInt *t = (__GXTexRegionInt *)region;

    t->image1 = 0;
    FAST_FLAG_SET(t->image1, tmem_even >> 5, 0, 15);
    FAST_FLAG_SET(t->image1, 0, 15, 3);
    FAST_FLAG_SET(t->image1, 0, 18, 3);
    FAST_FLAG_SET(t->image1, 1, 21, 1);

    t->image2 = 0;
    FAST_FLAG_SET(t->image2, tmem_odd >> 5, 0, 15);
    FAST_FLAG_SET(t->image2, 0, 15, 3);
    FAST_FLAG_SET(t->image2, 0, 18, 3);

    t->is32bMipmap = 0;
    t->isCached = 0;
    t->sizeEven = (u16)(size_even >> 5);
    t->sizeOdd = (u16)(size_odd >> 5);
}

void GXInitTlutRegion(GXTlutRegion *region, u32 tmem_addr, s32 tlut_size) {
    __GXTlutRegionInt *t = (__GXTlutRegionInt *)region;

    t->loadTlut1 = 0;
    tmem_addr -= 0x80000;
    FAST_FLAG_SET(t->loadTlut1, tmem_addr >> 9, 0, 10);
    FAST_FLAG_SET(t->loadTlut1, tlut_size, 10, 11);
    FAST_FLAG_SET(t->loadTlut1, 0x65, 24, 8);
}

void GXInvalidateTexAll(void) {
    u32 reg0;
    u32 reg1;

    reg0 = 0x66001000;
    reg1 = 0x66001100;
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(reg0);
    GX_WRITE_RAS_REG(reg1);
    __GXFlushTextureState();
}

GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f) {
    GXTexRegionCallback oldcb = gx->texRegionCallback;
    gx->texRegionCallback = f;
    return oldcb;
}

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f) {
    GXTlutRegionCallback oldcb = gx->tlutRegionCallback;
    gx->tlutRegionCallback = f;
    return oldcb;
}

void GXPreLoadEntireTexture(GXTexObj *tex_obj, GXTexRegion *region) {
    u8 isMipMap;
    u8 is32bit;
    u32 wd;
    u32 ht;
    u32 maxLevelIndex;
    u32 loadImage0;
    u32 loadImage1;
    u32 loadImage2;
    u32 loadImage3;
    u32 base;
    u32 tmem1;
    u32 tmem2;
    u32 tmemAR;
    u32 tmemGB;
    u32 nTiles;
    u32 i;
    __GXTexObjInt *t = (__GXTexObjInt *)tex_obj;
    __GXTexRegionInt *r = (__GXTexRegionInt *)region;

    loadImage0 = 0;
    FAST_FLAG_SET(loadImage0, 0x60, 24, 8);
    loadImage1 = 0;
    FAST_FLAG_SET(loadImage1, 0x61, 24, 8);
    loadImage2 = 0;
    FAST_FLAG_SET(loadImage2, 0x62, 24, 8);
    loadImage3 = 0;
    FAST_FLAG_SET(loadImage3, 0x63, 24, 8);

    isMipMap = (u8)(t->flags & 1);
    is32bit = (u8)((GET_REG_FIELD(t->image0, 4, 20) == 6) ? 1 : 0);

    FAST_FLAG_SET(loadImage3, t->loadCnt, 0, 15);
    FAST_FLAG_SET(loadImage3, t->loadFmt, 15, 2);

    maxLevelIndex = 0;
    if (isMipMap) {
        wd = GET_REG_FIELD(t->image0, 10, 0) + 1;
        ht = GET_REG_FIELD(t->image0, 10, 10) + 1;
        if (wd > ht) {
            maxLevelIndex = (u16)(31 - __cntlzw(wd));
        } else {
            maxLevelIndex = (u16)(31 - __cntlzw(ht));
        }
    }

    base = t->image3 & 0x00FFFFFF;
    tmem1 = r->image1 & 0x7FFF;
    tmem2 = r->image2 & 0x7FFF;

    FAST_FLAG_SET(loadImage0, base, 0, 24);
    FAST_FLAG_SET(loadImage1, tmem1, 0, 15);
    FAST_FLAG_SET(loadImage2, tmem2, 0, 15);

    __GXFlushTextureState();
    GX_WRITE_RAS_REG(loadImage0);
    GX_WRITE_RAS_REG(loadImage1);
    GX_WRITE_RAS_REG(loadImage2);
    GX_WRITE_RAS_REG(loadImage3);

    if (maxLevelIndex != 0) {
        tmemAR = tmem1;
        tmemGB = tmem2;
        nTiles = t->loadCnt;

        for (i = 0; i < maxLevelIndex; i++) {
            u32 rowTiles;
            u32 colTiles;
            u32 cmpTiles;

            if (is32bit) {
                base += nTiles * 2;
                tmemAR += nTiles;
                tmemGB += nTiles;
            } else {
                base += nTiles;
                if (i & 1) {
                    tmemGB += nTiles;
                } else {
                    tmemAR += nTiles;
                }
            }

            tmem1 = (i & 1) ? tmemAR : tmemGB;
            tmem2 = (i & 1) ? tmemGB : tmemAR;

            __GetImageTileCount((s32)t->fmt, (u16)(wd >> (i + 1)), (u16)(ht >> (i + 1)), &rowTiles, &colTiles, &cmpTiles);

            FAST_FLAG_SET(loadImage0, base, 0, 24);
            FAST_FLAG_SET(loadImage1, tmem1, 0, 15);
            FAST_FLAG_SET(loadImage2, tmem2, 0, 15);
            nTiles = rowTiles * colTiles;
            FAST_FLAG_SET(loadImage3, nTiles, 0, 15);

            GX_WRITE_RAS_REG(loadImage0);
            GX_WRITE_RAS_REG(loadImage1);
            GX_WRITE_RAS_REG(loadImage2);
            GX_WRITE_RAS_REG(loadImage3);
        }
    }

    __GXFlushTextureState();
}

void __SetSURegs(u32 tmap, u32 tcoord) {
    u32 w;
    u32 h;
    u8 s_bias;
    u8 t_bias;

    w = GET_REG_FIELD(gx->tImage0[tmap], 10, 0);
    h = GET_REG_FIELD(gx->tImage0[tmap], 10, 10);
    FAST_FLAG_SET(gx->suTs0[tcoord], w, 0, 16);
    FAST_FLAG_SET(gx->suTs1[tcoord], h, 0, 16);

    s_bias = (u8)((GET_REG_FIELD(gx->tMode0[tmap], 2, 0) == 1) ? 1 : 0);
    t_bias = (u8)((GET_REG_FIELD(gx->tMode0[tmap], 2, 2) == 1) ? 1 : 0);
    FAST_FLAG_SET(gx->suTs0[tcoord], s_bias, 16, 1);
    FAST_FLAG_SET(gx->suTs1[tcoord], t_bias, 16, 1);

    GX_WRITE_RAS_REG(gx->suTs0[tcoord]);
    GX_WRITE_RAS_REG(gx->suTs1[tcoord]);
    gx->bpSentNot = 0;
}

void __GXSetSUTexRegs(void) {
    u32 nStages;
    u32 nIndStages;
    u32 i;
    u32 map;
    u32 tmap;
    u32 coord;
    u32 *ptref;

    if (gx->tTexCoordManually != 0xFF) {
        nStages = GET_REG_FIELD(gx->genMode, 4, 10) + 1;
        nIndStages = GET_REG_FIELD(gx->genMode, 3, 16);

        for (i = 0; i < nIndStages; i++) {
            switch (i) {
                case 0:
                    tmap = GET_REG_FIELD(gx->iref, 3, 0);
                    coord = GET_REG_FIELD(gx->iref, 3, 3);
                    break;
                case 1:
                    tmap = GET_REG_FIELD(gx->iref, 3, 6);
                    coord = GET_REG_FIELD(gx->iref, 3, 9);
                    break;
                case 2:
                    tmap = GET_REG_FIELD(gx->iref, 3, 12);
                    coord = GET_REG_FIELD(gx->iref, 3, 15);
                    break;
                case 3:
                    tmap = GET_REG_FIELD(gx->iref, 3, 18);
                    coord = GET_REG_FIELD(gx->iref, 3, 21);
                    break;
            }
            if (!(gx->tTexCoordManually & (1 << coord))) {
                __SetSURegs(tmap, coord);
            }
        }

        for (i = 0; i < nStages; i++) {
            ptref = &gx->tref[i / 2];
            map = gx->tMap[i];
            tmap = map & 0xFFFFFEFF;

            if (i & 1) {
                coord = GET_REG_FIELD(*ptref, 3, 15);
            } else {
                coord = GET_REG_FIELD(*ptref, 3, 3);
            }

            if (tmap != 0xFF && !(gx->tTexCoordManually & (1 << coord)) && (gx->tTexMapEnabled & (1 << i))) {
                __SetSURegs(tmap, coord);
            }
        }
    }
}

void __GXSetTmemConfig(u32 config) {
    switch (config) {
        case 2:
            GX_WRITE_RAS_REG(0x8C0D8000);
            GX_WRITE_RAS_REG(0x900DC000);
            GX_WRITE_RAS_REG(0x8D0D8800);
            GX_WRITE_RAS_REG(0x910DC800);
            GX_WRITE_RAS_REG(0x8E0D9000);
            GX_WRITE_RAS_REG(0x920DD000);
            GX_WRITE_RAS_REG(0x8F0D9800);
            GX_WRITE_RAS_REG(0x930DD800);
            GX_WRITE_RAS_REG(0xAC0DA000);
            GX_WRITE_RAS_REG(0xB00DC400);
            GX_WRITE_RAS_REG(0xAD0DA800);
            GX_WRITE_RAS_REG(0xB10DCC00);
            GX_WRITE_RAS_REG(0xAE0DB000);
            GX_WRITE_RAS_REG(0xB20DD400);
            GX_WRITE_RAS_REG(0xAF0DB800);
            GX_WRITE_RAS_REG(0xB30DDC00);
            break;
        case 1:
            GX_WRITE_RAS_REG(0x8C0D8000);
            GX_WRITE_RAS_REG(0x900DC000);
            GX_WRITE_RAS_REG(0x8D0D8800);
            GX_WRITE_RAS_REG(0x910DC800);
            GX_WRITE_RAS_REG(0x8E0D9000);
            GX_WRITE_RAS_REG(0x920DD000);
            GX_WRITE_RAS_REG(0x8F0D9800);
            GX_WRITE_RAS_REG(0x930DD800);
            GX_WRITE_RAS_REG(0xAC0DA000);
            GX_WRITE_RAS_REG(0xB00DE000);
            GX_WRITE_RAS_REG(0xAD0DA800);
            GX_WRITE_RAS_REG(0xB10DE800);
            GX_WRITE_RAS_REG(0xAE0DB000);
            GX_WRITE_RAS_REG(0xB20DF000);
            GX_WRITE_RAS_REG(0xAF0DB800);
            GX_WRITE_RAS_REG(0xB30DF800);
            break;
        case 0:
        default:
            GX_WRITE_RAS_REG(0x8C0D8000);
            GX_WRITE_RAS_REG(0x900DC000);
            GX_WRITE_RAS_REG(0x8D0D8400);
            GX_WRITE_RAS_REG(0x910DC400);
            GX_WRITE_RAS_REG(0x8E0D8800);
            GX_WRITE_RAS_REG(0x920DC800);
            GX_WRITE_RAS_REG(0x8F0D8C00);
            GX_WRITE_RAS_REG(0x930DCC00);
            GX_WRITE_RAS_REG(0xAC0D9000);
            GX_WRITE_RAS_REG(0xB00DD000);
            GX_WRITE_RAS_REG(0xAD0D9400);
            GX_WRITE_RAS_REG(0xB10DD400);
            GX_WRITE_RAS_REG(0xAE0D9800);
            GX_WRITE_RAS_REG(0xB20DD800);
            GX_WRITE_RAS_REG(0xAF0D9C00);
            GX_WRITE_RAS_REG(0xB30DDC00);
            break;
    }
}
