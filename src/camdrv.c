#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    f32 val;
} CamMapEntry;

extern s32 lbl_805ae7b8;
extern u8 *camPtrTbl[];
extern f32 lbl_805adf80;
extern u8 *gp;
extern u8 *lbl_805adf78;
extern CamMapEntry lbl_80407dc8[];

extern s32 strcmp(const char *a, const char *b);
extern void C_MTXPerspective(void *mtx, f32 fov, f32 aspect, f32 n, f32 f);
extern void func_80058128(s32 a, s32 b);
extern u8 *func_80053198(void);
extern void __memFree(s32 heap, void *ptr);
extern void func_8004f724(s32 val);
extern void wpadRumbleOff(s32 pad);
extern s32 func_8003f6bc(void);
extern s32 seqGetSeq(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_800e1040(void);
extern s32 spmarioGetSystemLevel(void);
extern void dispSort(void);
extern void dispReInit(void);
extern void dispDraw(s32 id);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);
extern void C_MTXOrtho(void *mtx, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
extern void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
extern void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
extern void GXSetProjection(const void *mtx, s32 type);
extern void GXGetProjectionv(void *p);
extern void PSMTXCopy(const void *src, void *dst);
extern void PSMTX44Copy(const void *src, void *dst);
extern void func_8005885c(s32 camId, void *param);

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern u8 SCGetAspectRatio(void);
extern f32 PSVECDistance(const void *a, const void *b);
extern void PSMTXIdentity(void *mtx);
extern u8 *DEMOGetRenderModeObj(void);
u8 *camEntryOrtho(s32 camId, void *cb, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
u8 *camEntryPersp(s32 camId, void *cb, f32 fov, f32 aspect, f32 n, f32 f, f32 nearZ, f32 farZ);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CamVec3;
extern CamVec3 lbl_80407d70;
extern CamVec3 lbl_8050b5bc;
extern CamVec3 lbl_80407d7c;

s32 camGetCurNo(void);
s32 camUnusedCheck(void);
u8 *camGetPtr(s32 id);
void func_80058840(f32 val);
u8 *camGetCurPtr(void);
void func_80057cb0(u8 *cam);
void func_80057cc8(u8 *cam);
u32 func_80058800(s32 id);
s32 func_80057ec4(s32 id);
s32 camCheck3d(s32 id);
s32 func_8005881c(void);
f32 func_80058388(s32 id);
s32 func_8005869c(s32 id);
void func_800586c8(s32 id, f32 *vec, f32 a, f32 b, f32 c);
s32 func_800583b4(void);
s32 func_80055b58(u8 *a, u8 *b);
s32 func_80055bb4(u8 *a, u8 *b);
void func_800587a0(s32 id, s32 a, f32 f1, f32 f2, f32 f3);
void func_80057e4c(s32 id, s32 a, s32 b);
void func_80057da0(s32 id, f32 *v1, f32 *v2, s32 a, s32 b);
void camUnloadRoad(void);
s32 func_80058c80(void);
void func_80056948(u8 *cam);
void camDraw(void);
void func_80058b14(void);

s32 camGetCurNo(void) {
    return lbl_805ae7b8;
}

s32 camUnusedCheck(void) {
    return 0;
}

u8 *camGetPtr(s32 id) {
    return camPtrTbl[id];
}

void func_80058840(f32 val) {
    *(f32 *)(camPtrTbl[5] + 0x2e4) = val;
}

u8 *camGetCurPtr(void) {
    return camPtrTbl[lbl_805ae7b8];
}

void func_80057cb0(u8 *cam) {
    C_MTXPerspective(cam + 0x94, *(f32 *)(cam + 0x188), *(f32 *)(cam + 0x18c), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
}

void func_80057cc8(u8 *cam) {
    func_80058128(*(s32 *)(cam + 4), *(s32 *)(camPtrTbl[5] + 4));
}

u32 func_80058800(s32 id) {
    return (*(u32 *)camPtrTbl[id] >> 19) & 1U;
}

s32 func_80057ec4(s32 id) {
    return *(u16 *)(camPtrTbl[id] + 8) == 2;
}

s32 camCheck3d(s32 id) {
    return *(u16 *)(camPtrTbl[id] + 0xa) != 0;
}

s32 func_8005881c(void) {
    return *(f32 *)(camPtrTbl[5] + 0x2e0) > 1.0f;
}

f32 func_80058388(s32 id) {
    if (*(u16 *)(camPtrTbl[id] + 0xa) != 0) {
        return lbl_805adf80;
    }
    return -1.0f;
}

s32 func_8005869c(s32 id) {
    u8 *cam = camPtrTbl[id];
    return *(s32 *)(cam + 0xe4) >= *(s32 *)(cam + 0xe0);
}

void func_800586c8(s32 id, f32 *vec, f32 a, f32 b, f32 c) {
    u8 *cam = camPtrTbl[id];
    *(f32 *)(cam + 0x2cc) = vec[0];
    *(f32 *)(cam + 0x2d0) = vec[1];
    *(f32 *)(cam + 0x2d4) = vec[2];
    *(f32 *)(cam + 0x2d8) = a;
    *(f32 *)(cam + 0x2c8) = b;
    *(f32 *)(cam + 0x2dc) = c;
}

s32 func_800583b4(void) {
    u8 *p = func_80053198();
    if (*(u32 *)camPtrTbl[5] & 0x00200000U) {
        return 0;
    }
    return *(s32 *)(p + 0xc8) != 0;
}

s32 func_80055b58(u8 *a, u8 *b) {
    u32 flags = *(u32 *)(b + 4);
    (void)a;
    if (*(u16 *)(camPtrTbl[5] + 0xa) != 0) {
        if (flags & 0x40000000U) {
            return 0;
        }
    } else {
        if (flags & 0x20000000U) {
            return 0;
        }
    }
    if (flags & 0x0007c800U) {
        return 1;
    }
    return 0;
}

s32 func_80055bb4(u8 *a, u8 *b) {
    u32 flags = *(u32 *)(b + 4);
    (void)a;
    if (*(u16 *)(camPtrTbl[5] + 0xa) != 0) {
        if (flags & 0x40000000U) {
            return 0;
        }
    } else {
        if (flags & 0x20000000U) {
            return 0;
        }
    }
    if (flags & 0x80000000U) {
        return 0;
    }
    return !((flags & 0x00002000U) != 0);
}

void func_800587a0(s32 id, s32 a, f32 f1, f32 f2, f32 f3) {
    u8 *cam = camPtrTbl[id];
    *(u32 *)cam |= 0x00080000U;
    *(s64 *)(cam + 0x290) = *(s64 *)(gp + 0xf8);
    *(f32 *)(cam + 0x29c) = f1;
    *(f32 *)(cam + 0x2a0) = f2;
    *(f32 *)(cam + 0x2a4) = f3;
    *(s32 *)(cam + 0x298) = a;
    *(s32 *)(cam + 0x2a8) = -1;
    *(s64 *)(cam + 0x2b0) = *(s64 *)(gp + 0xf8);
}

void func_80057e4c(s32 id, s32 a, s32 b) {
    u8 *cam = camPtrTbl[id];
    *(f32 *)(cam + 0x20c) = *(f32 *)(cam + 0x15c);
    *(f32 *)(cam + 0x210) = *(f32 *)(cam + 0x160);
    *(f32 *)(cam + 0x214) = *(f32 *)(cam + 0x164);
    *(f32 *)(cam + 0x218) = *(f32 *)(cam + 0x168);
    *(f32 *)(cam + 0x21c) = *(f32 *)(cam + 0x16c);
    *(f32 *)(cam + 0x220) = *(f32 *)(cam + 0x170);
    *(s64 *)(cam + 0x240) = *(s64 *)(gp + 0xf8);
    *(s32 *)(cam + 0x248) = a;
    *(s32 *)(cam + 0x24c) = b;
    *(s32 *)(cam + 0xe4) = 0;
    *(u16 *)(cam + 8) = 2;
    *(s32 *)(cam + 0x250) = 1;
}

void func_80057da0(s32 id, f32 *v1, f32 *v2, s32 a, s32 b) {
    u8 *cam = camPtrTbl[id];
    f32 x1 = v1[0], y1 = v1[1], z1 = v1[2];
    f32 x2 = v2[0], y2 = v2[1], z2 = v2[2];
    *(f32 *)(cam + 0x20c) = *(f32 *)(cam + 0x15c);
    *(f32 *)(cam + 0x210) = *(f32 *)(cam + 0x160);
    *(f32 *)(cam + 0x214) = *(f32 *)(cam + 0x164);
    *(f32 *)(cam + 0x218) = *(f32 *)(cam + 0x168);
    *(f32 *)(cam + 0x21c) = *(f32 *)(cam + 0x16c);
    *(f32 *)(cam + 0x220) = *(f32 *)(cam + 0x170);
    *(f32 *)(cam + 0x224) = x1;
    *(f32 *)(cam + 0x228) = y1;
    *(f32 *)(cam + 0x22c) = z1;
    *(f32 *)(cam + 0x230) = x2;
    *(f32 *)(cam + 0x234) = y2;
    *(f32 *)(cam + 0x238) = z2;
    *(s64 *)(cam + 0x240) = *(s64 *)(gp + 0xf8);
    *(s32 *)(cam + 0x248) = a;
    *(s32 *)(cam + 0x24c) = b;
    *(s32 *)(cam + 0xe4) = 0;
    *(u16 *)(cam + 8) = 2;
    *(s32 *)(cam + 0x250) = 0;
    *(u32 *)(cam + 0x208) = *(u32 *)(cam + 0x158);
}

void camUnloadRoad(void) {
    u8 *cam = camPtrTbl[5];
    u32 flags = *(u32 *)cam;
    if ((flags & 1U) && (flags & 4U)) {
        __memFree(1, *(void **)(cam + 0x254));
        *(void **)(cam + 0x254) = NULL;
        *(u32 *)cam &= ~7U;
    } else {
        *(u32 *)cam &= ~3U;
    }
    func_8004f724(0);
    *(u16 *)(cam + 8) = 0;
    *(u32 *)(cam + 0x110) = 0;
    *(u32 *)(cam + 0x114) = 0;
    *(u32 *)cam &= ~0x00000800U;
    *(u32 *)cam &= ~0x20000000U;
    *(u32 *)cam &= ~0x00200000U;
    *(u32 *)cam &= ~0x00080000U;
    wpadRumbleOff(0);
    *(u32 *)camPtrTbl[11] &= ~0x00004000U;
}

s32 func_80058c80(void) {
    u8 *cam11 = camPtrTbl[11];
    if (*(s32 *)(lbl_805adf78 + 0x34) != 0) {
        return 1;
    }
    if (func_8003f6bc() != 0) {
        return 1;
    }
    if (seqGetSeq() == 2) {
        if ((marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) &&
            func_800e1040() == 0 &&
            !(*(u32 *)cam11 & 0x00004000U) &&
            spmarioGetSystemLevel() == 0) {
            return 1;
        }
    }
    if (seqGetSeq() == 3) {
        u32 f = *(u32 *)cam11;
        if (!(f & 0x00004000U) && (f & 0x00001000U)) {
            return 1;
        }
    }
    return 0;
}

void func_80056948(u8 *cam) {
    const char *mapName = (const char *)(gp + 0x44);
    u32 i;
    for (i = 0; i < 14U; i++) {
        if (strcmp(mapName, lbl_80407dc8[i].name) == 0) {
            break;
        }
    }
    if (i < 14U) {
        u8 *c = camPtrTbl[*(s32 *)(cam + 4)];
        f32 limit = 10.0f * lbl_80407dc8[i].val;
        if (*(u16 *)(c + 0xa) == 0) {
            if (*(f32 *)(cam + 0x10c) > limit - 225.0f) {
                *(f32 *)(cam + 0x10c) = limit - 225.0f;
            }
            if (*(f32 *)(cam + 0x10c) < 35.0f) {
                *(f32 *)(cam + 0x10c) = 35.0f;
            }
        } else {
            if (*(f32 *)(cam + 0x10c) > limit - 190.0f) {
                *(f32 *)(cam + 0x10c) = limit - 190.0f;
            }
            if (*(f32 *)(cam + 0x10c) < 0.0f) {
                *(f32 *)(cam + 0x10c) = 0.0f;
            }
        }
    }
}


void camDraw(void) {
    s32 i;
    dispSort();
    for (i = 0; i < 15; i++) {
        u8 *cam = camPtrTbl[i];
        if (cam != NULL && !(*(u32 *)cam & 0x00020000U)) {
            lbl_805ae7b8 = i;
            if (*(u32 *)gp & 8U) {
                *(f32 *)(cam + 0x190) = 1.0f;
                *(f32 *)(cam + 0x194) = 32767.0f;
                if (*(s32 *)(cam + 0x158) == 0) {
                    C_MTXPerspective(cam + 0x94, *(f32 *)(cam + 0x188), *(f32 *)(cam + 0x18c), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
                } else {
                    C_MTXOrtho(cam + 0x94, *(f32 *)(cam + 0xf0), *(f32 *)(cam + 0xf4), *(f32 *)(cam + 0xf8), *(f32 *)(cam + 0xfc), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
                }
            }
            GXSetViewport(*(f32 *)(cam + 0x20), *(f32 *)(cam + 0x24), *(f32 *)(cam + 0x28), *(f32 *)(cam + 0x2c), *(f32 *)(cam + 0x30), *(f32 *)(cam + 0x34));
            GXSetScissor(*(u16 *)(cam + 0x18), *(u16 *)(cam + 0x1a), *(u16 *)(cam + 0x1c), *(u16 *)(cam + 0x1e));
            GXSetProjection(cam + 0x94, *(s32 *)(cam + 0x158));
            GXGetProjectionv(cam + 0x38);
            dispDraw(i);
        }
    }
    dispReInit();
}

#define CAM_P(id) (((u8 * volatile *)camPtrTbl)[id])
void func_80058128(s32 dstId, s32 srcId) {
    PSMTXCopy(CAM_P(srcId) + 0x54, CAM_P(dstId) + 0x54);
    PSMTX44Copy(CAM_P(srcId) + 0x94, CAM_P(dstId) + 0x94);
    *(u32 *)(CAM_P(dstId) + 0x158) = *(u32 *)(CAM_P(srcId) + 0x158);
    *(CamVec3 *)(CAM_P(dstId) + 0x15c) = *(CamVec3 *)(CAM_P(srcId) + 0x15c);
    *(CamVec3 *)(CAM_P(dstId) + 0x168) = *(CamVec3 *)(CAM_P(srcId) + 0x168);
    *(CamVec3 *)(CAM_P(dstId) + 0x174) = *(CamVec3 *)(CAM_P(srcId) + 0x174);
    *(f32 *)(CAM_P(dstId) + 0xf0) = *(f32 *)(CAM_P(srcId) + 0xf0);
    *(f32 *)(CAM_P(dstId) + 0xf4) = *(f32 *)(CAM_P(srcId) + 0xf4);
    *(f32 *)(CAM_P(dstId) + 0xf8) = *(f32 *)(CAM_P(srcId) + 0xf8);
    *(f32 *)(CAM_P(dstId) + 0xfc) = *(f32 *)(CAM_P(srcId) + 0xfc);
    *(f32 *)(CAM_P(dstId) + 0x194) = *(f32 *)(CAM_P(srcId) + 0x194);
    *(f32 *)(CAM_P(dstId) + 0x190) = *(f32 *)(CAM_P(srcId) + 0x190);
    *(f32 *)(CAM_P(dstId) + 0x188) = *(f32 *)(CAM_P(srcId) + 0x188);
    *(f32 *)(CAM_P(dstId) + 0x184) = *(f32 *)(CAM_P(srcId) + 0x184);
    *(f32 *)(CAM_P(dstId) + 0x180) = *(f32 *)(CAM_P(srcId) + 0x180);
}
#undef CAM_P

void func_80058b14(void) {
    u8 *cam = camPtrTbl[11];
    if (func_80058c80() != 0) {
        if (!(*(u32 *)cam & 0x1000U)) {
            *(u32 *)cam |= 0x1000U;
            *(s32 *)(cam + 0x2b8) = 0xff;
            *(s32 *)(cam + 0x2bc) = 0;
            *(s32 *)(cam + 0x2c0) = 0;
        }
    } else if (seqGetSeq() != 3) {
        *(u32 *)cam &= ~0x1000U;
    }
    if ((*(u32 *)cam & 0x1000U) || *(s32 *)(lbl_805adf78 + 0x34) != 0) {
        if (*(u32 *)cam & 0x2000U) {
            *(u32 *)cam &= ~0x2000U;
            *(s32 *)(cam + 0x2bc) = 0x31;
            *(s32 *)(cam + 0x2c0) = 0x2c;
        }
        *(s32 *)(cam + 0x2b8) = 0xff;
        *(s32 *)(cam + 0x2bc) += 3;
        if (*(s32 *)(cam + 0x2bc) > 0x31) {
            *(s32 *)(cam + 0x2bc) = 0x31;
        }
        *(s32 *)(cam + 0x2c0) += 3;
        if (*(s32 *)(cam + 0x2c0) > 0x2c) {
            *(s32 *)(cam + 0x2c0) = 0x2c;
        }
    } else {
        if (*(u32 *)cam & 0x2000U) {
            *(u32 *)cam &= ~0x2000U;
            *(s32 *)(cam + 0x2b8) = 0;
        }
        *(s32 *)(cam + 0x2b8) -= (0xff / *(s32 *)(gp + 4)) * 2;
        if (*(s32 *)(cam + 0x2b8) < 0) {
            *(s32 *)(cam + 0x2b8) = 0;
            *(s32 *)(cam + 0x2bc) = 0;
            *(s32 *)(cam + 0x2c0) = 0;
        }
    }
    dispEntry(11, 0, func_8005885c, NULL, 0.0f);
}

extern u8 * gp;
extern f32 lbl_80407d88[];
extern f64 tan(f64 x);
extern void GXProject(f32 x, f32 y, f32 z, void * mtx, void * pm, void * vp, f32 * sx, f32 * sy, f32 * sz);

void func_80058700(s32 camId, s32 frames, f32 x, f32 y, f32 z);
void func_80057ce0(u8 * dst);
void getScreenPoint(f32 * pos, f32 * out);
void func_800550f8(s32 camId, s32 idx, s32 total);

void func_80058700(s32 camId, s32 frames, f32 x, f32 y, f32 z) {
    u8 * cam = camPtrTbl[camId];
    *(u32 *)(cam + 0) |= 0x00080000U;
    *(u64 *)(cam + 0x290) = *(u64 *)(gp + 0xf8);
    *(f32 *)(cam + 0x29c) = x;
    *(f32 *)(cam + 0x2a0) = y;
    *(f32 *)(cam + 0x2a4) = z;
    *(s32 *)(cam + 0x298) = (s32)((f32)frames * *(f32 *)(gp + 0x1c));
    *(s32 *)(cam + 0x2a8) = 0;
    *(u64 *)(cam + 0x2b0) = *(u64 *)(gp + 0xf8);
}

void func_80057ce0(u8 * dst) {
    u8 * cam5 = camPtrTbl[5];
    if (*(u16 *)(cam5 + 0xa) == 0) {
        f32 d = __fabsf(*(f32 *)(cam5 + 0xf0) - *(f32 *)(cam5 + 0xf4));
        if (d < 1.0f) d = 1.0f;
        *(f32 *)(dst + 0x168) = *(f32 *)(cam5 + 0x168);
        *(f32 *)(dst + 0x16c) = *(f32 *)(cam5 + 0x16c);
        *(f32 *)(dst + 0x170) = *(f32 *)(cam5 + 0x170);
        *(f32 *)(dst + 0x15c) = *(f32 *)(cam5 + 0x15c);
        *(f32 *)(dst + 0x160) = *(f32 *)(cam5 + 0x160);
        *(f32 *)(dst + 0x164) = *(f32 *)(cam5 + 0x164);
        *(f32 *)(dst + 0x164) = (d / 2.0f) / (f32)tan(0.21816615760326385);
    }
}

void getScreenPoint(f32 * pos, f32 * out) {
    u8 * cam5 = camPtrTbl[5];
    GXProject(pos[0], pos[1], pos[2], cam5 + 0x54, cam5 + 0x38, cam5 + 0x20, &out[0], &out[1], &out[2]);
    out[0] = out[0] - 304.0f;
    out[1] = 240.0f - out[1];
    out[0] = out[0] * (((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam5 + 0x18c)) / (f32)*(u16 *)(gp + 0x18));
}

void func_800550f8(s32 camId, s32 idx, s32 total) {
    u8 * cam = camPtrTbl[camId];
    *(f32 *)(cam + 0x20) = 0.0f;
    *(f32 *)(cam + 0x24) = (f32)idx * ((f32)*(u16 *)(gp + 0x1a) / (f32)total);
    *(f32 *)(cam + 0x28) = (f32)*(u16 *)(gp + 0x18);
    *(f32 *)(cam + 0x2c) = (f32)*(u16 *)(gp + 0x1a) / (f32)total;
    *(s16 *)(cam + 0x18) = 0;
    *(s16 *)(cam + 0x1a) = (s16)(idx * (*(u16 *)(gp + 0x1a) / total));
    *(u16 *)(cam + 0x1c) = *(u16 *)(gp + 0x18);
    *(s16 *)(cam + 0x1e) = (s16)(*(u16 *)(gp + 0x1a) / total);
    lbl_80407d88[0x34 / 4] = *(f32 *)(cam + 0x28) / *(f32 *)(cam + 0x2c);
    lbl_80407d88[0x14 / 4] = lbl_80407d88[0x34 / 4];
}


u8 *camEntryOrtho(s32 camId, void *cb, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    u8 *cam = (u8 *)__memAlloc(0, 0x2f0);
    memset(cam, 0, 0x2f0);
    if (SCGetAspectRatio() == 1 && camId != 0 && camId != 1 && camId != 0xd) {
        l *= 1.3684210777282715f;
        r *= 1.3684210777282715f;
        *(u32 *)cam |= 0x10000000U;
    }
    C_MTXOrtho(cam + 0x94, t, b, l, r, n, f);
    *(s32 *)(cam + 0x158) = 1;
    *(s32 *)(cam + 4) = camId;
    *(CamVec3 *)(cam + 0x15c) = lbl_80407d70;
    *(CamVec3 *)(cam + 0x168) = lbl_8050b5bc;
    *(CamVec3 *)(cam + 0x174) = lbl_80407d7c;
    *(f32 *)(cam + 0xf0) = t;
    *(f32 *)(cam + 0xf4) = b;
    *(f32 *)(cam + 0xf8) = l;
    *(f32 *)(cam + 0xfc) = r;
    *(f32 *)(cam + 0x190) = n;
    *(f32 *)(cam + 0x194) = f;
    *(f32 *)(cam + 0x180) = 0.0f;
    *(f32 *)(cam + 0x184) = PSVECDistance(cam + 0x15c, cam + 0x168);
    *(void **)(cam + 0x258) = cb;
    *(s16 *)(cam + 8) = 0;
    *(f32 *)(cam + 0x84) = 0.0f;
    *(f32 *)(cam + 0x90) = 0.0f;
    *(f32 *)(cam + 0x8c) = 0.0f;
    *(f32 *)(cam + 0x88) = 0.0f;
    *(f32 *)(cam + 0x18c) = __fabsf((r - l) / (b - t));
    *(f32 *)(cam + 0x188) = 25.0f;
    PSMTXIdentity(cam + 0x260);
    *(s16 *)(cam + 0x18) = 0;
    *(s16 *)(cam + 0x1a) = 0;
    *(u16 *)(cam + 0x1c) = *(u16 *)(DEMOGetRenderModeObj() + 4);
    *(u16 *)(cam + 0x1e) = *(u16 *)(DEMOGetRenderModeObj() + 6);
    *(f32 *)(cam + 0x20) = 0.0f;
    *(f32 *)(cam + 0x24) = 0.0f;
    *(f32 *)(cam + 0x28) = (f32)*(u16 *)(DEMOGetRenderModeObj() + 4);
    *(f32 *)(cam + 0x2c) = (f32)*(u16 *)(DEMOGetRenderModeObj() + 6);
    *(f32 *)(cam + 0x30) = 0.0f;
    *(f32 *)(cam + 0x34) = 1.0f;
    return cam;
}

u8 *camEntryPersp(s32 camId, void *cb, f32 fov, f32 aspect, f32 n, f32 f, f32 nearZ, f32 farZ) {
    u8 *cam = (u8 *)__memAlloc(0, 0x2f0);
    memset(cam, 0, 0x2f0);
    if (SCGetAspectRatio() == 1 && cb != (void *)func_80057cb0) {
        aspect *= 1.3333333730697632f;
        *(u32 *)cam |= 0x10000000U;
    }
    C_MTXPerspective(cam + 0x94, fov, aspect, n, f);
    *(s32 *)(cam + 0x158) = 0;
    *(s32 *)(cam + 4) = camId;
    *(CamVec3 *)(cam + 0x15c) = lbl_80407d70;
    *(CamVec3 *)(cam + 0x168) = lbl_8050b5bc;
    *(CamVec3 *)(cam + 0x174) = lbl_80407d7c;
    *(f32 *)(cam + 0x190) = n;
    *(f32 *)(cam + 0x194) = f;
    *(f32 *)(cam + 0x180) = 0.0f;
    *(f32 *)(cam + 0x184) = PSVECDistance(cam + 0x15c, cam + 0x168);
    *(void **)(cam + 0x258) = cb;
    *(s16 *)(cam + 8) = 0;
    *(s16 *)(cam + 0xa) = 0;
    *(f32 *)(cam + 0x188) = fov;
    *(f32 *)(cam + 0x18c) = aspect;
    *(f32 *)(cam + 0x84) = 0.0f;
    *(f32 *)(cam + 0x90) = 0.0f;
    *(f32 *)(cam + 0x8c) = 0.0f;
    *(f32 *)(cam + 0x88) = 0.0f;
    PSMTXIdentity(cam + 0x260);
    *(s16 *)(cam + 0x18) = 0;
    *(s16 *)(cam + 0x1a) = 0;
    *(u16 *)(cam + 0x1c) = *(u16 *)(DEMOGetRenderModeObj() + 4);
    *(u16 *)(cam + 0x1e) = *(u16 *)(DEMOGetRenderModeObj() + 6);
    *(f32 *)(cam + 0x20) = 0.0f;
    *(f32 *)(cam + 0x24) = 0.0f;
    *(f32 *)(cam + 0x28) = (f32)*(u16 *)(DEMOGetRenderModeObj() + 4);
    *(f32 *)(cam + 0x2c) = (f32)*(u16 *)(DEMOGetRenderModeObj() + 6);
    *(f32 *)(cam + 0x30) = nearZ;
    *(f32 *)(cam + 0x34) = farZ;
    return cam;
}


extern void func_800531a0(void);
extern void func_800547a0(void);
extern void func_80129ddc(void);
extern double tan(double x);
extern double sin(double x);
extern double cos(double x);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern s64 OSGetTime(void);

extern void GXGetViewportv(f32 *vp);
extern void GXGetScissor(u32 *x, u32 *y, u32 *w, u32 *h);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compEnable, s32 func, u8 updateEnable);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanMatColor(s32 chan, u32 col);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, u32 col);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetCullMode(s32 mode);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXLoadPosMtxImm(const void *mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
extern void GXSetProjectionv(const f32 *proj);

void func_80058404(s32 camId, s32 mode);

static inline void _GXPosition3s16(s16 x, s16 y, s16 z) {
    *(volatile s16 *)0xCC008000 = x;
    *(volatile s16 *)0xCC008000 = y;
    *(volatile s16 *)0xCC008000 = z;
}

void func_80058404(s32 camId, s32 mode) {
    u8 *cam = camPtrTbl[camId];
    if (mode == 0 && *(u16 *)(cam + 0xa) == 0) {
        *(u16 *)(cam + 0xa) = 1;
        *(u32 *)(cam + 0x198) = ((u32 *)lbl_80407d88)[8];
        *(u32 *)(cam + 0x158) = ((u32 *)lbl_80407d88)[8];
    } else if (mode != 0 && *(u16 *)(cam + 0xa) != 0) {
        *(u16 *)(cam + 0xa) = 0;
        *(u32 *)(cam + 0x198) = ((u32 *)lbl_80407d88)[0];
    } else {
        return;
    }
    func_800531a0();
    func_800547a0();
    if (mode == 0) {
        f32 fov = 8.0f;
        f32 dist;
        *(f32 *)(cam + 0x188) = fov;
        dist = *(f32 *)(cam + 0xf0) / (f32)tan((f32)(0.017453292f * (fov / 2.0f)));
        *(f32 *)(cam + 0x15c) = *(f32 *)(cam + 0x168) + -(f32)sin((f32)(0.017453292f * *(f32 *)(camPtrTbl[5] + 0x180))) * dist;
        *(f32 *)(cam + 0x164) = *(f32 *)(cam + 0x170) + dist * (f32)cos((f32)(0.017453292f * *(f32 *)(camPtrTbl[5] + 0x180)));
        *(f32 *)(cam + 0x190) = 1.0f;
        *(f32 *)(cam + 0x194) = 65535.0f;
    }
    *(u32 *)(cam + 0x1d0) = *(u32 *)(cam + 0x158);
    *(f32 *)(cam + 0x1d4) = *(f32 *)(cam + 0x15c);
    *(f32 *)(cam + 0x1d8) = *(f32 *)(cam + 0x160);
    *(f32 *)(cam + 0x1dc) = *(f32 *)(cam + 0x164);
    *(f32 *)(cam + 0x1e0) = *(f32 *)(cam + 0x168);
    *(f32 *)(cam + 0x1e4) = *(f32 *)(cam + 0x16c);
    *(f32 *)(cam + 0x1e8) = *(f32 *)(cam + 0x170);
    *(f32 *)(cam + 0x1f8) = *(f32 *)(cam + 0x188);
    *(f32 *)(cam + 0x1fc) = *(f32 *)(cam + 0x18c);
    *(f32 *)(cam + 0x200) = *(f32 *)(cam + 0x190);
    *(f32 *)(cam + 0x204) = *(f32 *)(cam + 0x194);
    *(s64 *)(cam + 0xd8) = *(s64 *)(gp + 0xf8);
    *(s32 *)(cam + 0xe0) = 0x10a;
    *(s32 *)(cam + 0xe4) = 0;
    func_80129ddc();
    *(f32 *)(cam + 0x184) = PSVECDistance(cam + 0x15c, cam + 0x168);
    *(f32 *)(cam + 0x180) = angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(cam + 0x168), *(f32 *)(cam + 0x170));
    if (*(s32 *)(cam + 0x158) == 1) {
        f32 fov = *(f32 *)(cam + 0x188);
        f32 top = *(f32 *)(cam + 0x184) * (f32)tan((f32)(0.017453292f * (fov / 2.0f)));
        f32 right = top * *(f32 *)(cam + 0x18c);
        *(f32 *)(cam + 0xf0) = top;
        *(f32 *)(cam + 0xf4) = -top;
        f32 nright = -right;
        *(f32 *)(cam + 0xf8) = nright;
        *(f32 *)(cam + 0xfc) = right;
        C_MTXOrtho(cam + 0x94, top, (f32)-(double)top, (f32)(double)nright, right, *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
    } else {
        C_MTXPerspective(cam + 0x94, *(f32 *)(cam + 0x188), *(f32 *)(cam + 0x18c), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
    }
    *(s64 *)(cam + 0x10) = OSGetTime();
    *(u32 *)cam &= ~0x800U;
}

typedef struct CamGXColor {
    u8 r, g, b, a;
} CamGXColor;

extern CamGXColor lbl_805afc90;

void func_8005885c(s32 camId, void *param) {
    u8 *cam = camPtrTbl[11];
    f32 vp[6];
    f32 proj[7];
    u32 sx, sy, sw, sh;
    (void)camId;
    (void)param;
    if (*(s32 *)(cam + 0x2b8) == 0) {
        return;
    }
    GXGetViewportv(vp);
    GXGetProjectionv(proj);
    GXGetScissor(&sx, &sy, &sw, &sh);
    GXSetProjection(cam + 0x94, *(s32 *)(cam + 0x158));
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    GXSetNumChans(1);
    ((void (*)(s32, CamGXColor))GXSetChanMatColor)(4, (CamGXColor){0, 0, 0, (u8)*(s32 *)(cam + 0x2b8)});
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    ((void (*)(s32, f32, f32, f32, f32, CamGXColor))GXSetFog)(0, 0.0f, 0.0f, 0.0f, 0.0f, lbl_805afc90);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXLoadPosMtxImm(cam + 0x54, 0);
    GXSetCurrentMtx(0);
    if (!(*(u32 *)camPtrTbl[11] & 0x10000000U) && !(*(u32 *)gp & 0x200U)) {
        GXBegin(0x80, 0, 8);
        _GXPosition3s16(-0x130, 0xf0, 0);
        _GXPosition3s16(0x130, 0xf0, 0);
        _GXPosition3s16(0x130, (s16)(0xf0 - *(s32 *)(cam + 0x2bc)), 0);
        _GXPosition3s16(-0x130, (s16)(0xf0 - *(s32 *)(cam + 0x2bc)), 0);
        _GXPosition3s16(-0x130, (s16)(*(s32 *)(cam + 0x2c0) - 0xf0), 0);
        _GXPosition3s16(0x130, (s16)(*(s32 *)(cam + 0x2c0) - 0xf0), 0);
        _GXPosition3s16(0x130, -0xf0, 0);
        _GXPosition3s16(-0x130, -0xf0, 0);
    }
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetProjectionv(proj);
    GXSetScissor(sx, sy, sw, sh);
}

void cam3dMain(u8 *cam);


static inline CamVec3 camVec(f32 x, f32 y, f32 z) {
    CamVec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

void camInit(void);
void camInit(void) {
    camPtrTbl[0] = camEntryOrtho(0, NULL, 240.0f, -240.0f, -304.0f, 304.0f, 1.0f, 32768.0f);
    camPtrTbl[1] = camEntryOrtho(1, NULL, 0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f);
    camPtrTbl[2] = camEntryOrtho(2, NULL, 0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f);
    camPtrTbl[3] = camEntryOrtho(3, NULL, -240.0f, 240.0f, -304.0f, 304.0f, 1.0f, 32768.0f);

    camPtrTbl[4] = camEntryPersp(4, NULL, 50.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.9f, 1.0f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 240.0f / (f32)tan((f32)(25.0f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[4] + 0x15c) = v;
    }

    camPtrTbl[5] = camEntryPersp(5, (void *)cam3dMain, 25.0f, 608.0f / 480.0f, 1.0f, 32768.0f, 0.2f, 1.0f);

    camPtrTbl[6] = camEntryPersp(6, (void *)func_80057cb0, 25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.2f, 1.0f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 24.0f / (f32)tan((f32)(12.5f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[6] + 0x15c) = v;
    }

    camPtrTbl[7] = camEntryPersp(7, (void *)func_80057cc8, 25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f);

    camPtrTbl[8] = camEntryPersp(8, (void *)func_80057cb0, 25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.2f, 1.0f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 24.0f / (f32)tan((f32)(12.5f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[8] + 0x15c) = v;
    }

    camPtrTbl[9] = camEntryPersp(9, (void *)func_80057cc8, 25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f);

    camPtrTbl[10] = camEntryPersp(10, (void *)func_80057ce0, 25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 240.0f / (f32)tan((f32)(12.5f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[10] + 0x15c) = v;
    }

    camPtrTbl[11] = camEntryPersp(11, NULL, 50.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.1f, 0.2f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 240.0f / (f32)tan((f32)(25.0f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[11] + 0x15c) = v;
    }

    camPtrTbl[12] = camEntryPersp(12, NULL, 25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.0f, 0.1f);
    {
        CamVec3 v; v.x = 0.0f; v.y = 0.0f; v.z = 24.0f / (f32)tan((f32)(12.5f * 0.017453292519943295f));
        *(CamVec3 *)(camPtrTbl[12] + 0x15c) = v;
    }

    camPtrTbl[13] = camEntryOrtho(13, NULL, 0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f);
    camPtrTbl[14] = camEntryPersp(14, NULL, 25.0f, 608.0f / 480.0f, 1.0f, 32768.0f, 0.0f, 1.0f);

    *(s32 *)(lbl_805adf78 + 0) = 0;
    *(s32 *)(lbl_805adf78 + 4) = 0;
    *(s32 *)(lbl_805adf78 + 8) = -1;
    *(s32 *)(lbl_805adf78 + 12) = 0;
}



extern void func_800531a0(void);
extern void func_800547a0(void);

void func_80057ee8(s32 camId, f32 x, f32 y, f32 z);
void func_80057ee8(s32 camId, f32 x, f32 y, f32 z) {
    u8 *cam = camPtrTbl[camId];

    lbl_80407d88[0x18 / 4] = 1.0f;
    lbl_80407d88[0x38 / 4] = 1.0f;
    lbl_80407d88[0x1c / 4] = 8192.0f;
    lbl_80407d88[0x3c / 4] = 2000.0f;

    *(f32 *)(cam + 0x19c) = x;
    *(f32 *)(cam + 0x1a0) = y + lbl_80407d88[1];
    *(f32 *)(cam + 0x1a4) = z + lbl_80407d88[2];
    *(f32 *)(cam + 0x1a8) = x;
    *(f32 *)(cam + 0x1ac) = *(f32 *)(cam + 0x1a0) + lbl_80407d88[2] * (f32)sin(0.017453292f * lbl_80407d88[3]);
    *(f32 *)(cam + 0x1b0) = *(f32 *)(cam + 0x1a4) - lbl_80407d88[2] * (f32)cos(0.017453292f * lbl_80407d88[3]);
    *(f32 *)(cam + 0x1c0) = lbl_80407d88[4];
    *(f32 *)(cam + 0x1c4) = lbl_80407d88[5];
    *(f32 *)(cam + 0x1c8) = lbl_80407d88[6];
    *(f32 *)(cam + 0x1cc) = lbl_80407d88[7];
    *(u32 *)(cam + 0x198) = *(u32 *)&lbl_80407d88[0];
    *(s64 *)(cam + 0xd8) = *(s64 *)(gp + 0xf8);
    *(s32 *)(cam + 0xe0) = 0x10a;
    *(s32 *)(cam + 0xe4) = 0x10a;
    *(s16 *)(cam + 8) = 1;
    *(s16 *)(cam + 0xa) = 0;
    *(s32 *)(cam + 0x25c) = 0;
    if (!(*(u32 *)cam & 0x10U)) {
        CamVec3 v;
        v.x = x;
        v.y = y;
        v.z = z;
        *(CamVec3 *)(cam + 0x100) = v;
        *(f32 *)(cam + 0x10c) = y;
        *(u32 *)cam &= ~0x10U;
    }
    func_800531a0();
    func_800547a0();
    *(u32 *)cam |= 0x100U;
    *(u32 *)cam &= ~0x600U;
    *(f32 *)(cam + 0x2c4) = 0.0f;
    *(f32 *)(cam + 0x2c8) = 0.0f;
    {
        CamVec3 zero = {0};
        *(CamVec3 *)(cam + 0x2cc) = zero;
    }
    *(f32 *)(cam + 0x2d8) = 1.0f;
    *(f32 *)(cam + 0x2dc) = 0.0f;
    *(s32 *)(lbl_805adf78 + 4) = 0;
    *(u32 *)camPtrTbl[11] &= ~0x1000U;
    *(s32 *)(camPtrTbl[11] + 0x2b8) = 0;
    *(f32 *)(cam + 0x84) = 0.0f;
    *(s64 *)(cam + 0x10) = OSGetTime();
    *(f32 *)(cam + 0x2e4) = 1.0f;
}


extern const char *getMapdataDvdRoot(void);
extern s32 fileAsyncf(s32, s32, const char *, ...);
extern u8 *fileAllocf(s32, const char *, ...);
extern void *memcpy(void *, const void *, u32);
extern void fileFree(void *);
extern void __assert2(const char *, s32, const char *, const char *, ...);
extern const char lbl_80327088[];
s32 camLoadRoadAsync(const char *mapName);

s32 camLoadRoadAsync(const char *mapName) {
    u8 *cam = (u8 *)camPtrTbl[5];
    s32 res;
    u8 *fp;
    void *buf;
    if (*(u32 *)cam & 1U) {
        __assert2(lbl_80327088, 0x34c, lbl_80327088 + 9, lbl_80327088 + 0x2a);
    }
    res = fileAsyncf(0, 0, lbl_80327088 + 0x43, getMapdataDvdRoot(), mapName);
    if (res == 0) {
        return 0;
    }
    if (res == -1) {
        return 1;
    }
    fp = fileAllocf(0, lbl_80327088 + 0x43, getMapdataDvdRoot(), mapName);
    if (fp == 0 || (s32)fp == -1) {
        return 1;
    }
    buf = __memAlloc(1, (*(u32 *)(*(u8 **)(fp + 0xa4) + 4) + 0x1fU) & ~0x1fU);
    *(void **)(cam + 0x254) = buf;
    memcpy(buf, *(void **)(*(u8 **)(fp + 0xa4)), *(u32 *)(*(u8 **)(fp + 0xa4) + 4));
    fileFree(fp);
    *(u32 *)cam |= 7U;
    func_8004f724((s32)*(void **)(cam + 0x254));
    *(u16 *)(cam + 8) = 1;
    *(s32 *)(cam + 0x110) = 0;
    *(s32 *)(cam + 0x114) = 0;
    *(f32 *)(cam + 0x180) = 0.0f;
    *(u16 *)(cam + 0xa) = 0;
    *(f32 *)(cam + 0xec) = 1.0f;
    *(f32 *)(cam + 0xe8) = 0.0f;
    *(u32 *)cam &= ~0x800U;
    return 1;
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern void __assert2(const char *, s32, const char *, const char *, ...);
extern const char lbl_80327088[];
extern void __assert2(const char *, s32, const char *, const char *, ...);
void camLoadRoadNoRead(void *road);

void camLoadRoadNoRead(void *road) {
    u8 *cam = (u8 *)camPtrTbl[5];
    if (*(u32 *)cam & 1U) {
        __assert2(lbl_80327088, 0x378, lbl_80327088 + 9, lbl_80327088 + 0x2a);
    }
    *(void **)(cam + 0x254) = road;
    *(u32 *)cam |= 3U;
    func_8004f724((s32)road);
    *(u16 *)(cam + 8) = 1;
    *(s32 *)(cam + 0x110) = 0;
    *(s32 *)(cam + 0x114) = 0;
    *(f32 *)(cam + 0x180) = 0.0f;
    *(u16 *)(cam + 0xa) = 0;
    *(f32 *)(cam + 0xec) = 1.0f;
    *(f32 *)(cam + 0xe8) = 0.0f;
    *(u32 *)cam &= ~0x00000800U;
}
}

extern "C" {
extern f32 lbl_805adf7c;
extern void func_80058b14(void);
extern void C_MTXLookAt(void *, const void *, const void *, const void *);
extern void PSMTXRotRad(void *, char, f32);
extern void PSMTXTrans(void *, f32, f32, f32);
extern void PSMTXConcat(const void *, const void *, void *);
extern void wpadRumbleOn(s32);
extern f64 sqrt(f64);

f32 func_80055c10(u8 *cam);
f32 func_80055c10(u8 *cam) {
    u32 flags;
    if (cam == 0) {
        __assert2(lbl_80327088, 0x3ff, lbl_80327088 + 0x59, lbl_80327088 + 0x5f);
    }
    flags = *(u32 *)(cam + 4);
    if (flags & 0x00004000U) {
        return 0.0f;
    }
    if (flags & 0x00008000U) {
        return 25.0f;
    }
    if (flags & 0x00010000U) {
        return 50.0f;
    }
    if (flags & 0x00020000U) {
        return 75.0f;
    }
    if (flags & 0x00040000U) {
        return 100.0f;
    }
    if (flags & 0x00000800U) {
        return 125.0f;
    }
    __assert2(lbl_80327088, 0x411, lbl_80327088 + 0x68, lbl_80327088 + 0x5f);
    return 125.0f;
}

#define CAM_OS_TICKS_TO_MSEC(ticks) ((ticks) / ((*(u32 *)0x800000f8U >> 2) / 1000U))

void camMain(void);
void camMain(void) {
    f32 rotMtx[3][4];
    f32 transMtx[3][4];
    s32 dur;
    s32 i;
    u8 *cam;
    {
        f32 f2 = lbl_805adf7c;
        f32 f3 = lbl_80407d88[0x38 / 4];
        f32 f0 = lbl_80407d88[0x3c / 4];
        lbl_805adf80 = ((f2 * f3 - f3 * f0) / (f0 - f3)) / f2;
    }
    func_80058b14();
    for (i = 0; i < 15; i++) {
        cam = (u8 *)camPtrTbl[i];
        if (cam == 0) {
            continue;
        }
        {
            void (*cb)(void *) = *(void (**)(void *))(cam + 0x258);
            if (cb != 0) {
                cb(cam);
            }
        }
        C_MTXLookAt((void *)(cam + 0x54), cam + 0x15c, cam + 0x174, cam + 0x168);
        if (*(u16 *)((u8 *)camPtrTbl[i] + 0xa) == 0) {
            PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * *(f32 *)(cam + 0x84));
        } else {
            PSMTXRotRad(rotMtx, 'x', 0.01745329238474369f * *(f32 *)(cam + 0x84));
        }
        PSMTXTrans(transMtx, *(f32 *)(cam + 0x88), *(f32 *)(cam + 0x8c), *(f32 *)(cam + 0x90));
        if (*(u32 *)cam & 0x00080000U) {
            dur = *(s32 *)(cam + 0x298);
            s64 now = *(s64 *)((u8 *)gp + 0xf8);
            if (dur > 0 && CAM_OS_TICKS_TO_MSEC(now - *(s64 *)(cam + 0x290)) > (s64)dur) {
                *(u32 *)cam &= ~0x00080000U;
                wpadRumbleOff(0);
            } else {
                f32 mag = (f32)sqrt(
                    *(f32 *)(cam + 0x29c) * *(f32 *)(cam + 0x29c) +
                    *(f32 *)(cam + 0x2a0) * *(f32 *)(cam + 0x2a0) +
                    *(f32 *)(cam + 0x2a4) * *(f32 *)(cam + 0x2a4)
                );
                f32 ratio = mag / 500.0f;
                s32 onMs = (s32)(13000.0f * ratio);
                s32 offMs = (s32)(50.0f * (1.0f - ratio));
                if (*(s32 *)(cam + 0x2a8) != -1 && onMs != 0 && offMs != 0) {
                    s32 toggle = 0;
                    if (*(s32 *)(cam + 0x2a8) == 0) {
                        wpadRumbleOn(0);
                        if (CAM_OS_TICKS_TO_MSEC(now - *(s64 *)(cam + 0x2b0)) > (s64)onMs) {
                            toggle = 1;
                        }
                    } else {
                        wpadRumbleOff(0);
                        if (CAM_OS_TICKS_TO_MSEC(now - *(s64 *)(cam + 0x2b0)) > (s64)offMs) {
                            toggle = 1;
                        }
                    }
                    if (toggle != 0) {
                        *(s32 *)(cam + 0x2a8) = 1 - *(s32 *)(cam + 0x2a8);
                        *(s64 *)(cam + 0x2b0) = *(s64 *)((u8 *)gp + 0xf8);
                    }
                }
                if ((*(u32 *)((u8 *)gp + 0x14) & 3U) < 2U) {
                    PSMTXTrans((void *)(cam + 0x260), *(f32 *)(cam + 0x29c), *(f32 *)(cam + 0x2a0), *(f32 *)(cam + 0x2a4));
                } else {
                    PSMTXTrans((void *)(cam + 0x260), -*(f32 *)(cam + 0x29c), -*(f32 *)(cam + 0x2a0), -*(f32 *)(cam + 0x2a4));
                }
                PSMTXConcat((const void *)(cam + 0x260), transMtx, transMtx);
                if (*(s32 *)(cam + 0x158) == 1 && *(f32 *)(cam + 0x2a4) > 0.0f) {
                    f32 halfH = *(f32 *)(cam + 0x184) * (f32)tan(0.01745329238474369f * (*(f32 *)(cam + 0x188) / 2.0f));
                    f32 c = (f32)cos((1.5707963705062866f * (f32)*(u32 *)((u8 *)gp + 0x14)) / 4.0f);
                    f32 amp = *(f32 *)(cam + 0x184) * (*(f32 *)(cam + 0x2a4) - 1.0f);
                    f32 halfW;
                    halfH += (amp * (1.0f - c)) / 2.0f;
                    halfW = halfH * *(f32 *)(cam + 0x18c);
                    *(f32 *)(cam + 0xf0) = halfH;
                    *(f32 *)(cam + 0xf4) = -halfH;
                    *(f32 *)(cam + 0xf8) = -halfW;
                    *(f32 *)(cam + 0xfc) = halfW;
                    C_MTXOrtho((void *)(cam + 0x94), *(f32 *)(cam + 0xf0), *(f32 *)(cam + 0xf4), *(f32 *)(cam + 0xf8), *(f32 *)(cam + 0xfc), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
                }
            }
        }
        PSMTXConcat(rotMtx, (const void *)(cam + 0x54), (void *)(cam + 0x54));
        PSMTXConcat(transMtx, (const void *)(cam + 0x54), (void *)(cam + 0x54));
    }
}

extern u32 lbl_805ae7bc;
extern void *marioGetPtr(void);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern u8 lbl_805ae7c0;
extern f32 lbl_805ae7c4;
extern void func_80054784(void);
extern s32 marioGetGravity(void);
extern void func_80054080(u8 *cam, u8 *mario, void *out);
extern void *hitCheckFilter(s32 (*cb)(u8 *, u8 *), f32 *hx, f32 *hy, f32 *hz, f32 *dist, f32 *nx, f32 *ny, f32 *nz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
extern u32 hitGetAttr(void *hit);

typedef struct {
    u8 pad0[0x104];
    f32 f104;
    f32 f108;
    f32 f10c;
    u8 *f110;
    void *f114;
    f32 f118;
    f32 f11c;
    f32 f120;
    f32 f124;
} CamWorkY;

void func_80055ce0(u8 *cam);
void func_80055ce0(u8 *cam) {
    CamWorkY *cw = (CamWorkY *)cam;
    u8 *mario = (u8 *)marioGetPtr();
    f32 dy;
    f32 dx;
    f32 dz;

    if (*(u32 *)cam & 0x800U) {
        func_80054784();
        return;
    }

    if (marioGetGravity() != 2 && marioGetGravity() != 3) {
        func_80054080(cam, mario, cam + 0x130);
        func_80054784();
    }

    if (*(u32 *)cam & 0x200U) {
        *(f32 *)(cam + 0x100) += *(f32 *)(cam + 0x2e4) * (0.08f * (*(f32 *)(mario + 0x5c) - *(f32 *)(cam + 0x100)));
        *(f32 *)(cam + 0x108) += *(f32 *)(cam + 0x2e4) * (0.08f * (*(f32 *)(mario + 0x64) - *(f32 *)(cam + 0x108)));
        if (distABf(*(f32 *)(cam + 0x100), *(f32 *)(cam + 0x108), *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x64)) < 1.0f) {
            *(u32 *)cam &= ~0x200U;
        }
    } else {
        *(f32 *)(cam + 0x100) = *(f32 *)(mario + 0x5c);
        *(f32 *)(cam + 0x108) = *(f32 *)(mario + 0x64);
    }

    dx = *(f32 *)(mario + 0x5c) - *(f32 *)(cam + 0x100);
    dz = *(f32 *)(mario + 0x64) - *(f32 *)(cam + 0x108);

    if (!(*(u32 *)cam & 0x400U)) {
        CamVec3 dir = { 0.0f, -1.0f, 0.0f };
        f32 minDist = 100000.0f;
        f32 hitYBest;
        f32 gravSign = 1.0f;
        f32 gravOffset = 0.0f;
        f32 speedScale = 1.0f;
        void *hitObj = NULL;
        s32 forceFollow = 0;
        s32 isAltHit = 0;
        f32 hx;
        f32 hy;
        f32 hz;
        f32 dist;
        f32 nx;
        f32 ny;
        f32 nz;

        if ((*(u32 *)(mario + 4) & 0x100U) || (*(u32 *)(mario + 4) & 0x00400000U)) {
            forceFollow = 1;
        }
        if (*(u32 *)cam & 0x00100000U) {
            forceFollow = 1;
        }
        if (*(u16 *)(mario + 0x2c) == 7) {
            forceFollow = 1;
            if (!(*(u32 *)mario & 0x00020000U)) {
                speedScale = 3.0f;
            }
        }
        if (marioGetGravity() == 2 || marioGetGravity() == 3) {
            forceFollow = 1;
        }
        if (marioGetGravity() == 1) {
            dir = (CamVec3){ 0.0f, 1.0f, 0.0f };
            gravSign = -1.0f;
            gravOffset = 202.52852f;
        }

        if (*(u32 *)mario & 0x100U) {
            void *h;
            dist = 5000.0f;
            h = hitCheckFilter(func_80055b58, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                               *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x60) + gravSign, *(f32 *)(mario + 0x64),
                               dir.x, dir.y, dir.z);
            if (h != NULL && dist < minDist) {
                minDist = dist;
                hitYBest = hy;
                hitObj = h;
            }
        } else {
            s32 i;
            if (*(s32 *)(mario + 0x570) == 0) {
                *(s32 *)(mario + 0x570) = 1;
                *(f32 *)(mario + 0x574) = *(f32 *)(mario + 0x5c);
                *(f32 *)(mario + 0x578) = *(f32 *)(mario + 0x60);
                *(f32 *)(mario + 0x57c) = *(f32 *)(mario + 0x64);
            }
            for (i = 0; i < *(s32 *)(mario + 0x570); i++) {
                CamVec3 *pt = (CamVec3 *)(mario + 0x574) + i;
                void *h;
                dist = 5000.0f;
                h = hitCheckFilter(func_80055b58, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                                   pt->x, *(f32 *)(mario + 0x60) + gravSign, pt->z,
                                   dir.x, dir.y, dir.z);
                if (h != NULL && dist < minDist) {
                    minDist = dist;
                    hitYBest = hy;
                    hitObj = h;
                }
            }
        }

        if (hitObj == NULL && *(void **)(cam + 0x110) == NULL) {
            isAltHit = 1;
            *(void **)(cam + 0x110) = NULL;
            hx = *(f32 *)(mario + 0x5c);
            hy = *(f32 *)(mario + 0x60) + gravSign;
            hz = *(f32 *)(mario + 0x64);
            if (*(s32 *)(mario + 0x1c4) != 0) {
                s32 i;
                for (i = 0; i < *(s32 *)(mario + 0x44c); i++) {
                    if (*(s32 *)((mario + i * 4) + 0x3ec) != 0) {
                        hx = *(f32 *)(mario + 0x450 + i * 0xc);
                        hy = gravSign + *(f32 *)(mario + 0x454 + i * 0xc);
                        hz = *(f32 *)(mario + 0x458 + i * 0xc);
                        break;
                    }
                }
            }
            hitObj = NULL;
            while (1) {
                void *h;
                dist = 5000.0f;
                h = hitCheckFilter(func_80055bb4, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                                   hx, hy, hz, dir.x, dir.y, dir.z);
                if (h == NULL) {
                    hitYBest = hy + gravSign;
                    minDist = __fabsf(*(f32 *)(mario + 0x60) - hitYBest);
                    break;
                }
                hitObj = h;
                hy -= gravSign;
            }
        }

        if (hitObj != NULL || *(void **)(cam + 0x110) != NULL || *(void **)(cam + 0x114) != NULL) {
            if (*(u32 *)(mario + 4) & 0x10U) {
                hitObj = NULL;
                forceFollow = 1;
            }
            if (hitObj != NULL) {
                if (isAltHit != 0) {
                    *(void **)(cam + 0x114) = hitObj;
                } else {
                    *(void **)(cam + 0x110) = hitObj;
                }
                *(f32 *)(cam + 0x118) = minDist;
                *(f32 *)(cam + 0x11c) = hitYBest;
            } else {
                *(f32 *)(cam + 0x118) = __fabsf(*(f32 *)(mario + 0x60) - *(f32 *)(cam + 0x11c));
            }

            if (forceFollow == 0 && ((*(u32 *)mario & 0x00010000U) || *(u16 *)(mario + 0x2c) == 3)) {
                if (hitGetAttr(*(void **)(mario + 0x1c8)) & 0x00200000U) {
                    if (*(f32 *)(cam + 0x118) < *(f32 *)(cam + 0x120)) {
                        *(f32 *)(cam + 0x10c) = *(f32 *)(cam + 0x11c);
                        *(f32 *)(lbl_805adf78 + 0x3c) = 0.0f;
                        *(f32 *)(lbl_805adf78 + 0x40) = 0.0f;
                        *(u32 *)lbl_805adf78 |= 1U;
                    } else {
                        if (*(f32 *)(cam + 0x10c) < *(f32 *)(mario + 0x60) - *(f32 *)(cam + 0x120)) {
                            *(f32 *)(cam + 0x10c) = *(f32 *)(mario + 0x60) - *(f32 *)(cam + 0x120);
                        }
                        *(f32 *)(lbl_805adf78 + 0x3c) = *(f32 *)(cam + 0x10c);
                        *(u32 *)lbl_805adf78 |= 1U;
                    }
                }
            } else if (forceFollow == 0 && ((*(u32 *)mario & 0x00020000U) || *(u16 *)(mario + 0x2c) == 10)) {
                if (gravSign > 0.0f) {
                    if (*(f32 *)(mario + 0xd8) > *(f32 *)(mario + 0x60)) {
                        *(f32 *)(cam + 0x10c) = (*(f32 *)(cam + 0x118) < *(f32 *)(cam + 0x120))
                                                    ? *(f32 *)(cam + 0x11c)
                                                    : (*(f32 *)(mario + 0x60) - *(f32 *)(cam + 0x120));
                    }
                } else {
                    if (*(f32 *)(mario + 0xd8) < *(f32 *)(mario + 0x60)) {
                        cw->f10c = (cw->f118 < cw->f120) ? cw->f11c : (*(f32 *)(mario + 0x60) - cw->f120 * gravSign);
                        cw->f10c -= gravOffset;
                    }
                }
                if (*(f32 *)(mario + 0xd8) - 12.5f > *(f32 *)(mario + 0x60)) {
                    *(f32 *)(lbl_805adf78 + 0x40) = 0.0f;
                    *(u32 *)lbl_805adf78 &= ~1U;
                }
            } else {
                cw->f124 = (cw->f110 != NULL) ? func_80055c10(cw->f110) : 75.0f;
                cw->f120 += 0.08f * (cw->f124 - cw->f120);
                cw->f10c = (cw->f118 < cw->f120) ? cw->f11c : (*(f32 *)(mario + 0x60) - cw->f120 * gravSign);
                cw->f10c -= gravOffset;
                if (*(f32 *)(cam + 0x118) >= *(f32 *)(cam + 0x120)) {
                    if (*(u32 *)lbl_805adf78 & 1U) {
                        *(u32 *)lbl_805adf78 &= ~1U;
                        if (*(f32 *)(lbl_805adf78 + 0x40) < *(f32 *)(lbl_805adf78 + 0x3c) - *(f32 *)(cam + 0x10c)) {
                            *(f32 *)(lbl_805adf78 + 0x40) = *(f32 *)(lbl_805adf78 + 0x3c) - *(f32 *)(cam + 0x10c);
                        }
                    }
                    *(f32 *)(cam + 0x10c) += *(f32 *)(lbl_805adf78 + 0x40);
                }
            }
        }

        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x6a) == 0) {
            if (*(f32 *)(cam + 0x10c) > 150.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 150.0f - *(f32 *)(cam + 0x120);
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x71) == 0) {
            if (*(f32 *)(cam + 0x10c) > 797.4715f) {
                *(f32 *)(cam + 0x10c) = 797.4715f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x78) == 0) {
            if (*(f32 *)(cam + 0x10c) > 1347.4714f) {
                *(f32 *)(cam + 0x10c) = 1347.4714f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x7f) == 0) {
            if (*(f32 *)(cam + 0x10c) < -150.0f) {
                *(f32 *)(cam + 0x10c) = -150.0f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x86) == 0) {
            if (*(f32 *)(cam + 0x10c) > 275.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 275.0f - *(f32 *)(cam + 0x120);
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x8d) == 0) {
            if (*(f32 *)(cam + 0x10c) < 675.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 675.0f - *(f32 *)(cam + 0x120);
            }
        }

        func_80056948(cam);
        if ((*(u32 *)cam & 0x100U) && *(f32 *)(cam + 0x10c) < 0.0f) {
            *(f32 *)(cam + 0x10c) = 0.0f;
        }

        if ((*(u32 *)mario & 0x00020000U) && *(s32 *)(mario + 0x12c) > 400) {
            if (lbl_805ae7c0 == 0) {
                lbl_805ae7c4 = *(f32 *)(cam + 0x104) - *(f32 *)(mario + 0x60);
            }
            *(f32 *)(cam + 0x104) = *(f32 *)(mario + 0x60) + lbl_805ae7c4;
            if (*(f32 *)(cam + 0x104) > *(f32 *)(cam + 0x10c)) {
                lbl_805ae7c0 = 1;
            } else {
                lbl_805ae7c0 = 0;
            }
        } else {
            lbl_805ae7c0 = 0;
        }

        if (lbl_805ae7c0 == 0) {
            f32 step = speedScale * (*(f32 *)(cam + 0x2e4) * (0.08f * (*(f32 *)(cam + 0x10c) - *(f32 *)(cam + 0x104))));
            if (*(f32 *)(cam + 0x2e4) == 1.0f && speedScale == 1.0f && step > 5.0f) {
                step = 5.0f;
            }
            if (__fabsf(step) < 0.08f) {
                *(f32 *)(cam + 0x104) = *(f32 *)(cam + 0x10c);
            } else {
                *(f32 *)(cam + 0x104) += step;
            }
        }

        dy = *(f32 *)(cam + 0x10c) - *(f32 *)(cam + 0x104);
    }

    *(f32 *)(cam + 0x2e0) = (f32)sqrt(dz * dz + (dx * dx + dy * dy));

    if (*(u32 *)cam & 0x20U) {
        CamVec3 dir2 = { 0.0f, -1.0f, 0.0f };
        f32 gravSign2 = 1.0f;
        f32 gravOffset2 = 0.0f;
        *(u32 *)cam &= ~0x20U;
        if (marioGetGravity() == 1) {
            dir2 = (CamVec3){ 0.0f, 1.0f, 0.0f };
            gravSign2 = -1.0f;
            gravOffset2 = 202.52852f;
        }
        *(f32 *)(cam + 0x120) = *(f32 *)(cam + 0x124);
        cw->f10c = (cw->f118 < cw->f120) ? cw->f11c : (*(f32 *)(mario + 0x60) - cw->f120 * gravSign2);
        cw->f10c -= gravOffset2;
        cw->f104 = cw->f10c;

        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x6a) == 0) {
            if (*(f32 *)(cam + 0x10c) > 100.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 100.0f - *(f32 *)(cam + 0x120);
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x71) == 0) {
            if (*(f32 *)(cam + 0x10c) > 797.4715f) {
                *(f32 *)(cam + 0x10c) = 797.4715f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x78) == 0) {
            if (*(f32 *)(cam + 0x10c) > 1347.4714f) {
                *(f32 *)(cam + 0x10c) = 1347.4714f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x7f) == 0) {
            if (*(f32 *)(cam + 0x10c) < -150.0f) {
                *(f32 *)(cam + 0x10c) = -150.0f;
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x86) == 0) {
            if (*(f32 *)(cam + 0x10c) > 275.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 275.0f - *(f32 *)(cam + 0x120);
            }
        }
        if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x8d) == 0) {
            if (*(f32 *)(cam + 0x10c) < 675.0f - *(f32 *)(cam + 0x120)) {
                *(f32 *)(cam + 0x10c) = 675.0f - *(f32 *)(cam + 0x120);
            }
        }

        func_80056948(cam);
        if ((*(u32 *)cam & 0x100U) && *(f32 *)(cam + 0x10c) < 0.0f) {
            *(f32 *)(cam + 0x10c) = 0.0f;
        }

        *(f32 *)(cam + 0x104) = *(f32 *)(cam + 0x10c);
        *(f32 *)(cam + 0x2e4) = 1.0f;
        *(u32 *)lbl_805adf78 = 0;
        *(f32 *)(lbl_805adf78 + 0x3c) = 0.0f;
        *(f32 *)(lbl_805adf78 + 0x40) = 0.0f;
    }

    if (*(u16 *)(mario + 0x2c) == 0x49) {
        *(f32 *)(cam + 0x104) = *(f32 *)(cam + 0x10c);
    }
}
extern const char *func_80053d1c(f32 x, f32 y, f32 z);
extern void func_80052734(u8 *cam, u8 *sub, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 a);
extern u32 func_80129db8(void);
extern void PSVECSubtract(const void *a, const void *b, void *dst);
extern void PSVECAdd(const void *a, const void *b, void *dst);
extern f32 compAngle(f32 a, f32 b);
extern f32 intplGetValue(s32 mode, f32 min, f32 max, s32 cur, s32 total);
extern f64 atan2(f64 y, f64 x);

void cam3dMain(u8 *cam);
void cam3dMain(u8 *cam) {
    if (*(s32 *)(cam + 4) != 5) {
        __assert2(lbl_80327088, 0x5f4, lbl_80327088 + 0x94, lbl_80327088 + 0xac);
    }
    if (*(u32 *)cam & 0x00040000U) {
        return;
    }

    switch (*(u16 *)(cam + 8)) {
        case 0:
            break;
        case 1:
        case 2: {
            u8 *sub = cam + 0x134;
            u8 *mario = (u8 *)marioGetPtr();
            func_80055ce0(cam);
            if (*(u32 *)cam & 2U) {
                const char *mapName;
                const char *road = func_80053d1c(*(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x60), *(f32 *)(mario + 0x64));
                s32 forceMario = 0;
                if (road != NULL) {
                    mapName = (const char *)(gp + 0x44);
                    if (strcmp(mapName, lbl_80327088 + 0xbd) == 0 &&
                        strcmp(road, lbl_80327088 + 0xc4) == 0) {
                        forceMario = 1;
                    }
                    if (strcmp(mapName, lbl_80327088 + 0xbd) == 0 &&
                        strcmp(road, lbl_80327088 + 0xe1) == 0) {
                        forceMario = 1;
                    }
                }
                if (!(*(u32 *)cam & 0x00200000U)) {
                    if (((*(u32 *)cam & 0x800U) || road == NULL) && forceMario == 0) {
                        func_80052734(cam, sub,
                            *(f32 *)(cam + 0x100), *(f32 *)(cam + 0x104), *(f32 *)(cam + 0x108),
                            *(f32 *)(cam + 0x100), *(f32 *)(cam + 0x104), *(f32 *)(cam + 0x108),
                            *(f32 *)(cam + 0x130));
                    } else {
                        func_80052734(cam, sub,
                            *(f32 *)(cam + 0x100), *(f32 *)(cam + 0x104), *(f32 *)(cam + 0x108),
                            *(f32 *)(mario + 0x5c), *(f32 *)(mario + 0x60), *(f32 *)(mario + 0x64),
                            *(f32 *)(cam + 0x130));
                    }
                }
            } else {
                u16 is3d = *(u16 *)(cam + 0xa);
                f32 *p = &lbl_80407d88[(is3d != 0 ? 1 : 0) * 8];
                if (is3d == 0) {
                    *(f32 *)(sub + 0x0c) = *(f32 *)(cam + 0x100);
                    *(f32 *)(sub + 0x10) = *(f32 *)(cam + 0x104) + p[1];
                    *(f32 *)(sub + 0x14) = *(f32 *)(cam + 0x108) + p[2];
                    *(f32 *)(sub + 0x18) = *(f32 *)(cam + 0x100);
                    *(f32 *)(sub + 0x1c) = *(f32 *)(sub + 0x10) + p[2] * (f32)sin(0.01745329238474369f * p[3]);
                    *(f32 *)(sub + 0x20) = *(f32 *)(sub + 0x14) - p[2] * (f32)cos(0.01745329238474369f * p[3]);
                } else {
                    *(f32 *)(sub + 0x0c) = *(f32 *)(cam + 0x100) + p[2] * -(f32)sin(1.5707963705062866);
                    *(f32 *)(sub + 0x10) = *(f32 *)(cam + 0x104) + p[1];
                    *(f32 *)(sub + 0x14) = *(f32 *)(cam + 0x108) + p[2] * (f32)cos(1.5707963705062866);
                    *(f32 *)(sub + 0x18) = *(f32 *)(sub + 0x0c) + p[2] * (f32)cos(0.01745329238474369f * p[3]);
                    *(f32 *)(sub + 0x1c) = *(f32 *)(sub + 0x10) + p[2] * (f32)sin(0.01745329238474369f * p[3]);
                    *(f32 *)(sub + 0x20) = *(f32 *)(sub + 0x14);
                }
            }

            lbl_805ae7bc = func_80129db8();
            switch (*(u16 *)(cam + 0xa)) {
                case 0: {
                    f32 *p = &lbl_80407d88[0];
                    if (lbl_805ae7bc == 2U) {
                        func_80058404(*(s32 *)(cam + 4), 0);
                    } else {
                        *(CamVec3 *)(cam + 0x1a8) = (CamVec3){ *(f32 *)(sub + 0x18), *(f32 *)(sub + 0x1c), *(f32 *)(sub + 0x20) };
                        *(CamVec3 *)(cam + 0x19c) = (CamVec3){ *(f32 *)(sub + 0x0c), *(f32 *)(sub + 0x10), *(f32 *)(sub + 0x14) };
                        {
                            CamVec3 up1 = { 0.0f, 1.0f, 0.0f };
                            *(CamVec3 *)(cam + 0x1b4) = up1;
                        }
                        {
                            CamVec3 up2 = { 0.0f, 1.0f, 0.0f };
                            *(CamVec3 *)(cam + 0x174) = up2;
                        }
                        *(f32 *)(cam + 0x1c0) = p[4];
                        *(f32 *)(cam + 0x1c4) = p[5];
                        *(f32 *)(cam + 0x1c8) = p[6];
                        *(f32 *)(cam + 0x1cc) = p[7];
                        {
                            CamVec3 diff;
                            PSVECSubtract(cam + 0x19c, cam + 0x1a8, &diff);
                            PSVECAdd(cam + 0x19c, &diff, cam + 0x19c);
                        }
                        if (*(void (**)(s32, u8 *))(cam + 0x25c) != NULL) {
                            (*(void (**)(s32, u8 *))(cam + 0x25c))(0, cam);
                        }
                    }
                    break;
                }
                case 1:
                default: {
                    f32 *p = &lbl_80407d88[8];
                    if (lbl_805ae7bc == 2U) {
                        func_80058404(*(s32 *)(cam + 4), 1);
                    } else {
                        *(CamVec3 *)(cam + 0x1a8) = (CamVec3){ *(f32 *)(sub + 0x18), *(f32 *)(sub + 0x1c), *(f32 *)(sub + 0x20) };
                        *(CamVec3 *)(cam + 0x19c) = (CamVec3){ *(f32 *)(sub + 0x0c), *(f32 *)(sub + 0x10), *(f32 *)(sub + 0x14) };
                        {
                            CamVec3 up1 = { 0.0f, 1.0f, 0.0f };
                            *(CamVec3 *)(cam + 0x1b4) = up1;
                        }
                        {
                            CamVec3 up2 = { 0.0f, 1.0f, 0.0f };
                            *(CamVec3 *)(cam + 0x174) = up2;
                        }
                        *(f32 *)(cam + 0x1c0) = p[4];
                        *(f32 *)(cam + 0x1c4) = p[5];
                        *(f32 *)(cam + 0x1c8) = p[6];
                        *(f32 *)(cam + 0x1cc) = p[7];
                        if (*(void (**)(s32, u8 *))(cam + 0x25c) != NULL) {
                            (*(void (**)(s32, u8 *))(cam + 0x25c))(1, cam);
                        }
                    }
                    break;
                }
            }
            break;
        }
    }

    if ((*(u32 *)camPtrTbl[11] & 0x10000000U) && !(*(u32 *)cam & 0x00200000U) && (*(u32 *)cam & 1U)) {
        u8 *rw = func_80053198();
        u8 *cur = NULL;
        if (*(s32 *)(rw + 0xc8) == 0 && *(s32 *)(rw + 8) != 0) {
            cur = *(u8 **)(rw + 0x2c);
        }
        if (cur != NULL && *(s32 *)(cur + 0x84) != 0 && *(s32 *)(cur + 0x28) != 0) {
            s32 baseIdx = *(s32 *)(cur + 0xa0);
            s32 half = *(s32 *)(cur + 0xa4) / 2;
            CamVec3 *basePts = *(CamVec3 **)(*(u8 **)rw + 0xf8) + baseIdx;
            CamVec3 *midPts = *(CamVec3 **)(*(u8 **)rw + 0xf8) + (baseIdx + half);
            s32 hi;
            s32 lo;
            s32 idxHi;
            s32 idxLo;
            f32 margin;
            f32 ang;
            const char *mapName;

            for (hi = 0; hi < half; hi++) {
                if (midPts[hi].y >= 0.0f && midPts[hi].y <= 1.0f) {
                    break;
                }
            }
            idxHi = hi + 1;
            for (lo = half - 1; lo >= 0; lo--) {
                if (midPts[lo].y >= 0.0f && midPts[lo].y <= 1.0f) {
                    break;
                }
            }
            idxLo = lo - 1;

            ang = *(f32 *)(camPtrTbl[*(s32 *)(cam + 4)] + 0x180);
            margin = 58.0f;
            mapName = (const char *)(gp + 0x44);
            if (strcmp(mapName, lbl_80327088 + 0xfc) == 0 ||
                strcmp(mapName, lbl_80327088 + 0x103) == 0) {
                margin = 84.0f;
            }
            if ((compAngle(0.0f, ang) > -45.0f && compAngle(0.0f, ang) < 45.0f) ||
                (compAngle(180.0f, ang) > -45.0f && compAngle(180.0f, ang) < 45.0f)) {
                f32 xLo = basePts[idxLo].x;
                f32 xHi = basePts[idxHi].x;
                if (__fabsf(xHi - xLo) > 1.0f) {
                    f32 a = 10.0f * xHi;
                    f32 b = 10.0f * xLo;
                    if (strcmp((const char *)(gp + 0x44), lbl_80327088 + 0x10a) == 0) {
                        a += margin;
                        b = a;
                    } else {
                        if (a > b) {
                            f32 t = a;
                            a = b;
                            b = t;
                        }
                        a += margin;
                        b -= margin;
                        if (a > b) {
                            f32 t = a;
                            a = b;
                            b = t;
                        }
                    }
                    if (*(f32 *)(cam + 0x1a8) < a) {
                        *(f32 *)(cam + 0x19c) = a;
                        *(f32 *)(cam + 0x1a8) = a;
                    } else if (*(f32 *)(cam + 0x1a8) > b) {
                        *(f32 *)(cam + 0x19c) = b;
                        *(f32 *)(cam + 0x1a8) = b;
                    }
                } else if (idxHi == idxLo) {
                    f32 prev;
                    f32 next;
                    f32 c;
                    c = 10.0f * xHi;
                    prev = 10.0f * basePts[(u32)(idxHi - 1)].x;
                    next = 10.0f * basePts[(u32)(idxHi + 1)].x;
                    if (__fabs(prev - c) < __fabs(c - next)) {
                        c += margin;
                        if (*(f32 *)(cam + 0x1a8) < c) {
                            *(f32 *)(cam + 0x19c) = c;
                            *(f32 *)(cam + 0x1a8) = c;
                        }
                    } else {
                        c -= margin;
                        if (*(f32 *)(cam + 0x1a8) > c) {
                            *(f32 *)(cam + 0x19c) = c;
                            *(f32 *)(cam + 0x1a8) = c;
                        }
                    }
                }
            }
        }
    }

    if (*(u32 *)cam & 0x40U) {
        *(CamVec3 *)(cam + 0x168) = *(CamVec3 *)(cam + 0x1a8);
        *(CamVec3 *)(cam + 0x15c) = *(CamVec3 *)(cam + 0x19c);
        *(u32 *)cam &= ~0x40U;
    }

    switch (*(u16 *)(cam + 8)) {
        case 0:
            break;
        case 1: {
            f32 t;
            f32 tFov;
            f32 d1;
            f32 d0;
            f32 yaw1;
            f32 yaw0;
            f32 pitch1;
            f32 pitch0;
            f32 d;
            f32 yaw;
            f32 pitch;

            if (*(s32 *)(cam + 0xe4) < *(s32 *)(cam + 0xe0)) {
                s64 t0 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(cam + 0xd8));
                s64 t1 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8));
                *(s32 *)(cam + 0xe4) = (s32)(t1 - t0);
            } else {
                *(s32 *)(cam + 0xe4) = *(s32 *)(cam + 0xe0);
            }

            t = intplGetValue(11, 0.0f, 1.0f, *(s32 *)(cam + 0xe4), *(s32 *)(cam + 0xe0));
            if (*(u16 *)(cam + 0xa) == 0) {
                *(f32 *)(cam + 0xec) = t;
                *(f32 *)(cam + 0xe8) = 1.0f - t;
            } else {
                *(f32 *)(cam + 0xe8) = t;
                *(f32 *)(cam + 0xec) = 1.0f - t;
            }

            if (*(u16 *)(cam + 0xa) == 1) {
                tFov = intplGetValue(3, 0.0f, 1.0f, *(s32 *)(cam + 0xe4), *(s32 *)(cam + 0xe0));
            } else {
                tFov = t;
            }

            if (t != 1.0f) {
                f32 omt = 1.0f - t;
                *(f32 *)(cam + 0x168) = *(f32 *)(cam + 0x1a8) * t + *(f32 *)(cam + 0x1e0) * omt;
                *(f32 *)(cam + 0x16c) = *(f32 *)(cam + 0x1ac) * t + *(f32 *)(cam + 0x1e4) * omt;
                *(f32 *)(cam + 0x170) = *(f32 *)(cam + 0x1b0) * t + *(f32 *)(cam + 0x1e8) * omt;
            } else {
                *(f32 *)(cam + 0x168) += 0.2f * (*(f32 *)(cam + 0x1a8) - *(f32 *)(cam + 0x168));
                *(f32 *)(cam + 0x16c) += 0.2f * (*(f32 *)(cam + 0x1ac) - *(f32 *)(cam + 0x16c));
                *(f32 *)(cam + 0x170) += 0.2f * (*(f32 *)(cam + 0x1b0) - *(f32 *)(cam + 0x170));
            }

            d1 = PSVECDistance(cam + 0x1a8, cam + 0x19c);
            d0 = PSVECDistance(cam + 0x1e0, cam + 0x1d4);
            yaw1 = 0.01745329238474369f * angleABf(*(f32 *)(cam + 0x1a8), *(f32 *)(cam + 0x1b0), *(f32 *)(cam + 0x19c), *(f32 *)(cam + 0x1a4));
            yaw0 = 0.01745329238474369f * angleABf(*(f32 *)(cam + 0x1e0), *(f32 *)(cam + 0x1e8), *(f32 *)(cam + 0x1d4), *(f32 *)(cam + 0x1dc));
            {
                f32 dist = distABf(*(f32 *)(cam + 0x19c), *(f32 *)(cam + 0x1a4), *(f32 *)(cam + 0x1a8), *(f32 *)(cam + 0x1b0));
                f32 dy = *(f32 *)(cam + 0x1a0) - *(f32 *)(cam + 0x1ac);
                pitch1 = (f32)atan2(dy, dist);
            }
            {
                f32 dist = distABf(*(f32 *)(cam + 0x1d4), *(f32 *)(cam + 0x1dc), *(f32 *)(cam + 0x1e0), *(f32 *)(cam + 0x1e8));
                f32 dy = *(f32 *)(cam + 0x1d8) - *(f32 *)(cam + 0x1e4);
                pitch0 = (f32)atan2(dy, dist);
            }

            if (__fabsf(yaw1 - yaw0) > 3.1415927410125732f) {
                if (yaw0 > yaw1) {
                    yaw1 += 6.2831854820251465f;
                } else {
                    yaw0 += 6.2831854820251465f;
                }
            }

            d = d1 * t + d0 * (1.0f - t);
            yaw = yaw1 * t + yaw0 * (1.0f - t);
            pitch = pitch1 * t + pitch0 * (1.0f - t);

            if (t != 1.0f) {
                *(f32 *)(cam + 0x15c) = *(f32 *)(cam + 0x168) + (d * (f32)sin(yaw)) * (f32)cos(pitch);
                *(f32 *)(cam + 0x160) = *(f32 *)(cam + 0x16c) + d * (f32)sin(pitch);
                *(f32 *)(cam + 0x164) = *(f32 *)(cam + 0x170) - (d * (f32)cos(yaw)) * (f32)cos(pitch);
            } else {
                *(f32 *)(cam + 0x15c) += 0.2f * (*(f32 *)(cam + 0x19c) - *(f32 *)(cam + 0x15c));
                *(f32 *)(cam + 0x160) += 0.2f * (*(f32 *)(cam + 0x1a0) - *(f32 *)(cam + 0x160));
                *(f32 *)(cam + 0x164) += 0.2f * (*(f32 *)(cam + 0x1a4) - *(f32 *)(cam + 0x164));
            }

            *(f32 *)(cam + 0x188) = *(f32 *)(cam + 0x1c0) * tFov + *(f32 *)(cam + 0x1f8) * (1.0f - tFov);
            *(f32 *)(cam + 0x18c) = *(f32 *)(cam + 0x1c4) * t + *(f32 *)(cam + 0x1fc) * (1.0f - t);
            *(f32 *)(cam + 0x190) = *(f32 *)(cam + 0x1c8) * t + *(f32 *)(cam + 0x200) * (1.0f - t);
            *(f32 *)(cam + 0x194) = *(f32 *)(cam + 0x1cc) * t + *(f32 *)(cam + 0x204) * (1.0f - t);

            if (*(s32 *)(cam + 0xe4) > *(s32 *)(cam + 0xe0) / 2) {
                *(u32 *)(cam + 0x158) = *(u32 *)(cam + 0x198);
            }
            break;
        }
        case 2: {
            switch (*(s32 *)(cam + 0x250)) {
                case 0: {
                    f32 t;
                    f32 d1;
                    f32 d0;
                    f32 yaw1;
                    f32 yaw0;
                    f32 pitch1;
                    f32 pitch0;
                    f32 d;
                    f32 yaw;
                    f32 pitch;
                    s32 proj;
                    f32 *p;

                    if (*(s32 *)(cam + 0xe4) < *(s32 *)(cam + 0x248)) {
                        s64 t0 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(cam + 0x240));
                        s64 t1 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8));
                        *(s32 *)(cam + 0xe4) = (s32)(t1 - t0);
                    } else {
                        *(s32 *)(cam + 0xe4) = *(s32 *)(cam + 0x248);
                    }

                    t = intplGetValue(*(s32 *)(cam + 0x24c), 0.0f, 1.0f, *(s32 *)(cam + 0xe4), *(s32 *)(cam + 0x248));
                    *(f32 *)(cam + 0x168) = *(f32 *)(cam + 0x230) * t + *(f32 *)(cam + 0x218) * (1.0f - t);
                    *(f32 *)(cam + 0x16c) = *(f32 *)(cam + 0x234) * t + *(f32 *)(cam + 0x21c) * (1.0f - t);
                    *(f32 *)(cam + 0x170) = *(f32 *)(cam + 0x238) * t + *(f32 *)(cam + 0x220) * (1.0f - t);

                    d1 = PSVECDistance(cam + 0x230, cam + 0x224);
                    d0 = PSVECDistance(cam + 0x218, cam + 0x20c);
                    yaw1 = 0.01745329238474369f * angleABf(*(f32 *)(cam + 0x230), *(f32 *)(cam + 0x238), *(f32 *)(cam + 0x224), *(f32 *)(cam + 0x22c));
                    yaw0 = 0.01745329238474369f * angleABf(*(f32 *)(cam + 0x218), *(f32 *)(cam + 0x220), *(f32 *)(cam + 0x20c), *(f32 *)(cam + 0x214));
                    {
                        f32 dist = distABf(*(f32 *)(cam + 0x224), *(f32 *)(cam + 0x22c), *(f32 *)(cam + 0x230), *(f32 *)(cam + 0x238));
                        f32 dy = *(f32 *)(cam + 0x228) - *(f32 *)(cam + 0x234);
                        pitch1 = (f32)atan2(dy, dist);
                    }
                    {
                        f32 dist = distABf(*(f32 *)(cam + 0x20c), *(f32 *)(cam + 0x214), *(f32 *)(cam + 0x218), *(f32 *)(cam + 0x220));
                        f32 dy = *(f32 *)(cam + 0x210) - *(f32 *)(cam + 0x21c);
                        pitch0 = (f32)atan2(dy, dist);
                    }

                    if (__fabsf(yaw1 - yaw0) > 3.1415927410125732f) {
                        if (yaw0 > yaw1) {
                            yaw1 += 6.2831854820251465f;
                        } else {
                            yaw0 += 6.2831854820251465f;
                        }
                    }

                    d = d1 * t + d0 * (1.0f - t);
                    yaw = yaw1 * t + yaw0 * (1.0f - t);
                    pitch = pitch1 * t + pitch0 * (1.0f - t);

                    *(f32 *)(cam + 0x15c) = *(f32 *)(cam + 0x168) + (d * (f32)sin(yaw)) * (f32)cos(pitch);
                    *(f32 *)(cam + 0x160) = *(f32 *)(cam + 0x16c) + d * (f32)sin(pitch);
                    *(f32 *)(cam + 0x164) = *(f32 *)(cam + 0x170) - (d * (f32)cos(yaw)) * (f32)cos(pitch);

                    proj = *(s32 *)(cam + 0x208);
                    *(s32 *)(cam + 0x158) = proj;
                    p = &lbl_80407d88[(proj != 1 ? 1 : 0) * 8];
                    *(f32 *)(cam + 0x188) = p[4];
                    *(f32 *)(cam + 0x18c) = p[5];
                    *(f32 *)(cam + 0x190) = p[6];
                    *(f32 *)(cam + 0x194) = p[7];
                    break;
                }
                case 1: {
                    f32 t;
                    f32 omt;
                    if (*(s32 *)(cam + 0xe4) < *(s32 *)(cam + 0x248)) {
                        s64 t0 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(cam + 0x240));
                        s64 t1 = CAM_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8));
                        *(s32 *)(cam + 0xe4) = (s32)(t1 - t0);
                        t = intplGetValue(11, 0.0f, 1.0f, *(s32 *)(cam + 0xe4), *(s32 *)(cam + 0x248));
                    } else {
                        s32 proj;
                        f32 *p;
                        *(s32 *)(cam + 0xe4) = *(s32 *)(cam + 0x248);
                        *(u16 *)(cam + 8) = 1;
                        *(s64 *)(cam + 0xd8) = *(s64 *)(gp + 0xf8) - (s64)(u32)(*(s32 *)(cam + 0xe0) * ((*(u32 *)0x800000f8U >> 2) / 1000U));
                        *(s32 *)(cam + 0xe4) = *(s32 *)(cam + 0xe0);
                        if (*(u16 *)(cam + 0xa) == 0) {
                            proj = *(s32 *)&lbl_80407d88[0];
                        } else {
                            proj = *(s32 *)&lbl_80407d88[8];
                        }
                        *(s32 *)(cam + 0x158) = proj;
                        p = &lbl_80407d88[(proj != 1 ? 1 : 0) * 8];
                        *(f32 *)(cam + 0x188) = p[4];
                        *(f32 *)(cam + 0x18c) = p[5];
                        *(f32 *)(cam + 0x190) = p[6];
                        *(f32 *)(cam + 0x194) = p[7];
                        t = 1.0f;
                    }
                    omt = 1.0f - t;
                    *(f32 *)(cam + 0x15c) = *(f32 *)(cam + 0x19c) * t + *(f32 *)(cam + 0x20c) * omt;
                    *(f32 *)(cam + 0x160) = *(f32 *)(cam + 0x1a0) * t + *(f32 *)(cam + 0x210) * omt;
                    *(f32 *)(cam + 0x164) = *(f32 *)(cam + 0x1a4) * t + *(f32 *)(cam + 0x214) * omt;
                    *(f32 *)(cam + 0x168) = *(f32 *)(cam + 0x1a8) * t + *(f32 *)(cam + 0x218) * omt;
                    *(f32 *)(cam + 0x16c) = *(f32 *)(cam + 0x1ac) * t + *(f32 *)(cam + 0x21c) * omt;
                    *(f32 *)(cam + 0x170) = *(f32 *)(cam + 0x1b0) * t + *(f32 *)(cam + 0x220) * omt;
                    break;
                }
            }
            if (*(s32 *)(cam + 0x158) == 0) {
                *(f32 *)(cam + 0xec) = 0.0f;
                *(f32 *)(cam + 0xe8) = 1.0f;
            } else {
                *(f32 *)(cam + 0xec) = 1.0f;
                *(f32 *)(cam + 0xe8) = 0.0f;
            }
            break;
        }
    }

    *(f32 *)(cam + 0x184) = PSVECDistance(cam + 0x15c, cam + 0x168);
    *(f32 *)(cam + 0x180) = angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(cam + 0x168), *(f32 *)(cam + 0x170));
    if (*(u32 *)camPtrTbl[11] & 0x10000000U) {
        *(f32 *)(cam + 0x18c) = 1.6888887882232666f;
    }
    if (*(s32 *)(cam + 0x158) == 1) {
        f32 halfH = *(f32 *)(cam + 0x184) * (f32)tan(0.01745329238474369f * (*(f32 *)(cam + 0x188) / 2.0f));
        f32 halfW = halfH * *(f32 *)(cam + 0x18c);
        *(f32 *)(cam + 0xf0) = halfH;
        *(f32 *)(cam + 0xf4) = -halfH;
        *(f32 *)(cam + 0xf8) = -halfW;
        *(f32 *)(cam + 0xfc) = halfW;
        C_MTXOrtho(cam + 0x94, *(f32 *)(cam + 0xf0), *(f32 *)(cam + 0xf4), *(f32 *)(cam + 0xf8), *(f32 *)(cam + 0xfc), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
    } else {
        C_MTXPerspective(cam + 0x94, *(f32 *)(cam + 0x188), *(f32 *)(cam + 0x18c), *(f32 *)(cam + 0x190), *(f32 *)(cam + 0x194));
    }
    func_80058128(1, 5);
}

}
