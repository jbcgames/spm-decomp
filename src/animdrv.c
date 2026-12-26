#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805adf58;
extern u8 *gp;

extern s32 strcmp(const char *s1, const char *s2);
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);
extern void animPaperPoseDispSub(s32 camId, void *pose);
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void animPoseDrawMtx(s32 id, const void *mtx, s32 xluStage, f32 rotY, f32 scale);
extern void PSMTXCopy(const void *src, void *dst);
extern void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
extern void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void animPoseRefresh(void);
extern u8 lbl_8050a508[];
extern u8 *lbl_805ae7a8;
extern s32 lbl_805ae7ac;

extern void PSMTXRotRad(void *mtx, char axis, f32 rad);
extern void PSMTXConcat(const void *a, const void *b, void *ab);
extern void PSMTXScale(void *mtx, f32 x, f32 y, f32 z);
extern void pushGXModelMtx_JointNode__(f32 *tr, f32 sx, f32 sy, f32 sz);
extern void pushGXModelMtx_TransformNode__(f32 *tr);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AnimVec3;

extern const char lbl_80326828[];

#define CHECK_POSE_ID(id) \
    do { \
        if (!(((id) >= 0 && (id) < *(s32 *)(lbl_805adf58 + 0x14)) ? 1 : 0)) { \
            __assert2(lbl_80326828 + 0x9, 0x333, lbl_80326828 + 0x23a, lbl_80326828 + 0x25c, \
                (id), *(s32 *)(lbl_805adf58 + 0x14)); \
        } \
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + (id) * 0x188) & 1U)) { \
            __assert2(lbl_80326828 + 0x9, 0x336, lbl_80326828 + 0x27d, lbl_80326828 + 0x2af, \
                (id)); \
        } \
    } while (0)

void *animGetPtr(void);
s64 animTimeGetTime(void);
void animMain(void);
s32 func_80042ec8(s32 fileId, s32 animArg);
void animPosePeraOff(s32 id);
void animPoseSetLocalTimeRate(s32 id, f32 rate);
void animPoseSetStartTime(s32 id, s64 time);
s32 animPaperPoseGetId(const char *name, s32 group);
void func_80043b90(s32 id);
void func_80043ca4(s32 id);
void animPoseSetGXFunc(s32 id, void *cb, void *param);
f32 animPoseGetLoopTimes(s32 id);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseSetFlagF0Off(s32 id, u32 flag);
void animPoseSetFlagF4On(s32 id, u32 flag);
void animPoseSetFlagF4Off(s32 id, u32 flag);
void animPoseSetMaterialLightFlagOn(s32 id, u32 flag);
void animPoseSetMaterialLightFlagOff(s32 id, u32 flag);
void animPoseSetMaterialEvtColor(s32 id, const u8 *color);
void animPoseSetMaterialAnmColor(s32 id, u8 r, u8 g, u8 b, u8 a);
u32 animPoseGetFlagF0(s32 id);
u32 animPoseGetFlagF4(s32 id);
u32 animPoseGetMaterialEvtColor(s32 id);
void animPoseSetDispCallBack2(s32 id, void *cb, void *param);
f32 func_800451c4(s32 isLoop, f32 *outLoop, f32 cur, f32 start, f32 end);
void func_80047170(s32 mode);
void animPoseDraw(s32 id, s32 xluStage, f32 x, f32 y, f32 z, f32 rotY, f32 scale);
void animSetPaperTexObj(void *tex0, void *tex1, void *tex2, void *p3, void *p4, void *p5, s32 p6);
void animPaperPoseDisp(s32 camId, void *param);
void animSetPaperTexMtx(const void *m0, const void *m1, const void *m2);
void *animPoseGetAnimPosePtr(s32 id);
void *animPoseGetAnimDataPtr(s32 id);
void *animPoseGetAnimBaseDataPtr(s32 id);
void *animPoseGetCurrentAnim(s32 id);
s32 func_8004ca08(s32 id, s32 animArg);
void animPoseSetDispCallback(s32 id, void *cb, void *param);
s32 animPoseGetShapeIdx(s32 id, const char *name);
s32 animPoseGetGroupIdx(s32 id, const char *name);
extern void *__memAlloc(s32 heap, u32 size);
void *testAlloc(u32 size);
void func_8004cfa8(u8 *pose, void *mtx, f32 rotY, f32 scale);
void evalProc(s32 parentIdx, s32 nodeIdx);

void *animGetPtr(void) {
    return lbl_805adf58;
}

s64 animTimeGetTime(void) {
    return *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
}

void animMain(void) {
    dispEntry(0, 7, animPaperPoseDisp, NULL, 0.0f);
}

#pragma dont_inline on
s32 func_80042ec8(s32 fileId, s32 animArg) {
    u8 *fileEntry = *(u8 **)lbl_805adf58 + fileId * 0x10;
    u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    s32 i;
    s32 animNum = *(s32 *)(base + 0x148);
    if (animArg < 0) {
        const char *name = (const char *)animArg;
        for (i = 0; i < animNum; i++) {
            if (strcmp(*(const char **)(base + 0x1ac) + i * 0x40, name) == 0) {
                return i;
            }
        }
    } else if (animArg < animNum) {
        return animArg;
    }
    return 0;
}
#pragma dont_inline off

void animPosePeraOff(s32 id) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188) &= ~8U;
}

void animPoseSetLocalTimeRate(s32 id, f32 rate) {
    CHECK_POSE_ID(id);
    *(f32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0x4c) = rate;
}

void animPoseSetStartTime(s32 id, s64 time) {
    CHECK_POSE_ID(id);
    *(s64 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0x18) = time;
}

s32 animPaperPoseGetId(const char *name, s32 group) {
    s32 num;
    u8 *wp = lbl_805adf58;
    s32 i;
    num = *(s32 *)(wp + 0x14);
    for (i = 0; i < num; i++) {
        u8 *pose = *(u8 **)(wp + 0x10) + i * 0x188;
        if ((*(u32 *)pose & 1U) && (*(u32 *)(pose + 4) & 1U) && (*(u32 *)(pose + 4) & 2U)) {
            if (*(s32 *)(pose + 0xc) == group) {
                u8 *fileEntry = *(u8 **)wp + *(s32 *)(pose + 0x10) * 0x10;
                u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
                if (strcmp((const char *)(base + 4), name) == 0) {
                    break;
                }
            }
        }
    }
    if (i == *(s32 *)(wp + 0x14)) {
        i = -1;
    }
    return i;
}

void func_80043b90(s32 id) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (!(*(u32 *)pose & 0x400U)) {
        *(u32 *)pose |= 0x400U;
        *(s64 *)(pose + 0x28) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
    }
}

void func_80043ca4(s32 id) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (*(u32 *)pose & 0x400U) {
        *(u32 *)pose &= ~0x400U;
        *(s64 *)(pose + 0x18) = (*(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000)) -
                                (*(s64 *)(pose + 0x28) - *(s64 *)(pose + 0x18));
    }
}

void animPoseSetGXFunc(s32 id, void *cb, void *param) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    *(void **)(pose + 0xe8) = cb;
    *(void **)(pose + 0xec) = param;
}

f32 animPoseGetLoopTimes(s32 id) {
    CHECK_POSE_ID(id);
    return *(f32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0x8c);
}

void animPoseSetFlagF0On(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf0) |= flag;
}

void animPoseSetFlagF0Off(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf0) &= ~flag;
}

void animPoseSetFlagF4On(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf4) |= flag;
}

void animPoseSetFlagF4Off(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf4) &= ~flag;
}

void animPoseSetMaterialLightFlagOn(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf8) |= flag;
}

void animPoseSetMaterialLightFlagOff(s32 id, u32 flag) {
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf8) &= ~flag;
}

void animPoseSetMaterialEvtColor(s32 id, const u8 *color) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    pose[0xfc] = color[0];
    pose[0xfd] = color[1];
    pose[0xfe] = color[2];
    pose[0xff] = color[3];
}

void animPoseSetMaterialAnmColor(s32 id, u8 r, u8 g, u8 b, u8 a) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    pose[0x104] = r;
    pose[0x105] = g;
    pose[0x106] = b;
    pose[0x107] = a;
}

u32 animPoseGetFlagF0(s32 id) {
    CHECK_POSE_ID(id);
    return *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf0);
}

u32 animPoseGetFlagF4(s32 id) {
    CHECK_POSE_ID(id);
    return *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf4);
}

u32 animPoseGetMaterialEvtColor(s32 id) {
    CHECK_POSE_ID(id);
    return *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xfc);
}

void animPoseSetDispCallBack2(s32 id, void *cb, void *param) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    *(void **)(pose + 0x108) = cb;
    *(void **)(pose + 0x10c) = param;
}

f32 func_800451c4(s32 isLoop, f32 *outLoop, f32 cur, f32 start, f32 end) {
    f32 len = end - start;
    if (len == 0.0f) {
        *outLoop = cur - start;
        return start;
    }
    if (isLoop != 0) {
        f32 d = cur - start;
        if (d < 0.0f) {
            *outLoop = 0.0f;
            return start;
        }
        *outLoop = d / len;
        return cur - (f32)(s32)(*outLoop) * len;
    } else {
        if (cur < start) {
            *outLoop = 0.0f;
            return start;
        }
        if (cur > end) {
            *outLoop = (cur - start) / len;
            return end;
        }
        *outLoop = (cur - start) / len;
        return cur;
    }
}

void func_80047170(s32 mode) {
    switch (mode) {
        case 1:
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(0, 4, 5, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            break;
        case 0:
        case 2:
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(0, 4, 5, 0);
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            break;
        case 3:
            GXSetZMode(1, 3, 0);
            GXSetBlendMode(1, 4, 5, 0);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 0, 7, 0);
            break;
    }
    *(s32 *)(lbl_805adf58 + 0xe0) = mode;
}

void animPoseDraw(s32 id, s32 xluStage, f32 x, f32 y, f32 z, f32 rotY, f32 scale) {
    f32 mtx[3][4];
    PSMTXTrans(mtx, x, y, z);
    animPoseDrawMtx(id, mtx, xluStage, rotY, scale);
}

void animSetPaperTexObj(void *tex0, void *tex1, void *tex2, void *p3, void *p4, void *p5, s32 p6) {
    *(void **)(lbl_805adf58 + 0x30) = (p3 != NULL) ? tex0 : NULL;
    *(void **)(lbl_805adf58 + 0x34) = (p4 != NULL) ? tex1 : NULL;
    *(void **)(lbl_805adf58 + 0x38) = (p5 != NULL) ? tex2 : NULL;
    *(void **)(lbl_805adf58 + 0x24) = p3;
    *(void **)(lbl_805adf58 + 0x28) = p4;
    *(void **)(lbl_805adf58 + 0x2c) = p5;
    *(s32 *)(lbl_805adf58 + 0xd8) = p6;
    *(s32 *)(lbl_805adf58 + 0xdc) = p6;
}

void animPaperPoseDisp(s32 camId, void *param) {
    s32 i;
    u8 *pose = *(u8 **)(lbl_805adf58 + 0x10);
    (void)camId;
    (void)param;
    for (i = 0; i < *(s32 *)(lbl_805adf58 + 0x14); i++, pose += 0x188) {
        if ((*(u32 *)pose & 1U) && *(s32 *)(pose + 0x98) != -1) {
            animPaperPoseDispSub(0, pose);
        }
    }
}

void animSetPaperTexMtx(const void *m0, const void *m1, const void *m2) {
    if (m0 == NULL) {
        *(void **)(lbl_805adf58 + 0xcc) = NULL;
    } else {
        PSMTXCopy(m0, lbl_805adf58 + 0x3c);
        *(void **)(lbl_805adf58 + 0xcc) = lbl_805adf58 + 0x3c;
    }
    if (m1 == NULL) {
        *(void **)(lbl_805adf58 + 0xd0) = NULL;
    } else {
        PSMTXCopy(m1, lbl_805adf58 + 0x6c);
        *(void **)(lbl_805adf58 + 0xd0) = lbl_805adf58 + 0x6c;
    }
    if (m2 == NULL) {
        *(void **)(lbl_805adf58 + 0xd4) = NULL;
    } else {
        PSMTXCopy(m2, lbl_805adf58 + 0x9c);
        *(void **)(lbl_805adf58 + 0xd4) = lbl_805adf58 + 0x9c;
    }
}

void *animPoseGetAnimPosePtr(s32 id) {
    CHECK_POSE_ID(id);
    return *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
}

void *animPoseGetAnimDataPtr(s32 id) {
    u8 *pose;
    u8 *fileEntry;
    u8 *base;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    return *(void **)(*(u8 **)(base + 0x1ac) + *(s32 *)(pose + 0x14) * 0x40 + 0x3c);
}

void *animPoseGetAnimBaseDataPtr(s32 id) {
    u8 *pose;
    u8 *fileEntry;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    return **(void ***)(*(u8 **)(fileEntry + 8) + 0xa4);
}

void *animPoseGetCurrentAnim(s32 id) {
    u8 *pose;
    u8 *fileEntry;
    u8 *base;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    return *(u8 **)(base + 0x1ac) + *(s32 *)(pose + 0x14) * 0x40;
}

s32 func_8004ca08(s32 id, s32 animArg) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    return func_80042ec8(*(s32 *)(pose + 0x10), animArg);
}

void animPoseSetDispCallback(s32 id, void *cb, void *param) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    *(void **)(pose + 0x16c) = cb;
    *(void **)(pose + 0x170) = param;
}

s32 animPoseGetShapeIdx(s32 id, const char *name) {
    u8 *pose;
    u8 *fileEntry;
    u8 *base;
    s32 num;
    u8 *shape;
    s32 i;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    shape = *(u8 **)(base + 0x14c);
    num = *(s32 *)(base + 0xe8);
    for (i = 0; i < num; i++, shape += 0xa8) {
        if (strcmp((const char *)shape, name) == 0) {
            return i;
        }
    }
    return -1;
}

s32 animPoseGetGroupIdx(s32 id, const char *name) {
    u8 *pose;
    u8 *fileEntry;
    u8 *base;
    s32 num;
    u8 *group;
    s32 i;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    group = *(u8 **)(base + 0x1a8);
    num = *(s32 *)(base + 0x144);
    for (i = 0; i < num; i++, group += 0x58) {
        if (strcmp((const char *)group, name) == 0) {
            return i;
        }
    }
    return -1;
}


void animPoseRefresh(void) {
    s32 i;
    if (*(void **)(lbl_805adf58 + 0x104) == NULL) {
        *(void **)(lbl_805adf58 + 0x104) = __memAlloc(0, 0x238000);
    }
    *(void **)(lbl_805adf58 + 0x108) = *(void **)(lbl_805adf58 + 0x104);
    for (i = 0; i < *(s32 *)(lbl_805adf58 + 0x14); i++) {
        u8 *pose = *(u8 **)(lbl_805adf58 + 0x10) + i * 0x188;
        if (*(u32 *)pose != 0) {
            if (*(s32 *)(lbl_805adf58 + 0x10c) != 0 && *(s32 *)(pose + 0xc) == 0) {
                continue;
            }
            if (*(s32 *)(lbl_805adf58 + 0x10c) == 0 && *(s32 *)(pose + 0xc) == 1) {
                continue;
            }
            *(void **)(pose + 0x50) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf0) * 0xc);
            *(void **)(pose + 0x54) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf0) * 0xc);
            *(void **)(pose + 0x58) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf8) * 0xc);
            *(void **)(pose + 0x5c) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf8) * 0xc);
            *(void **)(pose + 0x64) = *(void **)(pose + 0x60) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x13c));
            *(void **)(pose + 0x68) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x140) * 4);
            *(void **)(pose + 0x6c) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x140) * 4);
            *(void **)(pose + 0x74) = *(void **)(pose + 0x70) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x12c) * 0x18);
            *(s32 *)(pose + 0x44) = -1;
        }
    }
}


extern s32 animGroupEntry(const char *name);
extern void PSMTXIdentity(void *mtx);

extern u32 lbl_80407cc0[];
extern u32 lbl_805adf5c;
typedef struct AnimGXColor { u8 r, g, b, a; } AnimGXColor;

s32 animPoseEntry(const char *name, s32 type);
s32 animPoseEntry(const char *name, s32 type) {
    u8 *wp = (u8 *)lbl_805adf58;
    s32 i;
    u8 *pose;
    for (i = 0; i < *(s32 *)(wp + 0x14); i++) {
        pose = *(u8 **)(wp + 0x10) + i * 0x188;
        if (!(*(u32 *)pose)) {
            goto found;
        }
    }
    pose = NULL;
    i = -1;
found:
    if (i == -1) {
        __assert2(lbl_80326828 + 9, 0x276, lbl_80326828 + 0x9e, lbl_80326828 + 0xaf);
    }

    *(u32 *)pose |= 1U;
    *(s32 *)(pose + 4) = 0;
    *(s32 *)(pose + 8) = 0;
    *(s32 *)(pose + 0x10) = animGroupEntry(name);
    if (*(s32 *)(pose + 0x10) == -2) {
        *(u32 *)pose = 0;
        return -2;
    }

    *(s32 *)(pose + 0x14) = 0;
    *(s64 *)(pose + 0x18) = animTimeGetTime();
    *(s32 *)(pose + 0x44) = -1;
    *(f32 *)(pose + 0x48) = 0.0f;
    *(s32 *)(pose + 0x88) = 0;
    *(f32 *)(pose + 0x8c) = 0.0f;
    *(f32 *)(pose + 0x78) = 0.0f;
    *(f32 *)(pose + 0x7c) = 0.0f;
    *(f32 *)(pose + 0x84) = 0.0f;
    *(s32 *)(pose + 0xc) = type;
    *(s32 *)(pose + 0x98) = -1;

    *(void **)(pose + 0x50) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf0) * 0xc);
    *(void **)(pose + 0x54) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf0) * 0xc);
    *(void **)(pose + 0x58) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf8) * 0xc);
    *(void **)(pose + 0x5c) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0xf8) * 0xc);
    *(void **)(pose + 0x64) = *(void **)(pose + 0x60) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x13c));
    *(void **)(pose + 0x68) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x140) * 4);
    *(void **)(pose + 0x6c) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x140) * 4);
    *(void **)(pose + 0x74) = *(void **)(pose + 0x70) = testAlloc(*(u32 *)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x12c) * 0x18);

    *(s32 *)(pose + 0x44) = -1;
    *(s32 *)(pose + 0xe8) = 0;
    *(s32 *)(pose + 0xec) = 0;
    *(s32 *)(pose + 0xf0) = 0;
    *(s32 *)(pose + 0xf4) = 0;
    *(s32 *)(pose + 0xf8) = 0;
    *(AnimGXColor *)(pose + 0xfc) = (AnimGXColor){ 0xff, 0xff, 0xff, 0xff };
    *(AnimGXColor *)(pose + 0x100) = (AnimGXColor){ 0xff, 0xff, 0xff, 0xff };
    pose[0x104] = 0xff;
    pose[0x105] = 0;
    pose[0x106] = 0;
    pose[0x107] = 0;
    *(s32 *)(pose + 0x108) = 0;
    *(f32 *)(pose + 0x114) = 1.0f;
    *(f32 *)(pose + 0x110) = 1.0f;
    *(f32 *)(pose + 0x118) = 0.0f;
    *(f32 *)(pose + 0x4c) = 1.0f;
    PSMTXIdentity(pose + 0x13c);

    if (strcmp(name, lbl_80326828 + 0xda) == 0) {
        *(s32 *)(pose + 0x134) = 1;
        *(void **)(pose + 0x138) = &lbl_80407cc0[0];
    } else if (strcmp(name, lbl_80326828 + 0xe3) == 0) {
        *(s32 *)(pose + 0x134) = 1;
        *(void **)(pose + 0x138) = &lbl_80407cc0[1];
    } else if (strcmp(name, lbl_80326828 + 0xec) == 0) {
        *(s32 *)(pose + 0x134) = 2;
        *(void **)(pose + 0x138) = &lbl_80407cc0[2];
    } else if (strcmp(name, lbl_80326828 + 0xf6) == 0) {
        *(s32 *)(pose + 0x134) = 3;
        *(void **)(pose + 0x138) = &lbl_80407cc0[3];
    } else {
        *(s32 *)(pose + 0x134) = 0;
        *(void **)(pose + 0x138) = &lbl_805adf5c;
    }

    if (strcmp(name, lbl_80326828 + 0x101) == 0 ||
        strcmp(name, lbl_80326828 + 0x10d) == 0 ||
        strcmp(name, lbl_80326828 + 0x119) == 0 ||
        strcmp(name, lbl_80326828 + 0x125) == 0) {
        *(u32 *)pose |= 0x200U;
    }

    *(s32 *)(pose + 0x16c) = 0;
    *(s32 *)(pose + 0x170) = 0;
    return i;
}


void *testAlloc(u32 size) {
    u8 *ptr = *(u8 **)(lbl_805adf58 + 0x108);
    if (size & 0x1fU) {
        size += 0x20U - (size & 0x1fU);
    }
    *(u8 **)(lbl_805adf58 + 0x108) += size;
    if (*(u8 **)(lbl_805adf58 + 0x108) >= *(u8 **)(lbl_805adf58 + 0x104) + 0x238000) {
        animPoseRefresh();
        return testAlloc(size);
    }
    return ptr;
}


void func_8004cfa8(u8 *pose, void *mtx, f32 rotY, f32 scale) {
    u8 *fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
    u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    f32 tmpMtx[3][4];
    if (!(*(u32 *)pose & 8U) && rotY) {
        f32 rotMtx[3][4];
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * rotY);
        PSMTXConcat(mtx, rotMtx, tmpMtx);
        mtx = tmpMtx;
    }
    if (1.0f != scale) {
        f32 scaleMtx[3][4];
        PSMTXScale(scaleMtx, scale, scale, scale);
        PSMTXConcat(mtx, scaleMtx, tmpMtx);
        mtx = tmpMtx;
    }
    lbl_805ae7ac = 0;
    lbl_805ae7a8 = lbl_8050a508;
    PSMTXCopy(mtx, lbl_8050a508);
    *(u8 **)(lbl_805adf58 + 0x18) = pose;
    *(u8 **)(lbl_805adf58 + 0x20) = base;
    evalProc(-1, *(s32 *)(base + 0x144) - 1);
}

void evalProc(s32 parentIdx, s32 nodeIdx) {
    u8 *wp;
    u8 *base;
    u8 *pose;
    u8 *nodes;
    u8 *node;
    if (nodeIdx == -1) {
        return;
    }
    wp = lbl_805adf58;
    base = *(u8 **)(wp + 0x20);
    pose = *(u8 **)(wp + 0x18);
    nodes = *(u8 **)(base + 0x1a8);
    node = nodes + nodeIdx * 0x58;
    if (((s8 *)*(u8 **)(pose + 0x64))[*(s32 *)(node + 0x4c)] != 0) {
        u8 *transforms = *(u8 **)(pose + 0x6c);
        f32 *tr = (f32 *)(transforms + *(s32 *)(node + 0x50) * 4);
        if (*(s32 *)(node + 0x54) != 0) {
            f32 sx, sy, sz;
            if (parentIdx == -1) {
                sx = sy = sz = 1.0f;
            } else {
                u8 *pnode = nodes + parentIdx * 0x58;
                if (*(s32 *)(pnode + 0x54) == 0) {
                    sx = sy = sz = 1.0f;
                } else {
                    f32 *ptr = (f32 *)(transforms + *(s32 *)(pnode + 0x50) * 4);
                    sx = ptr[3];
                    sy = ptr[4];
                    sz = ptr[5];
                }
            }
            pushGXModelMtx_JointNode__(tr, sx, sy, sz);
        } else {
            pushGXModelMtx_TransformNode__(tr);
        }
        if (*(u32 *)(*(u8 **)(lbl_805adf58 + 0x18)) & 0x40U) {
            f32 *curMtx = (f32 *)lbl_805ae7a8;
            AnimVec3 v;
            v.x = curMtx[3];
            v.y = curMtx[7];
            v.z = curMtx[11];
            ((AnimVec3 *)(**(u8 ***)(*(u8 **)(lbl_805adf58 + 0x18) + 0x174)))[nodeIdx] = v;
        }
        if (*(u32 *)(*(u8 **)(lbl_805adf58 + 0x18)) & 0x80U) {
            PSMTXCopy(lbl_805ae7a8, **(u8 ***)(*(u8 **)(lbl_805adf58 + 0x18) + 0x17c) + nodeIdx * 0x30);
        }
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x18)) & 0x20U) ||
            nodeIdx != **(s32 **)(*(u8 **)(lbl_805adf58 + 0x18) + 0x138)) {
            evalProc(nodeIdx, *(s32 *)(node + 0x44));
        }
        lbl_805ae7ac--;
        lbl_805ae7a8 = lbl_8050a508 + lbl_805ae7ac * 0x30;
    }
    evalProc(nodeIdx, *(s32 *)(node + 0x40));
}


extern u8 *lbl_805adf58;
extern f32 lbl_8050a130[];
extern u8 ag2tg[];
extern void *__memAlloc(s32 heap, u32 size);
extern double tan(double x);
extern u32 CXGetUncompressedSize(const void *src);
extern void *smartAlloc(u32 size, s32 heap);
extern void CXUncompressLZ(const void *src, void *dst);

void animInit(void);
void animInit(void) {
    s32 i;
    *(s32 *)(lbl_805adf58 + 4) = 0x40;
    *(s32 *)(lbl_805adf58 + 0xc) = 0x40;
    *(s32 *)(lbl_805adf58 + 0x14) = 0x180;
    *(s32 *)(lbl_805adf58 + 0xf0) = 0x400;
    *(s32 *)(lbl_805adf58 + 0xf4) = 0;
    *(void **)(lbl_805adf58 + 0) = __memAlloc(0, *(u32 *)(lbl_805adf58 + 4) * 0x10);
    *(void **)(lbl_805adf58 + 8) = __memAlloc(0, *(u32 *)(lbl_805adf58 + 0xc) * 0xc);
    *(void **)(lbl_805adf58 + 0x10) = __memAlloc(0, *(u32 *)(lbl_805adf58 + 0x14) * 0x188);
    *(s32 *)(lbl_805adf58 + 0xe8) = 0;
    *(void **)(lbl_805adf58 + 0xec) = __memAlloc(0, *(u32 *)(lbl_805adf58 + 0xf0) * 0xc);
    *(s32 *)(lbl_805adf58 + 0x30) = 0;
    *(s32 *)(lbl_805adf58 + 0x34) = 0;
    *(s32 *)(lbl_805adf58 + 0x38) = 0;
    *(s32 *)(lbl_805adf58 + 0x24) = 0;
    *(s32 *)(lbl_805adf58 + 0x28) = 0;
    *(s32 *)(lbl_805adf58 + 0x2c) = 0;
    *(s32 *)(lbl_805adf58 + 0xcc) = 0;
    *(s32 *)(lbl_805adf58 + 0xd0) = 0;
    *(s32 *)(lbl_805adf58 + 0xd4) = 0;
    *(s32 *)(lbl_805adf58 + 0xd8) = 1;
    *(s32 *)(lbl_805adf58 + 0xdc) = 1;
    *(void **)(lbl_805adf58 + 0x104) = NULL;
    *(s32 *)(lbl_805adf58 + 0x10c) = 0;
    if (*(void **)(lbl_805adf58 + 0x104) == NULL) {
        *(void **)(lbl_805adf58 + 0x104) = __memAlloc(0, 0x238000);
    }
    *(void **)(lbl_805adf58 + 0x108) = *(void **)(lbl_805adf58 + 0x104);
    for (i = 0; i < 0xb2; i++) {
        lbl_8050a130[i] = (f32)tan(0.017453288659453392f * (f32)(i - 0x59));
    }
    *(void **)(lbl_805adf58 + 0x100) = smartAlloc(CXGetUncompressedSize(ag2tg), 0);
    CXUncompressLZ(ag2tg, **(void ***)(lbl_805adf58 + 0x100));
}


extern void PSMTXIdentity(void *mtx);
extern void *camGetCurPtr(void);
extern void *camGetPtr(s32 id);
extern void GXLoadPosMtxImm(const void *mtx, u32 id);
extern void PSMTXInvXpose(const void *src, void *dst);
extern void GXLoadNrmMtxImm(const void *mtx, u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXSetCullMode(s32 mode);
extern void PSMTXMultVec(const void *mtx, const void *src, void *dst);
extern void mapSetMaterialLight(s32 lightMask, const void *pos);
extern void animSetMaterial_Texture(s32 texCount, void *mat, void *texData, void *texBind, void *texLut, void *texImg, void *texTbl);
extern void mapSetMaterialLastStageBlend(s32 a, s32 b, const void *c, const void *d, u8 e, u8 f, u8 g);
extern void mapSetMaterialFog(void);
extern void mapSetMaterialTev(s32 a, s32 b, s32 c, s32 d, const void *e);
extern s32 animSetMaterial_ChangeTexture(s32 texCount, void *mat, void *texData, void *texBind, void *texLut, void *texImg, s32 stage, void *texObj, void *texHandle, void *texMtx);
extern void smartTexObj(void *texObj, void *handle);
extern void GXLoadTexObj(const void *obj, s32 id);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 post);
extern void GXLoadTexMtxImm(const void *mtx, u32 id, s32 type);
extern void func_801a5418(void *mtx, void *dst, f32 a, f32 b, f32 c, f32 d);
extern void renderProc(s32 idx, s32 arg);
extern void *lbl_80407cd0[];
extern s32 lbl_80407d40[];

void materialProc(s32 idx, s32 arg);
void dispProc(s32 parentIdx, s32 nodeIdx, s32 arg1, s32 arg2, f32 argF);

typedef f32 AnimMtx34[3][4];

void pushGXModelMtx_JointNode__(f32 *tr, f32 sx, f32 sy, f32 sz) {
    AnimMtx34 transMtx;
    AnimMtx34 scaleMtx;
    AnimMtx34 invScaleMtx;
    AnimMtx34 rotMtx;
    AnimMtx34 tmpMtx;
    f32 tx, ty, tz;
    f32 scx, scy, scz;
    f32 rx0, ry0, rz0;
    f32 rx1, ry1, rz1;
    void *res;
    u32 flags;

    flags = 0;
    tx = tr[0];
    rx0 = 2.0f * tr[6];
    ry0 = 2.0f * tr[7];
    rz0 = 2.0f * tr[8];
    ty = tr[1];
    tz = tr[2];
    scx = tr[3];
    scy = tr[4];
    scz = tr[5];
    rx1 = tr[9];
    ry1 = tr[10];
    rz1 = tr[11];

    if (tx || ty || tz) {
        PSMTXTrans(transMtx, tx, ty, tz);
        flags |= 1U;
    }

    if (1.0f != sx || 1.0f != sy || 1.0f == sz) {
        if (sx && sy && sz) {
            PSMTXScale(invScaleMtx, 1.0f / sx, 1.0f / sy, 1.0f / sz);
        } else {
            PSMTXScale(invScaleMtx, 1.0f, 1.0f, 1.0f);
        }
        flags |= 2U;
    }

    if (1.0f != scx || 1.0f != scy || 1.0f == scz) {
        PSMTXScale(scaleMtx, scx, scy, scz);
        flags |= 4U;
    }

    PSMTXIdentity(rotMtx);
    if (rz1) {
        PSMTXRotRad(tmpMtx, 'z', 0.017453292f * rz1);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }
    if (ry1) {
        PSMTXRotRad(tmpMtx, 'y', 0.017453292f * ry1);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }
    if (rx1) {
        PSMTXRotRad(tmpMtx, 'x', 0.017453292f * rx1);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }
    if (rz0) {
        PSMTXRotRad(tmpMtx, 'z', 0.017453292f * rz0);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }
    if (ry0) {
        PSMTXRotRad(tmpMtx, 'y', 0.017453292f * ry0);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }
    if (rx0) {
        PSMTXRotRad(tmpMtx, 'x', 0.017453292f * rx0);
        PSMTXConcat(rotMtx, tmpMtx, rotMtx);
        flags |= 8U;
    }

    lbl_805ae7ac++;
    lbl_805ae7a8 = lbl_8050a508 + lbl_805ae7ac * 0x30;

    switch (flags) {
        case 0:
            PSMTXIdentity(tmpMtx);
            res = tmpMtx;
            break;
        case 1:
            res = transMtx;
            break;
        case 2:
            res = invScaleMtx;
            break;
        case 3:
            PSMTXConcat(transMtx, invScaleMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 4:
            res = scaleMtx;
            break;
        case 5:
            PSMTXConcat(transMtx, scaleMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 6:
            PSMTXConcat(invScaleMtx, scaleMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 7:
            PSMTXConcat(transMtx, invScaleMtx, tmpMtx);
            PSMTXConcat(tmpMtx, scaleMtx, transMtx);
            res = transMtx;
            break;
        case 8:
            res = rotMtx;
            break;
        case 9:
            PSMTXConcat(transMtx, rotMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 10:
            PSMTXConcat(invScaleMtx, rotMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 11:
            PSMTXConcat(transMtx, invScaleMtx, tmpMtx);
            PSMTXConcat(tmpMtx, rotMtx, transMtx);
            res = transMtx;
            break;
        case 12:
            PSMTXConcat(rotMtx, scaleMtx, tmpMtx);
            res = tmpMtx;
            break;
        case 13:
            PSMTXConcat(transMtx, rotMtx, tmpMtx);
            PSMTXConcat(tmpMtx, scaleMtx, transMtx);
            res = transMtx;
            break;
        case 14:
            PSMTXConcat(invScaleMtx, rotMtx, tmpMtx);
            PSMTXConcat(tmpMtx, scaleMtx, transMtx);
            res = transMtx;
            break;
        case 15:
            PSMTXConcat(transMtx, invScaleMtx, tmpMtx);
            PSMTXConcat(tmpMtx, rotMtx, transMtx);
            PSMTXConcat(transMtx, scaleMtx, tmpMtx);
            res = tmpMtx;
            break;
    }

    PSMTXConcat(lbl_8050a508 + (lbl_805ae7ac - 1) * 0x30, res, lbl_8050a508 + lbl_805ae7ac * 0x30);
}

void materialProc(s32 idx, s32 arg) {
    u8 *wp;
    u8 *curData;
    u8 *grp;
    u8 *mat;
    s32 matCount;
    s32 i;
    AnimMtx34 mvMtx;
    AnimMtx34 nrmMtx;
    (void)arg;

    if (idx == -1) {
        return;
    }

    PSMTXConcat((u8 *)camGetCurPtr() + 0x54, lbl_805ae7a8, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    PSMTXInvXpose(mvMtx, nrmMtx);
    GXLoadNrmMtxImm(nrmMtx, 0);
    GXSetCurrentMtx(0);

    wp = lbl_805adf58;
    curData = *(u8 **)(wp + 0x20);
    grp = *(u8 **)(curData + 0x14c) + idx * 0xa8;
    mat = *(u8 **)(curData + 0x19c) + *(s32 *)(grp + 0x98) * 0x6c;
    matCount = *(s32 *)(grp + 0x9c);

    if (*(s32 *)(grp + 0xa0) == 0) {
        if (*(s32 *)(wp + 0xe0) != 2 && *(s32 *)(grp + 0xa0) != *(s32 *)(wp + 0xe0)) {
            u8 *pose = *(u8 **)(wp + 0x18);
            if (pose[0xff] == 0xff && pose[0x103] == 0xff && pose[0x104] == 0xff) {
                return;
            }
        }
    }

    GXSetCullMode(lbl_80407d40[*(s32 *)(grp + 0xa4)]);

    for (i = 0; i < matCount; i++, mat += 0x6c) {
        s32 matType = *(s32 *)mat;
        if (*(s32 *)(*(u8 **)(lbl_805adf58 + 0x18) + 0xec) == 0) {
            AnimVec3 pos, pos2;
            u8 c1[4], c2[4];
            *(u32 *)&pos.x = 0;
            *(u32 *)&pos.y = 0;
            *(u32 *)&pos.z = 0;
            PSMTXMultVec(lbl_805ae7a8, &pos, &pos);
            pos2 = pos;
            mapSetMaterialLight(*(s32 *)(*(u8 **)(lbl_805adf58 + 0x18) + 0xf8), &pos2);
            {
                u8 *w2 = lbl_805adf58;
                u8 *pose = *(u8 **)(w2 + 0x18);
                u8 *fileEntry = *(u8 **)w2 + *(s32 *)(pose + 0x10) * 0x10;
                u8 *d2 = *(u8 **)(w2 + 0x20);
                animSetMaterial_Texture(
                    *(s32 *)mat, mat + 0x10,
                    *(void **)(d2 + 0x194), *(void **)(pose + 0x74),
                    *(void **)(d2 + 0x134), *(void **)(d2 + 0x198),
                    *(u8 **)(w2 + 8) + *(s32 *)(fileEntry + 0xc) * 0xc
                );
            }
            {
                u8 *w2 = lbl_805adf58;
                u8 *pose = *(u8 **)(w2 + 0x18);
                c1[0] = pose[0x100]; c1[1] = pose[0x101]; c1[2] = pose[0x102]; c1[3] = pose[0x103];
                pose = *(u8 **)(w2 + 0x18);
                c2[0] = pose[0xfc]; c2[1] = pose[0xfd]; c2[2] = pose[0xfe]; c2[3] = pose[0xff];
                pose = *(u8 **)(w2 + 0x18);
                mapSetMaterialLastStageBlend(
                    *(s32 *)(pose + 0xf0), *(s32 *)(pose + 0xf4),
                    c2, c1, pose[0x104], pose[0x105], pose[0x106]
                );
            }
            if (camGetCurPtr() == camGetPtr(5)) {
                mapSetMaterialFog();
            }
            {
                u8 *pose = *(u8 **)(lbl_805adf58 + 0x18);
                mapSetMaterialTev(matType, *(s32 *)(mat + 8), *(s32 *)(pose + 0xf0), *(s32 *)(pose + 0xf4), lbl_805ae7a8);
            }
        }
        {
            u8 *w2 = lbl_805adf58;
            u8 *pose = *(u8 **)(w2 + 0x18);
            if (*(s32 *)(pose + 4) != 0) {
                u8 *d2 = *(u8 **)(w2 + 0x20);
                s32 chg = animSetMaterial_ChangeTexture(
                    *(s32 *)mat, mat + 0x10,
                    *(void **)(d2 + 0x194), *(void **)(pose + 0x74),
                    *(void **)(d2 + 0x134), *(void **)(d2 + 0x198),
                    1, *(void **)(w2 + 0x30), *(void **)(w2 + 0x24), *(void **)(w2 + 0xcc)
                );
                if (chg != 0 || animSetMaterial_ChangeTexture(
                    *(s32 *)mat, mat + 0x10,
                    *(void **)(*(u8 **)(lbl_805adf58 + 0x20) + 0x194),
                    *(void **)(*(u8 **)(lbl_805adf58 + 0x18) + 0x74),
                    *(void **)(*(u8 **)(lbl_805adf58 + 0x20) + 0x134),
                    *(void **)(*(u8 **)(lbl_805adf58 + 0x20) + 0x198),
                    2, *(void **)(lbl_805adf58 + 0x34), *(void **)(lbl_805adf58 + 0x28), *(void **)(lbl_805adf58 + 0xd0)
                ) != 0) {
                    if (*(s32 *)(mat + 8) == 0) {
                        void *texObj = *(void **)(lbl_805adf58 + 0x38);
                        if (texObj != NULL) {
                            smartTexObj(texObj, *(void **)(lbl_805adf58 + 0x2c));
                            if (*(s32 *)(lbl_805adf58 + 0xe0) != 3) {
                                GXSetZMode(1, 3, 1);
                                GXSetBlendMode(0, 4, 5, 0);
                                GXSetZCompLoc(0);
                                GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                            }
                            {
                                s32 idx2 = (chg == 0) ? 1 : 0;
                                void *to = *(void **)(lbl_805adf58 + 0x30 + idx2 * 4);
                                if (to != NULL) {
                                    GXLoadTexObj(to, 0);
                                    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
                                    GXLoadTexMtxImm(*(void **)(lbl_805adf58 + 0xcc + idx2 * 4), 0x1e, 1);
                                }
                            }
                            GXLoadTexObj(texObj, 1);
                            GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
                            GXLoadTexMtxImm(*(void **)(lbl_805adf58 + 0xd4), 0x21, 1);
                            {
                                u8 *pose2 = *(u8 **)(lbl_805adf58 + 0x18);
                                mapSetMaterialTev(2, 0xc, *(s32 *)(pose2 + 0xf0), *(s32 *)(pose2 + 0xf4), lbl_805ae7a8);
                            }
                        }
                    }
                }
            }
        }
        {
            u8 *w2 = lbl_805adf58;
            u8 *pose = *(u8 **)(w2 + 0x18);
            if ((*(u32 *)pose & 0x10U) && *(void **)(w2 + 0x30) != NULL && *(void **)(w2 + 0xcc) != NULL) {
                u8 *d2 = *(u8 **)(w2 + 0x20);
                animSetMaterial_ChangeTexture(
                    *(s32 *)mat, mat + 0x10,
                    *(void **)(d2 + 0x194), *(void **)(pose + 0x74),
                    *(void **)(d2 + 0x134), *(void **)(d2 + 0x198),
                    1, *(void **)(w2 + 0x30), *(void **)(w2 + 0x24), *(void **)(w2 + 0xcc)
                );
            }
        }
    }
}

void dispProc(s32 parentIdx, s32 nodeIdx, s32 arg1, s32 arg2, f32 argF) {
    u8 *wp;
    u8 *curData;
    u8 *pose;
    u8 *nodes;
    u8 *node;
    f32 *tr;

    if (nodeIdx == -1) {
        return;
    }

    wp = lbl_805adf58;
    curData = *(u8 **)(wp + 0x20);
    pose = *(u8 **)(wp + 0x18);
    nodes = *(u8 **)(curData + 0x1a8);
    node = nodes + nodeIdx * 0x58;

    if (((s8 *)(*(u8 **)(pose + 0x64)))[*(s32 *)(node + 0x4c)] != 0) {
        tr = *(f32 **)(pose + 0x6c) + *(s32 *)(node + 0x50);
        if (*(s32 *)(node + 0x54) != 0) {
            f32 sx, sy, sz;
            if (parentIdx == -1) {
                sx = sy = sz = 1.0f;
            } else {
                u8 *pnode = nodes + parentIdx * 0x58;
                if (*(s32 *)(pnode + 0x54) == 0) {
                    sx = sy = sz = 1.0f;
                } else {
                    f32 *ptr = *(f32 **)(pose + 0x6c) + *(s32 *)(pnode + 0x50);
                    sx = ptr[3];
                    sy = ptr[4];
                    sz = ptr[5];
                }
            }
            pushGXModelMtx_JointNode__(tr, sx, sy, sz);
        } else {
            pushGXModelMtx_TransformNode__(tr);
        }

        pose = *(u8 **)(lbl_805adf58 + 0x18);
        if (*(u32 *)pose & 0x40U) {
            AnimVec3 v;
            f32 *m = (f32 *)lbl_805ae7a8;
            f32 *dst = *(f32 **)(*(u8 **)(pose + 0x174)) + nodeIdx * 3;
            v.x = m[3];
            v.y = m[7];
            v.z = m[11];
            dst[0] = v.x;
            dst[1] = v.y;
            dst[2] = v.z;
        }

        pose = *(u8 **)(lbl_805adf58 + 0x18);
        if (*(u32 *)pose & 0x80U) {
            PSMTXCopy(lbl_805ae7a8, *(u8 **)(*(u8 **)(pose + 0x17c)) + nodeIdx * 0x30);
        }

        pose = *(u8 **)(lbl_805adf58 + 0x18);
        if ((*(u32 *)pose & 0x20U) && nodeIdx == **(s32 **)(pose + 0x138)) {
            s32 mode = *(s32 *)(pose + 0x134);
            f32 *pair = (f32 *)((u8 *)lbl_80407cd0[mode] + *(s32 *)(pose + 0x14) * 8);
            f32 *curMtx = (f32 *)lbl_805ae7a8;
            f32 *dstMtx = (f32 *)(pose + 0x13c);
            f32 a = 0.0f;
            f32 b = 0.0f;
            switch (mode) {
                case 1: a = -2.0f; b = 0.5f; break;
                case 2: a = -3.0f; b = 0.5f; break;
                case 3: a = -1.0f; b = 0.5f; break;
            }
            materialProc(*(s32 *)(node + 0x48), arg1);
            func_801a5418(curMtx, dstMtx, pair[0], pair[1], a, b);
            *(u32 *)(*(u8 **)(lbl_805adf58 + 0x18)) &= ~0x20U;
            dstMtx[0] += 0.04f * (curMtx[0] - dstMtx[0]);
            dstMtx[1] += 0.04f * (curMtx[1] - dstMtx[1]);
            dstMtx[2] += 0.04f * (curMtx[2] - dstMtx[2]);
            dstMtx[4] += 0.04f * (curMtx[4] - dstMtx[4]);
            dstMtx[5] += 0.04f * (curMtx[5] - dstMtx[5]);
            dstMtx[6] += 0.04f * (curMtx[6] - dstMtx[6]);
            dstMtx[8] += 0.04f * (curMtx[8] - dstMtx[8]);
            dstMtx[9] += 0.04f * (curMtx[9] - dstMtx[9]);
            dstMtx[10] += 0.04f * (curMtx[10] - dstMtx[10]);
        } else {
            s32 (*cb)(void *, s32, void *) = *(s32 (**)(void *, s32, void *))(pose + 0x16c);
            s32 skip = 0;
            if (cb != NULL) {
                skip = cb(*(void **)(pose + 0x170), nodeIdx, lbl_805ae7a8);
            }
            if (skip == 0) {
                renderProc(*(s32 *)(node + 0x48), arg1);
            }
            dispProc(nodeIdx, *(s32 *)(node + 0x44), arg1, arg2, argF);
        }

        lbl_805ae7ac--;
        lbl_805ae7a8 = lbl_8050a508 + lbl_805ae7ac * 0x30;
    }

    dispProc(nodeIdx, *(s32 *)(node + 0x40), arg1, arg2, argF);
}


extern void fileFree(void *ptr);
extern void smartFree(void *ptr);
extern void animPoseMain(s32 id);

static inline void _animGroupRelease(s32 groupId) {
    u8 *tp;
    u8 *p = *(u8 **)lbl_805adf58 + groupId * 0x10;
    *(s32 *)(p + 4) -= 1;
    if (*(s32 *)(p + 4) < 0) {
        __assert2(lbl_80326828 + 0x9, 0x1094, lbl_80326828 + 0x324, lbl_80326828 + 0x333);
    }
    if (*(s32 *)(p + 4) <= 0) {
        *(u32 *)p = 0;
        tp = *(u8 **)(lbl_805adf58 + 8) + *(s32 *)(p + 0xc) * 0xc;
        *(s32 *)(tp + 4) -= 1;
        if (*(s32 *)(tp + 4) < 0) {
            __assert2(lbl_80326828 + 0x9, 0x10ae, lbl_80326828 + 0x35a, lbl_80326828 + 0x36a);
        }
        if (*(s32 *)(tp + 4) <= 0) {
            fileFree(*(void **)(tp + 8));
            *(u32 *)tp = 0;
        }
        fileFree(*(void **)(p + 8));
    }
}

static inline void _animPaperPoseRelease(s32 id) {
    u8 *pp;
    CHECK_POSE_ID(id);
    pp = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (!(*(u32 *)pp & 1U)) {
        __assert2(lbl_80326828 + 0x9, 0x10eb, lbl_80326828 + 0x2ce, lbl_80326828 + 0x2ed);
    }
    if (*(s32 *)(pp + 4) == 0) {
        __assert2(lbl_80326828 + 0x9, 0x10ec, lbl_80326828 + 0x312, lbl_80326828 + 0x2ed);
    }
    *(s32 *)(pp + 8) -= 1;
    if (*(s32 *)(pp + 8) < 0) {
        _animGroupRelease(*(s32 *)(pp + 0x10));
        *(u32 *)pp = 0;
    }
}

void animPoseRelease(s32 id);
void animPoseAutoRelease(s32 releaseType);
void animPoseSetPaperAnimGroup(s32 id, const char *name, s32 flag);
void animPoseSetPaperAnim(s32 id, s32 animArg);

static inline void _animPoseRelease(s32 id) {
    u8 *pp;
    CHECK_POSE_ID(id);
    pp = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (!(*(u32 *)pp & 1U)) {
        __assert2(lbl_80326828 + 0x9, 0x10c7, lbl_80326828 + 0x2ce, lbl_80326828 + 0x52f);
    }
    if (*(s32 *)(pp + 4) != 0) {
        if (*(s32 *)(pp + 0x98) != -1) {
            __assert2(lbl_80326828 + 0x9, 0x10cb, lbl_80326828 + 0x54f, lbl_80326828 + 0x52f);
        }
        _animPaperPoseRelease(id);
    } else {
        if (*(u32 *)pp & 0x40U) {
            smartFree(*(void **)(pp + 0x174));
        }
        if (*(u32 *)pp & 0x80U) {
            smartFree(*(void **)(pp + 0x17c));
        }
        _animGroupRelease(*(s32 *)(pp + 0x10));
        *(u32 *)pp = 0;
    }
}

void animPoseRelease(s32 id) {
    _animPoseRelease(id);
}

void animPoseAutoRelease(s32 releaseType) {
    s32 i;
    if (releaseType == 2) {
        __assert2(lbl_80326828 + 0x9, 0x10fd, lbl_80326828 + 0x567, lbl_80326828 + 0x58f);
    }
    for (i = 0; i < *(s32 *)(lbl_805adf58 + 0x14); i++) {
        u8 *pp = *(u8 **)(lbl_805adf58 + 0x10) + i * 0x188;
        if ((*(u32 *)pp & 1U) && *(s32 *)(pp + 0xc) == releaseType) {
            _animPoseRelease(i);
        }
    }
    if (releaseType == 1) {
        *(s32 *)(lbl_805adf58 + 0x10c) = 0;
        animPoseRefresh();
    }
}

void animPoseSetPaperAnimGroup(s32 id, const char *name, s32 flag) {
    u8 *pp;
    CHECK_POSE_ID(id);
    pp = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (name == NULL) {
        *(s32 *)(pp + 0x98) = -1;
        CHECK_POSE_ID(id);
        *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf8) &= ~1U;
        return;
    }
    *(s32 *)(pp + 0x98) = animPaperPoseGetId(name, *(s32 *)(pp + 0xc));
    if (*(s32 *)(pp + 0x98) < 0) {
        *(s32 *)(pp + 0x98) = animPaperPoseGetId(name, 2);
    }
    *(s32 *)(pp + 0x9c) = -1;
    *(s64 *)(pp + 0x90) = animTimeGetTime();
    if (flag != 0) {
        *(u32 *)pp |= 6U;
    } else {
        *(u32 *)pp &= ~6U;
    }
    CHECK_POSE_ID(id);
    *(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0xf8) |= 1U;
}

void animPoseSetPaperAnim(s32 id, s32 animArg) {
    s32 paperId;
    u8 *pp;
    CHECK_POSE_ID(id);
    pp = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    paperId = *(s32 *)(pp + 0x98);
    CHECK_POSE_ID(paperId);
    *(s32 *)(pp + 0x9c) = func_80042ec8(*(s32 *)(*(u8 **)(lbl_805adf58 + 0x10) + paperId * 0x188 + 0x10), animArg);
    *(s64 *)(pp + 0x90) = animTimeGetTime();
    paperId = *(s32 *)(pp + 0x98);
    if (paperId != -1) {
        CHECK_POSE_ID(paperId);
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + paperId * 0x188 + 4) & 2U)) {
            animPoseMain(*(s32 *)(pp + 0x98));
        }
    }
}


extern char *strcpy(char *, const char *);
extern u32 strlen(const char *);
extern s32 strncmp(const char *, const char *, u32);
extern char *strlwr(char *);
extern s32 printf(const char *, ...);
extern s32 fileAsyncf(s32, void *, const char *, ...);

void animPaperPoseRelease(s32 id);
void animPoseWorldPositionEvalOn(s32 id);
void animPoseWorldMatrixEvalOn(s32 id);
s32 animGroupBaseAsync(const char *name, s32 unused, void *cb);
s32 animPoseGetGroupIdxSubname(s32 id, const char *subname);

void animPaperPoseRelease(s32 id) {
    u8 *pose;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    if (!(*(u32 *)pose & 1U)) {
        __assert2(lbl_80326828 + 9, 0x10eb, lbl_80326828 + 0x2ce, lbl_80326828 + 0x2ed);
    }
    if (*(s32 *)(pose + 4) == 0) {
        __assert2(lbl_80326828 + 9, 0x10ec, lbl_80326828 + 0x312, lbl_80326828 + 0x2ed);
    }
    if (--*(s32 *)(pose + 8) < 0) {
        u8 *ag = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        if (--*(s32 *)(ag + 4) < 0) {
            __assert2(lbl_80326828 + 9, 0x1094, lbl_80326828 + 0x324, lbl_80326828 + 0x333);
        }
        if (*(s32 *)(ag + 4) <= 0) {
            u8 *tg;
            *(u32 *)ag = 0;
            tg = *(u8 **)(lbl_805adf58 + 8) + *(s32 *)(ag + 0xc) * 0xc;
            if (--*(s32 *)(tg + 4) < 0) {
                __assert2(lbl_80326828 + 9, 0x10ae, lbl_80326828 + 0x35a, lbl_80326828 + 0x36a);
            }
            if (*(s32 *)(tg + 4) <= 0) {
                fileFree(*(void **)(tg + 8));
                *(u32 *)tg = 0;
            }
            fileFree(*(void **)(ag + 8));
        }
        *(u32 *)pose = 0;
    }
}

void animPoseWorldPositionEvalOn(s32 id) {
    u8 *pose;
    u8 *data;
    s32 type;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    data = **(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4);
    if (!(*(u32 *)pose & 0x40U)) {
        *(u32 *)pose |= 0x40U;
        switch (*(s32 *)(pose + 0xc)) {
            case 0: type = 1; break;
            case 1: type = 2; break;
            case 2: type = 0; break;
        }
        *(s32 *)(pose + 0x178) = *(s32 *)(data + 0x144);
        *(void **)(pose + 0x174) = smartAlloc((u32)(*(s32 *)(data + 0x144) * 0xc), type);
    }
}

void animPoseWorldMatrixEvalOn(s32 id) {
    u8 *pose;
    u8 *data;
    s32 type;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    data = **(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4);
    if (!(*(u32 *)pose & 0x80U)) {
        *(u32 *)pose |= 0x80U;
        switch (*(s32 *)(pose + 0xc)) {
            case 0: type = 1; break;
            case 1: type = 2; break;
            case 2: type = 0; break;
        }
        *(s32 *)(pose + 0x180) = *(s32 *)(data + 0x144);
        *(void **)(pose + 0x17c) = smartAlloc((u32)(*(s32 *)(data + 0x144) * 0x30), type);
    }
}

s32 animGroupBaseAsync(const char *name, s32 unused, void *cb) {
    char buf2[0x40];
    char buf1[0x40];
    s32 r1 = fileAsyncf(5, cb, lbl_80326828 + 0x98, lbl_80326828 + 7, name);
    s32 sz = (s32)CXGetUncompressedSize(ag2tg);
    u8 *p = **(u8 ***)(lbl_805adf58 + 0x100);
    s32 off = 0;
    const char *tgName;
    s32 r2;
    (void)unused;

    while (off < sz) {
        strcpy(buf1, (const char *)p);
        strcpy(buf2, name);
        strlwr(buf1);
        strlwr(buf2);
        if (strcmp(buf1, buf2) == 0) {
            tgName = (const char *)(p + 0x20);
            goto found;
        }
        p += 0x20;
        off += 0x20;
    }
    __assert2(lbl_80326828 + 9, 0x1488, lbl_80326828 + 0x1b5, lbl_80326828 + 0x1b7, name);
    tgName = lbl_80326828 + 0x239;
found:
    r2 = fileAsyncf(4, NULL, lbl_80326828 + 0, lbl_80326828 + 7, tgName);
    if (r1 == -1) {
        return 1;
    }
    if (r1 == 0) {
        return 0;
    }
    if (r2 == -1) {
        return 1;
    }
    return r2 != 0;
}

s32 animPoseGetGroupIdxSubname(s32 id, const char *subname) {
    u8 *pose;
    u8 *data;
    u8 *grp;
    s32 count;
    s32 i;
    u32 subLen;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    data = **(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4);
    grp = *(u8 **)(data + 0x1a8);
    subLen = strlen(subname);
    count = *(s32 *)(data + 0x144);
    for (i = 0; i < count; i++, grp += 0x58) {
        u32 len = strlen((const char *)grp);
        if (len >= subLen && strncmp((const char *)(grp + (len - subLen)), subname, subLen) == 0) {
            return i;
        }
    }
    return -1;
}

s32 animSetMaterial_ChangeTexture(s32 count, void *idxTblV, void *texOffTblV, void *texIdxTblV, void *maxTexV, void *texInfoTblV, s32 matchVal, void *tpl, void *tplIdxV, void *mtx) {
    s32 *idxTbl = (s32 *)idxTblV;
    s32 *texOffTbl = (s32 *)texOffTblV;
    u8 *texIdxTbl = (u8 *)texIdxTblV;
    s32 maxTex = (s32)maxTexV;
    u8 *texInfoTbl = (u8 *)texInfoTblV;
    s32 i;
    for (i = 0; i < count; i++) {
        u32 rev = (u32)(count - i - 1);
        s32 idx = idxTbl[rev];
        s32 texIdx = texOffTbl[idx * 2] + texIdxTbl[idx * 0x18];
        if (texIdx < 0 || texIdx >= maxTex) {
            texIdx = 0;
            printf(lbl_80326828 + 0x4ba);
        }
        if (*(s32 *)(texInfoTbl + texIdx * 0x40 + 8) == matchVal) {
            if (tpl != NULL) {
                GXLoadTexObj(((const void *(*)(void *, void *))smartTexObj)(tpl, tplIdxV), i);
                if (mtx != NULL) {
                    GXLoadTexMtxImm(mtx, (u32)(i * 3 + 0x1e), 1);
                    GXSetTexCoordGen2(i, 1, i + 4, (u32)(i * 3 + 0x1e), 0, 0x7d);
                } else {
                    GXSetTexCoordGen2(i, 1, i + 4, 0x3c, 0, 0x7d);
                }
            }
            return 1;
        }
    }
    return 0;
}


typedef struct AnimPoseStub { u8 pad[0x188]; } AnimPoseStub;
extern void *fileAlloc(const char *path, s32 type);
extern void *fileAllocf(s32 type, const char *fmt, ...);

extern s32 sprintf(char *, const char *, ...);
s32 textureGroupEntry(const char *name);
s32 animGroupEntry(const char *name);
void animPoseDrawShape(s32 id, s32 shapeIdx);

s32 textureGroupEntry(const char *name) {
    char buf[0x100];
    u8 *wp;
    s32 i;
    s32 count;
    u8 *tg;

    sprintf(buf, lbl_80326828 + 0, lbl_80326828 + 7, name);
    wp = lbl_805adf58;
    count = *(s32 *)(wp + 0xc);
    for (i = 0; i < count; i++) {
        u8 *entry = *(u8 **)(wp + 8) + i * 0xc;
        if (*(s32 *)entry != 0 && *(u8 **)(entry + 8) != NULL &&
            strcmp((const char *)(*(u8 **)(entry + 8) + 0x20), buf) == 0) {
            (*(s32 *)(entry + 4))++;
            return i;
        }
    }
    for (i = 0; i < *(s32 *)(wp + 0xc); i++) {
        tg = *(u8 **)(wp + 8) + i * 0xc;
        if (*(s32 *)tg == 0) {
            goto found;
        }
    }
    tg = NULL;
    i = -1;
found:
    if (i == -1) {
        __assert2(lbl_80326828 + 9, 0x126, lbl_80326828 + 0x13, lbl_80326828 + 0x28);
    }
    *(s32 *)tg = 1;
    (*(s32 *)(tg + 4))++;
    *(void **)(tg + 8) = fileAlloc(buf, 4);
    return i;
}

s32 animGroupEntry(const char *name) {
    u8 *wp = lbl_805adf58;
    s32 i;
    s32 count = *(s32 *)(wp + 4);
    u8 *ag;
    s32 foundIdx;
    u8 *f;
    u8 *data;

    for (i = 0; i < count; i++) {
        u8 *entry = *(u8 **)wp + i * 0x10;
        if (*(s32 *)entry != 0 &&
            strcmp((const char *)(**(u8 ***)(*(u8 **)(entry + 8) + 0xa4) + 4), name) == 0) {
            (*(s32 *)(entry + 4))++;
            return i;
        }
    }
    foundIdx = -1;
    ag = NULL;
    for (i = 0; i < *(s32 *)(wp + 4); i++) {
        u8 *entry = *(u8 **)wp + i * 0x10;
        if (*(s32 *)entry == 0) {
            ag = entry;
            foundIdx = i;
            break;
        }
    }
    if (foundIdx == -1) {
        __assert2(lbl_80326828 + 9, 0x1b2, lbl_80326828 + 0x59, lbl_80326828 + 0x6b);
    }
    *(s32 *)ag = 1;
    (*(s32 *)(ag + 4))++;
    f = (u8 *)fileAllocf(5, lbl_80326828 + 0x98, lbl_80326828 + 7, name);
    *(void **)(ag + 8) = f;
    if (f == NULL) {
        *(s32 *)ag = 0;
        (*(s32 *)(ag + 4))--;
        return -2;
    }
    data = **(u8 ***)(f + 0xa4);
    if (data == NULL) {
        fileFree(f);
        *(s32 *)ag = 0;
        (*(s32 *)(ag + 4))--;
        return -2;
    }
    *(s32 *)(ag + 0xc) = textureGroupEntry((const char *)(data + 0x44));
    return foundIdx;
}

void animPoseDrawShape(s32 id, s32 shapeIdx) {
    u8 *pose;
    u32 s30, s34, s38, s24, s28, s2c, scc, sd0, sd4, s18, s1c, s20, sd8, sdc;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    s18 = *(u32 *)(lbl_805adf58 + 0x18);
    s1c = *(u32 *)(lbl_805adf58 + 0x1c);
    s20 = *(u32 *)(lbl_805adf58 + 0x20);
    s30 = *(u32 *)(lbl_805adf58 + 0x30);
    s34 = *(u32 *)(lbl_805adf58 + 0x34);
    s38 = *(u32 *)(lbl_805adf58 + 0x38);
    s24 = *(u32 *)(lbl_805adf58 + 0x24);
    s28 = *(u32 *)(lbl_805adf58 + 0x28);
    s2c = *(u32 *)(lbl_805adf58 + 0x2c);
    scc = *(u32 *)(lbl_805adf58 + 0xcc);
    sd0 = *(u32 *)(lbl_805adf58 + 0xd0);
    sd4 = *(u32 *)(lbl_805adf58 + 0xd4);
    sd8 = *(u32 *)(lbl_805adf58 + 0xd8);
    sdc = *(u32 *)(lbl_805adf58 + 0xdc);

    *(void **)(lbl_805adf58 + 0x18) = pose;
    *(void **)(lbl_805adf58 + 0x1c) = *(void **)(*(u8 **)(**(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4) + 0x1ac) + *(s32 *)(pose + 0x14) * 0x40 + 0x3c);
    *(void **)(lbl_805adf58 + 0x20) = **(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4);
    *(u32 *)(lbl_805adf58 + 0x30) = 0;
    *(u32 *)(lbl_805adf58 + 0x34) = 0;
    *(u32 *)(lbl_805adf58 + 0x38) = 0;
    *(u32 *)(lbl_805adf58 + 0x24) = 0;
    *(u32 *)(lbl_805adf58 + 0x28) = 0;
    *(u32 *)(lbl_805adf58 + 0x2c) = 0;
    *(u32 *)(lbl_805adf58 + 0xcc) = 0;
    *(u32 *)(lbl_805adf58 + 0xd0) = 0;
    *(u32 *)(lbl_805adf58 + 0xd4) = 0;
    *(u32 *)(lbl_805adf58 + 0xd8) = 0;
    *(u32 *)(lbl_805adf58 + 0xdc) = 0;

    if (*(s32 *)(pose + 0x44) == -1) {
        s32 idx = (s32)((AnimPoseStub *)pose - *(AnimPoseStub **)(lbl_805adf58 + 0x10));
        if (*(u32 *)(pose + 4) & 2U) {
            u8 *data = **(u8 ***)(*(u8 **)(*(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10 + 8) + 0xa4);
            s32 n1 = *(s32 *)(data + 0xf0);
            s32 n2 = *(s32 *)(data + 0xf8);
            s32 total = n1 + n2;
            if (total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                __assert2(lbl_80326828 + 9, 0xf75, lbl_80326828 + 0x1b5, lbl_80326828 + 0x504);
            } else {
                if (*(s32 *)(lbl_805adf58 + 0xf4) + total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                    *(s32 *)(lbl_805adf58 + 0xf4) = 0;
                }
                *(s32 *)(lbl_805adf58 + 0xe8) = 1;
                *(u8 **)(lbl_805adf58 + 0xf8) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += n1;
                *(u8 **)(lbl_805adf58 + 0xfc) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += n2;
            }
            animPoseMain(idx);
            *(s32 *)(lbl_805adf58 + 0xe8) = 0;
        } else {
            animPoseMain(idx);
        }
    }

    renderProc(shapeIdx, *(s32 *)(pose + 0x30));

    *(u32 *)(lbl_805adf58 + 0x18) = s18;
    *(u32 *)(lbl_805adf58 + 0x1c) = s1c;
    *(u32 *)(lbl_805adf58 + 0x20) = s20;
    *(u32 *)(lbl_805adf58 + 0x30) = s30;
    *(u32 *)(lbl_805adf58 + 0x34) = s34;
    *(u32 *)(lbl_805adf58 + 0x38) = s38;
    *(u32 *)(lbl_805adf58 + 0x24) = s24;
    *(u32 *)(lbl_805adf58 + 0x28) = s28;
    *(u32 *)(lbl_805adf58 + 0x2c) = s2c;
    *(u32 *)(lbl_805adf58 + 0xcc) = scc;
    *(u32 *)(lbl_805adf58 + 0xd0) = sd0;
    *(u32 *)(lbl_805adf58 + 0xd4) = sd4;
    *(u32 *)(lbl_805adf58 + 0xd8) = sd8;
    *(u32 *)(lbl_805adf58 + 0xdc) = sdc;
}


extern s32 animPoseEntry(const char *name, s32 type);

static inline s32 _animPaperPoseEntry(const char *name, s32 type) {
    s32 id = animPoseEntry(name, type);
    if (id == -2) {
        return -2;
    }
    {
        u8 *pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
        *(s32 *)(pose + 4) = 1;
        *(s32 *)(pose + 8) = 0;
        *(u32 *)pose |= 1U;
    }
    return id;
}

void animPoseSetEffect(s32 id, const char *name, s32 flag);
void animPoseSetEffect(s32 id, const char *name, s32 flag) {
    u8 *pose;
    s32 effId;

    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    effId = *(s32 *)(pose + 0x98);
    if (effId != -1) {
        if (name != NULL) {
            u8 *effPose;
            u8 *grp;
            u8 *hdr;
            CHECK_POSE_ID(effId);
            effPose = *(u8 **)(lbl_805adf58 + 0x10) + effId * 0x188;
            grp = *(u8 **)lbl_805adf58 + (*(s32 *)(effPose + 0x10)) * 0x10;
            hdr = **(u8 ***)((*(u8 **)(grp + 8)) + 0xa4);
            if (strcmp((const char *)(hdr + 4), name) == 0 && (s32)((*(u32 *)pose >> 1) & 1) == flag) {
                return;
            }
        }
        _animPaperPoseRelease(*(s32 *)(pose + 0x98));
    }

    if (name == NULL) {
        *(s32 *)(pose + 0x98) = -1;
        CHECK_POSE_ID(id);
        {
            u8 *p = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
            *(u32 *)(p + 0xf8) &= ~1U;
        }
    } else {
        *(s32 *)(pose + 0x98) = _animPaperPoseEntry(name, *(s32 *)(pose + 0xc));
        *(s32 *)(pose + 0x9c) = -1;
        *(s64 *)(pose + 0x90) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
        if (flag != 0) {
            *(u32 *)pose |= 6U;
        } else {
            *(u32 *)pose &= ~2U;
        }
        CHECK_POSE_ID(id);
        {
            u8 *p = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
            *(u32 *)(p + 0xf8) |= 1U;
        }
    }
}


s32 animPaperPoseEntry(const char *name, s32 type);
s32 animPaperPoseEntry(const char *name, s32 type) {
    s32 id = animPaperPoseGetId(name, type);
    if (id >= 0) {
        u8 *pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
        s32 cnt = *(s32 *)(pose + 8) + 1;
        *(s32 *)(pose + 8) = cnt;
        if (cnt >= 0x20) {
            __assert2(lbl_80326828 + 9, 0x303, lbl_80326828 + 0x131, lbl_80326828 + 0x14d, name);
        }
        return id;
    }
    id = animPoseEntry(name, type);
    if (id == -2) {
        return id;
    }
    {
        u8 *pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
        *(s32 *)(pose + 4) = 3;
        *(s32 *)(pose + 8) = 0;
        *(u32 *)pose |= 1U;
    }
    return id;
}



s32 animPoseSetAnim(s32 id, const char *name, s32 force);
void animPoseSetEffectAnim(s32 id, const char *name, s32 force);
void animPoseSetLocalTime(s32 id, f32 time);

s32 animPoseSetAnim(s32 id, const char *name, s32 force) {
    u8 *pose;
    s32 animIdx;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    animIdx = func_80042ec8(*(s32 *)(pose + 0x10), (s32)name);
    if (force == 0 && animIdx == *(s32 *)(pose + 0x14)) {
        return 0;
    }
    *(s32 *)(pose + 0x14) = animIdx;
    if (*(s32 *)(pose + 0x98) != -1 && (*(u32 *)pose & 2U)) {
        *(u32 *)pose |= 4U;
    }
    *(s64 *)(pose + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U);
    *(s32 *)(pose + 0x44) = -1;
    *(f32 *)(pose + 0x48) = 0.0f;
    *(s32 *)(pose + 0x88) = 0;
    *(f32 *)(pose + 0x8c) = 0.0f;
    return 1;
}

void animPoseSetEffectAnim(s32 id, const char *name, s32 force) {
    u8 *pose;
    s32 animIdx;
    CHECK_POSE_ID(id);
    id = *(s32 *)(*(u8 **)(lbl_805adf58 + 0x10) + id * 0x188 + 0x98);
    if (id == -1) {
        return;
    }
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    animIdx = func_80042ec8(*(s32 *)(pose + 0x10), (s32)name);
    if (force == 0 && animIdx == *(s32 *)(pose + 0x14)) {
        return;
    }
    *(s32 *)(pose + 0x14) = animIdx;
    if (*(s32 *)(pose + 0x98) != -1 && (*(u32 *)pose & 2U)) {
        *(u32 *)pose |= 4U;
    }
    *(s64 *)(pose + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U);
    *(s32 *)(pose + 0x44) = -1;
    *(f32 *)(pose + 0x48) = 0.0f;
    *(s32 *)(pose + 0x88) = 0;
    *(f32 *)(pose + 0x8c) = 0.0f;
}

void animPoseSetLocalTime(s32 id, f32 time) {
    u8 *pose;
    u8 *wp;
    s64 t;
    s32 effId;
    CHECK_POSE_ID(id);
    wp = lbl_805adf58;
    pose = *(u8 **)(wp + 0x10) + id * 0x188;
    t = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U) - (s64)(u64)(16.666666f * time);
    *(s64 *)(pose + 0x18) = t;
    *(s64 *)(pose + 0x90) = t;
    effId = *(s32 *)(pose + 0x98);
    if (effId != -1) {
        u8 *effPose;
        CHECK_POSE_ID(effId);
        effPose = *(u8 **)(lbl_805adf58 + 0x10) + effId * 0x188;
        if (!(*(u32 *)(effPose + 4) & 2U)) {
            *(s64 *)(effPose + 0x18) = *(s64 *)(pose + 0x18);
        }
    }
}



void func_8004d96c(s32 id);

void func_8004d96c(s32 id) {
    u8 *pose;
    u32 s18, s1c, s20, s30, s34, s38, s24, s28, s2c, scc, sd0, sd4, sd8, sdc;
    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;
    s18 = *(u32 *)(lbl_805adf58 + 0x18);
    s1c = *(u32 *)(lbl_805adf58 + 0x1c);
    s20 = *(u32 *)(lbl_805adf58 + 0x20);
    s30 = *(u32 *)(lbl_805adf58 + 0x30);
    s34 = *(u32 *)(lbl_805adf58 + 0x34);
    s38 = *(u32 *)(lbl_805adf58 + 0x38);
    s24 = *(u32 *)(lbl_805adf58 + 0x24);
    s28 = *(u32 *)(lbl_805adf58 + 0x28);
    s2c = *(u32 *)(lbl_805adf58 + 0x2c);
    scc = *(u32 *)(lbl_805adf58 + 0xcc);
    sd0 = *(u32 *)(lbl_805adf58 + 0xd0);
    sd4 = *(u32 *)(lbl_805adf58 + 0xd4);
    sd8 = *(u32 *)(lbl_805adf58 + 0xd8);
    sdc = *(u32 *)(lbl_805adf58 + 0xdc);

    *(u8 **)(lbl_805adf58 + 0x18) = pose;
    {
        u8 *fileEntry = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)lbl_805adf58 + (*(s32 *)(pose + 0x10) << 4) + 8) + 0xa4));
        *(u32 *)(lbl_805adf58 + 0x1c) = *(u32 *)(*(u8 **)(fileEntry + 0x1ac) + (*(s32 *)(pose + 0x14) << 6) + 0x3c);
    }
    {
        u8 *fileEntry = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)lbl_805adf58 + (*(s32 *)(pose + 0x10) << 4) + 8) + 0xa4));
        *(u8 **)(lbl_805adf58 + 0x20) = fileEntry;
    }
    *(u32 *)(lbl_805adf58 + 0x30) = 0;
    *(u32 *)(lbl_805adf58 + 0x34) = 0;
    *(u32 *)(lbl_805adf58 + 0x38) = 0;
    *(u32 *)(lbl_805adf58 + 0x24) = 0;
    *(u32 *)(lbl_805adf58 + 0x28) = 0;
    *(u32 *)(lbl_805adf58 + 0x2c) = 0;
    *(u32 *)(lbl_805adf58 + 0xcc) = 0;
    *(u32 *)(lbl_805adf58 + 0xd0) = 0;
    *(u32 *)(lbl_805adf58 + 0xd4) = 0;
    *(u32 *)(lbl_805adf58 + 0xd8) = 0;
    *(u32 *)(lbl_805adf58 + 0xdc) = 0;

    if (*(s32 *)(pose + 0x44) == -1) {
        s32 poseIdx = (s32)((u32)(pose - *(u8 **)(lbl_805adf58 + 0x10)) / 0x188U);
        if (*(u32 *)(pose + 4) & 2U) {
            u8 *fileEntry = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)lbl_805adf58 + (*(s32 *)(pose + 0x10) << 4) + 8) + 0xa4));
            s32 v1 = *(s32 *)(fileEntry + 0xf0);
            s32 v2 = *(s32 *)(fileEntry + 0xf8);
            s32 total = v1 + v2;
            if (total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                __assert2(lbl_80326828 + 9, 0xf75, lbl_80326828 + 0x1b5, lbl_80326828 + 0x504);
            } else {
                if (*(s32 *)(lbl_805adf58 + 0xf4) + total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                    *(s32 *)(lbl_805adf58 + 0xf4) = 0;
                }
                *(s32 *)(lbl_805adf58 + 0xe8) = 1;
                *(u8 **)(lbl_805adf58 + 0xf8) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += v1;
                *(u8 **)(lbl_805adf58 + 0xfc) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += v2;
            }
            animPoseMain(poseIdx);
            *(s32 *)(lbl_805adf58 + 0xe8) = 0;
        } else {
            animPoseMain(poseIdx);
        }
    }
    dispProc(-1, *(s32 *)(*(u8 **)(lbl_805adf58 + 0x20) + 0x144) - 1, *(s32 *)(pose + 0x30), *(s32 *)(pose + 0x34), *(f32 *)(pose + 0x38));

    *(u32 *)(lbl_805adf58 + 0x18) = s18;
    *(u32 *)(lbl_805adf58 + 0x1c) = s1c;
    *(u32 *)(lbl_805adf58 + 0x20) = s20;
    *(u32 *)(lbl_805adf58 + 0x30) = s30;
    *(u32 *)(lbl_805adf58 + 0x34) = s34;
    *(u32 *)(lbl_805adf58 + 0x38) = s38;
    *(u32 *)(lbl_805adf58 + 0x24) = s24;
    *(u32 *)(lbl_805adf58 + 0x28) = s28;
    *(u32 *)(lbl_805adf58 + 0x2c) = s2c;
    *(u32 *)(lbl_805adf58 + 0xcc) = scc;
    *(u32 *)(lbl_805adf58 + 0xd0) = sd0;
    *(u32 *)(lbl_805adf58 + 0xd4) = sd4;
    *(u32 *)(lbl_805adf58 + 0xd8) = sd8;
    *(u32 *)(lbl_805adf58 + 0xdc) = sdc;
}


extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetArray(s32 attr, const void *base, u8 stride);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevDirect(s32 stage);
extern void GXSetNumIndStages(u8 nstages);

void renderProc(s32 idx, s32 arg) {
    f32 mvMtx[3][4];
    f32 nrmMtx[3][4];
    u8 *uvPtrs[8];
    u8 *wp;
    u8 *mdl;
    u8 *mesh;
    u8 *poly;
    s32 polyCount;
    s32 vtxByteOff;
    s32 nrmByteOff;
    s32 clrByteOff;
    s32 i;
    (void)arg;

    if (idx == -1) {
        return;
    }

    PSMTXConcat((u8 *)camGetCurPtr() + 0x54, lbl_805ae7a8, mvMtx);
    GXLoadPosMtxImm(mvMtx, 0);
    PSMTXInvXpose(mvMtx, nrmMtx);
    GXLoadNrmMtxImm(nrmMtx, 0);
    GXSetCurrentMtx(0);

    wp = (u8 *)lbl_805adf58;
    mdl = *(u8 **)(wp + 0x20);
    mesh = *(u8 **)(mdl + 0x14c) + idx * 0xa8;
    poly = *(u8 **)(mdl + 0x19c) + *(s32 *)(mesh + 0x98) * 0x6c;
    polyCount = *(s32 *)(mesh + 0x9c);
    {
        s32 vtxOff = *(s32 *)(mesh + 0x40);
        s32 nrmOff = *(s32 *)(mesh + 0x48);
        s32 clrOff = *(s32 *)(mesh + 0x50);
        s32 transp = *(s32 *)(mesh + 0xa0);
        if (transp == 0) {
            if (*(s32 *)(wp + 0xe0) != 2 && transp != *(s32 *)(wp + 0xe0)) {
                u8 *pose = *(u8 **)(wp + 0x18);
                if (pose[0xff] == 0xff && pose[0x103] == 0xff && pose[0x104] == 0xff) {
                    return;
                }
            }
        }
        GXSetCullMode(((s32 *)lbl_80407d40)[*(s32 *)(mesh + 0xa4)]);
        vtxByteOff = vtxOff * 0xc;
        clrByteOff = clrOff * 4;
        {
            u8 *uvBase = *(u8 **)(*(u8 **)((u8 *)lbl_805adf58 + 0x20) + 0x18c);
            uvPtrs[0] = uvBase + *(s32 *)(mesh + 0x58) * 8;
            uvPtrs[1] = uvBase + *(s32 *)(mesh + 0x60) * 8;
            uvPtrs[2] = uvBase + *(s32 *)(mesh + 0x68) * 8;
            uvPtrs[3] = uvBase + *(s32 *)(mesh + 0x70) * 8;
            uvPtrs[4] = uvBase + *(s32 *)(mesh + 0x78) * 8;
            uvPtrs[5] = uvBase + *(s32 *)(mesh + 0x80) * 8;
            uvPtrs[6] = uvBase + *(s32 *)(mesh + 0x88) * 8;
            uvPtrs[7] = uvBase + *(s32 *)(mesh + 0x90) * 8;
        }
        nrmByteOff = nrmOff * 0xc;
    }

    for (i = 0; i < polyCount; i++, poly += 0x6c) {
        s32 numTex = *(s32 *)(poly + 0);
        if (*(s32 *)(*(u8 **)((u8 *)lbl_805adf58 + 0x18) + 0xec) == 0) {
            u32 pos[3];
            u32 posCopy[3];
            u8 c1[4];
            u8 c2[4];
            u8 *w2;
            u8 *pose2;
            u8 *mdl2;
            pos[0] = 0;
            pos[1] = 0;
            pos[2] = 0;
            PSMTXMultVec(lbl_805ae7a8, pos, pos);
            posCopy[0] = pos[0];
            posCopy[1] = pos[1];
            posCopy[2] = pos[2];
            mapSetMaterialLight(*(s32 *)(*(u8 **)((u8 *)lbl_805adf58 + 0x18) + 0xf8), posCopy);

            w2 = (u8 *)lbl_805adf58;
            pose2 = *(u8 **)(w2 + 0x18);
            mdl2 = *(u8 **)(w2 + 0x20);
            animSetMaterial_Texture(
                *(s32 *)(poly + 0),
                poly + 0x10,
                *(void **)(mdl2 + 0x194),
                *(void **)(pose2 + 0x74),
                *(void **)(mdl2 + 0x134),
                *(void **)(mdl2 + 0x198),
                *(u8 **)(w2 + 8) + *(s32 *)(*(u8 **)(w2 + 0) + *(s32 *)(pose2 + 0x10) * 0x10 + 0xc) * 0xc
            );

            w2 = (u8 *)lbl_805adf58;
            pose2 = *(u8 **)(w2 + 0x18);
            c2[0] = pose2[0x100];
            c2[1] = pose2[0x101];
            c2[2] = pose2[0x102];
            c2[3] = pose2[0x103];
            pose2 = *(u8 **)(w2 + 0x18);
            c1[0] = pose2[0xfc];
            c1[1] = pose2[0xfd];
            c1[2] = pose2[0xfe];
            c1[3] = pose2[0xff];
            pose2 = *(u8 **)(w2 + 0x18);
            mapSetMaterialLastStageBlend(
                *(s32 *)(pose2 + 0xf0),
                *(s32 *)(pose2 + 0xf4),
                c1, c2,
                pose2[0x104], pose2[0x105], pose2[0x106]
            );
            if (camGetCurPtr() == camGetPtr(5)) {
                mapSetMaterialFog();
            }
            pose2 = *(u8 **)((u8 *)lbl_805adf58 + 0x18);
            mapSetMaterialTev(numTex, *(s32 *)(poly + 8), *(s32 *)(pose2 + 0xf0), *(s32 *)(pose2 + 0xf4), lbl_805ae7a8);
        }

        if (*(s32 *)(*(u8 **)((u8 *)lbl_805adf58 + 0x18) + 4) != 0) {
            u8 *w2 = (u8 *)lbl_805adf58;
            u8 *pose2 = *(u8 **)(w2 + 0x18);
            u8 *mdl2 = *(u8 **)(w2 + 0x20);
            s32 chg1 = animSetMaterial_ChangeTexture(
                *(s32 *)(poly + 0),
                poly + 0x10,
                *(void **)(mdl2 + 0x194),
                *(void **)(pose2 + 0x74),
                *(void **)(mdl2 + 0x134),
                *(void **)(mdl2 + 0x198),
                1,
                *(void **)(w2 + 0x30),
                *(void **)(w2 + 0x24),
                *(void **)(w2 + 0xcc)
            );
            s32 chg = chg1;
            s32 chg2;
            if (chg == 0) {
                w2 = (u8 *)lbl_805adf58;
                pose2 = *(u8 **)(w2 + 0x18);
                mdl2 = *(u8 **)(w2 + 0x20);
                chg = animSetMaterial_ChangeTexture(
                    *(s32 *)(poly + 0),
                    poly + 0x10,
                    *(void **)(mdl2 + 0x194),
                    *(void **)(pose2 + 0x74),
                    *(void **)(mdl2 + 0x134),
                    *(void **)(mdl2 + 0x198),
                    2,
                    *(void **)(w2 + 0x34),
                    *(void **)(w2 + 0x28),
                    *(void **)(w2 + 0xd0)
                );
                chg2 = chg;
            } else {
                chg2 = 0;
            }
            if (chg != 0 && ((chg1 != 0 && *(s32 *)((u8 *)lbl_805adf58 + 0xd8) == 0) || (chg2 != 0 && *(s32 *)((u8 *)lbl_805adf58 + 0xdc) == 0)) && *(s32 *)(poly + 8) == 0) {
                GXSetTevAlphaIn(0, 7, 7, 7, 5);
            }
            if (chg != 0 && *(s32 *)(poly + 8) == 0) {
                void *tex = *(void **)((u8 *)lbl_805adf58 + 0x38);
                if (tex != NULL) {
                    smartTexObj(tex, *(void **)((u8 *)lbl_805adf58 + 0x2c));
                    if (*(s32 *)((u8 *)lbl_805adf58 + 0xe0) != 3) {
                        GXSetZMode(1, 3, 1);
                        GXSetBlendMode(0, 4, 5, 0);
                        GXSetZCompLoc(0);
                        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                    }
                    if (((void **)((u8 *)lbl_805adf58 + 0x30))[chg1 == 0] != NULL) {
                        GXLoadTexObj(((void **)((u8 *)lbl_805adf58 + 0x30))[chg1 == 0], 0);
                        GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
                        GXLoadTexMtxImm(((void **)((u8 *)lbl_805adf58 + 0xcc))[chg1 == 0], 0x1e, 1);
                    }
                    GXLoadTexObj(tex, 1);
                    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
                    GXLoadTexMtxImm(*(void **)((u8 *)lbl_805adf58 + 0xd4), 0x21, 1);
                    pose2 = *(u8 **)((u8 *)lbl_805adf58 + 0x18);
                    mapSetMaterialTev(2, 0xc, *(s32 *)(pose2 + 0xf0), *(s32 *)(pose2 + 0xf4), lbl_805ae7a8);
                }
            }
        }

        {
            u8 *w2 = (u8 *)lbl_805adf58;
            u8 *pose2 = *(u8 **)(w2 + 0x18);
            if ((*(u32 *)pose2 & 0x10U) && *(void **)(w2 + 0x30) != NULL && *(void **)(w2 + 0xcc) != NULL) {
                u8 *mdl2 = *(u8 **)(w2 + 0x20);
                animSetMaterial_ChangeTexture(
                    *(s32 *)(poly + 0),
                    poly + 0x10,
                    *(void **)(mdl2 + 0x194),
                    *(void **)(pose2 + 0x74),
                    *(void **)(mdl2 + 0x134),
                    *(void **)(mdl2 + 0x198),
                    1,
                    *(void **)(w2 + 0x30),
                    *(void **)(w2 + 0x24),
                    *(void **)(w2 + 0xcc)
                );
            }
        }

        {
            u8 *w2 = (u8 *)lbl_805adf58;
            u8 *mdl2 = *(u8 **)(w2 + 0x20);
            s32 *strip = (s32 *)(*(u8 **)(mdl2 + 0x150) + *(s32 *)(poly + 0x38) * 8);
            s32 stripCount = *(s32 *)(poly + 0x3c);
            s32 nTex = *(s32 *)(poly + 0);
            s32 posIdxOff = *(s32 *)(poly + 0x40);
            s32 nrmIdxOff = *(s32 *)(poly + 0x44);
            s32 clrIdxOff = *(s32 *)(poly + 0x48);
            u8 *clrPtr = *(u8 **)(mdl2 + 0x164) + clrByteOff;
            u8 *vtxPtr;
            u8 *nrmPtr;
            s8 *uvMap = (s8 *)(poly + 0x30);
            s32 *uvIdxOff = (s32 *)(poly + 0x4c);
            s32 j;

            if (*(s32 *)(w2 + 0xe8) != 0) {
                vtxPtr = *(u8 **)(w2 + 0xf8) + vtxByteOff;
                nrmPtr = *(u8 **)(w2 + 0xfc) + nrmByteOff;
            } else {
                u8 *pose2 = *(u8 **)(w2 + 0x18);
                vtxPtr = *(u8 **)(pose2 + 0x54) + vtxByteOff;
                nrmPtr = *(u8 **)(pose2 + 0x5c) + nrmByteOff;
            }

            GXClearVtxDesc();
            GXSetVtxDesc(9, 3);
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
            GXSetArray(9, vtxPtr, 0xc);
            GXSetVtxDesc(10, 3);
            GXSetVtxAttrFmt(0, 10, 0, 4, 0);
            GXSetArray(10, nrmPtr, 0xc);
            GXSetVtxDesc(11, 3);
            GXSetVtxAttrFmt(0, 11, 1, 5, 0);
            GXSetArray(11, clrPtr, 4);

            if (nTex == 1) {
                GXSetVtxDesc(13, 3);
                GXSetVtxAttrFmt(0, 13, 1, 4, 0);
                GXSetArray(13, uvPtrs[uvMap[0]], 8);
                for (j = 0; j < stripCount; j++, strip += 2) {
                    s32 base = strip[0];
                    u16 cnt = (u16)strip[1];
                    u8 *m = *(u8 **)((u8 *)lbl_805adf58 + 0x20);
                    s32 map0 = uvMap[0];
                    u16 *pPos = (u16 *)(*(s32 **)(m + 0x158) + (base + posIdxOff)) + 1;
                    u16 *pNrm = (u16 *)(*(s32 **)(m + 0x160) + (base + nrmIdxOff)) + 1;
                    u16 *pClr = (u16 *)(*(s32 **)(m + 0x168) + (base + clrIdxOff)) + 1;
                    u16 *pUv = (u16 *)(((s32 **)(m + 0x16c))[map0] + (base + uvIdxOff[map0])) + 1;
                    s32 k;
                    GXBegin(0xa0, 0, cnt);
                    for (k = 0; k < (s32)cnt; k++) {
                        *(volatile u16 *)0xCC008000 = *pPos;
                        *(volatile u16 *)0xCC008000 = *pNrm;
                        *(volatile u16 *)0xCC008000 = *pClr;
                        *(volatile u16 *)0xCC008000 = *pUv;
                        pPos += 2;
                        pNrm += 2;
                        pClr += 2;
                        pUv += 2;
                    }
                }
            } else {
                s32 t;
                for (t = 0; t < nTex; t++) {
                    GXSetVtxDesc(13 + t, 3);
                    GXSetVtxAttrFmt(0, 13 + t, 1, 4, 0);
                    GXSetArray(13 + t, uvPtrs[uvMap[(nTex - t) - 1]], 8);
                }
                for (j = 0; j < stripCount; j++, strip += 2) {
                    s32 base = strip[0];
                    u16 cnt = (u16)strip[1];
                    u8 *m = *(u8 **)((u8 *)lbl_805adf58 + 0x20);
                    u16 *pPos = (u16 *)(*(s32 **)(m + 0x158) + (base + posIdxOff)) + 1;
                    u16 *pNrm = (u16 *)(*(s32 **)(m + 0x160) + (base + nrmIdxOff)) + 1;
                    u16 *pClr = (u16 *)(*(s32 **)(m + 0x168) + (base + clrIdxOff)) + 1;
                    s32 k;
                    GXBegin(0xa0, 0, cnt);
                    for (k = 0; k < (s32)cnt; k++) {
                        *(volatile u16 *)0xCC008000 = *pPos;
                        *(volatile u16 *)0xCC008000 = *pNrm;
                        *(volatile u16 *)0xCC008000 = *pClr;
                        pPos += 2;
                        pNrm += 2;
                        pClr += 2;
                        for (t = 0; t < nTex; t++) {
                            s32 mapIdx = uvMap[(nTex - t) - 1];
                            u8 *m2 = *(u8 **)((u8 *)lbl_805adf58 + 0x20);
                            s32 *pUv = ((s32 **)(m2 + 0x16c))[mapIdx];
                            *(volatile u16 *)0xCC008000 = (u16)pUv[base + k + uvIdxOff[mapIdx]];
                        }
                    }
                }
            }
        }
    }

    if (*(s32 *)(*(u8 **)((u8 *)lbl_805adf58 + 0x18) + 0x108) != 0) {
        GXSetTevDirect(0);
        GXSetNumIndStages(0);
    }
}



/* === Batch: 2 functions (1,212 B) === */
typedef struct { u32 data[8]; } GXTexObj_Raw;
typedef struct { u32 data[3]; } GXTlutObj_Raw;
extern void *TPLGet(void *, s32);
extern void GXInitTlutObj(void *, void *, u32, u16);
extern void GXInitTexObjCI(void *, void *, u16, u16, u32, u32, u32, u8, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void GXInitTexObjFilter(void *, u32, u32);
extern void GXLoadTlut(void *, u32);

void func_8004caec(void *tpl, s32 wrapFlags, s32 texId, s32 mapId);
void func_8004cd30(void *tpl, s32 wrapFlags, s32 texId, s32 mapId, s32 filter);

void func_8004caec(void *tpl, s32 wrapFlags, s32 texId, s32 mapId) {
    u8 *desc = (u8 *)TPLGet(tpl, texId);
    GXTexObj_Raw texObj;
    GXTlutObj_Raw tlutObj;
    if (*(void **)(desc + 4) != NULL) {
        u8 *d = (u8 *)TPLGet(tpl, texId);
        u8 *hdr = *(u8 **)d;
        u32 wrapS = *(u32 *)(hdr + 0xc);
        u32 wrapT = *(u32 *)(hdr + 0x10);
        u8 mipmap;
        u8 *clut;
        if (wrapFlags >= 0) {
            if (wrapFlags & 4) {
                wrapS = 2U;
            } else {
                wrapS = (u32)(wrapFlags & 1);
            }
            if (wrapFlags & 8) {
                wrapT = 2U;
            } else {
                wrapT = (u32)((wrapFlags >> 1) & 1);
            }
        }
        mipmap = (u8)((u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0));
        clut = *(u8 **)(d + 4);
        GXInitTlutObj(&tlutObj, *(void **)(clut + 8), *(u32 *)(clut + 4), *(u16 *)clut);
        hdr = *(u8 **)d;
        GXInitTexObjCI(&texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, mipmap, 0);
        hdr = *(u8 **)d;
        GXInitTexObjLOD(&texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
        GXLoadTlut(&tlutObj, 0);
        GXLoadTexObj(&texObj, mapId);
    } else {
        u8 *d = (u8 *)TPLGet(tpl, texId);
        u8 *hdr = *(u8 **)d;
        u32 wrapS = *(u32 *)(hdr + 0xc);
        u32 wrapT = *(u32 *)(hdr + 0x10);
        if (wrapFlags >= 0) {
            if (wrapFlags & 4) {
                wrapS = 2U;
            } else {
                wrapS = (u32)(wrapFlags & 1);
            }
            if (wrapFlags & 8) {
                wrapT = 2U;
            } else {
                wrapT = (u32)((wrapFlags >> 1) & 1);
            }
        }
        GXInitTexObj(&texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, (u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0));
        hdr = *(u8 **)d;
        GXInitTexObjLOD(&texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
        GXLoadTexObj(&texObj, mapId);
    }
}

void func_8004cd30(void *tpl, s32 wrapFlags, s32 texId, s32 mapId, s32 filter) {
    u8 *desc = (u8 *)TPLGet(tpl, texId);
    GXTexObj_Raw texObj;
    GXTlutObj_Raw tlutObj;
    if (*(void **)(desc + 4) != NULL) {
        u8 *d = (u8 *)TPLGet(tpl, texId);
        u8 *hdr = *(u8 **)d;
        u32 wrapS = *(u32 *)(hdr + 0xc);
        u32 wrapT = *(u32 *)(hdr + 0x10);
        u8 mipmap;
        u8 *clut;
        if (wrapFlags >= 0) {
            if (wrapFlags & 4) {
                wrapS = 2U;
            } else {
                wrapS = (u32)(wrapFlags & 1);
            }
            if (wrapFlags & 8) {
                wrapT = 2U;
            } else {
                wrapT = (u32)((wrapFlags >> 1) & 1);
            }
        }
        mipmap = (u8)((u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0));
        clut = *(u8 **)(d + 4);
        GXInitTlutObj(&tlutObj, *(void **)(clut + 8), *(u32 *)(clut + 4), *(u16 *)clut);
        hdr = *(u8 **)d;
        GXInitTexObjCI(&texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, mipmap, 0);
        hdr = *(u8 **)d;
        GXInitTexObjLOD(&texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
        if (filter != 0) {
            GXInitTexObjFilter(&texObj, 1, 0);
        }
        GXLoadTlut(&tlutObj, 0);
        GXLoadTexObj(&texObj, mapId);
    } else {
        u8 *d = (u8 *)TPLGet(tpl, texId);
        u8 *hdr = *(u8 **)d;
        u32 wrapS = *(u32 *)(hdr + 0xc);
        u32 wrapT = *(u32 *)(hdr + 0x10);
        if (wrapFlags >= 0) {
            if (wrapFlags & 4) {
                wrapS = 2U;
            } else {
                wrapS = (u32)(wrapFlags & 1);
            }
            if (wrapFlags & 8) {
                wrapT = 2U;
            } else {
                wrapT = (u32)((wrapFlags >> 1) & 1);
            }
        }
        GXInitTexObj(&texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, (u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0));
        hdr = *(u8 **)d;
        GXInitTexObjLOD(&texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
        if (filter != 0) {
            GXInitTexObjFilter(&texObj, 1, 0);
        }
        GXLoadTexObj(&texObj, mapId);
    }
}

void pushGXModelMtx_TransformNode__(f32 *tr) {
    f32 mT[3][4];
    f32 mS[3][4];
    f32 mR[3][4];
    f32 mTmp[3][4];
    f32 tx, ty, tz;
    f32 sx, sy, sz;
    f32 rx, ry, rz;
    f32 rpx, rpy, rpz;
    f32 spx, spy, spz;
    f32 rtx, rty, rtz;
    f32 stx, sty, stz;
    void *res;
    u32 flags = 0;

    tx = tr[0];
    ty = tr[1];
    tz = tr[2];
    sx = tr[3];
    sy = tr[4];
    sz = tr[5];
    rx = 2.0f * tr[6];
    ry = 2.0f * tr[7];
    rz = 2.0f * tr[8];
    rpx = tr[12];
    rpy = tr[13];
    rpz = tr[14];
    spx = tr[15];
    spy = tr[16];
    spz = tr[17];
    rtx = tr[18];
    rty = tr[19];
    rtz = tr[20];
    stx = tr[21];
    sty = tr[22];
    stz = tr[23];

    if (tx || ty || tz) {
        PSMTXTrans(mT, tx, ty, tz);
        flags |= 1;
    }

    if (1.0f != sx || 1.0f != sy || 1.0f != sz) {
        PSMTXScale(mS, sx, sy, sz);
        flags |= 2;
    }

    if (0.0f != spx || 0.0f != spy || 0.0f != spz) {
        if (flags & 2) {
            f32 mSpPos[3][4];
            f32 mSpNeg[3][4];
            f32 mSt[3][4];
            PSMTXTrans(mSpNeg, -spx, -spy, -spz);
            PSMTXTrans(mSpPos, spx, spy, spz);
            PSMTXTrans(mSt, stx, sty, stz);
            PSMTXConcat(mSt, mSpPos, mTmp);
            PSMTXConcat(mTmp, mS, mTmp);
            PSMTXConcat(mTmp, mSpNeg, mS);
        } else if (stx || sty || stz) {
            PSMTXTrans(mS, stx, sty, stz);
            flags |= 2;
        }
    }

    PSMTXIdentity(mR);
    if (rz) {
        PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * rz);
        PSMTXConcat(mR, mTmp, mR);
        flags |= 4;
    }
    if (ry) {
        PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * ry);
        PSMTXConcat(mR, mTmp, mR);
        flags |= 4;
    }
    if (rx) {
        PSMTXRotRad(mTmp, 'x', 0.01745329238474369f * rx);
        PSMTXConcat(mR, mTmp, mR);
        flags |= 4;
    }

    if (0.0f != rpx || 0.0f != rpy || 0.0f != rpz) {
        if (flags & 4) {
            f32 mRpPos[3][4];
            f32 mRpNeg[3][4];
            f32 mRt[3][4];
            PSMTXTrans(mRpNeg, -rpx, -rpy, -rpz);
            PSMTXTrans(mRpPos, rpx, rpy, rpz);
            PSMTXTrans(mRt, rtx, rty, rtz);
            PSMTXConcat(mRt, mRpPos, mTmp);
            PSMTXConcat(mTmp, mR, mR);
            PSMTXConcat(mR, mRpNeg, mR);
        } else if (rtx || rty || rtz) {
            PSMTXTrans(mR, rtx, rty, rtz);
            flags |= 4;
        }
    }

    lbl_805ae7ac++;
    lbl_805ae7a8 = lbl_8050a508 + lbl_805ae7ac * 0x30;
    if (lbl_805ae7ac >= 0x40) {
        __assert2(lbl_80326828 + 9, 0x86b, lbl_80326828 + 0x395, lbl_80326828 + 0x3c0);
    }

    switch (flags) {
        case 0:
            PSMTXIdentity(mTmp);
            res = mTmp;
            break;
        case 1:
            res = mT;
            break;
        case 2:
            res = mS;
            break;
        case 3:
            PSMTXConcat(mT, mS, mTmp);
            res = mTmp;
            break;
        case 4:
            res = mR;
            break;
        case 5:
            PSMTXConcat(mT, mR, mTmp);
            res = mTmp;
            break;
        case 6:
            PSMTXConcat(mR, mS, mTmp);
            res = mTmp;
            break;
        case 7:
            PSMTXConcat(mT, mR, mTmp);
            PSMTXConcat(mTmp, mS, mT);
            res = mT;
            break;
    }

    PSMTXConcat(lbl_8050a508 + (lbl_805ae7ac - 1) * 0x30, res, lbl_8050a508 + lbl_805ae7ac * 0x30);
}

extern u8 lbl_8050b108[];
extern void _animPoseDrawMtx(u8 *pose, const void *mtx, s32 xluStage, f32 rotY, f32 scale);

typedef struct AnimFileEntryDraw {
    u8 unk0[8];
    u8 *file;
    u32 unkC;
} AnimFileEntryDraw;

void animPoseDrawMtx(s32 id, const void *mtx, s32 xluStage, f32 rotY, f32 scale) {
    u8 *pose;
    u8 *paperPose;
    f32 m1[3][4];
    f32 m2[3][4];

    CHECK_POSE_ID(id);
    pose = *(u8 **)(lbl_805adf58 + 0x10) + id * 0x188;

    if (*(s32 *)(pose + 0x98) != -1) {
        s32 paperId;
        u8 *base;

        if (*(u32 *)pose & 0xc0U) {
            func_8004cfa8(pose, (void *)mtx, rotY, scale);
        }

        paperId = *(s32 *)(pose + 0x98);
        CHECK_POSE_ID(paperId);
        paperPose = *(u8 **)(lbl_805adf58 + 0x10) + paperId * 0x188;
        base = **(u8 ***)( (*(AnimFileEntryDraw **)lbl_805adf58)[*(s32 *)(paperPose + 0x10)].file + 0xa4 );

        if (xluStage == 2 && (*(u32 *)(base + 0xc4) & 1U)) {
        } else if (!(*(u32 *)(base + 0xc4) & (1U << xluStage))) {
            return;
        }

        if (*(u32 *)(paperPose + 4) & 2U) {
            s32 vtxNum = *(s32 *)(base + 0xf0);
            s32 nrmNum = *(s32 *)(base + 0xf8);
            s32 total = vtxNum + nrmNum;
            s32 animArg;
            if (total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                __assert2(lbl_80326828 + 9, 0xf75, lbl_80326828 + 0x1b5, lbl_80326828 + 0x504,
                    total, *(s32 *)(lbl_805adf58 + 0xf0));
            } else {
                if (*(s32 *)(lbl_805adf58 + 0xf4) + total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                    *(s32 *)(lbl_805adf58 + 0xf4) = 0;
                }
                *(s32 *)(lbl_805adf58 + 0xe8) = 1;
                *(void **)(lbl_805adf58 + 0xf8) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += vtxNum;
                *(void **)(lbl_805adf58 + 0xfc) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += nrmNum;
            }

            animArg = *(s32 *)(pose + 0x9c);
            if (animArg != -1) {
                s32 pid = *(s32 *)(pose + 0x98);
                u8 *pp;
                s32 animIdx;
                CHECK_POSE_ID(pid);
                pp = *(u8 **)(lbl_805adf58 + 0x10) + pid * 0x188;
                animIdx = func_80042ec8(*(s32 *)(pp + 0x10), animArg);
                if (animIdx != *(s32 *)(pp + 0x14)) {
                    *(s32 *)(pp + 0x14) = animIdx;
                    if (*(s32 *)(pp + 0x98) != -1 && (*(u32 *)pp & 2U)) {
                        *(u32 *)pp |= 4U;
                    }
                    *(s64 *)(pp + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                    *(s32 *)(pp + 0x44) = -1;
                    *(f32 *)(pp + 0x48) = 0.0f;
                    *(s32 *)(pp + 0x88) = 0;
                    *(f32 *)(pp + 0x8c) = 0.0f;
                }
            }

            *(s64 *)(paperPose + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
            *(s32 *)(paperPose + 0x44) = -1;
            *(f32 *)(paperPose + 0x48) = 0.0f;
            *(s32 *)(paperPose + 0x88) = 0;
            *(f32 *)(paperPose + 0x8c) = 0.0f;
            *(s64 *)(paperPose + 0x18) = *(s64 *)(pose + 0x90);
            animPoseMain(*(s32 *)(pose + 0x98));
        }

        {
            void *t0 = *(void **)(pose + 0xa0);
            void *t1 = *(void **)(pose + 0xa4);
            *(void **)(lbl_805adf58 + 0x30) = (t0 != NULL) ? (pose + 0xa8) : NULL;
            *(void **)(lbl_805adf58 + 0x34) = (t1 != NULL) ? (pose + 0xc8) : NULL;
            *(void **)(lbl_805adf58 + 0x38) = NULL;
            *(void **)(lbl_805adf58 + 0x24) = t0;
            *(void **)(lbl_805adf58 + 0x28) = t1;
            *(void **)(lbl_805adf58 + 0x2c) = NULL;
            *(s32 *)(lbl_805adf58 + 0xd8) = 1;
            *(s32 *)(lbl_805adf58 + 0xdc) = 1;
        }

        *(u32 *)(paperPose + 0xf0) = *(u32 *)(pose + 0xf0);
        *(u32 *)(paperPose + 0xf4) = *(u32 *)(pose + 0xf4);
        *(u32 *)(paperPose + 0xf8) = *(u32 *)(pose + 0xf8);
        paperPose[0xfc] = pose[0xfc];
        paperPose[0xfd] = pose[0xfd];
        paperPose[0xfe] = pose[0xfe];
        paperPose[0xff] = pose[0xff];
        paperPose[0x100] = pose[0x100];
        paperPose[0x101] = pose[0x101];
        paperPose[0x102] = pose[0x102];
        paperPose[0x103] = pose[0x103];

        if (*(u32 *)pose & 2U) {
            PSMTXScale(m1, *(f32 *)(pose + 0x124), *(f32 *)(pose + 0x128), 1.0f);
            PSMTXTrans(m2, *(f32 *)(pose + 0x11c), *(f32 *)(pose + 0x120), 0.0f);
            PSMTXConcat(m1, m2, m1);
            animSetPaperTexMtx(m1, NULL, NULL);
            PSMTXScale(m1, *(f32 *)(pose + 0x110), *(f32 *)(pose + 0x114), *(f32 *)(pose + 0x110));
            if (*(s32 *)(lbl_805adf58 + 0x10c) != 0) {
                PSMTXTrans(m2, 0.0f, 2.0f * *(f32 *)(pose + 0x118), 0.0f);
            } else {
                PSMTXTrans(m2, 0.0f, *(f32 *)(pose + 0x118), 0.0f);
            }
            PSMTXConcat(m2, m1, m1);
            PSMTXConcat((void *)mtx, m1, lbl_8050b108);
            mtx = lbl_8050b108;
        } else {
            PSMTXScale(m1, *(f32 *)(pose + 0x124), *(f32 *)(pose + 0x128), 1.0f);
            PSMTXTrans(m2, *(f32 *)(pose + 0x11c), *(f32 *)(pose + 0x120), 0.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXTrans(m2, 0.5f, 1.0f, 0.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXScale(m2, 1.0f / *(f32 *)(pose + 0x110), 1.0f / *(f32 *)(pose + 0x114), 1.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXTrans(m2, -0.5f, -1.0f, 0.0f);
            PSMTXConcat(m1, m2, m1);
            animSetPaperTexMtx(m1, NULL, NULL);
        }
    } else {
        u8 *fileEntry = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
        if (xluStage == 2 && (*(u32 *)(base + 0xc4) & 1U)) {
        } else if (!(*(u32 *)(base + 0xc4) & (1U << xluStage))) {
            return;
        }
    }

    if (*(s32 *)(pose + 0x98) != -1) {
        _animPoseDrawMtx(paperPose, mtx, xluStage, rotY, scale);
        animSetPaperTexMtx(NULL, NULL, NULL);
        if (*(u32 *)(paperPose + 4) & 2U) {
            *(s32 *)(lbl_805adf58 + 0xe8) = 0;
        }
    } else {
        _animPoseDrawMtx(pose, mtx, xluStage, rotY, scale);
    }
}


typedef struct GXColor_apdm {
    u8 r, g, b, a;
} GXColor_apdm;

extern s32 mapTestXLU(s32, s32, GXColor_apdm, GXColor_apdm, u8, u8, u8);
extern double atan2(double, double);
extern void DCFlushRange(void *, u32);
extern void GXInvalidateVtxCache(void);

static inline f32 getCamAngleY_apdm(void) {
    u8 *cam = (u8 *)camGetPtr(5);
    f32 dx = *(f32 *)(cam + 0x168) - *(f32 *)(cam + 0x15c);
    f32 dz = *(f32 *)(cam + 0x170) - *(f32 *)(cam + 0x164);
    f32 ang = 57.29579162597656f * (f32)atan2(-dx, -dz);
    while (ang < -360.0f) ang += 360.0f;
    while (ang >= 360.0f) ang -= 360.0f;
    if (ang < 0.0f) ang += 360.0f;
    return ang;
}

void _animPoseDrawMtx(u8 *pose, const void *mtx, s32 xluStage, f32 rotY, f32 scale) {
    s32 stage;
    u8 *wp = lbl_805adf58;
    u8 *fileEntry = *(u8 **)wp + *(s32 *)(pose + 0x10) * 0x10;
    u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    u8 *anim = *(u8 **)(*(u8 **)(base + 0x1ac) + *(s32 *)(pose + 0x14) * 0x40 + 0x3c);
    s32 dispArg1 = *(s32 *)(pose + 0x30);
    s32 dispArg2 = *(s32 *)(pose + 0x34);
    f32 dispArgF = *(f32 *)(pose + 0x38);
    f32 workMtx[3][4];

    if (anim == NULL) {
        return;
    }
    if (*(s32 *)(wp + 0x10c) != 0 && *(s32 *)(pose + 0xc) == 0) {
        return;
    }
    if (*(s32 *)(wp + 0x10c) == 0 && *(s32 *)(pose + 0xc) == 1) {
        return;
    }
    if (xluStage == 2 && (*(u32 *)(base + 0xc4) & 1U)) {
    } else if (!(*(u32 *)(base + 0xc4) & (1U << xluStage))) {
        return;
    }

    {
        stage = xluStage;
        if (mapTestXLU(*(s32 *)(pose + 0xf0), *(s32 *)(pose + 0xf4),
                       *(GXColor_apdm *)(pose + 0xfc), *(GXColor_apdm *)(pose + 0x100),
                       pose[0x104], pose[0x105], pose[0x106])) {
            stage = 3;
        }

        if (*(void **)(pose + 0xe8) != NULL) {
            ((void (*)(s32))(*(void **)(pose + 0xe8)))(stage);
        } else {
            func_80047170(stage);
        }
    }

    if (*(u32 *)pose & 8U) {
        f32 tmpMtx[3][4];
        f32 diff;
        rotY += -90.0f;
        *(f32 *)(pose + 0x78) = rotY;
        diff = getCamAngleY_apdm() - *(f32 *)(pose + 0x78);
        while (diff < -360.0f) diff += 360.0f;
        while (diff >= 360.0f) diff -= 360.0f;
        if ((diff > 90.0f && diff <= 270.0f) || (diff < -90.0f && diff >= -270.0f)) {
            f32 a = 180.0f + getCamAngleY_apdm();
            while (a < -360.0f) a += 360.0f;
            while (a >= 360.0f) a -= 360.0f;
            *(f32 *)(pose + 0x84) = a;
        } else {
            *(f32 *)(pose + 0x84) = getCamAngleY_apdm();
        }
        while (*(f32 *)(pose + 0x84) - *(f32 *)(pose + 0x7c) > 180.0f) {
            *(f32 *)(pose + 0x7c) += 360.0f;
        }
        while (*(f32 *)(pose + 0x84) - *(f32 *)(pose + 0x7c) < -180.0f) {
            *(f32 *)(pose + 0x7c) -= 360.0f;
        }
        if (*(u32 *)pose & 0x100U) {
            *(f32 *)(pose + 0x7c) = *(f32 *)(pose + 0x84);
        } else {
            *(f32 *)(pose + 0x7c) += (*(f32 *)(pose + 0x84) - *(f32 *)(pose + 0x7c)) * 0.1f;
        }
        rotY = *(f32 *)(pose + 0x7c);
        if (0.0f != rotY) {
            PSMTXRotRad(tmpMtx, 'y', 0.01745329238474369f * rotY);
            PSMTXConcat((void *)mtx, tmpMtx, workMtx);
            mtx = workMtx;
        }
        if (-1.0f == *(f32 *)(pose + 0x80)) {
            PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
            PSMTXConcat((void *)mtx, tmpMtx, workMtx);
            mtx = workMtx;
        }
    } else if (rotY) {
        f32 rotMtx[3][4];
        PSMTXRotRad(rotMtx, 'y', 0.01745329238474369f * rotY);
        PSMTXConcat((void *)mtx, rotMtx, workMtx);
        mtx = workMtx;
    }

    if (1.0f != scale) {
        f32 scaleMtx[3][4];
        PSMTXScale(scaleMtx, scale, scale, scale);
        PSMTXConcat((void *)mtx, scaleMtx, workMtx);
        mtx = workMtx;
    }

    if (*(s32 *)(pose + 0x44) == -1) {
        s32 id = (s32)((u32)(pose - *(u8 **)(lbl_805adf58 + 0x10)) / 0x188U);
        if (*(u32 *)(pose + 4) & 2U) {
            u8 *fe = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
            u8 *b = **(u8 ***)(*(u8 **)(fe + 8) + 0xa4);
            s32 vtxCnt = *(s32 *)(b + 0xf0);
            s32 nrmCnt = *(s32 *)(b + 0xf8);
            s32 total = vtxCnt + nrmCnt;
            if (total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                __assert2(lbl_80326828 + 9, 0xf75, lbl_80326828 + 0x1b5, lbl_80326828 + 0x504,
                          total, *(s32 *)(lbl_805adf58 + 0xf0));
            } else {
                if (*(s32 *)(lbl_805adf58 + 0xf4) + total > *(s32 *)(lbl_805adf58 + 0xf0)) {
                    *(s32 *)(lbl_805adf58 + 0xf4) = 0;
                }
                *(s32 *)(lbl_805adf58 + 0xe8) = 1;
                *(u8 **)(lbl_805adf58 + 0xf8) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += vtxCnt;
                *(u8 **)(lbl_805adf58 + 0xfc) = *(u8 **)(lbl_805adf58 + 0xec) + *(s32 *)(lbl_805adf58 + 0xf4) * 0xc;
                *(s32 *)(lbl_805adf58 + 0xf4) += nrmCnt;
            }
            animPoseMain(id);
            *(s32 *)(lbl_805adf58 + 0xe8) = 0;
        } else {
            animPoseMain(id);
        }
    }

    lbl_805ae7ac = 0;
    lbl_805ae7a8 = lbl_8050a508;
    PSMTXCopy((void *)mtx, lbl_8050a508);
    *(u8 **)(lbl_805adf58 + 0x18) = pose;
    *(u8 **)(lbl_805adf58 + 0x1c) = anim;
    *(u8 **)(lbl_805adf58 + 0x20) = base;
    if (*(s32 *)(lbl_805adf58 + 0xe8) != 0) {
        u8 *fe = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        u8 *b = **(u8 ***)(*(u8 **)(fe + 8) + 0xa4);
        DCFlushRange(*(void **)(lbl_805adf58 + 0xf8), (u32)(*(s32 *)(b + 0xf0) * 0xc));
        fe = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        b = **(u8 ***)(*(u8 **)(fe + 8) + 0xa4);
        DCFlushRange(*(void **)(lbl_805adf58 + 0xfc), (u32)(*(s32 *)(b + 0xf8) * 0xc));
    } else {
        u8 *fe = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        u8 *b = **(u8 ***)(*(u8 **)(fe + 8) + 0xa4);
        DCFlushRange(*(void **)(pose + 0x54), (u32)(*(s32 *)(b + 0xf0) * 0xc));
        fe = *(u8 **)lbl_805adf58 + *(s32 *)(pose + 0x10) * 0x10;
        b = **(u8 ***)(*(u8 **)(fe + 8) + 0xa4);
        DCFlushRange(*(void **)(pose + 0x5c), (u32)(*(s32 *)(b + 0xf8) * 0xc));
    }
    GXInvalidateVtxCache();
    dispProc(-1, *(s32 *)(base + 0x144) - 1, dispArg1, dispArg2, dispArgF);
}


extern void *DEMOGetRenderModeObj(void);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
extern u32 GXGetTexBufferSize(u16 wd, u16 ht, u32 fmt, u8 mipmap, u8 max_lod);
extern void GXCopyTex(void *dest, u8 clear);
extern void GXPixModeSync(void);

void animPaperPoseDispSub(s32, void *poseArg) {
    u8 *pose = (u8 *)poseArg;
    u8 *fileEntry;
    u8 *animData;
    u8 *anim;
    f32 scale;
    f32 baseY;
    f32 mtx[3][4];
    f32 savedMtx[3][4];
    u32 savedFlag;
    u32 savedF0;
    u32 savedF4;
    u32 savedF8;
    typedef struct { u8 c[4]; } AnimColor4;
    AnimColor4 savedC1;
    AnimColor4 savedC2;
    u16 left, top, right, bottom;
    u16 w, h;

    if (!(*(u32 *)pose & 1U)) {
        return;
    }

    fileEntry = *(u8 **)lbl_805adf58 + (*(s32 *)(pose + 0x10) << 4);
    animData = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
    anim = *(u8 **)(*(u8 **)(animData + 0x1ac) + (*(s32 *)(pose + 0x14) << 6) + 0x3c);

    scale = 5.55f;
    baseY = 0.75f * (f32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6));

    sysWaitDrawSync();
    GXClearBoundingBox();
    PSMTXTrans(mtx, 0.0f,
        0.25f * -(f32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6)) - *(f32 *)(anim + 0x48) * scale,
        0.0f);

    savedFlag = *(u32 *)pose;
    *(u32 *)pose &= ~8U;
    savedC1 = *(AnimColor4 *)(pose + 0xfc);
    savedC2 = *(AnimColor4 *)(pose + 0x100);
    {
        AnimColor4 white1 = { { 0xff, 0xff, 0xff, 0xff } };
        *(AnimColor4 *)(pose + 0xfc) = white1;
    }
    savedF0 = *(u32 *)(pose + 0xf0);
    savedF4 = *(u32 *)(pose + 0xf4);
    savedF8 = *(u32 *)(pose + 0xf8);
    {
        AnimColor4 white2 = { { 0xff, 0xff, 0xff, 0xff } };
        *(AnimColor4 *)(pose + 0x100) = white2;
    }
    *(u32 *)(pose + 0xf8) = 0;

    if (*(s32 *)(pose + 0x134) != 0) {
        PSMTXCopy(pose + 0x13c, savedMtx);
        PSMTXCopy(mtx, pose + 0x13c);
    }

    _animPoseDrawMtx(pose, mtx, 2, 0.0f, scale);
    _animPoseDrawMtx(pose, mtx, 3, 0.0f, scale);

    *(u32 *)pose = savedFlag;
    *(u32 *)(pose + 0xf0) = savedF0;
    *(u32 *)(pose + 0xf4) = savedF4;
    *(AnimColor4 *)(pose + 0xfc) = savedC1;
    *(AnimColor4 *)(pose + 0x100) = savedC2;
    *(u32 *)(pose + 0xf8) = savedF8;

    if (*(s32 *)(pose + 0x134) != 0) {
        PSMTXCopy(savedMtx, pose + 0x13c);
    }

    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    if (left > right) {
        left = 0;
        top = 0;
        right = 0x10;
        bottom = 0x10;
    }

    if ((*(u32 *)pose & 2U) && (*(u32 *)pose & 4U) && *(s32 *)(gp + 0xc4) != 0) {
        s32 l = (s32)(*(f32 *)(anim + 0x44) * scale + (f32)(s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1));
        s32 r = (s32)(*(f32 *)(anim + 0x50) * scale + (f32)(s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1));
        s32 t = (s32)(baseY - scale * (*(f32 *)(anim + 0x54) - *(f32 *)(anim + 0x48)));
        s32 b = (s32)baseY;
        if (l <= (s32)left && r >= (s32)right && t <= (s32)top && b >= (s32)bottom) {
            left = (u16)l;
            right = (u16)r;
            top = (u16)t;
            bottom = (u16)b;
        }
    }

    if (left < 2) {
        left = 2;
    }
    if (top < 2) {
        top = 2;
    }
    if ((s32)right > (s32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4)) - 2) {
        right = (u16)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4) - 2);
    }
    if ((s32)bottom > (s32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6)) - 2) {
        bottom = (u16)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6) - 2);
    }

    if (*(u32 *)pose & 2U) {
        if (*(u32 *)pose & 4U) {
            s32 halfW = (s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) - (s32)left;
            s32 rightW = (s32)right - (s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1);
            s32 padX, padY;
            if (halfW < rightW) {
                halfW = rightW;
            }
            padX = (s32)(0.5f * (f32)halfW);
            padY = (s32)(0.156627f * (f32)((s32)bottom - (s32)top));
            *(s16 *)(pose + 0x12c) = (s16)((s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) - halfW - padX);
            *(s16 *)(pose + 0x12e) = (s16)((s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) + halfW + padX);
            *(s16 *)(pose + 0x130) = (s16)((s32)top - padY);
            *(s16 *)(pose + 0x132) = (s16)((s32)bottom + padY);
            *(f32 *)(pose + 0x110) = (8.0f / scale) * ((f32)(*(s16 *)(pose + 0x12e) - *(s16 *)(pose + 0x12c)) / 156.0f);
            *(f32 *)(pose + 0x114) = (8.0f / scale) * ((f32)(*(s16 *)(pose + 0x132) - *(s16 *)(pose + 0x130)) / 215.0f);
            *(f32 *)(pose + 0x118) = *(f32 *)(anim + 0x48) + (baseY - (f32)bottom) / scale;
            *(u32 *)pose &= ~4U;
        }
    } else {
        s32 halfW = (s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) - (s32)left;
        s32 rightW = (s32)right - (s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1);
        s32 padX, padY;
        if (halfW < rightW) {
            halfW = rightW;
        }
        padX = (s32)(0.5f * (f32)halfW);
        padY = (s32)(0.156627f * (f32)((s32)bottom - (s32)top));
        *(s16 *)(pose + 0x12c) = (s16)((s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) - halfW - padX);
        *(s16 *)(pose + 0x12e) = (s16)((s32)(((u32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4))) >> 1) + halfW + padX);
        *(s16 *)(pose + 0x130) = (s16)((s32)top - padY);
        *(s16 *)(pose + 0x132) = (s16)((s32)bottom + padY);
        *(f32 *)(pose + 0x110) = (8.0f / scale) * ((f32)(*(s16 *)(pose + 0x12e) - *(s16 *)(pose + 0x12c)) / 156.0f);
        *(f32 *)(pose + 0x114) = (8.0f / scale) * ((f32)(*(s16 *)(pose + 0x132) - *(s16 *)(pose + 0x130)) / 215.0f);
        *(f32 *)(pose + 0x118) = *(f32 *)(anim + 0x48) + (baseY - (f32)bottom) / scale;
    }

    left = (u16)(left - 2);
    top = (u16)(top - 2);
    right = (u16)(right + 2);
    bottom = (u16)(bottom + 2);
    left = (u16)(left - (left & 1));
    top = (u16)(top - (top & 1));
    right = (u16)(right + (right & 1));
    bottom = (u16)(bottom + (bottom & 1));

    w = (u16)(right - left);
    h = (u16)(bottom - top);

    {
        s32 dx = *(s16 *)(pose + 0x12e) - *(s16 *)(pose + 0x12c);
        s32 dy = *(s16 *)(pose + 0x132) - *(s16 *)(pose + 0x130);
        *(f32 *)(pose + 0x11c) = -((f32)left - (f32)*(s16 *)(pose + 0x12c)) / (f32)dx;
        *(f32 *)(pose + 0x120) = -((f32)top - (f32)*(s16 *)(pose + 0x130)) / (f32)dy;
        *(f32 *)(pose + 0x124) = (f32)dx / (f32)w;
        *(f32 *)(pose + 0x128) = (f32)dy / (f32)h;
    }

    GXSetTexCopySrc(left, top, w, h);
    GXSetTexCopyDst(w, h, 5, 0);
    *(void **)(pose + 0xa0) = smartAlloc(GXGetTexBufferSize(w, h, 5, 0, 0), 3);
    GXSetZMode(1, 3, 1);
    GXCopyTex(**(void ***)(pose + 0xa0), 1);
    GXPixModeSync();
    GXInitTexObj(pose + 0xa8, **(void ***)(pose + 0xa0), w, h, 5, 0, 0, 0);
    *(s32 *)(pose + 0xa4) = 0;
}


extern void memcpy_as4(void *dst, const void *src, s32 size);
extern void *memcpy(void *dst, const void *src, s32 size);
extern void *camGetPtr(s32 id);
extern f64 atan2(f64 y, f64 x);

static inline void anim_init_fast_cast(void) {
    register u32 val;
    asm {
        li val, 4
        oris val, val, 4
        mtspr 0x392, val
        li val, 5
        oris val, val, 5
        mtspr 0x393, val
        li val, 6
        oris val, val, 6
        mtspr 0x394, val
        li val, 7
        oris val, val, 7
        mtspr 0x395, val
    }
}

static inline f32 anim_s8tof32(register const s8 *p) {
    register f32 ret;
    asm {
        psq_l ret, 0(p), 1, 4
    }
    return ret;
}

typedef struct AnimKeyFrame44 {
    f32 time;
    u32 vtxStart;
    u32 vtxCount;
    u32 nrmStart;
    u32 nrmCount;
    u32 uvStart;
    u32 uvCount;
    u32 visStart;
    u32 visCount;
    u32 curveStart;
    u32 curveCount;
} AnimKeyFrame44;

typedef struct AnimVisEntry8 {
    f32 time;
    s32 val;
} AnimVisEntry8;

typedef struct AnimUvDelta12 {
    u8 skip;
    u8 flagDelta;
    u8 pad[2];
    f32 du;
    f32 dv;
} AnimUvDelta12;

typedef struct AnimUvEntry24 {
    u8 flag;
    u8 pad[3];
    f32 u;
    f32 v;
    u8 pad2[12];
} AnimUvEntry24;

#define ANIM_APPLY_DELTAS(pose, anim, kf) \
    do { \
        { \
            s8 *p = *(s8 **)((anim) + 0x2c) + (kf)->vtxStart * 4; \
            s8 *end = p + (kf)->vtxCount * 4; \
            AnimVec3 *dst = *(AnimVec3 **)((pose) + 0x50); \
            for (; p < end; p += 4) { \
                dst += (u8)p[0]; \
                { \
                    f32 dx = anim_s8tof32(&p[1]); \
                    f32 dy = anim_s8tof32(&p[2]); \
                    f32 dz = anim_s8tof32(&p[3]); \
                dst->x += 0.0625f * dx; \
                dst->y += 0.0625f * dy; \
                    dst->z += 0.0625f * dz; \
                } \
            } \
        } \
        { \
            s8 *p = *(s8 **)((anim) + 0x30) + (kf)->nrmStart * 4; \
            s8 *end = p + (kf)->nrmCount * 4; \
            AnimVec3 *dst = *(AnimVec3 **)((pose) + 0x58); \
            for (; p < end; p += 4) { \
                dst += (u8)p[0]; \
                { \
                    f32 dx = anim_s8tof32(&p[1]); \
                    f32 dy = anim_s8tof32(&p[2]); \
                    f32 dz = anim_s8tof32(&p[3]); \
                dst->x += 0.0625f * dx; \
                dst->y += 0.0625f * dy; \
                    dst->z += 0.0625f * dz; \
                } \
            } \
        } \
        { \
            u8 *p = *(u8 **)((anim) + 0x38) + (kf)->visStart * 2; \
            u8 *end = p + (kf)->visCount * 2; \
            u8 *dst = *(u8 **)((pose) + 0x60); \
            for (; p < end; p += 2) { \
                dst += p[0]; \
                *dst += p[1]; \
            } \
        } \
        { \
            s8 *p = *(s8 **)((anim) + 0x3c) + (kf)->curveStart * 4; \
            s8 *end = p + (kf)->curveCount * 4; \
            f32 *dst = *(f32 **)((pose) + 0x68); \
            for (; p < end; p += 4) { \
                dst += (u8)p[0]; \
                *dst += 0.0625f * anim_s8tof32(&p[1]); \
            } \
        } \
        { \
            AnimUvDelta12 *p = *(AnimUvDelta12 **)((anim) + 0x34) + (kf)->uvStart; \
            AnimUvDelta12 *end = p + (kf)->uvCount; \
            AnimUvEntry24 *dst = *(AnimUvEntry24 **)((pose) + 0x70); \
            for (; p < end; p++) { \
                dst += p->skip; \
                dst->flag += p->flagDelta; \
                dst->u += p->du; \
                dst->v += p->dv; \
            } \
        } \
    } while (0)

void animPoseMain(s32 id) {
    u8 *wp;
    u8 *pose;
    u8 *base;
    u8 *anim;
    AnimVec3 *outPos;
    AnimVec3 *outNrm;
    s32 isLoop;
    s32 curKey, nextKey, prevKey;
    f32 t;
    s32 vtxCount, nrmCount, visCount, curveCount, uvCount;
    AnimKeyFrame44 *keys;

    CHECK_POSE_ID(id);

    wp = lbl_805adf58;
    pose = *(u8 **)(wp + 0x10) + id * 0x188;
    base = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)wp + (*(s32 *)(pose + 0x10) << 4) + 8) + 0xa4));
    anim = *(u8 **)(*(u8 **)(base + 0x1ac) + (*(s32 *)(pose + 0x14) << 6) + 0x3c);

    anim_init_fast_cast();

    if (*(s32 *)(wp + 0xe8) != 0) {
        outPos = *(AnimVec3 **)(wp + 0xf8);
        outNrm = *(AnimVec3 **)(wp + 0xfc);
    } else {
        outPos = *(AnimVec3 **)(pose + 0x54);
        outNrm = *(AnimVec3 **)(pose + 0x5c);
    }

    if (*(s32 *)(pose + 0x98) != -1) {
        s32 parentId = *(s32 *)(pose + 0x98);
        CHECK_POSE_ID(parentId);
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + parentId * 0x188 + 4) & 2U)) {
            animPoseMain(*(s32 *)(pose + 0x98));
        }
    }

    if (anim == NULL) {
        return;
    }

    isLoop = *(s32 *)(*(u8 **)(anim + 0x24));
    if (!(*(u32 *)pose & 0x400U)) {
        u64 now = (u64)(*(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8U >> 2) / 1000U));
        *(f32 *)(pose + 0x20) = (((f32)(now - *(u64 *)(pose + 0x18)) * 60.0f) / 1000.0f) * *(f32 *)(pose + 0x4c);
    } else {
        *(f32 *)(pose + 0x20) = (((f32)(*(u64 *)(pose + 0x28) - *(u64 *)(pose + 0x18)) * 60.0f) / 1000.0f) * *(f32 *)(pose + 0x4c);
    }

    *(f32 *)(pose + 0x24) = func_800451c4(
        isLoop, (f32 *)(pose + 0x8c), *(f32 *)(pose + 0x20),
        *(f32 *)(*(u8 **)(anim + 0x24) + 4), *(f32 *)(*(u8 **)(anim + 0x24) + 8)
    );

    {
        s32 i;
        f32 localTime = *(f32 *)(pose + 0x24);
        keys = *(AnimKeyFrame44 **)(anim + 0x28);
        for (i = 0; i < *(s32 *)(anim + 8); i++) {
            if (keys[i].time > localTime) {
                break;
            }
        }
        *(s32 *)(pose + 0x30) = i - 1;
        *(s32 *)(pose + 0x34) = i;
    }
    {
        s32 i;
        f32 localTime = *(f32 *)(pose + 0x24);
        AnimVisEntry8 *vis = *(AnimVisEntry8 **)(anim + 0x40);
        for (i = 0; i < *(s32 *)(anim + 0x20); i++) {
            if (vis[i].time > localTime) {
                break;
            }
        }
        *(s32 *)(pose + 0x3c) = i - 1;
        *(s32 *)(pose + 0x40) = i;
    }

    if (!isLoop) {
        if (*(s32 *)(pose + 0x34) >= *(s32 *)(anim + 8)) {
            *(s32 *)(pose + 0x34) = *(s32 *)(pose + 0x30);
        }
        if (*(s32 *)(pose + 0x40) >= *(s32 *)(anim + 0x20)) {
            *(s32 *)(pose + 0x40) = *(s32 *)(pose + 0x3c);
        }
    }

    *(s32 *)(pose + 0x88) = (*(AnimVisEntry8 **)(anim + 0x40))[*(s32 *)(pose + 0x3c)].val;

    {
        f32 num = *(f32 *)(pose + 0x24) - (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x30)].time;
        f32 denom;
        if (isLoop) {
            if (*(s32 *)(pose + 0x34) >= *(s32 *)(anim + 8)) {
                *(s32 *)(pose + 0x34) = 0;
                denom = *(f32 *)(*(u8 **)(anim + 0x24) + 8) - (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x30)].time;
            } else {
                denom = (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x34)].time - (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x30)].time;
            }
        } else {
            denom = (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x34)].time - (*(AnimKeyFrame44 **)(anim + 0x28))[*(s32 *)(pose + 0x30)].time;
        }
        if (0.0f == denom) {
            *(f32 *)(pose + 0x38) = 0.0f;
        } else {
            *(f32 *)(pose + 0x38) = num / denom;
        }
    }

    curKey = *(s32 *)(pose + 0x30);
    prevKey = *(s32 *)(pose + 0x44);
    nextKey = *(s32 *)(pose + 0x34);
    t = *(f32 *)(pose + 0x38);
    vtxCount = *(s32 *)(base + 0xf0);
    nrmCount = *(s32 *)(base + 0xf8);
    visCount = *(s32 *)(base + 0x13c);
    curveCount = *(s32 *)(base + 0x140);
    uvCount = *(s32 *)(base + 0x12c);

    if (prevKey != curKey && (prevKey == -1 || prevKey > curKey)) {
        AnimKeyFrame44 *kf = *(AnimKeyFrame44 **)(anim + 0x28);
        AnimKeyFrame44 *kfEnd = kf + curKey + 1;
        if (vtxCount != 0) {
            memcpy_as4(*(void **)(pose + 0x50), *(void **)(base + 0x154), vtxCount * 0xc);
        }
        if (nrmCount != 0) {
            memcpy_as4(*(void **)(pose + 0x58), *(void **)(base + 0x15c), nrmCount * 0xc);
        }
        if (visCount != 0) {
            memcpy(*(void **)(pose + 0x60), *(void **)(base + 0x1a0), visCount);
        }
        if (curveCount != 0) {
            memcpy_as4(*(void **)(pose + 0x68), *(void **)(base + 0x1a4), curveCount * 4);
        }
        if (uvCount != 0) {
            memcpy_as4(*(void **)(pose + 0x70), *(void **)(base + 0x190), uvCount * 0x18);
        }
        if (*(s32 *)(pose + 0x44) == -1) {
            *(s32 *)(pose + 0x44) = 0;
        }
        for (; kf < kfEnd; kf++) {
            ANIM_APPLY_DELTAS(pose, anim, kf);
        }
    } else if (prevKey != curKey && prevKey < curKey) {
        AnimKeyFrame44 *kf = &(*(AnimKeyFrame44 **)(anim + 0x28))[prevKey + 1];
        AnimKeyFrame44 *kfEnd = &(*(AnimKeyFrame44 **)(anim + 0x28))[curKey + 1];
        for (; kf < kfEnd; kf++) {
            ANIM_APPLY_DELTAS(pose, anim, kf);
        }
    } else if (prevKey == curKey) {
        if (*(f32 *)(pose + 0x48) > t) {
            *(f32 *)(pose + 0x48) = 0.0f;
        }
    }

    if (curKey == nextKey) {
        if (vtxCount != 0) {
            memcpy_as4(outPos, *(void **)(pose + 0x50), vtxCount * 0xc);
        }
        if (nrmCount != 0) {
            memcpy_as4(outNrm, *(void **)(pose + 0x58), nrmCount * 0xc);
        }
        if (curveCount != 0) {
            memcpy_as4(*(void **)(pose + 0x6c), *(void **)(pose + 0x68), curveCount * 4);
        }
    } else if (curKey < nextKey) {
        AnimKeyFrame44 *nkf = *(AnimKeyFrame44 **)(anim + 0x28) + nextKey;
        f32 scaleT = 0.0625f * t;
        {
            s8 *p = *(s8 **)(anim + 0x2c) + nkf->vtxStart * 4;
            s8 *end = p + nkf->vtxCount * 4;
            if (vtxCount != 0) {
                memcpy_as4(outPos, *(void **)(pose + 0x50), vtxCount * 0xc);
            }
            for (; p < end; p += 4) {
                outPos += (u8)p[0];
                {
                    f32 dx = anim_s8tof32(&p[1]);
                    f32 dy = anim_s8tof32(&p[2]);
                    f32 dz = anim_s8tof32(&p[3]);
                    outPos->x += dx * scaleT;
                    outPos->y += dy * scaleT;
                    outPos->z += dz * scaleT;
                }
            }
        }
        {
            s8 *p = *(s8 **)(anim + 0x30) + nkf->nrmStart * 4;
            s8 *end = p + nkf->nrmCount * 4;
            if (nrmCount != 0) {
                memcpy_as4(outNrm, *(void **)(pose + 0x58), nrmCount * 0xc);
            }
            for (; p < end; p += 4) {
                outNrm += (u8)p[0];
                {
                    f32 dx = anim_s8tof32(&p[1]);
                    f32 dy = anim_s8tof32(&p[2]);
                    f32 dz = anim_s8tof32(&p[3]);
                    outNrm->x += dx * scaleT;
                    outNrm->y += dy * scaleT;
                    outNrm->z += dz * scaleT;
                }
            }
        }
        {
            f32 dt = (*(AnimKeyFrame44 **)(anim + 0x28))[nextKey].time - (*(AnimKeyFrame44 **)(anim + 0x28))[curKey].time;
            s8 *p = *(s8 **)(anim + 0x3c) + nkf->curveStart * 4;
            s8 *end = p + nkf->curveCount * 4;
            f32 *dst = *(f32 **)(pose + 0x6c);
            if (curveCount != 0) {
                memcpy_as4(dst, *(void **)(pose + 0x68), curveCount * 4);
            }
            for (; p < end; p += 4) {
                s8 a1 = p[3];
                dst += (u8)p[0];
                if (a1 < 0x59 && a1 > -0x59) {
                    f32 t2 = t * t;
                    f32 t3 = t * t2;
                    f32 dv = 0.0625f * anim_s8tof32(&p[1]);
                    f32 tan1 = lbl_8050a130[a1 + 0x59];
                    f32 tan0 = lbl_8050a130[p[2] + 0x59];
                    f32 h01 = -2.0f * t3 + 3.0f * t2;
                    f32 h10 = t + (t3 - 2.0f * t2);
                    f32 h11 = t3 - t2;
                    *dst += h11 * (dt * tan1) + (h01 * dv + h10 * (dt * tan0));
                }
            }
        }
    }

    *(s32 *)(pose + 0x44) = curKey;
    *(f32 *)(pose + 0x48) = t;

    if (*(u32 *)pose & 8U) {
        u8 *cam = (u8 *)camGetPtr(5);
        f32 ang = 57.29579162597656f * (f32)atan2(-(*(f32 *)(cam + 0x168) - *(f32 *)(cam + 0x15c)), -(*(f32 *)(cam + 0x170) - *(f32 *)(cam + 0x164)));
        while (ang < -360.0f) {
            ang += 360.0f;
        }
        while (ang >= 360.0f) {
            ang -= 360.0f;
        }
        if (ang < 0.0f) {
            ang += 360.0f;
        }
        ang -= *(f32 *)(pose + 0x7c);
        while (ang < -360.0f) {
            ang += 360.0f;
        }
        while (ang >= 360.0f) {
            ang -= 360.0f;
        }
        if ((ang > 90.0f && ang <= 270.0f) || (ang < -90.0f && ang >= -270.0f)) {
            *(f32 *)(pose + 0x80) = -1.0f;
        } else {
            *(f32 *)(pose + 0x80) = 1.0f;
        }
    }
}


typedef struct {
    s32 texId;
    s32 wrapFlags;
} AnimTexBind;

typedef f32 Mtx34[3][4];

typedef struct {
    u8 frameOfs;
    u8 pad[3];
    f32 transX;
    f32 transY;
    f32 scaleX;
    f32 scaleY;
    f32 rotZ;
} AnimTexAnim;

void animSetMaterial_Texture(s32 count, void *texIdxArg, void *texBindArg, void *texAnimArg, void *maxTexArg, void *tplTableArg, void *tplGroupArg) {
    s32 *texIdxArr = (s32 *)texIdxArg;
    AnimTexBind *texBindArr = (AnimTexBind *)texBindArg;
    AnimTexAnim *texAnimArr = (AnimTexAnim *)texAnimArg;
    s32 maxTex = (s32)maxTexArg;
    u8 *tplTable = (u8 *)tplTableArg;
    u8 *tplGroup = (u8 *)tplGroupArg;
    u8 tlutObj[0x10];
    u8 texObj[0x20];
    Mtx34 mRot, mTrans, mScale, mTmp;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 idx = *(s32 *)((u8 *)texIdxArr + ((count - i) - 1) * 4);
        s32 texId = texBindArr[idx].texId + texAnimArr[idx].frameOfs;
        s32 wrapFlags;
        u8 *tplEnt;
        s32 tplType;
        s32 tplId;
        u8 **desc;

        if (texId < 0 || texId >= maxTex) {
            u8 *wp = lbl_805adf58;
            u8 *curPose = *(u8 **)(wp + 0x18);
            u8 *ag = *(u8 **)wp + *(s32 *)(curPose + 0x10) * 0x10;
            u8 *animData = **(u8 ***)(*(u8 **)(ag + 8) + 0xa4);
            texId = 0;
            printf(lbl_80326828 + 0x3df, animData + 4, *(u8 **)(animData + 0x1ac) + *(s32 *)(curPose + 0x14) * 0x40);
        }

        wrapFlags = texBindArr[idx].wrapFlags;
        tplEnt = tplTable + texId * 0x40;
        tplType = *(s32 *)(tplEnt + 8);
        tplId = *(s32 *)(tplEnt + 4);

        if (tplType == 1 || tplType == 2) {
            continue;
        }

        {
            u32 pflag = *(u32 *)(*(u8 **)(lbl_805adf58 + 0x18));
            if (pflag & 0x7000U) {
                s32 ofs = 0;
                if (pflag & 0x1000U) {
                    ofs = 1;
                } else if (pflag & 0x2000U) {
                    ofs = 2;
                } else if (pflag & 0x4000U) {
                    ofs = 3;
                }
                if (tplType >= 10) {
                    s32 k;
                    u8 *p = tplTable;
                    for (k = 0; k < maxTex; k++, p += 0x40) {
                        if (*(s32 *)(p + 8) == *(s32 *)(tplEnt + 8) + ofs) {
                            break;
                        }
                    }
                    if (k < maxTex) {
                        tplId = *(s32 *)(tplTable + k * 0x40 + 4);
                    }
                }
            }
        }

        desc = (u8 **)TPLGet(**(void ***)(*(u8 **)(tplGroup + 8) + 0xa4), tplId);
        if (desc[1] != NULL) {
            u8 *hdr;
            u8 *clut;
            u32 wrapS, wrapT;
            u8 mipmap;
            desc = (u8 **)TPLGet(**(void ***)(*(u8 **)(tplGroup + 8) + 0xa4), tplId);
            hdr = desc[0];
            wrapS = *(u32 *)(hdr + 0xc);
            wrapT = *(u32 *)(hdr + 0x10);
            if (wrapFlags >= 0) {
                wrapS = (wrapFlags & 4) ? 2U : (u32)(wrapFlags & 1);
                wrapT = (wrapFlags & 8) ? 2U : (u32)((wrapFlags >> 1) & 1);
            }
            mipmap = (u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0);
            clut = desc[1];
            GXInitTlutObj(tlutObj, *(void **)(clut + 8), *(u32 *)(clut + 4), *(u16 *)clut);
            hdr = desc[0];
            GXInitTexObjCI(texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, mipmap, 0);
            hdr = desc[0];
            GXInitTexObjLOD(texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
            GXLoadTlut(tlutObj, 0);
            GXLoadTexObj(texObj, i);
        } else {
            u8 *hdr;
            u32 wrapS, wrapT;
            desc = (u8 **)TPLGet(**(void ***)(*(u8 **)(tplGroup + 8) + 0xa4), tplId);
            hdr = desc[0];
            wrapS = *(u32 *)(hdr + 0xc);
            wrapT = *(u32 *)(hdr + 0x10);
            if (wrapFlags >= 0) {
                wrapS = (wrapFlags & 4) ? 2U : (u32)(wrapFlags & 1);
                wrapT = (wrapFlags & 8) ? 2U : (u32)((wrapFlags >> 1) & 1);
            }
            GXInitTexObj(texObj, *(void **)(hdr + 8), *(u16 *)(hdr + 2), *(u16 *)hdr, *(u32 *)(hdr + 4), wrapS, wrapT, (u8)((*(u8 *)(hdr + 0x21) != *(u8 *)(hdr + 0x22)) ? 1 : 0));
            hdr = desc[0];
            GXInitTexObjLOD(texObj, *(u32 *)(hdr + 0x14), *(u32 *)(hdr + 0x18), (f32)*(u8 *)(hdr + 0x21), (f32)*(u8 *)(hdr + 0x22), *(f32 *)(hdr + 0x1c), 0, *(u8 *)(hdr + 0x20), 0);
            if (*(u32 *)(*(u8 **)(lbl_805adf58 + 0x18)) & 0x200U) {
                GXInitTexObjFilter(texObj, 0, 0);
            }
            GXLoadTexObj(texObj, i);
        }
    }

    for (i = 0; i < count; i++) {
        u32 mask = 0;
        AnimTexAnim *ta = &texAnimArr[texIdxArr[count - i - 1]];
        f32 rotZ = ta->rotZ;
        f32 sx = ta->scaleX;
        f32 sy = ta->scaleY;
        f32 tx = ta->transX;
        f32 ty = ta->transY;
        Mtx34 *mtxPtr;
        u32 mtxId;

        if (rotZ != 0.0f) {
            mask |= 1U;
            PSMTXTrans(mTmp, 0.5f, 0.5f, 0.0f);
            PSMTXRotRad(mRot, 'z', 0.017453292f * -rotZ);
            PSMTXConcat(mTmp, mRot, mTrans);
            PSMTXTrans(mTmp, -0.5f, -0.5f, 0.0f);
            PSMTXConcat(mTrans, mTmp, mRot);
        }
        if (tx != 0.0f || ty != 0.0f || sy != 0.0f) {
            mask |= 2U;
            PSMTXTrans(mTrans, tx, (1.0f - ty) - sy, 0.0f);
        }
        if (sx != 1.0f || sy != 1.0f) {
            mask |= 4U;
            PSMTXScale(mScale, sx, sy, 1.0f);
        }

        switch (mask) {
            case 0:
                GXSetTexCoordGen2(i, 1, i + 4, 0x3c, 0, 0x7d);
                continue;
            case 1:
                mtxPtr = &mRot;
                break;
            case 2:
                mtxPtr = &mTrans;
                break;
            case 3:
                PSMTXConcat(mRot, mTrans, mTmp);
                mtxPtr = &mTmp;
                break;
            case 4:
                mtxPtr = &mScale;
                break;
            case 5:
                PSMTXConcat(mRot, mScale, mTmp);
                mtxPtr = &mTmp;
                break;
            case 6:
                PSMTXConcat(mTrans, mScale, mTmp);
                mtxPtr = &mTmp;
                break;
            case 7:
                PSMTXConcat(mRot, mTrans, mTmp);
                PSMTXConcat(mTmp, mScale, mTrans);
                mtxPtr = &mTrans;
                break;
        }

        mtxId = (u32)(i * 4 - i + 0x1e);
        GXSetTexCoordGen2(i, 1, i + 4, mtxId, 0, 0x7d);
        GXLoadTexMtxImm(*mtxPtr, mtxId, 1);
    }
}

extern void __assert(const char *file, s32 line, const char *cond);
extern u32 lbl_805ae7b0;

typedef struct {
    u32 u00, u04, u08, u0c;
    s32 u10, u14;
    s64 u18;
    f32 u20, u24;
    s64 u28;
    u32 u30, u34;
    f32 u38;
    u32 u3c, u40;
    s32 u44;
    f32 u48, u4c;
    u32 u50[8];
    u32 u70, u74;
    f32 u78, u7c, u80, u84;
    s32 u88;
    f32 u8c;
    s64 u90;
    u32 u98, u9c, ua0, ua4;
    u32 ua8[16];
    u32 ue8, uec, uf0, uf4, uf8;
    u8 ufc, ufd, ufe, uff;
    u8 u100, u101, u102, u103;
    u8 u104, u105, u106, u107;
    u32 u108, u10c;
    f32 u110, u114, u118, u11c, u120, u124, u128;
    s16 u12c, u12e, u130, u132;
    u32 u134, u138, u13c, u140;
    u32 u144[16];
} AnimPoseCopy;

void animPoseDisp_MakeExtTexture(const char *name, const char *animName, void *texObj,
    void **outSmartBuf, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom,
    f32 time, f32 scale);

void animPoseDisp_MakeExtTexture(const char *name, const char *animName, void *texObj,
    void **outSmartBuf, s32 *outLeft, s32 *outTop, s32 *outRight, s32 *outBottom,
    f32 time, f32 scale) {
    s32 id;
    u8 *pose;
    s32 ofs;
    u8 *wp = lbl_805adf58;
    s32 type = (*(s32 *)(gp + 0xc4) != 0) ? 1 : 0;
    AnimPoseCopy savedPose;
    f32 centerX, baseY;
    f32 mtx[3][4];
    u32 savedFlag, savedF0, savedF4;
    typedef struct { u8 c[4]; } AnimColor4Ext;
    AnimColor4Ext savedC1, savedC2;
    u16 left, top, right, bottom;
    u16 w, h;

    s32 poseNum = *(s32 *)(wp + 0x14);
    for (id = 0; id < poseNum; id++) {
        u8 *p = *(u8 **)(wp + 0x10) + id * 0x188;
        if ((*(u32 *)p & 1U) && *(s32 *)(p + 0xc) == type) {
            u8 *fileEntry = *(u8 **)wp + (*(s32 *)(p + 0x10) << 4);
            u8 *base = **(u8 ***)(*(u8 **)(fileEntry + 8) + 0xa4);
            if (strcmp((const char *)(base + 4), name) == 0) {
                break;
            }
        }
    }
    if (id == *(s32 *)(wp + 0x14)) {
        id = -1;
    }
    if (id < 0) {
        __assert(lbl_80326828 + 0x9, 0x1369, lbl_80326828 + 0x1b5);
        return;
    }

    if (!(((id) >= 0 && (id) < *(s32 *)(wp + 0x14)) ? 1 : 0)) {
        __assert2(lbl_80326828 + 0x9, 0x333, lbl_80326828 + 0x23a, lbl_80326828 + 0x25c,
            (id), *(s32 *)(wp + 0x14));
    }
    ofs = id * 0x188;
    if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + ofs) & 1U)) {
        __assert2(lbl_80326828 + 0x9, 0x336, lbl_80326828 + 0x27d, lbl_80326828 + 0x2af,
            (id));
    }
    pose = *(u8 **)(lbl_805adf58 + 0x10) + ofs;
    savedPose = *(AnimPoseCopy *)pose;
    *(s32 *)(pose + 0x98) = -1;

    {
        u8 *p2;
        s32 animIdx;
        if (!(((id) >= 0 && (id) < *(s32 *)(lbl_805adf58 + 0x14)) ? 1 : 0)) {
            __assert2(lbl_80326828 + 0x9, 0x333, lbl_80326828 + 0x23a, lbl_80326828 + 0x25c,
                (id), *(s32 *)(lbl_805adf58 + 0x14));
        }
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + ofs) & 1U)) {
            __assert2(lbl_80326828 + 0x9, 0x336, lbl_80326828 + 0x27d, lbl_80326828 + 0x2af,
                (id));
        }
        p2 = *(u8 **)(lbl_805adf58 + 0x10) + ofs;
        animIdx = func_80042ec8(*(s32 *)(p2 + 0x10), (s32)animName);
        if (animIdx != *(s32 *)(p2 + 0x14)) {
            *(s32 *)(p2 + 0x14) = animIdx;
            if (*(s32 *)(p2 + 0x98) != -1 && (*(u32 *)p2 & 2U)) {
                *(u32 *)p2 |= 4U;
            }
            *(s64 *)(p2 + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U);
            *(s32 *)(p2 + 0x44) = -1;
            *(f32 *)(p2 + 0x48) = 0.0f;
            *(s32 *)(p2 + 0x88) = 0;
            *(f32 *)(p2 + 0x8c) = 0.0f;
        }
    }
    *(s64 *)(pose + 0x18) = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U);
    *(s32 *)(pose + 0x44) = -1;
    *(f32 *)(pose + 0x48) = 0.0f;
    *(s32 *)(pose + 0x88) = 0;
    *(f32 *)(pose + 0x8c) = 0.0f;

    {
        u8 *wp2;
        u8 *p2;
        s64 t;
        s32 effId;
        if (!(((id) >= 0 && (id) < *(s32 *)(lbl_805adf58 + 0x14)) ? 1 : 0)) {
            __assert2(lbl_80326828 + 0x9, 0x333, lbl_80326828 + 0x23a, lbl_80326828 + 0x25c,
                (id), *(s32 *)(lbl_805adf58 + 0x14));
        }
        if (!(*(u32 *)(*(u8 **)(lbl_805adf58 + 0x10) + ofs) & 1U)) {
            __assert2(lbl_80326828 + 0x9, 0x336, lbl_80326828 + 0x27d, lbl_80326828 + 0x2af,
                (id));
        }
        wp2 = lbl_805adf58;
        p2 = *(u8 **)(wp2 + 0x10) + ofs;
        t = *(s64 *)(gp + 0xf8) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U) - (s64)(u64)(16.666666f * time);
        *(s64 *)(p2 + 0x18) = t;
        *(s64 *)(p2 + 0x90) = t;
        effId = *(s32 *)(p2 + 0x98);
        if (effId != -1) {
            u8 *effPose;
            CHECK_POSE_ID(effId);
            effPose = *(u8 **)(lbl_805adf58 + 0x10) + effId * 0x188;
            if (!(*(u32 *)(effPose + 4) & 2U)) {
                *(s64 *)(effPose + 0x18) = *(s64 *)(p2 + 0x18);
            }
        }
    }
    animPoseMain(id);

    centerX = 0.5f * (f32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4));
    baseY = 0.75f * (f32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6));

    sysWaitDrawSync();
    GXClearBoundingBox();
    PSMTXTrans(mtx, 0.0f, 0.25f * -(f32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6)), 0.0f);

    savedFlag = *(u32 *)pose;
    savedC1 = *(AnimColor4Ext *)(pose + 0xfc);
    savedC2 = *(AnimColor4Ext *)(pose + 0x100);
    savedF0 = *(u32 *)(pose + 0xf0);
    savedF4 = *(u32 *)(pose + 0xf4);
    *(u32 *)pose &= ~8U;
    *(u32 *)(pose + 0xf0) = 0;
    *(u32 *)(pose + 0xf4) = 0;
    {
        AnimColor4Ext c1 = { { 0xff, 0xff, 0xff, 0xff } };
        *(AnimColor4Ext *)(pose + 0xfc) = c1;
    }
    {
        AnimColor4Ext c2 = { { 0xff, 0xff, 0xff, 0x00 } };
        *(AnimColor4Ext *)(pose + 0x100) = c2;
    }

    _animPoseDrawMtx(pose, mtx, 1, 0.0f, scale);
    _animPoseDrawMtx(pose, mtx, 2, 0.0f, scale);
    _animPoseDrawMtx(pose, mtx, 3, 0.0f, scale);

    *(AnimColor4Ext *)(pose + 0xfc) = savedC1;
    *(AnimColor4Ext *)(pose + 0x100) = savedC2;
    *(u32 *)pose = savedFlag;
    *(u32 *)(pose + 0xf0) = savedF0;
    *(u32 *)(pose + 0xf4) = savedF4;

    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    if (left > right) {
        left = 0;
        top = 0;
        right = 0x10;
        bottom = 0x10;
    }
    if (left < 2) {
        left = 2;
    }
    if (top < 2) {
        top = 2;
    }
    if ((s32)right > (s32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4)) - 2) {
        right = (u16)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 4) - 2);
    }
    if ((s32)top > (s32)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6)) - 2) {
        top = (u16)(*(u16 *)((u8 *)DEMOGetRenderModeObj() + 6) - 2);
    }

    left -= left & 1;
    top -= top & 1;
    right += right & 1;
    bottom += bottom & 1;
    w = (u16)(right - left);
    h = (u16)(bottom - top);

    GXSetTexCopySrc(left, top, w, h);
    GXSetTexCopyDst(w, h, 5, 0);
    lbl_805ae7b0 += GXGetTexBufferSize(w, h, 5, 0, 0);
    *outSmartBuf = smartAlloc(GXGetTexBufferSize(w, h, 5, 0, 0), 1);
    GXCopyTex(**(void ***)outSmartBuf, 1);
    GXPixModeSync();
    GXInitTexObj(texObj, **(void ***)outSmartBuf, w, h, 5, 0, 0, 0);

    *outLeft = (s32)left - (s32)centerX;
    *outTop = (s32)top - (s32)baseY;
    *outRight = (s32)right - (s32)centerX;
    *outBottom = (s32)bottom - (s32)baseY;

    *(AnimPoseCopy *)pose = savedPose;
}

#ifdef __cplusplus
}
#endif
