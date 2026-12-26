#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ImgSub {
    u32 flags;
    u8 unk04[0x38];
    void* smartPtr;
    s32 unk40;
} ImgSub;

typedef struct ImgEntry {
    ImgSub sub[3];
    u32 flags;
    s32 mode;
    u8 unkD4[0x30];
    s32 unk104;
    u8 unk108[0x4c];
    s32 unk154;
    u8 unk158[8];
} ImgEntry;

typedef struct ImgWork {
    s32 count;
    ImgEntry* entries;
} ImgWork;

typedef struct ImgGp {
    u8 unk00[0xc4];
    s32 unkC4;
} ImgGp;

typedef struct SmartAllocHandle {
    void* data;
} SmartAllocHandle;

extern ImgWork* lbl_805adfd8;
extern ImgGp* gp;

extern void* memset(void* dst, s32 val, u32 size);
extern void* __memAlloc(s32 heap, u32 size);
extern double tan(double x);
extern void smartFree(void* p);
extern SmartAllocHandle* smartAlloc(u32 size, s32 type);
extern void func_80076750(ImgEntry* e, s32 idx);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap);
extern u32 GXGetTexBufferSize(u16 wd, u16 ht, s32 fmt, u8 mipmap, u8 maxLod);
extern void GXSetZMode(u8 compEnable, s32 func, u8 updateEnable);
extern void GXCopyTex(void* dest, u8 clear);
extern void GXPixModeSync(void);
extern void GXInitTexObj(void* obj, void* imagePtr, u16 wd, u16 ht, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXInitTexObjLOD(void* obj, s32 minFilt, s32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 doEdgeLod, s32 maxAniso);
extern void sysWaitDrawSync(void);
typedef struct ImgVec3 {
    f32 x, y, z;
} ImgVec3;
typedef struct ImgColor {
    u8 r, g, b, a;
} ImgColor;
extern void PSMTXIdentity(f32 m[3][4]);
extern void PSMTXMultVec(f32 m[3][4], const ImgVec3 *src, ImgVec3 *dst);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void mapSetMaterialLight(s32 a, ImgVec3 v);
extern void mapSetMaterialLastStageBlend(s32 flags, s32 a, ImgColor *c1, ImgColor *c2, s32 b, s32 c, s32 d);
extern void mapSetMaterialTev(s32 a, s32 b, s32 flags, s32 c, f32 m[3][4], s32 d);
extern u8 *camGetCurPtr(void);
extern void GXLoadPosMtxImm(f32 m[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXSetAlphaUpdate(u8 en);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetCullMode(s32 mode);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
extern void animSetPaperTexMtx(void *m0, void *m1, void *m2);
extern void animSetPaperTexObj(void *t0, void *t1, void *t2, void *p0, void *p1, void *p2, s32 f0, s32 f1);
extern void animPoseSetAnim(s32 id, const char *name, s32 force);
extern void animPoseSetStartTime(s32 id, s64 time);
extern void animPoseMain(s32 id);
extern void animPoseSetMaterialLightFlagOn(s32 id, s32 flag);
extern f32 animPoseGetLoopTimes(s32 id);
extern u8 *DEMOGetRenderModeObj(void);
extern void animPoseDrawMtx(s32 id, f32 mtx[3][4], f32 rotY, s32 mode, f32 scale);
extern void shadowProjShadowDrawCountUp(void);
extern void shadowDepthShadowDrawCountUp(void);


#pragma dont_inline on
f32 func_80075530(double x);
void func_80076620(u16 left, u16 top, u16 wd, u16 ht, void* texObj, SmartAllocHandle** outHandle, s32 allocType, s32 clear, s32 copyFmt, s32 texFmt);
void func_80076abc(s32 target);
void imgInit(void);
void func_80076bb4(s32 mode);
void func_8007711c(ImgSub* subs, s32 idx);
void func_80077178(ImgEntry* e);
void func_80077188(ImgEntry* e);

f32 func_80075530(double x) {
    return (f32)tan(x);
}
#pragma dont_inline reset


void func_80076620(u16 left, u16 top, u16 wd, u16 ht, void* texObj, SmartAllocHandle** outHandle, s32 allocType, s32 clear, s32 copyFmt, s32 texFmt) {
    u32 bufSize;
    SmartAllocHandle* handle;

    GXSetTexCopySrc(left, top, wd, ht);
    GXSetTexCopyDst(wd, ht, copyFmt, 0);
    bufSize = GXGetTexBufferSize(wd, ht, texFmt, 0, 0);
    if (allocType == 1) {
        handle = smartAlloc(bufSize, 1);
    } else if (allocType == 2) {
        handle = smartAlloc(bufSize, 0);
    } else {
        handle = smartAlloc(bufSize, 3);
    }
    GXSetZMode(1, 3, 1);
    GXCopyTex(handle->data, (u8)(clear != 0));
    GXPixModeSync();
    GXInitTexObj(texObj, handle->data, wd, ht, texFmt, 0, 0, 0);
    GXInitTexObjLOD(texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    *outHandle = handle;
    sysWaitDrawSync();
}

void func_80076abc(s32 target) {
    s32 curMode = gp->unkC4 != 0;
    s32 i;
    s32 count = lbl_805adfd8->count;
    ImgEntry* e = lbl_805adfd8->entries;
    for (i = 0; i < count; i++, e++) {
        if ((e->flags & 1) && e->unk104 != -1 && (e->mode == 2 || e->mode == curMode) && e->unk154 == target) {
            s32 j;
            for (j = 0; j < 3; j++) {
                func_80076750(e, j);
            }
        }
    }
}

void imgInit(void) {
    lbl_805adfd8->count = 10;
    lbl_805adfd8->entries = (ImgEntry*)__memAlloc(0, (u32)(lbl_805adfd8->count * (s32)sizeof(ImgEntry)));
}

void func_80076bb4(s32 mode) {
    s32 j;
    ImgSub* sub;
    s32 i;
    s32 count = lbl_805adfd8->count;
    ImgEntry* e = lbl_805adfd8->entries;
    for (i = 0; i < count; i++, e++) {
        if ((e->flags & 1) && e->mode == mode) {
            sub = e->sub;
            for (j = 0; j < 3; j++, sub++) {
                if (sub->flags & 4) {
                    sub->flags &= ~0x10U;
                    if (sub->flags & 0x100) {
                        sub->flags = 0;
                    } else if (sub->unk40 == 0) {
                        sub->flags = 0;
                    } else {
                        sub->flags = 0;
                        smartFree(sub->smartPtr);
                    }
                }
            }
            e->flags = 0;
            memset(e, 0, sizeof(ImgEntry));
        }
    }
}

void func_8007711c(ImgSub* subs, s32 idx) {
    ImgSub* sub = &subs[idx];
    if (sub->flags & 4) {
        sub->flags &= ~0x10U;
        if (sub->flags & 0x100) {
            sub->flags = 0;
        } else if (sub->unk40 == 0) {
            sub->flags = 0;
        } else {
            sub->flags = 0;
            smartFree(sub->smartPtr);
        }
    }
}

void func_80077178(ImgEntry* e) {
    e->flags |= 8;
}

void func_80077188(ImgEntry* e) {
    ImgSub* sub = e->sub;
    s32 i;
    for (i = 0; i < 3; i++, sub++) {
        if (sub->flags & 4) {
            sub->flags &= ~0x10U;
            if (sub->flags & 0x100) {
                sub->flags = 0;
            } else if (sub->unk40 == 0) {
                sub->flags = 0;
            } else {
                sub->flags = 0;
                smartFree(sub->smartPtr);
            }
        }
    }
    e->flags = 0;
    memset(e, 0, sizeof(ImgEntry));
}


extern void dispEntry(s32 camId, s32 renderMode, void *cb, void *param, f32 order);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void func_80075554(s32 camId, void *param);
extern void func_80077240(s32 camId, void *param);
extern void func_8007634c(s32 camId, void *param);
void imgMain(void);

void imgMain(void) {
    s32 i;
    s32 count = lbl_805adfd8->count;
    u8 *e = (u8 *)lbl_805adfd8->entries;
    s32 isMode = (*(s32 *)((u8 *)gp + 0xc4) != 0);
    for (i = 0; i < count; i++, e += 0x160) {
        u32 fl = *(u32 *)(e + 0xcc);
        s32 k;
        if (!(fl & 1U)) continue;
        if (*(s32 *)(e + 0x104) == -1) continue;
        if (fl & 2U) continue;
        if (*(s32 *)(e + 0xd0) != 2 && *(s32 *)(e + 0xd0) != isMode) continue;
        if (*(u32 *)(e + 0) & 4U) {
            k = 0;
        } else if (*(u32 *)(e + 0x44) & 4U) {
            k = 1;
        } else if (*(u32 *)(e + 0x88) & 4U) {
            k = 2;
        } else {
            k = 3;
        }
        if (k == 3) continue;
        dispEntry(*(s32 *)(e + 0x150), 7, (void *)func_80075554, e, *(f32 *)(e + 0xfc));
        switch (*(s32 *)(e + 0x100)) {
        case 0:
            animPoseSetFlagF0Off(*(s32 *)(e + 0x104), 0x10000U);
            break;
        case 1:
            dispEntry(2, 7, (void *)func_80077240, e, 0.0f);
            dispEntry(8, 2, (void *)func_8007634c, e, 0.0f);
            break;
        case 2:
            animPoseSetFlagF0On(*(s32 *)(e + 0x104), 0x10000U);
            dispEntry(2, 12, (void *)func_80077240, e, 0.0f);
            dispEntry(8, 2, (void *)func_8007634c, e, 0.0f);
            break;
        }
    }
    for (i = 0; i < 15; i++) {
        dispEntry(i, 14, (void *)func_80076abc, NULL, 0.0f);
    }
}


extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 ab[3][4]);
extern void func_800350fc(s32 id, void **outTexObj, void **outHandle);
extern void func_800350a0(s32 id, u16 *x0, u16 *y0, u16 *x1, u16 *y1);
extern u16 GXGetTexObjWidth(void *texObj);
extern u16 GXGetTexObjHeight(void *texObj);
extern s32 GXGetTexObjFmt(void *texObj);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void DCFlushRange(void *addr, u32 nBytes);

typedef struct GXTexObjRaw {
    u32 words[8];
} GXTexObjRaw;

void func_8007508c(ImgEntry *e, s32 idx, f32 outMtx[3][4], void **outTexObj, void **outHandle);

void func_8007508c(ImgEntry *e, s32 idx, f32 outMtx[3][4], void **outTexObj, void **outHandle) {
    u8 *sub = (u8 *)&e->sub[idx];
    u32 flags = *(u32 *)sub;
    f32 x, y, w, h;
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];

    if (!(flags & 4U)) {
        *outTexObj = NULL;
        *outHandle = NULL;
        return;
    }
    if (flags & 0x10U) {
        *outTexObj = NULL;
        *outHandle = NULL;
        return;
    }
    if (e->flags & 4U) {
        x = (f32)*(u16 *)(sub + 8);
        y = (f32)*(u16 *)(sub + 0xa);
        w = (f32)*(u16 *)(sub + 0xc);
        h = (f32)*(u16 *)(sub + 0xe);
    } else {
        x = (f32)*(u16 *)(sub + 4);
        y = (f32)*(u16 *)(sub + 6);
        w = (f32)*(u16 *)((u8 *)e + 0xe4);
        h = (f32)*(u16 *)((u8 *)e + 0xe6);
    }
    PSMTXTrans(transMtx,
               -((f32)*(u16 *)(sub + 8) - x) / (f32)*(u16 *)(sub + 0xc),
               -((f32)*(u16 *)(sub + 0xa) - y) / (f32)*(u16 *)(sub + 0xe),
               0.0f);
    PSMTXScale(scaleMtx,
               w / (f32)*(u16 *)(sub + 0xc),
               h / (f32)*(u16 *)(sub + 0xe),
               1.0f);
    PSMTXConcat(transMtx, scaleMtx, outMtx);
    *outTexObj = sub + 0x1c;
    *outHandle = *(void **)(sub + 0x3c);
}

void func_80076750(ImgEntry *e, s32 idx) {
    u8 *sub = (u8 *)&e->sub[idx];
    u32 flags = *(u32 *)sub;
    s32 offId;

    if (!(flags & 4U)) {
        return;
    }
    offId = *(s32 *)(sub + 0x10);
    *(u32 *)sub = flags | 0x10U;
    if (offId != -1) {
        if (*(s32 *)(sub + 0x40) != 0) {
            if (*(u32 *)sub & 0x100U) {
                void *texObj;
                SmartAllocHandle *srcHandle;
                func_800350fc(offId, &texObj, (void **)&srcHandle);
                if (texObj != NULL) {
                    u16 wd = GXGetTexObjWidth(texObj);
                    u16 ht = GXGetTexObjHeight(texObj);
                    s32 fmt = GXGetTexObjFmt(texObj);
                    u32 sz = GXGetTexBufferSize(wd, ht, fmt, 0, 0);
                    if (*(s32 *)(sub + 0x40) == 1) {
                        *(SmartAllocHandle **)(sub + 0x3c) = smartAlloc(sz, 1);
                    } else if (*(s32 *)(sub + 0x40) == 2) {
                        *(SmartAllocHandle **)(sub + 0x3c) = smartAlloc(sz, 0);
                    }
                    memcpy((*(SmartAllocHandle **)(sub + 0x3c))->data, srcHandle->data, sz);
                    DCFlushRange((*(SmartAllocHandle **)(sub + 0x3c))->data, sz);
                    GXInitTexObj(sub + 0x1c, (*(SmartAllocHandle **)(sub + 0x3c))->data, wd, ht, fmt, 0, 0, 0);
                    GXInitTexObjLOD(sub + 0x1c, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
                    func_800350a0(offId, (u16 *)(sub + 8), (u16 *)(sub + 0xa), (u16 *)(sub + 0xc), (u16 *)(sub + 0xe));
                    *(u16 *)(sub + 0xc) -= *(u16 *)(sub + 8);
                    *(u16 *)(sub + 0xe) -= *(u16 *)(sub + 0xa);
                    *(u32 *)sub &= ~0x100U;
                }
            }
            if (!(*(u32 *)sub & 0x100U)) {
                *(u32 *)sub &= ~0x10U;
            }
        } else {
            GXTexObjRaw *texObj;
            void *srcHandle;
            func_800350fc(offId, (void **)&texObj, &srcHandle);
            if (texObj != NULL) {
                *(GXTexObjRaw *)(sub + 0x1c) = *texObj;
                *(void **)(sub + 0x3c) = srcHandle;
                func_800350a0(offId, (u16 *)(sub + 8), (u16 *)(sub + 0xa), (u16 *)(sub + 0xc), (u16 *)(sub + 0xe));
                *(u16 *)(sub + 0xc) -= *(u16 *)(sub + 8);
                *(u16 *)(sub + 0xe) -= *(u16 *)(sub + 0xa);
                *(u32 *)sub &= ~0x10U;
            }
        }
    } else {
        if (*(s32 *)(sub + 0x40) != 0) {
            if (*(u32 *)sub & 0x100U) {
                *(u16 *)(sub + 8) = *(u16 *)(sub + 4);
                *(u16 *)(sub + 0xa) = *(u16 *)(sub + 6);
                *(u16 *)(sub + 0xc) = *(u16 *)((u8 *)e + 0xe4);
                *(u16 *)(sub + 0xe) = *(u16 *)((u8 *)e + 0xe6);
                func_80076620(*(u16 *)(sub + 8), *(u16 *)(sub + 0xa), *(u16 *)(sub + 0xc), *(u16 *)(sub + 0xe),
                              sub + 0x1c, (SmartAllocHandle **)(sub + 0x3c), *(s32 *)(sub + 0x40),
                              (s32)((e->flags >> 4) & 1), *(s32 *)(sub + 0x14), *(s32 *)(sub + 0x18));
                *(u32 *)sub &= ~0x100U;
            }
            if (!(*(u32 *)sub & 0x100U)) {
                *(u32 *)sub &= ~0x10U;
            }
        } else {
            *(u16 *)(sub + 8) = *(u16 *)(sub + 4);
            *(u16 *)(sub + 0xa) = *(u16 *)(sub + 6);
            *(u16 *)(sub + 0xc) = *(u16 *)((u8 *)e + 0xe4);
            *(u16 *)(sub + 0xe) = *(u16 *)((u8 *)e + 0xe6);
            func_80076620(*(u16 *)(sub + 8), *(u16 *)(sub + 0xa), *(u16 *)(sub + 0xc), *(u16 *)(sub + 0xe),
                          sub + 0x1c, (SmartAllocHandle **)(sub + 0x3c), *(s32 *)(sub + 0x40),
                          (s32)((e->flags >> 4) & 1), *(s32 *)(sub + 0x14), *(s32 *)(sub + 0x18));
            *(u32 *)sub &= ~0x10U;
        }
    }
}


static inline void _imgGXPos3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}

static inline void _imgGXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}

void func_8007634c(s32 camId, void *param) {
    u8 *e = (u8 *)param;
    f32 mtx58[3][4];
    f32 mtx28[3][4];
    s32 matFlags = 0;
    (void)camId;
    switch (*(s32 *)(e + 0x100)) {
    case 0:
        return;
    case 1:
        matFlags = 0x20000;
        PSMTXIdentity(mtx58);
        GXSetBlendMode(1, 4, 5, 0);
        break;
    case 2:
        matFlags = 0x40000;
        PSMTXTrans(mtx58, 0.0f, 0.0f, *(f32 *)(e + 0x11c));
        GXSetBlendMode(3, 4, 5, 0);
        break;
    }
    {
        ImgVec3 pos = { 0.0f, 0.0f, 0.0f };
        PSMTXMultVec(mtx58, &pos, &pos);
        mapSetMaterialLight(0, pos);
    }
    {
        static const ImgColor kW1 = { 0xff, 0xff, 0xff, 0xff };
        static const ImgColor kW2 = { 0xff, 0xff, 0xff, 0xff };
        ImgColor c2;
        ImgColor c1;
        c1 = kW1;
        c2 = kW2;
        mapSetMaterialLastStageBlend(matFlags, 0, &c2, &c1, 0xff, 0, 0);
    }
    mapSetMaterialTev(0, 0, matFlags, 0, mtx58, 0);
    PSMTXConcat((f32 (*)[4])(camGetCurPtr() + 0x54), mtx58, mtx28);
    GXLoadPosMtxImm(mtx28, 0);
    GXSetCurrentMtx(0);
    GXSetAlphaUpdate(1);
    GXSetZMode(0, 3, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetCullMode(0);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXBegin(0x80, 0, 4);
    _imgGXPos3f32(-32.0f, 24.0f, 0.0f);
    _imgGXColor4u8(0, 0, 0, 0);
    _imgGXPos3f32(32.0f, 24.0f, 0.0f);
    _imgGXColor4u8(0, 0, 0, 0);
    _imgGXPos3f32(32.0f, -24.0f, 0.0f);
    _imgGXColor4u8(0, 0, 0, 0);
    _imgGXPos3f32(-32.0f, -24.0f, 0.0f);
    _imgGXColor4u8(0, 0, 0, 0);
}

void func_80077240(s32 camId, void *param) {
    u8 *e = (u8 *)param;
    f32 texMtx[3][3][4];
    f32 mtx60[3][4];
    f32 mtx30[3][4];
    void *texObj[3];
    void *tlutObj[3];
    void *mtxPtr[3];
    s32 firstIdx = -1;
    s32 i;
    f32 x0, w, h, scale, z, y0;
    (void)camId;
    for (i = 0; i < 3; i++) {
        func_8007508c((ImgEntry *)e, i, texMtx[i], &texObj[i], &tlutObj[i]);
        if (texObj[i] != NULL) {
            mtxPtr[i] = texMtx[i];
            if (firstIdx == -1) {
                firstIdx = i;
            }
        } else {
            mtxPtr[i] = NULL;
        }
    }
    if (firstIdx == -1) {
        *(u32 *)(e + 0xcc) |= 0x10000000U;
        return;
    }
    *(u32 *)(e + 0xcc) &= ~0x10000000U;
    animSetPaperTexMtx(mtxPtr[0], mtxPtr[1], mtxPtr[2]);
    {
        s32 f1 = *(s32 *)(e + 0x54) != -1 ? 1 : 0;
        s32 f0 = *(s32 *)(e + 0x10) != -1 ? 1 : 0;
        animSetPaperTexObj(texObj[0], texObj[1], texObj[2], tlutObj[0], tlutObj[1], tlutObj[2], f0, f1);
    }
    if (*(const char **)(e + 0x108) != NULL) {
        animPoseSetAnim(*(s32 *)(e + 0x104), *(const char **)(e + 0x108), 0);
    }
    animPoseSetStartTime(*(s32 *)(e + 0x104), *(s64 *)(e + 0x110));
    animPoseMain(*(s32 *)(e + 0x104));
    animPoseSetMaterialLightFlagOn(*(s32 *)(e + 0x104), 1);
    *(f32 *)(e + 0x118) = animPoseGetLoopTimes(*(s32 *)(e + 0x104));
    if (*(u32 *)(e + 0xcc) & 8U) {
        scale = 1.0f;
        z = 0.0f;
    } else {
        scale = 1.0f;
        z = 0.0f;
    }
    if (*(u32 *)(e + 0xcc) & 4U) {
        u8 *sub = e + firstIdx * 0x44;
        x0 = (f32)*(u16 *)(sub + 8);
        y0 = (f32)*(u16 *)(sub + 0xa);
        w = (f32)*(u16 *)(sub + 0xc);
        h = (f32)*(u16 *)(sub + 0xe);
    } else {
        u8 *sub = e + firstIdx * 0x44;
        x0 = (f32)*(u16 *)(sub + 4);
        y0 = (f32)*(u16 *)(sub + 6);
        w = (f32)*(u16 *)(e + 0xe4);
        h = (f32)*(u16 *)(e + 0xe6);
    }
    {
        f32 ty = 48.0f * (-(*(f32 *)(e + 0xec) + y0) / (f32)*(u16 *)(DEMOGetRenderModeObj() + 6));
        f32 tx = 64.0f * ((*(f32 *)(e + 0xe8) + x0) / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4));
        PSMTXTrans(mtx60, tx, ty, z);
    }
    PSMTXTrans(mtx30, -32.0f, 24.0f, 0.0f);
    PSMTXConcat(mtx60, mtx30, mtx60);
    PSMTXScale(mtx30,
               w / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4),
               h / (f32)*(u16 *)(DEMOGetRenderModeObj() + 6),
               w / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4));
    PSMTXConcat(mtx60, mtx30, mtx60);
    PSMTXTrans(mtx30, 32.0f, -24.0f, 0.0f);
    PSMTXConcat(mtx60, mtx30, mtx60);
    animPoseDrawMtx(*(s32 *)(e + 0x104), mtx60, 0.0f, 1, scale);
    animPoseDrawMtx(*(s32 *)(e + 0x104), mtx60, 0.0f, 2, scale);
    switch (*(s32 *)(e + 0x100)) {
    case 1:
        shadowProjShadowDrawCountUp();
        break;
    case 2:
        shadowDepthShadowDrawCountUp();
        break;
    }
}


extern u8 lbl_80408ea0[];
extern void GXLoadTexObj(void *obj, s32 id);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 postmtx);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 id, s32 mode);
extern void GXSetZTexture(s32 op, s32 fmt, u32 bias);
extern void GXSetNumChans(u8 nChans);
extern void GXSetColorUpdate(u8 update_enable);

static inline void IMG_VTX(f32 x, f32 y, f32 z, u8 u, u8 v) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
    *(volatile u8 *)0xCC008000 = u;
    *(volatile u8 *)0xCC008000 = v;
}

void func_80075290(void);
void func_80075290(void) {
    u8 *cam = camGetCurPtr();
    u8 texObj[0x20];
    f32 mtx[3][4];
    f32 h, negH, negW, w, z;
    f32 fov = 0.017453292f * *(f32 *)(cam + 0x188);
    h = (*(f32 *)(cam + 0x190) + *(f32 *)(cam + 0x194)) * 0.5f;
    z = -1000.0f;
    h = h * (f32)tan(0.5f * fov);
    w = h * *(f32 *)(cam + 0x18c);
    negH = -h;
    negW = -w;

    GXInitTexObj(texObj, lbl_80408ea0, 4, 4, 0x11, 1, 1, 0);
    GXLoadTexObj(texObj, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevOp(0, 4);
    GXSetZTexture(2, 0x11, 0);
    GXSetNumChans(0);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
    GXSetZCompLoc(1);
    GXSetBlendMode(2, 1, 0, 3);
    GXSetZMode(1, 7, 1);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 0, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm((f32 (*)[4])(cam + 0x54), 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    IMG_VTX(negW, h, z, 0, 0);
    IMG_VTX(w, h, z, 1, 0);
    IMG_VTX(w, negH, z, 1, 1);
    IMG_VTX(negW, negH, z, 0, 1);
    GXSetZTexture(0, 0x11, 0);
    GXSetColorUpdate(1);
}




extern const char lbl_80328860[];
extern s32 strcmp(const char *a, const char *b);
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);

u8 *func_8007706c(const char *name, s32 type);
u8 *func_8007706c(const char *name, s32 type) {
    s32 i;
    u8 *wp = (u8 *)lbl_805adfd8;
    s32 n = *(s32 *)(wp + 0);
    u8 *p = *(u8 **)(wp + 4);
    for (i = 0; i < n; i++, p += 0x160) {
        if ((*(u32 *)(p + 0xcc) & 1U) && (*(s32 *)(p + 0xd0) == 2 || *(s32 *)(p + 0xd0) == type)) {
            if (strcmp((const char *)(p + 0xd4), name) == 0) {
                break;
            }
        }
    }
    if (i >= n) {
        __assert2(lbl_80328860, 0x3de, lbl_80328860 + 0x2c, lbl_80328860 + 0x7c, name);
    }
    return p;
}


extern u32 strlen(const char *s);
extern char *strcpy(char *dst, const char *src);

s32 func_80076c8c(const char *name, s32 type);
s32 func_80076c8c(const char *name, s32 type) {
    u8 *wp = (u8 *)lbl_805adfd8;
    s32 i;
    s32 n = *(s32 *)wp;
    u8 *p = *(u8 **)(wp + 4);
    for (i = 0; i < n; i++, p += 0x160) {
        if ((*(u32 *)(p + 0xcc) & 1U) && *(s32 *)(p + 0xd0) == type && strcmp((const char *)(p + 0xd4), name) == 0) {
            break;
        }
    }
    if (i != n) {
        __assert2(lbl_80328860, 0x33e, lbl_80328860 + 9, lbl_80328860 + 0x10, name != NULL ? name : lbl_80328860 + 0x23);
    }
    {
        u8 *q = *(u8 **)((u8 *)lbl_805adfd8 + 4);
        s32 j;
        for (j = 0; j < n; j++, q += 0x160) {
            if (!(*(u32 *)(q + 0xcc) & 1U)) {
                break;
            }
        }
        if (j >= n) {
            __assert2(lbl_80328860, 0x344, lbl_80328860 + 0x2c, lbl_80328860 + 0x32);
        }
        if (strlen(name) >= 0x10U) {
            __assert2(lbl_80328860, 0x346, lbl_80328860 + 0x4f, lbl_80328860 + 0x6e);
        }
        *(u32 *)(q + 0xcc) = 9;
        *(s32 *)(q + 0xd0) = type;
        strcpy((char *)(q + 0xd4), name);
        *(s32 *)(q + 0x104) = -1;
        *(s32 *)(q + 0x108) = 0;
        *(s16 *)(q + 0xe4) = 0;
        *(s16 *)(q + 0xe6) = 0;
        *(f32 *)(q + 0xe8) = 0.0f;
        *(f32 *)(q + 0xec) = 0.0f;
        *(f32 *)(q + 0xfc) = 0.0f;
        *(f32 *)(q + 0x118) = 0.0f;
        *(s32 *)(q + 0x100) = 0;
        *(f32 *)(q + 0x11c) = 0.0f;
        PSMTXIdentity((f32 (*)[4])(q + 0x120));
        *(s32 *)(q + 0x150) = 8;
        *(s32 *)(q + 0x154) = 5;
        *(f32 *)(q + 0x158) = 1.0f;
        *(f32 *)(q + 0x15c) = 0.0f;
        *(s32 *)(q + 0) = 0;
        *(s16 *)(q + 4) = 0;
        *(s16 *)(q + 6) = 0;
        *(s32 *)(q + 0x10) = -1;
        *(s32 *)(q + 0x14) = 6;
        *(s32 *)(q + 0x18) = 6;
        *(s32 *)(q + 0x40) = 0;
        *(s32 *)(q + 0x44) = 0;
        *(s16 *)(q + 0x48) = 0;
        *(s16 *)(q + 0x4a) = 0;
        *(s32 *)(q + 0x54) = -1;
        *(s32 *)(q + 0x58) = 6;
        *(s32 *)(q + 0x5c) = 6;
        *(s32 *)(q + 0x84) = 0;
        *(s32 *)(q + 0x88) = 0;
        *(s16 *)(q + 0x8c) = 0;
        *(s16 *)(q + 0x8e) = 0;
        *(s32 *)(q + 0x98) = -1;
        *(s32 *)(q + 0xc8) = 0;
        *(s32 *)(q + 0x9c) = 0x27;
        *(s32 *)(q + 0xa0) = 1;
        return j;
    }
}


extern u8 *camGetPtr(s32 id);
void func_80075b40(void *dst, const void *src);
extern void GXSetProjection(const void *mtx, s32 type);
extern void PSVECSubtract(const void *a, const void *b, void *ab);
extern void PSVECNormalize(const void *src, void *dst);
extern f32 PSVecMag(const void *v);
extern void GXSetZScaleOffset(f32 scale, f32 offset);
extern u8 *animPoseGetAnimBaseDataPtr(s32 id);


void func_80075554(s32 camId, void *param) {
    ImgEntry *e = (ImgEntry *)param;
    u8 savedCam[0x2f0];
    f32 texMtx[3][3][4];
    f32 mtxA[3][4];
    f32 mtxB[3][4];
    void *texObj[3];
    void *tlutObj[3];
    void *texMtxPtr[3];
    ImgVec3 diff;
    ImgVec3 dir;
    s32 firstIdx = -1;
    s32 i;
    f32 scale, zPos;
    f32 x0, y0, w0, h0;

    (void)camId;
    if (e->flags & 0x20000000U) {
        func_80075b40(savedCam, camGetCurPtr());
        func_80075b40(camGetCurPtr(), camGetPtr(8));
        {
            u8 *cur = camGetCurPtr();
            GXSetProjection(camGetCurPtr() + 0x94, *(s32 *)(cur + 0x158));
        }
    }

    for (i = 0; i < 3; i++) {
        func_8007508c(e, i, texMtx[i], &texObj[i], &tlutObj[i]);
        if (texObj[i] != NULL) {
            texMtxPtr[i] = texMtx[i];
            if (firstIdx == -1) {
                firstIdx = i;
            }
        } else {
            texMtxPtr[i] = NULL;
        }
    }

    if (firstIdx == -1) {
        e->flags |= 0x10000000U;
        return;
    }

    e->flags &= ~0x10000000U;
    animSetPaperTexMtx(texMtxPtr[0], texMtxPtr[1], texMtxPtr[2]);
    {
        s32 b1 = *(s32 *)((u8 *)e + 0x54) != -1;
        s32 b0 = *(s32 *)((u8 *)e + 0x10) != -1;
        animSetPaperTexObj(
            texObj[0], texObj[1], texObj[2],
            tlutObj[0], tlutObj[1], tlutObj[2],
            b0, b1);
    }

    if (*(const char **)((u8 *)e + 0x108) != NULL) {
        animPoseSetAnim(e->unk104, *(const char **)((u8 *)e + 0x108), 0);
    }
    animPoseSetStartTime(e->unk104, *(s64 *)((u8 *)e + 0x110));
    animPoseMain(e->unk104);
    animPoseSetMaterialLightFlagOn(e->unk104, 1);
    *(f32 *)((u8 *)e + 0x118) = animPoseGetLoopTimes(e->unk104);

    if (e->flags & 8U) {
        func_80075290();
        scale = 1.0f;
        zPos = 0.0f;
    } else {
        f32 dist0 = 24.0f / func_80075530(3.141592025756836f * ((*(f32 *)(camGetPtr(5) + 0x188) / 2.0f) / 180.0f));
        f32 mag;
        PSVECSubtract(camGetPtr(5) + 0x15c, (u8 *)e + 0xf0, &diff);
        {
            typedef struct { u32 a, b, c; } U32Vec3;
            *(U32Vec3 *)&dir = *(U32Vec3 *)(camGetPtr(5) + 0x74);
        }
        PSVECNormalize(&dir, &dir);
        diff.x *= dir.x;
        diff.y *= dir.y;
        diff.z *= dir.z;
        mag = PSVecMag(&diff);
        scale = mag / dist0;
        zPos = dist0 - mag;
    }

    if (e->flags & 4U) {
        u8 *sub = (u8 *)e + firstIdx * 0x44;
        x0 = (f32)*(u16 *)(sub + 8);
        y0 = (f32)*(u16 *)(sub + 0xa);
        w0 = (f32)*(u16 *)(sub + 0xc);
        h0 = (f32)*(u16 *)(sub + 0xe);
    } else {
        u8 *sub = (u8 *)e + firstIdx * 0x44;
        x0 = (f32)*(u16 *)(sub + 4);
        y0 = (f32)*(u16 *)(sub + 6);
        w0 = (f32)*(u16 *)((u8 *)e + 0xe4);
        h0 = (f32)*(u16 *)((u8 *)e + 0xe6);
    }

    {
        f32 ty = 48.0f * (-(*(f32 *)((u8 *)e + 0xec) + y0) / (f32)*(u16 *)(DEMOGetRenderModeObj() + 6));
        f32 tx = 64.0f * ((*(f32 *)((u8 *)e + 0xe8) + x0) / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4));
        PSMTXTrans(mtxA, tx, ty, zPos);
    }
    PSMTXTrans(mtxB, -32.0f, 24.0f, 0.0f);
    PSMTXConcat(mtxA, mtxB, mtxA);
    PSMTXScale(mtxB,
        w0 / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4),
        h0 / (f32)*(u16 *)(DEMOGetRenderModeObj() + 6),
        w0 / (f32)*(u16 *)(DEMOGetRenderModeObj() + 4));
    PSMTXConcat(mtxA, mtxB, mtxA);
    PSMTXTrans(mtxB, 32.0f, -24.0f, 0.0f);
    PSMTXConcat(mtxA, mtxB, mtxA);
    GXSetZScaleOffset(*(f32 *)((u8 *)e + 0x158), *(f32 *)((u8 *)e + 0x15c));
    PSMTXConcat((f32 (*)[4])((u8 *)e + 0x120), mtxA, mtxA);

    animPoseDrawMtx(e->unk104, mtxA, 0.0f, 1, scale);
    animPoseDrawMtx(e->unk104, mtxA, 0.0f, 2, scale);
    animPoseDrawMtx(e->unk104, mtxA, 0.0f, 3, scale);
    animSetPaperTexMtx(NULL, NULL, NULL);

    {
        ImgEntry *other = lbl_805adfd8->entries;
        for (i = 0; i < lbl_805adfd8->count; i++, other++) {
            if ((other->flags & 1U) && other->unk104 != -1 && !(other->flags & 2U)) {
                if (strcmp((const char *)other->unkD4, (const char *)e->unkD4) != 0) {
                    u8 *baseE = animPoseGetAnimBaseDataPtr(e->unk104);
                    u8 *baseO = animPoseGetAnimBaseDataPtr(other->unk104);
                    if (strcmp((const char *)baseO + 4, (const char *)baseE + 4) == 0) {
                        break;
                    }
                }
            }
        }
        if (i < lbl_805adfd8->count) {
            sysWaitDrawSync();
        }
    }

    if (e->flags & 0x20000000U) {
        func_80075b40(camGetCurPtr(), savedCam);
    }
}

typedef struct ImgCamCopy {
    u32 f_000; u32 f_004; u16 f_008; u16 f_00a;
    s64 f_010;
    u16 f_018; u16 f_01a; u16 f_01c; u16 f_01e;
    u32 f_020;
    f32 f_024[3][4];
    f32 f_054[3][4];
    f32 f_084; f32 f_088; f32 f_08c; f32 f_090;
    f32 f_094[4][4];
    s64 f_0d8;
    u32 f_0e0; u32 f_0e4;
    f32 f_0e8; f32 f_0ec; f32 f_0f0; f32 f_0f4; f32 f_0f8; f32 f_0fc;
    u32 f_100; u32 f_104; u32 f_108;
    f32 f_10c;
    u32 f_110; u32 f_114;
    f32 f_118; f32 f_11c; f32 f_120; f32 f_124; f32 f_128; f32 f_12c; f32 f_130;
    u32 f_134[19];
    f32 f_180; f32 f_184; f32 f_188; f32 f_18c; f32 f_190; f32 f_194;
    u32 f_198[10];
    f32 f_1c0; f32 f_1c4; f32 f_1c8; f32 f_1cc;
    u32 f_1d0[10];
    f32 f_1f8; f32 f_1fc; f32 f_200; f32 f_204;
    u32 f_208[13];
    s64 f_240;
    u32 f_248[18];
    u32 f_290; u32 f_294; u32 f_298;
    f32 f_29c; f32 f_2a0; f32 f_2a4;
    u32 f_2a8;
    s64 f_2b0;
    u32 f_2b8; u32 f_2bc; u32 f_2c0;
    f32 f_2c4; f32 f_2c8;
    u32 f_2cc; u32 f_2d0; u32 f_2d4;
    f32 f_2d8; f32 f_2dc; f32 f_2e0; f32 f_2e4;
    u32 f_2e8;
    u32 f_2ec_pad;
} ImgCamCopy;

#pragma dont_inline on
void func_80075b40(void *dst, const void *src) {
    *(ImgCamCopy *)dst = *(const ImgCamCopy *)src;
}
#pragma dont_inline off

#ifdef __cplusplus
}
#endif
