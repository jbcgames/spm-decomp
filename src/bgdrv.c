#include <common.h>
#include <msl/math.h>
#include <msl/string.h>

#define PSMTXConcat PSMTXConcat_unused
#define PSMTXScale PSMTXScale_unused
#define PSMTXTrans PSMTXTrans_unused
#define GXSetColorUpdate GXSetColorUpdate_unused
#define GXSetAlphaUpdate GXSetAlphaUpdate_unused
#define GXSetCullMode GXSetCullMode_unused
#define GXSetZCompLoc GXSetZCompLoc_unused
#define GXSetAlphaCompare GXSetAlphaCompare_unused
#define GXSetBlendMode GXSetBlendMode_unused
#define GXSetZMode GXSetZMode_unused
#define GXSetTevColor GXSetTevColor_unused
#define GXSetTevColorS10 GXSetTevColorS10_unused
#define GXClearVtxDesc GXClearVtxDesc_unused
#define GXSetVtxDesc GXSetVtxDesc_unused
#define GXSetVtxAttrFmt GXSetVtxAttrFmt_unused
#define GXLoadPosMtxImm GXLoadPosMtxImm_unused
#define GXSetCurrentMtx GXSetCurrentMtx_unused
#define GXSetNumChans GXSetNumChans_unused
#define GXSetChanCtrl GXSetChanCtrl_unused
#define GXSetChanMatColor GXSetChanMatColor_unused
#define GXSetNumTevStages GXSetNumTevStages_unused
#define GXSetTevOrder GXSetTevOrder_unused
#define GXSetTevColorOp GXSetTevColorOp_unused
#define GXSetTevAlphaOp GXSetTevAlphaOp_unused
#define GXSetTevColorIn GXSetTevColorIn_unused
#define GXSetTevAlphaIn GXSetTevAlphaIn_unused
#define GXSetTexCoordGen2 GXSetTexCoordGen2_unused
#define GXSetNumTexGens GXSetNumTexGens_unused
#define GXGetTexObjWidth GXGetTexObjWidth_unused
#define GXGetTexObjHeight GXGetTexObjHeight_unused
#define GXInitTexObjWrapMode GXInitTexObjWrapMode_unused
#define GXLoadTexObj GXLoadTexObj_unused
#define GXLoadTexMtxImm GXLoadTexMtxImm_unused
#define GXSetProjectionv GXSetProjectionv_unused
#define GXGetProjectionv GXGetProjectionv_unused
#define GXBegin GXBegin_unused
#define GXClearBoundingBox GXClearBoundingBox_unused
#define GXReadBoundingBox GXReadBoundingBox_unused
#include <wii/gx.h>
#undef GXSetColorUpdate
#undef GXSetAlphaUpdate
#undef GXSetCullMode
#undef GXSetZCompLoc
#undef GXSetAlphaCompare
#undef GXSetBlendMode
#undef GXSetZMode
#undef GXSetTevColor
#undef GXSetTevColorS10
#undef GXClearVtxDesc
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXLoadPosMtxImm
#undef GXSetCurrentMtx
#undef GXSetNumChans
#undef GXSetChanCtrl
#undef GXSetChanMatColor
#undef GXSetNumTevStages
#undef GXSetTevOrder
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTexCoordGen2
#undef GXSetNumTexGens
#undef GXGetTexObjWidth
#undef GXGetTexObjHeight
#undef GXInitTexObjWrapMode
#undef GXLoadTexObj
#undef GXLoadTexMtxImm
#undef GXSetProjectionv
#undef GXGetProjectionv
#undef GXBegin
#undef GXClearBoundingBox
#undef GXReadBoundingBox
#undef PSMTXConcat
#undef PSMTXScale
#undef PSMTXTrans

#include <wii/mtx.h>
#include <wii/tpl.h>

#define bgInit bgInit_unused
#define bgMain bgMain_unused
#define func_8004e10c func_8004e10c_unused
#define bgLoadTpl bgLoadTpl_unused
#define func_8004e608 func_8004e608_unused
#define bgSetColor bgSetColor_unused
#define func_8004e738 func_8004e738_unused
#define bgFlagOn bgFlagOn_unused
#define bgFlagOff bgFlagOff_unused
#define bgFlag8On bgFlag8On_unused
#define bgFlag8Off bgFlag8Off_unused
#define func_8004ec64 func_8004ec64_unused
#define func_8004f53c func_8004f53c_unused
#define func_8004f5c8 func_8004f5c8_unused
#define func_8004f5f0 func_8004f5f0_unused
#include <spm/bgdrv.h>
#undef bgInit
#undef bgMain
#undef func_8004e10c
#undef bgLoadTpl
#undef func_8004e608
#undef bgSetColor
#undef func_8004e738
#undef bgFlagOn
#undef bgFlagOff
#undef bgFlag8On
#undef bgFlag8Off
#undef func_8004ec64
#undef func_8004f53c
#undef func_8004f5c8
#undef func_8004f5f0

#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/filemgr.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#define offscreenAddBoundingBox offscreenAddBoundingBox_unused
#define offscreenNameToId offscreenNameToId_unused
#include <spm/offscreendrv.h>
#undef offscreenAddBoundingBox
#undef offscreenNameToId
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

#define WGPIPE (*(volatile f32 *)0xCC008000)

typedef struct {
    /* 0x00 */ TPLHeader * tpl;
    /* 0x04 */ f32 texX;
    /* 0x08 */ f32 texY;
    /* 0x0C */ GXColor color;
    /* 0x10 */ f32 scrollX;
    /* 0x14 */ f32 scrollSpeedX;
} BgEntry;
SIZE_ASSERT(BgEntry, 0x18)

typedef struct {
    /* 0x00 */ u16 flag;
    /* 0x02 */ u16 pad_0x02;
    /* 0x04 */ u32 loadedFlags;
    /* 0x08 */ u32 dispFlags;
    /* 0x0C */ GXColor blendColor;
    /* 0x10 */ GXColor color;
    /* 0x14 */ GXColorS10 colorS10;
    /* 0x1C */ s32 offscreenId;
    /* 0x20 */ u8 unknown_0x20[0x50 - 0x20];
    /* 0x50 */ BgEntry entries[18];
} BgWork;
SIZE_ASSERT(BgWork, 0x200)

static BgWork bgdrv_work;
static BgWork * wp = &bgdrv_work;

extern s32 offscreenNameToId(const char * name);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom);

extern void GXSetAlphaUpdate(u8 enable);
extern void GXSetCullMode(u8 mode);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetAlphaCompare(u8 comp0, u8 ref0, u8 aop, u8 comp1, u8 ref1);
extern void GXSetBlendMode(u8 type, u8 src_fact, u8 dst_fact, u8 op);
extern void GXSetZMode(u8 enable, u8 func, u8 update_enable);
extern void GXSetTevColor(u8 id, GXColor color);
extern void GXSetTevColorS10(u8 id, GXColorS10 color);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(u8 attr, u8 type);
extern void GXSetVtxAttrFmt(u8 vtxfmt, u32 vtxattr, u32 comptype, u32 compsize, u32 frac);
extern void GXLoadPosMtxImm(Mtx34 mtx, u32 pnidx);
extern void GXSetCurrentMtx(u32 mtx);
extern void GXSetNumChans(u8 num);
extern void GXSetChanCtrl(s32 chan, u8 enable, u8 ambsrc, u8 matsrc, u8 litmask, u8 diff_fn, u8 attn_fn);
extern void GXSetChanMatColor(s32 channel, GXColor colour);
extern void GXSetNumTevStages(u8 num);
extern void GXSetTevOrder(u8 tevstage, u8 texcoord, u32 texmap, u8 color);
extern void GXSetTevColorOp(u8 tevstage, u8 op, u8 bias, u8 scale, u8 clamp, u8 out_reg);
extern void GXSetTevAlphaOp(u8 tevstage, u8 op, u8 bias, u8 scale, u8 clamp, u8 out_reg);
extern void GXSetTevColorIn(u8 tevstage, u8 a, u8 b, u8 c, u8 d);
extern void GXSetTevAlphaIn(u8 tevstage, u8 a, u8 b, u8 c, u8 d);
extern void GXSetTexCoordGen2(u16 dst_coord, u32 func, u32 src_param, u32 mtx, u32 normalize, u32 pt_texmtx);
extern void GXSetNumTexGens(u32 nr);
extern u16 GXGetTexObjWidth(const GXTexObj * obj);
extern u16 GXGetTexObjHeight(const GXTexObj * obj);
extern void GXInitTexObjWrapMode(GXTexObj * obj, u32 s, u32 t);
extern void GXLoadTexObj(const GXTexObj * obj, u8 mapid);
extern void GXLoadTexMtxImm(Mtx34 mtx, u32 id, u32 type);
extern void GXSetProjectionv(const f32 * ptr);
extern void GXGetProjectionv(f32 * ptr);
extern void GXBegin(u8 primitive, u8 vtxfmt, u16 vtxcnt);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 * left, u16 * top, u16 * right, u16 * bottom);

extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern void PSMTXScale(Mtx34 m, f32 xS, f32 yS, f32 zS);
extern void PSMTXTrans(Mtx34 m, f32 xT, f32 yT, f32 zT);

void bgInit(void);
void func_8004e0d4(void);
s32 func_8004e10c(const char * name, s32 id);
s32 func_8004e4b0(TPLHeader * tpl, s32 id);
void func_8004e608(s32 id);
void func_8004e710(const GXColor * color);
void func_8004e738(s32 id, const GXColor * color);
void func_8004e77c(u16 flag);
void func_8004e790(u16 flag);
void func_8004e7a4(s32 id);
void func_8004e7c0(s32 id);
void bgMain(void);
void func_8004ec64(s32 cameraId, void * param);
void func_8004f53c(s32 cameraId, void * param);
void func_8004f5c8(const char * name);
void func_8004f5f0(const char * name);

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    WGPIPE = x;
    WGPIPE = y;
    WGPIPE = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    WGPIPE = s;
    WGPIPE = t;
}

static s32 isPow2(f32 val) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (val == (f32)pow(2.0, (f32)i)) {
            return 1;
        }
    }
    return 0;
}

void bgInit(void) {
    memset(wp, 0, sizeof(BgWork));
    wp->offscreenId = -1;
}

void func_8004e0d4(void) {
    memset(wp, 0, sizeof(BgWork));
    wp->offscreenId = -1;
}

s32 func_8004e10c(const char * name, s32 id) {
    BgEntry * entry = &wp->entries[id];
    FileEntry * fp;

    if (wp->loadedFlags & (1 << id)) {
        return 1;
    }

    fp = fileAsyncf(FILETYPE_GENERIC, NULL, "%s/bg/%s.tpl", getSpmarioDVDRoot(), name);
    if (fp == NULL) {
        return 0;
    }
    if ((s32)fp == -1) {
        wp->flag |= 1;
        GXColorS10 colorS10 = { 0, 0, 0, 0 };
        wp->loadedFlags &= ~(1 << id);
        GXColor color = { 0, 255, 0, 255 };
        wp->color = color;
        GXColor blend = { 255, 255, 255, 255 };
        wp->blendColor = blend;
        wp->colorS10 = colorS10;
        return 1;
    }

    fp = fileAllocf(FILETYPE_GENERIC, "%s/bg/%s.tpl", getSpmarioDVDRoot(), name);
    if (fp == NULL || (s32)fp == -1) {
        wp->flag |= 1;
        GXColorS10 colorS10 = { 0, 0, 0, 0 };
        wp->loadedFlags &= ~(1 << id);
        GXColor color = { 0, 255, 0, 255 };
        wp->color = color;
        GXColor blend = { 255, 255, 255, 255 };
        wp->blendColor = blend;
        wp->colorS10 = colorS10;
        return 1;
    }

    entry->tpl = (TPLHeader *)__memAlloc(HEAP_MAP, (fp->sp->size + 31) & ~31);
    memcpy(entry->tpl, fp->sp->data, fp->sp->size);
    DCFlushRange(entry->tpl, fp->sp->size);
    fileFree(fp);
    TPLBind(entry->tpl);

    wp->flag |= 1;
    GXColorS10 colorS10 = { 0, 0, 0, 0 };
    wp->flag |= 2;
    wp->flag |= 8;
    wp->flag |= 0x100;
    wp->loadedFlags |= (1 << id);
    wp->dispFlags |= (1 << id);
    GXColor blend = { 255, 255, 255, 255 };
    wp->blendColor = blend;
    wp->colorS10 = colorS10;
    entry->texX = 0.0f;
    entry->texY = 0.0f;
    GXColor entryColor = { 255, 255, 255, 255 };
    entry->color = entryColor;
    return 1;
}

s32 func_8004e4b0(TPLHeader * tpl, s32 id) {
    BgEntry * entry = &wp->entries[id];

    entry->tpl = tpl;
    TPLBind(tpl);
    wp->flag |= 1;
    wp->flag |= 2;
    wp->flag |= 8;
    wp->flag &= ~0x100;
    s32 bit = 1 << id;
    wp->loadedFlags |= bit;
    wp->dispFlags |= bit;
    GXColorS10 colorS10 = { 0, 0, 0, 0 };
    GXColor blend = { 255, 255, 255, 255 };
    wp->blendColor = blend;
    wp->colorS10 = colorS10;
    entry->texX = 0.0f;
    entry->texY = 0.0f;
    GXColor entryColor = { 255, 255, 255, 255 };
    entry->color = entryColor;
    entry->scrollX = 0.0f;
    entry->scrollSpeedX = 0.0f;
    return 1;
}

void func_8004e608(s32 id) {
    s32 i;

    if (id != -1) {
        BgEntry * entry = &wp->entries[id];
        if ((wp->loadedFlags & (1 << id)) && (wp->flag & 0x100)) {
            __memFree(HEAP_MAP, entry->tpl);
        }
        wp->loadedFlags &= ~(1 << id);
        entry->tpl = NULL;
    } else {
        for (i = 0; i < 18; i++) {
            func_8004e608(i);
        }
    }
}

void func_8004e710(const GXColor * color) {
    wp->color = *color;
}

void func_8004e738(s32 id, const GXColor * color) {
    BgEntry * entry = &wp->entries[id];
    if (wp->loadedFlags & (1 << id)) {
        entry->color = *color;
    }
}

void func_8004e77c(u16 flag) {
    wp->flag |= flag;
}

void func_8004e790(u16 flag) {
    wp->flag &= ~flag;
}

void func_8004e7a4(s32 id) {
    wp->dispFlags &= ~(1 << id);
}

void func_8004e7c0(s32 id) {
    wp->dispFlags |= (1 << id);
}

void bgMain(void) {
    CamEntry * cam;
    f32 angle;
    f32 s;
    f32 c;
    s32 i;

    cam = camGetPtr(CAM_ID_3D);
    angle = reviseAngle(-cam->targetAngle);
    s = (f32)sin(0.017453292f * angle);
    c = (f32)cos(0.017453292f * angle);

    if (wp->flag & 1) {
        for (i = 0; i < 32; i++) {
            {
                BgEntry * entry = &wp->entries[i];
                f32 texX;
                GXTexObj texObj;
                s32 repeat;

                if (!(wp->loadedFlags & (1 << i))) {
                    continue;
                }
                if (strncmp(gp->mapName, "sp4", 3) == 0) {
                    continue;
                }

                texX = 0.0f;
                TPLGetGXTexObjFromPalette(entry->tpl, &texObj, 0);
                repeat = gp->framebufferWidth / GXGetTexObjWidth(&texObj);
                if (strcmp("ta1_01", gp->mapName) == 0 && (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)) {
                    texX = -0.216f;
                }

                if (wp->flag & 8) {
                    texX += ((f32)i / 4.0f) * ((c * cam->target.x - s * cam->target.z) * 0.001f);
                    texX += (f32)repeat * (4.0f * (camGetPtr(CAM_ID_3D)->targetAngle / 360.0f));
                    entry->texY = 0.0f;
                    entry->texX = texX + entry->scrollX;
                    entry->scrollX += entry->scrollSpeedX;
                    if (entry->scrollX > 1.0f) {
                        entry->scrollX -= 1.0f;
                    }
                    if (entry->scrollX < -1.0f) {
                        entry->scrollX += 1.0f;
                    }
                } else {
                    texX += 0.001f * (c * cam->target.x - s * cam->target.z);
                    texX += (f32)repeat * (4.0f * (camGetPtr(CAM_ID_3D)->targetAngle / 360.0f));
                    entry->texY = 0.0f;
                    entry->texX = texX + entry->scrollX;
                    entry->scrollX += entry->scrollSpeedX;
                    if (entry->scrollX > 1.0f) {
                        entry->scrollX -= 1.0f;
                    }
                    if (entry->scrollX < -1.0f) {
                        entry->scrollX += 1.0f;
                    }
                }

                if (wp->flag & 0x10) {
                    f32 texY = 0.0f;
                    TPLGetGXTexObjFromPalette(entry->tpl, &texObj, 0);
                    GXGetTexObjHeight(&texObj);
                    if (isPow2((f32)GXGetTexObjHeight(&texObj)) == 1) {
                        if (wp->flag & 8) {
                            texY += (-cam->target.y * 0.001f) * ((f32)i / 4.0f);
                            entry->texY = texY;
                        } else {
                            texY += -cam->target.y * 0.001f;
                            entry->texY = texY;
                        }
                    }
                }
            }
        }

        dispEntry(3, 0, 0.0f, func_8004ec64, NULL);
        if (wp->offscreenId != -1) {
            dispEntry(1, 0, 0.0f, func_8004f53c, NULL);
        }
    }
}

void func_8004ec64(s32 cameraId, void * param) {
    CamEntry * cam;
    GXTexObj texObj;
    f32 proj[7];
    f32 w;
    f32 h;
    GXColor blend1;
    GXColor blend2;
    s32 i;

    (void)param;

    cam = camGetPtr(cameraId);
    if (!(wp->flag & 1)) {
        return;
    }

    if (cameraId == 1) {
        cam = camGetPtr(CAM_ID_3);
        GXGetProjectionv(proj);
        GXSetProjectionv(cam->projection);
    }

    w = fabsf(cam->left - cam->right);
    h = fabsf(cam->top - cam->bottom);

    GXSetAlphaUpdate(0);
    GXSetCullMode(2);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    GXSetBlendMode(0, 1, 0, 7);
    GXSetZMode(0, 7, 0);

    mapGetBlend(&blend1);
    mapGetBlend2(&blend2);
    {
        s32 r, g, b, a;
        r = (blend1.r * wp->blendColor.r) / 255;
        g = (blend1.g * wp->blendColor.g) / 255;
        b = (blend1.b * wp->blendColor.b) / 255;
        a = (blend1.a * wp->blendColor.a) / 255;
        r = (blend2.r * r) / 255;
        g = (blend2.g * g) / 255;
        b = (blend2.b * b) / 255;
        a = (blend2.a * a) / 255;
        blend1.r = (u8)r;
        blend1.g = (u8)g;
        blend1.b = (u8)b;
        blend1.a = (u8)a;
    }

    GXSetTevColor(1, blend1);
    GXSetTevColorS10(2, wp->colorS10);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);

    if (wp->loadedFlags == 0 || (wp->flag & 4)) {
        GXLoadPosMtxImm(cam->viewMtx, 0);
        GXSetCurrentMtx(0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, wp->color);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 15, 10, 2, 4);
        GXSetTevAlphaIn(0, 7, 5, 1, 2);
        GXBegin(0x80, 0, 4);
        GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }

    if (wp->loadedFlags != 0) {
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 0xFF);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(0, 15, 8, 2, 4);
        GXSetTevAlphaIn(0, 7, 4, 1, 2);
        GXSetTevOrder(1, 0xFF, 0xFF, 4);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        GXSetTevColorIn(1, 15, 0, 10, 15);
        GXSetTevAlphaIn(1, 7, 0, 5, 7);
        GXSetTexCoordGen2(0, 1, 4, 30, 0, 125);
        GXSetNumTexGens(1);

        for (i = 0; i < 32; i++) {
            BgEntry * entry = &wp->entries[i];
            if (!(wp->loadedFlags & (1 << i))) {
                continue;
            }
            if (!(wp->dispFlags & (1 << i))) {
                continue;
            }

            {
                CamEntry * cam3d;
                f32 texW;
                f32 texH;
                s32 wrapS;
                s32 wrapT;
                Mtx34 transMtx;
                Mtx34 scaleMtx;

                GXSetChanMatColor(4, entry->color);
                GXLoadPosMtxImm(cam->viewMtx, 0);
                GXSetCurrentMtx(0);
                cam3d = camGetPtr(CAM_ID_3D);
                if (cam3d->flag & 0x00080000) {
                    Mtx34 mtx;
                    PSMTXConcat(*(Mtx34 *)((u8 *)cam3d + 0x260), cam->viewMtx, mtx);
                    GXLoadPosMtxImm(mtx, 0);
                }

                TPLGetGXTexObjFromPalette(entry->tpl, &texObj, 0);
                texW = (f32)GXGetTexObjWidth(&texObj);
                texH = (f32)GXGetTexObjHeight(&texObj);
                wrapS = isPow2(texW);
                wrapT = isPow2(texH);
                GXInitTexObjWrapMode(&texObj, (u32)wrapS, (u32)wrapT);
                GXLoadTexObj(&texObj, 0);

                if (!(wp->flag & 2)) {
                    h = texH;
                }

                PSMTXScale(scaleMtx, w / texW, h / texH, 1.0f);
                PSMTXTrans(transMtx, entry->texX, entry->texY, 0.0f);
                PSMTXConcat(transMtx, scaleMtx, transMtx);
                GXLoadTexMtxImm(transMtx, 30, 1);

                GXBegin(0x80, 0, 4);
                GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
    }

    if (cameraId == 1) {
        GXSetProjectionv(proj);
    }
}

void func_8004f53c(s32 cameraId, void * param) {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;

    if (wp->offscreenId != -1) {
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_8004ec64(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(wp->offscreenId, left, top, right, bottom);
    }
}

void func_8004f5c8(const char * name) {
    wp->offscreenId = offscreenNameToId(name);
}

void func_8004f5f0(const char * name) {
    s32 id = offscreenNameToId(name);

    if (wp->offscreenId != -1) {
        SPM_ASSERT_(0x247, wp->offscreenId == id,
            "\x88\xe1\x82\xa4\x82\xe0\x82\xcc\x82\xf0\x8f\xc1\x82\xbb\x82\xa4\x82\xc6\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7");
        wp->offscreenId = -1;
    }
}

}
