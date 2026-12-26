#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 r, g, b, a;
} GXColorLocal;

typedef struct {
    f32 x, y, z;
} VecLocal;

extern GXColorLocal fontColor_805AE988;
extern u8 fontAlpha_805AE98C;
extern s32 fontEdge_805AE990;
extern u8 lbl_805ae994;
extern u8 *pfh_805AE998;
extern VecLocal lbl_805173a0;
extern GXColorLocal lbl_8042a368[];
extern VecLocal lbl_8042a3b8;

extern u16 JUTFont_CodeToGlyph(u32 code);
extern void GXSetNumTevStages(u8 stages);
extern void GXSetNumTexGens(u8 gens);
extern u16 FontGetMessageWidthLine(const char *str, u16 *outLines);
extern void DVDMgrClose(void *entry);
extern void JUTFontSetup(void);
extern void FontDrawStringVecPitch(VecLocal *pos, const char *str, f32 pitch);
extern void GXSetTevColor(s32 id, GXColorLocal color);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void JUTFont_DrawStart(GXColorLocal color);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
extern void sptextureGet(s32 id, void *texObj);
extern void GXLoadTexObj(void *texObj, s32 id);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void GXLoadTexMtxImm(f32 mtx[3][4], u32 id, s32 type);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, s32 norm, u32 post);

u16 kanjiSearch(u32 code);
void FontDrawRainbowColorOff(void);
u32 FontGetDrawColor(void);
u16 hankakuSearch(u8 code);
u16 FontGetMessageWidth(const char *msg);
u8 func_801a2ebc(void);
void FontDrawEdge(void);
void FontDrawEdgeOff(void);
void FontDrawScale(f32 scale);
void FontDrawNoiseOff(void);
void func_801a2ec4(s32 a, u8 *b);
void FontDrawString(f32 x, f32 y, const char *str);
u8 kanjiGetWidth(s32 code);
void FontDrawColor_(void);
void FontDrawColorIDX(s32 idx);
void FontDrawColor(GXColorLocal *color);
void FontDrawRainbowColor(void);
void FontDrawStart_alpha(u8 alpha);
void FontDrawStart(void);
void FontDrawNoise(void);

u16 kanjiSearch(u32 code) {
    return JUTFont_CodeToGlyph(code);
}

void FontDrawRainbowColorOff(void) {
    GXSetNumTevStages(1);
}

u32 FontGetDrawColor(void) {
    return *(u32 *)&fontColor_805AE988;
}

u16 hankakuSearch(u8 code) {
    return JUTFont_CodeToGlyph((u32)code);
}

u16 FontGetMessageWidth(const char *msg) {
    return FontGetMessageWidthLine(msg, 0);
}

u8 func_801a2ebc(void) {
    return lbl_805ae994;
}

void FontDrawEdge(void) {
    fontEdge_805AE990 = 1;
}

void FontDrawEdgeOff(void) {
    fontEdge_805AE990 = 0;
}

void FontDrawScale(f32 scale) {
    lbl_805173a0.x = scale;
    lbl_805173a0.y = scale;
    lbl_805173a0.z = scale;
}

void FontDrawNoiseOff(void) {
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

void func_801a2ec4(s32 a, u8 *b) {
    (void)a;
    DVDMgrClose(*(void **)(b + 0x2c));
    JUTFontSetup();
    lbl_805ae994 = 1;
}

void FontDrawString(f32 x, f32 y, const char *str) {
    VecLocal pos = {0};
    pos.x = x;
    pos.y = y;
    FontDrawStringVecPitch(&pos, str, -1.0f);
}

u8 kanjiGetWidth(s32 code) {
    u8 *p = pfh_805AE998;
    u32 count = *(u32 *)(p + 0xc);
    u8 *block = p + 0x20;
    u32 i;
    u8 *found;
    code = (u16)code;
    for (i = 0; i < count; i++) {
        switch (*(u32 *)block) {
        case 0x57494431U: {
            u16 start = *(u16 *)(block + 8);
            if ((u16)code >= start && (u16)code <= *(u16 *)(block + 0xa)) {
                found = block + 0xc + ((u32)((u16)code - start) << 1);
                goto done;
            }
            break;
        }
        }
        block += *(u32 *)(block + 4);
    }
done:
    return found[1];
}

void FontDrawColor_(void) {
    GXColorLocal c;
    u8 r = fontColor_805AE988.r;
    u8 g = fontColor_805AE988.g;
    u8 b = fontColor_805AE988.b;
    u8 a = fontColor_805AE988.a;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = (u8)((a * fontAlpha_805AE98C) / 0xff);
    fontColor_805AE988.r = r;
    fontColor_805AE988.g = g;
    fontColor_805AE988.b = b;
    fontColor_805AE988.a = a;
    GXSetTevColor(1, c);
}

void FontDrawColorIDX(s32 idx) {
    GXColorLocal c;
    GXColorLocal src = lbl_8042a368[idx];
    c.r = src.r;
    c.g = src.g;
    c.b = src.b;
    c.a = (u8)((src.a * fontAlpha_805AE98C) / 0xff);
    fontColor_805AE988 = src;
    GXSetTevColor(1, c);
}

void FontDrawColor(GXColorLocal *color) {
    GXColorLocal c;
    fontColor_805AE988 = *color;
    c = *color;
    c.a = (u8)((c.a * fontAlpha_805AE98C) / 0xff);
    GXSetTevColor(1, c);
}

void FontDrawRainbowColor(void) {
    GXSetNumTevStages(2);
    GXSetTevOrder(1, 0xff, 0xff, 4);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xf, 0, 0xa, 0xf);
    GXSetTevAlphaIn(1, 7, 0, 5, 7);
}

void FontDrawStart_alpha(u8 alpha) {
    GXColorLocal c;
    GXColorLocal src = lbl_8042a368[0];
    VecLocal scale = lbl_8042a3b8;
    fontAlpha_805AE98C = alpha;
    c.r = src.r;
    c.g = src.g;
    c.b = src.b;
    c.a = (u8)((src.a * alpha) / 0xff);
    fontColor_805AE988 = src;
    lbl_805173a0 = scale;
    fontEdge_805AE990 = 0;
    JUTFont_DrawStart(c);
}

void FontDrawStart(void) {
    GXColorLocal c;
    GXColorLocal src = lbl_8042a368[0];
    VecLocal scale = lbl_8042a3b8;
    c.r = src.r;
    c.g = src.g;
    c.b = src.b;
    c.a = (u8)((src.a * 0xff) / 0xff);
    fontColor_805AE988 = src;
    fontAlpha_805AE98C = 0xff;
    lbl_805173a0 = scale;
    fontEdge_805AE990 = 0;
    JUTFont_DrawStart(c);
}

void FontDrawNoise(void) {
    u8 texObj[0x20];
    f32 mtx[3][4];
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetTevKAlphaSel(1, 0);
    GXSetTevOrder(1, 1, 2, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xf, 0xf, 0xf, 0);
    GXSetTevAlphaIn(1, 7, 0, 4, 7);
    sptextureGet(0x32, texObj);
    GXLoadTexObj(texObj, 2);
    PSMTXScale(mtx, 0.015625f, 0.015625f, 1.0f);
    GXLoadTexMtxImm(mtx, 0x21U, 1);
    GXSetTexCoordGen2(1, 1, 5, 0x21U, 0, 0x7dU);
}


extern u8 * lbl_805ae99c;
extern u8 * camGetCurPtr(void);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 dst[3][4]);
extern void PSMTXTransApply(const f32 src[3][4], f32 dst[3][4], f32 x, f32 y, f32 z);
extern void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void _JUTFont_DrawPos(u32 code, s32 x, s32 y);

void FontDrawCodeMtx(f32 mtx[3][4], u32 code);
void FontDrawCode(f32 x, f32 y, u32 code);

u16 JUTFont_CodeToGlyph(u32 code) {
    u8 * pfh = pfh_805AE998;
    u8 * blk = pfh + 0x20;
    u16 glyph = *(u16 *)(lbl_805ae99c + 0x12);
    u32 i;
    for (i = 0; i < *(u32 *)(pfh + 0xc); i++) {
        if (*(u32 *)(blk + 0) == 0x4d415031U) {
            u16 first = *(u16 *)(blk + 0xa);
            if (code >= first && code <= *(u16 *)(blk + 0xc)) {
                switch (*(u16 *)(blk + 8)) {
                    case 0:
                        glyph = (u16)(code - first);
                        break;
                    case 1: {
                        u8 bytes[2];
                        u16 lo;
                        *(u16 *)bytes = (u16)code;
                        {
                            u8 b1 = bytes[1];
                            u8 b0 = bytes[0];
                            lo = (u16)(b1 - 0x40);
                            if (b1 >= 0x80) {
                                lo = (u16)(b1 - 0x41);
                            }
                            if (*(u16 *)(blk + 0xe) == 0) {
                                glyph = (u16)(lo + (b0 - 0x88) * 0xbc + 0x2be);
                            } else {
                                {
                                    s32 row = (b0 - 0x88) * 0xbc;
                                    glyph = (u16)(lo + *(u16 *)(blk + 0x10) + row - 0x5e);
                                }
                            }
                        }
                        break;
                    }
                    case 2:
                        glyph = *(u16 *)(blk + 0x10 + (code - first) * 2);
                        break;
                    case 3: {
                        s32 hi = *(u16 *)(blk + 0xe);
                        s32 lo = 0;
                        while (hi >= lo) {
                            s32 mid = (lo + hi) / 2;
                            u16 k = *(u16 *)(blk + 0x10 + mid * 4);
                            if (code == k) {
                                glyph = *(u16 *)(blk + 0x12 + mid * 4);
                                break;
                            }
                            if (code < k) {
                                hi = mid - 1;
                            } else {
                                lo = mid + 1;
                            }
                        }
                        break;
                    }
                }
                break;
            }
        }
        blk += *(u32 *)(blk + 4);
    }
    return glyph;
}

void FontDrawCodeMtx(f32 mtx[3][4], u32 code) {
    PSMTXConcat((const f32 (*)[4])(camGetCurPtr() + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (fontEdge_805AE990) {
        GXColorLocal saved = fontColor_805AE988;
        GXColorLocal c = lbl_8042a368[0];
        fontColor_805AE988 = c;
        c.a = (u8)((c.a * fontAlpha_805AE98C) / 255);
        GXSetTevColor(1, c);
        _JUTFont_DrawPos(code, -2, 0);
        _JUTFont_DrawPos(code, 2, 0);
        _JUTFont_DrawPos(code, 0, -2);
        _JUTFont_DrawPos(code, 0, 2);
        c = saved;
        fontColor_805AE988 = c;
        c.a = (u8)((c.a * fontAlpha_805AE98C) / 255);
        GXSetTevColor(1, c);
    }
    _JUTFont_DrawPos(code, 0, 0);
}

void FontDrawCode(f32 x, f32 y, u32 code) {
    f32 mtx[3][4];
    PSMTXScale(mtx, lbl_805173a0.x, lbl_805173a0.y, lbl_805173a0.z);
    PSMTXTransApply(mtx, mtx, x, y, 0.0f);
    PSMTXConcat((const f32 (*)[4])(camGetCurPtr() + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (fontEdge_805AE990) {
        GXColorLocal saved = fontColor_805AE988;
        GXColorLocal c = lbl_8042a368[0];
        fontColor_805AE988 = c;
        c.a = (u8)((c.a * fontAlpha_805AE98C) / 255);
        GXSetTevColor(1, c);
        _JUTFont_DrawPos(code, -2, 0);
        _JUTFont_DrawPos(code, 2, 0);
        _JUTFont_DrawPos(code, 0, -2);
        _JUTFont_DrawPos(code, 0, 2);
        c = saved;
        fontColor_805AE988 = c;
        c.a = (u8)((c.a * fontAlpha_805AE98C) / 255);
        GXSetTevColor(1, c);
    }
    _JUTFont_DrawPos(code, 0, 0);
}

extern void GXSetCullMode(s32 mode);
extern void GXSetZCompLoc(s32 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZMode(s32 enable, s32 func, s32 update);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetNumChans(u8 nChans);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColorLocal color);
extern u8 lbl_805173b0[];
extern u8 *lbl_805ae99c;
extern u8 *lbl_805ae9a0;
extern u8 *gp;

void JUTFont_DrawStart(GXColorLocal color) {
    u8 *cam = camGetCurPtr();
    f32 mtx[3][4];

    GXSetCullMode(0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 7);
    GXSetZMode(1, 7, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxDesc(0xe, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 2, 0);
    GXSetVtxAttrFmt(0, 0xe, 1, 0, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTevColor(1, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 2, 0xc, 0xf);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXLoadTexObj(lbl_805173b0, 0);
    if (*(s32 *)(gp + 8) == 0) {
        PSMTXScale(mtx, 1.0f / 512.0f, 1.0f / 1024.0f, 1.0f);
    } else {
        PSMTXScale(mtx, 1.0f / 512.0f, 1.0f / 256.0f, 1.0f);
    }
    GXLoadTexMtxImm(mtx, 0x1e, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXLoadPosMtxImm((f32 (*)[4])(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    {
        GXColorLocal fogCol = {0, 0, 0, 0};
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    }
}


extern f64 floor(f64 x);
GXColorLocal HSV2RGB(const GXColorLocal *hsv);

GXColorLocal HSV2RGB(const GXColorLocal *hsv) {
    f32 h = (360.0f * (f32)hsv->r) / 256.0f;
    f32 s = (f32)hsv->g / 255.0f;
    f32 v = (f32)hsv->b / 255.0f;
    s32 hi = (s32)(f32)floor(h / 60.0f);
    f32 f = h / 60.0f - (f32)hi;
    f32 m, n;
    f32 r, g, b;
    GXColorLocal out;

    if ((hi & 1) == 0) {
        f = 1.0f - f;
    }
    m = v * (1.0f - s);
    n = v * (1.0f - s * f);
    switch (hi) {
        case 0:
            r = v; g = n; b = m;
            break;
        case 1:
            r = n; g = v; b = m;
            break;
        case 2:
            r = m; g = v; b = n;
            break;
        case 3:
            r = m; g = n; b = v;
            break;
        case 4:
            r = n; g = m; b = v;
            break;
        case 5:
            r = v; g = m; b = n;
            break;
    }
    out.a = hsv->a;
    out.r = (u8)(255.0f * r);
    out.g = (u8)(255.0f * g);
    out.b = (u8)(255.0f * b);
    return out;
}


extern s32 _ismbblead(s32 c);
extern s32 lbl_8042a378[];

void FontDrawStringCenterMtx(const f32 mtx[3][4], const char *str);
void FontDrawStringCenterMtx(const f32 mtx[3][4], const char *str) {
    f32 posMtx[3][4];
    u8 *cam;
    u16 width;
    f32 x;
    u16 code;

    cam = camGetCurPtr();
    width = (u16)FontGetMessageWidthLine(str, 0);
    x = 0.5f * -(f32)width;
    PSMTXConcat((const f32 (*)[4])(cam + 0x54), mtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);

    while (*str != '\0') {
        if (_ismbblead((s8)*str)) {
            code = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            code = JUTFont_CodeToGlyph((u8)*str++);
        }
        if (fontEdge_805AE990) {
            GXColorLocal c1;
            GXColorLocal c2;
            GXColorLocal saved;
            saved = fontColor_805AE988;
            c1 = lbl_8042a368[0];
            fontColor_805AE988 = c1;
            c1.a = (u8)((c1.a * fontAlpha_805AE98C) / 255);
            GXSetTevColor(1, c1);
            _JUTFont_DrawPos(code, (s16)((s32)x - 2), 0);
            _JUTFont_DrawPos(code, (s16)((s32)x + 2), 0);
            _JUTFont_DrawPos(code, (s16)(s32)x, -2);
            _JUTFont_DrawPos(code, (s16)(s32)x, 2);
            c2 = saved;
            fontColor_805AE988 = c2;
            c2.a = (u8)((c2.a * fontAlpha_805AE98C) / 255);
            GXSetTevColor(1, c2);
        }
        _JUTFont_DrawPos(code, (s16)(s32)x, 0);
        {
            u8 *p = pfh_805AE998;
            u32 count = *(u32 *)(p + 0xc);
            u8 *block = p + 0x20;
            u32 i;
            u8 *found = NULL;
            for (i = 0; i < count; i++) {
                switch (*(u32 *)block) {
                    case 0x57494431U: {
                        u16 st = *(u16 *)(block + 8);
                        if (code >= st && code <= *(u16 *)(block + 0xa)) {
                            found = block + 0xc + ((u32)(code - st) << 1);
                            goto got_width;
                        }
                        break;
                    }
                }
                block += *(u32 *)(block + 4);
            }
        got_width:
            x += (f32)(lbl_8042a378[*(s32 *)(gp + 8)] + found[1]);
        }
    }
}


extern u8 lbl_805173b0[];
extern u8 *lbl_805ae99c;
extern u8 *lbl_805ae9a0;
extern void GXInitTexObj(void *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
void JUTFontSetup(void);

static inline u8 *_fontFindWidth(u16 code) {
    u8 *p = pfh_805AE998;
    u32 count = *(u32 *)(p + 0xc);
    u32 i;
    p += 0x20;
    for (i = 0; i < count; i++) {
        switch (*(u32 *)p) {
            case 0x57494431U: {
                u16 st = *(u16 *)(p + 8);
                if (code >= st && code <= *(u16 *)(p + 0xa)) {
                    return p + 0xc + ((u32)(code - st) << 1);
                }
                break;
            }
        }
        p += *(u32 *)(p + 4);
    }
    return NULL;
}

void JUTFontSetup(void) {
    u8 *p = pfh_805AE998;
    u8 *block = p + 0x20;
    u32 i;
    for (i = 0; i < *(u32 *)(p + 0xc); i++) {
        switch (*(u32 *)block) {
            case 0x494e4631U:
                lbl_805ae99c = block;
                break;
            case 0x474c5931U:
                lbl_805ae9a0 = block;
                break;
            case 0x57494431U:
            case 0x4d415031U:
                break;
        }
        block += *(u32 *)(block + 4);
    }
    GXInitTexObj(lbl_805173b0, lbl_805ae9a0 + 0x20, *(u16 *)(lbl_805ae9a0 + 0x1a), *(u16 *)(lbl_805ae9a0 + 0x1c), 0, 0, 0, 0);
    GXInitTexObjLOD(lbl_805173b0, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    _fontFindWidth(JUTFont_CodeToGlyph(0x20))[1] = 7;
    _fontFindWidth(JUTFont_CodeToGlyph(0x8140))[1] = 9;
    if (*(u32 *)(gp + 8) == 1) {
        _fontFindWidth(JUTFont_CodeToGlyph(0xbc))[1] = 0x13;
        _fontFindWidth(JUTFont_CodeToGlyph(0xbc))[0] = 3;
        _fontFindWidth(JUTFont_CodeToGlyph(0xbd))[1] = 0x13;
        _fontFindWidth(JUTFont_CodeToGlyph(0xbd))[0] = 3;
    }
}

extern const char lbl_80337ab8[];
extern const char *lbl_8042a398[];
extern const char *getSpmarioDVDRoot(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void *DVDMgrOpen(const char *path, s32 a, s32 b);
extern u32 DVDMgrGetLength(void *fp);
extern void *__memAlloc(s32 heap, u32 size);
extern void DVDMgrReadAsync(void *fp, void *buf, u32 len, s32 off, void (*cb)(void));

void fontmgrInit(void);
void fontmgrInit(void) {
    char path[0x80];
    u16 lang = (u16)*(s32 *)((u8 *)gp + 8);
    void *fp;
    u32 len;
    void *buf;
    lbl_805ae994 = 0;
    sprintf(path, lbl_80337ab8, getSpmarioDVDRoot(), lbl_8042a398[lang]);
    fp = DVDMgrOpen(path, 2, 0);
    len = (DVDMgrGetLength(fp) + 0x1f) & ~0x1fU;
    buf = __memAlloc(0, len);
    pfh_805AE998 = (u8 *)buf;
    DVDMgrReadAsync(fp, buf, len, 0, (void (*)(void))func_801a2ec4);
}


extern s32 _ismbblead(s32);
extern const char *msgGetCommand(const char *, char *, char *);
extern int strcmp(const char *, const char *);
extern int sscanf(const char *, const char *, ...);
extern s32 msgIconStr2ID(const char *);
extern void iconGetWidthHight(u16 *, u16 *, u16);
extern s32 lbl_8042a378[];

u16 FontGetMessageWidthLine(const char *str, u16 *outLines);

static inline u8 *_JUTFont_GetWidthEntry_inl(u16 code) {
    u8 *p = pfh_805AE998;
    u32 count = *(u32 *)(p + 0xc);
    u8 *block = p + 0x20;
    u32 i;
    for (i = 0; i < count; i++) {
        switch (*(u32 *)block) {
            case 0x57494431U: {
                u16 start = *(u16 *)(block + 8);
                if (code >= start && code <= *(u16 *)(block + 0xa)) {
                    return block + 0xc + ((u32)(code - start) << 1);
                }
                break;
            }
        }
        block += *(u32 *)(block + 4);
    }
    return 0;
}

static inline u8 _kanjiGetWidth_inl(u16 code) {
    return _JUTFont_GetWidthEntry_inl(code)[1];
}

static inline void _FontDrawColor_inl(GXColorLocal *color) {
    GXColorLocal c = *color;
    fontColor_805AE988 = c;
    c.a = (u8)((c.a * fontAlpha_805AE98C) / 0xff);
    GXSetTevColor(1, c);
}

u16 FontGetMessageWidthLine(const char *str, u16 *outLines) {
    char cmd[0x80];
    char arg[0x80];
    u16 glyph;
    u16 maxW = 0;
    u16 curW = 0;
    u16 lines = 0;
    while (*str != '\0') {
        glyph = 0xffff;
        if (_ismbblead(*str) != 0) {
            glyph = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            switch (*str) {
                case '\n':
                    if (maxW < curW) {
                        maxW = curW;
                    }
                    curW = 0;
                    lines++;
                    str++;
                    break;
                case '<':
                    str = msgGetCommand(str + 1, cmd, arg);
                    if (strcmp(cmd, lbl_80337ab8 + 0x24) == 0) {
                        char iconName[0x20];
                        s32 iconId;
                        s32 unk18, unk14, xOff;
                        f32 scale;
                        u16 w, h;
                        camGetCurPtr();
                        if (arg[0] >= '0' && arg[0] <= '9') {
                            sscanf(arg, lbl_80337ab8 + 0x29, &iconId, &scale, &unk18, &unk14, &xOff);
                        } else {
                            sscanf(arg, lbl_80337ab8 + 0x34, iconName, &scale, &unk18, &unk14, &xOff);
                            iconId = msgIconStr2ID(iconName);
                            if (iconId < 0) {
                                iconId = 0x1b6;
                            }
                        }
                        iconGetWidthHight(&w, &h, (u16)iconId);
                        curW = (u16)((f32)curW + ((f32)(w + 2) * scale + (f32)xOff));
                    } else if (cmd[0] == 'R') {
                        break;
                    } else if (cmd[0] == '/') {
                        if (cmd[0] == 0x2f72) {
                            break;
                        }
                    }
                    if (*str == '\n') {
                        str++;
                    }
                    break;
                default:
                    glyph = JUTFont_CodeToGlyph((u8)*str++);
                    break;
            }
        }
        if (glyph != 0xffff) {
            curW += _kanjiGetWidth_inl(glyph) + lbl_8042a378[*(s32 *)((u8 *)gp + 8)];
        }
    }
    if (maxW < curW) {
        maxW = curW;
    }
    if (maxW != 0) {
        maxW -= lbl_8042a378[*(s32 *)((u8 *)gp + 8)];
    }
    if (outLines != 0) {
        *outLines = lines;
    }
    return maxW;
}

void FontDrawStringVecPitch(VecLocal *pos, const char *str, f32 pitch) {
    char cmd[0x80];
    char arg[0x80];
    f32 mvMtx[3][4];
    f32 scaleMtx[3][4];
    u8 *cam = (u8 *)camGetCurPtr();
    f32 x = pos->x;
    PSMTXScale(scaleMtx, lbl_805173a0.x, lbl_805173a0.y, lbl_805173a0.z);
    while (*str != '\0') {
        u16 glyph = 0xffff;
        if (_ismbblead(*str) != 0) {
            glyph = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            switch (*str) {
                case '<':
                    str = msgGetCommand(str + 1, cmd, arg);
                    break;
                default:
                    glyph = JUTFont_CodeToGlyph((u8)*str++);
                    break;
            }
        }
        if (glyph != 0xffff) {
            u8 w = _kanjiGetWidth_inl(glyph);
            f32 drawX;
            if (pitch < 0.0f) {
                drawX = x;
            } else {
                drawX = x + lbl_805173a0.x * (0.5f * (pitch - (f32)w));
            }
            PSMTXTransApply(scaleMtx, mvMtx, drawX, pos->y, pos->z);
            PSMTXConcat((const f32 (*)[4])(cam + 0x54), mvMtx, mvMtx);
            GXLoadPosMtxImm(mvMtx, 0);
            if (fontEdge_805AE990 != 0) {
                GXColorLocal saved = fontColor_805AE988;
                _FontDrawColor_inl(&lbl_8042a368[0]);
                _JUTFont_DrawPos(glyph, -2, 0);
                _JUTFont_DrawPos(glyph, 2, 0);
                _JUTFont_DrawPos(glyph, 0, -2);
                _JUTFont_DrawPos(glyph, 0, 2);
                _FontDrawColor_inl(&saved);
            }
            _JUTFont_DrawPos(glyph, 0, 0);
            if (pitch < 0.0f) {
                x += lbl_805173a0.x * (f32)(w + lbl_8042a378[*(s32 *)((u8 *)gp + 8)]);
            } else {
                x += pitch * lbl_805173a0.x;
            }
        }
    }
}


void FontDrawStringMtx(const f32 mtx[3][4], const char *str);
void FontDrawStringMtx(const f32 mtx[3][4], const char *str) {
    char cmd[0x80];
    char arg[0x80];
    f32 posMtx[3][4];
    u8 *cam;
    f32 x;
    f32 y;
    u16 glyph;

    cam = (u8 *)camGetCurPtr();
    x = 0.0f;
    y = 0.0f;
    PSMTXConcat((const f32 (*)[4])(cam + 0x54), mtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);

    while (*str != '\0') {
        glyph = 0xffff;
        if (_ismbblead(*str) != 0) {
            glyph = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            switch (*str) {
                case '\n':
                    y -= 28.0f;
                    x = 0.0f;
                    str++;
                    break;
                case '<':
                    str = msgGetCommand(str + 1, cmd, arg);
                    if (cmd[0] == 'R') {
                        break;
                    } else if (cmd[0] == '/') {
                        if (cmd[0] == 0x2f72) {
                            break;
                        }
                    }
                    if (*str == '\n') {
                        str++;
                    }
                    break;
                default:
                    glyph = JUTFont_CodeToGlyph((u8)*str++);
                    break;
            }
        }
        if (glyph != 0xffff) {
            if (fontEdge_805AE990 != 0) {
                GXColorLocal saved = fontColor_805AE988;
                _FontDrawColor_inl(&lbl_8042a368[0]);
                _JUTFont_DrawPos(glyph, (s16)((s32)x - 2), (s16)(s32)y);
                _JUTFont_DrawPos(glyph, (s16)((s32)x + 2), (s16)(s32)y);
                _JUTFont_DrawPos(glyph, (s16)(s32)x, (s16)((s32)y - 2));
                _JUTFont_DrawPos(glyph, (s16)(s32)x, (s16)((s32)y + 2));
                _FontDrawColor_inl(&saved);
            }
            _JUTFont_DrawPos(glyph, (s16)(s32)x, (s16)(s32)y);
            x += (f32)(_kanjiGetWidth_inl(glyph) + lbl_8042a378[*(s32 *)((u8 *)gp + 8)]);
        }
    }
}


extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
extern s32 irand(s32 max);
extern u8 lbl_805b3cc1;
extern u8 lbl_805b3cc2;
extern u8 lbl_805b3cc3;

static inline void _gxPos3s16(s16 x, s16 y, s16 z) {
    *(volatile s16 *)0xcc008000 = x;
    *(volatile s16 *)0xcc008000 = y;
    *(volatile s16 *)0xcc008000 = z;
}

static inline void _gxColor4u8(u8 r, u8 g, u8 b, u8 a) {
    *(volatile u8 *)0xcc008000 = r;
    *(volatile u8 *)0xcc008000 = g;
    *(volatile u8 *)0xcc008000 = b;
    *(volatile u8 *)0xcc008000 = a;
}

static inline void _gxTex2s16(s16 s, s16 t) {
    *(volatile s16 *)0xcc008000 = s;
    *(volatile s16 *)0xcc008000 = t;
}

static inline void _gxTex2u8(u8 s, u8 t) {
    *(volatile u8 *)0xcc008000 = s;
    *(volatile u8 *)0xcc008000 = t;
}

void _JUTFont_DrawPos(u32 code, s32 x, s32 y) {
    u8 *p = pfh_805AE998;
    u32 count = *(u32 *)(p + 0xc);
    u8 *block = p + 0x20;
    u8 *wEntry = 0;
    u32 i;
    for (i = 0; i < count; i++) {
        if (*(u32 *)block == 0x57494431U) {
            u16 start = *(u16 *)(block + 8);
            if (code >= start && code <= *(u16 *)(block + 0xa)) {
                wEntry = block + 0xc + ((code - start) << 1);
                break;
            }
        }
        block += *(u32 *)(block + 4);
    }
    {
        u8 *gl = lbl_805ae9a0;
        u8 left = wEntry[0];
        u8 width = wEntry[1];
        s32 idx = (s32)(code - *(u16 *)(gl + 8));
        s32 cols = *(u16 *)(gl + 0x16);
        s32 rows = *(u16 *)(gl + 0x18);
        s32 row = idx / cols;
        s32 col = idx % cols;
        s32 rowInSheet = row % rows;
        f32 cellW = (f32)*(u16 *)(gl + 0xc);
        f32 cellH = (f32)*(u16 *)(gl + 0xe);
        f32 hMinus2 = cellH - 2.0f;
        f32 scale = 1.0f;
        f32 scaledH = hMinus2 * scale;
        f32 fLeft = (f32)left;
        f32 fWidth = (f32)width;
        f32 u0 = (f32)col * cellW + fLeft;
        f32 v0 = (f32)rowInSheet * cellH;
        f32 scaledW = fWidth * scale;
        u8 rndX, rndX2, rndY, rndY2;
        s16 yTop, yBot, xRight;
        s16 u0s, u1s, v0s, v1s;
        u8 hueOff, hueL, hueR;
        GXColorLocal hsv;
        GXColorLocal t1, t2, t3, t4;
        GXColorLocal c1, c2, c3, c4;

        GXBegin(0x80, 0, 4);
        rndX = (u8)irand(0x40);
        rndX2 = (u8)((f32)rndX + scaledW);
        rndY = (u8)irand(0x40);
        yTop = (s16)(y - 2);
        v0s = (s16)(2.0f + v0);
        u0s = (s16)u0;
        u1s = (s16)(u0 + fWidth);
        v1s = (s16)((f32)(u16)v0s + hMinus2);
        xRight = (s16)((f32)x + scaledW);
        yBot = (s16)((f32)yTop - scaledH);
        rndY2 = (u8)((f32)rndY + scaledH);
        hueOff = (u8)(x - ((*(u32 *)(gp + 0x14) * 2U) & 0xffU));
        hueL = (u8)(x + hueOff);
        hueR = (u8)(xRight + hueOff);

        hsv.g = lbl_805b3cc1;
        hsv.b = lbl_805b3cc2;
        hsv.a = lbl_805b3cc3;

        _gxPos3s16((s16)x, yTop, 0);
        hsv.r = hueL;
        t1 = hsv;
        c1 = HSV2RGB(&t1);
        _gxColor4u8(c1.r, c1.g, c1.b, c1.a);
        _gxTex2s16(u0s, v0s);
        _gxTex2u8(rndX, rndY);

        _gxPos3s16(xRight, yTop, 0);
        hsv.r = hueR;
        t2 = hsv;
        c2 = HSV2RGB(&t2);
        _gxColor4u8(c2.r, c2.g, c2.b, c2.a);
        _gxTex2s16(u1s, v0s);
        _gxTex2u8(rndX2, rndY);

        _gxPos3s16(xRight, yBot, 0);
        hsv.r = hueR;
        t3 = hsv;
        c3 = HSV2RGB(&t3);
        _gxColor4u8(c3.r, c3.g, c3.b, c3.a);
        _gxTex2s16(u1s, v1s);
        _gxTex2u8(rndX2, rndY2);

        _gxPos3s16((s16)x, yBot, 0);
        hsv.r = hueL;
        t4 = hsv;
        c4 = HSV2RGB(&t4);
        _gxColor4u8(c4.r, c4.g, c4.b, c4.a);
        _gxTex2s16(u0s, v1s);
        _gxTex2u8(rndX, rndY2);
    }
}



extern int strcmp(const char *a, const char *b);
extern int sscanf(const char *str, const char *fmt, ...);
extern s32 msgIconStr2ID(const char *name);
extern void iconGetWidthHight(u16 *w, u16 *h, u16 iconId);
extern void PSMTXMultVec(const f32 mtx[3][4], const VecLocal *src, VecLocal *dst);
extern void iconDispGxAlpha(VecLocal *pos, s32 flags, u16 iconId, f32 scale, u8 alpha);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);

void FontDrawMessageMtx(const f32 mtx[3][4], const char *str);
static inline void _FontDrawStart_alpha_rel(u8 alpha) {
    GXColorLocal c = lbl_8042a368[0];
    VecLocal scale = *(VecLocal *)((u8 *)lbl_8042a368 + 0x50);
    fontColor_805AE988 = c;
    fontAlpha_805AE98C = alpha;
    lbl_805173a0 = scale;
    fontEdge_805AE990 = 0;
    c.a = (u8)((c.a * alpha) / 0xff);
    JUTFont_DrawStart(c);
}

void FontDrawMessageMtx(const f32 mtx[3][4], const char *str) {
    char cmd[0x80];
    char arg[0x80];
    f32 posMtx[3][4];
    f32 transMtx[3][4];
    char iconName[0x20];
    VecLocal pos;
    s32 iconId;
    s32 offX;
    s32 offY;
    s32 advance;
    f32 iconScale;
    u16 iconW;
    u16 iconH;
    u8 *cam = (u8 *)camGetCurPtr();
    f32 zeroF = 0.0f;
    s32 x = 0;
    s32 y = 0;
    u16 glyph;

    while (*str != '\0') {
        glyph = 0xffff;
        if (_ismbblead(*str) != 0) {
            glyph = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            switch (*str) {
                case '\n':
                    str++;
                    y -= 28;
                    x = (s32)zeroF;
                    break;
                case '<':
                    str = msgGetCommand(str + 1, cmd, arg);
                    if (strcmp(cmd, lbl_80337ab8 + 0xf) == 0) {
                        static const GXColorLocal red = { 0xe0, 0x00, 0x00, 0xff };
                        _FontDrawColor_inl((GXColorLocal *)&red);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x13) == 0) {
                        _FontDrawColor_inl(&lbl_8042a368[0]);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x24) == 0) {
                        camGetCurPtr();
                        if (arg[0] >= '0' && arg[0] <= '9') {
                            sscanf(arg, lbl_80337ab8 + 0x29, &iconId, &iconScale, &offX, &offY, &advance);
                        } else {
                            sscanf(arg, lbl_80337ab8 + 0x34, iconName, &iconScale, &offX, &offY, &advance);
                            iconId = msgIconStr2ID(iconName);
                            if (iconId < 0) {
                                iconId = 0x1b6;
                            }
                        }
                        iconGetWidthHight(&iconW, &iconH, (u16)iconId);
                        pos.x = (f32)offX + (0.5f * (f32)iconW * iconScale + (f32)x);
                        pos.y = (f32)offY + ((f32)y - (f32)iconH * iconScale);
                        pos.z = 0.0f;
                        PSMTXMultVec(mtx, &pos, &pos);
                        iconDispGxAlpha(&pos, 0x10, (u16)iconId, iconScale, fontAlpha_805AE98C);
                        _FontDrawStart_alpha_rel(fontAlpha_805AE98C);
                        _FontDrawColor_inl(&fontColor_805AE988);
                        x = (s32)((f32)x + ((f32)(iconW + 2) * iconScale + (f32)advance));
                    } else if (cmd[0] == 'R') {
                        break;
                    } else if (cmd[0] == '/') {
                        if (cmd[0] == 0x2f72) {
                            break;
                        }
                    }
                    if (*str == '\n') {
                        str++;
                    }
                    break;
                default:
                    glyph = JUTFont_CodeToGlyph((u8)*str++);
                    break;
            }
        }
        if (glyph != 0xffff) {
            PSMTXTrans(transMtx, (f32)x, (f32)y, 0.0f);
            PSMTXConcat((const f32 (*)[4])(cam + 0x54), mtx, posMtx);
            PSMTXConcat(posMtx, transMtx, posMtx);
            GXLoadPosMtxImm(posMtx, 0);
            if (fontEdge_805AE990 != 0) {
                GXColorLocal saved = fontColor_805AE988;
                _FontDrawColor_inl(&lbl_8042a368[0]);
                _JUTFont_DrawPos(glyph, -2, 0);
                _JUTFont_DrawPos(glyph, 2, 0);
                _JUTFont_DrawPos(glyph, 0, -2);
                _JUTFont_DrawPos(glyph, 0, 2);
                _FontDrawColor_inl(&saved);
            }
            _JUTFont_DrawPos(glyph, 0, 0);
            x += _kanjiGetWidth_inl(glyph) + ((s32 *)((u8 *)lbl_8042a368 + 0x10))[*(s32 *)((u8 *)gp + 8)];
        }
    }
}


void FontDrawMessage(s32 x, s32 y, const char *str);
void FontDrawMessage(s32 x, s32 y, const char *str) {
    char cmd[0x80];
    char arg[0x80];
    char iconName[0x20];
    VecLocal pos;
    GXColorLocal col;
    s32 iconId;
    s32 offX;
    s32 offY;
    s32 advance;
    f32 iconScale;
    u16 iconW;
    u16 iconH;
    s32 curX = x;
    u16 glyph;

    while (*str != '\0') {
        glyph = 0xffff;
        if (_ismbblead(*str) != 0) {
            glyph = JUTFont_CodeToGlyph(*(const u16 *)str);
            str += 2;
        } else {
            switch (*str) {
                case '\n':
                    str++;
                    y -= 28;
                    curX = x;
                    break;
                case '<':
                    str = msgGetCommand(str + 1, cmd, arg);
                    if (strcmp(cmd, lbl_80337ab8 + 0xf) == 0) {
                        static const GXColorLocal red = { 0xe0, 0x00, 0x00, 0xff };
                        _FontDrawColor_inl((GXColorLocal *)&red);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x13) == 0) {
                        _FontDrawColor_inl(&lbl_8042a368[0]);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x18) == 0) {
                        sscanf(arg, lbl_80337ab8 + 0x1c, &col);
                        _FontDrawColor_inl(&col);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x1f) == 0) {
                        _FontDrawColor_inl(&lbl_8042a368[0]);
                    } else if (strcmp(cmd, lbl_80337ab8 + 0x24) == 0) {
                        camGetCurPtr();
                        if (arg[0] >= '0' && arg[0] <= '9') {
                            sscanf(arg, lbl_80337ab8 + 0x29, &iconId, &iconScale, &offX, &offY, &advance);
                        } else {
                            sscanf(arg, lbl_80337ab8 + 0x34, iconName, &iconScale, &offX, &offY, &advance);
                            iconId = msgIconStr2ID(iconName);
                            if (iconId < 0) {
                                iconId = 0;
                            }
                        }
                        iconGetWidthHight(&iconW, &iconH, (u16)iconId);
                        pos.x = (f32)offX + (0.5f * (f32)iconW * iconScale + (f32)curX);
                        pos.y = (f32)offY + ((f32)y - (f32)iconH * iconScale);
                        pos.z = 0.0f;
                        iconDispGxAlpha(&pos, 0x10, (u16)iconId, iconScale, fontAlpha_805AE98C);
                        _FontDrawStart_alpha_rel(fontAlpha_805AE98C);
                        _FontDrawColor_inl(&fontColor_805AE988);
                        curX = (s32)((f32)curX + ((f32)(iconW + 2) * iconScale + (f32)advance));
                    } else if (cmd[0] == 'R') {
                        break;
                    } else if (cmd[0] == '/') {
                        if (cmd[0] == 0x2f72) {
                            break;
                        }
                    }
                    if (*str == '\n') {
                        str++;
                    }
                    break;
                default:
                    glyph = JUTFont_CodeToGlyph((u8)*str++);
                    break;
            }
        }
        if (glyph != 0xffff) {
            if (fontEdge_805AE990 != 0) {
                GXColorLocal saved = fontColor_805AE988;
                _FontDrawColor_inl(&lbl_8042a368[0]);
                _JUTFont_DrawPos(glyph, (s16)((s16)curX - 2), (s16)y);
                _JUTFont_DrawPos(glyph, (s16)((s16)curX + 2), (s16)y);
                _JUTFont_DrawPos(glyph, (s16)curX, (s16)((s16)y - 2));
                _JUTFont_DrawPos(glyph, (s16)curX, (s16)((s16)y + 2));
                _FontDrawColor_inl(&saved);
            }
            _JUTFont_DrawPos(glyph, (s16)curX, (s16)y);
            curX += _kanjiGetWidth_inl(glyph) + ((s32 *)((u8 *)lbl_8042a368 + 0x10))[*(s32 *)((u8 *)gp + 8)];
        }
    }
}

#ifdef __cplusplus
}
#endif
