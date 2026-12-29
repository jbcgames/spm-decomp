#define GXReadBoundingBox _orig_GXReadBoundingBox
#define QUATMtx _orig_QUATMtx
#define QUATSlerp _orig_QUATSlerp
#define PSVECScale _orig_PSVECScale
#define PSVECNormalize _orig_PSVECNormalize
#define PSVecMag _orig_PSVecMag
#define PSVECDistance _orig_PSVECDistance
#define PSMTXMultVec _orig_PSMTXMultVec
#define C_MTXLookAt _orig_C_MTXLookAt
#define C_MTXPerspective _orig_C_MTXPerspective
#define C_MTXOrtho _orig_C_MTXOrtho
#define PSVECDotProduct _orig_PSVECDotProduct
#define PSVECAdd _orig_PSVECAdd
#define PSVECSubtract _orig_PSVECSubtract
#define PSMTX44MultVec _orig_PSMTX44MultVec
#define PSMTXScale _orig_PSMTXScale
#define PSMTXConcat _orig_PSMTXConcat
#define PSMTXRotAxisRad _orig_PSMTXRotAxisRad
#define PSMTXTrans _orig_PSMTXTrans
#define PSMTXCopy _orig_PSMTXCopy
#define GXSetTevColorOp _orig_GXSetTevColorOp
#define GXSetTevAlphaOp _orig_GXSetTevAlphaOp
#define GXSetTevColorIn _orig_GXSetTevColorIn
#define GXSetTevAlphaIn _orig_GXSetTevAlphaIn
#define GXSetLineWidth _orig_GXSetLineWidth
#define GXSetChanCtrl _orig_GXSetChanCtrl
#define PSMTXRotRad _orig_PSMTXRotRad
#define PSMTXQuat _orig_PSMTXQuat
#define GXSetZScaleOffset _orig_GXSetZScaleOffset
#define PSMTXInverse _orig_PSMTXInverse
#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <wii/mtx.h>
#undef GXReadBoundingBox
#undef QUATMtx
#undef QUATSlerp
#undef PSVECScale
#undef PSVECNormalize
#undef PSVecMag
#undef PSVECDistance
#undef PSMTXMultVec
#undef C_MTXLookAt
#undef C_MTXPerspective
#undef C_MTXOrtho
#undef PSVECDotProduct
#undef PSVECAdd
#undef PSVECSubtract
#undef PSMTX44MultVec
#undef PSMTXScale
#undef PSMTXConcat
#undef PSMTXRotAxisRad
#undef PSMTXTrans
#undef PSMTXCopy
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetLineWidth
#undef GXSetChanCtrl
#undef PSMTXRotRad
#undef PSMTXQuat
#undef GXSetZScaleOffset
#undef PSMTXInverse

#ifdef __cplusplus
extern "C" {
extern const char lbl_803355d0[];
extern f32 reviseAngle(f32 a);
#endif

typedef struct StatusEntry {
    u32 flags;
    u32 type;
    u32 unk_08;
    void * data;
    void * unk_10;
    void * unk_14;
    void (*mainFunc)(struct StatusEntry *);
    void * unk_1c;
    struct StatusEntry * next;
} StatusEntry;

extern void * marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 marioGameGetSpeedScale(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern void sincosf(f32 deg, f32 * s, f32 * c);
extern f64 sin(f64 x);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 *, u16 *, u16 *, u16 *);
extern void PSMTX44MultVec(void *, Vec3 *, Vec3 *);
extern void PSMTXScale(void *, f32, f32, f32);
extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXRotAxisRad(void *, void *, f32);
extern void PSMTXTrans(void *, f32, f32, f32);
extern void PSMTXCopy(void *, void *);
extern void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern void GXSetLineWidth(s32, s32);
extern void GXSetChanCtrl(s32, s32, s32, s32, u32, s32, s32);
extern void PSMTXRotRad(void *, s8, f32);
extern void PSMTXQuat(void *, void *);
extern void GXSetZScaleOffset(f32, f32);
extern u32 PSMTXInverse(void *, void *);
extern void PSVECSubtract(const void *, const void *, void *);
extern f32 PSVECDotProduct(const void *, const void *);
extern void PSVECScale(const void *, void *, f32);
extern void PSVECAdd(const void *, const void *, void *);
extern f32 PSVecMag(const void *);
extern void PSVECNormalize(const void *, void *);
extern f32 PSVECDistance(const void *, const void *);
extern void PSMTXMultVec(const Mtx34, const Vec3 *, Vec3 *);
extern void C_MTXLookAt(Mtx34, const Vec3 *, const Vec3 *, const Vec3 *);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void QUATMtx(void *, const void *);
extern void QUATSlerp(const void *, const void *, void *, f32);
extern void * gp;
extern u32 hitGetAttr(void *);
extern void spmarioSystemLevel(s32);
extern void marioChgMot(s32);
extern void marioDropCatch(void);
extern void marioEffectFlagOff(s32);
extern void sysWaitDrawSync(void);
extern s32 irand(s32);
extern void spsndSFXOff(s32);
extern s32 spsndSFXOn_3D(const char *, void *);
extern void * lbl_805ae06c;
extern void * lbl_805ae070;
extern void * lbl_805ae078;
extern void * lbl_805ae07c;
extern void * lbl_805ae090;
extern const char * lbl_80427968[];

extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void * param, f32 order);

void func_8015991c(s32, void *);
extern void func_8016c7f8(void);
extern void func_80130d64(s32, s32);
extern s32 func_80166c54(s32);
extern void * func_80130e80(s32);
extern void * func_800a8118(void);
extern void * func_800a82c0(s32);
extern void * func_800c59c8(s32, f32, f32, f32);
extern void * func_800af9d8(s32);
extern void func_800afad4(void *);
extern void func_8007dc24(void);
extern void func_8007dd50(void);
extern void * camGetPtr(s32);
extern bool func_8003521c(void *);
extern void func_800353c4(void *);
extern void func_800698ac(void *);
extern void func_801522f4(void);
extern f32 func_80131b0c(void);
extern f32 func_80131c5c(void);
extern void effSoftDelete(void *);
extern void func_800a8760(void *, void *);
extern s32 offscreenNameToId(const char *);
extern void * fairyItemIdToPtr(s32);
extern void * func_80068254(void *);
extern void func_801581a4(s32, void *);
extern void offscreenAddBoundingBox(s32, u16, u16, u16, u16);
extern void animPoseRelease(s32);
extern void fairyEnterRunMode(void *, s32);
extern void func_8004f5c8(void *);
extern void func_8008f2a4(void *);
extern void func_8002d8a8(void *);
extern void func_801c37e4(void *);
extern void func_80074f80(void *);
extern void func_80063374(void *);
extern void func_8004f5f0(void *);
extern void func_8008f324(void *);
extern void func_8002d914(void *);
extern void func_801c3848(void *);
extern void func_80074fe8(void *);
extern void func_8006339c(void *);
extern void func_80058840(f32);
extern void animPoseSetLocalTimeRate(s32, f32);
extern f32 func_80150688(f32);
extern void func_80144e44(void *, f32, f32, f32, f32, f32);
extern s32 pouchCheckPixlSelected(s32);
extern void * effNameToPtr(const char *);
extern void func_8012caec(void);

/* Forward prototypes */
void func_80154c80(void);
void func_80154c84(void);
void func_80158644(void);
void func_80161b74(void);
s32 func_8016c0ac(void);
void func_80164028(u16 * p);
void func_80164038(u16 * p);
void func_80162014(u8 * p);
void func_801599f8(void);
u32 func_80158930(void);
u32 func_8016a76c(void);
void func_801571bc(void);
void func_80157420(void);
void func_80157ff0(void);
void func_8016ccc0(void);
s32 func_80157cac(EvtEntry * entry, bool firstRun);
void func_80160914(f32 v);
void func_801669ac(void);
void func_80167298(void);
s32 func_80160010(void * a, void * b);
void func_801644d8(u8 * p);
f32 func_8015ea78(s32 lv);
void func_8016c608(void);
s32 func_80166968(void);
f32 func_8015eab8(s32 lv);
f32 func_8015eb00(s32 lv);
void func_80163fe0(u8 * p);
void * func_80164320(void);
f32 func_8016c648(void);
void func_80157ab4(StatusEntry * st);
s32 func_8016bba4(void);
void func_801576b4(StatusEntry * st);
s32 func_80166ae0(void);
s32 func_801672cc(void);
s32 func_80164514(void);
void func_80156660(StatusEntry * st);
void func_80156894(StatusEntry * st);
void func_80156ac8(StatusEntry * st);
void func_80156cfc(StatusEntry * st);
void func_80156f30(StatusEntry * st);
void func_80158c3c(StatusEntry * st);
void func_80158e70(StatusEntry * st);
void * func_8015ea1c(void);
s32 func_80167320(void);
void func_80154c88(void);
s32 func_8015715c(StatusEntry * st, s32 ev);
s32 func_801573c0(StatusEntry * st, s32 ev);
s32 func_80157bec(EvtEntry * entry, bool firstRun);
s32 func_80157c4c(EvtEntry * entry, bool firstRun);
void func_80157b04(f32 v);
void func_80159070(StatusEntry * st);
s32 func_80166904(void);
f32 func_80166a7c(void);
void func_8015bd1c(void);
void func_8015eff4(void);
void func_8015fe74(u8 * p);
s32 func_80165240(void * a, u32 b);
s32 func_8016a794(void);
f32 func_80158814(void);
void func_801589f0(u32 v);
void func_8015af7c(void);
s32 func_8016bb24(void);
s32 func_80157630(StatusEntry * st, s32 ev);
void func_80157708(void * arg);
s32 func_80157a30(StatusEntry * st, s32 ev);
s32 func_80157b68(EvtEntry * entry, bool firstRun);
s32 func_8016c774(void * a, u32 b);
void * func_8015ae08(u32 * outCount);
s32 func_801565d0(StatusEntry * st, s32 ev);
s32 func_80156804(StatusEntry * st, s32 ev);
s32 func_80156a38(StatusEntry * st, s32 ev);
s32 func_80156c6c(StatusEntry * st, s32 ev);
s32 func_80156ea0(StatusEntry * st, s32 ev);
void func_80158648(s32 camId, StatusEntry * st);
s32 func_8016a448(void);
s32 func_801562a8(void);
s32 func_80158958(void);
s32 func_80158fd4(StatusEntry * st, s32 ev);
f32 func_801669e0(void);
void func_8015f064(void);
void func_8016d298(u8 * mp);
void func_80163ea0(u8 * p);
s32 func_8015e4f0(StatusEntry * st, s32 ev);
s32 func_801636d4(u8 * p, s32 flag);
s32 func_80158b84(StatusEntry * st, s32 ev);
s32 func_80158db8(StatusEntry * st, s32 ev);
void func_80160f70(void * name, s32 enable);
void func_80161700(u8 * mp);
void func_8015affc(f32 x, f32 y, f32 z);
s32 func_80157f2c(StatusEntry * st, s32 ev);
void func_8015edf8(u32 id, f32 x, f32 y, f32 z);

static StatusEntry * findStatus(u32 type) {
    StatusEntry * p = *(StatusEntry **)((u8 *)marioGetPtr() + 0x1300);
    while (p != NULL) {
        if (p->type == type) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

void func_80154c80(void) {}
void func_80154c84(void) {}
#pragma dont_inline on
void func_80158644(void) {}
#pragma dont_inline off
void func_80161b74(void) {}
s32 func_8016c0ac(void) { return 1; }

void func_80164028(u16 * p) {
    *p = (u16)(*p & ~0x400);
}

void func_80164038(u16 * p) {
    *p |= 0x400;
}

void func_80162014(u8 * p) {
    if (!(*(u32 *)(p + 0xc) & 1)) {
        *(u32 *)(p + 0x368) = 0;
    }
}

void func_801599f8(void) {
    dispEntry(5, 7, func_8015991c, NULL, 0.0f);
}

u32 func_80158930(void) {
    return (*(u32 *)((u8 *)marioGetPtr() + 0x10) >> 9) & 1;
}

u32 func_8016a76c(void) {
    return (*(u32 *)((u8 *)marioGetPtr() + 4) >> 14) & 1;
}

void func_801571bc(void) {
    *(u32 *)((u8 *)marioGetPtr() + 0x10) |= 0x20;
}

void func_80157420(void) {
    *(u32 *)((u8 *)marioGetPtr() + 0x10) |= 0x40;
}

void func_80157ff0(void) {
    *(u32 *)((u8 *)marioGetPtr() + 0x10) |= 0x200;
}

void func_8016ccc0(void) {
    func_8016c7f8();
    func_80130d64(3, 11);
}

s32 func_80157cac(EvtEntry * entry, bool firstRun) {
    (void)firstRun;
    spmarioSystemLevel(evtGetValue(entry, entry->pCurData[0]));
    return EVT_RET_CONTINUE;
}

void func_80160914(f32 v) {
    *(f32 *)((u8 *)marioGetPtr() + 0x368) = v;
}

void func_801669ac(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x26) {
        *(u32 *)(mp + 0x36c) = 1;
    }
}

void func_80167298(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 0x3a4) != 0) {
        func_80166c54(0);
    }
}

s32 func_80160010(void * a, void * b) {
    (void)a;
    return (hitGetAttr(b) & 0xa0080201u) == 0;
}

void func_801644d8(u8 * p) {
    s32 state = *(s32 *)(p + 0x14);
    if (state >= 10 && state < 20) {
        u16 f = *(u16 *)p;
        if (!(f & 0x4010) && !(f & 0x1000) && !(f & 0x80)) {
            *(u16 *)p = (u16)(f | 0x8000);
        }
    }
}

f32 func_8015ea78(s32 lv) {
    return 1.0f + ((f32)lv * 2.0f) / 4.0f;
}

void func_8016c608(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0x2b && *(s32 *)(mp + 0x3c) < 20) {
        *(s32 *)(mp + 0x3c) = 20;
    }
}

s32 func_80166968(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x26) {
        return 0;
    }
    return *(s32 *)(mp + 0x3c) == 20;
}

f32 func_8015eab8(s32 lv) {
    return 25.0f * (1.0f + ((f32)lv * 2.0f) / 4.0f);
}

f32 func_8015eb00(s32 lv) {
    return 25.0f * (1.0f + ((f32)lv * 2.0f) / 4.0f);
}

void func_80163fe0(u8 * p) {
    if (*(s32 *)(p + 0x14) == 0x5b) {
        u16 f = *(u16 *)p;
        if (f & 0x80) {
            func_80130d64(0, 11);
        } else {
            *(u16 *)p = (u16)(f & ~0x200);
            *(f32 *)(p + 0x1c) = 1.25f;
            *(f32 *)(p + 0x18) = 90.0f;
            *(s32 *)(p + 0x14) = 0x5c;
        }
    }
}

void * func_80164320(void) {
    void * p;
    marioGetPtr();
    p = func_80130e80(0);
    if (p == NULL) {
        return NULL;
    }
    if (*(u16 *)p & 0x2000) {
        return p;
    }
    return NULL;
}

f32 func_8016c648(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x2b) {
        return *(f32 *)(mp + 0x184);
    }
    if (*(u32 *)(mp + 0xc) & 1) {
        return *(f32 *)(mp + 0x184);
    }
    return *(f32 *)(mp + 0x36c);
}

void func_80157ab4(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    *(void **)(data + 4) = func_800a8118();
    *(u32 *)(mp + 0x10) |= 0x100;
}

s32 func_8016bba4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x2a) {
        return 0;
    }
    return !(*(f32 *)(mp + 0x44) > 30.0f);
}

void func_801576b4(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    *(void **)(data + 4) = func_800a82c0(0);
    *(u32 *)(mp + 0x10) |= 0x80;
}

s32 func_80166ae0(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x26) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3c) >= 30 && *(s32 *)(mp + 0x3c) < 40) {
        return 1;
    }
    return 0;
}

s32 func_801672cc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x24) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3c) < 20 || *(s32 *)(mp + 0x3c) >= 40) {
        return 0;
    }
    return 1;
}

s32 func_80164514(void) {
    u8 * p;
    marioGetPtr();
    p = (u8 *)func_80130e80(0);
    if (p == NULL) {
        return 0;
    }
    if (*(s32 *)(p + 0x14) >= 30 && *(s32 *)(p + 0x14) < 40) {
        return 1;
    }
    return 0;
}

void func_80156660(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800c59c8(0x10, 0.0f, 0.0f, 0.0f);
    *(u32 *)(mp + 0x10) |= 1;
}

void func_80156894(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800c59c8(0x13, 0.0f, 0.0f, 0.0f);
    *(u32 *)(mp + 0x10) |= 2;
}

void func_80156ac8(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800c59c8(0x14, 0.0f, 0.0f, 0.0f);
    *(u32 *)(mp + 0x10) |= 4;
}

void func_80156cfc(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800c59c8(0x12, 0.0f, 0.0f, 0.0f);
    *(u32 *)(mp + 0x10) |= 8;
}

void func_80156f30(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800c59c8(0x11, 0.0f, 0.0f, 0.0f);
    *(u32 *)(mp + 0x10) |= 0x10;
}

void func_80158c3c(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800af9d8(4);
    *(f32 *)((u8 *)gp + 0x1c) = 2.0f;
    *(u32 *)(mp + 0x10) |= 0x400;
}

void func_80158e70(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    st->data = func_800af9d8(3);
    *(f32 *)((u8 *)gp + 0x1c) = 0.5f;
    *(u32 *)(mp + 0x10) |= 0x800;
}

void * func_8015ea1c(void) {
    StatusEntry * st = findStatus(0x8000);
    if (st == NULL) {
        return NULL;
    }
    return st->data;
}

s32 func_80167320(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x24) {
        return 1;
    }
    if (*(u32 *)(mp + 0xc) & 1) {
        return 1;
    }
    return *(s32 *)(mp + 0x36c) != 3;
}

void func_80154c88(void) {
    StatusEntry * p;
    for (p = *(StatusEntry **)((u8 *)marioGetPtr() + 0x1300); p != NULL; p = p->next) {
        if ((p->flags & 1) && !(p->flags & 0x40000000)) {
            p->mainFunc(p);
        }
    }
}

s32 func_8015715c(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    (void)st;
    switch (ev) {
        case 2:
        case 7:
        case 8:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x20;
            return 1;
    }
    return 0;
}

s32 func_801573c0(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    (void)st;
    switch (ev) {
        case 2:
        case 7:
        case 8:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x40;
            return 1;
    }
    return 0;
}

s32 func_80157bec(EvtEntry * entry, bool firstRun) {
    StatusEntry * st;
    (void)entry;
    (void)firstRun;
    st = findStatus(0x200);
    if (st != NULL) {
        *(s32 *)((u8 *)st->data + 0x10) = -1;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80157c4c(EvtEntry * entry, bool firstRun) {
    StatusEntry * st;
    (void)entry;
    (void)firstRun;
    st = findStatus(0x200);
    if (st != NULL) {
        *(s32 *)((u8 *)st->data + 0x14) = 0;
    }
    return EVT_RET_CONTINUE;
}

void func_80157b04(f32 v) {
    StatusEntry * st = findStatus(0x100);
    if (st != NULL) {
        *(f32 *)((u8 *)st->data + 8) = v;
    }
}

void func_80159070(StatusEntry * st) {
    u8 * mp = (u8 *)marioGetPtr();
    void * eff = func_800af9d8(2);
    func_800afad4(eff);
    st->data = eff;
    *(u32 *)(mp + 0x10) |= 0x1000;
    func_8007dc24();
}

#pragma dont_inline on
s32 func_80166904(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) != 0x26) {
        return 1;
    }
    if (*(s32 *)(mp + 0x3c) >= 0 && *(s32 *)(mp + 0x3c) < 10) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3c) >= 30) {
        return 0;
    }
    return 1;
}
#pragma dont_inline reset

f32 func_80166a7c(void) {
    u8 * cam = (u8 *)camGetPtr(5);
    f32 h = (f32)(*(u16 *)((u8 *)gp + 0x1a));
    return (120.0f / h) * __fabsf(*(f32 *)(cam + 0xf0) - *(f32 *)(cam + 0xf4));
}

void func_8015bd1c(void) {
    StatusEntry * st = findStatus(0x8000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data != NULL) {
        *(u32 *)data |= 0x400;
    }
}

void func_8015eff4(void) {
    StatusEntry * st = findStatus(0x8000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data != NULL) {
        *(u32 *)data |= 0x20000000;
    }
}

void func_8015fe74(u8 * p) {
    void * a = lbl_805ae06c;
    void * b = lbl_805ae070;
    if (func_8003521c(a) != 0) {
        func_800353c4(a);
        func_800698ac(b);
        *(u32 *)(p + 8) &= ~1;
    }
    func_801522f4();
}

s32 func_80165240(void * a, u32 b) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    (void)a;
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    *(u32 *)(mp + 0xe7c) = b;
    marioChgMot(0x26);
    return 1;
}

s32 func_8016a794(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 f = *(u32 *)(mp + 4);
    u8 * p;
    if (!(f & 0x4000)) {
        return 0;
    }
    if (f & 0x100) {
        return 0;
    }
    p = (u8 *)func_80130e80(2);
    if (p != NULL && *(f32 *)(p + 4) < 30.0f) {
        return 1;
    }
    return 0;
}

#pragma dont_inline on
f32 func_80158814(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 ret;
    if ((*(u32 *)mp & 0x02000000) || (*(u32 *)(mp + 4) & 0x4000)) {
        ret = 2.0f + func_80131b0c();
    } else {
        ret = 10.0f + func_80131b0c();
    }
    if (!(*(u32 *)(mp + 4) & 0x4000)) {
        ret *= *(f32 *)(mp + 0xbc);
    }
    return ret;
}
#pragma dont_inline off

void func_801589f0(u32 v) {
    if (*(u32 *)((u8 *)marioGetPtr() + 0x10) & 0x200) {
        StatusEntry * st = findStatus(0x200);
        if (st != NULL) {
            *(u32 *)((u8 *)st->data + 0x18) = v;
        }
    }
}

void func_8015af7c(void) {
    StatusEntry * st = findStatus(0x4000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data == NULL) return;
    if (*(f32 *)(data + 0x10) <= 0.0f) {
        *(f32 *)(data + 0x10) = 4.799999713897705f;
    }
}

s32 func_8016bb24(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 3 && mot != 10 && mot != 11 && mot != 0x45 && mot != 0x46 && mot != 0x4a) {
        return 0;
    }
    marioChgMot(0x2a);
    return 1;
}

s32 func_80157630(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(*(void **)(data + 4));
        case 7:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x80;
            return 1;
    }
    return 0;
}

void func_80157708(void * arg) {
    if (*(u32 *)((u8 *)marioGetPtr() + 0x10) & 0x80) {
        StatusEntry * st = findStatus(0x80);
        if (st != NULL) {
            void * eff = *(void **)((u8 *)st->data + 4);
            if (eff != NULL) {
                func_800a8760(eff, arg);
            }
        }
    }
}

s32 func_80157a30(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(*(void **)(data + 4));
        case 7:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x100;
            return 1;
    }
    return 0;
}

s32 func_80157b68(EvtEntry * entry, bool firstRun) {
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    StatusEntry * st = findStatus(0x200);
    (void)firstRun;
    if (st != NULL) {
        u8 * data = (u8 *)st->data;
        *(s32 *)(data + 0x10) = offscreenNameToId(name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_8016c774(void * a, u32 b) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    (void)a;
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x00800000) {
        return 0;
    }
    *(u32 *)(mp + 0xe7c) = b;
    marioChgMot(0x2c);
    return 1;
}

void * func_8015ae08(u32 * outCount) {
    StatusEntry * st = findStatus(0x4000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data != NULL) {
        *outCount = *(u32 *)(data + 0x14);
        return data + 0x18;
    }
    *outCount = 0;
    return NULL;
}

s32 func_801565d0(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~1;
            return 1;
    }
    return 0;
}

s32 func_80156804(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~2;
            return 1;
    }
    return 0;
}

s32 func_80156a38(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~4;
            return 1;
    }
    return 0;
}

s32 func_80156c6c(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~8;
            return 1;
    }
    return 0;
}

s32 func_80156ea0(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~0x10;
            return 1;
    }
    return 0;
}

void func_80158648(s32 camId, StatusEntry * st) {
    u8 * data;
    marioGetPtr();
    data = (u8 *)st->data;
    if (*(s32 *)(data + 0x10) != -1) {
        u16 left, right, top, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        func_801581a4(camId, st);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &right, &top, &bottom);
        offscreenAddBoundingBox(*(s32 *)(data + 0x10), left, right, top, bottom);
    }
}

s32 func_8016a448(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x4000) {
        if (!(*(u32 *)((u8 *)marioGetPtr() + 4) & 0x4000)) {
            return 0;
        }
        marioChgMot(0x28);
        return 1;
    }
    marioChgMot(0x27);
    return 1;
}

#pragma dont_inline on
s32 func_801562a8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    if (mot == 0x14 || mot == 0x15 || mot == 0x19 || mot == 0x18 ||
        mot == 0x16 || mot == 0x17 || mot == 0x1e || mot == 0x44 ||
        mot == 0x49 || mot == 0x47 || mot == 0x48 || mot == 0x23 ||
        mot == 0x29) {
        return 0;
    }
    return 1;
}
#pragma dont_inline off

s32 func_80158958(void) {
    if (!(*(u32 *)((u8 *)marioGetPtr() + 0x10) & 0x200)) {
        return 0;
    }
    {
        StatusEntry * st = findStatus(0x200);
        if (st == NULL) {
            return 0;
        }
        {
            s32 id = *(s32 *)((u8 *)st->data + 0xc);
            if (id == 0) {
                return 0;
            }
            return evtCheckID(id) != NULL;
        }
    }
}

s32 func_80158fd4(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 3:
        case 8:
            effSoftDelete(st->data);
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~0x1000;
            func_8007dd50();
            return 1;
    }
    return 0;
}

f32 func_801669e0(void) {
    u8 * cam = (u8 *)camGetPtr(5);
    f32 scale = 120.0f;
    if (*(u32 *)camGetPtr(11) & 0x10000000) {
        scale *= 0.75f;
    }
    return (scale / (f32)(*(u16 *)((u8 *)gp + 0x18))) * __fabsf(*(f32 *)(cam + 0xfc) - *(f32 *)(cam + 0xf8));
}

#pragma dont_inline on
void func_8015f064(void) {
    u8 * mp = (u8 *)marioGetPtr();
    s32 r = irand(10000);
    if (!pouchCheckPixlSelected(0xe5)) {
        s32 idx;
        if (r < 2500) {
            idx = 0;
        } else if (r < 5000) {
            idx = 1;
        } else if (r < 7500) {
            idx = 2;
        } else {
            idx = 3;
        }
        spsndSFXOn_3D(lbl_80427968[idx], mp + 0x5c);
    }
}
#pragma dont_inline reset

void func_8016d298(u8 * mp) {
    u8 * fairy = (u8 *)fairyItemIdToPtr(0xe1);
    animPoseSetLocalTimeRate(*(s32 *)(fairy + 0xc), 1.0f);
    if (!(*(u32 *)(mp + 4) & 0x00800000)) {
        *(u32 *)mp &= ~0x100;
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0x8c) = zero;
        *(u16 *)fairy = (u16)(*(u16 *)fairy & ~0x10);
        fairyEnterRunMode(fairy, 2);
    }
}

void func_80163ea0(u8 * p) {
    u8 * mp = (u8 *)marioGetPtr();
    *(u16 *)(p + 2) = (u16)marioCheck3d();
    *(f32 *)(p + 0x40) = 0.0f;
    *(f32 *)(p + 0x44) = func_80150688(*(f32 *)(mp + 0x184));
    {
        f32 a = -0.05f;
        f32 b = -0.3f;
        f32 c = -10.0f;
        u16 f = *(u16 *)p;
        *(u16 *)p = (u16)(f & ~0x10);
        if (f & 0x800) {
            a *= 0.47f;
            b *= 0.47f;
            c *= 0.47f;
        }
        func_80144e44(p + 0x4c, a, b, 0.0f, 0.0f, c);
        *(u16 *)p = (u16)((*(u16 *)p | 0x1002) & ~4);
    }
}

s32 func_8015e4f0(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    switch (ev) {
        case 3:
            *(u32 *)data |= 0x200;
            return 0;
        case 2:
        case 8:
            animPoseRelease(*(s32 *)(data + 8));
        case 7:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x8000;
            return 1;
    }
    return 0;
}

#pragma dont_inline on
s32 func_801636d4(u8 * p, s32 flag) {
    u8 * fairy;
    marioGetPtr();
    fairy = (u8 *)fairyItemIdToPtr(0xde);
    if (flag != 0) {
        *(u16 *)fairy = (u16)(*(u16 *)fairy & ~2);
    }
    fairyEnterRunMode(fairy, 2);
    if (*(u16 *)p & 0x10) {
        marioDropCatch();
    }
    {
        s32 state = *(s32 *)(p + 0x14);
        if (state >= 20 && state < 90) {
            if (state == 20 || state == 21) {
                spsndSFXOff(*(s32 *)(p + 0x10));
                *(s32 *)(p + 0x10) = -1;
            }
            return 1;
        }
    }
    *(u16 *)p = (u16)(*(u16 *)p | 0x80);
    return 0;
}
#pragma dont_inline off

s32 func_80158b84(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 3:
        case 6:
        case 8:
            effSoftDelete(st->data);
            *(f32 *)((u8 *)gp + 0x1c) = 1.0f;
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~0x400;
            marioEffectFlagOff(4);
            return 1;
    }
    return 0;
}

s32 func_80158db8(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    switch (ev) {
        case 2:
        case 3:
        case 6:
        case 8:
            effSoftDelete(st->data);
            *(f32 *)((u8 *)gp + 0x1c) = 1.0f;
        case 7:
        case 9:
            st->data = NULL;
            *(u32 *)(mp + 0x10) &= ~0x800;
            marioEffectFlagOff(8);
            return 1;
    }
    return 0;
}

void func_80160f70(void * name, s32 enable) {
    if (enable != 0) {
        s32 id = offscreenNameToId((const char *)name);
        *(s32 *)((u8 *)marioGetPtr() + 0x1308) = id;
        func_8004f5c8(name);
        func_8008f2a4(name);
        func_8002d8a8(name);
        func_801c37e4(name);
        func_80074f80(name);
        func_80063374(name);
    } else {
        *(s32 *)((u8 *)marioGetPtr() + 0x1308) = -1;
        func_8004f5f0(name);
        func_8008f324(name);
        func_8002d914(name);
        func_801c3848(name);
        func_80074fe8(name);
        func_8006339c(name);
    }
}

void func_80161700(u8 * mp) {
    void * b = lbl_805ae07c;
    void * a = lbl_805ae078;
    {
        s32 res = (func_80068254(b) != 0);
        if (res) {
            func_800698ac(b);
        }
    }
    if (func_8003521c(a) != 0) {
        if (*(s32 *)(mp + 0x1308) == offscreenNameToId((const char *)a)) {
            func_80160f70(a, 0);
        }
        func_800353c4(a);
    }
    *(u32 *)(mp + 8) &= ~1;
    func_80058840(1.0f);
    *(u32 *)mp &= ~0x100;
}

void func_8015affc(f32 x, f32 y, f32 z) {
    StatusEntry * st = findStatus(0x4000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data != NULL) {
        u8 * elem = data + 0x18;
        s32 i = 0;
        while (i < *(s32 *)(data + 0x14)) {
            if (*(u32 *)elem & 1) {
                *(f32 *)(elem + 0x14) = x;
                *(f32 *)(elem + 0x18) = y;
                *(f32 *)(elem + 0x1c) = z;
            }
            i++;
            elem += 0xb8;
        }
    }
}

s32 func_80157f2c(StatusEntry * st, s32 ev) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = (u8 *)st->data;
    switch (ev) {
        case 2:
        case 8:
            if (*(s32 *)(data + 8) <= 0) {
                *(u32 *)(mp + 0x10) &= ~0x200;
                return 1;
            }
            break;
        case 6:
            if (*(s32 *)(data + 8) > 0) {
                *(u32 *)(mp + 0x10) &= ~0x200;
                return 1;
            }
            break;
        case 7:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x200;
            return 1;
    }
    return 0;
}

void func_8015edf8(u32 id, f32 x, f32 y, f32 z) {
    StatusEntry * st = findStatus(0x8000);
    u8 * data = (st != NULL) ? (u8 *)st->data : NULL;
    if (data != NULL && !(*(u32 *)data & 0x40) && *(s32 *)(data + 0xa0) == 0 && *(u32 *)(data + 0xd8) == id) {
        *(f32 *)(data + 0xdc) = x;
        *(f32 *)(data + 0xe0) = y;
        *(f32 *)(data + 0xe4) = z;
    }
}


/* === Added clean functions batch === */
extern void __memFree(s32 heap, void* ptr);
extern s32 func_801562a8(void);
extern s32 func_80166904(void);
extern s32 func_80113cb0(void);
extern s32 func_801177e4(void);
extern s32 func_80176758(void);
extern s32 pouchCheckHaveItem(s32 id);
extern void pouchRemoveItem(s32 id);
extern void func_80161bec(s32 arg);
extern void func_80131488(void);
extern void func_80131520(void);
extern void func_80131614(void);
extern void func_80131690(void);
extern void func_80131700(void);
extern s32 func_80130ed8(s32 a);
extern void func_80163a74(s32 camId, void* param);
extern void func_801534e0(void* p);
extern void func_80153538(void* p);
extern void func_80153628(void* p);
extern void func_801537a4(void* p);
extern void func_8015338c(void* p, s32 idx);
extern void func_801537a0(void* p);
extern void marioChgMotSub(s32 mot, s32 sub);

void func_801561d4(u32 type, s32 arg);
s32 func_80156340(void);
void func_8015991c(s32 camId, void* param);
void func_8015b0bc(s32 enable);
void func_80161cf8(s32 arg);
s32 func_8016202c(s32 unused, s32 val);
s32 func_80163dd4(u8* p, s32 camId);
void func_8016d7bc(u8* mp);

void func_801561d4(u32 type, s32 arg) {
    u8* mp = (u8*)marioGetPtr();
    StatusEntry* st = *(StatusEntry**)(mp + 0x1300);
    StatusEntry* prev = 0;
    while (st != 0) {
        if (st->type == type) {
            void (*cb)(StatusEntry*, s32) = *(void (**)(StatusEntry*, s32))((u8*)st + 0x14);
            u8* mp2;
            cb(st, arg);
            if (st->data != 0) {
                __memFree(0, st->data);
                st->data = 0;
            }
            st->flags &= ~1U;
            mp2 = (u8*)marioGetPtr();
            if (st == *(StatusEntry**)(mp2 + 0x1304)) {
                *(StatusEntry**)(mp2 + 0x1304) = prev;
            }
            if (prev != 0) {
                prev->next = st->next;
                st->unk_1c = prev;
            } else {
                *(StatusEntry**)(mp2 + 0x1300) = st->next;
                st->unk_1c = 0;
            }
            st = st->next;
        } else {
            prev = st;
            st = st->next;
        }
    }
}

s32 func_80156340(void) {
    u8* mp = (u8*)marioGetPtr();
    u16 mot;
    if (func_801562a8() == 0) {
        return 0;
    }
    mot = *(u16*)(mp + 0x2c);
    if (mot == 0x1b) {
        return 0;
    }
    if (mot >= 0x23 && mot <= 0x43) {
        switch (mot) {
        case 0x23:
            return 0;
        case 0x26:
            if (func_80166904() == 0) {
                return 0;
            }
            break;
        }
    }
    if (func_80113cb0() != 0) {
        return 0;
    }
    if (func_801177e4() != 0) {
        return 0;
    }
    return func_80176758() == 0;
}

void func_8015991c(s32 camId, void* param) {
    StatusEntry* st = findStatus(0x4000);
    u8* data = (st != 0) ? (u8*)st->data : 0;
    (void)camId;
    (void)param;
    if (data != 0) {
        u8* elem = data + 0x18;
        s32 i;
        func_801534e0(*(void**)(data + 4));
        func_80153538(*(void**)(data + 4));
        func_80153628(*(void**)(data + 4));
        func_801537a4(*(void**)(data + 4));
        for (i = 0; i < *(s32*)(data + 0x14); i++, elem += 0xb8) {
            if (*(u32*)elem & 1) {
                func_8015338c(*(void**)(data + 4), i);
            }
        }
        func_801537a0(*(void**)(data + 4));
    }
}

void func_8015b0bc(s32 enable) {
    StatusEntry* st = findStatus(0x4000);
    u8* data = (st != 0) ? (u8*)st->data : 0;
    if (data != 0) {
        u32 f;
        u8* elem = data + 0x18;
        s32 i;
        for (i = 0; i < *(s32*)(data + 0x14); i++, elem += 0xb8) {
            f = *(u32*)elem;
            if ((f & 1) && !(f & 4)) {
                if (enable != 0) {
                    f |= 0x80;
                    f &= ~0x100U;
                    *(u32*)elem = f;
                } else {
                    f &= ~0x80U;
                    f |= 0x100;
                    *(u32*)elem = f;
                }
            }
        }
    }
}

void func_80161cf8(s32 arg) {
    u8* mp = (u8*)marioGetPtr();
    if (pouchCheckHaveItem(0x54) != 0) {
        u8* mp2;
        pouchRemoveItem(0x54);
        mp2 = (u8*)marioGetPtr();
        marioChgMot(0x1e);
        *(s32*)(mp2 + 0x36c) = arg;
    } else {
        switch (arg) {
            case 0:
                marioChgMot(0x18);
                break;
            case 1:
            case 2:
            default:
                func_80161bec(arg);
                break;
        }
    }
    *(u32*)(mp + 0x0) |= 0x10000000U;
    func_80131488();
    func_80131520();
    func_80131614();
    func_80131690();
    func_80131700();
    *(s32*)(mp + 0x1f4) = 0;
    *(s32*)(mp + 0x1f8) = 0;
    *(s32*)(mp + 0x1fc) = 0;
    *(s32*)(mp + 0x200) = 0;
    *(s32*)(mp + 0x204) = 0;
}

s32 func_8016202c(s32 unused, s32 val) {
    u8* mp = (u8*)marioGetPtr();
    u16 mot = *(u16*)(mp + 0x2c);
    (void)unused;
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46) {
        return 0;
    }
    if (*(s32*)(mp + 0x3a4) != 0) {
        return 0;
    }
    if (func_80130ed8(0) > 0) {
        u8* sub = (u8*)func_80130e80(0);
        if (*(s32*)(sub + 0x14) == 0x2a) {
            func_80130d64(0, 0xb);
        } else {
            return 0;
        }
    }
    *(s32*)(mp + 0xe7c) = val;
    marioChgMot(0x25);
    return 1;
}

s32 func_80163dd4(u8* p, s32 camId) {
    Vec3 v;
    f32 z;
    if (*(u16*)p & 0x400) {
        return 0;
    }
    v.x = *(f32*)(p + 0x34);
    v.y = *(f32*)(p + 0x38);
    v.z = *(f32*)(p + 0x3c);
    PSMTX44MultVec((u8*)camGetPtr(camId) + 0x94, &v, &v);
    z = 5000.0f * v.z + 5000.0f;
    if (z < 0.0f) {
        z = 0.0f;
    } else if (z > 10000.0f) {
        z = 10000.0f;
    }
    dispEntry(camId, 7, func_80163a74, p, z * -1.0f);
    return 1;
}

void func_8016d7bc(u8* mp) {
    u8* fairy;
    *(u32*)(mp + 0xc) &= ~0x00100010U;
    fairy = (u8*)fairyItemIdToPtr(0xe1);
    *(u16*)fairy &= ~0x10;
    fairyEnterRunMode(fairy, 2);
    animPoseSetLocalTimeRate(*(s32*)(fairy + 0xc), 1.0f);
    {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        *(Vec3*)(mp + 0x8c) = zero;
    }
    *(u32*)(mp + 0x4) &= ~0x00800000U;
    if ((*(u32*)(mp + 0xc) & 0x00200000U) && *(u16*)(mp + 0x2c) != 0x48) {
        *(u32*)(mp + 0xc) &= ~0x00200000U;
        marioChgMotSub(0x48, 0);
        *(u32*)(mp + 0x0) |= 0x10000000U;
    }
}


extern s32 marioChkKey(void);
extern s32 marioCtrlOnChk(void);
extern void func_80144de4(void * p, f32 a, f32 b, f32 c, f32 d);
extern f32 lbl_80426e28[];
extern void func_8014503c(void * p);
extern void func_8015e604(s32 camId, void * param);
extern void func_80152fec(void * p);
extern u8 * func_80152944(void * p);
extern s32 func_801529c4(void * p);
extern s32 strcmp(const char *, const char *);
extern const char * lbl_805ae080;
extern const char * lbl_805ae084;
extern const char * lbl_805ae088;
extern const char * lbl_805ae08c;
extern void * iconNameToPtr(const char * name);
extern void iconDelete(const char * name);

void func_8015b184(u8 * p, s32 state);
s32 func_8016c694(void);
void func_801560f0(s32 arg);
void func_8015ae94(u8 * p);
s32 func_8016a4dc(f32 * p, s32 reset);
void func_8015a0f8(u8 * work);
s32 func_801671a8(void);
void func_8015e920(u8 * node);
s32 func_80158ecc(u8 * p, s32 a1, s32 mode);
s32 func_8015aaa0(u8 * node, s32 cmd);
void func_8015980c(void);
void func_80166504(u8 * mp);

#pragma dont_inline on
void func_8015b184(u8 * p, s32 state) {
    s32 prev = *(s32 *)(p + 0xc);
    if (prev == state) {
        return;
    }
    if (prev == 0 && state != 0x28 && *(f32 *)(p + 0x10) > 0.0f) {
        return;
    }
    *(s32 *)(p + 0xc) = state;
    switch (state) {
        case 0:
            *(s32 *)(p + 0xd4) = 0;
            if (prev == 0x28) {
                *(f32 *)(p + 0x10) = 5.0f;
            } else {
                *(f32 *)(p + 0x10) = 60.0f;
            }
            break;
        case 10:
            *(u32 *)p &= ~1U;
            *(f32 *)(p + 0x10) = 300.0f;
            break;
        case 20:
            *(s32 *)(p + 0xd4) = 0;
            *(f32 *)(p + 0x10) = 30.0f;
            break;
        case 40:
            *(s32 *)(p + 0xd4) = 0;
            *(f32 *)(p + 0x10) = 0.0f;
            break;
        default:
            *(u32 *)p &= ~1U;
            *(s32 *)(p + 0xd4) = 0;
            break;
    }
}
#pragma dont_inline off

s32 func_8016c694(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (!marioChkKey() || !marioCtrlOnChk() || (*(u32 *)mp & 0x10U)) {
        return 0;
    }
    if (*(u32 *)mp & 0x4000U) {
        return 0;
    }
    if (*(u32 *)(mp + 4) & 0x00010002U) {
        return 0;
    }
    if (*(u32 *)mp & 0x40000000U) {
        return 0;
    }
    {
        u16 mot = *(u16 *)(mp + 0x2c);
        if (mot >= 0x23 && mot <= 0x43) {
            return 0;
        }
    }
    if (!pouchCheckPixlSelected(0xe7)) {
        return 0;
    }
    if (*(u32 *)mp & 0x40000000U) {
        return 0;
    }
    return (*(u16 *)(mp + 0x30c) >> 9) & 1;
}

typedef s32 (*StatusCallback)(u8 * node, s32 arg);

void func_801560f0(s32 arg) {
    u8 * cur = *(u8 **)((u8 *)marioGetPtr() + 0x1300);
    u8 * prev = NULL;
    while (cur != NULL) {
        StatusCallback cb = *(StatusCallback *)(cur + 0x14);
        if (cb(cur, arg) != 0) {
            if (*(void **)(cur + 0xc) != NULL) {
                __memFree(0, *(void **)(cur + 0xc));
                *(void **)(cur + 0xc) = NULL;
            }
            *(u32 *)cur &= ~1U;
            {
                u8 * mp = (u8 *)marioGetPtr();
                if (cur == *(u8 **)(mp + 0x1304)) {
                    *(u8 **)(mp + 0x1304) = prev;
                }
                if (prev != NULL) {
                    *(u8 **)(prev + 0x20) = *(u8 **)(cur + 0x20);
                    *(u8 **)(cur + 0x1c) = prev;
                } else {
                    *(u8 **)(mp + 0x1300) = *(u8 **)(cur + 0x20);
                    *(u8 **)(cur + 0x1c) = NULL;
                }
            }
            cur = *(u8 **)(cur + 0x20);
        } else {
            prev = cur;
            cur = *(u8 **)(cur + 0x20);
        }
    }
}

void func_8015ae94(u8 * p) {
    u32 flags = *(u32 *)p;
    if (!(flags & 1U)) {
        return;
    }
    switch (flags & 6U) {
    case 0:
        flags = (flags | 0x10U) & ~0x20U;
        *(f32 *)(p + 0xa4) = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0xa8) = *(f32 *)(p + 0x18);
        *(f32 *)(p + 0xac) = *(f32 *)(p + 0x1c);
        *(u32 *)p = flags;
        if ((flags & 1U) && *(s32 *)(p + 4) != 3) {
            *(s32 *)(p + 4) = 3;
            *(u32 *)p = flags | 0x10000U;
        }
        if (*(f32 *)(p + 0x5c) < 0.5f + *(f32 *)((u8 *)marioGetPtr() + 0x14c)) {
            func_80144de4(p + 0x70, lbl_80426e28[0], lbl_80426e28[1], lbl_80426e28[2], lbl_80426e28[3]);
        } else {
            func_80144de4(p + 0x70, lbl_80426e28[8], lbl_80426e28[9], lbl_80426e28[10], lbl_80426e28[11]);
        }
        break;
    }
}

s32 func_8016a4dc(f32 * p, s32 reset) {
    u8 * mp = (u8 *)marioGetPtr();
    if (reset != 0) {
        p[0] = 600.0f;
        p[1] = 0.0f;
    }
    if (!marioChkKey() || !marioCtrlOnChk()) {
        return 0;
    }
    if (p[1] < 30.0f) {
        if (*(u16 *)(mp + 0x2c) == 0 && *(void **)(mp + 0x1c4) != NULL && (hitGetAttr(*(void **)(mp + 0x1c4)) & 0x200U)) {
            p[1] += marioGameGetSpeedScale();
        } else {
            p[1] = 0.0f;
        }
    } else if (*(u32 *)(mp + 4) & 0x100U) {
        p[1] = 0.0f;
    }
    return !((*(u32 *)(mp + 4) & 0x4000U) != 0);
}

void func_8015a0f8(u8 * work) {
    u8 * p = work + 0x18;
    s32 n = *(s32 *)(work + 0x14);
    s32 i;
    for (i = 0; i < n; i++, p += 0xb8) {
        u32 flags = *(u32 *)p;
        if (!(flags & 1U)) {
            continue;
        }
        if (flags & 0x40U) {
            *(f32 *)(p + 0x18) -= 0.4f * marioGameGetSpeedScale();
        } else if (flags & 0x10U) {
            *(f32 *)(p + 0x18) += *(f32 *)(p + 0x78);
            if (*(f32 *)(p + 0x70) >= *(f32 *)(p + 0x74)) {
                *(u32 *)p = (*(u32 *)p & ~0x10U) | 0x20U;
                func_8014503c(p);
            }
        } else if (flags & 0x20U) {
            *(f32 *)(p + 0x18) += *(f32 *)(p + 0x78);
        }
    }
}

s32 func_801671a8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u16 mot = *(u16 *)(mp + 0x2c);
    u8 * fairy;
    s32 ok;
    if (mot != 0 && mot != 1 && mot != 2 && mot != 0x45 && mot != 0x46 && mot != 3 && mot != 0xa && mot != 0xb) {
        return 0;
    }
    fairy = (u8 *)fairyItemIdToPtr(0xdd);
    if (fairy == NULL) {
        ok = 0;
    } else if (*(s32 *)(fairy + 0xcc) != 0) {
        if (*(s32 *)(fairy + 0x30) == 0) {
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3a4) == 0) {
        marioChgMot(0x24);
        return 1;
    }
    return func_80166c54(1);
}

void func_8015e920(u8 * node) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * sub = *(u8 **)(node + 0xc);
    s32 show = 1;
    if ((*(u32 *)sub & 0x100U) && (*(u32 *)(mp + 0x30) & 4U)) {
        show = 0;
    }
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        show = 1;
    }
    if (show != 0) {
        f32 pos[3];
        f32 z;
        pos[0] = *(f32 *)(sub + 0x14);
        pos[1] = *(f32 *)(sub + 0x18);
        pos[2] = *(f32 *)(sub + 0x1c);
        PSMTX44MultVec((u8 *)camGetPtr(5) + 0x94, (Vec3 *)pos, (Vec3 *)pos);
        z = 5000.0f * pos[2] + 5000.0f;
        if (z < 0.0f) {
            z = 0.0f;
        } else if (z > 10000.0f) {
            z = 10000.0f;
        }
        z *= -1.0f;
        dispEntry(5, 7, (void (*)(s32, void *))func_8015e604, sub, z);
    }
}

s32 func_80158ecc(u8 * p, s32 a1, s32 mode) {
    (void)a1;
    u8 * mp = (u8 *)marioGetPtr();
    if (mode == 1) {
        void * eff;
        *(f32 *)(p + 8) = 600.0f;
        eff = func_800af9d8(2);
        func_800afad4(eff);
        *(void **)(p + 0xc) = eff;
        *(u32 *)(mp + 0x10) |= 0x1000U;
        func_8007dc24();
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 600.0f;
    }
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return 0;
    }
    if (func_801562a8() == 0) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(*(void **)(p + 0xc));
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~0x1000U;
    func_8007dd50();
    return 1;
}

s32 func_8015aaa0(u8 * node, s32 cmd) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * sub = *(u8 **)(node + 0xc);
    switch (cmd) {
        case 6: {
            u8 * p = sub + 0x18;
            s32 i;
            for (i = 0; i < *(s32 *)(sub + 0x14); i++, p += 0xb8) {
                if (*(u32 *)p & 1U) {
                    if (*(u32 *)p & 4U) {
                        *(u32 *)p = 0;
                    } else {
                        *(u32 *)p &= ~0x30U;
                        *(u32 *)p &= ~1U;
                        *(u32 *)p |= 2U;
                    }
                }
            }
            break;
        }
        case 8:
            if (*(void **)(sub + 0xc) != NULL) {
                __memFree(1, *(void **)(sub + 0xc));
                *(void **)(sub + 0xc) = NULL;
            }
            animPoseRelease(*(s32 *)(sub + 8));
            func_80152fec(*(void **)(sub + 4));
        case 7:
        case 9:
            *(u32 *)(mp + 0x10) &= ~0x4000U;
            return 1;
    }
    return 0;
}

void func_8015980c(void) {
    u32 is2d = (marioCheck3d() == 0) ? 1U : 0U;
    StatusEntry * node = findStatus(0x4000U);
    u8 * sub;
    u8 * src;
    u8 * dst;
    s32 n, i;
    sub = (node != NULL) ? (u8 *)node->data : NULL;
    src = sub + 0x18;
    dst = func_80152944(*(void **)(sub + 4));
    n = func_801529c4(*(void **)(sub + 4));
    for (i = 0; i < n; i++, dst += 0x10, src += 0xb8) {
        *(f32 *)(*(u8 **)(dst + 4) + 0xc) = *(f32 *)(src + 0x14);
        *(f32 *)(*(u8 **)(dst + 4) + 0x1c) = *(f32 *)(src + 0x18);
        *(f32 *)(*(u8 **)(dst + 4) + 0x2c) = *(f32 *)(src + 0x1c);
        *(u32 *)(dst + 8) = *(u32 *)(src + 8);
        *(f32 *)(dst + 0xc) = *(f32 *)(src + 0x64);
        *(u32 *)dst &= ~1U;
        if (*(u32 *)src & 4U) {
            *(u32 *)dst |= is2d;
        }
    }
}

static inline bool checkFrame_166504(void *s) {
    return func_80068254(s) != NULL;
}
void func_80166504(u8 * mp) {
    const char * s0 = lbl_805ae084;
    const char * s1 = lbl_805ae080;
    const char * s2 = lbl_805ae088;
    const char * s3 = lbl_805ae08c;
    *(u32 *)(mp + 0xc) &= ~0x00900000U;
    if (iconNameToPtr(s2) != NULL) {
        iconDelete(s2);
    }
    if (iconNameToPtr(s3) != NULL) {
        iconDelete(s3);
    }
    if (checkFrame_166504((void *)s1)) {
        u8 * fairy = (u8 *)fairyItemIdToPtr(0xe2);
        func_800698ac((void *)s1);
        func_800353c4((void *)s0);
        *(u16 *)fairy &= ~0x10U;
        fairyEnterRunMode(fairy, 2);
        *(s32 *)(fairy + 8) = 5;
    }
    *(u32 *)mp &= ~0x00000300U;
    if ((*(u32 *)(mp + 0xc) & 0x00200000U) && *(u16 *)(mp + 0x2c) != 0x48) {
        *(u32 *)(mp + 0xc) &= ~0x00200000U;
        marioChgMotSub(0x48, 0);
        *(u32 *)mp |= 0x10000000U;
    }
}

typedef struct {
    const char *anim;
    const char *pose;
    f32 frame;
} CloneAnimEntry;

void func_8016060c(Vec3 *out);
void func_80167988(s32 *outX, s32 *outY, s32 *outW, s32 *outH);
void func_80159da4(u8 *arg0);
CloneAnimEntry *func_801590d4(s32 charId);
void func_801617b8(u8 *mp);
void *func_8016737c(Vec3 *pos, s32 *outType, f32 dist);
void func_8016c0b4(u8 *mp);
void func_8016ccec(u8 *mp);

extern s32 func_80160350(Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32);
extern void func_80160048(Vec3 *);
extern void __assert2(const char *, s32, const char *, const char *, ...);
extern void __assert(const char *, s32, const char *);
extern char lbl_803351d0[];
extern char lbl_80334e48[];
extern void func_801c4afc(void *, Vec3 *, Vec3 *);
extern void marioGetScreenPos(Vec3, f32 *, f32 *, f32 *);
extern f32 func_80118f40(void);
extern s32 func_8013f020(void *, Vec3 *, f32, f32);
extern f32 func_801504e8(f32);
extern void *__memAlloc(s32, u32);
extern void marioChgPose(const char *);
extern void marioSetGravity(s32);
extern void spsndBGMOff(s32);
extern void func_80129d8c(void);
extern s32 func_8005869c(void *);
extern void spsndBGMOn(s32, const char *);
extern void spsndSFXOn(const char *);
extern void func_80144bbc(f32, f32, f32, f32);
extern void func_801444d0(void *);
extern void marioSetFallPara(void);
extern void func_801442b4(void *);
extern void func_80130c80(s32);
extern void *func_801416a8(Vec3 *, s32, s32, s32, f32, f32, f32, f32);
extern const char *mobjGetModelName(void *);
extern void marioGravityDotProduct(Vec3 *, Vec3 *);
extern f32 distABf(f32, f32, f32, f32);
extern u8 *npcGetEntries(void);
extern s32 npcGetMaxEntries(void);
extern void *func_801bba3c(void *, s32, s32, s32, s32, f32 *);
extern void *func_8007d1f4(f32 *, f32, f32, f32, f32, f32);
extern void *func_80164048(Vec3 *, f32 *, f32, f32);
extern f32 func_80118f80(void);
extern void marioEffectFlagOn(s32);
extern void fairySetAnim(void *, const char *);
extern void *func_800970ac(s32, f32, f32, f32, f32);
extern void func_800971cc(void *);
extern void effSetName(void *, const char *);
extern void spsndSetSfxPlayerPos(s32, void *);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern void func_80148c28(void *, s32, s32);
extern void func_80146570(void);
extern void func_801502bc(void);
extern void func_80174fec(void);
extern f32 lbl_80427f00[];
extern f32 lbl_80427f10[];
extern void fairyEnterRunModeAlt(void *, s32);
extern s32 func_8016c944(void *, s32);
extern s32 func_8016cbac(u8 * p, u32 mode);
extern void func_80130f2c(s32, s32, void *, void *, void *, s32);

void func_8016060c(Vec3 *out) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 dir, zAxis, down, start, testPos, hit, offset;
    f32 sinVal, cosVal;
    if (*(u32 *)(mp + 4) & 0x00000100U) {
        sincosf(*(f32 *)(mp + 0x170), &sinVal, &cosVal);
        dir.x = sinVal;
        dir.y = 0.0f;
        dir.z = cosVal;
        {
            Vec3 tmp = {0.0f, -1.0f, 0.0f};
            down = tmp;
        }
        start.x = *(f32 *)(mp + 0x3d8);
        start.y = 20.0f + *(f32 *)(mp + 0x3dc);
        start.z = *(f32 *)(mp + 0x3e0);
        if (func_80160350(&start, &down, &dir, &hit, 100.0f) != 0) {
            out->x = hit.x;
            out->y = hit.y;
            out->z = hit.z;
        } else {
            out->x = *(f32 *)(mp + 0x3d8);
            out->y = *(f32 *)(mp + 0x3dc);
            out->z = *(f32 *)(mp + 0x3e0);
        }
        func_80160048(out);
    } else {
        f32 ang;
        s32 pass, i, j;
        if (*(f32 *)(mp + 0x5c) == *(f32 *)(mp + 0x3d8)) {
            ang = 90.0f;
        } else {
            ang = angleABf(*(f32 *)(mp + 0x5c), 0.0f, *(f32 *)(mp + 0x3d8), 0.0f);
        }
        sincosf(ang, &sinVal, &cosVal);
        {
            Vec3 tmp = {0.0f, -1.0f, 0.0f};
            dir.x = sinVal;
            dir.y = 0.0f;
            dir.z = cosVal;
            zAxis.x = 0.0f;
            zAxis.y = 0.0f;
            zAxis.z = 1.0f;
            down = tmp;
        }
        start.x = *(f32 *)(mp + 0x3d8);
        start.y = 20.0f + *(f32 *)(mp + 0x3dc);
        start.z = *(f32 *)(mp + 0x3e0);
        for (pass = 0; pass < 2; pass++) {
            f32 dist = (pass == 0) ? 100.0f : 1000.0f;
            f32 step = 0.0f;
            for (i = 0; i < 8; i++) {
                s32 nSides = (i == 0) ? 1 : 2;
                for (j = 0; j < nSides; j++) {
                    if (j == 0) {
                        PSVECScale(&zAxis, &offset, step);
                    } else {
                        PSVECScale(&zAxis, &offset, -step);
                    }
                    PSVECAdd(&start, &offset, &testPos);
                    if (func_80160350(&testPos, &down, &dir, &hit, dist) != 0) {
                        out->x = hit.x;
                        out->y = hit.y;
                        out->z = hit.z;
                        func_80160048(out);
                        return;
                    }
                }
                step += 25.0f;
            }
        }
        __assert2(lbl_803351d0, 0x1df, lbl_803351d0 + 0xd, lbl_803351d0 + 0xf,
                  *(f32 *)(mp + 0x3d8), *(f32 *)(mp + 0x3dc), *(f32 *)(mp + 0x3e0));
    }
}

void func_80167988(s32 *outX, s32 *outY, s32 *outW, s32 *outH) {
    u8 *mp = (u8 *)marioGetPtr();
    Vec3 minPos, maxPos;
    f32 x1, y2, z1, x2, y1, z2;

    if (*(s32 *)(mp + 0x36c) == 1) {
        u8 *target = *(u8 **)(mp + 0x368);
        f32 size = 25.0f;
        if (*(u32 *)mp & 0x02000000U) {
            size = 0.4f * size;
        }
        minPos.x = *(f32 *)(target + 0x34) - 0.5f * size;
        minPos.y = *(f32 *)(target + 0x38);
        minPos.z = *(f32 *)(target + 0x3c) - 0.5f * size;
        maxPos.x = *(f32 *)(target + 0x34) + 0.5f * size;
        maxPos.y = *(f32 *)(target + 0x38) + size;
        maxPos.z = *(f32 *)(target + 0x3c) + 0.5f * size;
    } else if (*(s32 *)(mp + 0x36c) == 2) {
        u8 *npc = *(u8 **)(mp + 0x368);
        *(s32 *)(npc + 0x5f8) = 0;
        func_801c4afc(*(void **)(mp + 0x368), &minPos, &maxPos);
        npc = *(u8 **)(mp + 0x368);
        if (*(void (**)(void *, Vec3 *, Vec3 *))(npc + 0x6b4) != 0) {
            (*(void (**)(void *, Vec3 *, Vec3 *))(npc + 0x6b4))(npc, &minPos, &maxPos);
        }
    } else if (*(s32 *)(mp + 0x36c) == 3) {
        u8 *target = *(u8 **)(mp + 0x368);
        minPos.x = *(f32 *)(target + 0x14) - 9.0f;
        minPos.y = *(f32 *)(target + 0x18);
        minPos.z = *(f32 *)(target + 0x1c) - 9.0f;
        maxPos.x = 9.0f + *(f32 *)(target + 0x14);
        maxPos.y = 18.0f + *(f32 *)(target + 0x18);
        maxPos.z = 9.0f + *(f32 *)(target + 0x1c);
    } else if (*(s32 *)(mp + 0x36c) == 4) {
        u8 *target = *(u8 **)(mp + 0x368);
        minPos.x = *(f32 *)(target + 0x18) - 12.5f;
        minPos.y = *(f32 *)(target + 0x1c);
        minPos.z = *(f32 *)(target + 0x20) - 12.5f;
        maxPos.x = 12.5f + *(f32 *)(target + 0x18);
        maxPos.y = 25.0f + *(f32 *)(target + 0x1c);
        maxPos.z = 12.5f + *(f32 *)(target + 0x20);
    } else {
        __assert(lbl_803355d0 + 0x16, 0x412, lbl_803355d0 + 0x28);
    }
    marioGetScreenPos(minPos, &x1, &y1, &z1);
    marioGetScreenPos(maxPos, &x2, &y2, &z2);
    x1 -= 4.0f;
    x2 += 4.0f;
    y2 -= 4.0f;
    y1 += 4.0f;
    *outX = (s32)x1;
    *outY = (s32)y2;
    *outW = (s32)(x2 - x1);
    *outH = (s32)(y1 - y2);
    if (*outX < 0) {
        *outX = 0;
    }
    if (*outY < 0) {
        *outY = 0;
    }
    if (*outX + *outW > 0x260) {
        *outW = 0x260 - *outX;
    }
    if (*outY + *outH > 0x1e0) {
        *outH = 0x1e0 - *outY;
    }
}

void func_80159da4(u8 *arg0) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 runThreshold = 0.5f + func_80118f40();
    u8 *p = arg0 + 0x18;
    s32 i;

    for (i = 0; i < *(s32 *)(arg0 + 0x14); i++, p += 0xb8) {
        u32 flags = *(u32 *)p;
        s32 state;
        if (!(flags & 1U) || (flags & 4U)) {
            continue;
        }
        if (*(f32 *)(p + 0x5c) > 0.0f) {
            Vec3 nextPos;
            s32 moved;
            if (*(f32 *)(p + 0x5c) > runThreshold) {
                state = 2;
            } else {
                state = 1;
            }
            if (*(f32 *)(p + 0x6c) > 0.0f) {
                *(f32 *)(p + 0x6c) -= marioGameGetSpeedScale();
                if (*(f32 *)(p + 0x6c) <= 0.0f) {
                    *(f32 *)(p + 0x6c) = 0.0f;
                    *(f32 *)(p + 0x64) = *(f32 *)(p + 0x68);
                } else {
                    state = 4;
                }
            }
            moved = 1;
            nextPos.x = *(f32 *)(p + 0x14);
            nextPos.y = *(f32 *)(p + 0x18);
            nextPos.z = *(f32 *)(p + 0x1c);
            *(s32 *)(p + 0x54) = func_8013f020(p, &nextPos, *(f32 *)(p + 0x5c), *(f32 *)(p + 0x60));
            if (PSVECDistance((Vec3 *)(p + 0x14), &nextPos) < 0.1f) {
                moved = 0;
            }
            *(f32 *)(p + 0x14) = nextPos.x;
            *(f32 *)(p + 0x18) = nextPos.y;
            *(f32 *)(p + 0x1c) = nextPos.z;
            if (*(u32 *)p & 0x00000180U) {
                *(f32 *)(p + 0x64) = *(f32 *)(p + 0x68) = *(f32 *)(mp + 0x184);
            } else if (!(*(u32 *)p & 0x00000030U)) {
                f32 diff = func_801504e8(*(f32 *)(p + 0x60) - *(f32 *)(mp + 0x170));
                if (diff >= 190.0f && diff <= 350.0f) {
                    if (*(f32 *)(p + 0x6c) <= 0.0f && *(f32 *)(p + 0x64) == 180.0f) {
                        *(f32 *)(p + 0x6c) = 5.0f;
                        *(f32 *)(p + 0x68) = 0.0f;
                    } else if (*(f32 *)(p + 0x6c) <= 0.0f) {
                        *(f32 *)(p + 0x64) = 0.0f;
                        *(f32 *)(p + 0x68) = 0.0f;
                    }
                } else if (diff >= 10.0f && diff <= 170.0f) {
                    if (*(f32 *)(p + 0x6c) <= 0.0f && *(f32 *)(p + 0x64) == 0.0f) {
                        *(f32 *)(p + 0x6c) = 5.0f;
                        *(f32 *)(p + 0x68) = 180.0f;
                    } else if (*(f32 *)(p + 0x6c) <= 0.0f) {
                        *(f32 *)(p + 0x64) = 180.0f;
                        *(f32 *)(p + 0x68) = 180.0f;
                    }
                }
                if (moved == 0 && state != 4) {
                    state = 0;
                }
            }
        } else {
            state = 0;
        }
        if (!(*(u32 *)p & 0x00000030U)) {
            if (!((state >= 0 && state < 6) ? 1 : 0)) {
                __assert(lbl_80334e48, 0xea9, lbl_80334e48 + 0x109);
            }
            if ((*(u32 *)p & 1U) && *(s32 *)(p + 4) != state) {
                *(s32 *)(p + 4) = state;
                *(u32 *)p |= 0x00010000U;
            }
        }
    }
}


CloneAnimEntry *func_801590d4(s32 charId) {
    CloneAnimEntry *arr;
    const char *animName;
    const char *poseName;
    s32 idx, i, j, count;

    marioGetPtr();
    arr = (CloneAnimEntry *)__memAlloc(1, 0x21c);
    switch (charId) {
        case 0:
            animName = lbl_80334e48 + 0x69;
            break;
        case 1:
            animName = lbl_80334e48 + 0x75;
            break;
        case 2:
            animName = lbl_80334e48 + 0x81;
            break;
        case 3:
            animName = lbl_80334e48 + 0x8d;
            break;
    }
    idx = 0;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                poseName = (charId == 0) ? (lbl_80334e48 + 0x99) : (lbl_80334e48 + 0xa7);
                count = 1;
                break;
            case 1:
                poseName = (charId == 0) ? (lbl_80334e48 + 0xab) : (lbl_80334e48 + 0xb9);
                count = 0x18;
                break;
            case 2:
                poseName = (charId == 0) ? (lbl_80334e48 + 0xbd) : (lbl_80334e48 + 0xcb);
                count = 0x10;
                break;
            case 3:
                poseName = (charId == 0) ? (lbl_80334e48 + 0xcf) : (lbl_80334e48 + 0xdd);
                count = 1;
                break;
            case 4:
                poseName = (charId == 0) ? (lbl_80334e48 + 0xe1) : (lbl_80334e48 + 0xef);
                count = 1;
                break;
            case 5:
                if (charId == 0) {
                    poseName = lbl_80334e48 + 0xf3;
                } else if (charId == 3) {
                    poseName = lbl_80334e48 + 0x101;
                } else {
                    poseName = lbl_80334e48 + 0x105;
                }
                count = 1;
                break;
        }
        for (j = 0; j < count; j++, idx++) {
            arr[idx].anim = animName;
            arr[idx].pose = poseName;
            arr[idx].frame = (f32)j;
        }
    }
    arr[idx].anim = 0;
    arr[idx].pose = 0;
    arr[idx].frame = 0.0f;
    return arr;
}

void func_801617b8(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        {
            Vec3 z1 = {0.0f, 0.0f, 0.0f};
            Vec3 z2 = {0.0f, 0.0f, 0.0f};
            *(f32 *)(mp + 0x50) = 0.0f;
            *(f32 *)(mp + 0x148) = 0.0f;
            *(Vec3 *)(mp + 0x8c) = z1;
            *(Vec3 *)(mp + 0x98) = z2;
        }
        *(u32 *)(mp + 4) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)mp |= 0x10000600U;
        *(u32 *)(mp + 8) |= 0x00002000U;
        *(u32 *)(mp + 8) &= ~2U;
        if (*(s8 *)(mp + 0x38) != 1) {
            marioChgPose(lbl_803351d0 + 0x101);
        } else if (!(*(u32 *)(mp + 8) & 0x08400000U)) {
            marioChgPose(lbl_803351d0 + 0x105);
        } else {
            marioChgPose(lbl_803351d0 + 0x10a);
        }
        *(s32 *)(mp + 0x3c) = -10;
        marioDropCatch();
        *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) |= 0x400U;
        marioSetGravity(0);
        spsndBGMOff(0);
        spsndBGMOff(1);
        spsndBGMOff(2);
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case -10:
            if (marioCheck3d() == 1) {
                func_80129d8c();
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                *(s32 *)(mp + 0x3c) = 0;
            }
            break;
        case -9:
            if (func_8005869c(*(void **)(mp + 0x120)) != 0) {
                *(s32 *)(mp + 0x3c) = 0;
            }
            break;
        case 0:
            *(f32 *)(mp + 0x44) = 30.0f;
            *(s32 *)(mp + 0x3c) += 1;
        case 1:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (!(*(f32 *)(mp + 0x44) > 0.0f)) {
                switch (*(s8 *)(mp + 0x38)) {
                    case 0:
                        spsndSFXOn_3D(lbl_803351d0 + 0x10f, mp + 0x5c);
                        break;
                    case 1:
                        spsndSFXOn_3D(lbl_803351d0 + 0x123, mp + 0x5c);
                        break;
                    case 2:
                        spsndSFXOn_3D(lbl_803351d0 + 0x137, mp + 0x5c);
                        break;
                    case 3:
                        spsndSFXOn_3D(lbl_803351d0 + 0x14b, mp + 0x5c);
                        break;
                }
                spsndBGMOff(0);
                spsndBGMOff(1);
                spsndBGMOff(2);
                spsndBGMOn(0, lbl_803351d0 + 0x15f);
                spsndSFXOn(lbl_803351d0 + 0x16c);
                func_80144bbc(7.5f, -0.2f, -0.003f, 0.0f);
                *(f32 *)(mp + 0xf8) = *(f32 *)(mp + 0x5c);
                *(f32 *)(mp + 0xfc) = *(f32 *)(mp + 0x60);
                *(f32 *)(mp + 0x100) = *(f32 *)(mp + 0x64);
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 10:
            func_801444d0(mp + 0xcd8);
            *(f32 *)(mp + 0x60) += *(f32 *)(mp + 0xce0);
            if (!(*(f32 *)(mp + 0xcd8) < *(f32 *)(mp + 0xcdc))) {
                marioSetFallPara();
                *(s32 *)(mp + 0x3c) = 20;
            }
            break;
        case 20:
            func_801442b4(mp + 0xcd8);
            *(f32 *)(mp + 0x60) += *(f32 *)(mp + 0xce0);
            {
                u8 *cam = (u8 *)camGetPtr(5);
                if (*(f32 *)(mp + 0x60) > *(f32 *)(cam + 0x160) - 500.0f) {
                    break;
                }
            }
            *(s32 *)(mp + 0x3c) = 30;
        case 30:
            func_80130c80(2);
            func_801560f0(2);
            *(s32 *)(mp + 0x3c) = 99;
            break;
        case 99:
            break;
    }
}

void *func_8016737c(Vec3 *pos, s32 *outType, f32 dist) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 ang = func_80150688(*(f32 *)(mp + 0x184));
    Vec3 hitPos;
    void *hitObj;
    s32 hitType;
    f32 hitDist;
    u8 *npc;
    s32 maxNpc;
    f32 npcDist;
    u8 *bestNpc;
    void *bestNpcRes;
    void *itemObj;
    f32 itemDist;
    void *otherObj;
    f32 otherDist;
    f32 minDist;
    f32 s, c, d;
    s32 i;
    u8 *mobj;

    hitPos.x = pos->x;
    hitPos.y = pos->y;
    hitPos.z = pos->z;
    hitObj = func_801416a8(&hitPos, marioCheck3d(), 0, 1, 25.0f, 25.0f, dist, ang);
    if (hitObj != 0) {
        if (hitGetAttr(hitObj) & 0x80000000U) {
            mobj = *(u8 **)((u8 *)hitObj + 0x100);
            mobjGetModelName(mobj);
            if (*(u32 *)mobj & 0x10000000U) {
                hitType = 4;
            } else {
                hitType = 5;
            }
        } else {
            hitType = 5;
        }
        {
            Vec3 v1, v2;
            marioGravityDotProduct(pos, &v1);
            marioGravityDotProduct(&hitPos, &v2);
            if (marioCheck3d() == 0) {
                hitDist = distABf(v1.x, 0.0f, v1.x, 0.0f);
            } else {
                hitDist = distABf(v1.x, v1.z, v2.x, v2.z);
            }
        }
    } else {
        hitDist = 10000.0f;
    }

    npc = npcGetEntries();
    maxNpc = npcGetMaxEntries();
    npcDist = 10000.0f;
    bestNpc = 0;
    bestNpcRes = 0;
    if (!(*(u32 *)mp & 0x02000000U)) {
        for (i = 0; i < maxNpc; i++, npc += 0x748) {
            if (*(u32 *)(npc + 8) & 1U) {
                void *res = func_801bba3c(npc, 0, 0, 1, 1, &d);
                if (res != 0 && d < npcDist) {
                    npcDist = d;
                    bestNpc = npc;
                    bestNpcRes = res;
                }
            }
        }
    }

    itemObj = func_8007d1f4(&itemDist, pos->x, pos->y, pos->z, 25.0f, 25.0f);
    if (itemObj == 0) {
        itemDist = 10000.0f;
    }
    otherObj = func_80164048(pos, &otherDist, 25.0f, 25.0f);
    if (otherObj == 0) {
        otherDist = 10000.0f;
    }

    minDist = 10000.0f;
    *outType = 0;
    if (minDist > hitDist) {
        *outType = hitType;
        minDist = hitDist;
    }
    if (minDist > npcDist) {
        *outType = 2;
        minDist = npcDist;
    }
    if (minDist > itemDist) {
        *outType = 3;
        minDist = itemDist;
    }
    if (minDist > otherDist) {
        *outType = 1;
    }

    switch (*outType) {
        case 1:
            pos->x = *(f32 *)((u8 *)otherObj + 0x34);
            pos->y = *(f32 *)((u8 *)otherObj + 0x38);
            pos->z = *(f32 *)((u8 *)otherObj + 0x3c);
            return otherObj;
        case 2:
            if (marioCheck3d() == 0) {
                f32 d1 = PSVECDotProduct(mp + 0x1364, pos);
                f32 d2 = PSVECDotProduct(mp + 0x1364, bestNpc + 0x2a0);
                Vec3 v;
                PSVECScale(mp + 0x1364, &v, d2 - d1);
                PSVECAdd(pos, &v, pos);
            } else {
                pos->x = *(f32 *)(bestNpc + 0x2a0);
                pos->z = *(f32 *)(bestNpc + 0x2a8);
            }
            return bestNpcRes;
        case 3:
            pos->x = *(f32 *)((u8 *)itemObj + 0x14);
            pos->z = *(f32 *)((u8 *)itemObj + 0x1c);
            return itemObj;
        case 4:
            pos->x = hitPos.x;
            pos->y = hitPos.y;
            pos->z = hitPos.z;
            return *(void **)((u8 *)hitObj + 0x100);
        case 5:
            pos->x = hitPos.x;
            pos->y = hitPos.y;
            pos->z = hitPos.z;
            return hitObj;
        default: {
            Vec3 v;
            sincosf(ang, &s, &c);
            PSVECScale(mp + 0x1364, &v, s * dist);
            PSVECAdd(pos, &v, pos);
            PSVECScale(mp + 0x137c, &v, c * dist);
            PSVECAdd(pos, &v, pos);
            *outType = 0;
            return 0;
        }
    }
}

void func_8016c0b4(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        u8 *fairy;
        void *eff;
        *(u32 *)(mp + 0xc) &= ~1U;
        *(s32 *)(mp + 0x3c) = 10;
        *(f32 *)(mp + 0x44) = 0.0f;
        if ((s32)*(u8 *)(mp + 0x38) == 1) {
            marioChgPose(lbl_803355d0 + 0xe2);
        } else {
            marioChgPose(lbl_803355d0 + 0x109);
        }
        *(u32 *)(mp + 8) |= 0x104U;
        if (*(u16 *)(mp + 0x2e) == 0 || *(u16 *)(mp + 0x2e) == 1 || *(u16 *)(mp + 0x2e) == 2) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            *(u32 *)(mp + 4) |= 0x20U;
            *(f32 *)(mp + 0x368) = -1.0f;
        } else if (*(u32 *)(mp + 4) & 0x00000100U) {
            if (*(s32 *)(mp + 0x1c4) != 0) {
                if (*(f32 *)(mp + 0x168) > 0.0f) {
                    *(f32 *)(mp + 0x368) = func_80118f80();
                    *(f32 *)(mp + 0x3d0) = 1440.0f;
                } else {
                    *(f32 *)(mp + 0x368) = 0.0f;
                    *(f32 *)(mp + 0x3d0) = 0.0f;
                }
            } else {
                *(f32 *)(mp + 0x368) = -1.0f;
                *(u32 *)(mp + 4) |= 0x00100020U;
            }
        } else {
            if (*(f32 *)(mp + 0x168) > 0.0f) {
                *(f32 *)(mp + 0x368) = 2.0f * func_80118f80();
                *(f32 *)(mp + 0x3d0) = 1440.0f;
            } else {
                *(f32 *)(mp + 0x368) = 0.0f;
                *(f32 *)(mp + 0x3d0) = 0.0f;
            }
        }
        *(f32 *)(mp + 0x36c) = *(f32 *)(mp + 0x184);
        marioEffectFlagOn(1);
        fairy = (u8 *)fairyItemIdToPtr(0xe7);
        fairySetAnim(fairy, lbl_803355d0 + 0x57);
        *(u16 *)fairy |= 0x10U;
        *(s32 *)(mp + 0x370) = ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803355d0 + 0x10e, mp + 0x5c);
        eff = func_800970ac(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
        func_800971cc(eff);
        effSetName(eff, lbl_803355d0 + 0x11f);
    }
    spsndSetSfxPlayerPos(*(s32 *)(mp + 0x370), mp + 0x5c);
    switch (*(s32 *)(mp + 0x3c)) {
        case 10:
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) >= 60.0f) {
                *(s32 *)(mp + 0x3c) = 20;
            } else {
                f32 a = 18.0f * marioGameGetSpeedScale() + *(f32 *)(mp + 0x184);
                *(f32 *)(mp + 0x184) = a;
                *(f32 *)(mp + 0x180) = a;
                if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                    if (*(f32 *)(mp + 0x368) >= 0.0f) {
                        if (*(f32 *)(mp + 0x44) >= 30.0f) {
                            f32 v = intplGetValue(4, (s32)(*(f32 *)(mp + 0x44) - 30.0f), 0x1e, *(f32 *)(mp + 0x368), 0.0f);
                            *(f32 *)(mp + 0x148) = v * marioGameGetSpeedScale();
                        } else {
                            *(f32 *)(mp + 0x148) = *(f32 *)(mp + 0x368) * marioGameGetSpeedScale();
                        }
                    } else {
                        func_80148c28(mp, 0, 0);
                    }
                }
            }
            if (*(s32 *)(mp + 0x1c4) != 0 && !(*(u32 *)(mp + 4) & 0x00400000U)) {
                func_80146570();
            }
            break;
        case 20:
            marioEffectFlagOff(1);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
        case 21:
            *(f32 *)(mp + 0x44) += 18.0f * marioGameGetSpeedScale();
            {
                f32 a = 18.0f * marioGameGetSpeedScale() + *(f32 *)(mp + 0x184);
                *(f32 *)(mp + 0x184) = a;
                *(f32 *)(mp + 0x180) = a;
            }
            if (!(*(u32 *)(mp + 4) & 0x00400000U)) {
                if (*(f32 *)(mp + 0x368) >= 0.0f) {
                    *(f32 *)(mp + 0x148) = 0.0f;
                    *(f32 *)(mp + 0x3d0) = 0.0f;
                } else {
                    func_80148c28(mp, 0, 0);
                }
            }
            if (*(f32 *)(mp + 0x44) >= 180.0f) {
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 22: {
            s32 done;
            *(f32 *)(mp + 0x184) = reviseAngle(*(f32 *)(mp + 0x184));
            done = 0;
            if (*(f32 *)(mp + 0x36c) > 90.0f && *(f32 *)(mp + 0x36c) < 270.0f) {
                f32 step = 180.0f - 18.0f * marioGameGetSpeedScale();
                if (*(f32 *)(mp + 0x184) >= step && *(f32 *)(mp + 0x184) < 180.0f) {
                    *(f32 *)(mp + 0x184) = 180.0f;
                    done = 1;
                }
            } else {
                f32 step = 360.0f - 18.0f * marioGameGetSpeedScale();
                if (*(f32 *)(mp + 0x184) >= step && *(f32 *)(mp + 0x184) < 360.0f) {
                    *(f32 *)(mp + 0x184) = 0.0f;
                    done = 1;
                }
            }
            if (done != 0) {
                *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
                *(s32 *)(mp + 0x3c) = 30;
            } else {
                f32 a = 18.0f * marioGameGetSpeedScale() + *(f32 *)(mp + 0x184);
                *(f32 *)(mp + 0x184) = a;
                *(f32 *)(mp + 0x180) = a;
            }
            break;
        }
        case 30:
            spsndSFXOff(*(s32 *)(mp + 0x370));
            *(s32 *)(mp + 0x370) = -1;
            func_801502bc();
            marioChgMot(0);
            *(u16 *)fairyItemIdToPtr(0xe7) &= ~0x10U;
            break;
    }
}

void func_8016ccec(u8 *mp) {
    u8 *fairy;
    Vec3 v;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        if (*(s32 *)(mp + 0x1c4) == 0) {
            *(u32 *)mp |= 0x100U;
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        {
            Vec3 z = {0.0f, 0.0f, 0.0f};
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
            *(Vec3 *)(mp + 0x8c) = z;
        }
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            if (*(u32 *)(mp + 4) & 0x00200000U) {
                marioChgPose(lbl_803355d0 + 0x129);
            } else {
                marioChgPose(lbl_803355d0 + 0x12e);
            }
        } else if (*(u32 *)(mp + 4) & 0x00000100U) {
            if (*(s32 *)(mp + 0x1c4) != 0) {
                marioChgPose(lbl_803355d0 + 0x53);
            } else {
                marioChgPose(lbl_803355d0 + 0x12e);
            }
        } else {
            marioChgPose(lbl_803355d0 + 0x53);
        }
        *(s32 *)(mp + 0x374) = *(s32 *)(mp + 0xe7c);
        *(s32 *)(mp + 0x3c) = 0;
        *(s32 *)(mp + 0x378) = 0;
    }
    fairy = (u8 *)fairyItemIdToPtr(0xe1);
    if (*(s32 *)(mp + 0x378) == 0) {
        f32 v1 = 7.0f;
        f32 v2 = -0.7f;
        if (*(u32 *)mp & 0x02000000U) {
            v1 *= 0.48f;
            v2 *= 0.48f;
        }
        func_80144bbc(v1, v2, 0.0f, 0.0f);
        marioChgPose(lbl_803355d0 + 0x87);
        func_80174fec();
        {
            f32 scale;
            u8 *mp2;
            sincosf(*(f32 *)(mp + 0x170), &v.x, &v.z);
            v.y = 0.0f;
            mp2 = (u8 *)marioGetPtr();
            scale = lbl_80427f10[*(s8 *)(mp2 + 0x38)];
            if (*(u32 *)mp2 & 0x02000000U) {
                scale = 0.4f * scale;
            }
            PSVECScale(&v, &v, scale);
            PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
        }
        *(s32 *)(mp + 0x378) += 1;
    } else if (*(s32 *)(mp + 0x378) == 1) {
        func_801444d0(mp + 0xcd8);
        if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
            marioSetFallPara();
            marioChgPose(lbl_803355d0 + 0x8c);
            *(s32 *)(mp + 0x378) += 1;
        } else {
            PSVECScale(mp + 0x1370, &v, *(f32 *)(mp + 0xce0));
            PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
        }
    } else if (*(s32 *)(mp + 0x378) == 2) {
        u8 *mp2;
        f32 thresh;
        func_801442b4(mp + 0xcd8);
        PSVECScale(mp + 0x1370, &v, *(f32 *)(mp + 0xce0));
        PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
        mp2 = (u8 *)marioGetPtr();
        thresh = lbl_80427f00[*(s8 *)(mp2 + 0x38)];
        if (*(u32 *)mp2 & 0x02000000U) {
            thresh = 0.4f * thresh;
        }
        if (PSVECDotProduct(mp + 0x1370, mp + 0x8c) < thresh) {
            f32 s;
            mp2 = (u8 *)marioGetPtr();
            s = lbl_80427f00[*(s8 *)(mp2 + 0x38)];
            if (*(u32 *)mp2 & 0x02000000U) {
                s = 0.4f * s;
            }
            PSVECScale(mp + 0x1370, mp + 0x8c, s);
            sincosf(*(f32 *)(mp + 0x170), &v.x, &v.z);
            v.y = 0.0f;
            mp2 = (u8 *)marioGetPtr();
            s = lbl_80427f10[*(s8 *)(mp2 + 0x38)];
            if (*(u32 *)mp2 & 0x02000000U) {
                s = 0.4f * s;
            }
            PSVECScale(&v, &v, s);
            PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
            *(s32 *)(mp + 0x378) = 10;
        }
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            fairyEnterRunModeAlt(fairy, 1);
            *(f32 *)(fairy + 0x6c) = 0.0f;
            fairySetAnim(fairy, lbl_803355d0 + 0x57);
            animPoseSetLocalTimeRate(*(s32 *)(fairy + 0xc), 2.0f);
            *(f32 *)(fairy + 0xb0) = *(f32 *)(fairy + 0x48);
            *(f32 *)(fairy + 0xb4) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(fairy + 0xb8) = *(f32 *)(fairy + 0x50);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 1: {
            u8 *mp2 = (u8 *)marioGetPtr();
            f32 s = 5.0f;
            if (*(u32 *)mp2 & 0x02000000U) {
                s = 0.4f * s;
            }
            PSVECScale(mp + 0x1370, &v, s);
            PSVECAdd(mp + 0x5c, &v, fairy + 0xbc);
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) >= 15.0f) {
                fairySetAnim(fairy, lbl_803355d0 + 0xc3);
                *(u16 *)fairy |= 0x10U;
                animPoseSetLocalTimeRate(*(s32 *)(fairy + 0xc), 1.0f);
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xbc);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xc0);
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xc4);
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                f32 t = *(f32 *)(mp + 0x44) / 15.0f;
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (*(f32 *)(fairy + 0xbc) - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (*(f32 *)(fairy + 0xc0) - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (*(f32 *)(fairy + 0xc4) - *(f32 *)(fairy + 0xb8));
            }
            break;
        }
        case 2:
            if (*(s32 *)(mp + 0x378) == 10) {
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 10: {
            u8 *p = (u8 *)__memAlloc(1, 0xc);
            *(s32 *)(p + 0) = *(s32 *)(mp + 0x374);
            *(void **)(p + 4) = fairy;
            *(f32 *)(p + 8) = 0.0f;
            func_80130f2c(0, 3, p, (void *)func_8016c944, (void *)func_8016cbac, 0);
            *(u32 *)mp &= ~0x00000100U;
            *(u32 *)(mp + 4) |= 0x00800000U;
            marioChgPose(lbl_803355d0 + 0xe2);
            marioChgMot(0);
            break;
        }
    }
}


/* === Batch: 6 mario_status functions === */
extern f32 func_80158888(void);
extern f32 marioGetScale(void);
extern void func_8015801c(s32, s32, u32);
extern s32 strncmp(const char *, const char *, u32);
extern f64 sqrt(f64);

extern void func_80166b34(f32 *, f32 *);
extern f32 func_801318f8(void);
extern f32 func_801c38b4(void *);
extern f32 func_801318bc(void);
extern s32 func_80133000(void *, void *, void *, s32, f32 *);
extern void func_801d1b9c(void *, void *);
extern void func_801bc7cc(void *, f32, f32, f32);
extern void func_8002e968(void *);
extern const char * lbl_80427c08[];

extern f32 func_80167ca0(s32);
extern s32 func_8011ea48(void *);

extern void func_80144ebc(void *);
extern void effDelete(void *);
extern void * func_800cfe98(s32, f32, f32, f32, f32);
extern void func_8012ca58(void);
extern void func_80113524(void);
extern void marioChgMot2(s32);
extern f32 lbl_80427e98[];

extern void func_8013c084(s32);
extern s32 func_801361ac(void *, f32);

void func_8015948c(void * arg);
void func_80167ea0(void * fairyPtr);
void func_8016bbf4(void * marioPtr);
void func_8016d338(void * marioPtr);

void func_801581a4(s32 camId, void * param) {
    u8 * mp = (u8 *)marioGetPtr();
    u32 alpha;
    u8 * data = *(u8 **)((u8 *)param + 0xc);
    u8 * cam = (u8 *)camGetPtr(camId);
    f32 w, h;
    Mtx34 m4, m3, m2, m1;
    Vec3 v2, v1;

    if (!(*(u32 *)(mp + 0x10) & 0x200U)) {
        return;
    }

    w = func_80158814();
    h = func_80158888();

    GXSetNumChans(1);
    {
        s32 src = (*(u32 *)(data + 8) == 0);
        GXSetChanCtrl(4, 0, src, src, 0, 0, 2);
    }

    if (strncmp((const char *)((u8 *)gp + 0x44), lbl_80334e48 + 0x66, 2) == 0) {
        GXColor c = { 0xff, 0xff, 0xff, 0xff };
        GXSetChanMatColor(4, &c);
    } else {
        GXColor c = { 0x00, 0x00, 0x00, 0xff };
        GXSetChanMatColor(4, &c);
    }

    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xa, 0xf, 0xf, 0xf);
    GXSetTevAlphaIn(0, 5, 7, 7, 7);
    GXSetCullMode(0);

    m4[0][0] = *(f32 *)(mp + 0x1364);
    m4[1][0] = *(f32 *)(mp + 0x1368);
    m4[2][0] = *(f32 *)(mp + 0x136c);
    m4[0][1] = *(f32 *)(mp + 0x1370);
    m4[1][1] = *(f32 *)(mp + 0x1374);
    m4[2][1] = *(f32 *)(mp + 0x1378);
    m4[0][2] = *(f32 *)(mp + 0x137c);
    m4[1][2] = *(f32 *)(mp + 0x1380);
    m4[2][2] = *(f32 *)(mp + 0x1384);
    m4[0][3] = 0.0f;
    m4[1][3] = 0.0f;
    m4[2][3] = 0.0f;

    PSMTXScale(m3, w, h, w);
    PSMTXConcat(m4, m3, m4);
    PSMTXRotAxisRad(m2, (Vec3 *)(mp + 0x1370), 0.01745329238474369f * *(f32 *)(data + 4));
    PSMTXConcat(m2, m4, m4);

    PSVECScale(mp + 0x1370, &v1, 1.0f);
    PSVECAdd(mp + 0x5c, &v1, &v2);
    PSMTXTrans(m1, v2.x, v2.y, v2.z);
    PSMTXConcat(m1, m4, m4);

    if (*(u32 *)(mp + 8) & 0x40U) {
        PSMTXCopy((f32 (*)[4])(mp + 0x130c), m4);
        PSMTXScale(
            m3,
            w / (*(f32 *)(mp + 0xbc) * marioGetScale()),
            h / (*(f32 *)(mp + 0xc0) * marioGetScale()),
            w / (*(f32 *)(mp + 0xbc) * marioGetScale())
        );
        PSMTXConcat(m4, m3, m4);
        PSMTXConcat(m4, m2, m4);
    }

    PSMTXConcat((f32 (*)[4])(cam + 0x54), m4, m4);
    GXLoadPosMtxImm(m4, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xb, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xb, 1, 5, 0);
    GXSetLineWidth(0xc, 0);

    {
    alpha = *(u32 *)((u8 *)gp + 0x14) & 0xffU;
    GXBegin(0xa8, 0, 0x18);
    func_8015801c(0, 1, alpha);
    func_8015801c(1, 2, alpha);
    func_8015801c(2, 3, alpha);
    func_8015801c(3, 0, alpha);
    func_8015801c(0, 4, alpha);
    func_8015801c(3, 7, alpha);
    func_8015801c(1, 5, alpha);
    func_8015801c(2, 6, alpha);
    func_8015801c(4, 5, alpha);
    func_8015801c(5, 6, alpha);
    func_8015801c(6, 7, alpha);
    func_8015801c(7, 4, alpha);
    }
    func_80158644();
}

typedef struct {
    u32 unk0;
    f32 * mtx;
    u32 unk8;
    u32 unkc;
} MS948cDst;

typedef struct {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad1[0x98];
} MS948cSrc;

static inline StatusEntry * msFindStatus948c(u32 type) {
    u8 * mp = (u8 *)marioGetPtr();
    StatusEntry * st = *(StatusEntry **)(mp + 0x1300);
    while (st != NULL) {
        if (st->type == type) {
            return st;
        }
        st = st->next;
    }
    return NULL;
}

void func_8015948c(void * arg) {
    StatusEntry * st = msFindStatus948c(0x4000);
    u8 * data;
    MS948cSrc * src;
    MS948cDst * dst;
    s32 n, i;

    data = (st != NULL) ? (u8 *)st->data : NULL;
    src = (MS948cSrc *)(data + 0x18);
    dst = (MS948cDst *)func_80152944(arg);
    n = func_801529c4(arg);

    for (i = 0; i < n; i++) {
        dst->unk0 = 0;
        dst->mtx[10] = 1.0f;
        dst->mtx[5] = 1.0f;
        dst->mtx[0] = 1.0f;
        dst->mtx[3] = src->x;
        dst->mtx[7] = src->y;
        dst->mtx[11] = src->z;
        dst->unk8 = 0;
        dst++;
        src++;
    }
}

s32 func_80166c54(s32 flag) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 dist, height;
    Vec3 start, dir, hitPos, tmp, hitPos2;
    f32 len;

    func_80166b34(&dist, &height);

    switch (*(s32 *)(mp + 0x3a8)) {
        case 1: {
            u8 * npc = *(u8 **)(mp + 0x3a4);
            f32 w = func_801318f8();
            f32 npcR = func_801c38b4(npc);
            f32 h = func_801318bc();

            PSVECScale(mp + 0x1370, &tmp, 0.5f * h);
            PSVECAdd(mp + 0x5c, &tmp, &start);
            dir.x = *(f32 *)(mp + 0x1370);
            dir.y = *(f32 *)(mp + 0x1374);
            dir.z = *(f32 *)(mp + 0x1378);
            len = 0.5f * w + npcR;

            if (func_80133000(&start, &dir, &hitPos, 0, &len)) {
                f32 d1;
                hitPos2 = hitPos;
                PSVECSubtract(npc + 0x2a0, &hitPos2, &tmp);
                d1 = PSVECDotProduct(mp + 0x1370, &tmp);
                dir.x = -*(f32 *)(mp + 0x1370);
                dir.y = -*(f32 *)(mp + 0x1374);
                dir.z = -*(f32 *)(mp + 0x1378);
                len = 0.5f * w + npcR;
                if (func_80133000(&start, &dir, &hitPos, 0, &len)) {
                    PSVECSubtract(&hitPos2, &hitPos, &tmp);
                    if (PSVECDotProduct(mp + 0x1370, &tmp) >= npcR) {
                        PSVECScale(mp + 0x1370, &tmp, npcR + d1);
                        PSVECSubtract(npc + 0x2a0, &tmp, &tmp);
                        func_801d1b9c(npc, &tmp);
                    } else {
                        PSVECSubtract(npc + 0x2a0, &hitPos, &tmp);
                        PSVECScale(mp + 0x1370, &tmp, PSVECDotProduct(mp + 0x1370, &tmp));
                        PSVECSubtract(npc + 0x2a0, &tmp, &tmp);
                        func_801d1b9c(npc, &tmp);
                    }
                } else {
                    PSVECScale(mp + 0x1370, &tmp, npcR + d1);
                    PSVECSubtract(npc + 0x2a0, &tmp, &tmp);
                    func_801d1b9c(npc, &tmp);
                }
                *(u32 *)(*(u8 **)(mp + 0x3a4) + 0x10) |= 0x8000U;
                marioDropCatch();
            } else {
                f32 hh = height;
                f32 dd = dist;
                f32 vy, vx, ang;
                marioGetPtr();
                vy = (f32)sqrt(2744.0f * hh);
                vx = (173.0f * dd) / 75.03851318359375f;
                ang = func_80150688(*(f32 *)(mp + 0x184));
                if (!marioCheck3d()) {
                    if (*(s32 *)(mp + 0x1360) == 1 || *(s32 *)(mp + 0x1360) == 2) {
                        ang = reviseAngle(180.0f + ang);
                    }
                }
                func_801bc7cc(*(void **)(mp + 0x3a4), ang, vx, vy);
            }

            *(void **)(mp + 0x3a4) = NULL;
            if (flag) {
                *(s32 *)(mp + 0x3ac) = 3;
                marioChgPose(lbl_803355d0);
            } else {
                *(s32 *)(mp + 0x3ac) = 0;
            }
            spsndSFXOn_3D(lbl_80427c08[*(s8 *)(mp + 0x38)], mp + 0x5c);
            break;
        }
        case 2: {
            u8 * mobj = *(u8 **)(mp + 0x3a4);
            f32 hh = height;
            f32 dd = dist;
            f32 vy, vx, grav;
            marioGetPtr();
            vy = (f32)sqrt(2744.0f * hh) * 1.5f;
            vx = ((173.0f * dd) / 75.03851318359375f) / 60.0f;
            vy = vy / 60.0f;
            grav = -0.38111111521720886f;
            if (*(u32 *)marioGetPtr() & 0x02000000U) {
                vx *= 0.4f;
                vy *= 0.39f;
                grav *= 0.41f;
            }
            *(u16 *)(mobj + 2) = (u16)marioCheck3d();
            *(f32 *)(mobj + 0x40) = vx;
            *(f32 *)(mobj + 0x44) = func_80150688(*(f32 *)(mp + 0x184));
            *(u16 *)mobj &= ~0x10U;
            func_80144de4(mobj + 0x4c, vy, grav, 0.0f, 0.0f);
            *(f32 *)(mobj + 0x8c) = vy;
            *(f32 *)(mobj + 0x80) = *(f32 *)(mobj + 0x34);
            *(f32 *)(mobj + 0x84) = *(f32 *)(mobj + 0x38);
            *(f32 *)(mobj + 0x88) = *(f32 *)(mobj + 0x3c);
            *(u16 *)mobj = (u16)((*(u16 *)mobj | 0x1001U) & ~4U);
            *(void **)(mp + 0x3a4) = NULL;
            if (flag) {
                *(s32 *)(mp + 0x3ac) = 3;
                marioChgPose(lbl_803355d0);
            } else {
                *(s32 *)(mp + 0x3ac) = 0;
            }
            spsndSFXOn_3D(lbl_803355d0 + 4, mp + 0x5c);
            break;
        }
        case 3: {
            u8 * item = *(u8 **)(mp + 0x3a4);
            f32 hh, dd, vy, vx, s, c;
            func_8002e968(item);
            hh = height;
            dd = dist;
            marioGetPtr();
            vy = ((f32)sqrt(2744.0f * hh) * 1.5f) / 60.0f;
            vx = ((173.0f * dd) / 75.03851318359375f) / 60.0f;
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
            *(f32 *)(item + 0x3c) = vx * s;
            *(f32 *)(item + 0x44) = vx * c;
            *(f32 *)(item + 0x40) = vy;
            *(f32 *)(item + 0x58) = vy;
            *(void **)(mp + 0x3a4) = NULL;
            if (flag) {
                *(s32 *)(mp + 0x3ac) = 3;
                marioChgPose(lbl_803355d0);
            } else {
                *(s32 *)(mp + 0x3ac) = 0;
            }
            spsndSFXOn_3D(lbl_80427c08[*(s8 *)(mp + 0x38)], mp + 0x5c);
            break;
        }
        default:
            return 0;
    }
    return 0;
}

void func_80167ea0(void * fairyPtr) {
    u8 * fairy = (u8 *)fairyPtr;
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 target, off, dir, tmp;
    f32 s, c, rad, spd;

    sincosf(*(f32 *)(mp + 0x170), &s, &c);
    rad = func_80167ca0(7);
    off.x = s * rad;
    off.z = -c * rad;
    off.y = 0.0f;

    if (*(u16 *)(fairy + 2) & 1U) {
        *(u16 *)(fairy + 2) &= ~1U;
        if (strcmp(*(const char **)(fairy + 0x10), lbl_803355d0 + 0x2a) != 0) {
            fairySetAnim(fairy, lbl_803355d0 + 0x2f);
        }
        *(f32 *)(fairy + 0xb0) = *(f32 *)(fairy + 0x48);
        *(f32 *)(fairy + 0xb4) = *(f32 *)(fairy + 0x4c);
        *(f32 *)(fairy + 0xb8) = *(f32 *)(fairy + 0x50);
        *(s32 *)(fairy + 0x30) = 0;
        *(f32 *)(fairy + 0x34) = 0.0f;
    }

    *(f32 *)(fairy + 0x34) += marioGameGetSpeedScale();

    {
        const char * anim = *(const char **)(fairy + 0x10);
        if (strcmp(anim, lbl_803355d0 + 0x2f) == 0 ||
            strcmp(anim, lbl_803355d0 + 0x34) == 0) {
        f32 v13 = func_80167ca0(0xd);
        f32 v8 = func_80167ca0(8);
        f32 t = ((2.0f * v8) / 3.0f) / v13;
        if (*(f32 *)(fairy + 0x34) >= t) {
            spd = func_80167ca0(0xd);
        } else {
            spd = (*(f32 *)(fairy + 0x34) * func_80167ca0(0xd)) / t;
        }
        } else {
            spd = func_80167ca0(0xf);
        }
    }

    spd *= marioGameGetSpeedScale();

    if (PSVECDistance(fairy + 0x48, mp + 0x5c) > 500.0f) {
        PSVECSubtract(fairy + 0x48, mp + 0x5c, &tmp);
        PSVECNormalize(&tmp, &tmp);
        PSVECScale(&tmp, &tmp, 500.0f);
        PSVECAdd(mp + 0x5c, &tmp, fairy + 0x48);
    }

    PSVECAdd(fairy + 0x60, &off, &target);

    if (*(s32 *)(mp + 0x3ac) == 4 && strcmp(*(const char **)(mp + 0x1c), lbl_803355d0 + 0x39) == 0) {
        f32 d1 = PSVECDistance(fairy + 0x48, &target);
        f32 d2 = PSVECDistance(fairy + 0xb0, &target);
        if (0.75f * d2 > d1) {
            if (*(u16 *)(mp + 0x2c) == 0) {
                marioChgPose(lbl_803355d0 + 0x3f);
                *(s32 *)(mp + 0x3ac) = 0;
            }
            if (*(u16 *)(mp + 0x2c) == 0x45 || *(u16 *)(mp + 0x2c) == 0x46) {
                marioChgPose(lbl_803355d0 + 0x45);
                *(s32 *)(mp + 0x3ac) = 0;
            }
        }
    }

    if (PSVECDistance(fairy + 0x48, &target) <= spd) {
        *(f32 *)(fairy + 0x48) = target.x;
        *(f32 *)(fairy + 0x4c) = target.y;
        *(f32 *)(fairy + 0x50) = target.z;
    } else {
        PSVECSubtract(&target, fairy + 0x48, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, spd);
        PSVECAdd(fairy + 0x48, &dir, fairy + 0x48);
    }

    if (strcmp(*(const char **)(fairy + 0x10), lbl_803355d0 + 0x2a) == 0 && func_8011ea48(fairy)) {
        fairySetAnim(fairy, lbl_803355d0 + 0x49);
    }

    switch (*(s32 *)(fairy + 0x30)) {
        case 0:
            if (11.0f * func_80167ca0(0xd) > PSVECDistance(fairy + 0x48, &target)) {
                if (strcmp(*(const char **)(fairy + 0x10), lbl_803355d0 + 0x2f) == 0) {
                    fairySetAnim(fairy, lbl_803355d0 + 0x34);
                } else {
                    fairySetAnim(fairy, lbl_803355d0 + 0x4e);
                }
                *(s32 *)(fairy + 0x30) += 1;
            }
            break;
        case 1:
            *(f32 *)(fairy + 0x94) -= 8.181818008422852f * marioGameGetSpeedScale();
            if (*(f32 *)(fairy + 0x94) <= 0.0f) {
                Vec3 z1 = { 0.0f, 0.0f, 0.0f };
                Vec3 z2 = { 0.0f, 0.0f, 0.0f };
                *(Vec3 *)(fairy + 0x98) = z1;
                *(Vec3 *)(fairy + 0x8c) = z2;
                *(s32 *)(fairy + 0x30) = 10;
            }
            break;
        case 10: {
            const char * anim = *(const char **)(fairy + 0x10);
            if ((strcmp(anim, lbl_803355d0 + 0x34) == 0 ||
                 strcmp(anim, lbl_803355d0 + 0x4e) == 0) &&
                !func_8011ea48(fairy)) {
                break;
            }
        }
            *(s32 *)(fairy + 0xcc) = 0;
            fairyEnterRunMode(fairy, 2);
            break;
    }
}

void func_8016bbf4(void * marioPtr) {
    u8 * mp = (u8 *)marioPtr;
    f32 prevT;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        if (*(u16 *)(mp + 0x2e) == 0x4a) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            marioSetFallPara();
            *(u32 *)mp |= 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
        }
        func_80144ebc(mp + 0xcd8);
        if (*(u16 *)(mp + 0x2e) == 0xa && *(f32 *)(mp + 0xcf4) <= 0.0f && (*(u32 *)mp & 0x00010000U)) {
            marioSetFallPara();
            *(u32 *)mp = (*(u32 *)mp & ~0x00010000U) | 0x00020000U;
            *(f32 *)(mp + 0x104) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x108) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x10c) = *(f32 *)(mp + 0x64);
        }
        *(u32 *)(mp + 4) |= 0x20U;
        *(u32 *)mp |= 0x80U;
        *(u32 *)(mp + 4) |= 0x20100000U;
        if ((s32)*(u8 *)(mp + 0x38) == 1) {
            marioChgPose(lbl_803355d0 + 0xe2);
        } else {
            marioChgPose(lbl_803355d0 + 0x87);
        }
        {
            Vec3 z1 = { 0.0f, 0.0f, 0.0f };
            Vec3 z2 = { 0.0f, 0.0f, 0.0f };
            *(s32 *)(mp + 0x3c) = 10;
            *(f32 *)(mp + 0x44) = 0.0f;
            *(Vec3 *)(mp + 0xa4) = z1;
            *(Vec3 *)(mp + 0xb0) = z2;
        }
        {
            u8 * fairy = (u8 *)fairyItemIdToPtr(0xe6);
            void * eff;
            f32 sc;
            fairySetAnim(fairy, lbl_803355d0 + 0x57);
            *(u16 *)fairy |= 0x10U;
            eff = effNameToPtr(lbl_803355d0 + 0xe8);
            if (eff != NULL) {
                effDelete(eff);
            }
            sc = lbl_80427e98[*(s8 *)(mp + 0x38)] * marioGetScale();
            eff = func_800cfe98(0, *(f32 *)(mp + 0x5c), 0.5f * func_801318bc() + *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), sc);
            effSetName(eff, lbl_803355d0 + 0xe8);
            *(s32 *)(mp + 0x368) = spsndSFXOn_3D(lbl_803355d0 + 0xf5, mp + 0x5c);
            func_8012ca58();
        }
    }

    spsndSetSfxPlayerPos(*(s32 *)(mp + 0x368), mp + 0x5c);
    if (!(*(u32 *)(mp + 4) & 0x00400000U) && *(s32 *)(mp + 0x1c4) != 0) {
        func_80148c28(mp, 0, 0);
    }

    prevT = *(f32 *)(mp + 0x44);
    *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
    if (prevT <= 30.0f && *(f32 *)(mp + 0x44) > 30.0f) {
        func_8012caec();
    }

    if (*(f32 *)(mp + 0x44) <= 30.0f) {
        *(f32 *)(mp + 0xb4) = (720.0f * *(f32 *)(mp + 0x44)) / 30.0f;
    } else if (*(f32 *)(mp + 0x44) < 60.0f) {
        *(f32 *)(mp + 0xb4) = intplGetValue(4, (s32)(*(f32 *)(mp + 0x44) - 30.0f), 0x1e, 0.0f, 360.0f);
    } else {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0xb0) = z;
        if (*(u32 *)(mp + 4) & 0x00400000U) {
            marioChgMot(0x46);
        } else if (*(s32 *)(mp + 0x1c4) != 0) {
            if (*(f32 *)(mp + 0x148) > 0.0f) {
                marioChgMot(1);
            } else {
                marioChgMot(0);
            }
        } else if (*(u32 *)(mp + 4) & 0x100U) {
            func_80113524();
        } else if (*(u32 *)mp & 0x00010000U) {
            marioChgMot2(3);
            marioChgPose(lbl_803355d0 + 0x87);
        } else {
            marioChgMot2(10);
            marioChgPose(lbl_803355d0 + 0x8c);
        }
        *(u16 *)fairyItemIdToPtr(0xe6) &= ~0x10U;
    }
}

void func_8016d338(void * marioPtr) {
    u8 * mp = (u8 *)marioPtr;
    u8 * fairy;
    s32 hitGround = 0;
    Vec3 v;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(s32 *)(mp + 0x378) = 0;
    }

    fairy = (u8 *)fairyItemIdToPtr(0xe1);

    if (*(s32 *)(mp + 0x378) == 0) {
        f32 v1 = 7.0f;
        f32 v2 = -0.7f;
        if (*(u32 *)mp & 0x02000000U) {
            v1 *= 0.48f;
            v2 *= 0.48f;
        }
        func_80144bbc(v1, v2, 0.0f, 0.0f);
        marioChgPose(lbl_803355d0 + 0x87);
        func_80174fec();
        *(s32 *)(mp + 0x378) += 1;
    } else if (*(s32 *)(mp + 0x378) == 1) {
        func_801444d0(mp + 0xcd8);
        if (*(f32 *)(mp + 0xcd8) >= *(f32 *)(mp + 0xcdc)) {
            marioSetFallPara();
            marioChgPose(lbl_803355d0 + 0x8c);
            *(s32 *)(mp + 0x378) += 1;
        } else {
            PSVECScale(mp + 0x1370, &v, *(f32 *)(mp + 0xce0));
            PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
        }
    } else if (*(s32 *)(mp + 0x378) == 2) {
        func_801442b4(mp + 0xcd8);
        PSVECScale(mp + 0x1370, &v, *(f32 *)(mp + 0xce0));
        PSVECAdd(mp + 0x8c, &v, mp + 0x8c);
        if (PSVECDotProduct(mp + 0x1370, mp + 0x8c) < 0.0f) {
            Vec3 z = { 0.0f, 0.0f, 0.0f };
            *(Vec3 *)(mp + 0x8c) = z;
            marioChgPose(lbl_803355d0 + 0x53);
            *(s32 *)(mp + 0x378) = 10;
        } else if ((*(u32 *)(mp + 4) & 0x100U) && *(s32 *)(mp + 0x3c) == 2) {
            f32 d = PSVECDotProduct(mp + 0x1370, mp + 0x8c);
            PSVECScale(mp + 0x1370, &v, d);
            PSVECAdd(mp + 0x5c, &v, mp + 0x5c);
            {
                Vec3 z = { 0.0f, 0.0f, 0.0f };
                *(Vec3 *)(mp + 0x8c) = z;
            }
            func_8013c084(1);
            if (!(*(u32 *)(mp + 4) & 0x100U)) {
                hitGround = 1;
            }
            *(s32 *)(mp + 0x378) = 10;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(u16 *)fairy &= ~0x10U;
            fairySetAnim(fairy, lbl_803355d0 + 0x133);
            animPoseSetLocalTimeRate(*(s32 *)(fairy + 0xc), 2.0f);
            *(f32 *)(fairy + 0xb0) = *(f32 *)(fairy + 0x48);
            *(f32 *)(fairy + 0xb4) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(fairy + 0xb8) = *(f32 *)(fairy + 0x50);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
        case 1:
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) >= 15.0f) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0x60);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0x64);
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0x68);
                fairySetAnim(fairy, lbl_803355d0 + 0x53);
                animPoseSetLocalTimeRate(*(s32 *)(fairy + 0xc), 1.0f);
                fairyEnterRunMode(fairy, 2);
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                f32 t = *(f32 *)(mp + 0x44) / 15.0f;
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (*(f32 *)(fairy + 0x60) - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (*(f32 *)(fairy + 0x64) - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (*(f32 *)(fairy + 0x68) - *(f32 *)(fairy + 0xb8));
            }
            break;
        case 2:
            if (*(s32 *)(mp + 0x378) == 10) {
                if (*(u32 *)(mp + 0xc) & 0x00100000U) {
                    *(u32 *)(mp + 0xc) &= ~0x00100000U;
                    marioChgMot(0x47);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 0xc) & 0x00200000U) {
                    *(u32 *)(mp + 0xc) &= ~0x00200000U;
                    marioChgMot(0x48);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 0xc) & 0x10U) {
                    *(u32 *)(mp + 0xc) &= ~0x10U;
                    marioChgMot(0x13);
                } else if (*(u32 *)(mp + 4) & 0x00400000U) {
                    marioChgMot(0x46);
                } else if (*(u32 *)(mp + 4) & 0x100U) {
                    func_80113524();
                } else if (hitGround) {
                    Vec3 pos = *(Vec3 *)(mp + 0x5c);
                    if (func_801361ac(&pos, 1.0f)) {
                        marioChgMot(0);
                    } else {
                        marioChgMot(10);
                        marioSetFallPara();
                    }
                } else {
                    marioChgMot(0);
                }
            }
            break;
    }
}


/* === Batch 2: 8 mario_status functions === */
extern void animPoseMain(s32);
extern void animPoseDrawMtx(s32, void *, s32, f32, f32);
extern f32 func_801317a0(void);
extern s32 func_801be14c(void *, void *);
extern s32 marioGetPaneForPos(void *);
extern f32 marioGetHitboxWidthRaw(void);
extern s32 hitCheckVecFilter(void *, s32 (*)(void *, void *));
extern void hitGetMapEntryBbox(s32, void *, void *);
extern f64 cos(f64);
extern s32 marioCalcDamageToEnemy(s32, s32);
extern void func_801c7f68(s32, void *, s32, s32, s32, s32);
extern f32 func_801c38a4(void *);
extern void func_801b4fcc(void *, void *);
extern void func_801c8b44(void *);
extern void func_801299f8(void);
extern const char lbl_80335410[];

void func_80163a74(s32 camId, void * param);
s32 func_80164730(void * marioPtr, void * outPos, f32 radius);
void func_8015da20(void * arg);
void func_8015e604(s32 camId, void * param);

void func_8015c018(void * arg);
void func_80166618(void * fairyPtr);
s32 func_80163788(u8 * p, s32 cmd);

void func_80163a74(s32 camId, void * param) {
    u8 * p = (u8 *)param;
    u8 * mp = (u8 *)marioGetPtr();
    Mtx34 m4, m3, m2, m1;
    Vec3 v2, v1;
    f32 sc, ang;

    (void)camId;
    if (func_80130ed8(0) <= 0 && func_80130ed8(1) != 0) {
        return;
    }

    m4[0][0] = *(f32 *)(mp + 0x1364);
    m4[1][0] = *(f32 *)(mp + 0x1368);
    m4[2][0] = *(f32 *)(mp + 0x136c);
    m4[0][1] = *(f32 *)(mp + 0x1370);
    m4[1][1] = *(f32 *)(mp + 0x1374);
    m4[2][1] = *(f32 *)(mp + 0x1378);
    m4[0][2] = *(f32 *)(mp + 0x137c);
    m4[1][2] = *(f32 *)(mp + 0x1380);
    m4[2][2] = *(f32 *)(mp + 0x1384);
    m4[0][3] = 0.0f;
    m4[1][3] = 0.0f;
    m4[2][3] = 0.0f;

    if (*(u16 *)p & 0x0800U) {
        sc = 0.8f * *(f32 *)(p + 0x1c);
    } else {
        sc = 2.0f * *(f32 *)(p + 0x1c);
    }
    PSMTXScale(m3, sc, sc, sc);
    PSMTXConcat(m4, m3, m4);

    {
        f32 a = *(f32 *)(p + 0x48);
        s32 flip = (a >= 90.0f && a <= 270.0f);
        PSMTXScale(m3, 1.0f, 1.0f, flip ? -1.0f : 1.0f);
        PSMTXConcat(m3, m4, m4);
    }

    if (marioCheck3d() == 1 && (*(s32 *)(mp + 0x1360) == 2 || *(s32 *)(mp + 0x1360) == 3)) {
        PSMTXScale(m3, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(m3, m4, m4);
    }

    ang = func_801504e8(*(f32 *)(p + 0x48) - *(f32 *)(mp + 0x170));
    if (marioCheck3d() == 1) {
        if (*(s32 *)(mp + 0x1360) == 1) {
            PSMTXRotRad(m1, 'y', 0.01745329238474369f * ang);
        } else if (*(s32 *)(mp + 0x1360) == 2) {
            Vec3 axis = { -1.0f, 0.0f, 0.0f };
            PSMTXRotAxisRad(m1, &axis, 0.01745329238474369f * ang);
        } else {
            PSMTXRotAxisRad(m1, mp + 0x1370, 0.01745329238474369f * ang);
        }
    } else {
        PSMTXRotAxisRad(m1, mp + 0x1370, 0.01745329238474369f * ang);
    }
    PSMTXConcat(m1, m4, m4);

    {
        f32 yoff = -2.2f;
        if (*(u16 *)p & 0x0800U) {
            yoff = 0.4f * yoff;
        }
        PSVECScale(mp + 0x1370, &v1, yoff);
    }
    PSVECAdd(p + 0x34, &v1, &v2);
    PSMTXTrans(m2, v2.x, v2.y, v2.z);
    PSMTXConcat(m2, m4, m4);

    if ((*(u16 *)p & 0x100U) && !marioCheck3d()) {
        GXSetZScaleOffset(0.1f, 0.0f);
    }
    if (!(*(u16 *)p & 0x200U)) {
        animPoseMain(*(s32 *)(p + 0xc));
    }
    animPoseDrawMtx(*(s32 *)(p + 0xc), m4, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(p + 0xc), m4, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(p + 0xc), m4, 3, 0.0f, 1.0f);
    if ((*(u16 *)p & 0x100U) && !marioCheck3d()) {
        GXSetZScaleOffset(1.0f, 0.0f);
    }
}

s32 func_80164730(void * marioPtr, void * outPos, f32 radius) {
    u8 * mp = (u8 *)marioPtr;
    f32 * out = (f32 *)outPos;
    f32 heights[8];
    Vec3 start, dir, hitPos, hitNorm, basePos, tmp;
    f32 charOff[4] = { 10.0f, 5.0f, 0.0f, 10.0f };
    f32 s, c, len;
    f32 dist, maxLen, maxH, y;
    f32 bestDist, bestY;
    s32 count, i, hit;

    dist = 0.5f * func_801317a0();
    if (*(u32 *)mp & 0x02000000U) {
        dist += 0.4f * charOff[*(s8 *)(mp + 0x38)];
    } else {
        dist += charOff[*(s8 *)(mp + 0x38)];
    }

    maxLen = 2.0f * radius + dist;
    maxH = (5.0f + *(f32 *)(mp + 0x198)) * *(f32 *)(mp + 0xc0);

    count = 0;
    {
        f32 * hp = heights;
        for (y = 10.0f; y < maxH; y += 25.0f) {
            *hp++ = y;
            count++;
        }
    }

    sincosf(func_80150688(*(f32 *)(mp + 0x180)), &s, &c);
    PSVECScale(mp + 0x1364, &dir, s);
    PSVECScale(mp + 0x137c, &tmp, c);
    PSVECAdd(&dir, &tmp, &dir);

    bestDist = -1.0f;
    for (i = count - 1; i >= 0; i--) {
        PSVECScale(mp + 0x1370, &tmp, heights[i]);
        PSVECAdd(mp + 0x5c, &tmp, &start);
        len = maxLen;
        hit = func_80133000(&start, &dir, &hitPos, (s32)&hitNorm, &len);
        if (!hit) {
            break;
        }
        if (bestDist < 0.0f) {
            bestDist = len;
            bestY = heights[i];
        }
    }

    if (hit) {
        dist = bestDist - radius;
    } else {
        bestY = heights[i];
    }

    PSVECScale(mp + 0x1364, &tmp, s * (0.5f * radius + dist));
    PSVECAdd(mp + 0x5c, &tmp, &start);
    PSVECScale(mp + 0x137c, &tmp, c * (0.5f * radius + dist));
    PSVECAdd(&start, &tmp, &start);
    basePos = start;
    PSVECScale(mp + 0x1370, &tmp, 1.0f + bestY);
    PSVECAdd(&start, &tmp, &start);
    PSVECScale(mp + 0x1370, &dir, -1.0f);
    len = 10.0f + bestY;
    if (!func_80133000(&start, &dir, &hitPos, 0, &len)) {
        out[0] = basePos.x;
        out[1] = basePos.y;
        out[2] = basePos.z;
        return 0;
    }
    out[0] = hitPos.x;
    out[1] = hitPos.y;
    out[2] = hitPos.z;
    return 1;
}

static inline s32 _checkNpcTalkable_8015da20(u8 * npc) {
    if (*(void **)(npc + 0x6c4) != NULL) {
        return (((s32 (*)(void *))(*(void **)(npc + 0x6c4)))(npc) != 0);
    }
    if (*(s32 *)(npc + 0x2f8) == 1) {
        return 1;
    }
    if (*(s32 *)(npc + 0x2f8) == 2) {
        s32 t = *(s32 *)(npc + 0x620);
        if (t == 0x2b) return 1;
        if (t == 0x2d) return 1;
        if (t == 0x2f) return 1;
        if (t == 0x2a) return 1;
    }
    return 0;
}

void func_8015da20(void * arg) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * npc = npcGetEntries();
    s32 maxNpc = npcGetMaxEntries();
    u8 * p = (u8 *)arg;
    s32 closeY;
    Vec3 diff, pCenter, mCenter;
    u8 * best1;
    u8 * best2;
    f32 bestDist1, bestDist2, radius1;
    s32 i;

    marioCheck3d();
    if (*(s32 *)(p + 0xc) != 0) {
        return;
    }

    closeY = 0;
    if (__fabsf(*(f32 *)(mp + 0x60) - *(f32 *)(p + 0x18)) < 50.0f) {
        closeY = 1;
    }

    pCenter.x = *(f32 *)(p + 0x14);
    pCenter.y = 0.5f * *(f32 *)(p + 0x74) + *(f32 *)(p + 0x18);
    pCenter.z = *(f32 *)(p + 0x1c);

    mCenter.x = *(f32 *)(mp + 0x5c);
    mCenter.y = 0.5f * func_801318bc() + *(f32 *)(mp + 0x60);
    mCenter.z = *(f32 *)(mp + 0x64);

    best1 = NULL;
    best2 = NULL;
    bestDist1 = 10000.0f;
    bestDist2 = 10000.0f;
    radius1 = 0.5f * *(f32 *)(p + 0x70) + 50.0f;

    for (i = 0; i < maxNpc; i++, npc += 0x748) {
        u32 flags = *(u32 *)(npc + 8);
        if (!(flags & 1U)) {
            continue;
        }
        if (flags & 0x00400000U) {
            continue;
        }
        if (!(flags & 0x00080000U)) {
            if (!func_801be14c(mp, npc)) {
                if (marioCheck3d() == 1) {
                    continue;
                }
            } else {
                if (!marioCheck3d()) {
                    continue;
                }
            }
        }
        if (*(s32 *)(npc + 0x338) == *(s32 *)(mp + 0x18)) {
            continue;
        }
        if (!_checkNpcTalkable_8015da20(npc)) {
            continue;
        }

        if (*(s32 *)(mp + 0x1550) != marioGetPaneForPos(npc + 0x2a0)) {
            if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                continue;
            }
        }

        PSVECSubtract(&pCenter, npc + 0x2a0, &diff);
        if (!marioCheck3d()) {
            diff.z = 0.0f;
        }
        {
            f32 d = PSVecMag(&diff);
            if (d <= radius1 && d < bestDist1) {
                best1 = npc;
                bestDist1 = d;
            }
        }

        if (closeY) {
            PSVECSubtract(&mCenter, npc + 0x2a0, &diff);
            if (!marioCheck3d()) {
                diff.z = 0.0f;
            }
            {
                f32 d = PSVecMag(&diff);
                if (d <= 100.0f && d < bestDist2) {
                    best2 = npc;
                    bestDist2 = d;
                }
            }
        }
    }

    if (best1 != NULL) {
        *(void **)(p + 0xd4) = best1;
        func_8015b184(p, 10);
    } else if (best2 != NULL) {
        *(void **)(p + 0xd4) = best2;
        func_8015b184(p, 10);
    }
}

void func_8015e604(s32 camId, void * param) {
    u8 * p = (u8 *)param;
    u8 * mp = (u8 *)marioGetPtr();
    Mtx34 m4, m3, m2, m1;
    Vec3 quatUp;
    f32 ang, extra;

    (void)camId;
    if (!(*(u32 *)(mp + 0x10) & 0x8000U)) {
        return;
    }

    if (*(s32 *)(p + 0xc) == 0x28) {
        PSMTXQuat(m4, p + 0xb4);
        quatUp.x = m4[0][1];
        quatUp.y = m4[1][1];
        quatUp.z = m4[2][1];
    } else {
        m4[0][0] = *(f32 *)(p + 0x7c);
        m4[1][0] = *(f32 *)(p + 0x80);
        m4[2][0] = *(f32 *)(p + 0x84);
        m4[0][1] = *(f32 *)(p + 0x88);
        m4[1][1] = *(f32 *)(p + 0x8c);
        m4[2][1] = *(f32 *)(p + 0x90);
        m4[0][2] = *(f32 *)(p + 0x94);
        m4[1][2] = *(f32 *)(p + 0x98);
        m4[2][2] = *(f32 *)(p + 0x9c);
        m4[0][3] = 0.0f;
        m4[1][3] = 0.0f;
        m4[2][3] = 0.0f;
    }

    PSMTXScale(m2, 2.0f * *(f32 *)(p + 0x44), 2.0f * *(f32 *)(p + 0x48), 2.0f * *(f32 *)(p + 0x4c));
    PSMTXConcat(m4, m2, m4);

    {
        f32 a = func_801504e8(*(f32 *)(p + 0x58));
        s32 flip = (a >= 90.0f && a <= 270.0f);
        PSMTXScale(m2, 1.0f, 1.0f, flip ? -1.0f : 1.0f);
        PSMTXConcat(m4, m2, m4);
    }

    if (marioCheck3d() == 1 && *(s32 *)(p + 0xa0) == 1) {
        PSMTXScale(m2, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(m4, m2, m4);
    }

    ang = func_801504e8(*(f32 *)(p + 0x58) - *(f32 *)(mp + 0x170));
    {
        u8 * mp2 = (u8 *)marioGetPtr();
        u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp2 + 0x120));
        if (!marioCheck3d()) {
            extra = 90.0f;
        } else {
            switch (*(s32 *)(mp2 + 0x1360)) {
                case 0:
                case 1:
                    extra = 90.0f - (angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(p + 0x14), *(f32 *)(p + 0x1c)) - *(f32 *)(mp2 + 0x170));
                    break;
                default:
                    extra = 90.0f;
                    break;
            }
        }
    }

    ang = *(f32 *)(p + 0x60) * extra + ang;
    if (*(s32 *)(p + 0xc) == 0x28) {
        PSMTXRotAxisRad(m1, &quatUp, 0.01745329238474369f * ang);
    } else {
        PSMTXRotAxisRad(m1, p + 0x88, 0.01745329238474369f * ang);
    }
    PSMTXConcat(m1, m4, m4);

    if (*(s32 *)(p + 0xc) == 0x28) {
        PSMTXTrans(m3, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3c), *(f32 *)(p + 0x40));
    } else {
        PSMTXTrans(m3, *(f32 *)(p + 0x14), *(f32 *)(p + 0x18), *(f32 *)(p + 0x1c));
    }
    PSMTXConcat(m3, m4, m4);

    animPoseDrawMtx(*(s32 *)(p + 8), m4, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(p + 8), m4, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(p + 8), m4, 3, 0.0f, 1.0f);
}

typedef struct {
    u8 pad0[0xc];
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 length;
    u8 pad1[4];
} MSHitQuery;

void func_80160048(Vec3 * posPtr) {
    f32 * pos = (f32 *)posPtr;
    u8 * mp = (u8 *)marioGetPtr();
    f32 s, c, w;
    MSHitQuery hit;
    Vec3 base;
    Vec3 bboxMin, bboxMax;
    Vec3 bboxMin2, bboxMax2;

    sincosf(reviseAngle(*(f32 *)(mp + 0x170) - 90.0f), &s, &c);
    w = marioGetHitboxWidthRaw();

    base.x = pos[0];
    base.y = 1.0f + pos[1];
    base.z = pos[2];

    hit.start = base;
    {
        Vec3 d = { 0.0f, 0.0f, 0.0f };
        d.x = s;
        d.z = c;
        hit.dir = d;
    }
    hit.length = 10000.0f;

    if (!hitCheckVecFilter(&hit, func_80160010)) {
        hit.start.x = base.x - 0.5f * (s * w);
        hit.start.y = base.y;
        hit.start.z = base.z - 0.5f * (c * w);
        {
            Vec3 d = { 0.0f, 0.0f, 0.0f };
            d.x = s;
            d.z = c;
            hit.dir = d;
        }
        hit.length = w;
        if (hitCheckVecFilter(&hit, func_80160010)) {
            pos[0] = hit.hitPos.x - s * w;
            pos[2] = hit.hitPos.z - c * w;
        } else {
            hitGetMapEntryBbox(0, &bboxMin, &bboxMax);
            if (__fabsf(pos[0] - bboxMin.x) <= 50.0f) {
                pos[0] += 50.0f;
            }
        }
    } else {
        hit.start = base;
        {
            Vec3 d = { 0.0f, 0.0f, 0.0f };
            d.x = -s;
            d.z = -c;
            hit.dir = d;
        }
        hit.length = 10000.0f;
        if (!hitCheckVecFilter(&hit, func_80160010)) {
            hit.start.x = base.x + 0.5f * (s * w);
            hit.start.y = base.y;
            hit.start.z = base.z + 0.5f * (c * w);
            {
                Vec3 d = { 0.0f, 0.0f, 0.0f };
                d.x = -s;
                d.z = -c;
                hit.dir = d;
            }
            hit.length = w;
            if (hitCheckVecFilter(&hit, func_80160010)) {
                pos[0] = hit.hitPos.x + s * w;
                pos[2] = hit.hitPos.z + c * w;
            } else {
                hitGetMapEntryBbox(0, &bboxMin2, &bboxMax2);
                if (__fabsf(pos[0] - bboxMax2.x) <= 50.0f) {
                    pos[0] -= 50.0f;
                }
            }
        }
    }
}

void func_8015c018(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * npc = *(u8 **)(p + 0xd4);
    f32 maxSpd = 8.0f * marioGameGetSpeedScale();
    s32 track;

    if (!(*(u32 *)(npc + 8) & 1U)) {
        func_8015b184(p, 0);
        return;
    }

    *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) <= 0.0f) {
        func_8015b184(p, 0);
        return;
    }

    if (*(u32 *)p & 0x30U) {
        func_8015b184(p, 0);
        return;
    }

    {
        Vec3 dir;
        dir.x = -(f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x618));
        dir.z = (f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x618));
        dir.y = 0.0f;
        (void)dir;
    }

    track = 1;
    switch (*(s32 *)(npc + 0x49c)) {
        case 0xa3:
        case 0xa4:
        case 0xa5:
        case 0xa6:
        case 0xa7:
            track = 1;
            break;
    }

    if (track) {
        Vec3 pPos, mPos, nPos;
        pPos.x = PSVECDotProduct(p + 0x7c, p + 0x14);
        pPos.y = PSVECDotProduct(p + 0x88, p + 0x14);
        pPos.z = PSVECDotProduct(p + 0x94, p + 0x14);
        mPos.x = PSVECDotProduct(p + 0x7c, mp + 0x5c);
        mPos.y = PSVECDotProduct(p + 0x88, mp + 0x5c);
        mPos.z = PSVECDotProduct(p + 0x94, mp + 0x5c);
        nPos.x = PSVECDotProduct(p + 0x7c, npc + 0x2a0);
        nPos.y = PSVECDotProduct(p + 0x88, npc + 0x2a0);
        nPos.z = PSVECDotProduct(p + 0x94, npc + 0x2a0);
        (void)mPos;

        if (!marioCheck3d()) {
            mPos.z = pPos.z;
            nPos.z = pPos.z;
        }

        if (__fabsf(pPos.y - nPos.y) <= 25.0f) {
            if (distABf(pPos.x, pPos.z, nPos.x, nPos.z) < 0.5f * *(f32 *)(p + 0x70)) {
                s32 dmg = marioCalcDamageToEnemy(0x14, *(s32 *)(npc + 0x4a0));
                s32 is3d = (marioCheck3d() != 0);
                if (*(s32 *)(npc + 0x2f8) != 4 || !(*(u32 *)(npc + 0x46c) & 4U)) {
                    func_801c7f68(is3d, npc, 0xf, dmg, 0, 0);
                }
                *(f32 *)(p + 0x50) = 0.0f;
                func_8015b184(p, 0x14);
                return;
            }
        } else {
            if (distABf(pPos.x, pPos.z, nPos.x, nPos.z) < 0.5f * *(f32 *)(p + 0x70)) {
                *(f32 *)(p + 0x50) = 0.0f;
                func_8015b184(p, 0x14);
                return;
            }
        }

        *(f32 *)(p + 0x50) = maxSpd;
        *(f32 *)(p + 0x54) = angleABf(pPos.x, pPos.z, nPos.x, nPos.z);
    } else {
        *(f32 *)(p + 0x50) += 0.3f;
        if (*(f32 *)(p + 0x50) > maxSpd) {
            *(f32 *)(p + 0x50) = maxSpd;
        }
    }
}

void func_80166618(void * fairyPtr) {
    u8 * fairy = (u8 *)fairyPtr;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * npc = npcGetEntries();
    s32 maxNpc = npcGetMaxEntries();
    u8 * cam5 = (u8 *)camGetPtr(5);
    f32 w = 120.0f;
    f32 halfW, dblW, halfH, dblH;
    s32 i;

    if (*(u32 *)camGetPtr(11) & 0x10000000U) {
        w *= 0.75f;
    }

    w = (w / (f32)(*(u16 *)((u8 *)gp + 0x18))) * __fabsf(*(f32 *)(cam5 + 0xfc) - *(f32 *)(cam5 + 0xf8));
    {
        u8 * cam5b = (u8 *)camGetPtr(5);
        f32 h;
        halfW = 0.5f * w;
        dblW = 2.0f * w;
        h = (120.0f / (f32)(*(u16 *)((u8 *)gp + 0x1a))) * __fabsf(*(f32 *)(cam5b + 0xf0) - *(f32 *)(cam5b + 0xf4));
        halfH = 0.5f * h;
        dblH = 2.0f * h;
    }

    for (i = 0; i < maxNpc; i++, npc += 0x748) {
        s32 flag2ec = *(s32 *)(npc + 0x2ec);
        s32 bestPrio;
        u8 * bestPart;
        u8 * part;

        if (*(u32 *)(npc + 8) & 0x00080000U) {
            flag2ec = (marioCheck3d() != 0);
        }
        if (*(u32 *)(npc + 8) & 0x00400000U) {
            continue;
        }
        bestPrio = -1;
        bestPart = NULL;
        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if (*(s32 *)(mp + 0x1550) != marioGetPaneForPos(npc + 0x2a0)) {
            if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                continue;
            }
        }
        if (func_801c38a4(npc) > dblW) {
            continue;
        }
        if (func_801c38b4(npc) > dblH) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x00040000U) {
            continue;
        }
        if (*(f32 *)(npc + 0x4d8) > 0.0f) {
            continue;
        }

        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
            Vec3 pos;
            if (*(s32 *)(part + 4) <= bestPrio) {
                continue;
            }
            if (*(u32 *)(part + 0x2c) & 1U) {
                continue;
            }
            if (*(u32 *)(part + 0x2c) & 0x10U) {
                continue;
            }
            if (*(u32 *)(part + 0x2c) & 2U) {
                continue;
            }
            if (*(u32 *)(npc + 0xc) & 0x00010000U) {
                if (!(*(u32 *)(part + 0x2c) & 8U)) {
                    if (flag2ec != 0) {
                        continue;
                    }
                } else {
                    flag2ec = 0;
                }
            } else {
                if (!(*(u32 *)(npc + 8) & 0x00080000U) && flag2ec != 0) {
                    continue;
                }
            }
            func_801b4fcc(part, &pos);
            if (pos.x < *(f32 *)(fairy + 0x48) - halfW) {
                continue;
            }
            if (pos.x > *(f32 *)(fairy + 0x48) + halfW) {
                continue;
            }
            if (pos.y < *(f32 *)(fairy + 0x4c) - halfH) {
                continue;
            }
            if (pos.y > *(f32 *)(fairy + 0x4c) + halfH) {
                continue;
            }
            bestPart = part;
            bestPrio = *(s32 *)(part + 4);
        }

        if (bestPart != NULL) {
            func_801c8b44(npc);
        }
    }
}

s32 func_80163788(u8 * p, s32 cmd) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * fairy = (u8 *)fairyItemIdToPtr(0xde);

    switch (cmd) {
        case 2:
            if (!(*(u16 *)p & 0x10U)) {
                break;
            }
        case 3:
        case 11:
            if (*(u32 *)(p + 0x10) != 0xffffffffU) {
                spsndSFXOff(*(s32 *)(p + 0x10));
                *(s32 *)(p + 0x10) = -1;
            }
            if (*(void **)(mp + 0x3a4) == (void *)p) {
                *(void **)(mp + 0x3a4) = NULL;
                func_801299f8();
            }
            if (!(*(u16 *)p & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(p + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(p + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(p + 0x3c);
                {
                    Vec3 one = { 1.0f, 1.0f, 1.0f };
                    *(Vec3 *)(fairy + 0x80) = one;
                }
                {
                    Vec3 zero = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0xa4) = zero;
                }
                *(u16 *)fairy &= ~2U;
                fairySetAnim(fairy, lbl_80335410 + 0x49);
                fairyEnterRunMode(fairy, 2);
            }
            animPoseRelease(*(s32 *)(p + 0xc));
            *(s32 *)(p + 0xc) = -1;
            return 1;
        case 7:
            if (!pouchCheckPixlSelected(0xde) && !(*(u16 *)p & 0x80U)) {
                if (func_801636d4(p, 0)) {
                    return 2;
                }
            }
            break;
        case 8:
            if (pouchCheckPixlSelected(0xde) && (*(u16 *)p & 0x80U)) {
                u8 * f;
                marioGetPtr();
                f = (u8 *)fairyItemIdToPtr(0xde);
                if (*(s32 *)(p + 0x14) < 0x1e) {
                    *(u16 *)f |= 2U;
                }
                fairyEnterRunMode(f, 1);
                *(u16 *)p &= ~0x80U;
            }
            break;
        case 9:
            animPoseSetLocalTimeRate(*(s32 *)(p + 0xc), 1.0f);
            if (*(s32 *)(p + 0x14) < 0x14) {
                if (*(u16 *)p & 0x10U) {
                    u8 * mp2 = (u8 *)marioGetPtr();
                    f32 v1, v2, v5;
                    *(u16 *)(p + 2) = (u16)marioCheck3d();
                    *(f32 *)(p + 0x40) = 0.0f;
                    *(f32 *)(p + 0x44) = func_80150688(*(f32 *)(mp2 + 0x184));
                    *(u16 *)p &= ~0x10U;
                    v1 = -0.05f;
                    v2 = -0.3f;
                    v5 = -10.0f;
                    if (*(u16 *)p & 0x0800U) {
                        v1 *= 0.47f;
                        v2 *= 0.47f;
                        v5 *= 0.47f;
                    }
                    func_80144e44(p + 0x4c, v1, v2, 0.0f, 0.0f, v5);
                    *(u16 *)p = (u16)((*(u16 *)p | 0x1002U) & ~4U);
                    *(void **)(mp + 0x3a4) = NULL;
                    *(s32 *)(mp + 0x3ac) = 0;
                    func_801299f8();
                    *(s32 *)(p + 0x14) = 0x64;
                    *(u16 *)p |= 0x100U;
                } else {
                    *(s32 *)(p + 0x14) = 0x14;
                    *(u16 *)p &= ~0x200U;
                }
            }
            *(u16 *)p |= 0x40U;
            break;
    }
    return 0;
}


/* === Batch 3: 8 mario_status functions === */
extern void func_800710b4(void *, s32, s32 (*)(void *, void *), f32);
extern void pouchAddHp(s32);
extern void * func_80091654(s32, f32, f32, f32);
extern void func_80091788(void);
extern s32 marioGetGravity(void);
extern s32 func_8006966c(void *);
extern void func_80069050(void *, f32, f32);
extern void func_8015cc50(void *);
extern void func_8015ce30(void *);
extern s32 func_8014093c(void *, void *, void *, f32, f32, f32);
extern s32 func_8013f7e8(void *, void *, void *);
extern s32 func_8013f420(void *, void *);
extern s32 func_8015161c(void);
extern s32 func_8013fb48(void *, void *, void *, f32, f32);

void func_8015eb48(s32 level, Vec3 * outPos);
s32 func_8015778c(void * stPtr, s32 unused, s32 mode);
void func_8016547c(void * arg1, Vec3 * posPtr);
void func_8015bd8c(void * arg);
void func_8015cff4(void * arg);
void func_8015b99c(void * arg);

typedef struct {
    u8 pad0[0xc];
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 length;
    u32 unk40;
    void * hitObj;
} MSHitQuery48;

s32 func_80160350(Vec3 * pos, Vec3 * dir, Vec3 * side, Vec3 * outPos, f32 len) {
    MSHitQuery48 rays[21];
    MSHitQuery48 subRays[3];
    Vec3 tmp;
    f32 step;
    s32 i, j;

    rays[0].start = *pos;
    rays[0].dir = *dir;
    rays[0].length = len;

    step = 25.0f;
    for (i = 0; i < 10; i++) {
        PSVECScale(side, &tmp, step);
        PSVECAdd(pos, &tmp, &rays[1 + i * 2].start);
        rays[1 + i * 2].dir = *dir;
        rays[1 + i * 2].length = len;

        PSVECScale(side, &tmp, -step);
        PSVECAdd(pos, &tmp, &rays[2 + i * 2].start);
        rays[2 + i * 2].dir = *dir;
        rays[2 + i * 2].length = len;

        step += 25.0f;
    }

    func_800710b4(rays, 21, func_80160010, 250.0f);

    for (i = 0; i < 21; i++) {
        f32 subStep;
        if (rays[i].hitObj == NULL) {
            continue;
        }
        if (hitGetAttr(rays[i].hitObj) & 0x2004U) {
            continue;
        }
        if (*(u16 *)((u8 *)marioGetPtr() + 0x2c) == 0x15) {
            subStep = 12.5f;
        } else {
            subStep = 1.0f;
        }

        for (j = 0; j < 3; j++) {
            if (j == 2) {
                PSVECScale(side, &tmp, subStep);
            } else if (j == 1) {
                PSVECScale(side, &tmp, -subStep);
            } else {
                PSVECScale(side, &tmp, 0.0f);
            }
            PSVECAdd(&rays[i].start, &tmp, &subRays[j].start);
            subRays[j].start.y = 26.0f + pos->y;
            subRays[j].dir = rays[i].dir;
            subRays[j].length = len;
        }

        func_800710b4(subRays, 3, func_80160010, 6.0f);

        for (j = 0; j < 3; j++) {
            if (subRays[j].hitObj == NULL) {
                if (j == 0) {
                    break;
                }
            } else if (hitGetAttr(subRays[j].hitObj) & 0x2004U) {
                break;
            }
        }

        if (j >= 3) {
            *outPos = subRays[0].hitPos;
            return 1;
        }
    }
    return 0;
}

void func_8015eb48(s32 level, Vec3 * outPos) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
    Mtx34 invCam;
    Vec3 rightAxis, upAxis, diff, tmp;
    f32 h, yOff, len;
    const char * mapName;

    h = 25.0f * (1.0f + ((f32)level * 2.0f) / 4.0f);
    mapName = (const char *)((u8 *)gp + 0x44);
    yOff = 0.0f;

    if ((strcmp(mapName, lbl_80334e48 + 0x1d0) == 0 || strcmp(mapName, lbl_80334e48 + 0x1d7) == 0) &&
        marioCheck3d() == 1) {
        PSMTXInverse(cam + 0x54, invCam);
        rightAxis.x = invCam[0][0];
        rightAxis.y = invCam[1][0];
        rightAxis.z = invCam[2][0];
        upAxis.x = invCam[0][1];
        upAxis.y = invCam[1][1];
        upAxis.z = invCam[2][1];
        yOff = 20.0f;
    } else {
        sincosf(reviseAngle(90.0f + *(f32 *)(mp + 0x170)), &rightAxis.x, &rightAxis.z);
        rightAxis.y = 0.0f;
        {
            Vec3 defUp = { 0.0f, 1.0f, 0.0f };
            upAxis = defUp;
        }
    }

    PSVECSubtract(cam + 0x15c, mp + 0x5c, &diff);
    PSVECScale(&rightAxis, &tmp, PSVECDotProduct(&rightAxis, &diff));
    PSVECAdd(mp + 0x5c, &tmp, outPos);

    PSVECScale(&upAxis, &tmp, yOff + (PSVECDotProduct(&upAxis, &diff) - 0.5f * h));
    PSVECAdd(outPos, &tmp, outPos);

    {
        Vec3 start, hitPos, dir;
        start = *outPos;
        sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
        dir.y = 0.0f;
        len = 10.0f;

        if (func_80133000(&start, &dir, &hitPos, 0, &len) && len < 5.0f) {
            len -= 3.0f;
            if (len < 0.0f) {
                len = 0.0f;
            }
            PSVECScale(&dir, &tmp, len);
        } else {
            PSVECScale(&dir, &tmp, 5.0f);
        }
        PSVECAdd(outPos, &tmp, outPos);
    }
}

s32 func_8015778c(void * stPtr, s32 unused, s32 mode) {
    u8 * st = (u8 *)stPtr;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * data = *(u8 **)(st + 0xc);
    f32 prevTimer;

    (void)unused;
    if (mode == 1) {
        switch (*(s32 *)(data + 0)) {
            case 0: *(f32 *)(st + 8) = 1860.0f; break;
            case 1: *(f32 *)(st + 8) = 2400.0f; break;
            case 2: *(f32 *)(st + 8) = 2940.0f; break;
            case 3: *(f32 *)(st + 8) = 3300.0f; break;
            case 4: *(f32 *)(st + 8) = 3480.0f; break;
            case 5:
            default: *(f32 *)(st + 8) = 3660.0f; break;
        }
        *(f32 *)(data + 8) = *(f32 *)(st + 8);
        *(void **)(data + 4) = func_800a8118();
        *(u32 *)(mp + 0x10) |= 0x100U;
    } else if (mode == 2) {
        switch (*(s32 *)(data + 0)) {
            case 0: *(f32 *)(st + 8) = 1860.0f; break;
            case 1: *(f32 *)(st + 8) = 2400.0f; break;
            case 2: *(f32 *)(st + 8) = 2940.0f; break;
            case 3: *(f32 *)(st + 8) = 3300.0f; break;
            case 4: *(f32 *)(st + 8) = 3480.0f; break;
            case 5:
            default: *(f32 *)(st + 8) = 3660.0f; break;
        }
        *(f32 *)(data + 8) = *(f32 *)(st + 8);
    }

    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }

    prevTimer = *(f32 *)(st + 8);
    {
        s32 a, b;
        f32 newTimer = *(f32 *)(st + 8) - marioGameGetSpeedScale();
        *(f32 *)(st + 8) = newTimer;
        a = (s32)(*(f32 *)(data + 8) - prevTimer) / 180;
        b = (s32)(*(f32 *)(data + 8) - newTimer) / 180;
        if (a != b) {
            Vec3 v2, v1;
        pouchAddHp(1);
        PSVECScale(mp + 0x1370, &v1, func_801318bc());
        PSVECAdd(mp + 0x5c, &v1, &v2);
        func_80091654(1, v2.x, v2.y, v2.z);
            func_80091788();
        }
    }

    if (*(f32 *)(st + 8) > 0.0f) {
        return 0;
    }

    effSoftDelete(*(void **)(data + 4));
    *(u32 *)(mp + 0x10) &= ~0x100U;
    return 1;
}

void func_8016547c(void * arg1, Vec3 * posPtr) {
    u8 * p = (u8 *)func_80068254(arg1);
    f32 sx, sy, sz;
    f32 x, y;

    marioGetScreenPos(*posPtr, &sx, &sy, &sz);

    switch (marioGetGravity()) {
        case 1: {
            f32 w = 120.0f;
            sy = 23.5f + sy;
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                w *= 0.75f;
            }
            x = sx - 0.5f * w;
            y = sy - 60.0f;
            break;
        }
        case 2: {
            f32 h = 120.0f;
            sx = 23.5f + sx;
            x = sx - 60.0f;
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                h *= 0.75f;
            }
            y = sy - 0.5f * h;
            break;
        }
        case 3: {
            f32 h = 120.0f;
            sx -= 23.5f;
            x = sx - 60.0f;
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                h *= 0.75f;
            }
            y = sy - 0.5f * h;
            break;
        }
        default: {
            f32 w = 120.0f;
            sy -= 23.5f;
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                w *= 0.75f;
            }
            x = sx - 0.5f * w;
            y = sy - 60.0f;
            break;
        }
    }

    {
        f32 w = 120.0f;
        if (*(u32 *)camGetPtr(11) & 0x10000000U) {
            w *= 0.75f;
        }
        if (x + w > 608.0f) {
            *(f32 *)(p + 0x70) = 608.0f - x;
        } else {
            f32 w2 = 120.0f;
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                w2 *= 0.75f;
            }
            *(f32 *)(p + 0x70) = w2;
        }
    }

    if (y + 120.0f > 480.0f) {
        *(f32 *)(p + 0x74) = 480.0f - y;
    } else {
        *(f32 *)(p + 0x74) = 120.0f;
    }

    if (func_8006966c(arg1)) {
        *(f32 *)(p + 0x60) = *(f32 *)(p + 0x70);
        *(f32 *)(p + 0x64) = *(f32 *)(p + 0x74);
    }
    func_80069050(arg1, x, y);
}

void func_8015bd8c(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    f32 maxSpd = 4.0f * marioGameGetSpeedScale();
    f32 dot;
    s32 aligned;

    *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) <= 0.0f) {
        *(f32 *)(p + 0x10) = 0.0f;
    }

    if (*(u32 *)p & 0x10U) {
        *(f32 *)(p + 0x50) = 0.0f;
        return;
    }
    if (*(u32 *)p & 0x20U) {
        if (*(f32 *)(p + 0x50) < 1.0f) {
            *(f32 *)(p + 0x50) = 1.0f;
        }
        if (*(f32 *)(p + 0x50) > maxSpd) {
            *(f32 *)(p + 0x50) = maxSpd;
        }
        return;
    }

    dot = PSVECDotProduct(mp + 0x1370, p + 0x88);
    if (dot > 0.9f && dot < 1.1f) {
        aligned = 1;
    } else {
        aligned = 0;
    }

    if (aligned) {
        Vec3 v1, v2;
        f32 dist, spd;
        marioGravityDotProduct((Vec3 *)(p + 0x14), &v1);
        marioGravityDotProduct((Vec3 *)(p + 0x20), &v2);
        if (!marioCheck3d()) {
            Vec3 dir, tmp;
            sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
            dir.y = 0.0f;
            PSVECSubtract(&v2, &v1, &tmp);
            PSVECScale(&dir, &tmp, PSVECDotProduct(&dir, &tmp));
            PSVECAdd(&v1, &tmp, &v1);
        }
        dist = distABf(v1.x, v1.z, v2.x, v2.z);
        if (*(f32 *)(mp + 0x148) > 0.0f) {
            spd = (dist < maxSpd) ? dist : maxSpd;
        } else if (dist <= 0.01f) {
            spd = 0.0f;
        } else if (dist < 0.5f) {
            spd = 0.5f;
        } else if (dist < 50.0f) {
            spd = 0.5f + ((maxSpd - 0.5f) * (dist - 0.5f)) / 49.5f;
        } else {
            spd = maxSpd;
        }

        if (spd > 0.0f) {
            if (dist <= spd) {
                *(f32 *)(p + 0x50) = dist;
                *(u32 *)p |= 0x80000001U;
            } else {
                *(f32 *)(p + 0x50) = spd;
            }
        } else {
            *(f32 *)(p + 0x50) = 0.0f;
            *(u32 *)p |= 1U;
        }

        if (*(f32 *)(p + 0x50)) {
            *(f32 *)(p + 0x54) = angleABf(v1.x, v1.z, v2.x, v2.z);
        }
    } else {
        *(f32 *)(p + 0x50) += 0.3f;
        if (*(f32 *)(p + 0x50) > maxSpd) {
            *(f32 *)(p + 0x50) = maxSpd;
        }
    }
}

void func_8015cff4(void * arg) {
    u8 * mpPos;
    u8 * p = (u8 *)arg;
    Vec3 nextPos, outNorm, vel;
    f32 mag;

    switch (*(s32 *)(p + 0xc)) {
        case 0:
            func_8015cc50(p);
            break;
        case 10:
            func_8015ce30(p);
            break;
        case 20:
            *(f32 *)(p + 0x50) = 0.0f;
            *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
            if (!(*(f32 *)(p + 0x10) > 0.0f)) {
                *(f32 *)(p + 0x10) = 0.0f;
                func_8015b184(p, 0);
            }
            break;
    }

    *(u32 *)(p + 0xd8) = 0;
    vel.x = *(f32 *)(p + 0x50) * *(f32 *)(p + 0x64);
    vel.y = 0.0f;
    vel.z = *(f32 *)(p + 0x50) * *(f32 *)(p + 0x6c);
    mag = PSVecMag(&vel);

    nextPos.x = *(f32 *)(p + 0x14);
    nextPos.y = *(f32 *)(p + 0x18);
    nextPos.z = *(f32 *)(p + 0x1c);
    *(s32 *)(p + 0x78) = func_8014093c(p, &nextPos, &outNorm, mag, *(f32 *)(p + 0x54), 0.0f);

    if (*(u32 *)p & 0x80000000U) {
        Vec3 v1, v2;
        *(f32 *)(p + 0x14) = nextPos.x;
        *(f32 *)(p + 0x18) = nextPos.y;
        *(f32 *)(p + 0x1c) = nextPos.z;
        v1.x = PSVECDotProduct(p + 0x7c, p + 0x14);
        v1.y = PSVECDotProduct(p + 0x88, p + 0x14);
        v1.z = PSVECDotProduct(p + 0x94, p + 0x14);
        mpPos = (u8 *)marioGetPtr() + 0x5c;
        v2.x = PSVECDotProduct(p + 0x7c, mpPos);
        v2.y = PSVECDotProduct(p + 0x88, mpPos);
        v2.z = PSVECDotProduct(p + 0x94, mpPos);
        *(f32 *)(p + 0x54) = angleABf(v1.x, v1.z, v2.x, v2.z);
    } else {
        *(f32 *)(p + 0x14) = nextPos.x;
        *(f32 *)(p + 0x18) = nextPos.y;
        *(f32 *)(p + 0x1c) = nextPos.z;
    }

    *(u32 *)p &= ~0x80000000U;
    nextPos.x = *(f32 *)(p + 0x14);
    nextPos.y = *(f32 *)(p + 0x18);
    nextPos.z = *(f32 *)(p + 0x1c);
    if (!func_8013f7e8(p, &nextPos, &outNorm) && *(f32 *)(p + 0x68) < 0.0f) {
        *(f32 *)(p + 0x18) += *(f32 *)(p + 0x50) * *(f32 *)(p + 0x68);
    }

    nextPos.x = *(f32 *)(p + 0x14);
    nextPos.y = *(f32 *)(p + 0x18);
    nextPos.z = *(f32 *)(p + 0x1c);
    if (!func_8013f420(p, &nextPos) && *(f32 *)(p + 0x68) > 0.0f) {
        *(f32 *)(p + 0x18) += *(f32 *)(p + 0x50) * *(f32 *)(p + 0x68);
    }
}

s32 func_8016c944(void * workPtr, s32 mode) {
    u8 * work = (u8 *)workPtr;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * fairy = *(u8 **)(work + 4);
    f32 amp, bob, h1, h2;
    Vec3 dir;

    if (mode == 0 && func_8015161c()) {
        u8 * mp2 = (u8 *)marioGetPtr();
        s32 canEnd;
        if (marioKeyOffChk() || marioCtrlOffChk()) {
            canEnd = 0;
        } else {
            u16 mot = *(u16 *)(mp2 + 0x2c);
            if (mot == 0 || mot == 1 || mot == 2 || mot == 3 ||
                mot == 10 || mot == 11 || mot == 0x45 || mot == 0x46) {
                canEnd = 1;
            } else {
                canEnd = 0;
            }
        }
        if (canEnd) {
            func_8016c7f8();
            return 1;
        }
    }

    if (*(u16 *)(mp + 0x2c) != 0x49) {
        *(f32 *)(work + 8) += 2.0f * marioGameGetSpeedScale();
    }

    amp = 3.0f;
    if (*(u32 *)marioGetPtr() & 0x02000000U) {
        amp = 0.4f * amp;
    }
    bob = (f32)sin(0.01745329238474369f * *(f32 *)(work + 8)) * amp;

    {
        u8 * mp3 = (u8 *)marioGetPtr();
        h1 = lbl_80427f00[*(s8 *)(mp3 + 0x38)];
        if (*(u32 *)mp3 & 0x02000000U) {
            h1 = 0.4f * h1;
        }
    }
    {
        f32 s = 5.0f;
        if (*(u32 *)marioGetPtr() & 0x02000000U) {
            s = 0.4f * s;
        }
        PSVECScale(mp + 0x1370, mp + 0x8c, (h1 + s) + bob);
    }

    sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
    dir.y = 0.0f;
    {
        u8 * mp4 = (u8 *)marioGetPtr();
        h2 = lbl_80427f10[*(s8 *)(mp4 + 0x38)];
        if (*(u32 *)mp4 & 0x02000000U) {
            h2 = 0.4f * h2;
        }
    }
    PSVECScale(&dir, &dir, h2);
    PSVECAdd(mp + 0x8c, &dir, mp + 0x8c);

    {
        f32 s = 5.0f;
        if (*(u32 *)marioGetPtr() & 0x02000000U) {
            s = 0.4f * s;
        }
        PSVECScale(mp + 0x1370, &dir, bob + s);
        PSVECAdd(mp + 0x5c, &dir, fairy + 0x48);
    }
    return 0;
}

void func_8015b99c(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    f32 sx, sy, sz;
    s32 outOfView = 0;

    marioGetScreenPos(*(Vec3 *)(p + 0x14), &sx, &sy, &sz);

    if (sx < -200.0f || sx > 608.0f + 200.0f || sy < -200.0f || sy > 480.0f + 200.0f) {
        outOfView = 1;
    } else if (marioCheck3d() == 1 && *(f32 *)(p + 0x14) - *(f32 *)(mp + 0x5c) > 500.0f) {
        outOfView = 1;
    }

    if (outOfView) {
        Vec3 v1, v2, pos, v3, v4;
        f32 s, c;
        s32 hitOut;
        marioGravityDotProduct((Vec3 *)(p + 0x20), &v1);
        marioGravityDotProduct((Vec3 *)(mp + 0x5c), &v2);
        sincosf(angleABf(v2.x, v2.z, v1.x, v1.z), &s, &c);
        PSVECScale(mp + 0x1364, &v3, 150.0f * s);
        PSVECScale(mp + 0x137c, &v4, 150.0f * c);
        PSVECAdd(&v3, &v4, &v3);
        PSVECAdd(mp + 0x5c, &v3, &pos);
        if (func_8013fb48(p, &pos, &hitOut, 100.0f, 150.0f)) {
            *(f32 *)(p + 0x14) = pos.x;
            *(f32 *)(p + 0x18) = pos.y;
            *(f32 *)(p + 0x1c) = pos.z;
            *(u32 *)p &= ~0x30U;
            switch (*(s32 *)(mp + 0x1360)) {
                case 0: *(s32 *)(p + 0xa0) = 0; break;
                case 1: *(s32 *)(p + 0xa0) = 1; break;
                case 2: *(s32 *)(p + 0xa0) = 3; break;
                case 3: *(s32 *)(p + 0xa0) = 2; break;
            }
            *(f32 *)(p + 0x7c) = *(f32 *)(mp + 0x1364);
            *(f32 *)(p + 0x80) = *(f32 *)(mp + 0x1368);
            *(f32 *)(p + 0x84) = *(f32 *)(mp + 0x136c);
            *(f32 *)(p + 0x88) = *(f32 *)(mp + 0x1370);
            *(f32 *)(p + 0x8c) = *(f32 *)(mp + 0x1374);
            *(f32 *)(p + 0x90) = *(f32 *)(mp + 0x1378);
            *(f32 *)(p + 0x94) = *(f32 *)(mp + 0x137c);
            *(f32 *)(p + 0x98) = *(f32 *)(mp + 0x1380);
            *(f32 *)(p + 0x9c) = *(f32 *)(mp + 0x1384);
        }
    }
}


/* === Batch 4: 10 medium functions (5,528 B) === */
void func_80154ce8(void);
s32 func_80157cdc(void * arg1, void * arg2, s32 mode);
void func_80161dc4(void * arg);
void func_8016b8e0(void * arg);
void func_80159a14(void * arg);
void func_801620f8(void * arg);
void func_8016a198(void * arg);
f32 func_80167ca0(s32 type);
void func_80167790(void * obj, s32 type, Vec3 * outPos);
s32 func_8015744c(void * arg1, void * arg2, s32 mode);

extern void marioCalcCatchPos(Vec3 * out);
extern s32 seqGetSeq(void);
// removed: extern void * evtEntryType(void * script, s32 a, s32 b, s32 c);
extern void func_801586dc(void * p);
extern u32 lbl_80427740[];
extern void pouchSetHp(s32 hp);
extern void func_800c015c(s32 a);
extern void func_8012b018(s32 a, f32 b);
extern void * guideGetWork(void);
extern void marioUpdateCharProperties(void);
extern f32 marioGetHitboxHeight_BowserSpecial(void);
extern s32 func_8012c188(f32 * out, f32 val);
extern f32 marioGetHitboxWidthRaw(void);
extern s32 func_8012c0f8(f32 * out, f32 val);
extern s32 fairyGetNumExtra(void);
extern s32 fairyGetNum(void);
extern void * fairyIdToPtr(s32 id);
extern void * func_80140fa8(Vec3 * pos, f32 f1, f32 f2, f32 f3, s32 a, s32 b);
extern void func_8007d684(void * p);
extern void func_801c7ff0(void * p);
extern void npcDropFromCatch(s32 a);
extern s32 func_801d0610(void * p);
extern void mobjDropFromCatch(void * p);
extern u8 lbl_80427bf8[];
extern s32 func_801d0278(void * a, void * b, void * c, void * d);
extern void func_801c7fe0(void * p);
extern void func_801bc5d0(s32 a, void * b, void * c);
extern void func_8007d454(void * p);
extern void func_8002e940(void * p);

void func_80154ce8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * node = *(u8 **)(mp + 0x1300);
    u8 * prev = NULL;
    Vec3 * camOff;
    f32 dist;
    Vec3 pos, tmp;

    if (seqGetSeq() != 2) {
        return;
    }

    camOff = (Vec3 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x74);
    if (*(u32 *)mp & 0x02000000U) {
        dist = 3.0f;
    } else {
        dist = 10.0f;
    }

    if (*(u32 *)(mp + 0x3a4) != 0) {
        marioCalcCatchPos(&pos);
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, dist);
        PSVECAdd(&pos, &tmp, &pos);
    } else {
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, dist + func_801318bc());
        PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, &pos);
    }
    PSVECAdd(&pos, camOff, &pos);

    while (node != NULL) {
        u32 flags = *(u32 *)node;
        s32 mode;
        if (flags & 0x40000000U) {
            *(u32 *)node = flags & ~0x40000000U;
            mode = 1;
        } else if (flags & 0x80000000U) {
            *(u32 *)node = flags & ~0x80000000U;
            mode = 2;
        } else {
            mode = 0;
        }

        if (marioKeyOffChk() || marioCtrlOffChk() || *(u16 *)(mp + 0x2c) == 0x19) {
            Vec3 hide = {0.0f, -5000.0f, 0.0f};
            pos = hide;
        }

        if (((s32 (*)(void *, Vec3 *, s32))(*(void **)(node + 0x10)))(node, &pos, mode) != 0) {
            u8 * mp2;
            if (*(void **)(node + 0xc) != NULL) {
                __memFree(0, *(void **)(node + 0xc));
                *(void **)(node + 0xc) = NULL;
            }
            *(u32 *)node &= ~1U;
            mp2 = (u8 *)marioGetPtr();
            if (node == *(u8 **)(mp2 + 0x1304)) {
                *(u8 **)(mp2 + 0x1304) = prev;
            }
            if (prev != NULL) {
                *(u8 **)(prev + 0x20) = *(u8 **)(node + 0x20);
                *(u8 **)(node + 0x1c) = prev;
            } else {
                *(u8 **)(mp2 + 0x1300) = *(u8 **)(node + 0x20);
                *(u8 **)(node + 0x1c) = NULL;
            }
            node = *(u8 **)(node + 0x20);
        } else {
            if (*(u32 *)node & 4U) {
                PSVECScale((Vec3 *)(mp + 0x1370), &tmp, 25.0f);
                PSVECAdd(&pos, &tmp, &pos);
                PSVECAdd(&pos, camOff, &pos);
            }
            prev = node;
            node = *(u8 **)(node + 0x20);
        }
    }
}

s32 func_80157cdc(void * arg1, void * arg2, s32 mode) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)((u8 *)arg1 + 0xc);
    u8 * p = (u8 *)arg1;
    (void)arg2;

    if (mode == 1) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 840.0f; break;
            case 1: *(f32 *)(p + 8) = 960.0f; break;
            case 2: *(f32 *)(p + 8) = 1080.0f; break;
            case 3:
            default: *(f32 *)(p + 8) = 1200.0f; break;
        }
        *(f32 *)(work + 4) = 0.0f;
        *(s32 *)(work + 8) = 0;
        *(s32 *)(work + 0xc) = 0;
        *(s32 *)(work + 0x10) = -1;
        *(s32 *)(work + 0x14) = 1;
        *(u32 *)(mp + 0x10) |= 0x200U;
    } else if (mode == 2) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 840.0f; break;
            case 1: *(f32 *)(p + 8) = 960.0f; break;
            case 2: *(f32 *)(p + 8) = 1080.0f; break;
            case 3:
            default: *(f32 *)(p + 8) = 1200.0f; break;
        }
    }

    switch (*(s32 *)(work + 8)) {
        case 0:
            *(f32 *)(work + 4) = reviseAngle(3.0f * marioGameGetSpeedScale() + *(f32 *)(work + 4));
            if (!marioKeyOffChk() && !marioCtrlOffChk() && func_801562a8()) {
                *(f32 *)(p + 8) -= marioGameGetSpeedScale();
                if (*(f32 *)(p + 8) > 0.0f) {
                    break;
                }
                *(s32 *)(work + 8) += 1;
            } else {
                break;
            }
        case 1:
            *(s32 *)(work + 0xc) = *(s32 *)((u8 *)evtEntryType((s32 *)lbl_80427740, 0, 0, 0) + 0x158);
            *(s32 *)(work + 8) += 1;
            break;
        case 2:
            if (!evtCheckID(*(s32 *)(work + 0xc))) {
                *(u32 *)(mp + 0x10) &= ~0x200U;
                return 1;
            }
            break;
    }

    if (*(s32 *)(work + 8) > 0 || *(s32 *)(work + 0x18) != 0 || (!marioKeyOffChk() && !marioCtrlOffChk())) {
        func_801586dc(p);
    }
    return 0;
}

void func_80161dc4(void * arg) {
    u8 * mp = (u8 *)arg;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        {
            Vec3 z1 = {0.0f, 0.0f, 0.0f};
            Vec3 z2 = {0.0f, 0.0f, 0.0f};
            *(Vec3 *)(mp + 0x8c) = z1;
            *(Vec3 *)(mp + 0x98) = z2;
        }
        *(u32 *)(mp + 4) &= ~1U;
        *(u32 *)mp &= ~0xf0000U;
        *(u32 *)mp |= 0x10000000U;
        if (*(s32 *)(mp + 0x36c) == 0) {
            marioChgPose(lbl_803351d0 + 0x180);
        }
        *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) &= ~0x400U;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x44) = 0.0f;
        if (*(s32 *)(mp + 0x36c) == 1) {
            *(f32 *)(mp + 0x44) = 20.0f;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (!(*(f32 *)(mp + 0x44) < 30.0f)) {
                *(s32 *)(mp + 0x368) = 0;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 1: {
            void * eff;
            *(s32 *)(mp + 0x368) = 0;
            pouchSetHp(5);
            func_801561d4(1, 8);
            func_800c015c(2);
            eff = func_80091654(5, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60) + func_801318bc(), *(f32 *)(mp + 0x64));
            func_80091788();
            effSetName(eff, lbl_803351d0 + 0x184);
            spsndSFXOn_3D(lbl_803351d0 + 0x191, (Vec3 *)(mp + 0x5c));
            if (*(s32 *)(mp + 0x36c) == 2) {
                marioChgPose(lbl_803351d0 + 0xbd);
            } else {
                marioChgPose(lbl_803351d0 + 0x1a6);
            }
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 2:
            if (effNameToPtr(lbl_803351d0 + 0x184) == NULL) {
                func_8012b018(1, 30.0f);
                *(u32 *)mp &= ~0x80U;
                *(u32 *)mp &= ~0x10000000U;
                marioChgMot(0);
            }
            break;
    }
}

void func_8016b8e0(void * arg) {
    u8 * mp = (u8 *)arg;
    u32 f4 = *(u32 *)(mp + 4);
    *(u32 *)(mp + 0xc) &= ~0x00100000U;
    if (f4 & 0x4000U) {
        u8 * fp = (u8 *)fairyItemIdToPtr(0xe4);
        u8 * gw = (u8 *)guideGetWork();
        const char * frmName = (const char *)lbl_805ae090;
        s32 total, i;
        if ((func_80068254((void *)frmName) != NULL) ? 1 : 0) {
            func_800698ac((void *)frmName);
        }
        if (*(u32 *)(mp + 0x378) != 0xffffffffU) {
            spsndSFXOff(*(s32 *)(mp + 0x378));
            *(s32 *)(mp + 0x378) = -1;
        }
        *(u32 *)(mp + 4) &= ~0x4000U;
        marioUpdateCharProperties();
        if (*(u32 *)(mp + 0xc) & 1U) {
            f32 val;
            if (func_8012c188(&val, marioGetHitboxHeight_BowserSpecial())) {
                *(f32 *)(mp + 0xc0) = val;
                *(u32 *)mp |= 0x80000000U;
            }
            if (func_8012c0f8(&val, marioGetHitboxWidthRaw())) {
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = val;
                *(u32 *)mp |= 0x80000000U;
            }
        } else {
            f32 h = *(f32 *)(mp + 0x370);
            f32 w = *(f32 *)(mp + 0x36c);
            *(f32 *)(mp + 0xc4) = w;
            *(f32 *)(mp + 0xbc) = w;
            *(f32 *)(mp + 0xc0) = h;
            *(u32 *)mp |= *(u32 *)(mp + 0x374);
        }
        *(f32 *)(gw + 0x6c) = 1.0f;
        *(f32 *)(gw + 0x68) = 1.0f;
        *(f32 *)(gw + 0x64) = 1.0f;
        total = fairyGetNum() + fairyGetNumExtra();
        for (i = 0; i < total; i++) {
            u8 * f = (u8 *)fairyIdToPtr(i);
            *(f32 *)(f + 0x88) = 1.0f;
            *(f32 *)(f + 0x84) = 1.0f;
            *(f32 *)(f + 0x80) = 1.0f;
        }
        fairyEnterRunMode(fp, 2);
        *(s32 *)(fp + 8) = 5;
        *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
        *(u32 *)mp &= ~0x300U;
    }

    {
        u8 * mp2 = (u8 *)marioGetPtr();
        if (*(u32 *)(mp2 + 4) & 0x100U) {
            if (strcmp((const char *)((u8 *)gp + 0x44), lbl_803355d0 + 0xdb) == 0) {
                *(u32 *)(mp2 + 4) &= ~0x100U;
            }
        }
    }

    if ((*(u32 *)(mp + 0xc) & 0x00200000U) && *(u16 *)(mp + 0x2c) != 0x48) {
        *(u32 *)(mp + 0xc) &= ~0x00200000U;
        marioChgMotSub(0x48, 0);
        *(u32 *)mp |= 0x10000000U;
    }
}

void func_80159a14(void * arg) {
    u8 * base = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    s32 count = *(s32 *)(base + 0x14);
    u8 * p = base + 0x18;
    f32 runSpd;
    s32 i;

    func_80118f40();
    runSpd = func_80118f80();

    for (i = 0; i < count; i++, p += 0xb8) {
        u32 flags;
        Vec3 target, cur;
        f32 dist, spd;

        *(u32 *)(p + 0xb4) = 0;
        *(u32 *)(p + 0xb0) = 0;
        *(f32 *)(p + 0x38) = *(f32 *)(p + 0x44);
        *(f32 *)(p + 0x3c) = *(f32 *)(p + 0x48);
        *(f32 *)(p + 0x40) = *(f32 *)(p + 0x4c);
        *(f32 *)(p + 0x44) = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0x48) = *(f32 *)(p + 0x18);
        *(f32 *)(p + 0x4c) = *(f32 *)(p + 0x1c);

        flags = *(u32 *)p;
        if (!(flags & 1U) || (flags & 4U)) {
            continue;
        }
        if (flags & 0x40U) {
            *(f32 *)(p + 0x5c) = 0.0f;
            continue;
        }
        if (flags & 0x80U) {
            PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(p + 0x2c), &target);
            *(u32 *)p &= ~8U;
        } else {
            PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(p + 0x20), &target);
        }

        cur.x = *(f32 *)(p + 0x14);
        cur.y = *(f32 *)(p + 0x18);
        cur.z = *(f32 *)(p + 0x1c);
        target.y = cur.y;
        dist = PSVECDistance(&target, &cur);

        flags = *(u32 *)p;
        if (flags & 8U) {
            if (dist >= 10.0f) {
                *(u32 *)p = flags & ~8U;
                spd = runSpd * marioGameGetSpeedScale();
            } else {
                spd = 0.0f;
            }
        } else if (dist > runSpd) {
            spd = runSpd * marioGameGetSpeedScale();
        } else if (dist > 0.1f) {
            spd = dist;
            if (*(f32 *)(mp + 0x148) == 0.0f) {
                *(u32 *)p = flags | 8U;
            }
        } else {
            *(f32 *)(p + 0x14) = target.x;
            *(f32 *)(p + 0x18) = target.y;
            *(f32 *)(p + 0x1c) = target.z;
            spd = 0.0f;
            if (*(f32 *)(mp + 0x148) == 0.0f) {
                *(u32 *)p |= 8U;
            }
        }

        *(f32 *)(p + 0x5c) = spd;
        if (spd > 0.0f) {
            *(f32 *)(p + 0x60) = angleABf(*(f32 *)(p + 0x14), *(f32 *)(p + 0x1c), target.x, target.z);
        }
    }
}

void func_801620f8(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    u16 flags = *(u16 *)p;
    f32 scale = 0.6f;
    u8 * sub = p + 0x4c;
    Vec3 pos;
    Vec3 delta;

    if (flags & 1U) {
        func_801444d0(sub);
        PSVECScale((Vec3 *)(mp + 0x1370), &delta, *(f32 *)(sub + 8));
        PSVECAdd((Vec3 *)(p + 0x34), &delta, (Vec3 *)(p + 0x34));
        if (*(f32 *)sub >= *(f32 *)(sub + 4)) {
            f32 grav;
            *(u16 *)p &= (u16)~1U;
            *(u16 *)p |= 2U;
            func_80144ebc(sub);
            if (*(u32 *)mp & 0x02000000U) {
                grav = -4.0f;
            } else {
                grav = -10.0f;
            }
            func_80144e44(sub, *(f32 *)(sub + 0x1c), *(f32 *)(sub + 0x20), *(f32 *)(sub + 0x24), *(f32 *)(sub + 0x28), grav);
        }
    } else if (flags & 2U) {
        void * hit;
        func_801442b4(sub);
        pos.x = *(f32 *)(p + 0x34);
        pos.y = *(f32 *)(p + 0x38);
        pos.z = *(f32 *)(p + 0x3c);
        hit = func_80140fa8(&pos, *(f32 *)(p + 0x20), *(f32 *)(p + 0x24), *(f32 *)(sub + 8), *(s16 *)(p + 2), 0);
        *(void **)(p + 0x30) = hit;
        if (hit != NULL) {
            f32 bounce;
            *(f32 *)(p + 0x34) = pos.x;
            *(f32 *)(p + 0x38) = pos.y;
            *(f32 *)(p + 0x3c) = pos.z;
            if (!(hitGetAttr(hit) & 0x2000U) && !(*(u16 *)hit & 2U)) {
                spsndSFXOn_3D(lbl_80335410, (Vec3 *)(p + 0x34));
            }
            *(f32 *)(p + 0x40) *= scale;
            func_80144ebc(sub);
            bounce = *(f32 *)(p + 0x8c) * scale;
            *(f32 *)(p + 0x8c) = bounce;
            *(f32 *)(p + 0x80) = *(f32 *)(p + 0x34);
            *(f32 *)(p + 0x84) = *(f32 *)(p + 0x38);
            *(f32 *)(p + 0x88) = *(f32 *)(p + 0x3c);
            if (__fabsf(bounce) < 1.6666666f) {
                *(f32 *)(p + 0x40) = 0.0f;
                *(u16 *)p &= ~2U;
            } else {
                func_80144de4(sub, bounce, *(f32 *)(sub + 0x20), *(f32 *)(sub + 0x24), *(f32 *)(sub + 0x28));
                *(u16 *)p = (u16)((*(u16 *)p | 1U) & ~2U);
            }
        } else {
            PSVECScale((Vec3 *)(mp + 0x1370), &delta, *(f32 *)(sub + 8));
            PSVECAdd((Vec3 *)(p + 0x34), &delta, (Vec3 *)(p + 0x34));
        }
    }
}

void func_8016a198(void * arg) {
    u8 * mp = (u8 *)arg;
    const char * frmName = (const char *)lbl_805ae090;
    u8 * obj;
    u8 * fp;

    if (*(u32 *)(mp + 0xc) & 1U) {
        return;
    }

    *(u32 *)mp &= ~0x80U;
    *(u32 *)mp &= ~0x400U;
    *(u32 *)mp &= ~0x100U;
    *(u32 *)mp &= ~0x2000U;
    *(u32 *)(mp + 4) &= ~0x20U;
    *(u32 *)(mp + 4) &= ~0x00100000U;

    fp = (u8 *)fairyItemIdToPtr(0xdd);
    if (fp != NULL) {
        if (*(s32 *)(fp + 0xcc) != 0) {
            fairyEnterRunMode(fp, 6);
        } else {
            fairyEnterRunMode(fp, 2);
            {
                Vec3 z1 = {0.0f, 0.0f, 0.0f};
                *(Vec3 *)(fp + 0x98) = z1;
            }
            {
                Vec3 z2 = {0.0f, 0.0f, 0.0f};
                *(Vec3 *)(fp + 0x8c) = z2;
            }
        }
    }

    if ((func_80068254((void *)frmName) != NULL) & 1) {
        func_800698ac((void *)frmName);
    }

    obj = *(u8 **)(mp + 0x368);
    if (obj != NULL) {
        switch (*(s32 *)(mp + 0x36c)) {
            case 1:
                if (func_80130ed8(0) == 0 ? 0 : !(*(u16 *)obj & 0x20U)) {
                    func_80163ea0(*(u8 **)(mp + 0x368));
                }
                break;
            case 3:
                func_8007d684(obj);
                break;
            case 2: {
                u8 * npc;
                func_801c7ff0(obj);
                npc = *(u8 **)(mp + 0x368);
                *(u32 *)(npc + 0x338) = *(u32 *)(mp + 0x18);
                *(u32 *)(npc + 0x33c) = *(u32 *)(mp + 0x18);
                *(u8 **)(mp + 0x3a4) = npc;
                npcDropFromCatch(0);
                if (*(void **)(mp + 0x370) != NULL && !func_801d0610(*(void **)(mp + 0x370))) {
                    *(f32 *)(npc + 0x3fc) += *(f32 *)(npc + 0x2ac) - *(f32 *)(npc + 0x2a0);
                    *(f32 *)(npc + 0x400) += *(f32 *)(npc + 0x2b0) - *(f32 *)(npc + 0x2a4);
                    *(f32 *)(npc + 0x404) += *(f32 *)(npc + 0x2b4) - *(f32 *)(npc + 0x2a8);
                }
                break;
            }
            case 4:
                mobjDropFromCatch(obj);
                break;
        }
    }
}

f32 func_80167ca0(s32 type) {
    s32 scaleType;
    u8 * tbl = lbl_80427bf8;
    u8 * mp = (u8 *)marioGetPtr();
    f32 ret;
    scaleType = 2;

    switch (type) {
        case 0: { f32 * p = (f32 *)(tbl + 0x20); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 1: { f32 * p = (f32 *)(tbl + 0x30); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 2: { f32 * p = (f32 *)(tbl + 0x40); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 3: { f32 * p = (f32 *)(tbl + 0x50); scaleType = 0; ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 4: { f32 * p = (f32 *)(tbl + 0x60); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 5: { f32 * p = (f32 *)(tbl + 0x70); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 6: { f32 * p = (f32 *)(tbl + 0x80); scaleType = 0; ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 7: { f32 * p = (f32 *)(tbl + 0x90); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 8: { f32 * p = (f32 *)(tbl + 0xa0); ret = p[*(s8 *)(mp + 0x38)]; } break;
        case 9: ret = 15.0f; break;
        case 10: ret = 25.0f; break;
        case 11: ret = 10.0f; break;
        case 12: ret = 7.5f; scaleType = 1; break;
        case 13: ret = 6.0f; scaleType = 1; break;
        case 14: ret = 2.0f; scaleType = 1; break;
        case 15: ret = 3.0f; scaleType = 1; break;
        default:
            __assert(lbl_803355d0 + 0x16, 0x4a5, lbl_803355d0 + 0x28);
            break;
    }

    if (*(u32 *)mp & 0x02000000U) {
        switch (scaleType) {
            case 1: ret *= 0.4f; break;
            case 2: ret = 0.4f * ret; break;
        }
    }
    return ret;
}

void func_80167790(void * obj, s32 type, Vec3 * outPos) {
    u8 * mp = (u8 *)marioGetPtr();
    *(void **)(mp + 0x368) = obj;
    *(s32 *)(mp + 0x36c) = type;

    switch (type) {
        case 1:
            *(u16 *)obj &= (u16)~3U;
            break;
        case 2: {
            void * parent = *(void **)((u8 *)obj + 0x388);
            s32 res;
            *(void **)(mp + 0x368) = parent;
            *(void **)(mp + 0x370) = obj;
            res = func_801d0278(parent, obj, mp + 0x368, mp + 0x370);
            switch (res) {
                case 2:
                    func_801c7fe0(*(void **)(mp + 0x368));
                    func_801bc5d0(0, *(void **)(mp + 0x368), *(void **)(mp + 0x370));
                    if (!marioCheck3d()) {
                        u8 * npc = *(u8 **)(mp + 0x368);
                        u8 * cam = (u8 *)camGetPtr(5);
                        Vec3 dir, scaled, newPos;
                        f32 d1, d2;
                        dir.x = *(f32 *)(cam + 0x74);
                        dir.y = *(f32 *)(cam + 0x78);
                        dir.z = *(f32 *)(cam + 0x7c);
                        d1 = PSVECDotProduct(&dir, outPos);
                        d2 = PSVECDotProduct(&dir, (Vec3 *)(npc + 0x2a0));
                        PSVECScale(&dir, &scaled, d1 - d2);
                        PSVECAdd((Vec3 *)(npc + 0x2a0), &scaled, &newPos);
                        func_801d1b9c(npc, &newPos);
                        outPos->x = *(f32 *)(npc + 0x2a0);
                        outPos->y = *(f32 *)(npc + 0x2a4);
                        outPos->z = *(f32 *)(npc + 0x2a8);
                    } else {
                        u8 * npc = *(u8 **)(mp + 0x368);
                        outPos->x = *(f32 *)(npc + 0x2a0);
                        outPos->y = *(f32 *)(npc + 0x2a4);
                        outPos->z = *(f32 *)(npc + 0x2a8);
                    }
                    break;
                case 3:
                    *(s32 *)(mp + 0x36c) = res;
                    func_8007d454(*(void **)(mp + 0x368));
                    break;
                case -1:
                    *(s32 *)(mp + 0x36c) = 0;
                    *(void **)(mp + 0x368) = NULL;
                    *(void **)(mp + 0x370) = NULL;
                    break;
            }
            break;
        }
        case 3:
            func_8007d454(*(void **)(mp + 0x368));
            break;
        case 4:
            func_8002e940(*(void **)(mp + 0x368));
            break;
        case 5:
            *(void **)(mp + 0x1fc) = *(void **)(mp + 0x368);
            break;
    }
}

s32 func_8015744c(void * arg1, void * arg2, s32 mode) {
    u8 * p = (u8 *)arg1;
    (void)arg2;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)(p + 0xc);

    if (mode == 1) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
        *(void **)(work + 4) = func_800a82c0(0);
        *(u32 *)(mp + 0x10) |= 0x80U;
    } else if (mode == 2) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
    }

    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(*(void **)(work + 4));
    *(u32 *)(mp + 0x10) &= ~0x80U;
    return 1;
}


/* === Batch 5: 12 small functions (5,348 B) === */
void func_8015cc50(void * arg);
s32 func_801571e8(void * arg1, void * arg2, s32 mode);
s32 func_80156f8c(void * arg1, void * arg2, s32 mode);
void func_801652b0(void * arg1, Vec3 * outPos, f32 offset);
s32 func_8015640c(void * arg1, Vec3 * pos, s32 mode);
void func_8015ce30(void * arg);
void * func_8016456c(void * arg);
void func_8015d268(void * arg);
s32 func_8016a5c8(void * arg1, s32 type);
void * func_80164048(Vec3 * pos, f32 * outDist, f32 rad, f32 height);
void * func_80162328(void * arg);
void func_8015801c(s32 idx1, s32 idx2, u32 hue);

extern void func_8012cb00(void);
extern void func_8012cb6c(void);
extern void * func_800c59c8(s32 a, f32 x, f32 y, f32 z);
extern void func_800c5af8(void * p, f32 x, f32 y, f32 z);
extern s32 func_80156340(void);
extern void marioTakeDamage(s32 a, u32 b, s32 c);
extern s32 marioCalcDamageToEnemy(s32 a, s32 b);
extern void func_801c7f68(s32 a, void * b, s32 c, s32 d, s32 e, s32 f);
extern void * animPoseGetAnimPosePtr(s32 id);
extern s32 animPoseEntry(const char * name, s32 a);
extern void animPoseSetAnim(s32 id, const char * anim, s32 b);
extern void animPoseSetLocalTime(s32 id, f32 t);
extern u32 animPoseGetFlagF0(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern f32 func_80150688(f32 a);
extern f32 func_8011d440(void);
extern f32 func_80121f40(void);
extern const char * hitGetName(void * hit);
extern const char * mobjGetModelName(void * mobj);
extern f32 func_8015051c(f32 a);
extern void * func_80130e80(s32 a);
extern void * func_801412f8(Vec3 * pos, f32 f1, f32 f2, f32 f3, s32 a, s32 b);
extern void marioApplyGravity(Vec3 * in, Vec3 * out);
extern GXColor HSV2RGB(GXColor * hsv);
extern Vec3 lbl_804278e8[];

void func_8015cc50(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    f32 maxSpd = 4.0f * marioGameGetSpeedScale();
    Vec3 diff;
    f32 dist, spd;

    *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) <= 0.0f) {
        *(f32 *)(p + 0x10) = 0.0f;
    }

    PSVECSubtract((Vec3 *)(p + 0x20), (Vec3 *)(p + 0x14), &diff);
    if (!marioCheck3d()) {
        diff.z = 0.0f;
    }
    dist = PSVecMag(&diff);

    if (*(f32 *)(mp + 0x148) > 0.0f) {
        spd = (dist < maxSpd) ? dist : maxSpd;
    } else if (dist <= 0.01f) {
        spd = 0.0f;
    } else if (dist < 0.5f) {
        spd = 0.5f;
    } else if (dist < 50.0f) {
        spd = 0.5f + ((maxSpd - 0.5f) * (dist - 0.5f)) / 49.5f;
    } else {
        spd = maxSpd;
    }

    if (spd > 0.0f) {
        if (dist <= spd) {
            *(f32 *)(p + 0x50) = dist;
            *(u32 *)p |= 0x80000001U;
        } else {
            *(f32 *)(p + 0x50) = spd;
        }
    } else {
        *(f32 *)(p + 0x50) = 0.0f;
        *(u32 *)p |= 1U;
    }

    if (*(f32 *)(p + 0x50)) {
        PSVECNormalize(&diff, &diff);
        *(f32 *)(p + 0x64) = diff.x;
        *(f32 *)(p + 0x68) = diff.y;
        *(f32 *)(p + 0x6c) = diff.z;
        if (diff.x || diff.z) {
            *(f32 *)(p + 0x54) = angleABf(0.0f, 0.0f, diff.x, diff.z);
        }
    } else {
        *(f32 *)(p + 0x64) = 0.0f;
        *(f32 *)(p + 0x68) = 0.0f;
        *(f32 *)(p + 0x6c) = 0.0f;
    }
}

s32 func_801571e8(void * arg1, void * arg2, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)(p + 0xc);
    (void)arg2;

    if (mode == 1) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
        *(u32 *)(mp + 0x10) |= 0x40U;
    } else if (mode == 2) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
    }

    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(*(void **)(work + 4));
    *(u32 *)(mp + 0x10) &= ~0x40U;
    return 1;
}

s32 func_80156f8c(void * arg1, void * arg2, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)(p + 0xc);
    (void)arg2;

    if (mode == 1) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
        *(u32 *)(mp + 0x10) |= 0x20U;
        func_8012cb00();
    } else if (mode == 2) {
        switch (*(s32 *)work) {
            case 0: *(f32 *)(p + 8) = 1500.0f; break;
            case 1: *(f32 *)(p + 8) = 1680.0f; break;
            case 2: *(f32 *)(p + 8) = 1860.0f; break;
            case 3: *(f32 *)(p + 8) = 2040.0f; break;
            case 4: *(f32 *)(p + 8) = 2220.0f; break;
            case 5:
            default: *(f32 *)(p + 8) = 2400.0f; break;
        }
    }

    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    *(u32 *)(mp + 0x10) &= ~0x20U;
    func_8012cb6c();
    return 1;
}

void func_801652b0(void * arg1, Vec3 * outPos, f32 offset) {
    u8 * cam = (u8 *)camGetPtr(5);
    u8 * p = (u8 *)func_80068254(arg1);
    f32 w = 120.0f;
    f32 x, y;
    Vec3 dir, scaled;

    if (*(u32 *)camGetPtr(11) & 0x10000000U) {
        w *= 0.75f;
    }
    x = 0.5f * w + *(f32 *)(p + 0x58);
    y = *(f32 *)(p + 0x5c) - 60.0f;

    switch (marioGetGravity()) {
        case 1: y -= offset; break;
        case 2: x += offset; break;
        case 3: x -= offset; break;
        default: y += offset; break;
    }

    sincosf(reviseAngle(90.0f + *(f32 *)((u8 *)camGetPtr(5) + 0x180)), &dir.x, &dir.z);
    dir.y = 0.0f;
    PSVECScale(&dir, &scaled, (x / (f32)*(u16 *)((u8 *)gp + 0x18)) * __fabsf(*(f32 *)(cam + 0xfc) - *(f32 *)(cam + 0xf8)));
    PSVECAdd((Vec3 *)(cam + 0x15c), &scaled, outPos);
    outPos->y += (y / (f32)*(u16 *)((u8 *)gp + 0x1a)) * __fabsf(*(f32 *)(cam + 0xf0) - *(f32 *)(cam + 0xf4));
}

s32 func_8015640c(void * arg1, Vec3 * pos, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    void * eff;
    f32 prevTime;

    if (mode == 1) {
        *(f32 *)(p + 8) = 1800.0f;
        *(void **)(p + 0xc) = func_800c59c8(0, pos->x, pos->y, pos->z);
        if (!(*(u32 *)p & 8U)) {
            spsndSFXOn_3D(lbl_80334e48 + 0x4b, (Vec3 *)(mp + 0x5c));
        }
        *(u32 *)(mp + 0x10) |= 1U;
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 1800.0f;
    }

    eff = *(void **)(p + 0xc);
    func_800c5af8(eff, pos->x, pos->y, pos->z);

    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_80156340()) {
        return 0;
    }

    prevTime = *(f32 *)(p + 8);
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (((s32)*(f32 *)(p + 8) % 180) == 0 && (s32)prevTime != (s32)*(f32 *)(p + 8)) {
        marioTakeDamage(0, 0x20002U, 1);
    }

    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }

    effSoftDelete(eff);
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~1U;
    return 1;
}

void func_8015ce30(void * arg) {
    s32 dmg;
    u8 * npc = *(u8 **)((u8 *)arg + 0xd4);
    u8 * p = (u8 *)arg;
    f32 spd = 8.0f * marioGameGetSpeedScale();
    Vec3 diff;
    f32 dist;

    if (!(*(u32 *)(npc + 8) & 1U)) {
        func_8015b184(p, 0);
        return;
    }

    *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) <= 0.0f) {
        func_8015b184(p, 0);
        return;
    }

    PSVECSubtract((Vec3 *)(npc + 0x2a0), (Vec3 *)(p + 0x14), &diff);
    if (!marioCheck3d()) {
        diff.z = 0.0f;
    }
    dist = PSVecMag(&diff);
    if (dist < 0.5f * *(f32 *)(p + 0x70)) {
        dmg = marioCalcDamageToEnemy(0x14, *(s32 *)(npc + 0x4a0));
        s32 is3d = (marioCheck3d() != 0);
        if (*(s32 *)(npc + 0x2f8) != 4 || !(*(u32 *)(npc + 0x46c) & 4U)) {
            func_801c7f68(is3d, npc, 0xf, dmg, 0, 0);
        }
        *(f32 *)(p + 0x50) = 0.0f;
        func_8015b184(p, 20);
        return;
    }

    if (dist) {
        PSVECNormalize(&diff, &diff);
        *(f32 *)(p + 0x64) = diff.x;
        *(f32 *)(p + 0x68) = diff.y;
        *(f32 *)(p + 0x6c) = diff.z;
    } else {
        *(f32 *)(p + 0x64) = 0.0f;
        *(f32 *)(p + 0x68) = 0.0f;
        *(f32 *)(p + 0x6c) = 0.0f;
    }

    *(f32 *)(p + 0x50) = spd;
    if (*(f32 *)(p + 0x64) || *(f32 *)(p + 0x68)) {
        *(f32 *)(p + 0x54) = angleABf(0.0f, 0.0f, *(f32 *)(p + 0x64), *(f32 *)(p + 0x68));
    }
}

void * func_8016456c(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * pose = (u8 *)animPoseGetAnimPosePtr(*(s32 *)(p + 0xc));
    u8 * bomb = (u8 *)__memAlloc(1, 0xd0);

    *(u16 *)bomb = 0;
    if (*(u32 *)mp & 0x02000000U) {
        *(u16 *)bomb |= 0x800U;
    }
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        *(u16 *)bomb |= 4U;
    }
    *(s16 *)(bomb + 2) = (s16)marioCheck3d();
    *(f32 *)(bomb + 4) = *(f32 *)(mp + 0x170);
    *(u32 *)(bomb + 8) = *(u32 *)(mp + 0x368);
    *(s32 *)(bomb + 0xc) = animPoseEntry(lbl_80335410 + 0x52, 0);
    animPoseSetAnim(*(s32 *)(bomb + 0xc), *(const char **)(p + 0x10), 1);
    animPoseSetLocalTime(*(s32 *)(bomb + 0xc), *(f32 *)(pose + 0x24));
    animPoseSetFlagF0On(*(s32 *)(bomb + 0xc), animPoseGetFlagF0(*(s32 *)(p + 0xc)));
    *(f32 *)(bomb + 0x18) = 480.0f;
    *(f32 *)(bomb + 0x1c) = 1.25f;

    {
        u8 * m = (u8 *)marioGetPtr();
        f32 w = 18.75f;
        if (*(u32 *)m & 0x02000000U) {
            w = 0.4f * w;
        }
        *(f32 *)(bomb + 0x20) = w;
    }
    {
        u8 * m = (u8 *)marioGetPtr();
        f32 h = 18.75f;
        if (*(u32 *)m & 0x02000000U) {
            h = 0.4f * h;
        }
        *(f32 *)(bomb + 0x24) = h;
    }

    *(f32 *)(bomb + 0x28) = 35.0f;
    *(f32 *)(bomb + 0x2c) = 60.0f;
    *(f32 *)(bomb + 0x34) = *(f32 *)(p + 0x48);
    *(f32 *)(bomb + 0x38) = *(f32 *)(p + 0x4c);
    *(f32 *)(bomb + 0x3c) = *(f32 *)(p + 0x50);
    *(f32 *)(bomb + 0x40) = 0.0f;
    *(f32 *)(bomb + 0x44) = func_80150688(*(f32 *)(mp + 0x184));
    *(f32 *)(bomb + 0x48) = *(f32 *)(mp + 0x184);
    *(u32 *)(bomb + 0x14) = 0;
    {
        Vec3 z = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(bomb + 0x90) = z;
    }
    *(f32 *)(bomb + 0x9c) = 0.0f;
    return bomb;
}

static inline s32 _isKaze_8015d268(u8 * hit) {
    if (hit != NULL && strcmp(hitGetName(hit), lbl_80334e48 + 0x18e) != 0 && (hitGetAttr(hit) & 0x80000000U) &&
        strcmp(mobjGetModelName(*(void **)(hit + 0x100)), lbl_80334e48 + 0x18f) == 0) {
        return 1;
    }
    return 0;
}

void func_8015d268(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    f32 dist;
    f32 s, c;
    Vec3 tmp;

    dist = func_8011d440();
    dist += 30.0f;
    dist += func_80121f40();
    if (_isKaze_8015d268(*(u8 **)(p + 0xd8))) {
        dist *= 0.75f;
    }

    if (!marioCheck3d()) {
        if (*(u32 *)mp & 0x00100000U) {
            sincosf(180.0f + *(f32 *)(mp + 0x178), &s, &c);
        } else {
            sincosf(func_8015051c(180.0f + *(f32 *)(mp + 0x184)), &s, &c);
        }
    } else if (*(f32 *)(mp + 0x148)) {
        sincosf(180.0f + *(f32 *)(mp + 0x178), &s, &c);
    } else {
        sincosf(180.0f + *(f32 *)(mp + 0x174), &s, &c);
    }

    PSVECScale((Vec3 *)(mp + 0x1364), &tmp, s * dist);
    PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(p + 0x20));
    PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c * dist);
    PSVECAdd((Vec3 *)(p + 0x20), &tmp, (Vec3 *)(p + 0x20));
}

s32 func_8016a5c8(void * arg1, s32 type) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * gw = (u8 *)guideGetWork();
    (void)arg1;

    switch (type) {
        case 2:
        case 11: {
            s32 i, total;
            *(u32 *)(mp + 4) &= ~0x4000U;
            marioUpdateCharProperties();
            if (type == 7) {
                f32 val;
                if (func_8012c188(&val, marioGetHitboxHeight_BowserSpecial())) {
                    *(f32 *)(mp + 0xc0) = val;
                    *(u32 *)mp |= 0x80000000U;
                }
                if (func_8012c0f8(&val, marioGetHitboxWidthRaw())) {
                    *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = val;
                    *(u32 *)mp |= 0x80000000U;
                }
            }
            *(f32 *)(gw + 0x6c) = 1.0f;
            *(f32 *)(gw + 0x68) = 1.0f;
            *(f32 *)(gw + 0x64) = 1.0f;
            total = fairyGetNum() + fairyGetNumExtra();
            for (i = 0; i < total; i++) {
                u8 * f = (u8 *)fairyIdToPtr(i);
                *(f32 *)(f + 0x88) = 1.0f;
                *(f32 *)(f + 0x84) = 1.0f;
                *(f32 *)(f + 0x80) = 1.0f;
            }
            return 1;
        }
        case 12: {
            s32 i, total;
            *(u32 *)(mp + 4) &= ~0x4000U;
            marioUpdateCharProperties();
            *(f32 *)(gw + 0x6c) = 1.0f;
            *(f32 *)(gw + 0x68) = 1.0f;
            *(f32 *)(gw + 0x64) = 1.0f;
            total = fairyGetNum() + fairyGetNumExtra();
            for (i = 0; i < total; i++) {
                u8 * f = (u8 *)fairyIdToPtr(i);
                *(f32 *)(f + 0x88) = 1.0f;
                *(f32 *)(f + 0x84) = 1.0f;
                *(f32 *)(f + 0x80) = 1.0f;
            }
            return 1;
        }
    }
    return 0;
}

void * func_80164048(Vec3 * pos, f32 * outDist, f32 rad, f32 height) {
    u8 * bomb;
    Vec3 g1, g2;
    f32 hdist;

    marioGetPtr();
    bomb = (u8 *)func_80130e80(0);
    if (bomb == NULL) {
        return NULL;
    }
    {
        s32 ok;
        if (*(u16 *)bomb & 0x10U) {
            ok = 0;
        } else if (*(s16 *)(bomb + 2) != marioCheck3d()) {
            ok = 0;
        } else if (*(u16 *)bomb & 0x20U) {
            ok = 0;
        } else if (*(u16 *)bomb & 0x40U) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (!ok) {
            return NULL;
        }
    }

    marioGravityDotProduct(pos, &g1);
    marioGravityDotProduct((Vec3 *)(bomb + 0x34), &g2);
    if (*(s16 *)(bomb + 2) == 0) {
        hdist = __fabsf(g1.x - g2.x);
    } else {
        hdist = distABf(g1.x, g1.z, g2.x, g2.z);
    }
    if (hdist > 0.5f * (rad + *(f32 *)(bomb + 0x20))) {
        return NULL;
    }

    if (g1.y > g2.y) {
        if (g1.y - g2.y > *(f32 *)(bomb + 0x24)) {
            return NULL;
        }
    } else {
        if (g2.y - g1.y > height) {
            return NULL;
        }
    }

    *outDist = PSVECDistance(pos, (Vec3 *)(bomb + 0x34));
    return bomb;
}

void * func_80162328(void * arg) {
    u8 * p = (u8 *)arg;
    u16 flags = *(u16 *)p;
    f32 f3;
    Vec3 pos;
    void * hit;

    if (!(flags & 0x4003U)) {
        return NULL;
    }

    if (flags & 1U) {
        f3 = *(f32 *)(p + 0x54);
    } else {
        f3 = 5.0f;
    }

    pos.x = *(f32 *)(p + 0x34);
    pos.y = *(f32 *)(p + 0x38);
    pos.z = *(f32 *)(p + 0x3c);
    hit = func_801412f8(&pos, *(f32 *)(p + 0x20), *(f32 *)(p + 0x24), f3, *(s16 *)(p + 2), (*(u16 *)p & 0x800U) ? 1 : 0);
    if (hit != NULL) {
        Vec3 gPos, gHit, gBase;
        f32 newY;
        marioGravityDotProduct((Vec3 *)(p + 0x34), &gPos);
        marioGravityDotProduct(&pos, &gHit);
        marioGravityDotProduct((Vec3 *)(p + 0x80), &gBase);

        newY = ((f32)(s32)(10.0f * (gHit.y - *(f32 *)(p + 0x24)) + 0.5f) / 10.0f) - 1.0f;
        gHit.y = newY;
        if (!(*(u16 *)p & 2U) && newY < gBase.y) {
            gHit.y = gBase.y;
        }
        gPos.y = gHit.y;
        marioApplyGravity(&gPos, (Vec3 *)(p + 0x34));

        if (!(*(u16 *)p & 0x4000U)) {
            f32 a = -0.05f;
            f32 b = -0.3f;
            f32 g = -10.0f;
            *(u16 *)p = (u16)((*(u16 *)p & ~1U) | 2U);
            if (*(u16 *)p & 0x800U) {
                a *= 0.47f;
                b *= 0.47f;
                g *= 0.47f;
            }
            func_80144e44(p + 0x4c, a, b, 0.0f, 0.0f, g);
        }
    }
    return hit;
}


static inline void __GXPosition3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}
static inline void __GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    *(volatile u8 *)0xCC008000 = r;
    *(volatile u8 *)0xCC008000 = g;
    *(volatile u8 *)0xCC008000 = b;
    *(volatile u8 *)0xCC008000 = a;
}
void func_8015801c(s32 idx1, s32 idx2, u32 hue) {
    GXColor hsv = {0, 0xaa, 0xff, 0xff};
    GXColor hsvArg, rgb;
    u8 h1 = (u8)(64.0f * lbl_804278e8[idx1].y + (f32)hue);
    hsv.r = h1;
    hsvArg = hsv;
    rgb = HSV2RGB(&hsvArg);
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx1].x;
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx1].y;
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx1].z;
    *(volatile u8 *)0xCC008000 = rgb.r;
    *(volatile u8 *)0xCC008000 = rgb.g;
    *(volatile u8 *)0xCC008000 = rgb.b;
    *(volatile u8 *)0xCC008000 = rgb.a;

    hsv.r = (u8)(64.0f * lbl_804278e8[idx2].y + (f32)hue);
    hsvArg = hsv;
    rgb = HSV2RGB(&hsvArg);
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx2].x;
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx2].y;
    *(volatile f32 *)0xCC008000 = lbl_804278e8[idx2].z;
    *(volatile u8 *)0xCC008000 = rgb.r;
    *(volatile u8 *)0xCC008000 = rgb.g;
    *(volatile u8 *)0xCC008000 = rgb.b;
    *(volatile u8 *)0xCC008000 = rgb.a;
}


/* === Batch 6: 15 small functions (4,904 B) === */
void func_8016436c(void * arg, Vec3 * dir, f32 spd);
void func_8016af90(void * arg);
void func_80159c44(void * arg);
void func_8015aba8(void * arg);
void func_8016c7f8(void);
s32 func_801566bc(void * arg1, Vec3 * pos, s32 mode);
s32 func_801568f0(void * arg1, Vec3 * pos, s32 mode);
s32 func_80156b24(void * arg1, Vec3 * pos, s32 mode);
s32 func_80156d58(void * arg1, Vec3 * pos, s32 mode);
void * func_801641e4(Vec3 * pos, f32 * outDist, f32 rad);
void func_801586dc(void * arg);
void func_8015eebc(void);
void func_8015c310(void * arg);
void func_8015fee4(s32 type, Vec3 * pos, s32 flag);
void func_8015b878(void * arg, Vec3 * pos, void * arg3);

extern void func_8015980c(void);
extern void func_801599f8(void);
extern void * func_80152a44(s32 a, void * b, void * c, void * d, void * e);
extern void func_80113524(void);
// removed: extern void func_80158648(s32 camId, void * param);
extern void PSMTX44MultVec(void * m, Vec3 * src, Vec3 * dst);
// removed: extern s32 func_80133000(Vec3 * a, Vec3 * b, Vec3 * c, s32 d, f32 * e);
// already declared
// already declared
extern void func_8009461c(s32 a, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern void func_8015b264(void * a, void * b);
extern void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);

void func_8016436c(void * arg, Vec3 * dir, f32 spd) {
    u8 * p = (u8 *)arg;
    u16 flags;

    if (*(s32 *)(p + 0x14) >= 20) {
        return;
    }
    flags = *(u16 *)p;
    if (flags & 0x10U) {
        return;
    }
    if (flags & 0x40U) {
        return;
    }
    if (!*(f32 *)(p + 0x9c) && !spd) {
        return;
    }

    if (spd) {
        if (!*(f32 *)(p + 0x9c)) {
            *(u16 *)p |= 0x4000U;
            *(u16 *)p &= ~3U;
        }
        if (PSVecMag(dir)) {
            PSVECNormalize(dir, (Vec3 *)(p + 0x90));
        } else {
            Vec3 z = {0.0f, 0.0f, 0.0f};
            *(Vec3 *)(p + 0x90) = z;
        }
        *(f32 *)(p + 0x9c) = spd / 60.0f;
    } else {
        *(f32 *)(p + 0x9c) = 0.0f;
        if (*(void **)(p + 0x30) == NULL && !(*(u16 *)p & 4U)) {
            f32 a = -0.05f;
            f32 b = -0.3f;
            f32 g = -10.0f;
            if (*(u16 *)p & 0x800U) {
                a *= 0.47f;
                b *= 0.47f;
                g *= 0.47f;
            }
            func_80144e44(p + 0x4c, a, b, 0.0f, 0.0f, g);
            *(u16 *)p |= 2U;
        }
        *(u16 *)p &= ~0x4000U;
    }
}

void func_8016af90(void * arg) {
    u8 * mp = (u8 *)arg;
    u8 * gw;
    u8 * fp;
    const char * frmName;
    s32 total, i;

    if (*(u32 *)(mp + 0xc) & 1U) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x4000U) {
        return;
    }

    gw = (u8 *)guideGetWork();
    fp = (u8 *)fairyItemIdToPtr(0xe4);
    frmName = (const char *)lbl_805ae090;
    if ((func_80068254((void *)frmName) != NULL) ? 1 : 0) {
        func_800698ac((void *)frmName);
    }
    if (*(u32 *)(mp + 0x378) != 0xffffffffU) {
        spsndSFXOff(*(s32 *)(mp + 0x378));
        *(s32 *)(mp + 0x378) = -1;
    }
    marioUpdateCharProperties();
    *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0x36c);
    *(f32 *)(mp + 0xc0) = *(f32 *)(mp + 0x370);
    *(f32 *)(mp + 0xc4) = *(f32 *)(mp + 0x36c);
    if (*(u32 *)(mp + 0x374) & 0x80000000U) {
        *(u32 *)mp |= 0x80000000U;
    }
    *(f32 *)(gw + 0x6c) = 1.0f;
    *(f32 *)(gw + 0x68) = 1.0f;
    *(f32 *)(gw + 0x64) = 1.0f;
    total = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < total; i++) {
        u8 * f = (u8 *)fairyIdToPtr(i);
        *(f32 *)(f + 0x88) = 1.0f;
        *(f32 *)(f + 0x84) = 1.0f;
        *(f32 *)(f + 0x80) = 1.0f;
    }
    fairyEnterRunMode(fp, 2);
    *(s32 *)(fp + 8) = 5;
    *(u16 *)fp &= ~0x10U;
    *(u32 *)mp &= ~0x300U;
}

void func_80159c44(void * arg) {
    s32 count;
    s32 i;
    u8 * base = (u8 *)arg;
    u8 * p1;
    count = *(s32 *)(base + 0x14);
    p1 = base + 0x18;

    for (i = 0; i < count; i++, p1 += 0xb8) {
        u32 f1 = *(u32 *)p1;
        u32 bit1;
        u8 * p2;
        s32 j;

        if (!(f1 & 1U) || (f1 & 4U) || *(void **)(p1 + 0xb0) != NULL || *(void **)(p1 + 0xb4) != NULL) {
            continue;
        }
        bit1 = f1 & 0x20U;
        p2 = base + 0x18;
        for (j = 0; j < count; j++, p2 += 0xb8) {
            u32 f2;
            f32 dx, dz;
            if (i == j) {
                continue;
            }
            f2 = *(u32 *)p2;
            if (!(f2 & 1U) || (f2 & 4U) || *(void **)(p2 + 0xb0) != NULL || *(void **)(p2 + 0xb4) != NULL) {
                continue;
            }
            if (__fabsf(*(f32 *)(p1 + 0x18) - *(f32 *)(p2 + 0x18)) > 5.0f) {
                continue;
            }
            dx = *(f32 *)(p2 + 0x14) - *(f32 *)(p1 + 0x14);
            dz = *(f32 *)(p2 + 0x1c) - *(f32 *)(p1 + 0x1c);
            if ((f32)sqrt(dx * dx + dz * dz) > 30.0f) {
                continue;
            }
            if (bit1 != (*(u32 *)p2 & 0x20U)) {
                continue;
            }
            *(void **)(p2 + 0xb4) = *(void **)(p1 + 0xb4);
            *(void **)(p2 + 0xb0) = p1;
            *(void **)(p1 + 0xb4) = p2;
        }
    }
}

void func_8015aba8(void * arg) {
    u8 * p = (u8 *)arg;
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)(p + 0xc);
    u8 * entry = work + 0x18;
    const char * poseName;
    s32 i;

    for (i = 0; i < *(s32 *)(work + 0x14); i++, entry += 0xb8) {
        if (*(u32 *)entry & 2U) {
            *(u32 *)entry = 1U;
        }
    }
    *(f32 *)(work + 0x10) = 0.0f;

    switch (*(s32 *)work) {
        case 0: poseName = lbl_80334e48 + 0x69; break;
        case 1: poseName = lbl_80334e48 + 0x75; break;
        case 2: poseName = lbl_80334e48 + 0x81; break;
        case 3: poseName = lbl_80334e48 + 0x8d; break;
        default:
            __assert2(lbl_80334e48, 0xe97, lbl_80334e48 + 0x26, lbl_80334e48 + 0x15c);
            break;
    }

    *(void **)(work + 0xc) = (void *)func_801590d4(*(s32 *)work);
    *(s32 *)(work + 8) = animPoseEntry(poseName, 0);
    *(void **)(work + 4) = func_80152a44(*(s32 *)(work + 0x14), *(void **)(work + 0xc), (void *)func_8015948c, (void *)func_8015980c, (void *)func_801599f8);
    *(u32 *)(mp + 0x10) |= 0x4000U;
}

void func_8016c7f8(void) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * fp = (u8 *)fairyItemIdToPtr(0xe1);
    u32 f4 = *(u32 *)(mp + 4);

    if (f4 & 0x00800000U) {
        s32 chg = 1;
        if (f4 & 0x00400000U) {
            marioChgMot(0x2d);
        } else if (*(void **)(mp + 0x1c4) != NULL) {
            marioChgMot(0x2d);
        } else {
            Vec3 z = {0.0f, 0.0f, 0.0f};
            *(Vec3 *)(mp + 0x8c) = z;
            *(u32 *)(mp + 4) &= ~0x00800000U;
            if (fp != NULL) {
                *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
                fairyEnterRunMode(fp, 2);
            }
            chg = 0;
        }
        if (!chg) {
            u32 fc = *(u32 *)(mp + 0xc);
            if (fc & 0x00100000U) {
                *(u32 *)(mp + 0xc) = fc & ~0x00100000U;
                marioChgMot(0x47);
                *(u32 *)mp |= 0x10000000U;
            } else if (fc & 0x00200000U) {
                *(u32 *)(mp + 0xc) = fc & ~0x00200000U;
                marioChgMot(0x48);
                *(u32 *)mp |= 0x10000000U;
            } else if (fc & 0x10U) {
                *(u32 *)(mp + 0xc) = fc & ~0x10U;
            } else if (*(u32 *)(mp + 4) & 0x100U) {
                func_80113524();
            }
        }
    }
}

s32 func_801566bc(void * arg1, Vec3 * pos, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    void * eff;

    if (mode == 1) {
        *(f32 *)(p + 8) = 1800.0f;
        *(void **)(p + 0xc) = func_800c59c8(3, pos->x, pos->y, pos->z);
        if (!(*(u32 *)p & 8U)) {
            spsndSFXOn_3D(lbl_80334e48 + 0x59, (Vec3 *)(mp + 0x5c));
        }
        *(u32 *)(mp + 0x10) |= 2U;
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 1800.0f;
    }

    eff = *(void **)(p + 0xc);
    func_800c5af8(eff, pos->x, pos->y, pos->z);
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(eff);
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~2U;
    return 1;
}

s32 func_801568f0(void * arg1, Vec3 * pos, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    void * eff;

    if (mode == 1) {
        *(f32 *)(p + 8) = 1800.0f;
        *(void **)(p + 0xc) = func_800c59c8(4, pos->x, pos->y, pos->z);
        if (!(*(u32 *)p & 8U)) {
            spsndSFXOn_3D(lbl_80334e48 + 0x59, (Vec3 *)(mp + 0x5c));
        }
        *(u32 *)(mp + 0x10) |= 4U;
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 1800.0f;
    }

    eff = *(void **)(p + 0xc);
    func_800c5af8(eff, pos->x, pos->y, pos->z);
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(eff);
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~4U;
    return 1;
}

s32 func_80156b24(void * arg1, Vec3 * pos, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    void * eff;

    if (mode == 1) {
        *(f32 *)(p + 8) = 1800.0f;
        *(void **)(p + 0xc) = func_800c59c8(2, pos->x, pos->y, pos->z);
        if (!(*(u32 *)p & 8U)) {
            spsndSFXOn_3D(lbl_80334e48 + 0x59, (Vec3 *)(mp + 0x5c));
        }
        *(u32 *)(mp + 0x10) |= 8U;
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 1800.0f;
    }

    eff = *(void **)(p + 0xc);
    func_800c5af8(eff, pos->x, pos->y, pos->z);
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(eff);
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~8U;
    return 1;
}

s32 func_80156d58(void * arg1, Vec3 * pos, s32 mode) {
    u8 * p = (u8 *)arg1;
    u8 * mp = (u8 *)marioGetPtr();
    void * eff;

    if (mode == 1) {
        *(f32 *)(p + 8) = 1800.0f;
        *(void **)(p + 0xc) = func_800c59c8(1, pos->x, pos->y, pos->z);
        if (!(*(u32 *)p & 8U)) {
            spsndSFXOn_3D(lbl_80334e48 + 0x59, (Vec3 *)(mp + 0x5c));
        }
        *(u32 *)(mp + 0x10) |= 0x10U;
    } else if (mode == 2) {
        *(f32 *)(p + 8) = 1800.0f;
    }

    eff = *(void **)(p + 0xc);
    func_800c5af8(eff, pos->x, pos->y, pos->z);
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)(p + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 8) > 0.0f) {
        return 0;
    }
    effSoftDelete(eff);
    *(void **)(p + 0xc) = NULL;
    *(u32 *)(mp + 0x10) &= ~0x10U;
    return 1;
}

void * func_801641e4(Vec3 * pos, f32 * outDist, f32 rad) {
    u8 * bomb;
    Vec3 g1, g2;
    f32 d;

    marioGetPtr();
    bomb = (u8 *)func_80130e80(0);
    if (bomb == NULL) {
        return NULL;
    }
    if (!((*(u16 *)bomb & 0x10U) ? 0 : (*(s16 *)(bomb + 2) != marioCheck3d()) ? 0 : (*(u16 *)bomb & 0x20U) ? 0 : (*(u16 *)bomb & 0x40U) ? 0 : 1)) {
        return NULL;
    }

    marioGravityDotProduct(pos, &g1);
    marioGravityDotProduct((Vec3 *)(bomb + 0x34), &g2);
    g2.y += 0.5f * *(f32 *)(bomb + 0x24);
    if (*(s16 *)(bomb + 2) == 0) {
        d = distABf(g1.x, g1.y, g2.x, g2.y);
    } else {
        d = PSVECDistance(&g1, &g2);
    }
    if (rad < d) {
        return NULL;
    }
    *outDist = d;
    return bomb;
}

void func_801586dc(void * arg) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * work = *(u8 **)((u8 *)arg + 0xc);
    s32 show = 1;
    Vec3 pos;
    f32 z;

    pos.x = *(f32 *)(mp + 0x5c);
    pos.y = *(f32 *)(mp + 0x60);
    pos.z = *(f32 *)(mp + 0x64);
    PSMTX44MultVec((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x94, &pos, &pos);
    z = 5000.0f * pos.z + 5000.0f;
    if (z < 0.0f) {
        z = 0.0f;
    } else if (z > 10000.0f) {
        z = 10000.0f;
    }
    z *= -1.0f;

    if ((*(u32 *)(mp + 8) & 1U) && !(*(u32 *)(mp + 8) & 0x80U)) {
        show = 0;
    }
    if (*(s32 *)(work + 0x14) != 0 && show != 0) {
        dispEntry(*(s32 *)(mp + 0x120), 7, (void (*)(s32, void *))func_801581a4, arg, z);
    }
    if (*(s32 *)(work + 0x10) != -1) {
        dispEntry(1, 7, (void (*)(s32, void *))func_80158648, arg, z);
    }
}

static inline u8 * _findStatusNode_eebc(u32 id) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * node = *(u8 **)(mp + 0x1300);
    while (node != NULL) {
        if (*(u32 *)(node + 4) == id) {
            return node;
        }
        node = *(u8 **)(node + 0x20);
    }
    return NULL;
}

void func_8015eebc(void) {
    u8 * node = _findStatusNode_eebc(0x8000U);
    u8 * work = (node != NULL) ? *(u8 **)(node + 0xc) : NULL;
    u8 * mp2 = (u8 *)marioGetPtr();
    if (work != NULL) {
        Vec3 pos, hitPos, dir, scaled;
        f32 dist;
        pos.x = *(f32 *)(mp2 + 0x5c);
        pos.y = *(f32 *)(mp2 + 0x60);
        pos.z = *(f32 *)(mp2 + 0x64);
        sincosf(*(f32 *)(mp2 + 0x170), &dir.x, &dir.z);
        dir.y = 0.0f;
        dist = 10.0f;
        if (func_80133000(&pos, &dir, &hitPos, NULL, &dist) && dist < 5.0f) {
            dist -= 3.0f;
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            PSVECScale(&dir, &scaled, dist);
        } else {
            PSVECScale(&dir, &scaled, 5.0f);
        }
        PSVECAdd((Vec3 *)(mp2 + 0x5c), &scaled, (Vec3 *)(work + 0x14));
    }
}

void func_8015c310(void * arg) {
    u8 * p = (u8 *)arg;
    Mtx34 m;
    f32 q[4];
    Vec3 diff;
    f32 t;

    *(f32 *)(p + 0x50) = 0.0f;
    *(f32 *)(p + 0x10) += marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) >= 5.0f) {
        *(f32 *)(p + 0x10) = 0.0f;
        func_8015b184(p, 0);
        return;
    }

    m[0][0] = *(f32 *)(p + 0x7c);
    m[1][0] = *(f32 *)(p + 0x80);
    m[2][0] = *(f32 *)(p + 0x84);
    m[0][1] = *(f32 *)(p + 0x88);
    m[1][1] = *(f32 *)(p + 0x8c);
    m[2][1] = *(f32 *)(p + 0x90);
    m[0][2] = *(f32 *)(p + 0x94);
    m[1][2] = *(f32 *)(p + 0x98);
    m[2][2] = *(f32 *)(p + 0x9c);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    QUATMtx(q, m);

    t = *(f32 *)(p + 0x10) / 5.0f;
    QUATSlerp(p + 0xa4, q, p + 0xb4, t);
    PSVECSubtract((Vec3 *)(p + 0x14), (Vec3 *)(p + 0x2c), &diff);
    PSVECScale(&diff, &diff, t);
    PSVECAdd((Vec3 *)(p + 0x2c), &diff, (Vec3 *)(p + 0x38));
}

void func_8015fee4(s32 type, Vec3 * pos, s32 flag) {
    u8 * mp;
    f32 s;
    Vec3 scale;

    if (flag != 0) {
        return;
    }
    mp = (u8 *)marioGetPtr();
    if (*(u32 *)(mp + 4) & 0x4000U) {
        s = 0.35f;
    } else {
        s = 1.0f;
    }
    switch (type) {
        case 0: { Vec3 v = {s, s, s}; scale = v; break; }
        case 1: { Vec3 v = {s, s, s}; scale = v; break; }
        case 2: { Vec3 v = {s, -s, s}; scale = v; break; }
        case 3: { Vec3 v = {s, -s, s}; scale = v; break; }
    }
    func_8009461c(0, pos->x, pos->y, pos->z, scale.x, scale.y, scale.z);
}

void func_8015b878(void * arg, Vec3 * pos, void * arg3) {
    if (*(s32 *)((u8 *)arg + 0xc) != 40) {
        u8 * p = (u8 *)arg;
        Mtx34 m;

        m[0][0] = *(f32 *)(p + 0x7c);
        m[1][0] = *(f32 *)(p + 0x80);
        m[2][0] = *(f32 *)(p + 0x84);
        m[0][1] = *(f32 *)(p + 0x88);
        m[1][1] = *(f32 *)(p + 0x8c);
        m[2][1] = *(f32 *)(p + 0x90);
        m[0][2] = *(f32 *)(p + 0x94);
        m[1][2] = *(f32 *)(p + 0x98);
        m[2][2] = *(f32 *)(p + 0x9c);
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        QUATMtx(p + 0xa4, m);

        *(f32 *)(p + 0xb4) = *(f32 *)(p + 0xa4);
        *(f32 *)(p + 0xb8) = *(f32 *)(p + 0xa8);
        *(f32 *)(p + 0xbc) = *(f32 *)(p + 0xac);
        *(f32 *)(p + 0xc0) = *(f32 *)(p + 0xb0);

        *(f32 *)(p + 0x2c) = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0x30) = *(f32 *)(p + 0x18);
        *(f32 *)(p + 0x34) = *(f32 *)(p + 0x1c);
        *(f32 *)(p + 0x38) = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0x3c) = *(f32 *)(p + 0x18);
        *(f32 *)(p + 0x40) = *(f32 *)(p + 0x1c);

        *(f32 *)(p + 0x14) = pos->x;
        *(f32 *)(p + 0x18) = pos->y;
        *(f32 *)(p + 0x1c) = pos->z;

        func_8015b264(p, arg3);
        func_8015b184(p, 40);
    }
}

/* === Batch 7 === */
extern f32 marioGetJumpParaDef(s32);
extern s32 func_80174880(void);
extern s32 func_80057ec4(s32);
extern void func_80144f44(void *);
extern const char * animPoseGetCurrentAnim(s32);
extern void func_80145108(void *);
extern s32 spsndSFX_chkName(const char *);

s32 func_80158a64(void * param_1, s32 param_2, s32 param_3);
s32 func_80158c98(void * param_1, s32 param_2, s32 param_3);
void func_80166b34(f32 * param_1, f32 * param_2);
void func_8015bc00(u8 * p, void * hit);
s32 func_8016cbac(u8 * p, u32 mode);
void func_8015a1e8(u8 * p);
void func_80161bec(s32 param);
void func_80165140(u8 * mp);
void func_8016a804(const char * name, s32 x, s32 y, s32 w, s32 h);
void func_8015601c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void func_8016bfe8(u8 * mp);
f32 func_80158888(void);
void func_8016c568(u8 * mp);
void func_80163f44(u8 * p);
void func_8015ad00(u8 * p, s32 pose);
void func_8016a3bc(void);
s32 func_8015ad8c(u8 * p);
s32 func_80161b78(void);
void func_8015e598(u8 * p);

s32 func_80158a64(void * param_1, s32 param_2, s32 param_3) {
    u8 * mp = (u8 *)marioGetPtr();
    (void)param_2;
    if (param_3 == 1) {
        *(f32 *)((u8 *)param_1 + 8) = 2400.0f;
        *(f32 *)((u8 *)gp + 0x1c) = 2.0f;
        *(void **)((u8 *)param_1 + 0xc) = func_800af9d8(4);
        *(u32 *)(mp + 0x10) |= 0x400U;
        marioEffectFlagOn(4);
    } else if (param_3 == 2) {
        *(f32 *)((u8 *)param_1 + 8) = 2400.0f;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)((u8 *)param_1 + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)((u8 *)param_1 + 8) > 0.0f) {
        return 0;
    }
    *(f32 *)((u8 *)gp + 0x1c) = 1.0f;
    effSoftDelete(*(void **)((u8 *)param_1 + 0xc));
    *(void **)((u8 *)param_1 + 0xc) = 0;
    *(u32 *)(mp + 0x10) &= ~0x400U;
    marioEffectFlagOff(4);
    return 1;
}

s32 func_80158c98(void * param_1, s32 param_2, s32 param_3) {
    u8 * mp = (u8 *)marioGetPtr();
    (void)param_2;
    if (param_3 == 1) {
        *(f32 *)((u8 *)param_1 + 8) = 600.0f;
        *(f32 *)((u8 *)gp + 0x1c) = 0.5f;
        *(void **)((u8 *)param_1 + 0xc) = func_800af9d8(3);
        *(u32 *)(mp + 0x10) |= 0x800U;
        marioEffectFlagOn(8);
    } else if (param_3 == 2) {
        *(f32 *)((u8 *)param_1 + 8) = 600.0f;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (!func_801562a8()) {
        return 0;
    }
    *(f32 *)((u8 *)param_1 + 8) -= marioGameGetSpeedScale();
    if (*(f32 *)((u8 *)param_1 + 8) > 0.0f) {
        return 0;
    }
    *(f32 *)((u8 *)gp + 0x1c) = 1.0f;
    effSoftDelete(*(void **)((u8 *)param_1 + 0xc));
    *(void **)((u8 *)param_1 + 0xc) = 0;
    *(u32 *)(mp + 0x10) &= ~0x800U;
    marioEffectFlagOff(8);
    return 1;
}

void func_80166b34(f32 * param_1, f32 * param_2) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 maxSpd = *(f32 *)(mp + 0x150);
    f32 maxJump = marioGetJumpParaDef(8);
    f32 spd;
    if (*(u32 *)mp & 0x02000000U) {
        maxSpd = 0.4f * maxSpd;
        maxJump = 0.48f * maxJump;
    }
    spd = *(f32 *)(mp + 0x148);
    if (spd > maxSpd) {
        spd = maxSpd;
    }
    *param_1 = 50.0f * (spd / maxSpd) + 100.0f;
    if ((*(u32 *)mp & 0x00010000U) && func_80174880()) {
        f32 j;
        func_80144ebc(mp + 0xcd8);
        j = *(f32 *)(mp + 0xcf4);
        if (j > maxJump) {
            j = maxJump;
        }
        if (j < 1.0f) {
            *param_2 = 10.0f;
        } else {
            *param_2 = 10.0f + (25.0f * j) / maxJump;
        }
    } else {
        *param_2 = 5.0f;
    }
}

void func_8015bc00(u8 * p, void * hit) {
    u8 * mp = (u8 *)marioGetPtr();
    if (marioCheck3d() == 1) {
        return;
    }
    if (*(s32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x158) != 1) {
        return;
    }
    if (func_80057ec4(*(s32 *)(mp + 0x120)) != 0) {
        return;
    }
    if (!(*(u32 *)p & 0x400U)) {
        if (hit != 0 && (hitGetAttr(hit) & 0x1000U)) {
            *(u32 *)p |= 0x400U;
        }
    } else {
        if (1.0f == *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0xec)) {
            Vec3 v2;
            Vec3 v1;
            sincosf(*(f32 *)(mp + 0x170), &v2.x, &v2.z);
            v2.y = 0.0f;
            PSVECSubtract((Vec3 *)(mp + 0x5c), (Vec3 *)(p + 0x14), &v1);
            PSVECScale(&v2, &v1, PSVECDotProduct(&v2, &v1));
            PSVECAdd((Vec3 *)(p + 0x14), &v1, (Vec3 *)(p + 0x14));
            *(u32 *)p &= ~0x400U;
        }
    }
}

s32 func_8016cbac(u8 * p, u32 mode) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * fp = *(u8 **)(p + 4);
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 12: {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0x8c) = z;
        *(u32 *)(mp + 4) &= ~0x00800000U;
        *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
        fairyEnterRunMode(fp, 2);
        return 1;
    }
    case 7:
    case 11:
        if (*(u16 *)(mp + 0x2c) != 0x2d) {
            Vec3 z = { 0.0f, 0.0f, 0.0f };
            *(Vec3 *)(mp + 0x8c) = z;
            *(u32 *)(mp + 4) &= ~0x00800000U;
            *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
            fairyEnterRunMode(fp, 2);
        }
        return 1;
    default:
        break;
    }
    return 0;
}

void func_8015a1e8(u8 * p) {
    u8 * entry = p + 0x18;
    s32 i;
    if (*(f32 *)(p + 0x10) <= 0.0f) {
        return;
    }
    *(f32 *)(p + 0x10) -= marioGameGetSpeedScale();
    if (*(f32 *)(p + 0x10) > 0.0f) {
        return;
    }
    *(f32 *)(p + 0x10) = 0.0f;
    for (i = 0; i < *(s32 *)(p + 0x14); i++, entry += 0xb8) {
        u32 fl = *(u32 *)entry;
        if ((fl & 1U) && !(fl & 0x40U) && !(fl & 0x30U)) {
            if ((fl & 1U) && *(s32 *)(entry + 4) != 3) {
                *(s32 *)(entry + 4) = 3;
                *(u32 *)entry |= 0x10000U;
            }
            func_80144f44(entry);
            *(f32 *)(entry + 0xa4) = *(f32 *)(entry + 0x14);
            *(f32 *)(entry + 0xa8) = *(f32 *)(entry + 0x18);
            *(f32 *)(entry + 0xac) = *(f32 *)(entry + 0x1c);
            *(u32 *)entry = (*(u32 *)entry | 0x10U) & ~0x20U;
            spsndSFXOn_3D(lbl_80334e48 + 0x134, entry + 0x14);
        }
    }
}

void func_80161bec(s32 param) {
    u8 * mp = (u8 *)marioGetPtr();
    marioChgMot2(0x18);
    *(f32 *)(mp + 0x50) = 0.0f;
    *(f32 *)(mp + 0x148) = 0.0f;
    {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0x8c) = z;
    }
    {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0x98) = z;
    }
    *(u32 *)mp &= ~0x000f0000U;
    *(u32 *)(mp + 4) &= ~1U;
    *(u32 *)mp |= 0x10000600U;
    if (param == 1) {
        *(u32 *)(mp + 8) |= 1U;
    }
    *(s32 *)(mp + 0x3c) = 0x1e;
    marioDropCatch();
    spsndBGMOff(0);
    spsndBGMOff(1);
    spsndBGMOff(2);
    {
        spsndBGMOn(0, lbl_803351d0 + 0x15f);
        spsndSFXOn(lbl_803351d0 + 0x16c);
    }
}

void func_80165140(u8 * mp) {
    if (!func_80130ed8(0)) {
        u8 * fp = (u8 *)fairyItemIdToPtr(0xde);
        {
            Vec3 one = { 1.0f, 1.0f, 1.0f };
            *(Vec3 *)(fp + 0x80) = one;
        }
        {
            Vec3 z = { 0.0f, 0.0f, 0.0f };
            *(Vec3 *)(fp + 0xa4) = z;
        }
        *(u16 *)fp = (u16)(*(u16 *)fp & ~2U);
        fairyEnterRunMode(fp, 2);
    }
    if (!(*(u32 *)(mp + 0x37c) & 0x100U)) {
        *(u32 *)mp &= ~0x100U;
    }
    if (*(u32 *)(mp + 0x37c) & 0x10000U) {
        *(u32 *)mp |= 0x10000U;
    }
    if (*(u32 *)(mp + 0x37c) & 0x20000U) {
        *(u32 *)mp |= 0x20000U;
    }
    *(u32 *)(mp + 0x37c) = 0;
}

#pragma dont_inline on
void func_8016a804(const char * name, s32 x, s32 y, s32 w, s32 h) {
    u8 * eff = (u8 *)func_80068254((void *)name);
    if (x < 0) {
        x = 0;
    }
    if (y < 0) {
        y = 0;
    }
    if (x + w > 608) {
        w = 608 - x;
    }
    if (y + h > 480) {
        h = 480 - y;
    }
    y = 240 - y;
    *(f32 *)(eff + 0x58) = (f32)(x - 304);
    *(f32 *)(eff + 0x5c) = (f32)y;
    *(f32 *)(eff + 0x60) = (f32)w;
    *(f32 *)(eff + 0x64) = (f32)h;
}

#pragma dont_inline reset

void func_8015601c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * slot = mp + 0xe80;
    s32 i;
    for (i = 0; i < 32; i++, slot += 0x24) {
        if (!(*(u32 *)slot & 1U)) {
            *(u32 *)slot = b | 0x40000001U;
            *(u32 *)(slot + 4) = a;
            *(u32 *)(slot + 0xc) = c;
            *(u32 *)(slot + 0x10) = d;
            *(u32 *)(slot + 0x14) = e;
            *(u32 *)(slot + 0x18) = f;
            if (*(u8 **)(mp + 0x1304) != 0) {
                *(u8 **)(*(u8 **)(mp + 0x1304) + 0x20) = slot;
                *(u8 **)(slot + 0x1c) = *(u8 **)(mp + 0x1304);
            } else {
                *(u8 **)(mp + 0x1300) = slot;
                *(u8 **)(slot + 0x1c) = 0;
            }
            *(u8 **)(mp + 0x1304) = slot;
            *(u8 **)(slot + 0x20) = 0;
            return;
        }
    }
    __assert2(lbl_803355d0, 0x2a7, lbl_803355d0 + 0x26, lbl_803355d0 + 0x28);
}

void func_8016bfe8(u8 * mp) {
    void * eff;
    u8 * fp;
    if (*(u32 *)(mp + 0xc) & 1U) {
        return;
    }
    *(u32 *)mp &= ~0x80U;
    *(u32 *)(mp + 4) &= ~0x20U;
    *(u32 *)(mp + 4) &= ~0x20000000U;
    *(u32 *)(mp + 4) &= ~0x00100000U;
    {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0xb0) = z;
    }
    eff = effNameToPtr(lbl_803355d0 + 0xe8);
    if (eff != 0) {
        effSoftDelete(eff);
    }
    fp = (u8 *)fairyItemIdToPtr(0xe6);
    *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
    if (*(u32 *)(mp + 0x368) != 0xffffffffU) {
        spsndSFXOff(*(s32 *)(mp + 0x368));
    }
    func_8012caec();
}

f32 func_80158888(void);

void func_8016c568(u8 * mp) {
    u8 * fp;
    void * eff;
    *(u32 *)(mp + 8) &= ~4U;
    *(u32 *)(mp + 4) &= ~0x20U;
    *(u32 *)(mp + 8) &= ~0x100U;
    *(u32 *)(mp + 4) &= ~0x00100000U;
    *(f32 *)(mp + 0x184) = *(f32 *)(mp + 0x36c);
    *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x36c);
    marioEffectFlagOff(1);
    fp = (u8 *)fairyItemIdToPtr(0xe7);
    *(u16 *)fp = (u16)(*(u16 *)fp & ~0x10U);
    if (*(u32 *)(mp + 0x370) != 0xffffffffU) {
        spsndSFXOff(*(s32 *)(mp + 0x370));
    }
    eff = effNameToPtr(lbl_803355d0 + 0x11f);
    if (eff != 0) {
        effSoftDelete(eff);
    }
}

void func_80163f44(u8 * p) {
    if (*(s32 *)(p + 0x14) < 0x14 && !(*(u16 *)p & 0x10U)) {
        if (strcmp(animPoseGetCurrentAnim(*(s32 *)(p + 0xc)), lbl_80335410 + 0x4d) == 0) {
            animPoseSetAnim(*(s32 *)(p + 0xc), lbl_80335410 + 0x10, 1);
        }
        animPoseSetLocalTimeRate(*(s32 *)(p + 0xc), 1.0f);
        *(u16 *)p = (u16)((*(u16 *)p | 0x200U) & ~0x4000U);
        *(s32 *)(p + 0x14) = 0x5a;
    }
}

void func_8015ad00(u8 * p, s32 pose) {
    if (!((pose >= 0 && pose < 6) ? 1 : 0)) {
        __assert(lbl_803355d0, 0xea9, lbl_803355d0 + 0x109);
    }
    if ((*(u32 *)p & 1U) && *(s32 *)(p + 4) != pose) {
        *(s32 *)(p + 4) = pose;
        *(u32 *)p |= 0x10000U;
    }
}

void func_8016a3bc(void) {
    u8 * mp = (u8 *)marioGetPtr();
    void * fp;
    void * name = lbl_805ae090;
    fp = fairyItemIdToPtr(0xdd);
    *(u32 *)(mp + 0x368) = 0;
    *(u32 *)(mp + 0x36c) = 0;
    {
        bool exists = (func_80068254(name) != NULL);
        if (exists) {
            func_800698ac(name);
        }
    }
    fairySetAnim(fp, lbl_803355d0 + 0x2a);
}

s32 func_8015ad8c(u8 * p) {
    *(u32 *)p = (*(u32 *)p | 0x14U) & ~0x20U;
    func_80145108(p);
    if ((*(u32 *)p & 1U) && *(s32 *)(p + 4) != 5) {
        *(s32 *)(p + 4) = 5;
        *(u32 *)p |= 0x10000U;
    }
    spsndSFXOn_3D(lbl_80334e48 + 0x17b, p + 0x14);
    return 1;
}

s32 func_80161b78(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (!(*(u32 *)mp & 1U)) {
        return 0;
    }
    if (*(u16 *)(mp + 0x2c) != 0x18) {
        return 0;
    }
    if (*(s32 *)(mp + 0x3c) != 0x63) {
        return 0;
    }
    return spsndSFX_chkName(lbl_803351d0 + 0x16c) == 0;
}

void func_8015e598(u8 * p) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * sub = *(u8 **)(p + 0xc);
    *(s32 *)(sub + 8) = animPoseEntry(lbl_80334e48 + 0x1a1, 0);
    *(u32 *)sub |= 0x40000000U;
    *(u32 *)(mp + 0x10) |= 0x8000U;
}

extern void func_80176730(void);
extern void func_80176918(void);
extern void func_80144cf4(f32, f32, f32, f32);
extern void func_80142314(void);
extern void movePos(f32, f32, f32 *, f32 *);
extern s32 pouchGetHp(void);
extern u8 lbl_80427998[];
extern void func_80153978(s32, s32, s32 *, s32 *, s32 *, s32 *, s32);
extern void func_8012b7f8(Vec3 *, f32, f32);
extern void func_8011f45c(void *, Vec3 *, f32);
extern s32 func_8011f534(void);
extern void func_80068b84(void *, f32, f32, f32, f32);
extern void func_80154378(s32, s32, s32, s32, s32 *, s32 *);
extern s32 func_800697ec(void *);

void func_8015d424(u8 *work);
void func_80160944(u8 *mp);
void func_8016a8f8(u8 *mp);

static inline s32 canTargetNpc_d424(u8 *npc) {
    if (*(void **)(npc + 0x6c4) != 0) {
        return ((s32 (*)(u8 *))(*(void **)(npc + 0x6c4)))(npc) != 0;
    }
    if (*(s32 *)(npc + 0x2f8) == 1) {
        return 1;
    }
    if (*(s32 *)(npc + 0x2f8) == 2) {
        s32 k = *(s32 *)(npc + 0x620);
        if (k == 0x2b) return 1;
        if (k == 0x2d) return 1;
        if (k == 0x2f) return 1;
        if (k == 0x2a) return 1;
    }
    return 0;
}

void func_8015d424(u8 *work) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *npc = npcGetEntries();
    s32 maxNpc = npcGetMaxEntries();
    s32 nearMario;
    Vec3 workLocal, marioLocal;
    u8 *bestNearWork;
    u8 *bestNearMario;
    f32 bestWorkDist;
    f32 bestMarioDist;
    f32 maxWorkDist;
    s32 i;

    marioCheck3d();
    if (*(s32 *)(work + 0xc) != 0) {
        return;
    }
    nearMario = 0;
    {
        f32 d = PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(work + 0x88));
        s32 ok;
        if (d > 0.9f && d < 1.1f) {
            ok = 1;
        } else {
            ok = 0;
        }
        if (ok) {
            f32 d1 = PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(work + 0x14));
            f32 d2 = PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x5c));
            if (__fabsf(d2 - d1) < 25.0f) {
                nearMario = 1;
            }
        }
    }
    workLocal.x = PSVECDotProduct((Vec3 *)(work + 0x7c), (Vec3 *)(work + 0x14));
    workLocal.y = PSVECDotProduct((Vec3 *)(work + 0x88), (Vec3 *)(work + 0x14));
    workLocal.z = PSVECDotProduct((Vec3 *)(work + 0x94), (Vec3 *)(work + 0x14));
    marioLocal.x = PSVECDotProduct((Vec3 *)(work + 0x7c), (Vec3 *)(mp + 0x5c));
    marioLocal.y = PSVECDotProduct((Vec3 *)(work + 0x88), (Vec3 *)(mp + 0x5c));
    marioLocal.z = PSVECDotProduct((Vec3 *)(work + 0x94), (Vec3 *)(mp + 0x5c));
    if (marioCheck3d() == 0) {
        Vec3 dir, diff;
        sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
        dir.y = 0.0f;
        PSVECSubtract(&marioLocal, &workLocal, &diff);
        PSVECScale(&dir, &diff, PSVECDotProduct(&dir, &diff));
        PSVECAdd(&workLocal, &diff, &workLocal);
    }
    f32 maxMarioDist = 100.0f;
    bestWorkDist = 10000.0f;
    bestNearWork = 0;
    bestNearMario = 0;
    bestMarioDist = bestWorkDist;
    maxWorkDist = 0.5f * *(f32 *)(work + 0x70) + 50.0f;
    for (i = 0; i < maxNpc; i++, npc += 0x748) {
        u32 flags = *(u32 *)(npc + 8);
        Vec3 minW, maxW, minL, maxL, center, pWork, pMario;
        f32 width;

        if (!(flags & 1U) || (flags & 0x00400000U)) {
            continue;
        }
        if (!(flags & 0x00080000U)) {
            if (func_801be14c(mp, npc) == 0) {
                if (marioCheck3d() == 1) {
                    continue;
                }
            } else {
                if (marioCheck3d() == 0) {
                    continue;
                }
            }
        }
        if (*(s32 *)(npc + 0x338) == *(s32 *)(mp + 0x18)) {
            continue;
        }
        if (!canTargetNpc_d424(npc)) {
            continue;
        }
        if (*(s32 *)(npc + 0x49c) == 0x13e && (*(u32 *)(npc + 0x10) & 0x00040000U)) {
            continue;
        }
        if (marioGetPaneForPos(npc + 0x2a0) != *(s32 *)(mp + 0x1550)) {
            if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                continue;
            }
        }
        func_801c4afc(npc, &minW, &maxW);
        minL.x = PSVECDotProduct((Vec3 *)(work + 0x7c), &minW);
        minL.y = PSVECDotProduct((Vec3 *)(work + 0x88), &minW);
        minL.z = PSVECDotProduct((Vec3 *)(work + 0x94), &minW);
        maxL.x = PSVECDotProduct((Vec3 *)(work + 0x7c), &maxW);
        maxL.y = PSVECDotProduct((Vec3 *)(work + 0x88), &maxW);
        maxL.z = PSVECDotProduct((Vec3 *)(work + 0x94), &maxW);
        if (minL.x > maxL.x) {
            f32 tmp = minL.x;
            minL.x = maxL.x;
            maxL.x = tmp;
        }
        if (minL.y > maxL.y) {
            f32 tmp = minL.y;
            minL.y = maxL.y;
            maxL.y = tmp;
        }
        if (minL.z > maxL.z) {
            f32 tmp = minL.z;
            minL.z = maxL.z;
            maxL.z = tmp;
        }
        width = __fabsf(maxL.x - minL.x);
        center.x = 0.5f * (maxL.x + minL.x);
        center.y = minL.y;
        center.z = 0.5f * (maxL.z + minL.z);
        if (marioCheck3d() == 0) {
            Vec3 dir, diff;
            sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
            dir.y = 0.0f;
            PSVECSubtract(&workLocal, &center, &diff);
            PSVECScale(&dir, &diff, PSVECDotProduct(&dir, &diff));
            PSVECAdd(&center, &diff, &pWork);
            PSVECSubtract(&marioLocal, &center, &diff);
            PSVECScale(&dir, &diff, PSVECDotProduct(&dir, &diff));
            PSVECAdd(&center, &diff, &pMario);
        } else {
            pWork = center;
            pMario = center;
        }
        if (__fabsf(workLocal.y - pWork.y) <= 25.0f) {
            f32 dist = distABf(workLocal.x, workLocal.z, pWork.x, pWork.z);
            if (dist <= 0.5f * width + maxWorkDist && dist < bestWorkDist) {
                bestNearWork = npc;
                bestWorkDist = dist;
            }
        }
        if (nearMario != 0 && __fabsf(marioLocal.y - pMario.y) <= 25.0f) {
            f32 dist = distABf(marioLocal.x, marioLocal.z, pMario.x, pMario.z);
            if (dist <= 0.5f * width + maxMarioDist && dist < bestMarioDist) {
                bestNearMario = npc;
                bestMarioDist = dist;
            }
        }
    }
    if (bestNearWork != 0) {
        *(u8 **)(work + 0xd4) = bestNearWork;
        func_8015b184(work, 10);
    } else if (bestNearMario != 0) {
        *(u8 **)(work + 0xd4) = bestNearMario;
        func_8015b184(work, 10);
    }
}

void func_8015b264(void *a, void *b) {
    u8 *work = (u8 *)a;
    Vec3 *norm = (Vec3 *)b;
    s32 dir;
    s32 prevDir;

    if (__fabsf(norm->x) > __fabsf(norm->y)) {
        if (__fabsf(norm->x) > __fabsf(norm->z)) {
            if (norm->x > 0.0f) {
                dir = 3;
            } else {
                dir = 2;
            }
        } else {
            if (norm->z > 0.0f) {
                dir = 5;
            } else {
                dir = 4;
            }
        }
    } else {
        if (__fabsf(norm->y) > __fabsf(norm->z)) {
            if (norm->y > 0.0f) {
                dir = 0;
            } else {
                dir = 1;
            }
        } else {
            if (norm->z > 0.0f) {
                dir = 5;
            } else {
                dir = 4;
            }
        }
    }
    prevDir = *(s32 *)(work + 0xa0);
    *(s32 *)(work + 0xa0) = dir;
    switch (dir) {
        case 2:
            if (marioCheck3d() == 0) {
                Vec3 v = { 0.0f, 0.0f, 1.0f };
                *(Vec3 *)(work + 0x94) = v;
                *(Vec3 *)(work + 0x88) = *norm;
                PSVECCrossProduct((Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94), (Vec3 *)(work + 0x7c));
                PSVECNormalize(work + 0x7c, work + 0x7c);
            } else {
                Vec3 v = { 0.0f, 1.0f, 0.0f };
                *(Vec3 *)(work + 0x7c) = v;
                *(Vec3 *)(work + 0x88) = *norm;
                PSVECCrossProduct((Vec3 *)(work + 0x7c), (Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94));
                PSVECNormalize(work + 0x94, work + 0x94);
            }
            break;
        case 3:
            if (marioCheck3d() == 0) {
                Vec3 v = { 0.0f, 0.0f, 1.0f };
                *(Vec3 *)(work + 0x94) = v;
                *(Vec3 *)(work + 0x88) = *norm;
                PSVECCrossProduct((Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94), (Vec3 *)(work + 0x7c));
                PSVECNormalize(work + 0x7c, work + 0x7c);
            } else {
                Vec3 v = { 0.0f, -1.0f, 0.0f };
                *(Vec3 *)(work + 0x7c) = v;
                *(Vec3 *)(work + 0x88) = *norm;
                PSVECCrossProduct((Vec3 *)(work + 0x7c), (Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94));
                PSVECNormalize(work + 0x94, work + 0x94);
            }
            break;
        case 0: {
            { Vec3 v = { 1.0f, 0.0f, 0.0f }; *(Vec3 *)(work + 0x7c) = v; }
            { Vec3 v = { 0.0f, 1.0f, 0.0f }; *(Vec3 *)(work + 0x88) = v; }
            { Vec3 v = { 0.0f, 0.0f, 1.0f }; *(Vec3 *)(work + 0x94) = v; }
            break;
        }
        case 1: {
            { Vec3 v = { -1.0f, 0.0f, 0.0f }; *(Vec3 *)(work + 0x7c) = v; }
            { Vec3 v = { 0.0f, -1.0f, 0.0f }; *(Vec3 *)(work + 0x88) = v; }
            { Vec3 v = { 0.0f, 0.0f, 1.0f }; *(Vec3 *)(work + 0x94) = v; }
            break;
        }
        case 4: {
            *(Vec3 *)(work + 0x88) = *norm;
            {
                Vec3 v = { 0.0f, 1.0f, 0.0f };
                *(Vec3 *)(work + 0x94) = v;
            }
            PSVECCrossProduct((Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94), (Vec3 *)(work + 0x7c));
            PSVECNormalize(work + 0x7c, work + 0x7c);
            break;
        }
        case 5:
        default: {
            *(Vec3 *)(work + 0x88) = *norm;
            {
                Vec3 v = { 0.0f, -1.0f, 0.0f };
                *(Vec3 *)(work + 0x94) = v;
            }
            PSVECCrossProduct((Vec3 *)(work + 0x88), (Vec3 *)(work + 0x94), (Vec3 *)(work + 0x7c));
            PSVECNormalize(work + 0x7c, work + 0x7c);
            break;
        }
    }
    if (prevDir == 0 || *(s32 *)(work + 0xa0) == 0) {
        return;
    }
    {
        s32 curDir = *(s32 *)(work + 0xa0);
        if (prevDir == 4 || prevDir == 5) {
            f32 delta;
            switch (curDir) {
                case 2:
                    delta = -90.0f;
                    break;
                case 3:
                    delta = 90.0f;
                    break;
                case 1:
                    delta = 180.0f;
                    break;
                default:
                    delta = 0.0f;
                    break;
            }
            if (prevDir == 4) {
                *(f32 *)(work + 0x54) = reviseAngle(*(f32 *)(work + 0x54) + delta);
            } else {
                *(f32 *)(work + 0x54) = reviseAngle(*(f32 *)(work + 0x54) - delta);
            }
        } else if (curDir == 4 || curDir == 5) {
            f32 delta;
            switch (prevDir) {
                case 2:
                    delta = -90.0f;
                    break;
                case 3:
                    delta = 90.0f;
                    break;
                case 1:
                    delta = 180.0f;
                    break;
                default:
                    delta = 0.0f;
                    break;
            }
            if (curDir == 4) {
                *(f32 *)(work + 0x54) = reviseAngle(*(f32 *)(work + 0x54) - delta);
            } else {
                *(f32 *)(work + 0x54) = reviseAngle(*(f32 *)(work + 0x54) + delta);
            }
        }
    }
}

void func_80160944(u8 *mp) {
    u8 *jp = mp + 0xcd8;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        func_80176730();
        *(u32 *)(mp + 8) &= ~0x00000100U;
        func_801502bc();
        func_80176918();
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x368) = *(f32 *)(mp + 0x60);
        *(f32 *)(mp + 0x44) = 5.0f;
        *(f32 *)(mp + 0x374) = 4.0f;
        func_80144cf4(4.0f, -1.0f, 0.0f, 0.0f);
        *(f32 *)(jp + 4) = (10.0f - *(f32 *)(jp + 0xc)) / *(f32 *)(jp + 0x10);
        marioSetGravity(0);
        marioDropCatch();
        marioChgPose(lbl_803351d0 + 0x2a);
        spsndSFXOn_3D(lbl_803351d0 + 0x2e, mp + 0x5c);
        switch (*(s8 *)(mp + 0x38)) {
            case 0:
                spsndSFXOn_3D(lbl_803351d0 + 0x42, mp + 0x5c);
                break;
            case 1:
                spsndSFXOn_3D(lbl_803351d0 + 0x58, mp + 0x5c);
                break;
            case 2:
                spsndSFXOn_3D(lbl_803351d0 + 0x6e, mp + 0x5c);
                break;
            case 3:
                spsndSFXOn_3D(lbl_803351d0 + 0x84, mp + 0x5c);
                break;
        }
        *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) |= 0x400U;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            if (marioCheck3d() == 1) {
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 1:
            spsndSFXOn(lbl_803351d0 + 0x9a);
            func_80129d8c();
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 2:
            if (func_8005869c(*(void **)(mp + 0x120)) == 0) {
                break;
            }
            *(s32 *)(mp + 0x3c) = 10;
        case 10:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            if (!(*(u32 *)mp & 0x00800000U)) {
                Vec3 pos;
                func_8016060c(&pos);
                *(f32 *)(mp + 0x3d8) = pos.x;
                *(f32 *)(mp + 0x3dc) = pos.y;
                *(f32 *)(mp + 0x3e0) = pos.z;
            }
            func_80142314();
            *(s32 *)(mp + 0x3c) = 0x15;
        case 0x15: {
            f32 prevY = *(f32 *)(jp + 0x30);
            f32 t = *(f32 *)jp + marioGameGetSpeedScale();
            f32 dy;
            *(f32 *)jp = t;
            if (t > *(f32 *)(jp + 4)) {
                *(f32 *)(jp + 0x30) += 10.0f * marioGameGetSpeedScale();
            } else {
                *(f32 *)(jp + 0x30) = *(f32 *)(jp + 0xc) * t + 0.5f * ((1.0f + t) * (*(f32 *)(jp + 0x10) * t));
            }
            dy = *(f32 *)(jp + 0x30) - prevY;
            *(f32 *)(jp + 8) = dy;
            *(f32 *)(mp + 0x60) += dy;
            if (*(f32 *)(mp + 0x60) >= 300.0f + *(f32 *)(mp + 0x3dc)) {
                Vec3 target;
                f32 dist;
                target.x = *(f32 *)(mp + 0x3d8);
                target.y = *(f32 *)(mp + 0x3dc);
                target.z = *(f32 *)(mp + 0x3e0);
                *(f32 *)(mp + 0x148) = 8.0f;
                dist = distABf(target.x, target.z, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64));
                *(f32 *)(mp + 0x44) = (f32)(s16)(dist / 8.0f);
                *(f32 *)(mp + 0x178) = angleABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), target.x, target.z);
                *(s32 *)(mp + 0x3c) = 0x16;
                *(f32 *)(mp + 0x370) = (target.y - *(f32 *)(mp + 0x368)) / *(f32 *)(mp + 0x44);
            }
            break;
        }
        case 0x16:
            movePos(*(f32 *)(mp + 0x148) * marioGameGetSpeedScale(), *(f32 *)(mp + 0x178), (f32 *)(mp + 0x5c), (f32 *)(mp + 0x64));
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(f32 *)(mp + 0x5c) = *(f32 *)(mp + 0x3d8);
                *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x3e0);
                *(f32 *)(mp + 0x44) = 60.0f;
                *(s32 *)(mp + 0x3c) = 0x17;
                *(u32 *)mp |= 0x80U;
                func_80144bbc(-10.0f, -0.3f, 0.0f, 0.0f);
            }
            break;
        case 0x17:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) = 0x1e;
            }
            break;
        case 0x1e: {
            s32 hit = 0;
            Vec3 hitPos;
            *(s32 *)(mp + 0x1c4) = 0;
            func_801442b4(jp);
            if (*(f32 *)(mp + 0x60) <= 50.0f + *(f32 *)(mp + 0x3dc)) {
                hit = func_801361ac(&hitPos, *(f32 *)(jp + 8));
            }
            if (hit == 0) {
                *(f32 *)(mp + 0x60) += *(f32 *)(jp + 8);
            } else {
                u8 *m;
                f32 sc;
                u8 *ev;
                marioChgPose(lbl_803351d0 + 0xa6);
                m = (u8 *)marioGetPtr();
                sc = (*(u32 *)m & 0x02000000U) ? 0.2f : 0.6f;
                if (*(u8 *)(m + 0x38) == 2) {
                    sc *= 2.0f;
                }
                ev = (u8 *)evtEntry((s32 *)lbl_80427998, 0, 0);
                *(s32 *)(ev + 0x98) = 5;
                *(s32 *)(ev + 0x9c) = (s32)(1024.0f * sc) - 240000000;
                spsndSFXOn_3D(lbl_803351d0 + 0xaa, mp + 0x5c);
                func_80142314();
                *(s32 *)(mp + 0x1c4) = hit;
                *(s32 *)(mp + 0x1c8) = 0;
                *(f32 *)(mp + 0x5c) = hitPos.x;
                *(f32 *)(mp + 0x60) = hitPos.y;
                *(f32 *)(mp + 0x64) = hitPos.z;
            }
            if (*(s32 *)(mp + 0x1c4) == 0) {
                break;
            }
        }
        case 0x28:
            *(s32 *)(mp + 0x3c) = 0x29;
            *(f32 *)(mp + 0x44) = 50.0f;
        case 0x29:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            pouchAddHp(-1);
            if (pouchGetHp() <= 0) {
                func_80161cf8(2);
                break;
            }
            marioChgPose(lbl_803351d0 + 0xbd);
            *(s32 *)(mp + 0x3c) = 0x2a;
            *(f32 *)(mp + 0x44) = 12.0f;
        case 0x2a:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            *(u32 *)mp &= ~0x80U;
            func_8012b018(0, 180.0f);
            *(u32 *)(mp + 8) |= 0x4000U;
            marioChgMot(0);
            *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) &= ~0x400U;
            break;
    }
}

void func_8016a8f8(u8 *mp) {
    const char *frmName = (const char *)lbl_805ae090;
    u8 *gw = (u8 *)guideGetWork();
    u8 *fairy;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (*(s32 *)(mp + 0x1c4) == 0) {
            *(u32 *)mp = (*(u32 *)mp | 0x300U) & ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            marioChgPose(lbl_803355d0 + 0x91);
        } else {
            marioChgPose(lbl_803355d0 + 0x96);
        }
        *(u32 *)(mp + 0x374) = *(u32 *)mp;
        *(u32 *)mp &= ~0x80000000U;
        *(f32 *)(mp + 0x36c) = *(f32 *)(mp + 0xbc);
        *(f32 *)(mp + 0x370) = *(f32 *)(mp + 0xc0);
        *(s32 *)(mp + 0x378) = -1;
    }
    fairy = (u8 *)fairyItemIdToPtr(0xe4);
    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            s32 x, y, w, h;
            Vec3 pos;
            fairyEnterRunMode(fairy, 1);
            *(s32 *)(fairy + 8) = 7;
            func_80153978(*(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &x, &y, &w, &h, 1);
            func_8012b7f8(&pos, 20.0f + ((f32)x - 304.0f), (240.0f - (f32)y) - 25.0f);
            *(f32 *)(fairy + 0xbc) = pos.x;
            *(f32 *)(fairy + 0xc0) = pos.y;
            *(f32 *)(fairy + 0xc4) = pos.z;
            func_8011f45c(fairy, (Vec3 *)(fairy + 0xbc), 10.0f);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 1:
            if (func_8011f534() != 0) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xbc);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xc0);
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xc4);
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 10: {
            s32 x, y, w, h;
            func_80153978(*(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &x, &y, &w, &h, 1);
            func_80068b84((void *)frmName, (f32)x, (f32)y, (f32)w, (f32)h);
            func_80154378(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c), w, h, &x, &y);
            func_8016a804((const char *)frmName, x, y, w, h);
            spsndSFXOn_3D(lbl_803355d0 + 0x9b, mp + 0x5c);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 11: {
            u8 *frm = (u8 *)func_80068254((void *)frmName);
            Vec3 pos;
            f32 fx = 20.0f + (*(f32 *)(frm + 0x58) + *(f32 *)(frm + 0x60));
            f32 fy = (*(f32 *)(frm + 0x5c) - *(f32 *)(frm + 0x64)) - 25.0f;
            func_8012b7f8(&pos, fx, fy);
            *(f32 *)(fairy + 0x48) = pos.x;
            *(f32 *)(fairy + 0x4c) = pos.y;
            *(f32 *)(fairy + 0x50) = pos.z;
            if (func_800697ec((void *)frmName) != 0) {
                *(s32 *)(mp + 0x3c) = 0x14;
            }
            break;
        }
        case 0x14:
            fairySetAnim(fairy, lbl_803355d0 + 0x57);
            *(s32 *)(mp + 0x378) = spsndSFXOn_3D(lbl_803355d0 + 0xae, mp + 0x5c);
            *(f32 *)(mp + 0x44) = 5.0f;
            *(s32 *)(mp + 0x368) = 0;
            *(s32 *)(mp + 0x3c) += 1;
        case 0x15: {
            s32 step;
            f32 t, scF;
            s32 i, numF;
            s32 x, y, w, h;
            u8 *frm;
            Vec3 pos;

            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            step = *(s32 *)(mp + 0x368);
            t = (f32)(s32)(1000.0f * (0.1f * (f32)(step / 2 + (step & 1)) + (1.0f - 0.25f * (f32)(step / 2 + 1))) + 0.5f) / 1000.0f;
            if (t < 0.0f) {
                t = 0.0f;
            }
            *(f32 *)(mp + 0xbc) = (*(f32 *)(mp + 0x36c) - 0.1f) * t + 0.1f;
            *(f32 *)(mp + 0xc0) = (*(f32 *)(mp + 0x370) - 0.1f) * t + 0.1f;
            *(f32 *)(mp + 0xc4) = *(f32 *)(mp + 0xbc);
            scF = 0.9f * t + 0.1f;
            *(f32 *)(gw + 0x6c) = scF;
            *(f32 *)(gw + 0x68) = scF;
            *(f32 *)(gw + 0x64) = scF;
            numF = fairyGetNum() + fairyGetNumExtra();
            for (i = 0; i < numF; i++) {
                u8 *fp = (u8 *)fairyIdToPtr(i);
                *(f32 *)(fp + 0x88) = scF;
                *(f32 *)(fp + 0x84) = scF;
                *(f32 *)(fp + 0x80) = scF;
            }
            func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 0);
            func_8016a804((const char *)frmName, x, y, w, h);
            frm = (u8 *)func_80068254((void *)frmName);
            {
                f32 fx = 20.0f * scF + (*(f32 *)(frm + 0x58) + *(f32 *)(frm + 0x60));
                f32 fy = (*(f32 *)(frm + 0x5c) - *(f32 *)(frm + 0x64)) - 25.0f * scF;
                func_8012b7f8(&pos, fx, fy);
            }
            *(f32 *)(fairy + 0x48) = pos.x;
            *(f32 *)(fairy + 0x4c) = pos.y;
            *(f32 *)(fairy + 0x50) = pos.z;
            *(f32 *)(mp + 0x44) = 6.0f;
            *(s32 *)(mp + 0x368) += 1;
            if (t <= 0.0f) {
                *(s32 *)(mp + 0x378) = -1;
                *(f32 *)(mp + 0x44) = 30.0f;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        }
        case 0x16: {
            void *buf;
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            func_800698ac((void *)frmName);
            buf = __memAlloc(0, 8);
            func_80130f2c(2, 2, buf, (void *)func_8016a4dc, (void *)func_8016a5c8, 0);
            fairySetAnim(fairy, lbl_803355d0 + 0x53);
            *(u16 *)fairy = (u16)(*(u16 *)fairy & ~0x10U);
            fairyEnterRunMode(fairy, 2);
            *(s32 *)(fairy + 8) = 5;
            *(u32 *)(mp + 4) |= 0x4000U;
            marioUpdateCharProperties();
            *(u32 *)mp &= ~0x300U;
            if (*(u32 *)(mp + 4) & 0x00400000U) {
                marioChgMot(0x46);
            } else if (*(u16 *)(mp + 0x2e) == 0x45) {
                func_80113524();
            } else {
                marioChgMot(0);
            }
            break;
        }
    }
}

s32 func_8015a2f4(u8 *entry, s32 unused, s32 mode);
s32 func_8015dd4c(u8 *entry, s32 unused, s32 mode);
static StatusEntry *ms_findStatus(u32 type) {
    StatusEntry *e = *(StatusEntry **)((u8 *)marioGetPtr() + 0x1300);
    while (e != 0) {
        if (e->type == type) {
            return e;
        }
        e = e->next;
    }
    return 0;
}

static s32 ms_hasStatus(u32 type) {
    if (*(u32 *)((u8 *)marioGetPtr() + 0x10) & type) {
        return 1;
    }
    {
        StatusEntry *e = ms_findStatus(type);
        if (e != 0 && (e->flags & 0x40000000U)) {
            return 1;
        }
    }
    return 0;
}

static inline void ms_removeStatus(u32 type) {
    u8 *mp = (u8 *)marioGetPtr();
    StatusEntry *e = *(StatusEntry **)(mp + 0x1300);
    StatusEntry *prev = 0;
    while (e != 0) {
        if (e->type == type) {
            ((void (*)(StatusEntry *, s32))e->unk_14)(e, 8);
            if (e->data != 0) {
                __memFree(0, e->data);
                e->data = 0;
            }
            e->flags &= ~1U;
            {
                u8 *m2 = (u8 *)marioGetPtr();
                if (e == *(StatusEntry **)(m2 + 0x1304)) {
                    *(StatusEntry **)(m2 + 0x1304) = prev;
                }
                if (prev != 0) {
                    prev->next = e->next;
                    e->unk_1c = prev;
                } else {
                    *(StatusEntry **)(m2 + 0x1300) = e->next;
                    e->unk_1c = 0;
                }
            }
            e = e->next;
        } else {
            prev = e;
            e = e->next;
        }
    }
}

void func_80154f3c(u32 flags, s32 param);
void func_80154f3c(u32 flags, s32 param) {
    u8 *mp = (u8 *)marioGetPtr();
    if (param < 2) {
        __assert(lbl_80334e48, 0x169, lbl_80334e48 + 0xf);
    }

    if (flags & 1U) {
        if (ms_hasStatus(1U)) {
            ms_findStatus(1U)->flags |= 0x80000000U;
        } else {
            func_8015601c(1U, 4U, 0U, (u32)func_8015640c, (u32)func_801565d0, (u32)func_80156660);
        }
    }

    if (flags & 0x10002U) {
        if (ms_hasStatus(2U)) {
            ms_findStatus(2U)->flags |= 0x80000000U;
        } else {
            func_8015601c(2U, 4U, 0U, (u32)func_801566bc, (u32)func_80156804, (u32)func_80156894);
        }
    }

    if (flags & 0x10004U) {
        if (ms_hasStatus(4U)) {
            ms_findStatus(4U)->flags |= 0x80000000U;
        } else {
            u32 opt = 4U;
            if (flags & 0x10000U) {
                opt |= 8U;
            }
            func_8015601c(4U, opt, 0U, (u32)func_801568f0, (u32)func_80156a38, (u32)func_80156ac8);
        }
    }

    if (flags & 0x10008U) {
        if (ms_hasStatus(8U)) {
            ms_findStatus(8U)->flags |= 0x80000000U;
        } else {
            u32 opt = 4U;
            if (flags & 0x10000U) {
                opt |= 8U;
            }
            func_8015601c(8U, opt, 0U, (u32)func_80156b24, (u32)func_80156c6c, (u32)func_80156cfc);
        }
    }

    if (flags & 0x10010U) {
        if (ms_hasStatus(0x10U)) {
            ms_findStatus(0x10U)->flags |= 0x80000000U;
        } else {
            u32 opt = 4U;
            if (flags & 0x10000U) {
                opt |= 8U;
            }
            func_8015601c(0x10U, opt, 0U, (u32)func_80156d58, (u32)func_80156ea0, (u32)func_80156f30);
        }
    }

    if (flags & 0x20U) {
        if (ms_hasStatus(0x20U)) {
            *(s32 *)ms_findStatus(0x20U)->data = param - 2;
            ms_findStatus(0x20U)->flags |= 0x80000000U;
        } else {
            s32 *d = (s32 *)__memAlloc(0, 8);
            d[0] = param - 2;
            func_8015601c(0x20U, 0U, (u32)d, (u32)func_80156f8c, (u32)func_8015715c, (u32)func_801571bc);
        }
    }

    if (flags & 0x40U) {
        if (ms_hasStatus(0x40U)) {
            *(s32 *)ms_findStatus(0x40U)->data = param - 2;
            ms_findStatus(0x40U)->flags |= 0x80000000U;
        } else {
            s32 *d = (s32 *)__memAlloc(0, 8);
            d[0] = param - 2;
            func_8015601c(0x40U, 0U, (u32)d, (u32)func_801571e8, (u32)func_801573c0, (u32)func_80157420);
        }
    }

    if (flags & 0x80U) {
        if (ms_hasStatus(0x80U)) {
            *(s32 *)ms_findStatus(0x80U)->data = param - 2;
            ms_findStatus(0x80U)->flags |= 0x80000000U;
        } else {
            s32 *d = (s32 *)__memAlloc(0, 8);
            d[0] = param - 2;
            func_8015601c(0x80U, 0U, (u32)d, (u32)func_8015744c, (u32)func_80157630, (u32)func_801576b4);
        }
    }

    if (flags & 0x100U) {
        if (ms_hasStatus(0x100U)) {
            *(s32 *)ms_findStatus(0x100U)->data = param - 2;
            ms_findStatus(0x100U)->flags |= 0x80000000U;
        } else {
            s32 *d = (s32 *)__memAlloc(0, 0xc);
            d[0] = param - 2;
            func_8015601c(0x100U, 0U, (u32)d, (u32)func_8015778c, (u32)func_80157a30, (u32)func_80157ab4);
        }
    }

    if (flags & 0x200U) {
        if (ms_hasStatus(0x200U)) {
            s32 *d = (s32 *)ms_findStatus(0x200U)->data;
            if (d[3] == 0) {
                d[0] = param - 2;
                ms_findStatus(0x200U)->flags |= 0x80000000U;
            }
        } else {
            s32 *d = (s32 *)__memAlloc(0, 0x1c);
            d[0] = param - 2;
            func_8015601c(0x200U, 0U, (u32)d, (u32)func_80157cdc, (u32)func_80157f2c, (u32)func_80157ff0);
        }
    }

    if (flags & 0x400U) {
        if (ms_hasStatus(0x400U)) {
            ms_findStatus(0x400U)->flags |= 0x80000000U;
        } else if (*(u32 *)(mp + 0x10) & 0x800U) {
            ms_removeStatus(0x800U);
        } else {
            func_8015601c(0x400U, 0U, 0U, (u32)func_80158a64, (u32)func_80158b84, (u32)func_80158c3c);
        }
    }

    if (flags & 0x800U) {
        if (ms_hasStatus(0x800U)) {
            ms_findStatus(0x800U)->flags |= 0x80000000U;
        } else if (*(u32 *)(mp + 0x10) & 0x400U) {
            ms_removeStatus(0x400U);
        } else {
            func_8015601c(0x800U, 0U, 0U, (u32)func_80158c98, (u32)func_80158db8, (u32)func_80158e70);
        }
    }

    if (flags & 0x1000U) {
        if (ms_hasStatus(0x1000U)) {
            ms_findStatus(0x1000U)->flags |= 0x80000000U;
        } else {
            func_8015601c(0x1000U, 0U, 0U, (u32)func_80158ecc, (u32)func_80158fd4, (u32)func_80159070);
        }
    }

    if (flags & 0x4000U) {
        if (ms_hasStatus(0x4000U)) {
            ms_findStatus(0x4000U)->flags |= 0x80000000U;
        } else {
            s32 count;
            s32 *d;
            switch (param - 2) {
                case 0: count = 8; break;
                case 1: count = 0x10; break;
                case 2: count = 0x18; break;
                case 3: count = 0x20; break;
                case 4:
                default: count = 0x30; break;
            }
            d = (s32 *)__memAlloc(0, (u32)((count - 1) * 0xb8 + 0xd0));
            d[5] = count;
            func_8015601c(0x4000U, 0U, (u32)d, (u32)func_8015a2f4, (u32)func_8015aaa0, (u32)func_8015aba8);
        }
    }

    if (flags & 0x8000U) {
        if (ms_hasStatus(0x8000U)) {
            ((s32 *)ms_findStatus(0x8000U)->data)[1] = param - 2;
            ms_findStatus(0x8000U)->flags |= 0x80000000U;
        } else {
            s32 *d = (s32 *)__memAlloc(0, 0x11c);
            d[1] = param - 2;
            func_8015601c(0x8000U, 0U, (u32)d, (u32)func_8015dd4c, (u32)func_8015e4f0, (u32)func_8015e598);
        }
    }
}


extern void func_80043ca4(s32 id);
extern void func_80043b90(s32 id);
extern void func_8013ffd8(void *work, void *pos);
extern void func_8015c43c(void *work);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern f32 animPoseGetLoopTimes(s32 id);

s32 func_8015dd4c(u8 *entry, s32 unused, s32 mode) {
    (void)unused;
    u8 *mario = (u8 *)marioGetPtr();
    u8 *work = *(u8 **)(entry + 0xc);
    if (mode == 1 || mode == 2) {
        f32 scale;
        *(f32 *)(entry + 8) = 1800.0f;
        *(u32 *)work = 0;
        if (*(u32 *)(mario + 4) & 0x00400000U) {
            *(u32 *)work |= 0x40U;
        }
        if (*(s32 *)(work + 4) < 0) {
            *(s32 *)(work + 4) = 0;
        }
        if (*(s32 *)(work + 4) > 4) {
            *(s32 *)(work + 4) = 4;
        }
        if (mode == 1) {
            *(s32 *)(work + 8) = animPoseEntry(lbl_80334e48 + 0x1a1, 0);
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0x1ad, 1);
        } else {
            func_80043ca4(*(s32 *)(work + 8));
        }
        *(s32 *)(work + 0xc) = 0;
        *(s32 *)(work + 0x78) = 0;
        *(s32 *)(work + 0xd8) = 0;
        scale = (2.0f * (f32)*(s32 *)(work + 4)) / 4.0f + 1.0f;
        *(f32 *)(work + 0x44) = scale;
        *(f32 *)(work + 0x48) = scale;
        *(f32 *)(work + 0x4c) = 1.0f;
        *(f32 *)(work + 0x70) = 25.0f * scale;
        *(f32 *)(work + 0x74) = 25.0f * scale;
        func_8015d268(work);
        func_8015eb48(*(s32 *)(work + 4), (Vec3 *)(work + 0x14));
        *(f32 *)(work + 0x54) = 270.0f;
        *(f32 *)(work + 0x58) = 0.0f;
        *(f32 *)(work + 0x5c) = 0.0f;
        *(f32 *)(work + 0x64) = 0.0f;
        *(f32 *)(work + 0x68) = 0.0f;
        *(f32 *)(work + 0x6c) = 0.0f;
        *(f32 *)(work + 0x7c) = *(f32 *)(mario + 0x1364);
        *(f32 *)(work + 0x80) = *(f32 *)(mario + 0x1368);
        *(f32 *)(work + 0x84) = *(f32 *)(mario + 0x136c);
        *(f32 *)(work + 0x88) = *(f32 *)(mario + 0x1370);
        *(f32 *)(work + 0x8c) = *(f32 *)(mario + 0x1374);
        *(f32 *)(work + 0x90) = *(f32 *)(mario + 0x1378);
        *(f32 *)(work + 0x94) = *(f32 *)(mario + 0x137c);
        *(f32 *)(work + 0x98) = *(f32 *)(mario + 0x1380);
        *(f32 *)(work + 0x9c) = *(f32 *)(mario + 0x1384);
        *(s32 *)(work + 0xa0) = 0;
        if (mode == 1) {
            *(f32 *)(work + 0x60) = 0.0f;
        }
        *(u32 *)(mario + 0x10) |= 0x00008000U;
    }
    if (*(u32 *)work & 0x40000000U) {
        u32 keep = *(u32 *)work & 0x20000000U;
        *(u32 *)work = 0;
        if (*(u32 *)(mario + 4) & 0x00400000U) {
            *(u32 *)work |= 0x40U;
        }
        *(u32 *)work |= keep;
        *(s32 *)(work + 0xc) = 0;
        *(s32 *)(work + 0x78) = 0;
        *(s32 *)(work + 0xd8) = 0;
        func_8015d268(work);
        func_8013ffd8(work, work + 0x14);
        *(f32 *)(work + 0x54) = *(f32 *)(mario + 0x178);
        *(f32 *)(work + 0x58) = *(f32 *)(mario + 0x184);
        *(f32 *)(work + 0x5c) = *(f32 *)(mario + 0x184);
        *(f32 *)(work + 0x64) = 0.0f;
        *(f32 *)(work + 0x68) = 0.0f;
        *(f32 *)(work + 0x6c) = 0.0f;
        *(f32 *)(work + 0x7c) = *(f32 *)(mario + 0x1364);
        *(f32 *)(work + 0x80) = *(f32 *)(mario + 0x1368);
        *(f32 *)(work + 0x84) = *(f32 *)(mario + 0x136c);
        *(f32 *)(work + 0x88) = *(f32 *)(mario + 0x1370);
        *(f32 *)(work + 0x8c) = *(f32 *)(mario + 0x1374);
        *(f32 *)(work + 0x90) = *(f32 *)(mario + 0x1378);
        *(f32 *)(work + 0x94) = *(f32 *)(mario + 0x137c);
        *(f32 *)(work + 0x98) = *(f32 *)(mario + 0x1380);
        *(f32 *)(work + 0x9c) = *(f32 *)(mario + 0x1384);
        switch (*(s32 *)(mario + 0x1360)) {
            case 0:
                *(s32 *)(work + 0xa0) = 0;
                break;
            case 1:
                *(s32 *)(work + 0xa0) = 1;
                break;
            case 2:
                *(s32 *)(work + 0xa0) = 3;
                break;
            case 3:
                *(s32 *)(work + 0xa0) = 2;
                break;
        }
        *(f32 *)(work + 0x60) = 1.0f;
        *(f32 *)(work + 0xdc) = 0.0f;
        *(f32 *)(work + 0xe0) = 0.0f;
        *(f32 *)(work + 0xe4) = 0.0f;
    }
    if (*(u32 *)work & 0x20000000U) {
        func_8015eebc();
        *(u32 *)work &= ~0x20000000U;
    }
    animPoseMain(*(s32 *)(work + 8));
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        if (*(u32 *)work & 0x200U) {
            *(f32 *)(work + 0x60) += (1.0f / 15.0f);
            if (*(f32 *)(work + 0x60) >= 1.0f) {
                *(f32 *)(work + 0x60) = 1.0f;
                return 0;
            }
        }
        func_8015e920(entry);
        *(f32 *)(work + 0xdc) = 0.0f;
        *(f32 *)(work + 0xe0) = 0.0f;
        *(f32 *)(work + 0xe4) = 0.0f;
        return 0;
    }
    *(u32 *)work &= ~0x200U;
    *(f32 *)(work + 0x60) -= (1.0f / 15.0f);
    if (*(f32 *)(work + 0x60) <= 0.0f) {
        *(f32 *)(work + 0x60) = 0.0f;
    }
    {
        u16 mot = *(u16 *)(mario + 0x2c);
        if (mot == 0x14 || mot == 0x15 || mot == 0x19 || mot == 0x18 ||
            mot == 0x16 || mot == 0x17 || mot == 0x1e || mot == 0x44 ||
            mot == 0x49 || mot == 0x23) {
            if (*(u32 *)work & 0x10U) {
                f32 pos[3];
                f32 nrm[3];
                s32 hit;
                func_801442b4(work + 0xe8);
                pos[0] = *(f32 *)(work + 0x14);
                pos[1] = *(f32 *)(work + 0x18);
                pos[2] = *(f32 *)(work + 0x1c);
                hit = func_8013f7e8(work, pos, nrm);
                if (hit != 0) {
                    *(f32 *)(work + 0x14) = pos[0];
                    *(f32 *)(work + 0x18) = pos[1];
                    *(f32 *)(work + 0x1c) = pos[2];
                    func_8015b264(work, nrm);
                    *(s32 *)(work + 0xd8) = hit;
                    *(u32 *)work &= ~0x10U;
                } else {
                    f32 diff[3];
                    PSVECScale((Vec3 *)(work + 0x88), (Vec3 *)diff, *(f32 *)(work + 0xf0));
                    PSVECAdd((Vec3 *)(work + 0x14), (Vec3 *)diff, (Vec3 *)(work + 0x14));
                }
            }
            func_8015e920(entry);
            *(f32 *)(work + 0xdc) = 0.0f;
            *(f32 *)(work + 0xe0) = 0.0f;
            *(f32 *)(work + 0xe4) = 0.0f;
            return 0;
        }
    }
    if (!(*(u32 *)work & 0x100U)) {
        func_8015d268(work);
        if (*(u32 *)work & 0x40U) {
            func_8015cff4(work);
            func_8015da20(work);
        } else {
            func_8015c43c(work);
            func_8015d424(work);
        }
        func_8015b99c(work);
        if (!(*(u32 *)work & 0x10U)) {
            f32 ang = reviseAngle(*(f32 *)(work + 0x54) - *(f32 *)(mario + 0x170));
            if (ang >= 190.0f && ang <= 350.0f) {
                *(f32 *)(work + 0x5c) = 0.0f;
            } else if (ang >= 10.0f && ang <= 170.0f) {
                *(f32 *)(work + 0x5c) = 180.0f;
            }
            if (__fabsf(*(f32 *)(work + 0x5c) - *(f32 *)(work + 0x58)) < 1.0f) {
                *(f32 *)(work + 0x58) = *(f32 *)(work + 0x5c);
            } else {
                *(f32 *)(work + 0x58) += 0.125f * (*(f32 *)(work + 0x5c) - *(f32 *)(work + 0x58)) * marioGameGetSpeedScale();
            }
        }
        if (strcmp(animPoseGetCurrentAnim(*(s32 *)(work + 8)), lbl_80334e48 + 0x1ad) == 0) {
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0x1b3, 1);
        } else if (strcmp(animPoseGetCurrentAnim(*(s32 *)(work + 8)), lbl_80334e48 + 0x1b3) == 0) {
            if (animPoseGetLoopTimes(*(s32 *)(work + 8)) >= 1.0f) {
                animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0xa7, 1);
            }
        } else if (*(s32 *)(work + 0xc) == 10 || *(s32 *)(work + 0xc) == 20) {
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0x1b9, 0);
        } else if (*(f32 *)(work + 0x50) > 2.0f) {
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0xcb, 0);
        } else if (*(f32 *)(work + 0x50) > 0.0f) {
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0xb9, 0);
        } else {
            animPoseSetAnim(*(s32 *)(work + 8), lbl_80334e48 + 0xa7, 0);
        }
        *(f32 *)(entry + 8) -= marioGameGetSpeedScale();
        if (*(f32 *)(entry + 8) <= 0.0f) {
            *(u32 *)work |= 0x100U;
            func_80043b90(*(s32 *)(work + 8));
            *(f32 *)(entry + 8) = 0.0f;
        }
    } else {
        *(f32 *)(entry + 8) += marioGameGetSpeedScale();
        if (*(f32 *)(entry + 8) >= 60.0f) {
            func_800c7944(4, *(f32 *)(work + 0x14), *(f32 *)(work + 0x18), *(f32 *)(work + 0x1c), *(f32 *)(work + 0x44));
            spsndSFXOn_3D(lbl_80334e48 + 0x1bd, work + 0x14);
            animPoseRelease(*(s32 *)(work + 8));
            *(u32 *)(mario + 0x10) &= ~0x00008000U;
            return 1;
        }
    }
    func_8015e920(entry);
    *(f32 *)(work + 0xdc) = 0.0f;
    *(f32 *)(work + 0xe0) = 0.0f;
    *(f32 *)(work + 0xe4) = 0.0f;
    return 0;
}

extern Vec3 lbl_803351c4;
extern void func_8012244c(s32);
extern void marioClearJumpPara(void *);
extern void func_801504b0(void);
extern void marioPlayDamageSfx(void);
extern void func_8012bb80(void);
extern void func_80124374(void);
extern s32 func_8005881c(void);
extern void offscreenEntry(void *);
extern void func_800354d8(void *, s32);
extern void func_80068358(void *, const char *, const char *, f32, f32, f32, f32);
extern void func_800691c0(void *, void *);
extern void func_80069284(void *, void *);
extern void * func_800352cc(void *);
extern s32 func_8006958c(void *);

void func_80161028(void * mpArg);
void func_80161028(void * mpArg) {
    u8 * mp = (u8 *)mpArg;
    void * offName = lbl_805ae078;
    void * frameName = lbl_805ae07c;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        func_80176730();
        *(u32 *)(mp + 8) &= ~0x00000100U;
        func_801502bc();
        func_80176918();
        *(f32 *)(mp + 0x3e8) = 0.0f;
        func_8012244c(0);
        ((void (*)(s32, f32))func_8012b018)(0, 0.0f);
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x44) = 15.0f;
        *(u32 *)mp &= ~0x00020000U;
        if (*(s32 *)(mp + 0x3a4) == 0 || *(s32 *)(mp + 0x3a8) != 2) {
            marioDropCatch();
        }
        if (*(f32 *)(mp + 0x60) <= -2000.0f) {
            *(u32 *)mp &= ~0x000f0000U;
            *(u32 *)(mp + 4) &= ~1U;
            marioClearJumpPara(mp + 0xcd8);
            *(u32 *)mp |= 0x100U;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            *(u32 *)(mp + 8) |= 1U;
            *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x3e0);
            if (marioCheck3d() == 1) {
                (*(s32 *)(mp + 0x3c))++;
            } else {
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 1:
            spsndSFXOn(lbl_803351d0 + 0x9a);
            func_80129d8c();
            (*(s32 *)(mp + 0x3c))++;
            break;
        case 2:
            if (((s32 (*)(s32))func_8005869c)(*(s32 *)(mp + 0x120)) == 0) {
                break;
            }
            *(s32 *)(mp + 0x3c) = 10;
            /* fallthrough */
        case 10:
            if (!(*(u32 *)mp & 0x00800000U)) {
                Vec3 v;
                func_8016060c(&v);
                *(f32 *)(mp + 0x3d8) = v.x;
                *(f32 *)(mp + 0x3dc) = v.y;
                *(f32 *)(mp + 0x3e0) = v.z;
            }
            *(f32 *)(mp + 0x44) = 60.0f;
            (*(s32 *)(mp + 0x3c))++;
            /* fallthrough */
        case 11:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            (*(s32 *)(mp + 0x3c))++;
            /* fallthrough */
        case 12:
            marioChgPose(lbl_803351d0 + 0xc1);
            func_801504b0();
            func_80130c80(2);
            pouchAddHp(-1);
            spsndSFXOn_3D(lbl_803351d0 + 0x2e, mp + 0x5c);
            marioPlayDamageSfx();
            if (pouchGetHp() == 0 && pouchCheckHaveItem(0x54) == 0) {
                func_801560f0(2);
                func_80161cf8(1);
                break;
            }
            *(s32 *)(mp + 0x3c) = 20;
            /* fallthrough */
        case 20:
            *(f32 *)(mp + 0x44) = 0.0f;
            *(f32 *)(mp + 0x368) = *(f32 *)(mp + 0x5c);
            *(f32 *)(mp + 0x36c) = *(f32 *)(mp + 0x60);
            *(f32 *)(mp + 0x370) = *(f32 *)(mp + 0x64);
            func_80058840(2.0f);
            if (*(u32 *)mp & 0x00400000U) {
                Vec3 start;
                Vec3 dir;
                Vec3 tmp = { 0.0f, -1.0f, 0.0f };
                f32 dist;
                void * hit;
                start.x = *(f32 *)(mp + 0x3d8);
                start.y = 10.0f + *(f32 *)(mp + 0x3dc);
                start.z = *(f32 *)(mp + 0x3e0);
                dir.x = tmp.x;
                dir.y = tmp.y;
                dir.z = tmp.z;
                dist = 50.0f;
                hit = ((void * (*)(void *, void *, s32, s32, f32 *))func_80133000)(&start, &dir, 0, 0, &dist);
                if (hit != 0 && (((u32 (*)(void *))hitGetAttr)(hit) & 0x00001000U)) {
                    func_8012bb80();
                    *(f32 *)(mp + 0x1504) = *(f32 *)(mp + 0x64);
                    *(f32 *)(mp + 0x5c) = *(f32 *)(mp + 0x368);
                    *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0x36c);
                    *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x370);
                    *(f32 *)(mp + 0x3e0) = *(f32 *)(mp + 0x1500);
                } else {
                    *(f32 *)(mp + 0x1504) = *(f32 *)(mp + 0x3e0);
                    *(f32 *)(mp + 0x3e0) = *(f32 *)(mp + 0x1500);
                }
            }
            (*(s32 *)(mp + 0x3c))++;
            /* fallthrough */
        case 21:
            *(f32 *)(mp + 0x44) += 0.05f;
            if (*(f32 *)(mp + 0x44) < 1.0f) {
                f32 t = *(f32 *)(mp + 0x44);
                *(f32 *)(mp + 0x5c) = *(f32 *)(mp + 0x368) + t * (*(f32 *)(mp + 0x3d8) - *(f32 *)(mp + 0x368));
                *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0x36c) + t * (*(f32 *)(mp + 0x3dc) - *(f32 *)(mp + 0x36c));
                *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x370) + t * (*(f32 *)(mp + 0x3e0) - *(f32 *)(mp + 0x370));
                break;
            }
            *(f32 *)(mp + 0x5c) = *(f32 *)(mp + 0x3d8);
            *(f32 *)(mp + 0x60) = *(f32 *)(mp + 0x3dc);
            *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x3e0);
            func_80124374();
            *(f32 *)(mp + 0x44) = 30.0f;
            (*(s32 *)(mp + 0x3c))++;
            break;
        case 22:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            if (func_8005881c() != 0) {
                break;
            }
            func_80058840(1.0f);
            *(s32 *)(mp + 0x3c) = 30;
            break;
        case 30: {
            s32 a, b, c, d;
            u8 * offObj;
            offscreenEntry(offName);
            func_800354d8(offName, 1);
            ((void (*)(s32, s32, s32 *, s32 *, s32 *, s32 *, s32))func_80153978)(
                *(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &a, &b, &c, &d, 1);
            func_80068358(frameName, lbl_803351d0 + 0xc5, lbl_803351d0 + 0xcd, (f32)a, (f32)b, (f32)c, (f32)d);
            func_800691c0(frameName, offName);
            func_80069284(frameName, (void *)func_80160f70);
            *(u16 *)((void * (*)(void *))func_80068254)(frameName) |= 0x40;
            offObj = (u8 *)func_800352cc(offName);
            *(s32 *)(offObj + 0x40) = 6;
            *(s32 *)(offObj + 0x44) = 6;
            spsndSFXOn_3D(lbl_803351d0 + 0xd1, mp + 0x5c);
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 31: {
            s32 a, b, c, d;
            ((void (*)(s32, s32, s32 *, s32 *, s32 *, s32 *, s32))func_80153978)(
                *(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &a, &b, &c, &d, 1);
            ((void (*)(void *, f32, f32))func_80069050)(
                frameName, (f32)*(s32 *)(mp + 0x128) - (f32)c / 2.0f, (f32)(*(s32 *)(mp + 0x12c) - d));
            if (((s32 (*)(void *))func_8006966c)(frameName) == 0) {
                break;
            }
            *(u16 *)((void * (*)(void *))func_80068254)(frameName) &= ~0x40;
            spsndSFXOn_3D(lbl_803351d0 + 0xe9, mp + 0x5c);
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 32:
            if (func_8006958c(frameName) == 0) {
                break;
            }
            ((void (*)(void *))func_800698ac)(frameName);
            if (*(s32 *)(mp + 0x1308) != -1 && *(s32 *)(mp + 0x1308) == ((s32 (*)(void *))offscreenNameToId)(offName)) {
                ((void (*)(void *, s32))func_80160f70)(offName, 0);
            }
            ((void (*)(void *))func_800353c4)(offName);
            *(u32 *)(mp + 8) &= ~1U;
            (*(s32 *)(mp + 0x3c))++;
            break;
        case 33:
            if (pouchGetHp() == 0) {
                func_80161cf8(1);
                break;
            }
            ((void (*)(s32, f32))func_8012b018)(1, 30.0f);
            *(f32 *)(mp + 0x1478) = 30.0f;
            marioChgMot(0);
            break;
    }
}


extern s32 marioIsAnimFinished(void);
s32 func_801624b8(u8 * bomb);

void func_80164a74(u8 *mp);
void func_80164a74(u8 *mp) {
    u8 *fairy;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(u32 *)(mp + 0x37c) = (*(u32 *)mp & 0x00030000U) | (*(u32 *)mp & 0x100U);
        if (*(void **)(mp + 0x1c4) == NULL) {
            *(u32 *)mp |= 0x100U;
        }
        *(u32 *)mp &= ~0x00030000U;
        *(u32 *)(mp + 0x368) = *(u32 *)(mp + 0xe7c);
        marioChgPose(lbl_80335410 + 0x5e);
        return;
    }
    fairy = (u8 *)fairyItemIdToPtr(0xde);
    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            fairyEnterRunMode(fairy, 1);
            ((void (*)(void *))marioCalcCatchPos)(fairy + 0xbc);
            func_8011f45c(fairy, (Vec3 *)(fairy + 0xbc), 10.0f);
            *(f32 *)(mp + 0x44) = 0.0f;
            (*(s32 *)(mp + 0x3c))++;
        case 1: {
            f32 t = *(f32 *)(mp + 0x44) + marioGameGetSpeedScale();
            f32 s;
            Vec3 sc;
            *(f32 *)(mp + 0x44) = t;
            s = 0.25f * (t / 10.0f) + 1.0f;
            sc.x = s;
            sc.y = s;
            sc.z = s;
            *(Vec3 *)(fairy + 0x80) = sc;
            *(f32 *)(fairy + 0xa8) = -2.2f * (*(f32 *)(mp + 0x44) / 10.0f);
            if (((s32 (*)(void *))func_8011f534)(fairy) != 0) {
                *(Vec3 *)(fairy + 0x48) = *(Vec3 *)(fairy + 0xbc);
                {
                    Vec3 one25 = { 1.25f, 1.25f, 1.25f };
                    *(Vec3 *)(fairy + 0x80) = one25;
                }
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        }
        case 10: {
            if (marioIsAnimFinished() != 0) {
                Vec3 pos, dir, p1, p2, p3, fwd, diff;
                f32 r1, r2, scale;
                marioChgPose(lbl_80335410 + 0x62);
                fairySetAnim(fairy, lbl_80335410 + 0x4d);
                *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
                pos = *(Vec3 *)(mp + 0x5c);
                {
                    u8 *m1 = (u8 *)marioGetPtr();
                    r1 = 18.75f;
                    if (*(u32 *)m1 & 0x02000000U) {
                        r1 = 0.4f * r1;
                    }
                }
                {
                    u8 *m2 = (u8 *)marioGetPtr();
                    r2 = 18.75f;
                    if (*(u32 *)m2 & 0x02000000U) {
                        r2 = 0.4f * r2;
                    }
                }
                ((void (*)(void *, void *, f32, f32))func_80164730)(mp, &pos, r1, r2);
                *(Vec3 *)(fairy + 0xbc) = pos;
                sincosf(reviseAngle(180.0f + *(f32 *)(mp + 0x170)), &dir.x, &dir.z);
                dir.y = 0.0f;
                scale = 10.0f;
                if (*(u32 *)mp & 0x02000000U) {
                    scale = 0.4f * scale;
                }
                PSVECScale(&dir, &dir, scale);
                PSVECAdd((Vec3 *)(fairy + 0xb0), &dir, (Vec3 *)(fairy + 0xb0));
                PSVECAdd((Vec3 *)(fairy + 0xbc), &dir, (Vec3 *)(fairy + 0xbc));
                marioGravityDotProduct((Vec3 *)(fairy + 0xb0), &p1);
                marioGravityDotProduct((Vec3 *)(fairy + 0xbc), &p2);
                marioGravityDotProduct((Vec3 *)(mp + 0x5c), &p3);
                sincosf(func_8015051c(*(f32 *)(mp + 0x184)), &fwd.x, &fwd.z);
                fwd.y = 0.0f;
                *(f32 *)(mp + 0x370) = distABf(p1.x, p1.z, p2.x, p2.z);
                *(f32 *)(mp + 0x374) = __fabsf(p2.y - p1.y);
                *(f32 *)(mp + 0x378) = __fabsf(p2.y - p3.y);
                diff.x = p1.x - p3.x;
                diff.z = p1.z - p3.z;
                diff.y = 0.0f;
                *(f32 *)(mp + 0x380) = PSVECDotProduct(&fwd, &diff);
                *(f32 *)(mp + 0x44) = 0.0f;
                (*(s32 *)(mp + 0x3c))++;
            }
            break;
        }
        case 11: {
            f32 sx, sz, ang, dHoriz, dVert, scale;
            Vec3 mpDot, off, dst, dir;
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale() * 0.125f;
            sincosf(func_8015051c(*(f32 *)(mp + 0x184)), &sx, &sz);
            if (*(f32 *)(mp + 0x44) >= 1.0f) {
                ang = 1.57079637f;
            } else {
                ang = 0.0174532924f * (90.0f * *(f32 *)(mp + 0x44));
            }
            dHoriz = *(f32 *)(mp + 0x370) * (f32)sin(ang);
            dVert = *(f32 *)(mp + 0x374) * (f32)cos(ang);
            marioGravityDotProduct((Vec3 *)(mp + 0x5c), &mpDot);
            off.x = sx;
            off.y = 0.0f;
            off.z = sz;
            PSVECScale(&off, &off, *(f32 *)(mp + 0x380));
            PSVECAdd(&mpDot, &off, &mpDot);
            dst.x = dHoriz * sx + mpDot.x;
            dst.y = *(f32 *)(mp + 0x378) + (mpDot.y + dVert);
            dst.z = dHoriz * sz + mpDot.z;
            marioApplyGravity(&dst, (Vec3 *)(fairy + 0x48));
            sincosf(reviseAngle(180.0f + *(f32 *)(mp + 0x170)), &dir.x, &dir.z);
            dir.y = 0.0f;
            scale = 10.0f;
            if (*(u32 *)mp & 0x02000000U) {
                scale = 0.4f * scale;
            }
            PSVECScale(&dir, &dir, scale);
            PSVECAdd((Vec3 *)(fairy + 0x48), &dir, (Vec3 *)(fairy + 0x48));
            if (*(f32 *)(mp + 0x44) >= 1.0f) {
                u8 *bomb = (u8 *)func_8016456c(fairy);
                Vec3 bpos;
                void *hit;
                *(u8 **)(mp + 0x36c) = bomb;
                ((void (*)(s32, s32, void *, void *, void *, void *))func_80130f2c)(0, 0, bomb, (void *)func_801624b8, (void *)func_80163788, (void *)func_80163dd4);
                *(u16 *)fairy |= 2;
                {
                    Vec3 one = { 1.0f, 1.0f, 1.0f };
                    *(Vec3 *)(fairy + 0x80) = one;
                }
                fairySetAnim(fairy, lbl_80335410 + 0x49);
                bpos = *(Vec3 *)(bomb + 0x34);
                hit = func_80140fa8(&bpos, *(f32 *)(bomb + 0x20), *(f32 *)(bomb + 0x24), 5.0f, *(s16 *)(bomb + 2), 0);
                if (hit != NULL && !(hitGetAttr(hit) & 0x2000U)) {
                    spsndSFXOn_3D(lbl_80335410 + 0x67, (Vec3 *)(bomb + 0x34));
                }
                *(f32 *)(mp + 0x44) = 15.0f;
                (*(s32 *)(mp + 0x3c))++;
            }
            break;
        }
        case 12: {
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            {
                if (!(*(u32 *)(mp + 0x37c) & 0x100U)) {
                    *(u32 *)mp &= ~0x100U;
                }
                if (*(u32 *)(mp + 0x37c) & 0x10000U) {
                    *(u32 *)mp |= 0x10000U;
                }
                if (*(u32 *)(mp + 0x37c) & 0x20000U) {
                    *(u32 *)mp |= 0x20000U;
                }
                *(u32 *)(mp + 0x37c) = 0;
                marioChgMot(0);
            }
            break;
        }
    }
}


extern void * func_801402c8(void *, Vec3 *, f32, f32);
extern f32 compAngle(f32, f32);
extern void * func_801404a0(void *, Vec3 *, f32);
extern void * func_80140754(void *, Vec3 *, Vec3 *);


static inline s32 isNearOne_8015c43c(const Vec3 *a, const Vec3 *b) {
    f32 d = PSVECDotProduct(a, b);
    if (d > 0.9f && d < 1.1f) {
        return 1;
    }
    return 0;
}

static inline s32 isKazeAka_8015c43c(u8 *hit) {
    if (hit != NULL &&
        strcmp(hitGetName(hit), lbl_80334e48 + 0x18e) != 0 &&
        (hitGetAttr(hit) & 0x80000000U) &&
        strcmp(mobjGetModelName(*(void **)(hit + 0x100)), lbl_80334e48 + 0x18f) == 0) {
        return 1;
    }
    return 0;
}

static inline void vecToLocal_8015c43c(u8 *wp, const Vec3 *src, Vec3 *dst) {
    dst->x = PSVECDotProduct((Vec3 *)(wp + 0x7c), src);
    dst->y = PSVECDotProduct((Vec3 *)(wp + 0x88), src);
    dst->z = PSVECDotProduct((Vec3 *)(wp + 0x94), src);
}

void func_8015c43c(void *work) {
    u8 *wp = (u8 *)work;
    Vec3 pos;
    Vec3 norm;
    Vec3 scaled;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 v4;
    f32 sx;
    f32 sz;
    f32 halfH;
    f32 dist;
    f32 ang;
    s32 doWall;
    s32 doMove;
    s32 wasKaze;

    switch (*(s32 *)(wp + 0xc)) {
        case 0:
            func_8015bd8c(wp);
            break;
        case 10:
            func_8015c018(wp);
            break;
        case 20:
            *(f32 *)(wp + 0x50) = 0.0f;
            *(f32 *)(wp + 0x10) -= marioGameGetSpeedScale();
            if (*(f32 *)(wp + 0x10) > 0.0f) {
                break;
            }
            *(f32 *)(wp + 0x10) = 0.0f;
            func_8015b184(wp, 0);
            break;
        case 40:
            func_8015c310(wp);
            break;
    }

    halfH = 0.5f * *(f32 *)(wp + 0x70);
    if (!(*(u32 *)wp & 0x30U)) {
        void *hit = (void *)func_801402c8(wp, &pos, *(f32 *)(wp + 0x50), halfH);
        if (hit != NULL) {
            f32 d1 = PSVECDotProduct((Vec3 *)(wp + 0x88), (Vec3 *)(wp + 0x14));
            f32 diff = PSVECDotProduct((Vec3 *)(wp + 0x88), &pos) - d1;
            if (__fabsf(diff) >= 5.0f && __fabsf(diff) <= halfH) {
                *(Vec3 *)(wp + 0xc4) = pos;
                *(f32 *)(wp + 0xd0) = diff / 3.0f;
                *(void **)(wp + 0xd8) = hit;
                *(u32 *)wp |= 0x20U;
            }
        }
    }

    sincosf(*(f32 *)(wp + 0x54), &sx, &sz);
    sx = sx * *(f32 *)(wp + 0x50) + *(f32 *)(wp + 0xdc);
    sz = sz * *(f32 *)(wp + 0x50) + *(f32 *)(wp + 0xe4);
    dist = distABf(0.0f, 0.0f, sx, sz);
    if (dist) {
        ang = angleABf(0.0f, 0.0f, sx, sz);
    } else {
        ang = func_80150688(*(f32 *)(wp + 0x5c));
    }

    pos = *(Vec3 *)(wp + 0x14);
    *(void **)(wp + 0x78) = (void *)func_8014093c(wp, &pos, &norm, dist, ang, halfH);
    doWall = 0;
    doMove = 1;
    if (*(void **)(wp + 0x78) != NULL && 0.0f != PSVecMag(&norm)) {
        u8 *mp = (u8 *)marioGetPtr();
        vecToLocal_8015c43c(wp, (Vec3 *)(wp + 0x20), &v1);
        vecToLocal_8015c43c(wp, (Vec3 *)(mp + 0x5c), &v2);
        if (!(__fabsf(compAngle(angleABf(v1.x, v1.z, v2.x, v2.z), *(f32 *)(wp + 0x54))) < 10.0f)) {
            if (!isNearOne_8015c43c((Vec3 *)(wp + 0x88), (Vec3 *)(mp + 0x1370))) {
                doWall = 1;
            }
        } else {
            doMove = 0;
        }
        if ((*(u32 *)wp & 0x10U) || isKazeAka_8015c43c(*(u8 **)(wp + 0xd8))) {
            doWall = 0;
            doMove = 0;
        }
    }

    if (doWall) {
        func_8015b878(wp, &pos, &norm);
        return;
    }

    if (*(u32 *)wp & 0x80000000U) {
        *(Vec3 *)(wp + 0x14) = pos;
        vecToLocal_8015c43c(wp, (Vec3 *)(wp + 0x14), &v3);
        vecToLocal_8015c43c(wp, (Vec3 *)((u8 *)marioGetPtr() + 0x5c), &v4);
        *(f32 *)(wp + 0x54) = angleABf(v3.x, v3.z, v4.x, v4.z);
    } else if (doMove) {
        *(Vec3 *)(wp + 0x14) = pos;
    }

    *(u32 *)wp &= ~0x80000000U;
    if (*(u32 *)wp & 0x20U) {
        f32 d1 = PSVECDotProduct((Vec3 *)(wp + 0x88), (Vec3 *)(wp + 0x14));
        f32 diff = PSVECDotProduct((Vec3 *)(wp + 0x88), (Vec3 *)(wp + 0xc4)) - d1;
        if (__fabsf(diff) <= __fabsf(*(f32 *)(wp + 0xd0))) {
            PSVECScale((Vec3 *)(wp + 0x88), &scaled, diff);
            PSVECAdd((Vec3 *)(wp + 0x14), &scaled, (Vec3 *)(wp + 0x14));
            *(u32 *)wp &= ~0x20U;
        } else {
            PSVECScale((Vec3 *)(wp + 0x88), &scaled, *(f32 *)(wp + 0xd0));
            PSVECAdd((Vec3 *)(wp + 0x14), &scaled, (Vec3 *)(wp + 0x14));
        }
        return;
    }

    if (*(u32 *)wp & 0x10U) {
        func_801442b4(wp + 0xe8);
    }

    wasKaze = isKazeAka_8015c43c(*(u8 **)(wp + 0xd8));
    *(void **)(wp + 0xd8) = NULL;
    pos = *(Vec3 *)(wp + 0x14);
    {
        void *hit = (void *)func_8013f7e8(wp, &pos, &norm);
        if (*(u32 *)wp & 0x10U) {
            if (hit != NULL) {
                *(Vec3 *)(wp + 0x14) = pos;
                func_8015b264(wp, &norm);
                *(void **)(wp + 0xd8) = hit;
                *(u32 *)wp &= ~0x10U;
            } else {
                PSVECScale((Vec3 *)(wp + 0x88), &scaled, *(f32 *)(wp + 0xf0));
                PSVECAdd((Vec3 *)(wp + 0x14), &scaled, (Vec3 *)(wp + 0x14));
            }
        } else if (hit != NULL) {
            *(Vec3 *)(wp + 0x14) = pos;
            {
                Vec3 upVec = { 0.0f, 1.0f, 0.0f };
                if (!isNearOne_8015c43c((Vec3 *)(wp + 0x88), &upVec) && isNearOne_8015c43c(&norm, &upVec)) {
                    func_8015b264(wp, &norm);
                }
            }
            *(void **)(wp + 0xd8) = hit;
        } else {
            hit = (void *)func_801404a0(wp, &pos, halfH);
            if (hit != NULL) {
                f32 d1 = PSVECDotProduct((Vec3 *)(wp + 0x88), (Vec3 *)(wp + 0x14));
                f32 diff = PSVECDotProduct((Vec3 *)(wp + 0x88), &pos) - d1;
                if (__fabsf(diff) >= 5.0f && __fabsf(diff) <= halfH) {
                    *(Vec3 *)(wp + 0xc4) = pos;
                    *(f32 *)(wp + 0xd0) = diff / 3.0f;
                    *(void **)(wp + 0xd8) = hit;
                    *(u32 *)wp |= 0x20U;
                    return;
                }
            }
            pos = *(Vec3 *)(wp + 0x14);
            hit = (void *)func_80140754(wp, &pos, &norm);
            if (hit != NULL && !wasKaze) {
                func_8015b878(wp, &pos, &norm);
            } else {
                func_80144e44(wp + 0xe8, -0.05f, -0.3f, 0.0f, 0.0f, -10.0f);
                *(u32 *)wp |= 0x10U;
            }
        }
        func_8015bc00(wp, hit);
    }
}

static inline s32 checkAn1_8016b0f4(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (!(*(u32 *)(mp + 4) & 0x100U)) {
        return 0;
    }
    if (strcmp((const char *)gp + 0x44, lbl_803355d0 + 0xdb) == 0) {
        *(u32 *)(mp + 4) &= ~0x100U;
        return 1;
    }
    return 0;
}

static inline bool frmExists_8016b0f4(const char *name) {
    return func_80068254((void *)name) != NULL;
}

void func_8016b0f4(u8 *mp);
void func_8016b0f4(u8 *mp) {
    const char *frmName = (const char *)lbl_805ae090;
    u8 *gw = (u8 *)guideGetWork();
    u8 *fairy;

    if (*(u32 *)(mp + 0xc) & 1U) {
        f32 val;
        *(u32 *)(mp + 0xc) &= ~1U;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (*(s32 *)(mp + 0x1c4) == 0) {
            *(u32 *)mp |= 0x300U;
            *(u32 *)mp &= ~0xf0000U;
            *(u32 *)(mp + 4) &= ~1U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            marioChgPose(lbl_803355d0 + 0x91);
        } else {
            marioChgPose(lbl_803355d0 + 0x96);
        }
        *(u32 *)(mp + 0x374) = 0;
        *(f32 *)(mp + 0x36c) = *(f32 *)(mp + 0xc8);
        *(f32 *)(mp + 0x370) = *(f32 *)(mp + 0xcc);
        if (func_8012c188(&val, marioGetHitboxHeight_BowserSpecial())) {
            *(f32 *)(mp + 0x370) = val;
            *(u32 *)(mp + 0x374) |= 0x80000000U;
        }
        if (func_8012c0f8(&val, marioGetHitboxWidthRaw())) {
            *(f32 *)(mp + 0x36c) = val;
            *(u32 *)(mp + 0x374) |= 0x80000000U;
        }
        *(s32 *)(mp + 0x378) = -1;
    }

    fairy = (u8 *)fairyItemIdToPtr(0xe4);
    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            s32 x, y, w, h;
            Vec3 dst;
            fairyEnterRunMode(fairy, 1);
            *(s32 *)(fairy + 8) = 7;
            func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 0);
            func_8012b7f8(&dst, 2.0f + ((f32)x - 304.0f), (240.0f - (f32)y) - 2.5f);
            *(Vec3 *)(fairy + 0xbc) = dst;
            func_8011f45c(fairy, (Vec3 *)(fairy + 0xbc), 10.0f);
            *(f32 *)(mp + 0x44) = 0.0f;
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 1:
            if (func_8011f534()) {
                *(Vec3 *)(fairy + 0x48) = *(Vec3 *)(fairy + 0xbc);
                *(s32 *)(mp + 0x3c) = 10;
            }
            break;
        case 10: {
            s32 x, y, w, h;
            func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 0);
            func_80068b84((void *)frmName, (f32)x, (f32)y, (f32)w, (f32)h);
            spsndSFXOn_3D(lbl_803355d0 + 0x9b, (Vec3 *)(mp + 0x5c));
            *(f32 *)(mp + 0x44) = 0.0f;
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 11: {
            u8 *frm = (u8 *)func_80068254((void *)frmName);
            f32 fx = *(f32 *)(frm + 0x58);
            f32 fw = *(f32 *)(frm + 0x60);
            f32 fy = *(f32 *)(frm + 0x5c);
            f32 fh = *(f32 *)(frm + 0x64);
            Vec3 dst;
            func_8012b7f8(&dst, 2.0f + (fx + fw), (fy - fh) - 2.5f);
            *(Vec3 *)(fairy + 0x48) = dst;
            if (func_800697ec((void *)frmName)) {
                *(s32 *)(mp + 0x3c) = 20;
            }
            break;
        }
        case 20:
            *(u16 *)fairy &= ~0x10U;
            fairySetAnim(fairy, lbl_803355d0 + 0xc3);
            *(s32 *)(mp + 0x378) = spsndSFXOn_3D(lbl_803355d0 + 0xc7, (Vec3 *)(mp + 0x5c));
            *(f32 *)(mp + 0x44) = 5.0f;
            *(s32 *)(mp + 0x368) = 0;
            *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc0) = *(f32 *)(mp + 0xc4) = 0.1f;
            (*(s32 *)(mp + 0x3c))++;
        case 21:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            {
                s32 cnt = *(s32 *)(mp + 0x368);
                s32 half = cnt / 2;
                f32 t = (f32)(s32)(1000.0f * (0.25f * (f32)(half + 1) - 0.1f * (f32)(half + (cnt & 1))) + 0.5f) / 1000.0f;
                f32 gscale;
                f32 sx, sy;
                s32 i, num;
                s32 x, y, w, h;
                u8 *frm;
                f32 fx, fw, fy, fh;
                Vec3 dst;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                sx = *(f32 *)(mp + 0x36c) - 0.1f;
                sy = *(f32 *)(mp + 0x370) - 0.1f;
                gscale = 0.9f * t + 0.1f;
                sx = sx * t + 0.1f;
                sy = sy * t + 0.1f;
                *(f32 *)(mp + 0xbc) = sx;
                *(f32 *)(mp + 0xc0) = sy;
                *(f32 *)(mp + 0xc4) = sx;
                *(f32 *)(gw + 0x64) = *(f32 *)(gw + 0x68) = *(f32 *)(gw + 0x6c) = gscale;
                num = fairyGetNum() + fairyGetNumExtra();
                for (i = 0; i < num; i++) {
                    u8 *fp = (u8 *)fairyIdToPtr(i);
                    *(f32 *)(fp + 0x80) = *(f32 *)(fp + 0x84) = *(f32 *)(fp + 0x88) = gscale;
                }
                func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 0);
                func_8016a804(frmName, x, y, w, h);
                frm = (u8 *)func_80068254((void *)frmName);
                fx = *(f32 *)(frm + 0x58);
                fw = *(f32 *)(frm + 0x60);
                fy = *(f32 *)(frm + 0x5c);
                fh = *(f32 *)(frm + 0x64);
                func_8012b7f8(&dst, 20.0f * gscale + (fx + fw), (fy - fh) - 25.0f * gscale);
                *(Vec3 *)(fairy + 0x48) = dst;
                *(f32 *)(mp + 0x44) = 6.0f;
                (*(s32 *)(mp + 0x368))++;
                if (t >= 1.0f) {
                    *(s32 *)(mp + 0x378) = -1;
                    *(f32 *)(mp + 0x44) = 30.0f;
                    (*(s32 *)(mp + 0x3c))++;
                }
            }
            break;
        case 22:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            {
                s32 inAn1;
                func_800698ac((void *)frmName);
                fairyEnterRunMode(fairy, 2);
                *(s32 *)(fairy + 8) = 5;
                *(u32 *)(mp + 4) &= ~0x4000U;
                marioUpdateCharProperties();
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc4) = *(f32 *)(mp + 0x36c);
                *(f32 *)(mp + 0xc0) = *(f32 *)(mp + 0x370);
                *(u32 *)mp |= *(u32 *)(mp + 0x374);
                *(u32 *)mp &= ~0x300U;
                inAn1 = checkAn1_8016b0f4();
                if (*(u32 *)(mp + 0xc) & 0x100000U) {
                    *(u32 *)(mp + 0xc) &= ~0x100000U;
                    marioChgMot(0x47);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 0xc) & 0x200000U) {
                    *(u32 *)(mp + 0xc) &= ~0x200000U;
                    marioChgMot(0x48);
                    *(u32 *)mp |= 0x10000000U;
                } else if (*(u32 *)(mp + 4) & 0x400000U) {
                    marioChgMot(0x46);
                } else if (*(u16 *)(mp + 0x2e) == 0x45 && !inAn1) {
                    func_80113524();
                } else {
                    marioChgMot(0);
                }
            }
            break;
    }

    if (frmExists_8016b0f4(frmName) && *(s32 *)(mp + 0x3c) != 21) {
        s32 x, y, w, h;
        if (*(s32 *)(mp + 0x3c) == 22) {
            func_80153978(*(s8 *)((u8 *)marioGetPtr() + 0x38), 1, &x, &y, &w, &h, 1);
            func_80154378(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c), w, h, &x, &y);
        } else {
            func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 0);
        }
        func_8016a804(frmName, x, y, w, h);
    }
}


extern void *memset(void *, s32, u32);
extern s32 camCheck3d(s32);
extern const char *msgSearch(const char *);
extern u8 *lbl_805ae068;
extern void *lbl_805ae070;
extern f32 func_8015051c(f32);
extern void func_80153f4c(s32 *, s32 *, s32 *, s32 *);
extern void func_80154bf4(void);
extern void func_800b7678(s32, f32, f32, f32);
extern void func_80069334(void *, const char *);
extern void func_8012cf44(s32);
extern void func_801cbfe8(void *, s32, f32, f32);
extern void func_80069420(void *);
extern s32 msgWindow_Entry(const char *, s32, s32);
extern s32 windowCheckID(s32);
extern void func_8012b018(s32, f32);
extern s32 func_801522c8(void);
extern s32 func_80146e00(void);
extern s32 func_801c3bc4(void *, s32, s32);
extern void func_80121db4(void);
extern void func_8011f39c(void);
extern s32 memcmp_as4(const void *, const void *, s32);
extern s32 func_800533cc(s32, void *, Vec3 *, Vec3 *);
extern f64 tan(f64);

extern char lbl_803350d0[];
void func_8015f104(void *work);
void func_8015f104(void *work) {
    void *offName = lbl_805ae06c;
    void *frmName = lbl_805ae070;
    u8 *mp = (u8 *)work;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0xf0000U;
        *(u32 *)(mp + 4) &= ~1U;
        marioClearJumpPara(mp + 0xcd8);
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        if (*(void **)(mp + 0x3a4) != NULL) {
            marioChgPose(lbl_803350d0);
        } else if (*(s8 *)(mp + 0x38) == 0) {
            marioChgPose(lbl_803350d0 + 4);
        } else {
            marioChgPose(lbl_803350d0 + 9);
        }
        *(u32 *)mp |= 0x10000000U;
        func_80130c80(4);
        *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) |= 0x800U;
        memset(lbl_805ae068, 0, 0x24);
        *(s32 *)(lbl_805ae068 + 4) = !marioCheck3d();
        *(f32 *)(mp + 0x370) = func_8015051c(*(f32 *)(mp + 0x184));
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            s32 x, y, w, h;
            if (*(u32 *)(mp + 4) & 0x40U) {
                func_80153f4c(&x, &y, &w, &h);
            } else {
                func_80153978(*(s8 *)(mp + 0x38), 2, &x, &y, &w, &h, 1);
            }
            *(f32 *)(mp + 0x368) = (f32)w;
            *(f32 *)(mp + 0x36c) = (f32)h;
            offscreenEntry(offName);
            func_800354d8(offName, 1);
            func_80068358(frmName, lbl_803350d0 + 0x15, camCheck3d(*(s32 *)(mp + 0x120)) ? lbl_803350d0 + 0xd : lbl_803350d0 + 0x11,
                          (f32)x, (f32)y, (f32)w, (f32)h);
            func_800691c0(frmName, offName);
            func_80069284(frmName, (void *)func_80154bf4);
            *(u16 *)func_80068254(frmName) |= 0x40U;
            {
                u8 *offp = (u8 *)func_800352cc(offName);
                *(s32 *)(offp + 0x40) = 6;
                *(s32 *)(offp + 0x44) = 6;
            }
            {
                u8 *cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
                f32 aspect = *(f32 *)(cam + 0x18c);
                f32 scale = ((f32)(*(u16 *)((u8 *)gp + 0x1a)) * aspect) / 608.0f;
                func_800b7678(0, scale * ((f32)(x + w / 2) - 304.0f), 240.0f - (f32)(y + h / 2), 0.0f);
            }
            spsndSFXOn(lbl_803350d0 + 0x1d);
            spsndSFXOn_3D(lbl_803350d0 + 0x36, (Vec3 *)(mp + 0x5c));
            if (*(s8 *)(mp + 0x38) == 0) {
                func_8015f064();
            }
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 1:
            if (func_8006966c(frmName)) {
                if (!marioCheck3d()) {
                    spsndSFXOn(lbl_803350d0 + 0x4f);
                } else {
                    spsndSFXOn(lbl_803350d0 + 0x68);
                }
                *(u16 *)func_80068254(frmName) &= ~0x40U;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 2:
            if (func_8006958c(frmName)) {
                func_80069334(frmName, camCheck3d(*(s32 *)(mp + 0x120)) ? lbl_803350d0 + 0x81 : lbl_803350d0 + 0x85);
                *(u32 *)(mp + 8) |= 1U;
                if (*(u32 *)(mp + 4) & 0x800000U) {
                    void *f = fairyItemIdToPtr(0xe1);
                    if (f != NULL) {
                        *(u16 *)f |= 2U;
                    }
                }
                func_8012cf44(0);
                if (*(void **)(mp + 0x3a4) == NULL && *(s8 *)(mp + 0x38) == 0) {
                    marioChgPose(lbl_803350d0 + 0x9);
                }
                if (!marioCheck3d()) {
                    spsndSFXOn(lbl_803350d0 + 0x89);
                } else {
                    spsndSFXOn(lbl_803350d0 + 0x99);
                }
                func_80129d8c();
                *(f32 *)(mp + 0x44) = 5.0f;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 3:
            *(f32 *)(mp + 0x44) -= 1.0f;
            if (*(void **)(mp + 0x3a4) != NULL && *(s32 *)(mp + 0x3a8) == 1) {
                if (!marioCheck3d()) {
                    func_801cbfe8(*(void **)(mp + 0x3a4), 0, *(f32 *)(mp + 0x44), 5.0f);
                } else {
                    func_801cbfe8(*(void **)(mp + 0x3a4), 1, *(f32 *)(mp + 0x44), 5.0f);
                }
            }
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 4:
            if (func_8005869c(*(void **)(mp + 0x120))) {
                *(f32 *)(mp + 0x44) = 0.0f;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 5:
            *(f32 *)(mp + 0x44) -= 1.0f;
            if (*(f32 *)(mp + 0x44) <= 0.0f) {
                func_80069334(frmName, camCheck3d(*(s32 *)(mp + 0x120)) ? lbl_803350d0 + 0xa9 : lbl_803350d0 + 0xad);
                func_80069420(frmName);
                *(s32 *)(mp + 0x3c) += 1;
                if (marioCheck3d() == 1) {
                    u8 *cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
                    f32 ang = angleABf(*(f32 *)(cam + 0x19c), *(f32 *)(cam + 0x1a4),
                                       *(f32 *)(cam + 0x1a8), *(f32 *)(cam + 0x1b0));
                    if (__fabsf(compAngle(*(f32 *)(mp + 0x370), ang)) < 5.0f) {
                        *(f32 *)(mp + 0x174) = ang;
                        *(f32 *)(mp + 0x178) = ang;
                    } else {
                        f32 r = reviseAngle(180.0f + ang);
                        *(f32 *)(mp + 0x174) = r;
                        *(f32 *)(mp + 0x178) = r;
                    }
                }
                *(u32 *)(mp + 8) &= ~1U;
                if (*(u32 *)(mp + 4) & 0x800000U) {
                    void *f = fairyItemIdToPtr(0xe1);
                    if (f != NULL) {
                        *(u16 *)f &= ~2U;
                    }
                }
                func_8012cf44(1);
            }
            break;
        case 6:
            if (func_8006958c(frmName)) {
                func_800698ac(frmName);
                func_800353c4(offName);
                if (!evtGetValue(NULL, (s32)0xf8405d02)) {
                    *(s32 *)(lbl_805ae068 + 0x20) = msgWindow_Entry(msgSearch(lbl_803350d0 + 0xb1), 0, 0);
                } else {
                    *(s32 *)(lbl_805ae068 + 0x20) = -1;
                }
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 7: {
            s32 winId = *(s32 *)(lbl_805ae068 + 0x20);
            if (winId != -1) {
                if (windowCheckID(winId)) {
                    break;
                }
                evtSetValue(NULL, (s32)0xf8405d02, 1);
            }
            {
                u32 f0 = *(u32 *)mp;
                *(u32 *)mp = f0 & ~0x10000000U;
                if (!(f0 & 0x40000000U) || *(f32 *)(mp + 0x3e8) < 30.0f) {
                    func_8012b018(1, 30.0f);
                }
            }
            if (!marioCheck3d()) {
                func_801502bc();
            }
            {
                s32 a;
                s32 inAir = 1;
                if (*(u32 *)(mp + 4) & 0x400000U) {
                    inAir = 0;
                } else if ((*(u32 *)mp & 0x100U) || *(void **)(mp + 0x1c4) != NULL) {
                    inAir = 0;
                }
                a = func_801522c8();
                if (func_801c3bc4(mp, func_80146e00(), a)) {
                    inAir = 0;
                }
                if (inAir) {
                    if (*(u32 *)(mp + 4) & 0x100U) {
                        marioDropCatch();
                        if (*(u32 *)(mp + 4) & 0x800000U) {
                            marioChgMot(0xa);
                            marioSetFallPara();
                        } else {
                            func_80113524();
                        }
                    } else {
                        marioChgMot(0x1a);
                    }
                } else {
                    func_80121db4();
                    func_8011f39c();
                    *(u32 *)mp &= ~0x80U;
                    marioChgMot(0);
                }
            }
            return;
        }
    }

    if (frmExists_8016b0f4((const char *)frmName)) {
        u8 *cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
        Vec3 scrPos;
        Vec3 worldPos;
        Vec3 camTarget;
        Vec3 camPos;
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        if (*(u32 *)(mp + 4) & 0x40U) {
            Vec3 pts[4];
            Vec3 right;
            Vec3 upv;
            Vec3 vmin;
            Vec3 vmax;
            s32 i;
            worldPos.x = *(f32 *)(mp + 0x1318);
            worldPos.y = *(f32 *)(mp + 0x1328);
            worldPos.z = *(f32 *)(mp + 0x1338);
            PSVECScale((Vec3 *)(mp + 0x1364), &right, 0.5f * func_801317a0());
            PSVECScale((Vec3 *)(mp + 0x1370), &upv, func_801318f8());
            PSVECSubtract(&worldPos, &right, &pts[0]);
            PSVECAdd(&pts[0], &upv, &pts[0]);
            PSVECAdd(&worldPos, &right, &pts[1]);
            PSVECAdd(&pts[1], &upv, &pts[1]);
            PSVECAdd(&worldPos, &right, &pts[2]);
            PSVECSubtract(&worldPos, &right, &pts[3]);
            vmin = pts[0];
            vmax = pts[0];
            for (i = 1; i < 4; i++) {
                if (pts[i].x < vmin.x) vmin.x = pts[i].x;
                if (pts[i].x > vmax.x) vmax.x = pts[i].x;
                if (pts[i].y < vmin.y) vmin.y = pts[i].y;
                if (pts[i].y > vmax.y) vmax.y = pts[i].y;
                if (pts[i].z < vmin.z) vmin.z = pts[i].z;
                if (pts[i].z > vmax.z) vmax.z = pts[i].z;
            }
            worldPos.x = 0.5f * (vmin.x + vmax.x);
            worldPos.z = 0.5f * (vmin.z + vmax.z);
            worldPos.y = vmin.y;
        } else {
            worldPos = *(Vec3 *)(mp + 0x5c);
        }
        PSMTXMultVec(*(Mtx34 *)(cam + 0x54), &worldPos, &scrPos);
        PSMTX44MultVec(cam + 0x94, &scrPos, &scrPos);
        scrPos.x = 304.0f * scrPos.x + 304.0f;
        scrPos.y = 240.0f - 240.0f * scrPos.y;
        if (*(s32 *)lbl_805ae068 == 0 || memcmp_as4(lbl_805ae068 + 0x14, &worldPos, 0xc) != 0) {
            *(Vec3 *)(lbl_805ae068 + 8) = scrPos;
            *(Vec3 *)(lbl_805ae068 + 0x14) = worldPos;
            *(s32 *)lbl_805ae068 = 1;
        }
        if (func_800533cc(*(s32 *)(lbl_805ae068 + 4), cam + 0x100, &camPos, &camTarget)) {
            f32 viewMtx[3][4];
            f32 projMtx[4][4];
            Vec3 projPos;
            f32 aspect;
            f32 t;
            if ((*(u32 *)(mp + 4) & 0x40U) && *(void **)(cam + 0x25c) != NULL) {
                Vec3 oldPos;
                Vec3 oldTarget;
                Vec3 dPos;
                Vec3 dTarget;
                oldPos = *(Vec3 *)(cam + 0x19c);
                oldTarget = *(Vec3 *)(cam + 0x1a8);
                ((void (*)(s32, void *))(*(void **)(cam + 0x25c)))(0, cam);
                PSVECSubtract((Vec3 *)(cam + 0x19c), &oldPos, &dPos);
                PSVECSubtract((Vec3 *)(cam + 0x1a8), &oldTarget, &dTarget);
                PSVECAdd(&camPos, &dPos, &camPos);
                PSVECAdd(&camTarget, &dTarget, &camTarget);
            }
            C_MTXLookAt(viewMtx, &camPos, &up, &camTarget);
            aspect = 608.0f / 480.0f;
            if (*(u32 *)camGetPtr(0xb) & 0x10000000U) {
                aspect *= 4.0f / 3.0f;
            }
            if (*(s32 *)(lbl_805ae068 + 4) != 0) {
                C_MTXPerspective(projMtx, 50.0f, aspect, 1.0f, 1000.0f);
            } else {
                f32 dist = PSVECDistance(&camPos, &camTarget);
                f32 halfH = dist * (f32)tan(0.21816615760326385);
                f32 halfW = halfH * aspect;
                C_MTXOrtho(projMtx, halfH, -halfH, -halfW, halfW, 1.0f, 1000.0f);
            }
            PSMTXMultVec(viewMtx, &worldPos, &projPos);
            PSMTX44MultVec(projMtx, &projPos, &projPos);
            projPos.x = 304.0f * projPos.x + 304.0f;
            projPos.y = 240.0f - 240.0f * projPos.y;
            t = *(s32 *)(lbl_805ae068 + 4) ? *(f32 *)(cam + 0xe8) : *(f32 *)(cam + 0xec);
            scrPos.x = projPos.x * t + *(f32 *)(lbl_805ae068 + 8) * (1.0f - t);
            scrPos.y = projPos.y * t + *(f32 *)(lbl_805ae068 + 0xc) * (1.0f - t);
        }
        {
            s32 outX, outY;
            func_80154378((s32)scrPos.x, (s32)scrPos.y, (s32)*(f32 *)(mp + 0x368), (s32)*(f32 *)(mp + 0x36c), &outX, &outY);
            func_80069050(frmName, (f32)outX, (f32)outY);
        }
    }
}

extern void func_80068e34(void *, f32, f32, f32, f32);
extern void func_801d0624(void *, s32);
extern void func_8007d568(void *);
extern f64 cos(f64);

static inline bool isObjValid_80168378(u8 *obj) {
    u16 v;
    if (func_80130ed8(0) == 0) {
        return false;
    }
    v = (u16)(*(u16 *)obj & 0x20);
    return v == 0;
}

static inline bool hasFrame_80168378(void *name) {
    return func_80068254(name) != NULL;
}

void func_80168378(u8 *mp);
void func_80168378(u8 *mp) {
    Vec3 targetPos;
    Vec3 offVec;
    Vec3 tmpVec;
    s32 fx, fy, fw, fh;
    f32 sinVal;
    f32 cosVal;
    s32 hitType22;
    s32 hitType23;
    void *frmName = lbl_805ae090;
    u8 *fairy = (u8 *)fairyItemIdToPtr(0xdd);

    if (*(u32 *)(mp + 0xc) & 1) {
        *(u32 *)(mp + 0xc) &= ~1U;
        func_80144ebc(mp + 0xcd8);
        if (*(u16 *)(mp + 0x2e) == 0xa && *(f32 *)(mp + 0xcf4) <= 0.0f && (*(u32 *)mp & 0x10000U)) {
            marioSetFallPara();
            *(u32 *)mp &= ~0x10000U;
            *(u32 *)mp |= 0x20000U;
            *(Vec3 *)(mp + 0x104) = *(Vec3 *)(mp + 0x5c);
        }
        if (!(*(u32 *)(mp + 4) & 0x400000U) && *(s32 *)(mp + 0x1c4) != 0) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        *(u32 *)(mp + 4) |= 0x20U;
        *(u32 *)mp |= 0x80U;
        *(s32 *)(mp + 0x3c) = 10;
        *(u32 *)(mp + 4) |= 0x20100000U;
        marioChgPose(lbl_803355d0 + 0x53);
        *(void **)(mp + 0x368) = NULL;
        *(void **)(mp + 0x370) = NULL;
        *(s32 *)(mp + 0x36c) = 0;
        *(void **)(fairy + 0xcc) = NULL;
    }

    if (!(*(u32 *)(mp + 4) & 0x400000U)) {
        if (*(s32 *)(mp + 0x1c4) != 0) {
            *(f32 *)(mp + 0x148) = 0.0f;
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        func_80148c28(mp, 0, 0);
    }

    if (marioKeyOffChk() != 0) {
        *(s32 *)(mp + 0x3c) = 71;
    }

    sincosf(*(f32 *)(mp + 0x170), &sinVal, &cosVal);
    {
        f32 r = func_80167ca0(7);
        offVec.x = sinVal * r;
        offVec.z = -cosVal * r;
        offVec.y = 0.0f;
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 10: {
            fairyEnterRunMode(fairy, 1);
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            *(f32 *)(fairy + 0x7c) = *(f32 *)(mp + 0x184);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 11: {
            f32 d1, d2;
            *(f32 *)(mp + 0x44) += 0.25f * marioGameGetSpeedScale();
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
            d1 = func_80167ca0(0);
            d2 = func_80167ca0(1);
            PSVECScale(mp + 0x1364, &tmpVec, sinVal * d1);
            PSVECAdd(mp + 0x5c, &tmpVec, &targetPos);
            PSVECScale(mp + 0x137c, &tmpVec, cosVal * d1);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECScale(mp + 0x1370, &tmpVec, d2);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECAdd(&targetPos, &offVec, &targetPos);
            if (*(f32 *)(mp + 0x44) >= 1.0f) {
                *(Vec3 *)(fairy + 0x48) = targetPos;
                *(s32 *)(mp + 0x3c) = 20;
            } else {
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + *(f32 *)(mp + 0x44) * (targetPos.x - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + *(f32 *)(mp + 0x44) * (targetPos.y - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + *(f32 *)(mp + 0x44) * (targetPos.z - *(f32 *)(fairy + 0xb8));
            }
            break;
        }
        case 20: {
            marioChgPose(lbl_803355d0 + 0x39);
            fairySetAnim(fairy, lbl_803355d0 + 0x57);
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            PSVECScale(mp + 0x1370, fairy + 0x98, func_80167ca0(9));
            {
                Vec3 zero = { 0.0f, 0.0f, 0.0f };
                *(Vec3 *)(fairy + 0x8c) = zero;
            }
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 21:
        case 22: {
            f32 d1, d2;
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            d1 = func_80167ca0(6);
            d2 = func_80167ca0(3);
            *(f32 *)(fairy + 0x94) = 90.0f * (*(f32 *)(mp + 0x44) / (d2 + d1));
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
            if (*(s32 *)(mp + 0x3c) == 21) {
                d1 = func_80167ca0(2);
                d2 = func_80167ca0(1);
                PSVECScale(mp + 0x1364, &tmpVec, sinVal * d1);
                PSVECAdd(mp + 0x5c, &tmpVec, &targetPos);
                PSVECScale(mp + 0x137c, &tmpVec, cosVal * d1);
                PSVECAdd(&targetPos, &tmpVec, &targetPos);
                PSVECScale(mp + 0x1370, &tmpVec, d2);
                PSVECAdd(&targetPos, &tmpVec, &targetPos);
                PSVECAdd(&targetPos, &offVec, &targetPos);
                if (*(f32 *)(mp + 0x44) >= func_80167ca0(3)) {
                    *(Vec3 *)(fairy + 0x48) = targetPos;
                    *(Vec3 *)(fairy + 0xb0) = targetPos;
                    *(s32 *)(mp + 0x3c) += 1;
                } else {
                    f32 t = *(f32 *)(mp + 0x44) / func_80167ca0(3);
                    *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (targetPos.x - *(f32 *)(fairy + 0xb0));
                    *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (targetPos.y - *(f32 *)(fairy + 0xb4));
                    *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (targetPos.z - *(f32 *)(fairy + 0xb8));
                    break;
                }
            }
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
            d1 = func_80167ca0(4);
            d2 = func_80167ca0(5);
            PSVECScale(mp + 0x1364, &tmpVec, sinVal * d1);
            PSVECAdd(mp + 0x5c, &tmpVec, &targetPos);
            PSVECScale(mp + 0x137c, &tmpVec, cosVal * d1);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECScale(mp + 0x1370, &tmpVec, d2);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECAdd(&targetPos, &offVec, &targetPos);
            if (*(f32 *)(mp + 0x44) >= func_80167ca0(6)) {
                Vec3 worldPos, gPos, gFairy, gMario;
                void *hitObj;
                spsndSFXOn_3D(lbl_803355d0 + 0x5b, fairy + 0x48);
                {
                    f32 tz;
                    f32 ty;
                    f32 tx = targetPos.x;
                    *(f32 *)(fairy + 0x48) = tx;
                    ty = targetPos.y;
                    *(f32 *)(fairy + 0x4c) = ty;
                    tz = targetPos.z;
                    *(f32 *)(fairy + 0x50) = tz;
                    *(f32 *)(fairy + 0xb0) = tx;
                    *(f32 *)(fairy + 0xb4) = ty;
                    *(f32 *)(fairy + 0xb8) = tz;
                }
                *(f32 *)(fairy + 0x94) = 90.0f;
                marioGravityDotProduct((Vec3 *)(fairy + 0x48), &gFairy);
                marioGravityDotProduct((Vec3 *)(mp + 0x5c), &gMario);
                gPos.x = gMario.x;
                gPos.z = gMario.z;
                gPos.y = gFairy.y;
                marioApplyGravity(&gPos, &worldPos);
                hitObj = func_8016737c(&worldPos, &hitType22, 0.5f * func_801317a0());
                if (hitObj != NULL) {
                    func_80167790(hitObj, hitType22, &worldPos);
                    if (hitType22 == 5 || *(s32 *)(mp + 0x36c) == 0) {
                        fairySetAnim(fairy, lbl_803355d0 + 0x6f);
                        *(s32 *)(mp + 0x3c) = 60;
                    } else {
                        func_80167988(&fx, &fy, &fw, &fh);
                        func_80068e34(frmName, (f32)fx, (f32)fy, (f32)fw, (f32)fh);
                        fairySetAnim(fairy, lbl_803355d0 + 0x74);
                        *(s32 *)(mp + 0x3c) = 40;
                    }
                } else {
                    fairySetAnim(fairy, lbl_803355d0 + 0x2f);
                    *(s32 *)(mp + 0x3c) += 1;
                }
            } else {
                f32 den = func_80167ca0(6) - func_80167ca0(3);
                f32 t = (*(f32 *)(mp + 0x44) - func_80167ca0(3)) / den;
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (targetPos.x - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (targetPos.y - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (targetPos.z - *(f32 *)(fairy + 0xb8));
            }
            break;
        }
        case 23: {
            f32 twoThirds = (2.0f * func_80167ca0(8)) / 3.0f;
            f32 oneThird = func_80167ca0(8) / 3.0f;
            f32 dist = PSVECDistance(fairy + 0xb0, fairy + 0x48);
            f32 spd, step;
            void *hitObj;
            if (dist < twoThirds) {
                spd = func_80167ca0(12);
            } else {
                spd = func_80167ca0(12) - ((dist - twoThirds) * (func_80167ca0(12) - 1.0f)) / oneThird;
            }
            step = spd * marioGameGetSpeedScale();
            targetPos = *(Vec3 *)(fairy + 0x48);
            hitObj = func_8016737c(&targetPos, &hitType23, step);
            *(Vec3 *)(fairy + 0x48) = targetPos;
            if (hitObj != NULL) {
                func_80167790(hitObj, hitType23, (Vec3 *)(fairy + 0x48));
                if (hitType23 == 5 || *(s32 *)(mp + 0x36c) == 0) {
                    fairySetAnim(fairy, lbl_803355d0 + 0x6f);
                    *(s32 *)(mp + 0x3c) = 60;
                } else {
                    func_80167988(&fx, &fy, &fw, &fh);
                    func_80068e34(frmName, (f32)fx, (f32)fy, (f32)fw, (f32)fh);
                    fairySetAnim(fairy, lbl_803355d0 + 0x74);
                    *(s32 *)(mp + 0x3c) = 40;
                }
            } else {
                f32 maxDist = func_80167ca0(8);
                if (PSVECDistance(fairy + 0x48, fairy + 0xb0) >= maxDist) {
                    sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
                    PSVECScale(mp + 0x1364, &tmpVec, sinVal * func_80167ca0(8));
                    PSVECAdd(fairy + 0xb0, &tmpVec, fairy + 0x48);
                    PSVECScale(mp + 0x137c, &tmpVec, cosVal * func_80167ca0(8));
                    PSVECAdd(fairy + 0x48, &tmpVec, fairy + 0x48);
                    *(s32 *)(mp + 0x3c) = 60;
                    *(void **)(fairy + 0xcc) = (void *)func_80167ea0;
                    *(s32 *)(mp + 0x3ac) = 4;
                    *(s32 *)(mp + 0x3c) = 71;
                }
            }
            break;
        }
        case 40: {
            if (func_8011ea48(fairy) == 0) {
                break;
            }
            if (*(s32 *)(mp + 0x36c) == 2) {
                u8 *npc = *(u8 **)(mp + 0x368);
                *(Vec3 *)(mp + 0x390) = *(Vec3 *)(npc + 0x2a0);
                *(f32 *)(mp + 0x39c) = 0.0f;
                *(f32 *)(mp + 0x3a0) = PSVECDistance(mp + 0x5c, mp + 0x390);
            }
            fairySetAnim(fairy, lbl_803355d0 + 0x79);
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
        }
        case 41: {
            f32 d1, d2, spd;
            sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
            d1 = func_80167ca0(10);
            d2 = func_80167ca0(5);
            PSVECScale(mp + 0x1364, &tmpVec, sinVal * d1);
            PSVECAdd(mp + 0x5c, &tmpVec, &targetPos);
            PSVECScale(mp + 0x137c, &tmpVec, cosVal * d1);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECScale(mp + 0x1370, &tmpVec, d2);
            PSVECAdd(&targetPos, &tmpVec, &targetPos);
            PSVECAdd(&targetPos, &offVec, &targetPos);
            if (*(s32 *)(mp + 0x36c) == 2) {
                s32 drop = 0;
                f32 lim = func_80167ca0(11);
                if (PSVECDistance(fairy + 0xb0, &targetPos) <= lim) {
                    drop = 1;
                } else {
                    lim = func_80167ca0(11);
                    if (PSVECDistance(fairy + 0xb0, fairy + 0x48) >= lim) {
                        drop = 1;
                    } else {
                        lim = func_80167ca0(11);
                        if (PSVECDistance(fairy + 0x48, &targetPos) <= lim) {
                            drop = 1;
                        }
                    }
                }
                if (drop != 0 && func_801d0610(*(void **)(mp + 0x370)) == 0) {
                    u8 *npc;
                    func_801c7ff0(*(void **)(mp + 0x368));
                    npc = *(u8 **)(mp + 0x368);
                    *(s32 *)(npc + 0x338) = *(s32 *)(mp + 0x18);
                    *(s32 *)(npc + 0x33c) = *(s32 *)(mp + 0x18);
                    *(void **)(mp + 0x3a4) = npc;
                    npcDropFromCatch(0);
                    *(f32 *)(npc + 0x3fc) += *(f32 *)(npc + 0x2ac) - *(f32 *)(npc + 0x2a0);
                    *(f32 *)(npc + 0x400) += *(f32 *)(npc + 0x2b0) - *(f32 *)(npc + 0x2a4);
                    *(f32 *)(npc + 0x404) += *(f32 *)(npc + 0x2b4) - *(f32 *)(npc + 0x2a8);
                    *(void **)(mp + 0x368) = NULL;
                    *(s32 *)(mp + 0x36c) = 0;
                    if (hasFrame_80168378(frmName)) {
                        func_800698ac(frmName);
                    }
                    fairySetAnim(fairy, lbl_803355d0 + 0x2a);
                    *(void **)(fairy + 0xcc) = (void *)func_80167ea0;
                    *(s32 *)(mp + 0x3ac) = 4;
                    *(s32 *)(mp + 0x3c) = 71;
                    break;
                }
            } else if (*(s32 *)(mp + 0x36c) == 0) {
                if (strcmp(*(const char **)(fairy + 0x10), lbl_803355d0 + 0x2a) == 0 && func_8011ea48(fairy) != 0) {
                    fairySetAnim(fairy, lbl_803355d0 + 0x49);
                }
            }
            if (*(s32 *)(mp + 0x36c) == 2 && func_801d0610(*(void **)(mp + 0x370)) == 0) {
                f32 dist = PSVECDistance(fairy + 0xb0, fairy + 0x48);
                f32 ratio = dist / func_80167ca0(11);
                f32 diff = func_80167ca0(14) - 0.1f;
                f32 mul = diff * ratio;
                {
                    f32 sc = marioGameGetSpeedScale();
                    spd = sc * mul + 0.1f;
                }
            } else if (*(s32 *)(mp + 0x36c) == 0 && strcmp(*(const char **)(fairy + 0x10), lbl_803355d0 + 0x49) == 0) {
                spd = func_80167ca0(15) * marioGameGetSpeedScale();
            } else {
                spd = func_80167ca0(13) * marioGameGetSpeedScale();
            }
            if (PSVECDistance(fairy + 0x48, &targetPos) <= spd) {
                *(Vec3 *)(fairy + 0x48) = targetPos;
                if (*(s32 *)(mp + 0x36c) == 1) {
                    u8 *obj = *(u8 **)(mp + 0x368);
                    if (isObjValid_80168378(obj)) {
                        *(Vec3 *)(obj + 0x34) = targetPos;
                    }
                } else if (*(s32 *)(mp + 0x36c) == 2) {
                    u8 *npc = *(u8 **)(mp + 0x368);
                    Vec3 nPos;
                    if (*(s32 *)(npc + 0x49c) == 0x149) {
                        PSVECScale(mp + 0x1370, &tmpVec, *(f32 *)(mp + 0x39c));
                        PSVECAdd(mp + 0x390, &tmpVec, &nPos);
                    } else {
                        nPos = targetPos;
                    }
                    func_801d1b9c(npc, &nPos);
                } else if (*(s32 *)(mp + 0x36c) == 3) {
                    u8 *item = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(item + 0x14) = targetPos;
                } else if (*(s32 *)(mp + 0x36c) == 4) {
                    u8 *mobj = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(mobj + 0x18) = targetPos;
                }
                if (hasFrame_80168378(frmName)) {
                    func_800698ac(frmName);
                }
                if (*(s32 *)(mp + 0x36c) == 0) {
                    *(s32 *)(mp + 0x3c) = 50;
                } else {
                    *(s32 *)(mp + 0x3c) += 1;
                    if (*(s32 *)(mp + 0x36c) == 2) {
                        u8 *npc = *(u8 **)(mp + 0x368);
                        *(u32 *)(npc + 0x46c) |= 0x40U;
                    }
                }
            } else {
                Vec3 delta;
                if (strcmp(*(const char **)(mp + 0x1c), lbl_803355d0 + 0x39) == 0) {
                    f32 curDist = PSVECDistance(fairy + 0x48, &targetPos);
                    f32 startDist = PSVECDistance(fairy + 0xb0, &targetPos);
                    if (0.75 * startDist > curDist) {
                        marioChgPose(lbl_803355d0 + 0x3f);
                        goto update_frame_41;
                    }
                }
                PSVECSubtract(&targetPos, fairy + 0x48, &delta);
                PSVECNormalize(&delta, &delta);
                PSVECScale(&delta, &delta, spd);
                PSVECAdd(fairy + 0x48, &delta, fairy + 0x48);
                if (*(s32 *)(mp + 0x36c) == 1) {
                    u8 *obj = *(u8 **)(mp + 0x368);
                    if (isObjValid_80168378(obj)) {
                        PSVECAdd(obj + 0x34, &delta, obj + 0x34);
                    }
                } else if (*(s32 *)(mp + 0x36c) == 2) {
                    u8 *npc = *(u8 **)(mp + 0x368);
                    Vec3 nPos;
                    if (*(s32 *)(npc + 0x49c) == 0x149) {
                        f32 distCur, distTgt, ratio;
                        PSVECAdd(mp + 0x390, &delta, mp + 0x390);
                        nPos = *(Vec3 *)(mp + 0x390);
                        distCur = PSVECDistance(mp + 0x5c, &nPos);
                        distTgt = PSVECDistance(mp + 0x5c, &targetPos);
                        ratio = 1.0f - (distCur - distTgt) / (*(f32 *)(mp + 0x3a0) - distTgt);
                        if (ratio < 0.0f) {
                            ratio = 0.0f;
                        }
                        if (ratio > 1.0f) {
                            ratio = 1.0f;
                        }
                        *(f32 *)(mp + 0x39c) = *(f32 *)(npc + 0x4a8) * ratio;
                        PSVECScale(mp + 0x1370, &tmpVec, *(f32 *)(mp + 0x39c));
                        PSVECAdd(&nPos, &tmpVec, &nPos);
                    } else {
                        PSVECAdd(npc + 0x2a0, &delta, &nPos);
                    }
                    func_801d1b9c(npc, &nPos);
                } else if (*(s32 *)(mp + 0x36c) == 3) {
                    u8 *item = *(u8 **)(mp + 0x368);
                    *(f32 *)(item + 0x14) += delta.x;
                    *(f32 *)(item + 0x18) += delta.y;
                    *(f32 *)(item + 0x1c) += delta.z;
                } else if (*(s32 *)(mp + 0x36c) == 4) {
                    u8 *mobj = *(u8 **)(mp + 0x368);
                    PSVECAdd(mobj + 0x18, &delta, mobj + 0x18);
                    *(u32 *)mobj |= 4U;
                }
            }
        update_frame_41:
            if (hasFrame_80168378(frmName)) {
                u8 *frm = (u8 *)func_80068254(frmName);
                func_80167988(&fx, &fy, &fw, &fh);
                *(f32 *)(frm + 0x58) = (f32)(fx - 304);
                *(f32 *)(frm + 0x5c) = (f32)(240 - fy);
            }
            break;
        }
        case 42: {
            Vec3 gObj, gCatch, gMario;
            if (*(s32 *)(mp + 0x36c) == 1) {
                u8 *obj = *(u8 **)(mp + 0x368);
                if (!isObjValid_80168378(obj)) {
                    *(void **)(mp + 0x368) = NULL;
                    *(s32 *)(mp + 0x3c) = 70;
                    break;
                }
            }
            marioCalcCatchPos(&tmpVec);
            if (*(s32 *)(mp + 0x36c) == 2 && *(s32 *)(*(u8 **)(mp + 0x368) + 0x49c) == 0x149) {
                marioGravityDotProduct((Vec3 *)(*(u8 **)(mp + 0x368) + 0x2a0), &gObj);
            } else {
                marioGravityDotProduct((Vec3 *)(fairy + 0x48), &gObj);
            }
            marioGravityDotProduct(&tmpVec, &gCatch);
            marioGravityDotProduct((Vec3 *)(mp + 0x5c), &gMario);
            *(f32 *)(mp + 0x374) = distABf(gObj.x, gObj.z, gCatch.x, gCatch.z);
            *(f32 *)(mp + 0x378) = __fabsf(gObj.y - gCatch.y);
            *(f32 *)(mp + 0x37c) = gObj.y - gMario.y;
            marioChgPose(lbl_803355d0 + 0x7e);
            fairySetAnim(fairy, lbl_803355d0 + 0x82);
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            spsndSFXOn_3D(((const char **)lbl_80427bf8)[*(s8 *)(mp + 0x38)], mp + 0x5c);
            *(s32 *)(mp + 0x3c) += 1;
            *(f32 *)(mp + 0x44) = 0.0f;
            if (*(s32 *)(mp + 0x36c) == 2) {
                func_801d0624(*(void **)(mp + 0x368), 0);
            }
            break;
        }
        case 43: {
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            marioCalcCatchPos(&targetPos);
            if (*(f32 *)(mp + 0x44) >= 11.0f) {
                if (*(s32 *)(mp + 0x36c) == 1) {
                    u8 *obj = *(u8 **)(mp + 0x368);
                    if (isObjValid_80168378(obj)) {
                        *(Vec3 *)(obj + 0x34) = targetPos;
                        *(u16 *)obj &= 0xfffc;
                        *(u16 *)obj |= 0x10U;
                        *(void **)(mp + 0x3a4) = obj;
                        *(s32 *)(mp + 0x3a8) = 2;
                        *(s32 *)(mp + 0x3ac) = 1;
                    }
                } else if (*(s32 *)(mp + 0x36c) == 2) {
                    u8 *npc = *(u8 **)(mp + 0x368);
                    if (npc != NULL && (*(u32 *)(npc + 8) & 1U)) {
                        func_801d1b9c(npc, &targetPos);
                        func_801c7ff0(npc);
                        *(void **)(mp + 0x3a4) = npc;
                        *(s32 *)(mp + 0x3a8) = 1;
                        *(s32 *)(npc + 0x338) = *(s32 *)(mp + 0x18);
                        *(s32 *)(npc + 0x33c) = *(s32 *)(mp + 0x18);
                        *(s32 *)(mp + 0x3ac) = 1;
                    } else {
                        *(void **)(mp + 0x3a4) = NULL;
                        *(s32 *)(mp + 0x3ac) = 0;
                    }
                } else if (*(s32 *)(mp + 0x36c) == 3) {
                    u8 *item = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(item + 0x14) = targetPos;
                    func_8007d568(item);
                } else if (*(s32 *)(mp + 0x36c) == 4) {
                    u8 *mobj = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(mobj + 0x18) = targetPos;
                    *(void **)(mp + 0x3a4) = mobj;
                    *(s32 *)(mp + 0x3a8) = 3;
                    *(s32 *)(mp + 0x3ac) = 1;
                    func_8002e940(mobj);
                }
                *(void **)(mp + 0x368) = NULL;
                *(Vec3 *)(fairy + 0x48) = *(Vec3 *)(fairy + 0x60);
                {
                    Vec3 zero1 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x8c) = zero1;
                }
                {
                    Vec3 zero2 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x98) = zero2;
                }
                *(s32 *)(mp + 0x3c) = 70;
            } else {
                Vec3 gPos, gTmp, gMario;
                f32 t = *(f32 *)(mp + 0x44) / 11.0f;
                f32 rad, rCos, rSin, dy;
                *(f32 *)(fairy + 0x94) = 90.0f * (1.0f - t);
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + t * (*(f32 *)(fairy + 0x60) - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + t * (*(f32 *)(fairy + 0x64) - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + t * (*(f32 *)(fairy + 0x68) - *(f32 *)(fairy + 0xb8));
                sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sinVal, &cosVal);
                marioGravityDotProduct(&tmpVec, &gTmp);
                marioGravityDotProduct((Vec3 *)(mp + 0x5c), &gMario);
                rad = 0.017453292f * ((90.0f * *(f32 *)(mp + 0x44)) / 11.0f);
                rCos = *(f32 *)(mp + 0x374) * (f32)cos(rad);
                rSin = (f32)sin(rad);
                dy = *(f32 *)(mp + 0x378) * rSin;
                gPos.x = gMario.x + rCos * sinVal;
                gPos.y = *(f32 *)(mp + 0x37c) + (gMario.y + dy);
                gPos.z = gMario.z + rCos * cosVal;
                marioApplyGravity(&gPos, &targetPos);
                if (*(s32 *)(mp + 0x36c) == 1) {
                    u8 *obj = *(u8 **)(mp + 0x368);
                    if (isObjValid_80168378(obj)) {
                        *(Vec3 *)(obj + 0x34) = targetPos;
                    }
                } else if (*(s32 *)(mp + 0x36c) == 2) {
                    func_801d1b9c(*(void **)(mp + 0x368), &targetPos);
                } else if (*(s32 *)(mp + 0x36c) == 3) {
                    u8 *item = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(item + 0x14) = targetPos;
                } else if (*(s32 *)(mp + 0x36c) == 4) {
                    u8 *mobj = *(u8 **)(mp + 0x368);
                    *(Vec3 *)(mobj + 0x18) = targetPos;
                    *(u32 *)mobj |= 4U;
                }
            }
            break;
        }
        case 50: {
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            fairySetAnim(fairy, lbl_803355d0 + 0x4e);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 51: {
            f32 totalDist = PSVECDistance(fairy + 0xb0, fairy + 0x60);
            f32 curDist = PSVECDistance(fairy + 0x48, fairy + 0x60);
            f32 spd = func_80167ca0(15) * marioGameGetSpeedScale();
            if (curDist <= spd) {
                *(Vec3 *)(fairy + 0x48) = *(Vec3 *)(fairy + 0x60);
                {
                    Vec3 zero1 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x98) = zero1;
                }
                {
                    Vec3 zero2 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x8c) = zero2;
                }
                *(s32 *)(mp + 0x3c) = 70;
            } else {
                f32 ang;
                PSVECSubtract(fairy + 0x60, fairy + 0x48, &tmpVec);
                PSVECNormalize(&tmpVec, &tmpVec);
                PSVECScale(&tmpVec, &tmpVec, spd);
                PSVECAdd(fairy + 0x48, &tmpVec, fairy + 0x48);
                ang = 90.0f - (90.0f * PSVECDistance(fairy + 0x48, fairy + 0x60)) / totalDist;
                if (*(f32 *)(fairy + 0x94) > ang) {
                    *(f32 *)(fairy + 0x94) = ang;
                }
            }
            break;
        }
        case 60: {
            if (*(void **)(mp + 0x368) != NULL && func_8011ea48(fairy) == 0) {
                break;
            }
            fairySetAnim(fairy, lbl_803355d0 + 0x2f);
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
        }
        case 61: {
            f32 baseSpd, dur, spd;
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            baseSpd = func_80167ca0(13);
            dur = ((2.0f * func_80167ca0(8)) / 3.0f) / baseSpd;
            if (*(f32 *)(mp + 0x44) >= dur) {
                spd = func_80167ca0(13);
            } else {
                spd = (*(f32 *)(mp + 0x44) * func_80167ca0(13)) / dur;
            }
            spd = spd * marioGameGetSpeedScale();
            PSVECScale(mp + 0x1370, &tmpVec, func_80167ca0(5));
            PSVECAdd(mp + 0x5c, &tmpVec, &targetPos);
            PSVECAdd(&targetPos, &offVec, &targetPos);
            if (PSVECDistance(fairy + 0x48, &targetPos) <= spd) {
                *(Vec3 *)(fairy + 0x48) = targetPos;
                if (hasFrame_80168378(frmName)) {
                    func_800698ac(frmName);
                }
                *(s32 *)(mp + 0x3c) += 1;
            } else {
                if (strcmp(*(const char **)(mp + 0x1c), lbl_803355d0 + 0x39) == 0) {
                    f32 curDist = PSVECDistance(fairy + 0x48, &targetPos);
                    f32 startDist = PSVECDistance(fairy + 0xb0, &targetPos);
                    if (0.75f * startDist > curDist) {
                        if ((*(u32 *)(mp + 4) & 0x400000U) || ((*(u32 *)(mp + 4) & 0x100U) && *(s32 *)(mp + 0x1c4) == 0)) {
                            marioChgPose(lbl_803355d0 + 0x45);
                        } else {
                            marioChgPose(lbl_803355d0 + 0x3f);
                        }
                        break;
                    }
                }
                PSVECSubtract(&targetPos, fairy + 0x48, &tmpVec);
                PSVECNormalize(&tmpVec, &tmpVec);
                PSVECScale(&tmpVec, &tmpVec, spd);
                PSVECAdd(fairy + 0x48, &tmpVec, fairy + 0x48);
            }
            break;
        }
        case 62: {
            *(Vec3 *)(fairy + 0xb0) = *(Vec3 *)(fairy + 0x48);
            fairySetAnim(fairy, lbl_803355d0 + 0x34);
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        }
        case 63: {
            f32 t = *(f32 *)(mp + 0x44) + marioGameGetSpeedScale();
            *(f32 *)(mp + 0x44) = t;
            if (t >= 11.0f) {
                *(Vec3 *)(fairy + 0x48) = *(Vec3 *)(fairy + 0x60);
                {
                    Vec3 zero1 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x98) = zero1;
                }
                {
                    Vec3 zero2 = { 0.0f, 0.0f, 0.0f };
                    *(Vec3 *)(fairy + 0x8c) = zero2;
                }
                *(s32 *)(mp + 0x3c) = 70;
            } else {
                f32 ratio = t / 11.0f;
                *(f32 *)(fairy + 0x94) = 90.0f * (1.0f - ratio);
                *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xb0) + ratio * (*(f32 *)(fairy + 0x60) - *(f32 *)(fairy + 0xb0));
                *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xb4) + ratio * (*(f32 *)(fairy + 0x64) - *(f32 *)(fairy + 0xb4));
                *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xb8) + ratio * (*(f32 *)(fairy + 0x68) - *(f32 *)(fairy + 0xb8));
            }
            break;
        }
        case 70: {
            if (func_8011ea48(fairy) == 0) {
                break;
            }
        }
        case 71: {
            if (*(void **)(fairy + 0xcc) != NULL) {
                fairyEnterRunMode(fairy, 6);
            } else {
                fairyEnterRunMode(fairy, 2);
            }
            if (*(void **)(mp + 0x3a4) == NULL && *(s32 *)(mp + 0x3ac) == 1) {
                *(s32 *)(mp + 0x3ac) = 0;
            }
            if (*(u32 *)(mp + 4) & 0x400000U) {
                marioChgMot(0x46);
            } else if (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0) {
                if (*(f32 *)(mp + 0x148) > 0.0f) {
                    if (*(s32 *)(mp + 0x3ac) == 4) {
                        *(s32 *)(mp + 0x3ac) = 0;
                    }
                    marioChgMot(1);
                } else {
                    marioChgMot(0);
                }
            } else if ((*(u32 *)(mp + 4) & 0x100U) && *(void **)(mp + 0x3a4) == NULL) {
                func_80113524();
            } else if (*(u32 *)mp & 0x10000U) {
                marioChgMot2(3);
                if (*(void **)(mp + 0x3a4) == NULL && *(s32 *)(mp + 0x3ac) != 4) {
                    marioChgPose(lbl_803355d0 + 0x87);
                }
            } else {
                marioChgMot2(10);
                if (*(void **)(mp + 0x3a4) == NULL && *(s32 *)(mp + 0x3ac) != 4) {
                    marioChgPose(lbl_803355d0 + 0x8c);
                }
            }
            break;
        }
    }

    if (*(u16 *)(mp + 0x2c) == 0x24 && strcmp(*(const char **)(mp + 0x1c), lbl_803355d0 + 0x45) == 0 &&
        marioIsAnimFinished() != 0 && *(s32 *)(mp + 0x1c4) != 0) {
        marioChgPose(lbl_803355d0 + 0x53);
    }
}

#ifdef __cplusplus

extern s32 func_8015166c(void);
extern s32 func_801487b0(void);
extern void iconEntry2D(const char *, s32);
extern void iconSetPos(const char *, f32, f32, f32);
extern void iconFlagOff(const char *, s32);
extern void iconFlagOn(const char *, s32);
extern void marioChgMotCharAbility(void);
void func_8016571c(u8 * mp);

static inline f32 func_8016571c_getW(void) {
    f32 w = 120.0f;
    if (*(u32 *)camGetPtr(0xb) & 0x10000000U) {
        w *= 0.75f;
    }
    return w;
}

typedef struct {
    Vec3 pos;
    void * script;
    u32 unk_10;
    s32 evtId;
} MarioTippiEntry;

typedef struct {
    u8 pad[0x1388];
    MarioTippiEntry entries[10];
} MarioTippiStruct;

static inline void func_8016571c_proj(Vec3 * dst, Vec3 * src, f32 angle) {
    Vec3 dir;
    Vec3 diff;
    Vec3 scaled;
    sincosf(angle, &dir.x, &dir.z);
    dir.y = 0.0f;
    PSVECSubtract(src, dst, &diff);
    PSVECScale(&dir, &scaled, PSVECDotProduct(&dir, &diff));
    PSVECAdd(dst, &scaled, dst);
}

void func_8016571c(u8 * mp) {
    const char * offName = lbl_805ae084;
    const char * winName = lbl_805ae080;
    const char * icon1 = lbl_805ae088;
    const char * icon2 = lbl_805ae08c;
    u8 * fairy;

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0x368) = *(u32 *)(mp + 0xe7c);
        *(f32 *)(mp + 0x148) = 0.0f;
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (*(s32 *)(mp + 0x1c4) == 0 && *(s32 *)(mp + 0x3b0) == 0) {
            *(u32 *)(mp + 0x0) = (*(u32 *)(mp + 0x0) | 0x300U) & ~0x000f0000U;
            *(u32 *)(mp + 0x4) &= ~1U;
        }
        *(s32 *)(mp + 0x3c) = 0;
        *(s32 *)(mp + 0x36c) = 0;
    }

    fairy = (u8 *)fairyItemIdToPtr(0xe2);
    switch (*(u32 *)(mp + 0x3c)) {
    case 0:
        if (marioCheck3d() == 1) {
            *(u32 *)(mp + 0x0) |= 0x10000000U;
            func_8012cf44(0);
            func_80129d8c();
            spsndSFXOn(lbl_80335410 + 0x77);
            *(s32 *)(mp + 0x3c) += 1;
        } else {
            *(s32 *)(mp + 0x3c) = 10;
        }
        break;
    case 1:
        if (func_8005869c(*(void **)(mp + 0x120)) != 0) {
            func_8012cf44(1);
            *(s32 *)(mp + 0x3c) = 10;
            *(u32 *)(mp + 0x0) &= ~0x10000000U;
        }
        break;
    case 10: {
        s32 iw;
        s32 ih;
        f32 sx, sy, sz;
        f32 sVal, cVal;
        f32 dist;
        Vec3 tmp;
        f32 sx2, sy2, sz2;
        u8 * off;

        if ((s32)*(u8 *)(mp + 0x38) == 2) {
            marioChgPose(lbl_80335410 + 0x83);
        } else {
            marioChgPose(lbl_80335410 + 0x3f);
        }
        fairyEnterRunMode(fairy, 1);
        fairySetAnim(fairy, lbl_80335410 + 0x88);
        *(u16 *)(fairy + 0x0) &= ~0x10;
        *(s32 *)(fairy + 0x8) = 7;
        offscreenEntry((void *)offName);
        func_800354d8((void *)offName, 1);
        camGetPtr(*(s32 *)(mp + 0x120));
        iw = (s32)func_8016571c_getW();
        ih = 120;
        marioGetScreenPos(*(Vec3 *)(fairy + 0x48), &sx, &sy, &sz);
        func_80068358((void *)winName, lbl_80335410 + 0x8c, lbl_80335410 + 0x94,
                      (f32)((s32)sx - iw / 2), (f32)((s32)sy - ih), (f32)iw, (f32)ih);
        func_800691c0((void *)winName, (void *)offName);
        func_80069284((void *)winName, (void *)func_80154bf4);
        *(u16 *)func_80068254((void *)winName) |= 0x40;
        off = (u8 *)func_800352cc((void *)offName);
        *(s32 *)(off + 0x40) = 6;
        *(s32 *)(off + 0x44) = 6;
        spsndSFXOn_3D(lbl_80335410 + 0x98, mp + 0x5c);
        sincosf(func_80150688(*(f32 *)(mp + 0x184)), &sVal, &cVal);
        dist = 0.5f * func_801317a0() + 20.0f;
        PSVECScale((Vec3 *)(mp + 0x1364), &tmp, sVal * dist);
        PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(fairy + 0xbc));
        PSVECScale((Vec3 *)(mp + 0x1370), &tmp, 25.0f);
        PSVECAdd((Vec3 *)(fairy + 0xbc), &tmp, (Vec3 *)(fairy + 0xbc));
        PSVECScale((Vec3 *)(mp + 0x137c), &tmp, cVal * dist);
        PSVECAdd((Vec3 *)(fairy + 0xbc), &tmp, (Vec3 *)(fairy + 0xbc));
        marioGetScreenPos(*(Vec3 *)(fairy + 0xbc), &sx2, &sy2, &sz2);
        switch (marioGetGravity()) {
        case 1:
            sy2 += 23.5f;
            break;
        case 2:
            sx2 += 23.5f;
            break;
        case 3:
            sx2 -= 23.5f;
            break;
        default:
            sy2 -= 23.5f;
            break;
        }
        {
        if (sx2 - 0.5f * func_8016571c_getW() < 0.0f ||
            sx2 + 0.5f * func_8016571c_getW() > 604.0f) {
            goto clamp_pos;
        } else {
            f32 c60;
            f32 y;
            y = sy2;
            c60 = 60.0f;
            if (y - c60 < 0.0f || y + c60 > 480.0f) {
                goto clamp_pos;
            }
            goto skip_clamp;
        }
        clamp_pos: {
            u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
            Vec3 diff;
            Vec3 dir;
            sincosf(*(f32 *)(mp + 0x170), &dir.x, &dir.z);
            dir.y = 0.0f;
            PSVECSubtract((Vec3 *)(mp + 0x5c), (Vec3 *)(cam + 0x15c), &diff);
            PSVECScale(&dir, &tmp, PSVECDotProduct(&dir, &diff));
            PSVECAdd((Vec3 *)(cam + 0x15c), &tmp, (Vec3 *)(fairy + 0xbc));
            PSVECScale((Vec3 *)(mp + 0x1370), &tmp, -15.0f);
            PSVECAdd((Vec3 *)(fairy + 0xbc), &tmp, (Vec3 *)(fairy + 0xbc));
        }
        skip_clamp:;
        }
        func_8011f45c(fairy, (Vec3 *)(fairy + 0xbc), 30.0f);
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x3c) += 1;
        break;
    }
    case 11:
        if (((s32 (*)(void *))func_8011f534)(fairy) != 0) {
            *(f32 *)(fairy + 0x48) = *(f32 *)(fairy + 0xbc);
            *(f32 *)(fairy + 0x4c) = *(f32 *)(fairy + 0xc0);
            *(f32 *)(fairy + 0x50) = *(f32 *)(fairy + 0xc4);
        }
        func_8016547c((void *)winName, (Vec3 *)(fairy + 0x48));
        if (func_8006966c((void *)winName) != 0 && ((s32 (*)(void *))func_8011f534)(fairy) != 0) {
            *(s32 *)(mp + 0x3c) = 20;
            *(u16 *)(fairy + 0x0) &= ~0x10;
            fairySetAnim(fairy, lbl_80335410 + 0xab);
            *(u16 *)(fairy + 0x0) |= 0x10;
            {
                f32 ix = 250.0f;
                f32 iy = -180.0f;
                if (*(u32 *)camGetPtr(0xb) & 0x10000000U) {
                    ix *= (4.0f / 3.0f);
                }
                iconEntry2D(icon1, 1);
                iconSetPos(icon1, ix, iy, 0.0f);
            }
            {
                f32 ix = 194.0f;
                f32 iy = -188.0f;
                if (*(u32 *)camGetPtr(0xb) & 0x10000000U) {
                    ix *= (4.0f / 3.0f);
                }
                iconEntry2D(icon2, 9);
                iconSetPos(icon2, ix, iy, 0.0f);
            }
            *(f32 *)(mp + 0x370) = 0.0f;
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335410 + 0xaf);
            } else {
                marioChgPose(lbl_80335410 + 0x44);
            }
        }
        break;
    case 20: {
        u8 * win;
        f32 dx, dy;
        Vec3 pos;

        *(f32 *)(mp + 0x370) += marioGameGetSpeedScale();
        if (*(f32 *)(mp + 0x370) >= 60.0f) {
            *(f32 *)(mp + 0x370) -= 60.0f;
        }
        if (*(f32 *)(mp + 0x370) < 40.0f) {
            iconFlagOff(icon1, 2);
            iconFlagOff(icon2, 2);
        } else {
            iconFlagOn(icon1, 2);
            iconFlagOn(icon2, 2);
        }
        win = (u8 *)func_80068254((void *)winName);
        dx = (f32)(*(s8 *)(mp + 0x316) / 15);
        dy = (f32)(-(*(s8 *)(mp + 0x317)) / 15);
        if (dx + *(f32 *)(win + 0x58) < -304.0f) {
            dx = -304.0f - *(f32 *)(win + 0x58);
        }
        if (dy + *(f32 *)(win + 0x5c) > 240.0f) {
            dy = 240.0f - *(f32 *)(win + 0x5c);
        }
        if (dx + (*(f32 *)(win + 0x58) + *(f32 *)(win + 0x60)) > 304.0f) {
            dx = 304.0f - (*(f32 *)(win + 0x58) + *(f32 *)(win + 0x60));
        }
        if (dy + (*(f32 *)(win + 0x5c) - *(f32 *)(win + 0x64)) < -240.0f) {
            dy = -240.0f - (*(f32 *)(win + 0x5c) - *(f32 *)(win + 0x64));
        }
        *(f32 *)(win + 0x58) += dx;
        *(f32 *)(win + 0x5c) += dy;
        func_801652b0((void *)winName, &pos, -23.5f);
        func_8016571c_proj(&pos, (Vec3 *)(fairy + 0x48), *(f32 *)((u8 *)camGetPtr(5) + 0x180));
        *(f32 *)(fairy + 0x48) = pos.x;
        *(f32 *)(fairy + 0x4c) = pos.y;
        *(f32 *)(fairy + 0x50) = pos.z;
        if (func_8015161c() != 0) {
            *(s32 *)(mp + 0x3c) = 30;
            *(u32 *)(mp + 0x0) = (*(u32 *)(mp + 0x0) | 0x300U) & ~0x000f0000U;
            *(u32 *)(mp + 0x4) &= ~1U;
            *(s32 *)(fairy + 0x8) = 5;
            *(u16 *)func_80068254((void *)winName) &= ~0x40;
            iconDelete(icon1);
            iconDelete(icon2);
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335410 + 0xb4);
            } else {
                marioChgPose(lbl_80335410 + 0xb9);
            }
            func_80166618(fairy);
        } else if (*(s8 *)(mp + 0x38) == 0 && func_801487b0() != 0) {
            *(u32 *)(mp + 0xc) |= 0x00800000U;
            *(s32 *)(mp + 0x3c) = 40;
            iconDelete(icon1);
            iconDelete(icon2);
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335410 + 0xbe);
            } else {
                marioChgPose(lbl_80335410 + 0xc3);
            }
        } else if (func_8015166c() != 0 || *(s32 *)(mp + 0x36c) != 0) {
            *(s32 *)(mp + 0x3c) = 40;
            iconDelete(icon1);
            iconDelete(icon2);
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80335410 + 0xbe);
            } else {
                marioChgPose(lbl_80335410 + 0xc3);
            }
        }
        break;
    }
    case 30:
        func_80069334((void *)winName, lbl_80335410 + 0xc8);
        spsndSFXOn_3D(lbl_80335410 + 0xcc, fairy + 0x48);
        *(s32 *)(mp + 0x3c) += 1;
        break;
    case 31: {
        u8 * win;
        s32 i;
        MarioTippiStruct * ms;
        if (func_8006958c((void *)winName) == 0) {
            break;
        }
        camGetPtr(*(s32 *)(mp + 0x120));
        win = (u8 *)func_80068254((void *)winName);
        ms = (MarioTippiStruct *)mp;
        for (i = 0; i < 10; i++) {
            if (ms->entries[i].script != 0 && evtCheckID(ms->entries[i].evtId) == 0) {
                f32 ex, ey, ez;
                marioGetScreenPos(ms->entries[i].pos, &ex, &ey, &ez);
                ex -= 304.0f;
                ey = 240.0f - ey;
                if (!(ex < *(f32 *)(win + 0x58)) &&
                    !(ey > *(f32 *)(win + 0x5c)) &&
                    !(ex > *(f32 *)(win + 0x58) + func_8016571c_getW()) &&
                    !(ey < *(f32 *)(win + 0x5c) - 120.0f)) {
                    u8 * evt = (u8 *)evtEntry((s32 *)ms->entries[i].script, 0, 0);
                    Vec3 epos;
                    ms->entries[i].evtId = *(s32 *)(evt + 0x158);
                    func_801652b0((void *)winName, &epos, 0.0f);
                    func_8016571c_proj(&epos, &ms->entries[i].pos, *(f32 *)((u8 *)camGetPtr(5) + 0x180));
                    *(s32 *)(evt + 0x98) = (s32)(1024.0f * epos.x) - 240000000;
                    *(s32 *)(evt + 0x9c) = (s32)(1024.0f * epos.y) - 240000000;
                    *(s32 *)(evt + 0xa0) = (s32)(1024.0f * epos.z) - 240000000;
                    *(u32 *)(evt + 0xa4) = ms->entries[i].unk_10;
                    break;
                }
            }
        }
        *(s32 *)(mp + 0x3c) = 40;
    }
    case 40:
        func_800698ac((void *)winName);
        func_800353c4((void *)offName);
        *(u16 *)(fairy + 0x0) &= ~0x10;
        fairyEnterRunMode(fairy, 2);
        *(s32 *)(fairy + 0x8) = 5;
        *(s32 *)(mp + 0x3c) += 1;
    case 41: {
        icon2 = *(const char **)(mp + 0x1c);
        if ((strcmp(icon2, lbl_80335410 + 0xc3) == 0 || strcmp(icon2, lbl_80335410 + 0xbe) == 0) &&
            marioIsAnimFinished() == 0) {
            break;
        }
        *(u32 *)(mp + 0x0) &= ~0x00000300U;
        if (*(u32 *)(mp + 0xc) & 0x00100000U) {
            *(u32 *)(mp + 0xc) &= ~0x00100000U;
            marioChgMot(0x47);
            *(u32 *)(mp + 0x0) |= 0x10000000U;
        } else if (*(u32 *)(mp + 0xc) & 0x00200000U) {
            *(u32 *)(mp + 0xc) &= ~0x00200000U;
            marioChgMot(0x48);
            *(u32 *)(mp + 0x0) |= 0x10000000U;
        } else if (*(u32 *)(mp + 0xc) & 0x00800000U) {
            *(u32 *)(mp + 0xc) &= ~0x00800000U;
            marioChgMotCharAbility();
        } else if (*(u32 *)(mp + 0x4) & 0x00400000U) {
            marioChgMot(0x46);
        } else if (*(u16 *)(mp + 0x2e) == 0x45) {
            func_80113524();
        } else {
            marioChgMot(0);
        }
        break;
    }
    }
}


extern void func_80145174(void *);
extern void func_8013ec0c(void *);
extern void func_8013e600(void *);
extern s32 func_80121e18(void *);
extern s32 spmarioGetSystemLevel(void);
extern s32 lbl_80427948[];

s32 func_8015a2f4(u8 *entry, s32 unused, s32 mode) {
    u8 *work;
    u8 *mp = (u8 *)marioGetPtr();
    (void)unused;
    work = *(u8 **)(entry + 0xc);

    if (mode == 1) {
        f32 yOff;
        s32 ringCount;
        f32 stepAng;
        f32 curAng;
        f32 radius;
        s32 ringIdx;
        s32 i;
        u8 *clone;
        const char *poseName;
        s8 ch;

        switch (*(s8 *)(mp + 0x38)) {
        case 0:
        case 3:
            yOff = 10.0f;
            break;
        case 1:
        case 2:
            yOff = 12.5f;
            break;
        }
        *(f32 *)(work + 0x10) = 0.0f;
        memset(work + 0x18, 0, 4);
        ringCount = 8;
        if (*(s32 *)(work + 0x14) < 8) {
            ringCount = *(s32 *)(work + 0x14);
        }
        stepAng = 360.0f / (f32)ringCount;
        curAng = 90.0f;
        radius = 40.0f;
        ringIdx = 0;
        clone = work + 0x18;
        for (i = 0; i < *(s32 *)(work + 0x14); i++, clone += 0xb8) {
            f32 s, c;
            Vec3 posArg;
            Vec3 dirArg;
            Vec3 hitPos;
            f32 dist;

            *(u32 *)clone = 1;
            sincosf(curAng, &s, &c);
            {
                Vec3 v1 = {0};
                v1.x = s * radius;
                v1.z = c * radius;
                *(Vec3 *)(clone + 0x20) = v1;
            }
            {
                Vec3 v2 = {0};
                v2.x = s * 20.0f;
                v2.z = c * 20.0f;
                *(Vec3 *)(clone + 0x2c) = v2;
            }
            {
                Vec3 v3;
                v3.x = *(f32 *)(mp + 0x5c);
                v3.y = *(f32 *)(mp + 0x60);
                v3.z = *(f32 *)(mp + 0x64);
                posArg = v3;
            }
            {
                Vec3 v4 = {0};
                v4.x = s;
                v4.z = c;
                dirArg = v4;
            }
            dist = radius;
            if (func_80133000(&posArg, &dirArg, &hitPos, 0, &dist) != 0) {
                f32 d = dist - 10.0f;
                s *= d;
                c *= d;
            } else {
                s *= radius;
                c *= radius;
            }
            {
                f32 px = *(f32 *)(mp + 0x5c) + s;
                f32 py;
                f32 pz;
                *(f32 *)(clone + 0x14) = px;
                py = *(f32 *)(mp + 0x60);
                *(f32 *)(clone + 0x18) = py;
                pz = *(f32 *)(mp + 0x64) + c;
                *(f32 *)(clone + 0x1c) = pz;
                *(f32 *)(clone + 0x44) = px;
                *(f32 *)(clone + 0x48) = py;
                *(f32 *)(clone + 0x4c) = pz;
                *(f32 *)(clone + 0x38) = px;
                *(f32 *)(clone + 0x3c) = py;
                *(f32 *)(clone + 0x40) = pz;
                *(u32 *)(clone + 0x50) = 0;
                *(u32 *)(clone + 0x54) = 0;
                *(f32 *)(clone + 0x64) = *(f32 *)(mp + 0x184);
                func_800c7944(0, px, py + yOff, pz, 1.0f);
            }
            curAng = reviseAngle(curAng + stepAng);
            ringIdx++;
            if (ringIdx >= ringCount && i < *(s32 *)(work + 0x14) - 1) {
                ringCount += 4;
                ringIdx = 0;
                if (*(s32 *)(work + 0x14) - i - 1 < ringCount) {
                    stepAng = 360.0f / (f32)(*(s32 *)(work + 0x14) - i - 1);
                } else {
                    stepAng = 360.0f / (f32)ringCount;
                }
                radius += 20.0f;
            }
        }
        ch = *(s8 *)(mp + 0x38);
        switch (ch) {
        case 0:
            poseName = lbl_80334e48 + 0x69;
            break;
        case 1:
            poseName = lbl_80334e48 + 0x75;
            break;
        case 2:
            poseName = lbl_80334e48 + 0x81;
            break;
        case 3:
            poseName = lbl_80334e48 + 0x8d;
            break;
        }
        *(s32 *)(work + 0) = ch;
        *(void **)(work + 0xc) = func_801590d4(ch);
        *(s32 *)(work + 8) = animPoseEntry(poseName, 0);
        *(void **)(work + 4) = func_80152a44(*(s32 *)(work + 0x14), *(void **)(work + 0xc), (void *)func_8015948c, (void *)func_8015980c, (void *)func_801599f8);
        spsndSFXOn_3D(lbl_80334e48 + 0x147, mp + 0x5c);
        *(u32 *)(mp + 0x10) |= 0x4000U;
    } else if (mode == 2) {
        f32 yOff = 0.0f;
        u8 *clone;
        s32 i;
        switch (*(s8 *)(mp + 0x38)) {
        case 0:
        case 3:
            yOff = 10.0f;
            break;
        case 1:
        case 2:
            yOff = 12.5f;
            break;
        }
        clone = work + 0x18;
        for (i = 0; i < *(s32 *)(work + 0x14); i++, clone += 0xb8) {
            if (!(*(u32 *)clone & 1U)) {
                *(u32 *)clone = 1;
                PSVECAdd(mp + 0x5c, clone + 0x20, clone + 0x14);
                *(Vec3 *)(clone + 0x44) = *(Vec3 *)(clone + 0x14);
                *(Vec3 *)(clone + 0x38) = *(Vec3 *)(clone + 0x14);
                *(f32 *)(clone + 0x64) = *(f32 *)(mp + 0x184);
                marioClearJumpPara(clone + 0x70);
                func_800c7944(0, *(f32 *)(clone + 0x14), *(f32 *)(clone + 0x18) + yOff, *(f32 *)(clone + 0x1c), 1.0f);
            }
        }
        spsndSFXOn_3D(lbl_80334e48 + 0x147, mp + 0x5c);
    }

    if (spmarioGetSystemLevel() != 0) {
        return 0;
    }

    func_80159a14(work);
    func_80159c44(work);
    func_8015a1e8(work);
    func_80145174(work);
    func_80159da4(work);
    func_8013ec0c(work);
    func_8013e600(work);
    func_8015a0f8(work);

    {
        s32 keyOff;
        if (marioKeyOffChk() || marioCtrlOffChk()) {
            keyOff = 1;
        } else {
            keyOff = 0;
        }
        s32 activeCount = 0;
        u8 *clone = work + 0x18;
        s32 i;
        for (i = 0; i < *(s32 *)(work + 0x14); i++, clone += 0xb8) {
            if (*(u32 *)clone & 1U) {
                if ((*(u32 *)clone & 0x180U) && !keyOff) {
                    *(u32 *)clone &= ~0x180U;
                }
                if (seqGetSeq() == 2 && !keyOff) {
                    f32 sx, sy, sz;
                    marioGetScreenPos(*(Vec3 *)(clone + 0x14), &sx, &sy, &sz);
                    if (sx < -912.0f || sx > 1520.0f || sy < -720.0f || sy > 1200.0f) {
                        *(u32 *)clone &= ~5U;
                        continue;
                    }
                }
                activeCount++;
                if (!(*(u32 *)clone & 4U) && *(void **)(clone + 0x50) != NULL) {
                    if (func_80121e18(*(void **)(clone + 0x50)) == 2) {
                        *(u32 *)clone &= ~5U;
                        *(u32 *)clone &= ~0x40U;
                        continue;
                    }
                    if (hitGetAttr(*(void **)(clone + 0x50)) & 0x04000000U) {
                        *(u32 *)clone |= 0x40U;
                        *(u32 *)clone &= ~0x30U;
                    }
                }
                if (*(u32 *)clone & 0x10000U) {
                    *(u32 *)clone &= ~0x10000U;
                    *(s32 *)(clone + 8) = lbl_80427948[*(s32 *)(clone + 4)];
                    *(s32 *)(clone + 0xc) = *(s32 *)(clone + 8);
                    *(s32 *)(clone + 0x10) = lbl_80427948[*(s32 *)(clone + 4) + 1];
                }
                *(s32 *)(clone + 8) += 1;
                if (*(s32 *)(clone + 8) >= *(s32 *)(clone + 0x10)) {
                    *(s32 *)(clone + 8) = *(s32 *)(clone + 0xc);
                }
            }
        }
        if (activeCount == 0) {
            if (*(void **)(work + 0xc) != NULL) {
                __memFree(1, *(void **)(work + 0xc));
                *(void **)(work + 0xc) = NULL;
            }
            animPoseRelease(*(s32 *)(work + 8));
            func_80152fec(*(void **)(work + 4));
            *(u32 *)(mp + 0x10) &= ~0x4000U;
            return 1;
        }
    }
    return 0;
}


extern void * func_800987a4(s32 type, f32 x, f32 y, f32 z, f32 scale);
extern void func_80098988(void * eff, s32 is3d, s32 grav, f32 angle);
extern f32 func_801c3a84(void * part);
extern f32 func_801c3a74(void * part);
extern void func_801c0284(void * npc, u16 partId, s32 atkType, s32 * out1, u32 * outFlags);
extern void func_801c65e8(void * mp, void * part, s32 atkType, s32 dmg, u32 flags, s32 unk);
extern void func_801cab2c(s32 a, Vec3 * pos, f32 radius);
extern void func_801d1074(void);
extern void func_80141bf8(void * bomb);
extern s32 lbl_80427af8[];

static inline s32 bombCanDetonate(u8 * mp) {
    u16 mot;
    if (!marioChkKey() || !marioCtrlOnChk() || (*(u32 *)mp & 0x10U)) {
        return 0;
    }
    mot = *(u16 *)(mp + 0x2c);
    switch (mot) {
        case 0x14: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x19: case 0x1a: case 0x1b:
        case 0x1f: case 0x20: case 0x21: case 0x22:
        case 0x44: case 0x47: case 0x49:
            return 0;
    }
    if (mot >= 0x23 && mot <= 0x43) {
        return 0;
    }
    return 1;
}

static inline s32 bombCheckHitRange(Vec3 * bombCenter, Vec3 * partPos, f32 partH, f32 partW, s16 is3d, f32 rad, f32 camAng) {
    f32 dist;
    f32 dx, dz;
    f32 s, c;
    if (is3d == 0) {
        sincosf(reviseAngle(90.0f + camAng), &s, &c);
        dx = s * __fabsf(bombCenter->x - partPos->x);
        dz = c * __fabsf(bombCenter->z - partPos->z);
        dist = (f32)sqrt(dx * dx + dz * dz);
    } else {
        dx = bombCenter->x - partPos->x;
        dz = bombCenter->z - partPos->z;
        dist = (f32)sqrt(dx * dx + dz * dz);
    }
    if (dist < 0.5f * partW + rad && __fabsf(bombCenter->y - partPos->y) < 0.5f * partH + rad) {
        return 1;
    }
    return 0;
}

s32 func_801624b8(u8 * bomb) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * fairy;
    u16 flags;
    s32 isMini;
    Vec3 pos;
    Vec3 scaled;
    Vec3 bombCenter;
    Vec3 partPos;
    Vec3 targetPos;
    Vec3 curDot;
    Vec3 tgtDot;
    Vec3 delta;
    s32 hitOut1;
    u32 hitOutFlags;
    f32 sx, sy, sz;

    *(s16 *)(bomb + 2) = (s16)marioCheck3d();
    fairy = (u8 *)fairyItemIdToPtr(0xde);
    flags = *(u16 *)bomb;
    *(void **)(bomb + 0x30) = NULL;
    isMini = (flags & 0x800U) ? 1 : 0;

    if (!(flags & 0x4010U) && *(s32 *)(bomb + 0x14) < 0x14) {
        func_801620f8(bomb);
        pos.x = *(f32 *)(bomb + 0x34);
        pos.y = *(f32 *)(bomb + 0x38);
        pos.z = *(f32 *)(bomb + 0x3c);
        {
            void * hit = ((void *(*)(Vec3 *, f32, f32, f32, f32, s32, s32, s32))func_801416a8)(
                &pos, *(f32 *)(bomb + 0x20), *(f32 *)(bomb + 0x24),
                *(f32 *)(bomb + 0x40) * marioGameGetSpeedScale(), *(f32 *)(bomb + 0x44),
                *(s16 *)(bomb + 2), isMini, 1);
            *(f32 *)(bomb + 0x34) = pos.x;
            *(f32 *)(bomb + 0x38) = pos.y;
            *(f32 *)(bomb + 0x3c) = pos.z;
            if (hit != NULL) {
                *(f32 *)(bomb + 0x40) = 0.0f;
            }
        }
        if (!(*(u16 *)bomb & 3U)) {
            pos.x = *(f32 *)(bomb + 0x34);
            pos.y = *(f32 *)(bomb + 0x38);
            pos.z = *(f32 *)(bomb + 0x3c);
            *(void **)(bomb + 0x30) = func_80140fa8(&pos,
                *(f32 *)(bomb + 0x20), *(f32 *)(bomb + 0x24), 5.0f,
                *(s16 *)(bomb + 2), isMini);
            if (*(void **)(bomb + 0x30) != NULL) {
                *(u16 *)bomb &= ~3U;
                if (hitGetAttr(*(void **)(bomb + 0x30)) & 0x2000U) {
                    if (*(u32 *)(bomb + 0x10) != 0xFFFFFFFFU) {
                        spsndSFXOff(*(s32 *)(bomb + 0x10));
                        *(s32 *)(bomb + 0x10) = -1;
                    }
                    if (!(*(u16 *)bomb & 0x80U)) {
                        *(u16 *)bomb |= 0x20U;
                        *(s32 *)(bomb + 0x14) = 0x1e;
                    } else {
                        animPoseRelease(*(s32 *)(bomb + 0xc));
                        *(s32 *)(bomb + 0xc) = -1;
                        return 1;
                    }
                } else {
                    *(f32 *)(bomb + 0x34) = pos.x;
                    *(f32 *)(bomb + 0x38) = pos.y;
                    *(f32 *)(bomb + 0x3c) = pos.z;
                }
            } else {
                if (!(*(u16 *)bomb & 4U)) {
                    f32 v1 = -0.05f;
                    f32 v2 = -0.3f;
                    f32 v5 = -10.0f;
                    if (*(u16 *)bomb & 0x800U) {
                        v1 *= 0.47f;
                        v2 *= 0.47f;
                        v5 *= 0.47f;
                    }
                    func_80144e44(bomb + 0x4c, v1, v2, 0.0f, 0.0f, v5);
                    *(u16 *)bomb |= 2U;
                }
            }
        }
        func_80162328(bomb);
        if (!(*(u16 *)bomb & 0x1000U) && !(*(u16 *)bomb & 0x80U)
            && *(s32 *)(bomb + 0x14) >= 0xa && *(s32 *)(bomb + 0x14) < 0x14
            && (func_8015161c() || (*(u16 *)bomb & 0x8000U))) {
            if (bombCanDetonate(mp)) {
                *(s32 *)(bomb + 0x14) = 0x14;
                *(u16 *)bomb &= ~0x8000U;
            }
        }
    } else if ((flags & 0x4000U) && *(s32 *)(bomb + 0x14) < 0x14
        && marioChkKey() && marioCtrlOnChk() && !(*(u16 *)bomb & 0x40U)) {
        s32 hasMove = 0;
        f32 moveAngle;
        f32 moveSpeed;
        if (*(s16 *)(bomb + 2) == 0) {
            if (*(f32 *)(bomb + 0x90)) {
                moveAngle = angleABf(0.0f, 0.0f, *(f32 *)(bomb + 0x90), 0.0f);
                moveSpeed = __fabsf(*(f32 *)(bomb + 0x9c) * *(f32 *)(bomb + 0x90));
                hasMove = 1;
            }
        } else {
            if (*(f32 *)(bomb + 0x90) || *(f32 *)(bomb + 0x98)) {
                moveAngle = angleABf(0.0f, 0.0f, *(f32 *)(bomb + 0x90), *(f32 *)(bomb + 0x98));
                moveSpeed = *(f32 *)(bomb + 0x9c) * (f32)sqrt(*(f32 *)(bomb + 0x90) * *(f32 *)(bomb + 0x90) + *(f32 *)(bomb + 0x98) * *(f32 *)(bomb + 0x98));
                hasMove = 1;
            }
        }
        if (hasMove) {
            pos.x = *(f32 *)(bomb + 0x34);
            pos.y = *(f32 *)(bomb + 0x38);
            pos.z = *(f32 *)(bomb + 0x3c);
            ((void *(*)(Vec3 *, f32, f32, f32, f32, s32, s32, s32))func_801416a8)(
                &pos, *(f32 *)(bomb + 0x20), *(f32 *)(bomb + 0x24),
                moveSpeed * marioGameGetSpeedScale(), moveAngle,
                *(s16 *)(bomb + 2), isMini, 1);
            *(f32 *)(bomb + 0x34) = pos.x;
            *(f32 *)(bomb + 0x38) = pos.y;
            *(f32 *)(bomb + 0x3c) = pos.z;
        }
        if (*(f32 *)(bomb + 0x94) < 0.0f) {
            pos.x = *(f32 *)(bomb + 0x34);
            pos.y = *(f32 *)(bomb + 0x38);
            pos.z = *(f32 *)(bomb + 0x3c);
            *(void **)(bomb + 0x30) = func_80140fa8(&pos,
                *(f32 *)(bomb + 0x20), *(f32 *)(bomb + 0x24),
                *(f32 *)(bomb + 0x9c) * *(f32 *)(bomb + 0x94),
                *(s16 *)(bomb + 2), isMini);
            if (*(void **)(bomb + 0x30) != NULL) {
                if (hitGetAttr(*(void **)(bomb + 0x30)) & 0x2000U) {
                    if (*(u32 *)(bomb + 0x10) != 0xFFFFFFFFU) {
                        spsndSFXOff(*(s32 *)(bomb + 0x10));
                        *(s32 *)(bomb + 0x10) = -1;
                    }
                    if (!(*(u16 *)bomb & 0x80U)) {
                        *(u16 *)bomb |= 0x20U;
                        *(s32 *)(bomb + 0x14) = 0x1e;
                    } else {
                        animPoseRelease(*(s32 *)(bomb + 0xc));
                        *(s32 *)(bomb + 0xc) = -1;
                        return 1;
                    }
                } else {
                    *(f32 *)(bomb + 0x34) = pos.x;
                    *(f32 *)(bomb + 0x38) = pos.y;
                    *(f32 *)(bomb + 0x3c) = pos.z;
                }
            }
        } else {
            *(void **)(bomb + 0x30) = NULL;
        }
        {
            s32 moveY;
            void * ceilHit = func_80162328(bomb);
            if (*(f32 *)(bomb + 0x94) > 0.0f) {
                if (ceilHit == NULL) {
                    moveY = 1;
                }
            } else {
                if (*(void **)(bomb + 0x30) == NULL) {
                    moveY = 1;
                }
            }
            if (moveY) {
                *(f32 *)(bomb + 0x38) += *(f32 *)(bomb + 0x94) * (*(f32 *)(bomb + 0x9c) * marioGameGetSpeedScale());
            }
        }
        if (!(*(u16 *)bomb & 0x1000U) && !(*(u16 *)bomb & 0x80U)
            && *(s32 *)(bomb + 0x14) >= 0xa && *(s32 *)(bomb + 0x14) < 0x14
            && func_8015161c()) {
            if (bombCanDetonate(mp)) {
                *(s32 *)(bomb + 0x14) = 0x14;
            }
        }
    }

    *(u16 *)bomb &= ~0x3000U;
    if ((!marioChkKey() || !marioCtrlOnChk()) && !(*(u16 *)bomb & 0x40U)) {
        func_80043b90(*(s32 *)(bomb + 0xc));
        return 0;
    }
    func_80043ca4(*(s32 *)(bomb + 0xc));

    switch (*(s32 *)(bomb + 0x14)) {
        case 0:
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            if (animPoseGetLoopTimes(*(s32 *)(bomb + 0xc)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(bomb + 0xc), lbl_80335410 + 0x10, 1);
            animPoseSetLocalTimeRate(*(s32 *)(bomb + 0xc), 0.33333334f);
            *(s32 *)(bomb + 0x10) = spsndSFXOn_3D(lbl_80335410 + 0x15, bomb + 0x34);
            *(s32 *)(bomb + 0x14) = 0xa;
            break;

        case 0xa:
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            if (*(u32 *)(bomb + 0x10) != 0xFFFFFFFFU) {
                spsndSetSfxPlayerPos(*(s32 *)(bomb + 0x10), bomb + 0x34);
            }
            if (animPoseGetLoopTimes(*(s32 *)(bomb + 0xc)) < 1.0f) {
                break;
            }
            *(s32 *)(bomb + 0x14) = 0x14;
            break;

        case 0x14:
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            animPoseSetLocalTimeRate(*(s32 *)(bomb + 0xc), 1.0f);
            animPoseSetAnim(*(s32 *)(bomb + 0xc), lbl_80335410 + 0x26, 1);
            *(u16 *)bomb &= 0x3fffU;
            *(s32 *)(bomb + 0x14) += 1;
            break;

        case 0x15:
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            if (animPoseGetLoopTimes(*(s32 *)(bomb + 0xc)) < 1.0f) {
                break;
            }
            {
                void * eff;
                u8 * evt;
                f32 effScale;
                PSVECScale((Vec3 *)(mp + 0x1370), &scaled, 0.5f * *(f32 *)(bomb + 0x24));
                PSVECAdd((Vec3 *)(bomb + 0x34), &scaled, &bombCenter);
                effScale = 1.0f;
                if (*(u16 *)bomb & 0x800U) {
                    effScale = 0.4f;
                }
                eff = func_800987a4(2, *(f32 *)(bomb + 0x34), *(f32 *)(bomb + 0x38), *(f32 *)(bomb + 0x3c), effScale);
                func_80098988(eff, *(s16 *)(bomb + 2), marioGetGravity(), *(f32 *)(mp + 0x170));
                evt = (u8 *)evtEntryType(lbl_80427af8, 0, 0, 0);
                *(s32 *)(evt + 0x98) = 5;
                *(u32 *)(evt + 0x9c) = 0xf1b1ec00U;
                *(s32 *)(evt + 0xa0) = 0x258;
                spsndSFXOn_3D(lbl_80335410 + 0x2b, bomb + 0x34);
                spsndSFXOff(*(s32 *)(bomb + 0x10));
                *(s32 *)(bomb + 0x10) = -1;
                if (!(*(u16 *)bomb & 0x40U)) {
                    if (!(*(u16 *)bomb & 0x800U) && *(u16 *)(mp + 0x2c) != 0x23) {
                        s32 i;
                        u8 * npc = npcGetEntries();
                        s32 maxNpcs = npcGetMaxEntries();
                        s32 bomb3d = (*(s16 *)(bomb + 2) != 0) ? 1 : 0;
                        for (i = 0; i < maxNpcs; i++, npc += 0x748) {
                            s32 npc3d = *(s32 *)(npc + 0x2ec);
                            u32 npcFlag;
                            s32 bestOrder;
                            u8 * bestPart;
                            u8 * part;
                            u32 dmgFlags;
                            if (*(u32 *)(npc + 8) & 0x80000U) {
                                npc3d = (marioCheck3d() != 0) ? 1 : 0;
                            }
                            npcFlag = *(u32 *)(npc + 8);
                            bestOrder = -1;
                            bestPart = NULL;
                            dmgFlags = 0;
                            if (!(npcFlag & 1U)) {
                                continue;
                            }
                            if (strncmp((const char *)((u8 *)gp + 0x44), lbl_80335410 + 0x3c, 2) == 0 && (npcFlag & 0x400000U)) {
                                continue;
                            }
                            if (*(s32 *)(mp + 0x1550) != marioGetPaneForPos(npc + 0x2a0)
                                && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                                continue;
                            }
                            for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                                u32 partFlag;
                                f32 partH, partW;
                                s32 inRange;
                                if (*(s32 *)(part + 4) <= bestOrder) {
                                    continue;
                                }
                                partFlag = *(u32 *)(part + 0x2c);
                                if (partFlag & 1U) {
                                    continue;
                                }
                                if (bomb3d == 0 && (partFlag & 2U)) {
                                    continue;
                                }
                                if (bomb3d == 1 && (partFlag & 4U)) {
                                    continue;
                                }
                                if (*(u32 *)(npc + 0xc) & 0x10000U) {
                                    if (!(partFlag & 8U)) {
                                        if (npc3d != bomb3d) {
                                            continue;
                                        }
                                    } else {
                                        npc3d = bomb3d;
                                    }
                                } else {
                                    if (!(*(u32 *)(npc + 8) & 0x80000U) && npc3d != bomb3d) {
                                        continue;
                                    }
                                }
                                func_801b4fcc(part, &partPos);
                                partH = func_801c3a84(part);
                                partW = func_801c3a74(part);
                                inRange = bombCheckHitRange(&bombCenter, &partPos, partH, partW, *(s16 *)(bomb + 2), *(f32 *)(bomb + 0x2c), *(f32 *)(mp + 0x170));
                                if (inRange) {
                                    func_801c0284(npc, *(u16 *)part, 0x11, &hitOut1, &hitOutFlags);
                                    if (!(hitOutFlags & 4U)) {
                                        bestPart = part;
                                        bestOrder = *(s32 *)(part + 4);
                                    }
                                }
                            }
                            if (bestPart != NULL) {
                                s32 dmg;
                                if (*(u32 *)(bestPart + 0x30) & 0x10U) {
                                    dmgFlags |= 8U;
                                }
                                dmg = marioCalcDamageToEnemy(0x13, *(s32 *)(npc + 0x4a0));
                                func_801c65e8(mp, bestPart, 0x11, dmg, dmgFlags, 0);
                            }
                        }
                        func_801cab2c(0, &bombCenter, *(f32 *)(bomb + 0x28));
                    }
                    func_801d1074();
                    func_80141bf8(bomb);
                }
                if (*(void **)(mp + 0x3a4) == bomb) {
                    *(void **)(mp + 0x3a4) = NULL;
                    *(s32 *)(mp + 0x3ac) = 0;
                    func_801299f8();
                }
                *(u16 *)bomb |= 0x2020U;
                if (!(*(u16 *)bomb & 0x80U)) {
                    *(s32 *)(bomb + 0x14) = 0x1e;
                } else {
                    animPoseRelease(*(s32 *)(bomb + 0xc));
                    *(s32 *)(bomb + 0xc) = -1;
                    return 1;
                }
            }
            break;

        case 0x1e:
            PSVECScale((Vec3 *)(mp + 0x1370), &scaled, 3000.0f);
            PSVECAdd((Vec3 *)(fairy + 0x60), &scaled, (Vec3 *)(bomb + 0x34));
            *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
            *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
            *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            *(f32 *)(bomb + 0x18) = 15.0f;
            *(s32 *)(bomb + 0x14) += 1;
            /* fallthrough */
        case 0x1f:
            *(f32 *)(bomb + 0x18) -= marioGameGetSpeedScale();
            if (*(f32 *)(bomb + 0x18) > 0.0f) {
                break;
            }
            *(s32 *)(bomb + 0x14) = 0x28;
            break;

        case 0x28:
            if (!(*(u32 *)mp & 0x02000000U)) {
                *(u16 *)bomb &= ~0x800U;
            }
            PSVECScale((Vec3 *)(mp + 0x1370), &scaled, 300.0f);
            PSVECAdd((Vec3 *)(fairy + 0x60), &scaled, (Vec3 *)(fairy + 0x48));
            *(f32 *)(bomb + 0x34) = *(f32 *)(fairy + 0x48);
            *(f32 *)(bomb + 0x38) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(bomb + 0x3c) = *(f32 *)(fairy + 0x50);
            {
                f32 v2 = -0.15f;
                f32 v5 = -10.0f;
                if (*(u16 *)bomb & 0x800U) {
                    v2 *= 0.47f;
                    v5 *= 0.47f;
                }
                func_80144e44(bomb + 0x4c, 0.0f, v2, 0.0f, 0.0f, v5);
            }
            PSVECSubtract((Vec3 *)(fairy + 0x60), (Vec3 *)(mp + 0x5c), (Vec3 *)(bomb + 0xa0));
            *(f32 *)(bomb + 0xac) = *(f32 *)(mp + 0x1364);
            *(f32 *)(bomb + 0xb0) = *(f32 *)(mp + 0x1368);
            *(f32 *)(bomb + 0xb4) = *(f32 *)(mp + 0x136c);
            *(f32 *)(bomb + 0xb8) = *(f32 *)(mp + 0x1370);
            *(f32 *)(bomb + 0xbc) = *(f32 *)(mp + 0x1374);
            *(f32 *)(bomb + 0xc0) = *(f32 *)(mp + 0x1378);
            *(f32 *)(bomb + 0xc4) = *(f32 *)(mp + 0x137c);
            *(f32 *)(bomb + 0xc8) = *(f32 *)(mp + 0x1380);
            *(f32 *)(bomb + 0xcc) = *(f32 *)(mp + 0x1384);
            *(u16 *)fairy &= ~2U;
            *(u16 *)bomb |= 0x400U;
            fairySetAnim(fairy, lbl_80335410 + 0x3f);
            *(s32 *)(bomb + 0x14) += 1;
            break;

        case 0x29:
            func_801442b4(bomb + 0x4c);
            PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(bomb + 0xa0), &targetPos);
            curDot.x = PSVECDotProduct((Vec3 *)(bomb + 0xac), (Vec3 *)(fairy + 0x48));
            curDot.y = PSVECDotProduct((Vec3 *)(bomb + 0xb8), (Vec3 *)(fairy + 0x48));
            curDot.z = PSVECDotProduct((Vec3 *)(bomb + 0xc4), (Vec3 *)(fairy + 0x48));
            tgtDot.x = PSVECDotProduct((Vec3 *)(bomb + 0xac), &targetPos);
            tgtDot.y = PSVECDotProduct((Vec3 *)(bomb + 0xb8), &targetPos);
            tgtDot.z = PSVECDotProduct((Vec3 *)(bomb + 0xc4), &targetPos);
            if (curDot.y - tgtDot.y <= __fabsf(*(f32 *)(bomb + 0x54))) {
                *(f32 *)(fairy + 0x48) = targetPos.x;
                *(f32 *)(fairy + 0x4c) = targetPos.y;
                *(f32 *)(fairy + 0x50) = targetPos.z;
                fairySetAnim(fairy, lbl_80335410 + 0x44);
                *(s32 *)(bomb + 0x14) += 1;
            } else {
                PSVECScale((Vec3 *)(bomb + 0xac), &delta, tgtDot.x - curDot.x);
                PSVECAdd((Vec3 *)(fairy + 0x48), &delta, (Vec3 *)(fairy + 0x48));
                PSVECScale((Vec3 *)(bomb + 0xc4), &delta, tgtDot.z - curDot.z);
                PSVECAdd((Vec3 *)(fairy + 0x48), &delta, (Vec3 *)(fairy + 0x48));
                PSVECScale((Vec3 *)(bomb + 0xb8), &delta, *(f32 *)(bomb + 0x54));
                PSVECAdd((Vec3 *)(fairy + 0x48), &delta, (Vec3 *)(fairy + 0x48));
            }
            *(f32 *)(bomb + 0x34) = *(f32 *)(fairy + 0x48);
            *(f32 *)(bomb + 0x38) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(bomb + 0x3c) = *(f32 *)(fairy + 0x50);
            break;

        case 0x2a:
            PSVECAdd((Vec3 *)(mp + 0x5c), (Vec3 *)(bomb + 0xa0), (Vec3 *)(fairy + 0x48));
            *(f32 *)(bomb + 0x34) = *(f32 *)(fairy + 0x48);
            *(f32 *)(bomb + 0x38) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(bomb + 0x3c) = *(f32 *)(fairy + 0x50);
            if (func_8011ea48(fairy)) {
                animPoseRelease(*(s32 *)(bomb + 0xc));
                *(s32 *)(bomb + 0xc) = -1;
                fairyEnterRunMode(fairy, 2);
                return 1;
            }
            break;

        case 0x5a:
            if (*(u32 *)(bomb + 0x10) != 0xFFFFFFFFU) {
                spsndSFXOff(*(s32 *)(bomb + 0x10));
                *(s32 *)(bomb + 0x10) = -1;
            }
            *(u16 *)bomb |= 0x20U;
            *(s32 *)(bomb + 0x14) += 1;
            /* fallthrough */
        case 0x5b:
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            break;

        case 0x5c:
            if (*(u16 *)bomb & 0x80U) {
                return 1;
            }
            PSVECScale((Vec3 *)(mp + 0x1370), &scaled, 300.0f);
            PSVECAdd((Vec3 *)(fairy + 0x60), &scaled, (Vec3 *)(fairy + 0x48));
            *(f32 *)(bomb + 0x34) = *(f32 *)(fairy + 0x48);
            *(f32 *)(bomb + 0x38) = *(f32 *)(fairy + 0x4c);
            *(f32 *)(bomb + 0x3c) = *(f32 *)(fairy + 0x50);
            *(f32 *)(bomb + 0x18) -= marioGameGetSpeedScale();
            if (*(f32 *)(bomb + 0x18) <= 0.0f) {
                *(s32 *)(bomb + 0x14) = 0x28;
            }
            break;

        case 0x64:
            if (*(u32 *)(bomb + 0x10) != 0xFFFFFFFFU) {
                spsndSFXOff(*(s32 *)(bomb + 0x10));
                *(s32 *)(bomb + 0x10) = -1;
            }
            *(s32 *)(bomb + 0x14) += 1;
            /* fallthrough */
        case 0x65:
            func_801442b4(bomb + 0x4c);
            PSVECScale((Vec3 *)(mp + 0x1370), &scaled, *(f32 *)(bomb + 0x54));
            PSVECAdd((Vec3 *)(bomb + 0x34), &scaled, (Vec3 *)(bomb + 0x34));
            if (!(*(u16 *)bomb & 0x80U)) {
                *(f32 *)(fairy + 0x48) = *(f32 *)(bomb + 0x34);
                *(f32 *)(fairy + 0x4c) = *(f32 *)(bomb + 0x38);
                *(f32 *)(fairy + 0x50) = *(f32 *)(bomb + 0x3c);
            }
            marioGetScreenPos(*(Vec3 *)(bomb + 0x34), &sx, &sy, &sz);
            if (sy > 720.0f) {
                if (!(*(u16 *)bomb & 0x80U)) {
                    *(s32 *)(bomb + 0x14) = 0x28;
                    *(u16 *)bomb = (u16)((*(u16 *)bomb & ~0x300U) | 0x400U);
                } else {
                    animPoseRelease(*(s32 *)(bomb + 0xc));
                    *(s32 *)(bomb + 0xc) = -1;
                    return 1;
                }
            }
            break;
    }

    return 0;
}

}
#endif


#pragma dont_inline on
f32 func_80158888(void) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 tbl[4] = { 6.0f, 8.0f, 22.0f, 5.0f };
    f32 ret;
    if ((*(u32 *)mp & 0x02000000U) || (*(u32 *)(mp + 4) & 0x4000U)) {
        ret = 2.0f + func_80131c5c();
    } else {
        ret = tbl[*(s8 *)(mp + 0x38)] + func_80131c5c();
    }
    if (!(*(u32 *)(mp + 4) & 0x4000U)) {
        ret *= *(f32 *)(mp + 0xc0);
    }
    return ret;
}
#pragma dont_inline reset
