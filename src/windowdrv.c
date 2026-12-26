#define GXSetTexCoordGen2 _hdr_GXSetTexCoordGen2
#define GXGetTexObjWidth _hdr_GXGetTexObjWidth
#define GXGetTexObjHeight _hdr_GXGetTexObjHeight
#define GXLoadTexObj _hdr_GXLoadTexObj
#define GXSetTevColorIn _hdr_GXSetTevColorIn
#define GXSetTevAlphaIn _hdr_GXSetTevAlphaIn
#define GXSetTevColorOp _hdr_GXSetTevColorOp
#define GXSetTevAlphaOp _hdr_GXSetTevAlphaOp
#define GXSetTevColor _hdr_GXSetTevColor
#define GXLoadTexMtxImm _hdr_GXLoadTexMtxImm
#define PSMTXConcat _hdr_PSMTXConcat
#define PSMTXRotRad _hdr_PSMTXRotRad
#define C_MTXLightOrtho _hdr_C_MTXLightOrtho
#define sptextureGet _hdr_sptextureGet
#define gxsubDrawQuad _hdr_gxsubDrawQuad
#define func_80038b08 _hdr_func_80038b08
#define func_80038cc0 _hdr_func_80038cc0
#define func_80038fb8 _hdr_func_80038fb8
#define func_800393c8 _hdr_func_800393c8
#define func_80039b80 _hdr_func_80039b80
#define func_80039d40 _hdr_func_80039d40
#define windowDispGX_Kanban _hdr_windowDispGX_Kanban
#define windowDispGX_ItemBox _hdr_windowDispGX_ItemBox
#define windowDispGX2_Waku_col _hdr_windowDispGX2_Waku_col

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/gxsub.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <msl/math.h>
#include <msl/string.h>

#undef GXSetTexCoordGen2
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXLoadTexObj
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColor
#undef GXLoadTexMtxImm
#undef PSMTXConcat
#undef PSMTXRotRad
#undef C_MTXLightOrtho
#undef sptextureGet
#undef gxsubDrawQuad
#undef func_80038b08
#undef func_80038cc0
#undef func_80038fb8
#undef func_800393c8
#undef func_80039b80
#undef func_80039d40
#undef windowDispGX_Kanban
#undef windowDispGX_ItemBox
#undef windowDispGX2_Waku_col

extern "C" {

void GXSetTexCoordGen2(u32 dst_coord, u32 func, u32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
u16 GXGetTexObjWidth(const GXTexObj * obj);
u16 GXGetTexObjHeight(const GXTexObj * obj);
void GXLoadTexObj(const GXTexObj * obj, u32 id);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg);
void GXSetTevColor(u32 id, GXColor color);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, u32 type);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void C_MTXLightOrtho(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void sptextureGet(s32 id, GXTexObj * out);
void gxsubDrawQuad(f32 x, f32 y, f32 width, f32 height, GXColor colour);
void func_80038b08();
void func_80038cc0();
void func_80038fb8(s32 texId, f32 x, f32 y, f32 width, f32 height);
void func_800393c8(s32 tex1, s32 tex2, f32 x, f32 y, f32 width, f32 height, f32 scroll);
void func_80039b80(u8 alpha, f32 x, f32 y, f32 width, f32 height);
void func_80039d40(s32 type, u32 flags, u8 alpha, s32 isBg, f32 x, f32 y, f32 width, f32 height,
                   f32 targetX, f32 targetY);
void windowDispGX_Kanban(s32 type, GXColor colour, f32 x, f32 y, f32 width, f32 height);
void windowDispGX_ItemBox(Unk unused, GXColor colour, f32 x, f32 y, f32 width, f32 height);
void windowDispGX2_Waku_col(Mtx34 mtx, u32 gxTexMapId, GXColor colour, f32 x, f32 y,
                            f32 width, f32 height, f32 curve);

#ifdef TARGET_PC
void GXPosition3f32(f32 x, f32 y, f32 z);
void GXTexCoord2f32(f32 s, f32 t);
#else
typedef union
{
    volatile u8 u8;
    volatile u16 u16;
    volatile u32 u32;
    volatile s8 s8;
    volatile s16 s16;
    volatile s32 s32;
    volatile f32 f32;
    volatile void * p;
} GXWGPipe;

#define GXWGFifo (*(GXWGPipe *) 0xCC008000)

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t)
{
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}
#endif

// .sbss
static WindowEntry * wp;
static f32 lbl_805ae794;
static f32 lbl_805ae798;
static u32 lbl_805ae79c;

void windowInit()
{
    WindowEntry * entries = (WindowEntry *) __memAlloc(HEAP_MAIN, sizeof(WindowEntry[WINDOW_MAX]));
    wp = entries;
    for (s32 i = 0; i < WINDOW_MAX; i++)
    {
        entries[i].flags = 0;
        entries[i].speakerSp = 0;
    }
}

void windowReInit()
{
    WindowEntry * entries = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++)
    {
        entries[i].flags = 0;
        entries[i].speakerSp = 0;
    }
}

s32 windowEntry(u16 pri)
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) == 0)
        {
            memset(entry, 0, sizeof(*entry));
            entry->flags = 1;
            entry->priority = pri;
            return i;
        }
    }
    return -1;
}

bool windowDelete(WindowEntry * entry)
{
    if (entry->deleteFunc != NULL)
        entry->deleteFunc(entry);

    entry->flags = 0;
    entry->speakerSp = 0;

    return true;
}

bool windowDeleteID(s32 id)
{
    WindowEntry * entry = &wp[id];
    if ((entry->flags & 1) == 0)
        return false;
    else
        return windowDelete(entry);
}

void windowMain()
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->mainFunc != NULL))
            entry->mainFunc(entry);
    }
}

void func_80038b08()
{
    GXSetCullMode(0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 7);
    GXSetZMode(1, 7, 0);
    GXColor fogCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 15, 2, 8, 15);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXSetTevSwapMode(0, 0, 0);
    GXSetCurrentMtx(0);
}

void func_80038cc0()
{
    Mtx34 rotMtx;
    Mtx34 lightMtx;
    GXTexObj tex;

    GXSetCullMode(0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(1, 4, 5, 7);
    GXSetZMode(1, 7, 0);
    GXColor fogCol = { 0xff, 0xff, 0xff, 0xff };
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, &fogCol);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 0, 0x21, 0, 0x7d);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);

    lbl_805ae794 += 0.005f;
    if (lbl_805ae794 > 1.0f)
        lbl_805ae794 -= 1.0f;

    f32 scroll = lbl_805ae794;
    C_MTXLightOrtho(lightMtx, 0.0f, 512.0f, 0.0f, 512.0f, 0.5f, 0.5f, -scroll, -scroll);
    PSMTXRotRad(rotMtx, 'z', 0.7853982f);
    PSMTXConcat(lightMtx, rotMtx, rotMtx);
    GXLoadTexMtxImm(rotMtx, 0x21, 1);

    effGetTexObj(0x22, &tex);
    GXLoadTexObj(&tex, 1);

    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 15, 2, 8, 15);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXSetTevSwapMode(0, 0, 0);

    GXSetTevOrder(1, 1, 1, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 15, 15, 15, 8);
    GXSetTevAlphaIn(1, 7, 7, 7, 0);
    GXSetTevSwapMode(1, 0, 0);

    GXSetCurrentMtx(0);
}

void func_80038fb8(s32 texId, f32 x, f32 y, f32 width, f32 height)
{
    Mtx34 texMtx;
    GXTexObj tex;

    sptextureGet(texId, &tex);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    PSMTXScale(texMtx, fabsf(width) / (f32) GXGetTexObjWidth(&tex),
               fabsf(height) / (f32) GXGetTexObjHeight(&tex), 1.0f);
    GXLoadTexMtxImm(texMtx, 0x1e, 1);
    GXLoadTexObj(&tex, 0);

    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void windowDispGX_Kanban(s32 type, GXColor colour, f32 x, f32 y, f32 width, f32 height)
{
    Mtx34 posMtx;
    Mtx34 scaleMtx;
    CamEntry * cam = camGetCurPtr();

    func_80038b08();
    GXSetTevColor(1, colour);

    PSMTXTrans(posMtx, x, y, 0.0f);
    PSMTXScale(scaleMtx, width / 560.0f, height / 176.0f, 1.0f);
    PSMTXConcat(posMtx, scaleMtx, posMtx);
    PSMTXConcat(cam->viewMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);

    switch (type)
    {
        case 2:
        case 4:
            func_80038fb8(0x1e, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(0x20, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(0x1f, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(0x21, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        case 9:
            func_80038fb8(0x1a, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(0x1c, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(0x1b, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(0x1d, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        case 7:
            func_80038fb8(7, 0.0f, 0.0f, 560.0f, 176.0f);
            break;

        default:
            SPM_ASSERT_NM_(464, 0);
            break;
    }
}

void func_800393c8(s32 tex1, s32 tex2, f32 x, f32 y, f32 width, f32 height, f32 scroll)
{
    Mtx34 scaleMtx;
    Mtx34 transMtx;
    GXTexObj tex0;
    GXTexObj tex1Obj;
    GXTexObj tex2Obj;

    sptextureGet(6, &tex0);
    sptextureGet(tex1, &tex1Obj);
    sptextureGet(tex2, &tex2Obj);

    GXLoadTexObj(&tex0, 0);
    GXLoadTexObj(&tex1Obj, 1);
    GXLoadTexObj(&tex2Obj, 2);

    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    PSMTXTrans(transMtx, scroll + x / (f32) GXGetTexObjWidth(&tex0),
               -y / (f32) GXGetTexObjHeight(&tex0) - scroll, 0.0f);
    PSMTXScale(scaleMtx, fabsf(width) / (f32) GXGetTexObjWidth(&tex0),
               fabsf(height) / (f32) GXGetTexObjHeight(&tex0), 1.0f);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    GXLoadTexMtxImm(transMtx, 0x1e, 1);

    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
    PSMTXScale(scaleMtx, fabsf(width) / (f32) GXGetTexObjWidth(&tex1Obj),
               fabsf(height) / (f32) GXGetTexObjHeight(&tex1Obj), 1.0f);
    GXLoadTexMtxImm(scaleMtx, 0x21, 1);

    GXBegin(0x80, 0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, y - height, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}

void windowDispGX_System(s32 type, u8 alpha, f32 x, f32 y, f32 width, f32 height)
{
    Mtx34 posMtx;
    CamEntry * cam = camGetCurPtr();

    if (lbl_805ae79c != gp->frameCounter)
        lbl_805ae798 += 0.005f;
    lbl_805ae79c = gp->frameCounter;
    if (lbl_805ae798 > 10.0f)
        lbl_805ae798 -= 10.0f;

    func_80038b08();

    GXSetTevColor(1, (GXColor) { 0xff, 0xff, 0xff, alpha });

    GXSetNumTevStages(4);

    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 15, 15, 15, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevSwapMode(0, 0, 0);

    GXSetTevOrder(1, 1, 1, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 15, 15, 15, 0);
    GXSetTevAlphaIn(1, 7, 0, 4, 7);
    GXSetTevSwapMode(1, 0, 0);

    GXSetTevOrder(2, 1, 2, 0xff);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevColorIn(2, 0, 8, 9, 15);
    GXSetTevAlphaIn(2, 7, 7, 7, 0);
    GXSetTevSwapMode(2, 0, 0);

    GXSetTevOrder(3, 0xff, 0xff, 0xff);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevColorIn(3, 15, 0, 2, 15);
    GXSetTevAlphaIn(3, 7, 0, 1, 7);
    GXSetTevSwapMode(3, 0, 0);

    PSMTXTrans(posMtx, x, y, 0.0f);
    PSMTXConcat(cam->viewMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);

    if (type != 13)
    {
        func_800393c8(0x2a, 0x2e, 0.0f, 0.0f, width - 32.0f, height - 32.0f, lbl_805ae798);
        func_800393c8(0x2b, 0x2f, 0.0f, -(height - 32.0f), width - 32.0f, 32.0f, lbl_805ae798);
        func_800393c8(0x2c, 0x30, width - 32.0f, 0.0f, 32.0f, height - 32.0f, lbl_805ae798);
        func_800393c8(0x2d, 0x31, width - 32.0f, -(height - 32.0f), 32.0f, 32.0f, lbl_805ae798);
    }
    else
    {
        func_800393c8(0x3e, 0x42, 0.0f, 0.0f, width - 32.0f, height - 32.0f, 0.0f);
        func_800393c8(0x3f, 0x43, 0.0f, -(height - 32.0f), width - 32.0f, 32.0f, 0.0f);
        func_800393c8(0x40, 0x44, width - 32.0f, 0.0f, 32.0f, height - 32.0f, 0.0f);
        func_800393c8(0x41, 0x45, width - 32.0f, -(height - 32.0f), 32.0f, 32.0f, 0.0f);
    }
}

void func_80039b80(u8 alpha, f32 x, f32 y, f32 width, f32 height)
{
    CamEntry * cam = camGetCurPtr();

    gxsubInit_Cam(cam);
    gxsubDrawQuad(x, y, width, height, (GXColor) { 0x3d, 0x00, 0x89, (u8) ((alpha * 60) / 100) });

    func_80038b08();
    GXSetTevColor(1, (GXColor) { 0xff, 0xff, 0xff, alpha });

    GXLoadPosMtxImm(cam->viewMtx, 0);
    GXSetCurrentMtx(0);

    f32 scaleX = width / 560.0f;
    f32 scaleY = height / 176.0f;
    func_80038fb8(0x3d, x, y, 560.0f * scaleX - 16.0f, 176.0f * scaleY - 16.0f);
    func_80038fb8(0x3d, x + 560.0f * scaleX, y, -16.0f, 176.0f * scaleY - 16.0f);
    func_80038fb8(0x3d, x, y - 176.0f * scaleY, 560.0f * scaleX - 16.0f, -16.0f);
    func_80038fb8(0x3d, x + 560.0f * scaleX, y - 176.0f * scaleY, -16.0f, -16.0f);
}

void func_80039d40(s32 type, u32 flags, u8 alpha, s32 isBg, f32 x, f32 y, f32 width, f32 height,
                   f32 targetX, f32 targetY)
{
    Mtx34 posMtx;
    Mtx34 scaleMtx;
    GXTexObj tex;
    CamEntry * cam = camGetCurPtr();

    GXSetTevColor(1, (GXColor) { 0xff, 0xff, 0xff, alpha });

    PSMTXTrans(posMtx, x, y, 0.0f);
    PSMTXScale(scaleMtx, width / 560.0f, height / 176.0f, 1.0f);
    PSMTXConcat(posMtx, scaleMtx, posMtx);
    PSMTXConcat(cam->viewMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);

    switch (type)
    {
        case 0:
        case 11:
            func_80038fb8(isBg ? 0x0e : 0x0a, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x10 : 0x0c, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(isBg ? 0x0f : 0x0b, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x11 : 0x0d, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        case 12:
            func_80038fb8(isBg ? 0x39 : 0x35, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x3b : 0x37, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(isBg ? 0x3a : 0x36, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x3c : 0x38, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        case 1:
            if (!isBg)
            {
                sptextureGet(5, &tex);
                GXLoadTexObj(&tex, 0);
                PSMTXScale(posMtx, width, height, 1.0f);
                PSMTXTransApply(posMtx, posMtx, x, y, 0.0f);
                PSMTXConcat(cam->viewMtx, posMtx, posMtx);
                GXLoadPosMtxImm(posMtx, 0);
                GXBegin(0x80, 0, 4);
                GXPosition3f32(0.0f, 0.0f, 0.0f);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(1.0f, 0.0f, 0.0f);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(1.0f, -1.0f, 0.0f);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(0.0f, -1.0f, 0.0f);
                GXTexCoord2f32(0.0f, 1.0f);
                GXEnd();
            }
            break;

        case 6:
            func_80038fb8(isBg ? 0x16 : 0x12, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x18 : 0x14, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(isBg ? 0x17 : 0x13, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x19 : 0x15, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        case 8:
            func_80038fb8(isBg ? 0x26 : 0x22, 0.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x28 : 0x24, 72.0f, 0.0f, 416.0f, 136.0f);
            func_80038fb8(isBg ? 0x27 : 0x23, 488.0f, 0.0f, 72.0f, 176.0f);
            func_80038fb8(isBg ? 0x29 : 0x25, 72.0f, -136.0f, 416.0f, 40.0f);
            break;

        default:
            SPM_ASSERT_NM_(742, 0);
            break;
    }

    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);

    if (flags & 1)
    {
        f32 tailBaseX;
        f32 tailTipX;
        f32 tailBaseY;
        f32 tailTipY;

        if (flags & 4)
            tailBaseX = x + 0.7f * width;
        else
            tailBaseX = x + 0.38f * width;

        if (flags & 8)
        {
            tailBaseY = y - 0.175f * height;
            tailTipY = y + 0.225f * height;
            if (tailBaseY >= targetY)
                goto end;
        }
        else
        {
            tailBaseY = y - 0.8f * height;
            tailTipY = y - 1.2f * height;
            if (tailBaseY <= targetY)
                goto end;
        }

        tailTipX = tailBaseX - ((tailBaseX - targetX) * (tailBaseY - tailTipY)) / (tailBaseY - targetY);
        if (targetX >= tailBaseX)
        {
            if (tailTipX > targetX)
                tailTipX = targetX;
        }
        else
        {
            if (tailTipX < targetX)
                tailTipX = targetX;
        }

        switch (type)
        {
            case 0:
            case 1:
            case 6:
            case 11:
            case 12:
            {
                s32 texId = 3;
                if (isBg)
                    texId = 4;
                sptextureGet(texId, &tex);
                GXLoadTexObj(&tex, 0);
                break;
            }

            case 8:
            {
                s32 texId = 8;
                if (isBg)
                    texId = 9;
                sptextureGet(texId, &tex);
                GXLoadTexObj(&tex, 0);
                break;
            }

            default:
                SPM_ASSERT_NM_(793, 0);
                break;
        }

        GXLoadPosMtxImm(cam->viewMtx, 0);
        GXBegin(0x80, 0, 4);
        f32 d = 0.05f;
        f32 x0 = tailBaseX - d * width;
        f32 x1 = tailBaseX + d * width;
        f32 x2 = tailTipX + d * width;
        f32 x3 = tailTipX - d * width;
        GXPosition3f32(x0, tailBaseY, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(x1, tailBaseY, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(x2, tailTipY, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(x3, tailTipY, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
end:
    return;
}

void windowDispGX_Message(s32 type, Unk flags, u8 alpha, f32 x, f32 y, f32 width, f32 height,
                          f32 targetX, f32 targetY)
{
    func_80038b08();
    switch (type)
    {
        case 1:
            func_80039d40(type, flags, alpha, 1, x, y, width, height, targetX, targetY);
            func_80039d40(type, flags, alpha, 0, x, y, width, height, targetX, targetY);
            break;

        case 11:
        case 12:
            func_80038cc0();
            func_80039d40(type, flags, alpha, 1, x, y, width, height, targetX, targetY);
            func_80038b08();
            func_80039d40(type, flags, alpha, 0, x, y, width, height, targetX, targetY);
            break;

        default:
            func_80039d40(type, flags, alpha, 1, x, y, width, height, targetX, targetY);
            func_80039d40(type, flags, alpha, 0, x, y, width, height, targetX, targetY);
            break;
    }
}

void windowDispGX_ItemBox(Unk unused, GXColor colour, f32 x, f32 y, f32 width, f32 height)
{
    (void) unused;
    Mtx34 posMtx;
    Mtx34 texMtx;
    GXTexObj tex;
    CamEntry * cam = camGetCurPtr();
    f32 corner = 8.0f;

    func_80038b08();
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    PSMTXScale(texMtx, 2.0f, 2.0f, 1.0f);
    GXLoadTexMtxImm(texMtx, 0x1e, 1);

    s32 texId;
    if (colour.r == colour.g && colour.g == colour.b)
    {
        GXSetTevColor(1, (GXColor) { 0xff, 0xff, 0xff, colour.a });
        texId = 0x33;
    }
    else
    {
        GXSetTevColor(1, colour);
        texId = 0x34;
    }

    PSMTXIdentity(posMtx);
    PSMTXConcat(cam->viewMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);

    sptextureGet(texId, &tex);
    GXLoadTexObj(&tex, 0);

    GXBegin(0x80, 0, 36);
    f32 y3 = y - height;
    f32 x3 = x + width;
    f32 half = 0.5f;
    f32 x1 = x + corner;
    f32 x2 = x3 - corner;
    f32 y1 = y - corner;
    f32 y2 = corner + y3;
    f32 x0 = x;
    f32 y0 = y;

    // Top-left
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, half);

    // Top-middle
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x2, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);

    // Top-right
    GXPosition3f32(x2, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x3, y0, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x3, y1, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);

    // Mid-left
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, half);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x0, y2, 0.0f);
    GXTexCoord2f32(0.0f, half);

    // Mid-center
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);

    // Mid-right
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x3, y1, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x3, y2, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);

    // Bottom-left
    GXPosition3f32(x0, y2, 0.0f);
    GXTexCoord2f32(0.0f, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXPosition3f32(x0, y3, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);

    // Bottom-middle
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXPosition3f32(x1, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);

    // Bottom-right
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x3, y2, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x3, y3, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x2, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXEnd();
}

void windowDispGX2_Waku_col(Mtx34 mtx, u32 gxTexMapId, GXColor colour, f32 x, f32 y,
                            f32 width, f32 height, f32 curve)
{
    (void) gxTexMapId;
    (void) curve;
    Mtx34 posMtx;
    Mtx34 texMtx;
    GXTexObj tex;
    CamEntry * cam = camGetCurPtr();
    f32 corner = 8.0f;

    func_80038b08();
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    PSMTXScale(texMtx, 2.0f, 2.0f, 1.0f);
    GXLoadTexMtxImm(texMtx, 0x1e, 1);

    s32 texId;
    if (colour.r == colour.g && colour.g == colour.b)
    {
        GXSetTevColor(1, (GXColor) { 0xff, 0xff, 0xff, colour.a });
        texId = 0x33;
    }
    else
    {
        GXSetTevColor(1, colour);
        texId = 0x34;
    }

    PSMTXTrans(posMtx, x - (-width / 2.0f), y - (height / 2.0f), 0.0f);
    PSMTXConcat(posMtx, mtx, posMtx);
    PSMTXConcat(cam->viewMtx, posMtx, posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetCurrentMtx(0);

    sptextureGet(texId, &tex);
    GXLoadTexObj(&tex, 0);

    GXBegin(0x80, 0, 36);
    f32 y3;
    f32 x3;
    f32 half = 0.5f;
    f32 x0 = -width * half;
    f32 x1 = -width * half + corner;
    f32 x2;
    f32 y1 = height * half - corner;
    f32 y2;
    f32 y0 = height * half;
    y3 = height * half - height;
    x3 = -width * half + width;
    x2 = x3 - corner;
    y2 = corner + y3;

    // Top-left
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, half);

    // Top-middle
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x2, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);

    // Top-right
    GXPosition3f32(x2, y0, 0.0f);
    GXTexCoord2f32(half, 0.0f);
    GXPosition3f32(x3, y0, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(x3, y1, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);

    // Mid-left
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, half);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x0, y2, 0.0f);
    GXTexCoord2f32(0.0f, half);

    // Mid-center
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);

    // Mid-right
    GXPosition3f32(x2, y1, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x3, y1, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x3, y2, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);

    // Bottom-left
    GXPosition3f32(x0, y2, 0.0f);
    GXTexCoord2f32(0.0f, half);
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x1, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXPosition3f32(x0, y3, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);

    // Bottom-middle
    GXPosition3f32(x1, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x2, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXPosition3f32(x1, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);

    // Bottom-right
    GXPosition3f32(x2, y2, 0.0f);
    GXTexCoord2f32(half, half);
    GXPosition3f32(x3, y2, 0.0f);
    GXTexCoord2f32(1.0f, half);
    GXPosition3f32(x3, y3, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x2, y3, 0.0f);
    GXTexCoord2f32(half, 1.0f);
    GXEnd();
}

s32 windowCheckID(s32 id)
{
    return wp[id].flags & 2;
}

WindowEntry * windowGetPointer(s32 id)
{
    return &wp[id];
}

bool windowCheckOpen()
{
    WindowEntry * entry = wp;
    for (s32 i = 0; i < WINDOW_MAX; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->type != 1))
            return true;
    }

    return false;
}

}
