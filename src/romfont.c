#include <common.h>
#include <msl/stdarg.h>
#include <msl/stdio.h>

extern "C" {

typedef struct
{
    f32 x, y, z;
} Vec3;

typedef f32 Mtx34[3][4];

void C_MTXLookAt(Mtx34 m, const Vec3 * camPos, const Vec3 * camUp, const Vec3 * target);
void PSMTXTrans(Mtx34 m, f32 xT, f32 yT, f32 zT);
void PSMTXScale(Mtx34 m, f32 xS, f32 yS, f32 zS);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);

typedef struct
{
    u32 flags;
    s32 fps;
    s32 language;
} SpmarioGlobals;

extern SpmarioGlobals * gp;
void * __memAlloc(s32 heap, u32 size);
void __memFree(s32 heap, void * ptr);

typedef struct
{
    u8 r, g, b, a;
} GXColor;

typedef struct
{
    u8 unknown_0x0[0x20];
} GXTexObj;

typedef struct
{
    u8 image[0x120];
    u16 character;
    u16 width;
    u8 unknown_0x124[0x140 - 0x124];
} RomfontEntry;

typedef struct
{
    RomfontEntry * entries;
    s32 entryCount;
    s32 useSJIS;
} RomfontWork;

extern const char ** lbl_8042a530[];

u16 OSGetFontEncode(void);
BOOL OSLoadFont(void * fontData, void * temp);
char * OSGetFontTexel(const char * str, void * image, s32 pos, s32 stride, s32 * width);
void DCFlushRange(void * addr, u32 nBytes);

void GXSetCullMode(u32 mode);
void GXClearVtxDesc(void);
void GXSetVtxDesc(u32 attr, u32 type);
void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);
void GXSetBlendMode(u32 type, u32 src_factor, u32 dst_factor, u32 op);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
void GXSetZMode(u8 compare_enable, u32 func, u8 update_enable);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(u32 chan, u8 enable, u32 amb_src, u32 mat_src, u32 light_mask, u32 diff_fn, u32 attn_fn);
void GXSetChanMatColor(u32 chan, GXColor mat_color);
void GXSetNumTevStages(u8 nStages);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevOp(u32 id, u32 mode);
void GXSetTevDirect(u32 stage);
void GXSetNumTexGens(u8 nTexGens);
void GXSetTexCoordGen2(u32 dst_coord, u32 func, u32 src_param, u32 mtx, u8 normalize, u32 postmtx);
void GXLoadPosMtxImm(const Mtx34 mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXInitTexObj(GXTexObj * obj, void * image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
void GXInitTexObjLOD(GXTexObj * obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
void GXLoadTexObj(const GXTexObj * obj, u32 id);
void GXBegin(u8 type, u32 vtxfmt, u16 nverts);

const char * romFontGetMessage(s32 id);
void romFontInit(void);
void romFontMake(void);
void romFontPrintGX(f32 x, f32 y, f32 scale, const GXColor * colour, const char * msg, ...);
s32 romFontGetWidth(const char * message);

static RomfontWork work;
static RomfontWork * wp = &work;

#ifdef TARGET_PC
extern void GXPosition3s16(s16 x, s16 y, s16 z);
extern void GXTexCoord2s16(s16 s, s16 t);
#else
static inline void GXPosition3s16(s16 x, s16 y, s16 z)
{
    volatile s16 * wg = (volatile s16 *)0xCC008000;
    *wg = x;
    *wg = y;
    *wg = z;
}

static inline void GXTexCoord2s16(s16 s, s16 t)
{
    volatile s16 * wg = (volatile s16 *)0xCC008000;
    *wg = s;
    *wg = t;
}
#endif

static RomfontEntry * findEntry(u16 ch)
{
    RomfontEntry * entries = wp->entries;
    s32 count = wp->entryCount;
    RomfontEntry * p = entries;
    s32 i;
    for (i = 0; i < count; i++, p++)
    {
        if (p->character == ch)
        {
            return p;
        }
    }
    return entries;
}

const char * romFontGetMessage(s32 id)
{
    if (wp->useSJIS != 0 && gp->language == 0)
    {
        return lbl_8042a530[1][id];
    }
    return lbl_8042a530[gp->language][id];
}

void romFontInit(void)
{
    wp->entries = NULL;
    wp->entryCount = 0;
    if (OSGetFontEncode() == 1)
    {
        wp->useSJIS = 0;
    }
    else
    {
        wp->useSJIS = 1;
    }
    romFontMake();
}

void romFontMake(void)
{
    u16 chars[0x87] = {
        0x000A, 0x0020, 0x0022, 0x0027, 0x002C, 0x002D, 0x002E, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045,
        0x0046, 0x0047, 0x0049, 0x004C, 0x004D, 0x004E, 0x004F, 0x0050, 0x0052, 0x0053, 0x0054, 0x0055,
        0x0056, 0x0057, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006B,
        0x006C, 0x006D, 0x006E, 0x006F, 0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077,
        0x0078, 0x0079, 0x007A, 0x00E1, 0x00E8, 0x00E9, 0x00F3, 0x8141, 0x8142, 0x815B, 0x8276, 0x8289,
        0x82A2, 0x82A4, 0x82A8, 0x82A9, 0x82AA, 0x82AB, 0x82AD, 0x82AF, 0x82B3, 0x82B5, 0x82B9, 0x82BD,
        0x82BE, 0x82C1, 0x82C2, 0x82C4, 0x82C5, 0x82C9, 0x82CC, 0x82CD, 0x82DC, 0x82DD, 0x82DF, 0x82E7,
        0x82E8, 0x82E9, 0x82EA, 0x82ED, 0x82F0, 0x82F1, 0x8342, 0x8343, 0x8346, 0x8347, 0x8349, 0x834E,
        0x8351, 0x8352, 0x8357, 0x8358, 0x835A, 0x835E, 0x8362, 0x8366, 0x8367, 0x8370, 0x8379, 0x837B,
        0x837D, 0x8380, 0x8382, 0x8389, 0x838A, 0x838D, 0x8393, 0x88B5, 0x899F, 0x8CB9, 0x8D87, 0x8E77,
        0x8EA6, 0x8EE6, 0x8F5D, 0x8F6F, 0x8F91, 0x8FEA, 0x90B6, 0x90E0, 0x91B1, 0x91CC, 0x9364, 0x93C7,
        0x94AD, 0x967B, 0x96BE,
    };
    void * fontData;
    void * tempBuf;
    s32 i;
    RomfontEntry * entry;
    char str[8];
    s32 width;

    if (OSGetFontEncode() == 1)
    {
        fontData = __memAlloc(1, 0x90ee4);
        tempBuf = __memAlloc(1, 0x4d000);
    }
    else
    {
        fontData = __memAlloc(1, 0x10120);
        tempBuf = __memAlloc(1, 0x3000);
    }
    OSLoadFont(fontData, tempBuf);

    wp->entryCount = 0x87;
    wp->entries = (RomfontEntry *)__memAlloc(0, (u32)(wp->entryCount * (s32)sizeof(RomfontEntry)));
    entry = wp->entries;
    for (i = 0; i < wp->entryCount; i++)
    {
        if (chars[i] < 0x100)
        {
            str[0] = (char)chars[i];
            str[1] = '\0';
        }
        else
        {
            *(u16 *)str = chars[i];
            str[2] = '\0';
        }
        OSGetFontTexel(str, entry->image, 0, 6, &width);
        entry->character = chars[i];
        entry->width = (u16)width;
        entry++;
    }
    DCFlushRange(wp->entries, (u32)(wp->entryCount * (s32)sizeof(RomfontEntry)));
    __memFree(1, tempBuf);
    __memFree(1, fontData);
}

void romFontPrintGX(f32 x, f32 y, f32 scale, const GXColor * colour, const char * msg, ...)
{
    char buf[1024];
    Mtx34 mvMtx;
    Mtx34 scaleMtx;
    Mtx34 viewMtx;
    GXTexObj texObj;
    s32 idx = 0;
    s32 curX = 0;
    s32 curY = 0;
    Vec3 target = { 0.0f, 0.0f, 0.0f };
    Vec3 up = { 0.0f, 1.0f, 0.0f };
    Vec3 pos = { 0.0f, 0.0f, 100.0f };
    va_list args;
    RomfontEntry * entry;

    va_start(args, msg);
    vsprintf(buf, msg, args);
    va_end(args);

    C_MTXLookAt(viewMtx, &pos, &up, &target);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(4, *colour);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetTevDirect(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    PSMTXTrans(mvMtx, x, y, 0.0f);
    PSMTXScale(scaleMtx, scale, scale, scale);
    PSMTXConcat(mvMtx, scaleMtx, mvMtx);
    PSMTXConcat(viewMtx, mvMtx, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    GXSetCurrentMtx(0);

    {
        char * p = buf;
        while (1)
        {
            u8 c1 = (u8)p[idx];
            u16 c2 = *(u16 *)&p[idx];
        if (wp->useSJIS != 0)
        {
            if (c1 == '\n')
            {
                curX = 0;
                curY -= 24;
                idx++;
                continue;
            }
            if (c1 == '\0')
            {
                break;
            }
            entry = findEntry(c1);
            idx++;
        }
        else
        {
            if ((c1 >= 0x20 && c1 < 0x80) || c1 >= 0xe0)
            {
                entry = findEntry(c1);
                idx++;
            }
            else if ((c1 >= 0x80 && c1 < 0xa0) || c1 >= 0xe0)
            {
                entry = findEntry(c2);
                idx += 2;
            }
            else if (c1 == '\0')
            {
                break;
            }
            else if (c1 == '\n')
            {
                curX = 0;
                curY -= 24;
                idx++;
                continue;
            }
            else
            {
                entry = wp->entries;
                idx++;
            }
        }

        GXInitTexObj(&texObj, entry->image, 24, 24, 0, 0, 0, 0);
        GXInitTexObjLOD(&texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        GXLoadTexObj(&texObj, 0);
        GXBegin(0x80, 0, 4);
        GXPosition3s16((s16)curX, (s16)((s16)curY + 24), 0);
        GXTexCoord2s16(0, 0);
        GXPosition3s16((s16)((s16)curX + 24), (s16)((s16)curY + 24), 0);
        GXTexCoord2s16(1, 0);
        GXPosition3s16((s16)((s16)curX + 24), (s16)curY, 0);
        GXTexCoord2s16(1, 1);
        GXPosition3s16((s16)curX, (s16)curY, 0);
        GXTexCoord2s16(0, 1);
        curX += entry->width;
        }
    }
}

s32 romFontGetWidth(const char * message)
{
    s32 curWidth = 0;
    s32 idx = 0;
    s32 maxWidth = 0;
    RomfontEntry * entry;
    s32 isSJIS = (wp->useSJIS == 0);

    while (1)
    {
        u8 c1 = (u8)message[idx];
        u16 c2 = *(u16 *)&message[idx];
        if (!isSJIS)
        {
            if (c1 == '\0')
            {
                if (maxWidth < curWidth)
                {
                    maxWidth = curWidth;
                }
                break;
            }
            if (c1 == '\n')
            {
                if (maxWidth < curWidth)
                {
                    maxWidth = curWidth;
                }
                curWidth = 0;
                idx++;
            }
            else
            {
                entry = findEntry(c1);
                idx++;
            }
        }
        else
        {
            if ((c1 >= 0x20 && c1 < 0x80) || c1 >= 0xe0)
            {
                entry = findEntry(c1);
                idx++;
            }
            else if ((c1 >= 0x80 && c1 < 0xa0) || c1 >= 0xe0)
            {
                entry = findEntry(c2);
                idx += 2;
            }
            else if (c1 == '\0')
            {
                if (maxWidth < curWidth)
                {
                    maxWidth = curWidth;
                }
                break;
            }
            else if (c1 == '\n')
            {
                if (maxWidth < curWidth)
                {
                    maxWidth = curWidth;
                }
                curWidth = 0;
                idx++;
            }
            else
            {
                idx++;
            }
        }
        curWidth += entry->width;
    }

    return maxWidth;
}

}
