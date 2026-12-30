#include <common.h>
#define PSVECAdd _orig_PSVECAdd
#define PSVECScale _orig_PSVECScale
#define PSVECDotProduct _orig_PSVECDotProduct
#define PSVECSubtract _orig_PSVECSubtract
#define QUATMtx _orig_QUATMtx
#define PSMTXScale _orig_PSMTXScale
#define PSMTXConcat _orig_PSMTXConcat
#define PSMTXTrans _orig_PSMTXTrans
#define PSMTXCopy _orig_PSMTXCopy
#define PSMTXQuat _orig_PSMTXQuat
#define PSVECNormalize _orig_PSVECNormalize
#define PSVecMag _orig_PSVecMag
#include <wii/mtx.h>
#undef PSVECAdd
#undef PSVECScale
#undef PSVECDotProduct
#undef PSVECSubtract
#undef QUATMtx
#undef PSMTXScale
#undef PSMTXConcat
#undef PSMTXCopy
#undef PSMTXTrans
#undef PSMTXQuat
#undef PSVECNormalize
#undef PSVecMag

#ifdef __cplusplus
extern "C" {
#endif
extern void marioChgPose(const char * = NULL);
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXCopy(const void *src, void *dst);
extern const char * const lbl_805ae8f0[1];
extern u8 lbl_805b250c, lbl_805b250d, lbl_805b250e;
extern u8 lbl_805b2510, lbl_805b2511, lbl_805b2512;
extern u8 lbl_805b2514, lbl_805b2515, lbl_805b2516;
extern s32 func_80166904(void);
extern s32 func_80117ae8(void);
extern void func_80128378(void *mtx, f32 ang);
extern void animPoseDrawMtx(s32 id, void *mtx, s32 xlu, f32 rotY, f32 scale);
typedef struct { u8 r, g, b, a; } MarioGXColor;
extern void animPoseSetMaterialEvtColor(s32 id, MarioGXColor color);
extern s32 animPoseGetGroupIdx(s32 id, const char *name);
extern s32 func_8016c694(void);
extern f32 func_80119000(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern f32 func_801504e8(f32 ang);
const char *toRearPose(const char *name);
const char *toFrontPose(const char *name);
extern void func_801560f0(s32 arg);
extern const char *hitGetName(void *hit);
s32 func_8012b090(void);
void func_80128d1c(u8 *mp);
void func_8012a168(void);
void func_801275dc(void);
void marioReset(void);
void marioResetHitObj(const char *name);
void func_80128fd4(Vec3 *pos, Mtx34 mtx, u8 alpha);
void func_80121f54(void);


extern s32 strcmp(const char * a, const char * b);
extern void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
extern void PSVECScale(const Vec3 * src, Vec3 * dst, f32 scale);
extern f32 PSVECDotProduct(const Vec3 * a, const Vec3 * b);
extern void GXProject(f32 x, f32 y, f32 z, Mtx34 mtx, const f32 * pm, const f32 * vp, f32 * sx, f32 * sy, f32 * sz);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 * left, u16 * right, u16 * top, u16 * bottom);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 right, u16 top, u16 bottom);
extern s32 camCheck3d(s32 camId);
extern void * camGetPtr(s32 camId);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void animPoseSetMaterialLightFlagOn(s32 id, u32 flag);
extern void animPoseSetMaterialLightFlagOff(s32 id, u32 flag);
extern void animPoseSetLocalTime(s32 id, f32 time);
extern void animPoseSetLocalTimeRate(s32 id, f32 rate);
extern f32 animPoseGetLoopTimes(s32 id);
extern void * animPoseGetAnimPosePtr(s32 id);
extern void animPoseSetPaperAnimGroup(s32 id, const char * name, s32 flag);
extern void animPaperPoseRelease(s32 id);
extern void animPoseSetDispCallBack2(s32 id, void * cb, void * param);
extern void func_80043b90(s32 id);
extern void func_80043ca4(s32 id);
extern void func_80113ea4(void);
extern void func_80117b34(void);
extern void func_80130c80(s32 arg);
extern void func_8015bd1c(void);
extern void func_80163ea0(void * ptr);
extern void func_8016c608(void);
extern s32 seqGetSeq(void);
extern s32 func_80167320(void);
extern s32 func_80113cb0(void);
extern s32 func_801177e4(void);
extern f32 func_80118f40(void);
extern f32 func_80118f80(void);
extern s32 irand(s32 max);
extern s32 pouchCheckPixlSelected(s32 id);
extern void marioDropCatch(void);
extern f32 compAngle(f32 a, f32 b);
extern s32 func_80176688(void);
extern s32 func_80176758(void);
extern void func_80176918(void);
extern s32 func_80176a10(void);
extern void npcDropFromCatch(s32 id);
extern void mobjDropFromCatch(void * ptr);
extern void * fairyIdToPtr(s32 id);
extern void * fairyGetExtra(void);
extern s32 fairyGetNum(void);
extern void fairyExtraEntry(s32 id);
extern void fairyFreeExtra(void);
extern void fairyEnterRunMode(void * fairy, s32 mode);
extern void fairyOn(void);
extern void * guideGetWork(void);

extern void marioUpdateCharProperties(void);
extern void marioUpdateRespawnPos(void);
extern void marioChangeCharacter(s32 ch);
extern void marioChgMot(s32 mot);
extern void func_801289bc(void * mp);
void func_8012c218(u8 * param);
extern void func_8012d494(void * fairy);

typedef struct MarioCharParam {
    f32 hitboxWidth;
    f32 hitboxHeight;
    f32 unk_08;
    f32 dashSpeed;
    f32 unk_10;
} MarioCharParam;

typedef struct MarioWork {
    /* 0x0000 */ u32 flag0;
    /* 0x0004 */ u32 flag4;
    /* 0x0008 */ u32 flag8;
    /* 0x000c */ u32 flagC;
    /* 0x0010 */ u8 unk_0010[0x04];
    /* 0x0014 */ u8 effectFlag;
    /* 0x0015 */ u8 unk_0015[0x03];
    /* 0x0018 */ s32 unk_18;
    /* 0x001c */ const char * poseName;
    /* 0x0020 */ const char * paperName;
    /* 0x0024 */ s16 poseTime;
    /* 0x0026 */ u8 unk_0026[0x06];
    /* 0x002c */ u16 motionId;
    /* 0x002e */ u8 unk_002e[0x06];
    /* 0x0034 */ s8 ctrlOff;
    /* 0x0035 */ s8 keyOff;
    /* 0x0036 */ u8 unk_0036[0x02];
    /* 0x0038 */ s8 character;
    /* 0x0039 */ u8 unk_0039[0x0f];
    /* 0x0048 */ f32 unk_48;
    /* 0x004c */ u8 unk_004c[0x10];
    /* 0x005c */ Vec3 pos;
    /* 0x0068 */ u8 unk_0068[0x24];
    /* 0x008c */ Vec3 unk_8c;
    /* 0x0098 */ Vec3 unk_98;
    /* 0x00a4 */ Vec3 unk_a4;
    /* 0x00b0 */ Vec3 unk_b0;
    /* 0x00bc */ f32 scaleFactor;
    /* 0x00c0 */ u8 unk_00c0[0x08];
    /* 0x00c8 */ f32 unk_c8;
    /* 0x00cc */ f32 unk_cc;
    /* 0x00d0 */ u8 unk_00d0[0x18];
    /* 0x00e8 */ f32 unk_e8;
    /* 0x00ec */ u8 unk_00ec[0x08];
    /* 0x00f4 */ f32 unk_f4;
    /* 0x00f8 */ u8 unk_00f8[0x24];
    /* 0x011c */ f32 unk_11c;
    /* 0x0120 */ s32 camId;
    /* 0x0124 */ u8 unk_0124[0x24];
    /* 0x0148 */ f32 unk_148;
    /* 0x014c */ u8 unk_014c[0x100];
    /* 0x024c */ s32 animPoseIds[5];
    /* 0x0260 */ s32 paperPoseId;
    /* 0x0264 */ u8 unk_0264[0x80];
    /* 0x02e4 */ s32 unk_2e4[5];
    /* 0x02f8 */ s32 unk_2f8[5];
    /* 0x030c */ u8 unk_030c[0x3c];
    /* 0x0348 */ s32 sfxIds[4];
    /* 0x0358 */ u8 unk_0358[0x4c];
    /* 0x03a4 */ void * catchPtr;
    /* 0x03a8 */ s32 catchType;
    /* 0x03ac */ s32 catchUnk3ac;
    /* 0x03b0 */ s32 unk_3b0;
    /* 0x03b4 */ u8 unk_03b4[0x1c];
    /* 0x03d0 */ f32 unk_3d0;
    /* 0x03d4 */ s32 unk_3d4;
    /* 0x03d8 */ Vec3 respawnPos;
    /* 0x03e4 */ s32 respawnLockMode;
    /* 0x03e8 */ u8 unk_03e8[0xf20];
    /* 0x1308 */ s32 offscreenId;
    /* 0x130c */ u8 unk_130c[0x54];
    /* 0x1360 */ s32 gravity;
    /* 0x1364 */ Vec3 gravRight;
    /* 0x1370 */ Vec3 gravUp;
    /* 0x137c */ Vec3 gravFwd;
    /* 0x1388 */ u8 unk_1388[0xf0];
    /* 0x1478 */ f32 unk_1478;
    /* 0x147c */ u8 unk_147c[0x78];
    /* 0x14f4 */ void (*unk_14f4)(void *);
    /* 0x14f8 */ void * unk_14f8;
    /* 0x14fc */ u8 unk_14fc;
    /* 0x14fd */ u8 unk_14fd;
    /* 0x14fe */ s16 unk_14fe;
    /* 0x1500 */ f32 unk_1500;
    /* 0x1504 */ f32 unk_1504;
    /* 0x1508 */ s8 savedChar;
    /* 0x1509 */ u8 unk_1509[0x4b];
    /* 0x1554 */ f32 (*panes)[2];
    /* 0x1558 */ u8 unk_1558[0x04];
    /* 0x155c */ Vec3 lockFacingDir;
} MarioWork;

extern MarioWork lbl_80510458;
extern MarioCharParam lbl_804266c8[];
extern const char * lbl_80426780[][3];
extern f32 lbl_805ae8e8;
extern f32 lbl_805ae8ec;

/* Forward prototypes */
s32 func_80121e18(MarioWork * mp);
f32 marioGameGetSpeedScale(void);
f32 func_80121f40(void);
MarioWork * marioGetPtr(void);
s32 func_801222a4(MarioWork * mp, s32 val);
f32 marioGetHitboxWidthRaw(void);
f32 marioGetHitboxHeightRaw(void);
f32 marioGetHitboxHeight_BowserSpecial(void);
f32 marioGetDashSpeedRaw(s32 ch);
s32 marioChkKey(void);
s32 marioCtrlOnChk(void);
s32 marioCtrlOffChk(void);
s32 marioKeyOffChk(void);
s32 marioCtrlOff(void);
s32 marioCtrlOn(void);
s32 marioKeyOff(void);
s32 marioKeyOn(void);
void marioBgModeOn(void);
void marioBgModeOff(void);
s32 marioChkSts(u32 mask);
void marioOfsRotReset(void);
void marioSoundInit(void);
void func_80124374(void);
s32 func_801265a0(void);
u32 func_80126618(void);
void func_8012662c(void);
void func_80126688(void);
void marioChgPoseTime(const char * name, s16 time);
void marioChgPaper(const char * name);
void marioChgPaper2(const char * name);
void marioSetPaperAnimeLocalTime(s32 time);
void marioPaperOff(void);
void marioPaperLightOn(void);
void marioPaperLightOff(void);
s32 marioIsAnimFinished(void);
s32 func_80126c98(void);
s32 func_80126cfc(void);
void marioGetScreenPos(const Vec3 * pos, f32 * sx, f32 * sy, f32 * sz);
s32 marioChkInScreen(s32 x, s32 y);
f32 marioGetScale(void);
f32 func_80126e1c(void);
void marioEffectFlagOff(u8 flag);
void marioDisp(s32 camId, MarioWork * mp);
void func_80128f2c(s32 camId, MarioWork * mp);
void func_80129d8c(void);
s32 func_80129db8(void);
void func_80129ddc(void);
s32 func_8012a354(void);
void marioPlayDamageSfx(void);
void marioDropCatch(void);
void func_8012b018(s32 mode, f32 val);
s32 marioCheck3d(void);
void func_8012b370(void);
s32 func_8012b39c(void);
u32 func_8012b498(void);
s32 func_8012b4ac(void);
u32 func_8012b4f8(void);
s32 marioGetGravity(void);
void marioGetGravUnitDown(Vec3 * out);
void marioApplyGravity(Vec3 * src, Vec3 * dst);
void marioGravityDotProduct(const Vec3 * src, Vec3 * dst);
void func_8012bb80(void);
s32 marioGetPaneForPos(const Vec3 * pos);
void func_8012ca58(void);
void func_8012caec(void);
void func_8012cb00(void);
void func_8012cb6c(void);
void func_8012cbcc(void);
void func_8012cc38(void);
void func_8012cd9c(void);
void func_8012ce4c(void);
s32 func_8012cea8(void);
void func_8012cf20(f32 val);
void marioLockRespawnPos(Vec3 * pos, s32 mode);
void marioUnlockRespawnPos(void);
void marioLockFacingDir(Vec3 * dir);
void marioUnlockFacing(void);
void marioAddTamara(void);
void marioRemoveTamara(void);
void func_8012d8b4(void);
void marioAddAngeko(void);
void marioRemoveAngeko(void);
void func_8012d98c(void);
u32 func_8012dab0(void);

s32 func_80121e18(MarioWork * mp) {
    u32 f4 = mp->flag4;
    if (f4 & 0x80000000U) {
        return 0;
    }
    if (f4 & 0x2000) {
        return 2;
    }
    return (f4 & 0x04000006) == 0;
}

f32 marioGameGetSpeedScale(void) {
    return lbl_805ae8e8;
}

f32 func_80121f40(void) {
    return lbl_805ae8ec;
}

MarioWork * marioGetPtr(void) {
    return &lbl_80510458;
}

s32 func_801222a4(MarioWork * mp, s32 val) {
    u32 f8 = mp->flag8;
    s32 i;
    if (!(f8 & 0x400000)) {
        for (i = 0; mp->unk_2e4[i] != -1; i++) {
            if (val == mp->unk_2e4[i]) {
                return 1;
            }
        }
    }
    if (!(f8 & 0x800000)) {
        for (i = 0; mp->unk_2f8[i] != -1; i++) {
            if (val == mp->unk_2f8[i]) {
                return 1;
            }
        }
    }
    return 0;
}

f32 marioGetHitboxWidthRaw(void) {
    return lbl_804266c8[lbl_80510458.character].hitboxWidth;
}

f32 marioGetHitboxHeightRaw(void) {
    return lbl_804266c8[lbl_80510458.character].hitboxHeight;
}

f32 marioGetHitboxHeight_BowserSpecial(void) {
    s32 ch = lbl_80510458.character;
    if (ch == 2) {
        return 63.0f;
    }
    return lbl_804266c8[ch].hitboxHeight;
}

f32 marioGetDashSpeedRaw(s32 ch) {
    return lbl_804266c8[ch].dashSpeed;
}

s32 marioChkKey(void) {
    if (seqGetSeq() != 2) {
        return 0;
    }
    if (lbl_80510458.keyOff != 0) {
        return 0;
    }
    return func_80176688() != 0;
}

s32 marioCtrlOnChk(void) {
    return lbl_80510458.ctrlOff == 0;
}

s32 marioCtrlOffChk(void) {
    return lbl_80510458.ctrlOff;
}

s32 marioKeyOffChk(void) {
    return lbl_80510458.keyOff;
}

s32 marioCtrlOff(void) {
    u8 v;
    lbl_80510458.flag0 |= 2;
    v = (u8)(lbl_80510458.ctrlOff + 1);
    lbl_80510458.ctrlOff = (s8)v;
    return (s8)v;
}

s32 marioCtrlOn(void) {
    MarioWork * mp = &lbl_80510458;
    mp->ctrlOff--;
    if (mp->ctrlOff == 0) {
        mp->flag0 &= ~2U;
    }
    return mp->ctrlOff;
}

s32 marioKeyOff(void) {
    u8 v;
    lbl_80510458.flag0 |= 8;
    lbl_80510458.unk_3d0 = 0.0f;
    v = (u8)(lbl_80510458.keyOff + 1);
    lbl_80510458.keyOff = (s8)v;
    lbl_80510458.unk_148 = 0.0f;
    return (s8)v;
}

s32 marioKeyOn(void) {
    MarioWork * mp = &lbl_80510458;
    mp->keyOff--;
    if (mp->keyOff == 0) {
        mp->flag0 &= ~8U;
    }
    return mp->keyOff;
}

void marioBgModeOn(void) {
    MarioWork * mp = &lbl_80510458;
    mp->flag0 |= 0x2000000;
    marioUpdateCharProperties();
    if (mp->motionId == 0x45) {
        func_80113ea4();
    } else if (mp->motionId == 0x46) {
        func_80117b34();
    }
}

void marioBgModeOff(void) {
    MarioWork * mp = &lbl_80510458;
    mp->flag0 &= ~0x2000000U;
    marioUpdateCharProperties();
    if (mp->motionId == 0x45) {
        func_80113ea4();
    } else if (mp->motionId == 0x46) {
        func_80117b34();
    }
}

s32 marioChkSts(u32 mask) {
    MarioWork * mp = &lbl_80510458;
    s32 ret = 0;
    if ((mask & 1) && (mp->flag0 & 0x10000)) {
        ret = 1;
    }
    if ((mask & 2) && (mp->flag0 & 0x20000)) {
        ret = 1;
    }
    if ((mask & 4) && (mp->flag0 & 0x100000)) {
        ret = 1;
    }
    if ((mask & 8) && mp->motionId == 0x11) {
        ret = 1;
    }
    return ret;
}

void marioOfsRotReset(void) {
    Vec3 z0 = {0.0f, 0.0f, 0.0f};
    Vec3 z1 = {0.0f, 0.0f, 0.0f};
    Vec3 z2 = {0.0f, 0.0f, 0.0f};
    Vec3 z3 = {0.0f, 0.0f, 0.0f};
    lbl_80510458.unk_b0 = z0;
    lbl_80510458.unk_a4 = z1;
    lbl_80510458.unk_8c = z2;
    lbl_80510458.unk_98 = z3;
}

void marioSoundInit(void) {
    lbl_80510458.sfxIds[0] = -1;
    lbl_80510458.sfxIds[1] = -1;
    lbl_80510458.sfxIds[2] = -1;
    lbl_80510458.sfxIds[3] = -1;
}

void func_80124374(void) {
    if (lbl_80510458.respawnLockMode == 1) {
        lbl_80510458.flag4 |= 0x100;
    } else {
        lbl_80510458.flag4 &= ~0x300U;
    }
}

extern const char lbl_803339a4[];

s32 func_801265a0(void) {
    s32 ret = 0;
    if (strcmp(lbl_80510458.poseName, lbl_803339a4 + 0x8f) == 0 ||
        strcmp(lbl_80510458.poseName, lbl_803339a4 + 0x93) == 0) {
        ret = 1;
    }
    return ret;
}

u32 func_80126618(void) {
    return (lbl_80510458.flag8 >> 31) & 1;
}

void func_8012662c(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->animPoseIds[0] >= 0) {
        func_80043b90(mp->animPoseIds[0]);
    }
    if (mp->animPoseIds[1] >= 0) {
        func_80043b90(mp->animPoseIds[1]);
    }
    if (mp->paperPoseId >= 0) {
        func_80043b90(mp->paperPoseId);
    }
}

void func_80126688(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->animPoseIds[0] >= 0) {
        func_80043ca4(mp->animPoseIds[0]);
    }
    if (mp->animPoseIds[1] >= 0) {
        func_80043ca4(mp->animPoseIds[1]);
    }
    if (mp->paperPoseId >= 0) {
        func_80043ca4(mp->paperPoseId);
    }
}

void marioChgPoseTime(const char * name, s16 time) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag8 & 2) {
        return;
    }
    if (mp->flag0 & 0x40000000) {
        return;
    }
    if (mp->poseName != NULL && strcmp(mp->poseName, name) == 0) {
        return;
    }
    mp->poseName = name;
    mp->poseTime = time;
    mp->flagC |= 0x1000;
}

void marioChgPaper(const char * name) {
    MarioWork * mp = &lbl_80510458;
    if (!(mp->flag8 & 0x40000000)) {
        return;
    }
    if (mp->flag8 & 2) {
        return;
    }
    if (mp->flag0 & 0x40000000) {
        return;
    }
    if (mp->paperName != NULL && strcmp(mp->paperName, name) == 0) {
        return;
    }
    mp->paperName = name;
    mp->poseTime = 0;
    mp->flagC |= 0x2000;
}

void marioChgPaper2(const char * name) {
    MarioWork * mp = &lbl_80510458;
    if (!(mp->flag8 & 0x40000000)) {
        return;
    }
    if (mp->flag8 & 2) {
        return;
    }
    if (mp->flag0 & 0x40000000) {
        return;
    }
    if (mp->paperName != NULL && strcmp(mp->paperName, name) == 0) {
        return;
    }
    mp->paperName = name;
    mp->flagC |= 0x4000;
}

void marioSetPaperAnimeLocalTime(s32 time) {
    lbl_80510458.poseTime = (s16)time;
    animPoseSetLocalTime(lbl_80510458.animPoseIds[(lbl_80510458.flag8 >> 31) & 1], (f32)time);
}

void marioPaperOff(void) {
    if ((lbl_80510458.flag8 & 0x40000000) && lbl_80510458.paperName != NULL) {
        animPoseSetPaperAnimGroup(lbl_80510458.animPoseIds[0], NULL, 0);
        lbl_80510458.paperName = NULL;
        lbl_80510458.flag8 &= ~0x40000000U;
        if (lbl_80510458.paperPoseId >= 0) {
            animPaperPoseRelease(lbl_80510458.paperPoseId);
            lbl_80510458.paperPoseId = -1;
        }
    }
}

void marioPaperLightOn(void) {
    animPoseSetMaterialLightFlagOn(lbl_80510458.animPoseIds[0], 1);
}

void marioPaperLightOff(void) {
    animPoseSetMaterialLightFlagOff(lbl_80510458.animPoseIds[0], 1);
}

s32 marioIsAnimFinished(void) {
    if (!(lbl_80510458.flagC & 0x1000)) {
        if (animPoseGetLoopTimes(lbl_80510458.animPoseIds[(lbl_80510458.flag8 >> 31) & 1]) >= 1.0f) {
            return 1;
        }
    }
    return 0;
}

s32 func_80126c98(void) {
    if (lbl_80510458.paperPoseId == -1) {
        return 1;
    }
    if (lbl_80510458.flagC & 0x2000) {
        return 0;
    }
    return animPoseGetLoopTimes(lbl_80510458.paperPoseId) >= 1.0f;
}

s32 func_80126cfc(void) {
    if (lbl_80510458.paperPoseId == -1) {
        return -1;
    }
    return (s32)(*(f32 *)((u8 *)animPoseGetAnimPosePtr(lbl_80510458.paperPoseId) + 0x24));
}

void marioGetScreenPos(const Vec3 * pos, f32 * sx, f32 * sy, f32 * sz) {
    u8 * cam = (u8 *)camGetPtr(lbl_80510458.camId);
    GXProject(pos->x, pos->y, pos->z, *(Mtx34 *)(cam + 0x54), (const f32 *)(cam + 0x38), (const f32 *)(cam + 0x20), sx, sy, sz);
}

s32 marioChkInScreen(s32 x, s32 y) {
    s32 ret = 0;
    if (x >= 0 && x <= 600 && y >= 0 && y <= 480) {
        ret = 1;
    }
    return ret;
}

f32 marioGetScale(void) {
    if (lbl_80510458.flag0 & 0x02000000) {
        return 0.8f;
    }
    return 2.0f;
}

f32 func_80126e1c(void) {
    MarioWork *mp = &lbl_80510458;
    f32 s = 1.0f;
    if (mp->flag0 & 0x02000000) {
        s *= 0.6f;
    }
    s *= mp->scaleFactor;
    if (mp->flag4 & 0x4000) {
        s *= 3.5f;
        if (s > 1.0f) {
            s = 1.0f;
        }
    }
    return s;
}

void marioEffectFlagOff(u8 flag) {
    lbl_80510458.effectFlag = (u8)(lbl_80510458.effectFlag & ~flag);
}

void marioDisp(s32 camId, MarioWork * mp) {
    (void)camId;
    func_801289bc(mp);
    animPoseSetLocalTimeRate(mp->animPoseIds[(lbl_80510458.flag8 >> 31) & 1], (mp->flag0 & 0x04000000) ? 0.75f : 1.0f);
}

void func_80128f2c(s32 camId, MarioWork * mp) {
    u16 left, right, top, bottom;
    (void)camId;
    if (mp->offscreenId == -1) {
        return;
    }
    sysWaitDrawSync();
    GXClearBoundingBox();
    func_801289bc(mp);
    animPoseSetLocalTimeRate(mp->animPoseIds[(lbl_80510458.flag8 >> 31) & 1], (mp->flag0 & 0x04000000) ? 0.75f : 1.0f);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &right, &top, &bottom);
    offscreenAddBoundingBox(mp->offscreenId, left, right, top, bottom);
}

void func_80129d8c(void) {
    if (lbl_80510458.unk_3d4 == 0) {
        lbl_80510458.unk_3d4 = 2;
    } else {
        lbl_80510458.unk_3d4 = 1;
    }
}

s32 func_80129db8(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag0 & 1) {
        return mp->unk_3d4;
    }
    return 0;
}

void func_80129ddc(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag0 & 1) {
        mp->unk_3d4 = 0;
    }
}

s32 func_8012a354(void) {
    MarioWork * mp = &lbl_80510458;
    if (func_80176a10()) {
        return 1;
    }
    return mp->unk_1478 > 0.0f;
}

void marioPlayDamageSfx(void) {
    MarioWork * mp = &lbl_80510458;
    s32 r = irand(7500);
    s32 idx;
    if (!pouchCheckPixlSelected(0xe5)) {
        if (r < 2500) {
            idx = 0;
        } else if (r < 5000) {
            idx = 1;
        } else {
            idx = 2;
        }
        spsndSFXOn_3D(lbl_80426780[mp->character][idx], &mp->pos);
    }
}

void marioDropCatch(void) {
    if (lbl_80510458.catchPtr == NULL) {
        lbl_80510458.catchUnk3ac = 0;
        return;
    }
    switch (lbl_80510458.catchType) {
        case 1:
            npcDropFromCatch(lbl_80510458.unk_18);
            lbl_80510458.catchUnk3ac = 0;
            break;
        case 2:
            func_80163ea0(lbl_80510458.catchPtr);
            lbl_80510458.catchPtr = NULL;
            lbl_80510458.catchUnk3ac = 0;
            break;
        case 3:
            mobjDropFromCatch(lbl_80510458.catchPtr);
            lbl_80510458.catchPtr = NULL;
            lbl_80510458.catchUnk3ac = 0;
            break;
    }
}

void func_8012b018(s32 mode, f32 val) {
    lbl_80510458.unk_48 = val;
    switch (mode) {
        case 0:
            lbl_80510458.flag8 &= ~0x300000U;
            break;
        case 1:
            lbl_80510458.flag8 = (lbl_80510458.flag8 | 0x100000U) & ~0x200000U;
            break;
        case 2:
            lbl_80510458.flag8 = (lbl_80510458.flag8 | 0x200000U) & ~0x100000U;
            break;
    }
}

s32 marioCheck3d(void) {
    return camCheck3d(lbl_80510458.camId);
}

void func_8012b370(void) {
    if (lbl_80510458.unk_3b0 != 0) {
        lbl_80510458.unk_3b0 = 0;
        lbl_80510458.flagC &= ~0x20000000U;
    }
}

s32 func_8012b39c(void) {
    MarioWork * mp = &lbl_80510458;
    u16 mot;
    if (mp->flag0 & 0x40000000) {
        return 0;
    }
    mot = mp->motionId;
    if (mot == 0x14 || mot == 0x15 || mot == 0x19 || mot == 0x1b || mot == 0x18 ||
        mot == 0x16 || mot == 0x17 || mot == 0x1f || mot == 0x20 || mot == 0x21 ||
        mot == 0x44 || mot == 0x47 || mot == 0x48 || mot == 0x49) {
        return 0;
    }
    if (mot >= 0x23 && mot <= 0x43) {
        switch (mot) {
        case 0x24:
        case 0x2b:
            break;
        default:
            return 0;
        }
    }
    if (func_80176a10()) {
        return 0;
    }
    return func_80176758() == 0;
}

u32 func_8012b498(void) {
    return (lbl_80510458.flag4 >> 14) & 1;
}

s32 func_8012b4ac(void) {
    MarioWork *mp = &lbl_80510458;
    if (mp->motionId != 0x45 && mp->motionId != 0x46) {
        return 0;
    }
    if (mp->catchPtr != NULL) {
        return 0;
    }
    return !((mp->flag4 & 0x00800000U) != 0);
}

u32 func_8012b4f8(void) {
    return lbl_80510458.flag4 & 0x80000000U;
}

s32 marioGetGravity(void) {
    return lbl_80510458.gravity;
}

void marioGetGravUnitDown(Vec3 * out) {
    PSVECScale(&lbl_80510458.gravUp, out, -1.0f);
}

void marioApplyGravity(Vec3 * src, Vec3 * dst) {
    Vec3 tmp;
    PSVECScale(&lbl_80510458.gravRight, dst, src->x);
    PSVECScale(&lbl_80510458.gravUp, &tmp, src->y);
    PSVECAdd(dst, &tmp, dst);
    PSVECScale(&lbl_80510458.gravFwd, &tmp, src->z);
    PSVECAdd(dst, &tmp, dst);
}

void marioGravityDotProduct(const Vec3 * src, Vec3 * dst) {
    dst->x = PSVECDotProduct(&lbl_80510458.gravRight, src);
    dst->y = PSVECDotProduct(&lbl_80510458.gravUp, src);
    dst->z = PSVECDotProduct(&lbl_80510458.gravFwd, src);
}

void func_8012bb80(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->unk_14f4 != NULL) {
        mp->unk_14f4(mp->unk_14f8);
    } else {
        mp->pos.z = 0.0f;
        mp->unk_e8 = 0.0f;
        mp->unk_f4 = 0.0f;
    }
    func_8015bd1c();
}

s32 marioGetPaneForPos(const Vec3 * pos) {
    f32 (*p)[2] = lbl_80510458.panes;
    s32 i;
    if (p == NULL) {
        return -1;
    }
    i = 0;
    while ((*p)[0] != 2147483648.0f) {
        if ((*p)[0] <= pos->z && pos->z <= (*p)[1]) {
            return i;
        }
        p++;
        i++;
    }
    return -1;
}

void func_8012ca58(void) {
    s32 i = 0;
    MarioWork * mp = &lbl_80510458;
    MarioWork * p = mp;
    do {
        if (p->animPoseIds[0] != -1) {
            animPoseSetDispCallBack2(p->animPoseIds[0], (void *)func_8012c218, NULL);
        }
        i++;
        p = (MarioWork *)((u8 *)p + 4);
    } while (i < 5);
    mp->unk_14fc = 0;
    mp->unk_14fe = 6;
    mp->flag8 |= 0x10000000;
}

void func_8012caec(void) {
    lbl_80510458.unk_14fe = -6;
}

void func_8012cb00(void) {
    s32 i = 0;
    MarioWork *p = &lbl_80510458;
    do {
        if (p->animPoseIds[0] != -1) {
            animPoseSetDispCallBack2(p->animPoseIds[0], (void *)func_8012c218, NULL);
        }
        i++;
        p = (MarioWork *)((u8 *)p + 4);
    } while (i < 5);
}

void func_8012cb6c(void) {
    s32 i = 0;
    MarioWork *p = &lbl_80510458;
    do {
        if (p->animPoseIds[0] != -1) {
            animPoseSetDispCallBack2(p->animPoseIds[0], NULL, NULL);
        }
        i++;
        p = (MarioWork *)((u8 *)p + 4);
    } while (i < 5);
}

void func_8012cbcc(void) {
    s32 i = 0;
    MarioWork *p = &lbl_80510458;
    do {
        if (p->animPoseIds[0] != -1) {
            animPoseSetDispCallBack2(p->animPoseIds[0], (void *)func_8012c218, NULL);
        }
        i++;
        p = (MarioWork *)((u8 *)p + 4);
    } while (i < 5);
}

void func_8012cc38(void) {
    s32 i = 0;
    MarioWork *p = &lbl_80510458;
    do {
        if (p->animPoseIds[0] != -1) {
            animPoseSetDispCallBack2(p->animPoseIds[0], NULL, NULL);
        }
        i++;
        p = (MarioWork *)((u8 *)p + 4);
    } while (i < 5);
}

void func_8012cd9c(void) {
    u8 * mp = (u8 *)&lbl_80510458;
    void * fairy = fairyIdToPtr(0);
    if (fairy == NULL) {
        return;
    }
    if (*(u32 *)mp & 0x4000U) {
        return;
    }
    func_80130c80(0xb);
    func_80176918();
    func_8016c608();
    marioDropCatch();
    if (*(u16 *)(mp + 0x2c) >= 0x23 && *(u16 *)(mp + 0x2c) <= 0x43) {
        marioChgMot(0);
    } else if (*(u16 *)(mp + 0x2c) == 0x12) {
        marioChgMot(0);
    }
    *(u32 *)mp |= 0x4000U;
    fairyEnterRunMode(fairy, 1);
}

void func_8012ce4c(void) {
    MarioWork * mp = &lbl_80510458;
    void * fairy = fairyIdToPtr(0);
    if (mp->flag0 & 0x4000) {
        mp->flag0 &= ~0x4000U;
        fairyEnterRunMode(fairy, 2);
    }
}

s32 func_8012cea8(void) {
    MarioWork * mp = &lbl_80510458;
    if (fairyGetNum() <= 0) {
        return 0;
    }
    if (mp->flag0 & 0x4000) {
        return 0;
    }
    switch ((s32)mp->motionId) {
        case 0x47:
        case 0x48:
        case 0x49:
            return 0;
    }
    return 1;
}

void func_8012cf20(f32 val) {
    lbl_80510458.unk_1500 = val;
    lbl_80510458.unk_1504 = lbl_80510458.pos.z;
    lbl_80510458.flag0 |= 0x400000;
}

void marioLockRespawnPos(Vec3 * pos, s32 mode) {
    MarioWork * mp = &lbl_80510458;
    mp->respawnPos.x = pos->x;
    mp->respawnPos.y = pos->y;
    mp->respawnPos.z = pos->z;
    mp->respawnLockMode = (mode != 0) ? 1 : 0;
    mp->flag0 |= 0x800000;
}

void marioUnlockRespawnPos(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag0 & 0x800000) {
        mp->flag0 &= ~0x800000U;
        marioUpdateRespawnPos();
    }
}

void marioLockFacingDir(Vec3 * dir) {
    MarioWork * mp = &lbl_80510458;
    mp->lockFacingDir.x = dir->x;
    mp->lockFacingDir.y = dir->y;
    mp->lockFacingDir.z = dir->z;
    mp->flag8 |= 0x20;
}

void marioUnlockFacing(void) {
    lbl_80510458.flag8 &= ~0x20U;
}

void marioAddTamara(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag4 & 0x200000U) {
        return;
    }
    mp->flag4 |= 0x200000U;
    fairyExtraEntry(0);
    func_8012d8b4();
}

void marioRemoveTamara(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag4 & 0x200000U) {
        mp->flag4 &= ~0x200000U;
        fairyFreeExtra();
    }
}

void func_8012d8b4(void) {
    if (lbl_80510458.flag4 & 0x200000) {
        u8 * extra = (u8 *)fairyGetExtra();
        if (extra != NULL) {
            *(void **)(extra + 0xcc) = (void *)func_8012d494;
            fairyEnterRunMode(extra, 6);
        }
    }
}

void marioAddAngeko(void) {
    MarioWork * mp = &lbl_80510458;
    if (mp->flag4 & 0x80000U) {
        return;
    }
    if (mp->flag4 & 0x200000U) {
        marioRemoveTamara();
    }
    mp->flag4 |= 0x80000U;
    fairyExtraEntry(1);
}

void marioRemoveAngeko(void) {
    if (lbl_80510458.flag4 & 0x80000) {
        lbl_80510458.flag4 &= ~0x80000U;
        fairyFreeExtra();
    }
}

void func_8012d98c(void) {
    u16 * gw = (u16 *)guideGetWork();
    marioChangeCharacter(lbl_80510458.savedChar);
    lbl_80510458.flag4 &= ~6U;
    *gw = (u16)(*gw & ~0x80U);
    fairyOn();
    lbl_80510458.flag4 &= ~8U;
}

u32 func_8012dab0(void) {
    return (lbl_80510458.flag4 >> 3) & 1;
}


extern f32 func_8013b218(void);
extern f32 func_8013bf1c(void);
extern s32* func_80115970(void);
extern void func_80115fd4(void);
extern s32 animGroupBaseAsync(const char* name, s32 type, void* cb);
extern s32 animPoseEntry(const char* name, s32 type);
extern void animPoseSetDispCallback(s32 id, void* cb, void* param);
extern u32 hitGetAttr(void* hit);
extern void func_801bf5cc(void);
extern void func_801bf554(void* mp);
extern void func_801bf60c(void);
extern s32 func_80176d64(void);
extern void PSVECSubtract(const Vec3* a, const Vec3* b, Vec3* ab);
extern void QUATMtx(void* q, const Mtx34 m);
extern void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern f64 sqrt(f64 x);
extern s32 lbl_805ae8f4;
extern u8 lbl_805119c8[];
extern const char* lbl_804265e8[];
extern const char* lbl_80426608[];

s32 func_8012c0f8(f32* out, f32 maxVal);
s32 func_8012c188(f32* out, f32 maxVal);
void func_80121e58(void);
s32 func_8012a064(void);
void func_8012cc98(void);
void func_8012c948(void);
s32 marioPoseInit(void);
void func_8012ba68(void);
void marioSetPaneBoundaries(f32* bounds);
void marioEffectFlagOn(u8 flag);
s32 func_8012217c(u8* mp, s32 shapeIdx);
void func_80123f0c(void);
void func_80125854(void);
void func_801280f8(void);

s32 func_8012c0f8(f32* out, f32 maxVal) {
    u8* mp = (u8*)&lbl_80510458;
    f32 v = func_8013b218();
    if (maxVal > v) {
        if (v <= 0.0f) {
            *out = 0.1f;
        } else {
            *out = v / maxVal;
        }
        return 1;
    }
    *out = *(f32*)(mp + 0xc8);
    return 0;
}

s32 func_8012c188(f32* out, f32 maxVal) {
    u8* mp = (u8*)&lbl_80510458;
    f32 v = func_8013bf1c();
    if (maxVal > v) {
        if (v <= 0.0f) {
            *out = 0.1f;
        } else {
            *out = v / maxVal;
        }
        return 1;
    }
    *out = *(f32*)(mp + 0xcc);
    return 0;
}

void func_80121e58(void) {
    u8* mp = (u8*)&lbl_80510458;
    f32 target;
    if (4.0f * *(f32*)(mp + 0x11c) > 12.0f) {
        target = 12.0f;
    } else {
        f32 v = func_80118f40();
        f32 spd = *(f32*)(mp + 0x11c);
        if (spd > v + 0.5f) {
            target = 4.0f * func_80118f80();
        } else if (spd > 1.0f) {
            target = 4.0f * func_80118f40();
        } else if (spd > 0.1f) {
            target = spd;
        } else {
            target = 0.0f;
        }
    }
    if (target > lbl_805ae8ec) {
        lbl_805ae8ec = lbl_805ae8ec + 0.3f * lbl_805ae8e8;
        if (lbl_805ae8ec > target) {
            lbl_805ae8ec = target;
        }
    } else {
        lbl_805ae8ec = lbl_805ae8ec - 0.3f * lbl_805ae8e8;
        if (lbl_805ae8ec < target) {
            lbl_805ae8ec = target;
        }
    }
}

s32 func_8012a064(void) {
    u8* mp = (u8*)&lbl_80510458;
    if (*(s8*)(mp + 0x35) != 0 || *(s8*)(mp + 0x34) != 0) {
        return 1;
    }
    if (*(u32*)(mp + 0) & 0x40000000U) {
        return 1;
    }
    switch (*(u16*)(mp + 0x2c)) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x1a:
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x44:
        case 0x47:
        case 0x48:
        case 0x49:
            return 1;
        case 0x1c:
        case 0x4c:
            if (*(f32*)(mp + 0x148) <= 0.0f) {
                return 1;
            }
            break;
        default:
            if (*(u16*)(mp + 0x2c) >= 0x23 && *(u16*)(mp + 0x2c) <= 0x43) {
                return 1;
            }
            break;
    }
    return 0;
}

void func_8012cc98(void) {
    MarioWork * mp = &lbl_80510458;
    s32 * p = func_80115970();
    s32 i;
    if (mp->flag8 & 0x10000000U) {
        for (i = 0; i < 5; i++) {
            if (mp->animPoseIds[i] != -1) {
                animPoseSetDispCallBack2(mp->animPoseIds[i], (void*)func_8012c218, 0);
            }
        }
    } else if (*(u32 *)((u8 *)mp + 0x10) & 0x61U) {
        for (i = 0; i < 5; i++) {
            if (mp->animPoseIds[i] != -1) {
                animPoseSetDispCallBack2(mp->animPoseIds[i], (void*)func_8012c218, 0);
            }
        }
    } else if (p != 0 && *p != 0) {
        for (i = 0; i < 5; i++) {
            if (mp->animPoseIds[i] != -1) {
                animPoseSetDispCallBack2(mp->animPoseIds[i], (void*)func_8012c218, 0);
            }
        }
    }
}

void func_8012c948(void) {
    s32 i;
    MarioWork* mp = &lbl_80510458;
    if (mp->flag8 & 0x10000000U) {
        s32 v = mp->unk_14fe + mp->unk_14fc;
        if (v > 0x40) {
            mp->unk_14fc = 0x40;
        } else if (v < 0) {
            mp->unk_14fc = 0;
            for (i = 0; i < 5; i++) {
                if (mp->animPoseIds[i] != -1) {
                    animPoseSetDispCallBack2(mp->animPoseIds[i], 0, 0);
                }
            }
            mp->flag8 &= ~0x10000000U;
        } else {
            mp->unk_14fc = (u8)v;
        }
    }
    if (!(mp->flag8 & 0x00010000U) && (*(u32*)((u8*)mp + 0x10) & 0x61U)) {
        for (i = 0; i < 5; i++) {
            if (lbl_80510458.animPoseIds[i] != -1) {
                animPoseSetDispCallBack2(lbl_80510458.animPoseIds[i], (void*)func_8012c218, 0);
            }
        }
    }
    func_80115fd4();
}

s32 marioPoseInit(void) {
    const char* name;
    u8* p;
    u8* mp = (u8*)&lbl_80510458;
    p = mp;
    s32 i;
    for (i = 0; i < 2; i++, p += 4) {
        if (*(s32*)(p + 0x24c) == -1) {
            name = 0;
            if (i == 0) {
                name = lbl_804265e8[*(s8*)(mp + 0x38) * 2];
            } else if (i == 1) {
                name = lbl_80426608[*(s8*)(mp + 0x38) * 2];
            }
            if (name != 0) {
                if (animGroupBaseAsync(name, 2, 0) != 0) {
                    *(s32*)(p + 0x24c) = animPoseEntry(name, 2);
                } else {
                    return 0;
                }
            }
        }
    }
    if (*(s32*)(mp + 0x24c) != -1) {
        animPoseSetDispCallback(*(s32*)(mp + 0x24c), (void*)func_8012217c, mp);
    }
    if (*(s32*)(mp + 0x250) != -1) {
        animPoseSetDispCallback(*(s32*)(mp + 0x250), (void*)func_801222a4, mp);
    }
    func_80121f54();
    return 1;
}

void func_8012ba68(void) {
    u8* p;
    u8* mp = (u8*)&lbl_80510458;
    s32 hit = 0;
    if (camCheck3d(*(s32*)(mp + 0x120)) == 1) {
        return;
    }
    if (*(s32*)((u8*)camGetPtr(*(s32*)(mp + 0x120)) + 0x158) != 1) {
        return;
    }
    if (*(s32*)(mp + 0x1c4) != 0) {
        s32 i;
        p = mp;
        for (i = 0; i < *(s32*)(mp + 0x44c); p += 4, i++) {
            void* h = *(void**)(p + 0x3ec);
            if (h != 0 && (hitGetAttr(h) & 0x1000U)) {
                hit = 1;
                break;
            }
        }
    } else {
        void* h = *(void**)(mp + 0x1d8);
        if (h != 0 && (hitGetAttr(h) & 0x1000U)) {
            hit = 1;
        }
    }
    if (hit != 0) {
        u8* mp2 = (u8*)&lbl_80510458;
        void (*cb)(void*) = *(void (**)(void*))(mp2 + 0x14f4);
        if (cb != 0) {
            cb(*(void**)(mp2 + 0x14f8));
        } else {
            *(f32*)(mp2 + 0x64) = 0.0f;
            *(f32*)(mp2 + 0xe8) = 0.0f;
            *(f32*)(mp2 + 0xf4) = 0.0f;
        }
        func_8015bd1c();
    }
}

static inline s32 marioFindPaneInline(const Vec3* pos) {
    f32* p = *(f32**)((u8*)&lbl_80510458 + 0x1554);
    s32 pane;
    if (p == 0) {
        return -1;
    }
    pane = 0;
    while (*p != 2147483648.0f) {
        if (p[0] <= pos->z && pos->z <= p[1]) {
            return pane;
        }
        p += 2;
        pane++;
    }
    return -1;
}

void marioSetPaneBoundaries(f32* bounds) {
    u8* mp = (u8*)&lbl_80510458;
    Vec3 pos;
    s32 pane;
    *(f32**)(mp + 0x1554) = bounds;
    if (*(u16*)(mp + 0x2c) == 0x19) {
        pos = *(Vec3*)(mp + 0x3d8);
    } else {
        pos = *(Vec3*)(mp + 0x5c);
    }
    pane = marioFindPaneInline(&pos);
    if (pane != *(s32*)(mp + 0x1550)) {
        s32 (*cb)(s32) = *(s32 (**)(s32))(mp + 0x1558);
        if (cb != 0) {
            if (cb(pane) != 0) {
                *(s32*)(mp + 0x1550) = pane;
            }
        } else {
            *(s32*)(mp + 0x1550) = pane;
        }
    }
}

void marioEffectFlagOn(u8 flag) {
    u8* mp = (u8*)&lbl_80510458;
    if (*(u8*)(mp + 0x14) == 0) {
        s32 i;
        u8* dst = lbl_805119c8;
        lbl_805ae8f4 = 0;
        for (i = 0; i < 3; i++) {
            *(f32*)(dst + 4) = *(f32*)(mp + 0x5c);
            *(f32*)(dst + 8) = *(f32*)(mp + 0x60);
            *(f32*)(dst + 0xc) = *(f32*)(mp + 0x64);
            if (*(u32*)(mp + 8) & 0x40U) {
                f32 s;
                Mtx34 m2, m1;
                *(s32*)(dst + 0) = 1;
                if (lbl_80510458.flag0 & 0x02000000U) {
                    s = 0.8f;
                } else {
                    s = 2.0f;
                }
                PSMTXScale(m1, 1.0f / (s * *(f32*)(mp + 0xbc)), 1.0f / (s * *(f32*)(mp + 0xc0)), 1.0f / (s * *(f32*)(mp + 0xc4)));
                PSMTXConcat(m1, *(Mtx34*)(mp + 0x130c), m2);
                QUATMtx(dst + 0x10, m2);
            } else {
                *(s32*)(dst + 0) = 0;
                *(f32*)(dst + 0x10) = *(f32*)(mp + 0x180);
            }
            dst += 0x20;
        }
    }
    *(u8*)(mp + 0x14) |= flag;
}

s32 func_8012217c(u8* mp, s32 shapeIdx) {
    u32 flag8;
    u8* p;
    if (*(s8*)(mp + 0x38) == 1 && ((flag8 = *(u32*)(mp + 8)) & 0x08000000U)) {
        if (!(flag8 & 0x00400000U)) {
            s32 idx = 0;
            for (p = mp; *(s32*)(p + 0x26c) != -1; p += 4, idx++) {
                if (idx > 3 && idx < 8 && shapeIdx == *(s32*)(p + 0x26c)) {
                    return 1;
                }
            }
        }
        for (p = mp; *(s32*)(p + 0x294) != -1; p += 4) {
            if (shapeIdx == *(s32*)(p + 0x294)) {
                return 1;
            }
        }
    } else {
        flag8 = *(u32*)(mp + 8);
        if (!(flag8 & 0x00400000U)) {
            for (p = mp; *(s32*)(p + 0x26c) != -1; p += 4) {
                if (shapeIdx == *(s32*)(p + 0x26c)) {
                    return 1;
                }
            }
        } else {
            for (p = mp; *(s32*)(p + 0x294) != -1; p += 4) {
                if (shapeIdx == *(s32*)(p + 0x294)) {
                    return 1;
                }
            }
        }
    }
    if (!((flag8 & 0x00800000U) && !(flag8 & 0x01000000U))) {
        for (p = mp; *(s32*)(p + 0x2bc) != -1; p += 4) {
            if (shapeIdx == *(s32*)(p + 0x2bc)) {
                return 1;
            }
        }
    }
    return 0;
}

void func_80123f0c(void) {
    u8* mp = (u8*)&lbl_80510458;
    func_801bf5cc();
    if (!(*(u32*)(&lbl_80510458) & 1U)) {
        return;
    }
    if (*(s8*)(mp + 0x35) != 0 || *(s8*)(mp + 0x34) != 0) {
        return;
    }
    if (*(u32*)(mp + 0) & 0x02000000U) {
        return;
    }
    switch (*(u16*)(mp + 0x2c)) {
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x2f:
        case 0x47:
        case 0x48:
        case 0x49:
            return;
        default: {
            f32 x0 = *(f32*)(mp + 0x134);
            f32 z0 = *(f32*)(mp + 0x13c);
            func_801bf554(mp);
            *(f32*)(mp + 0x140) = *(f32*)(mp + 0x134) - x0;
            *(f32*)(mp + 0x144) = *(f32*)(mp + 0x13c) - z0;
            func_801bf60c();
            if (func_80176d64() != 0) {
                *(f32*)(mp + 0x134) = 0.0f;
                *(f32*)(mp + 0x13c) = 0.0f;
                *(f32*)(mp + 0x140) = 0.0f;
                *(f32*)(mp + 0x144) = 0.0f;
            }
            break;
        }
    }
}

void func_80125854(void) {
    u8* mp = (u8*)&lbl_80510458;
    Vec3 diff;
    f32 dx, dz, dist;
    *(f32*)(mp + 0x58) = *(f32*)(mp + 0x50);
    *(s32*)(mp + 0x20c) = *(s32*)(mp + 0x1c4);
    PSVECSubtract((Vec3*)(mp + 0x5c), (Vec3*)(mp + 0xe0), &diff);
    dx = PSVECDotProduct((Vec3*)(mp + 0x1364), &diff);
    dz = PSVECDotProduct((Vec3*)(mp + 0x137c), &diff);
    dist = (f32)sqrt(dx * dx + dz * dz);
    if (dist > 0.1f) {
        *(f32*)(mp + 0x114) = dist;
        *(f32*)(mp + 0x118) = 0.0f;
    } else {
        f32 dt = lbl_805ae8e8;
        *(f32*)(mp + 0x118) += dt;
        if (*(f32*)(mp + 0x118) >= 50.0f) {
            *(f32*)(mp + 0x114) = 0.0f;
            *(f32*)(mp + 0x118) = 0.0f;
        }
    }
    *(f32*)(mp + 0x11c) = dist;
    *(f32*)(mp + 0xec) = *(f32*)(mp + 0xe0);
    *(f32*)(mp + 0xf0) = *(f32*)(mp + 0xe4);
    *(f32*)(mp + 0xf4) = *(f32*)(mp + 0xe8);
    *(f32*)(mp + 0xe0) = *(f32*)(mp + 0x5c);
    *(f32*)(mp + 0xe4) = *(f32*)(mp + 0x60);
    *(f32*)(mp + 0xe8) = *(f32*)(mp + 0x64);
    *(u32*)(mp + 0xc) &= ~0x00080000U;
    *(u32*)(mp + 0xc) &= ~0x40000000U;
    *(u16*)(mp + 0x1498) &= ~0x0200U;
    *(f32*)(mp + 0x134) = 0.0f;
    *(f32*)(mp + 0x138) = 0.0f;
    *(f32*)(mp + 0x13c) = 0.0f;
    *(f32*)(mp + 0x140) = 0.0f;
    *(f32*)(mp + 0x144) = 0.0f;
    *(s32*)(mp + 0x30) += 1;
}

void func_801280f8(void) {
    u8* mp = (u8*)&lbl_80510458;
    if (*(u8*)(mp + 0x14) != 0) {
        s32 step = 6;
        s32 timer = *(s32*)(mp + 0x30);
        if (*(u16*)(mp + 0x2c) == 0x2b) {
            step = 4;
        }
        if (timer % step == 0) {
            u8* dst = lbl_805119c8 + lbl_805ae8f4 * 0x20;
            *(f32*)(dst + 4) = *(f32*)(mp + 0x5c);
            *(f32*)(dst + 8) = *(f32*)(mp + 0x60);
            *(f32*)(dst + 0xc) = *(f32*)(mp + 0x64);
            if (*(u32*)(mp + 8) & 0x40U) {
                f32 s;
                Mtx34 m1, m2;
                u8* g = (u8*)&lbl_80510458;
                *(s32*)(dst + 0) = 1;
                s = (lbl_80510458.flag0 & 0x02000000U) ? 0.8f : 2.0f;
                PSMTXScale(m1, 1.0f / (s * *(f32*)(g + 0xbc)), 1.0f / (s * *(f32*)(g + 0xc0)), 1.0f / (s * *(f32*)(g + 0xc4)));
                PSMTXConcat(m1, *(Mtx34*)(mp + 0x130c), m2);
                QUATMtx(dst + 0x10, m2);
            } else {
                *(s32*)(dst + 0) = 0;
                *(f32*)(dst + 0x10) = *(f32*)(mp + 0x180);
            }
            lbl_805ae8f4++;
            if (lbl_805ae8f4 >= 3) {
                lbl_805ae8f4 = 0;
            }
        }
    }
}


s32 func_8012b090(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    u16 mot;
    if (*(f32 *)(mp + 0x48) > 0.0f) {
        return 0;
    }
    mot = *(u16 *)(mp + 0x2c);
    if (mot == 0x14 || mot == 0x15 || mot == 0x19 || mot == 0x18 ||
        mot == 0x16 || mot == 0x17 || mot == 0x1e || mot == 0x1b ||
        mot == 0x1c || mot == 0x44 || mot == 0x49 || mot == 0x47 ||
        mot == 0x48 || mot == 0x13) {
        return 0;
    }
    if (mot >= 0x23 && mot <= 0x43) {
        switch (mot) {
            case 0x24:
                if (func_80167320() == 0) {
                    return 0;
                }
                /* fallthrough */
            case 0x26:
                if (func_80166904() == 0) {
                    return 0;
                }
                break;
            case 0x25:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2b:
            case 0x2c:
            case 0x2d:
                break;
            default:
                return 0;
        }
    }
    if (func_80113cb0() != 0) return 0;
    if (func_801177e4() != 0) return 0;
    if (func_80176a10() != 0) return 0;
    if (func_80176758() != 0) return 0;
    return (*(u32 *)(mp + 0xc) & 0x00300000U) == 0;
}

void func_80128d1c(u8 *mp) {
    Mtx34 mtx, transMtx;
    s32 idx;
    func_80128378(mtx, *(f32 *)(mp + 0x180));
    PSMTXTrans(transMtx,
        *(f32 *)(mp + 0x98) + (*(f32 *)(mp + 0x5c) + *(f32 *)(mp + 0x8c)),
        *(f32 *)(mp + 0x9c) + (*(f32 *)(mp + 0x60) + *(f32 *)(mp + 0x90)),
        *(f32 *)(mp + 0xa0) + (*(f32 *)(mp + 0x64) + *(f32 *)(mp + 0x94)));
    PSMTXConcat(transMtx, mtx, mtx);
    if (*(u32 *)(mp + 8) & 0x40U) {
        PSMTXCopy(mp + 0x130c, mtx);
    }
    {
        u8 *g = ((u8 *)&lbl_80510458);
        f32 zOff = 0.0f;
        switch (*(s8 *)(g + 0x38)) {
            case 1:
                zOff = -1.2f;
                break;
            case 2:
                zOff = -0.7f;
                break;
        }
        if (zOff != 0.0f) {
            Vec3 v;
            Mtx34 m2;
            if (*(u32 *)g & 0x02000000U) {
                zOff = 0.4f * zOff;
            }
            PSVECScale((const Vec3 *)(g + 0x1370), &v, zOff * *(f32 *)(g + 0xc0));
            PSMTXTrans(m2, v.x, v.y, v.z);
            PSMTXConcat(m2, mtx, mtx);
        }
    }
    idx = (lbl_80510458.flag8 & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), mtx, 1, 0.0f, 1.0f);
    idx = (lbl_80510458.flag8 & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), mtx, 2, 0.0f, 1.0f);
    idx = (lbl_80510458.flag8 & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), mtx, 3, 0.0f, 1.0f);
}

void func_8012a168(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    if (func_8012a064() != 0) {
        *(f32 *)(mp + 0x164) = 1.0f;
        return;
    }
    if (func_8016c694() != 0) {
        u16 mot = *(u16 *)(mp + 0x2c);
        s32 inc = 0;
        if (mot == 1 || mot == 2) {
            inc = 1;
        } else if (mot == 0x45) {
            if (func_80113cb0() == 0) {
                inc = 1;
            }
        } else if (mot == 0x46) {
            if (func_801177e4() == 0 && func_80117ae8() == 0) {
                inc = 1;
            }
        }
        if (!(*(f32 *)(mp + 0x14b4) > 0.0f)) {
            if (inc != 0) {
                *(f32 *)(mp + 0x164) += lbl_805ae8e8 * (1.0f / 30.0f);
                if (*(f32 *)(mp + 0x164) > 2.0f) {
                    *(f32 *)(mp + 0x164) = 2.0f;
                }
            } else if (*(u32 *)mp & 0x00030000U) {
                if (*(f32 *)(mp + 0x148) <= func_80119000()) {
                    *(f32 *)(mp + 0x164) = 1.0f;
                }
            }
        }
    } else {
        u16 mot = *(u16 *)(mp + 0x2c);
        s32 dec = 0;
        s32 clamp = 0;
        if (mot == 1 || mot == 2 || mot == 0x45 || mot == 0x46) {
            dec = 1;
        } else if (mot == 4) {
            dec = 1;
            if (*(u32 *)mp & 0x00030000U) {
                clamp = 1;
            }
        } else if (mot == 3 || mot == 0xa || mot == 0xb) {
            dec = 1;
            clamp = 1;
        }
        if (dec != 0) {
            *(f32 *)(mp + 0x164) -= lbl_805ae8e8 * (1.0f / 30.0f);
            if (*(f32 *)(mp + 0x164) < 1.0f) {
                *(f32 *)(mp + 0x164) = 1.0f;
            }
        }
        if (clamp != 0 && *(f32 *)(mp + 0x160) > func_80118f80()) {
            *(f32 *)(mp + 0x160) = func_80118f80();
        }
    }
}

void func_801275dc(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    s32 ok = 1;
    if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
        ok = 0;
    } else if ((u32)(*(s32 *)(mp + 0x1360) - 2) <= 1U) {
        ok = 0;
    }
    if (*(s8 *)(mp + 0x38) == 0) {
        if ((*(u32 *)(mp + 8) & 0x40000004U) || (*(u32 *)mp & 0x40000000U)) {
            ok = 0;
        }
    } else {
        ok = 0;
    }
    if (ok != 0) {
        u8 *g = ((u8 *)&lbl_80510458);
        f32 ang = *(f32 *)(g + 0x174);
        if (*(u32 *)(g + 8) & 0x20U) {
            Vec3 b, a;
            a.x = PSVECDotProduct((const Vec3 *)(g + 0x1364), (const Vec3 *)(g + 0x5c));
            a.y = PSVECDotProduct((const Vec3 *)(g + 0x1370), (const Vec3 *)(g + 0x5c));
            a.z = PSVECDotProduct((const Vec3 *)(g + 0x137c), (const Vec3 *)(g + 0x5c));
            b.x = PSVECDotProduct((const Vec3 *)(g + 0x1364), (const Vec3 *)(g + 0x155c));
            b.y = PSVECDotProduct((const Vec3 *)(g + 0x1370), (const Vec3 *)(g + 0x155c));
            b.z = PSVECDotProduct((const Vec3 *)(g + 0x137c), (const Vec3 *)(g + 0x155c));
            if (camCheck3d(*(s32 *)(g + 0x120)) == 0) {
                ang = func_801504e8(angleABf(a.x, 0.0f, b.x, 0.0f));
            } else {
                ang = func_801504e8(angleABf(a.x, a.z, b.x, b.z));
            }
        }
        ang = func_801504e8(ang - *(f32 *)(mp + 0x170));
        if (ang >= 290.0f || ang <= 70.0f) {
            const char *pose = (const char *)toRearPose(*(const char **)(mp + 0x1c));
            if (pose != 0) {
                *(u32 *)(mp + 8) |= 0x80000000U;
                marioChgPose(pose);
            } else if (toFrontPose(*(const char **)(mp + 0x1c)) == 0) {
                *(u32 *)(mp + 8) &= ~0x80000000U;
            }
        } else {
            const char *pose;
            *(u32 *)(mp + 8) &= ~0x80000000U;
            pose = (const char *)toFrontPose(*(const char **)(mp + 0x1c));
            if (pose != 0) {
                marioChgPose(pose);
            }
        }
    } else if (*(u32 *)(mp + 8) & 0x80000000U) {
        const char *pose;
        *(u32 *)(mp + 8) &= ~0x80000000U;
        pose = (const char *)toFrontPose(*(const char **)(mp + 0x1c));
        if (pose != 0) {
            marioChgPose(pose);
        }
    }
}

void marioReset(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    func_80130c80(9);
    func_801560f0(9);
    if (*(u32 *)(mp + 4) & 0x00200000U) {
        *(u32 *)(mp + 4) &= ~0x00200000U;
        fairyFreeExtra();
    }
    if (*(u32 *)(((u8 *)&lbl_80510458) + 4) & 0x00080000U) {
        *(u32 *)(((u8 *)&lbl_80510458) + 4) &= ~0x00080000U;
        fairyFreeExtra();
    }
    *(u32 *)(mp + 8) = 0;
    *(u32 *)(mp + 4) = 0;
    *(u32 *)(mp + 0xc) = 0;
    marioUpdateCharProperties();
    *(u32 *)mp &= ~0x00100000U;
    if ((*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x40000000U) && *(const char **)(((u8 *)&lbl_80510458) + 0x20) != NULL) {
        animPoseSetPaperAnimGroup(*(s32 *)(((u8 *)&lbl_80510458) + 0x24c), NULL, 0);
        *(u32 *)(((u8 *)&lbl_80510458) + 0x20) = 0;
        *(u32 *)(((u8 *)&lbl_80510458) + 8) &= ~0x40000000U;
        if (*(s32 *)(((u8 *)&lbl_80510458) + 0x260) >= 0) {
            animPaperPoseRelease(*(s32 *)(((u8 *)&lbl_80510458) + 0x260));
            *(s32 *)(((u8 *)&lbl_80510458) + 0x260) = -1;
        }
    }
    if ((*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x40000000U) && !(*(u32 *)(((u8 *)&lbl_80510458) + 8) & 2U) && !(*(u32 *)((u8 *)&lbl_80510458) & 0x40000000U)) {
        const char *name = *(const char **)(((u8 *)&lbl_80510458) + 0x20);
        if (name == NULL || strcmp(name, NULL) != 0) {
            *(u32 *)(((u8 *)&lbl_80510458) + 0x20) = 0;
            *(u16 *)(((u8 *)&lbl_80510458) + 0x24) = 0;
            *(u32 *)(((u8 *)&lbl_80510458) + 0xc) |= 0x2000U;
        }
    }
    *(u32 *)(mp + 8) &= ~8U;
    *(u32 *)(mp + 8) &= ~0x100U;
    {
        Vec3 z4 = {0.0f, 0.0f, 0.0f};
        Vec3 z3 = {0.0f, 0.0f, 0.0f};
        Vec3 z2 = {0.0f, 0.0f, 0.0f};
        Vec3 z1 = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(((u8 *)&lbl_80510458) + 0xb0) = z1;
        *(Vec3 *)(((u8 *)&lbl_80510458) + 0xa4) = z2;
        *(Vec3 *)(((u8 *)&lbl_80510458) + 0x8c) = z3;
        *(Vec3 *)(((u8 *)&lbl_80510458) + 0x98) = z4;
    }
    *(f32 *)(mp + 0x148) = 0.0f;
    marioChgMot(0);
    fairyOn();
}

void marioResetHitObj(const char *name) {
    u8 *mp = ((u8 *)&lbl_80510458);
    if (*(void **)(mp + 0x1bc) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1bc)), name) == 0) *(void **)(mp + 0x1bc) = NULL;
    if (*(void **)(mp + 0x1c0) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1c0)), name) == 0) *(void **)(mp + 0x1c0) = NULL;
    if (*(void **)(mp + 0x1c4) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1c4)), name) == 0) *(void **)(mp + 0x1c4) = NULL;
    if (*(void **)(mp + 0x1c8) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1c8)), name) == 0) *(void **)(mp + 0x1c8) = NULL;
    if (*(void **)(mp + 0x1cc) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1cc)), name) == 0) *(void **)(mp + 0x1cc) = NULL;
    if (*(void **)(mp + 0x1d0) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1d0)), name) == 0) *(void **)(mp + 0x1d0) = NULL;
    if (*(void **)(mp + 0x1d4) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1d4)), name) == 0) *(void **)(mp + 0x1d4) = NULL;
    if (*(void **)(mp + 0x1d8) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1d8)), name) == 0) *(void **)(mp + 0x1d8) = NULL;
    if (*(void **)(mp + 0x1e0) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1e0)), name) == 0) *(void **)(mp + 0x1e0) = NULL;
    if (*(void **)(mp + 0x1fc) != NULL && strcmp(hitGetName(*(void **)(mp + 0x1fc)), name) == 0) *(void **)(mp + 0x1fc) = NULL;
    if (*(void **)(mp + 0x200) != NULL && strcmp(hitGetName(*(void **)(mp + 0x200)), name) == 0) *(void **)(mp + 0x200) = NULL;
    if (*(void **)(mp + 0x204) != NULL && strcmp(hitGetName(*(void **)(mp + 0x204)), name) == 0) *(void **)(mp + 0x204) = NULL;
}

void func_80128fd4(Vec3 *pos, Mtx34 mtx, u8 alpha) {
    u8 *mp = ((u8 *)&lbl_80510458);
    Mtx34 m;
    f32 zOff;
    struct LocalCol4 { u8 r, g, b, a; };
    struct LocalCol4 col;
    struct LocalCol4 argCol;
    s32 idx;
    PSMTXTrans(m, pos->x, pos->y, pos->z);
    PSMTXConcat(m, mtx, m);
    zOff = 0.0f;
    switch (*(s8 *)(mp + 0x38)) {
        case 1:
            zOff = -1.2f;
            break;
        case 2:
            zOff = -0.7f;
            break;
    }
    if (zOff != 0.0f) {
        Vec3 v;
        Mtx34 m2;
        if (*(u32 *)mp & 0x02000000U) {
            zOff = 0.4f * zOff;
        }
        PSVECScale((const Vec3 *)(mp + 0x1370), &v, zOff * *(f32 *)(mp + 0xc0));
        PSMTXTrans(m2, v.x, v.y, v.z);
        PSMTXConcat(m2, m, m);
    }
    if (*(u8 *)(mp + 0x14) & 4U) {
        struct LocalCol4 tmp1 = { lbl_805b250c, lbl_805b250d, lbl_805b250e, alpha };
        col = tmp1;
    } else if (*(u8 *)(mp + 0x14) & 8U) {
        struct LocalCol4 tmp2 = { lbl_805b2510, lbl_805b2511, lbl_805b2512, alpha };
        col = tmp2;
    } else {
        struct LocalCol4 tmp3 = { lbl_805b2514, lbl_805b2515, lbl_805b2516, alpha };
        col = tmp3;
    }
    argCol = col;
    idx = (*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x80000000U) ? 1 : 0;
    animPoseSetMaterialEvtColor(*(s32 *)(mp + 0x24c + idx * 4), *(MarioGXColor *)&argCol);
    idx = (*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), m, 1, 0.0f, 1.0f);
    idx = (*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), m, 2, 0.0f, 1.0f);
    idx = (*(u32 *)(((u8 *)&lbl_80510458) + 8) & 0x80000000U) ? 1 : 0;
    animPoseDrawMtx(*(s32 *)(mp + 0x24c + idx * 4), m, 3, 0.0f, 1.0f);
}

void func_80121f54(void) {
    struct LocalMpGrp {
        u8 pad0[0x38];
        s8 charId;
        u8 pad1[0x24c - 0x39];
        s32 animId0;
        s32 animId1;
        u8 pad2[0x26c - 0x254];
        s32 grp0[10];
        s32 grp1[10];
        s32 grp2[10];
        s32 grp3[5];
        s32 grp4[5];
    };
    struct LocalMpGrp *mp = (struct LocalMpGrp *)&lbl_80510458;
    const char * const *tbl = lbl_804265e8;
    const char * const *list;
    s32 i;
    switch (mp->charId) {
        case 0:
        case 3:
            list = &tbl[16];
            break;
        case 1:
            list = &tbl[22];
            break;
        case 2:
            list = &tbl[32];
            break;
    }
    for (i = 0; list[i] != NULL; i++) {
        mp->grp0[i] = animPoseGetGroupIdx(mp->animId0, list[i]);
    }
    mp->grp0[i] = -1;

    switch (mp->charId) {
        case 0:
        case 2:
        case 3:
            list = lbl_805ae8f0;
            break;
        case 1:
            list = &tbl[37];
            break;
    }
    for (i = 0; list[i] != NULL; i++) {
        mp->grp1[i] = animPoseGetGroupIdx(mp->animId0, list[i]);
    }
    mp->grp1[i] = -1;

    switch (mp->charId) {
        case 0:
        case 1:
        case 2:
        case 3:
            list = &tbl[42];
            break;
    }
    for (i = 0; list[i] != NULL; i++) {
        mp->grp2[i] = animPoseGetGroupIdx(mp->animId0, list[i]);
    }
    mp->grp2[i] = -1;

    if (mp->charId != 0) {
        mp->grp3[0] = -1;
        mp->grp4[0] = -1;
        return;
    }
    list = &tbl[46];
    for (i = 0; list[i] != NULL; i++) {
        mp->grp3[i] = animPoseGetGroupIdx(mp->animId1, list[i]);
    }
    mp->grp3[i] = -1;

    list = &tbl[52];
    for (i = 0; list[i] != NULL; i++) {
        mp->grp4[i] = animPoseGetGroupIdx(mp->animId1, list[i]);
    }
    mp->grp4[i] = -1;
}


void func_8012cf44(s32 mode);
void func_8012cf44(s32 mode) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (!(lbl_80510458.flag0 & 0x00400000U)) {
        return;
    }
    if (mode == 0) {
        if (!camCheck3d(*(s32 *)(mp + 0x120))) {
            Vec3 pos;
            s32 pane;
            *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x1504);
            if (*(u16 *)(mp + 0x2c) == 0x19) {
                pos.x = *(f32 *)(mp + 0x3d8);
                pos.y = *(f32 *)(mp + 0x3dc);
                pos.z = *(f32 *)(mp + 0x3e0);
            } else {
                pos.x = *(f32 *)(mp + 0x5c);
                pos.y = *(f32 *)(mp + 0x60);
                pos.z = *(f32 *)(mp + 0x64);
            }
            pane = marioGetPaneForPos(&pos);
            if (pane != *(s32 *)(mp + 0x1550)) {
                s32 (*cb)(s32) = *(s32 (**)(s32))(mp + 0x1558);
                if (cb != NULL) {
                    if (cb(pane)) {
                        *(s32 *)(mp + 0x1550) = pane;
                    }
                } else {
                    *(s32 *)(mp + 0x1550) = pane;
                }
            }
        }
    } else {
        if (!camCheck3d(*(s32 *)(mp + 0x120))) {
            Vec3 pos;
            s32 pane;
            *(f32 *)(mp + 0x1504) = *(f32 *)(mp + 0x64);
            *(f32 *)(mp + 0x64) = *(f32 *)(mp + 0x1500);
            if (*(u16 *)(mp + 0x2c) == 0x19) {
                pos.x = *(f32 *)(mp + 0x3d8);
                pos.y = *(f32 *)(mp + 0x3dc);
                pos.z = *(f32 *)(mp + 0x3e0);
            } else {
                pos.x = *(f32 *)(mp + 0x5c);
                pos.y = *(f32 *)(mp + 0x60);
                pos.z = *(f32 *)(mp + 0x64);
            }
            pane = marioGetPaneForPos(&pos);
            if (pane != *(s32 *)(mp + 0x1550)) {
                s32 (*cb)(s32) = *(s32 (**)(s32))(mp + 0x1558);
                if (cb != NULL) {
                    if (cb(pane)) {
                        *(s32 *)(mp + 0x1550) = pane;
                    }
                } else {
                    *(s32 *)(mp + 0x1550) = pane;
                }
            }
        }
    }
}

extern void PSMTXQuat(void *mtx, const void *quat);
extern void PSVECNormalize(const Vec3 *src, Vec3 *dst);
extern f32 PSVecMag(const Vec3 *v);
extern f32 func_8013b218(void);
extern f32 func_80131ad4(void);
extern f32 func_8013bf1c(void);
extern f32 func_801318f8(void);
extern f32 func_80131c5c(void);
extern void func_80133000(Vec3 *pos, Vec3 *dir, Vec3 *outPos, void *outNorm, f32 *dist);
extern void func_801b4fcc(void *ptr, Vec3 *out);
extern double sin(double x);
extern double cos(double x);
extern void sincosf(f32 x, f32 *s, f32 *c);
extern void GXSetZScaleOffset(f32 scale, f32 offset);
extern void mapSetPaperAmbColor(void *color);
extern void mapResetPaperAmbColor(void);
extern u8 *dispGetCurWork(void);
extern u32 animPoseGetFlagF0(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern MarioGXColor animPoseGetMaterialEvtColor(s32 id);
extern s32 lbl_805ae8f4;
extern u8 lbl_805119c8[];

void marioHandleSqaush(void);
void func_801291f8(void);

void marioHandleSqaush(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    f32 dist = 0.0f;
    s32 doneXZ = 0;
    s32 doneY = 0;
    f32 w, h;
    f32 nextY;
    Vec3 v1, v2;

    if (!(lbl_80510458.flag0 & 0x80000000U)) {
        return;
    }

    w = func_8013b218();
    if (!(w <= func_80131ad4())) {
        if (w >= func_80131ad4()) {
            f32 m1, m2, next;
            v1.x = *(f32 *)(mp + 0xbc);
            v1.y = 0.0f;
            v1.z = *(f32 *)(mp + 0xc4);
            v2.x = *(f32 *)(mp + 0xc8);
            v2.y = 0.0f;
            v2.z = *(f32 *)(mp + 0xd0);
            m1 = PSVecMag(&v1);
            m2 = PSVecMag(&v2);
            next = m1; next += 0.05f;
            if (next >= m2) {
                *(f32 *)(mp + 0xbc) = *(f32 *)(mp + 0xc8);
                *(f32 *)(mp + 0xc4) = *(f32 *)(mp + 0xd0);
                doneXZ = 1;
            } else {
                PSVECNormalize(&v1, &v1);
                PSVECScale(&v1, &v1, next);
                *(f32 *)(mp + 0xbc) = v1.x;
                *(f32 *)(mp + 0xc4) = v1.z;
            }
        } else {
            f32 s = w / func_80131ad4();
            *(f32 *)(mp + 0xc4) = s;
            *(f32 *)(mp + 0xbc) = s;
        }
    }

    h = func_8013bf1c();
    if (*(u32 *)(mp + 4) & 0x00400000) {
        Vec3 p, s2, hitPos, s1;
        f32 d;
        PSVECScale((Vec3 *)(mp + 0x1370), &s1, 20.0f);
        PSVECAdd((Vec3 *)(mp + 0x5c), &s1, &p);
        PSVECAdd(&p, (Vec3 *)(mp + 0x68), &p);
        PSVECScale((Vec3 *)(mp + 0x1370), &s2, -1.0f);
        d = 1000.0f;
        func_80133000(&p, &s2, &hitPos, NULL, &d);
        d -= 20.0f;
        if (d < 0.0f) {
            d = 0.0f;
        }
        dist = d;
        h += dist;
    }

    if (!(h <= func_801318f8())) {
        if (h >= func_80131c5c()) {
            f32 oldH = func_801318f8();
            f32 tgt;
            v1.y = *(f32 *)(mp + 0xc0);
            v2.y = *(f32 *)(mp + 0xcc);
            nextY = __fabsf(v1.y);
            tgt = __fabsf(v2.y);
            nextY += 0.05f;
            if (nextY >= tgt) {
                *(f32 *)(mp + 0xc0) = v2.y;
                doneY = 1;
            } else {
                *(f32 *)(mp + 0xc0) = nextY;
            }
            if (*(u32 *)(mp + 4) & 0x00400000) {
                f32 diff = oldH - func_801318f8();
                if (diff > 0.0f) {
                    *(f32 *)(mp + 0x60) += diff;
                } else if (__fabsf(diff) < __fabsf(dist)) {
                    *(f32 *)(mp + 0x60) += diff;
                } else {
                    *(f32 *)(mp + 0x60) -= dist;
                }
            }
        } else if (*(u32 *)(mp + 4) & 0x00400000) {
            f32 oldH = func_801318f8();
            f32 targetY;
            v1.y = *(f32 *)(mp + 0xc0);
            nextY = __fabsf(v1.y);
            targetY = h / func_80131c5c();
            nextY += 0.05f;
            if (nextY >= targetY) {
                *(f32 *)(mp + 0xc0) = targetY;
            } else {
                *(f32 *)(mp + 0xc0) = nextY;
            }
            if (*(u32 *)(mp + 4) & 0x00400000) {
                f32 diff = oldH - func_801318f8();
                if (diff > 0.0f) {
                    *(f32 *)(mp + 0x60) += diff;
                } else if (__fabsf(diff) < __fabsf(dist)) {
                    *(f32 *)(mp + 0x60) += diff;
                } else {
                    *(f32 *)(mp + 0x60) -= dist;
                }
            }
        } else {
            *(f32 *)(mp + 0xc0) = h / func_80131c5c();
        }
    }

    if (doneXZ && doneY) {
        *(u32 *)mp &= ~0x80000000;
    }
}

void func_801289bc(void *mpArg) {
    u8 *mp = (u8 *)mpArg;
    Mtx34 m, t1, t2;
    Vec3 off = {0.0f, 0.0f, 0.0f};
    Vec3 tmp, pos, sc;
    f32 zoff;

    func_80128378(&m, *(f32 *)(mp + 0x180));
    pos.x = *(f32 *)(mp + 0x98) + (*(f32 *)(mp + 0x5c) + *(f32 *)(mp + 0x8c));
    pos.y = *(f32 *)(mp + 0x9c) + (*(f32 *)(mp + 0x60) + *(f32 *)(mp + 0x90));
    pos.z = *(f32 *)(mp + 0xa0) + (*(f32 *)(mp + 0x64) + *(f32 *)(mp + 0x94));

    if (*(void **)(mp + 0x3b0) != NULL && !camCheck3d(*(s32 *)(mp + 0x120))) {
        func_801b4fcc(*(void **)(mp + 0x3b0), &tmp);
        if (__fabsf(compAngle(*(f32 *)(mp + 0x170), 0.0f)) < 45.0f) {
            pos.z = tmp.z;
        } else {
            pos.x = tmp.x;
        }
        off.x = 10.0f * (f32)sin((f64)(0.0174532925f * *(f32 *)(mp + 0x170)));
        off.z = 10.0f * -(f32)cos((f64)(0.0174532925f * *(f32 *)(mp + 0x170)));
    }

    PSMTXTrans(&t1, pos.x + off.x, pos.y + off.y, pos.z + off.z);
    PSMTXConcat(t1, m, m);

    if (*(u32 *)(mp + 8) & 0x2000) {
        GXSetZScaleOffset(0.1f, 0.0f);
    }
    if (*(u32 *)(mp + 8) & 0x40) {
        PSMTXCopy(mp + 0x130c, &m);
    }

    {
        u8 *g = (u8 *)&lbl_80510458;
        zoff = 0.0f;
        switch (*(s8 *)(g + 0x38)) {
            case 1:
                zoff = -1.2f;
                break;
            case 2:
                zoff = -0.7f;
                break;
        }
        if (zoff != 0.0f) {
            if (*(u32 *)g & 0x02000000) {
                zoff = 0.4f * zoff;
            }
            PSVECScale((Vec3 *)(g + 0x1370), &sc, zoff * *(f32 *)(g + 0xc0));
        PSMTXTrans(&t2, sc.x, sc.y, sc.z);
            PSMTXConcat(t2, m, m);
        }
    }

    if (*(u16 *)(mp + 0x2c) == 0x11) {
        u8 c[4] = {255, 255, 255, 255};
        mapSetPaperAmbColor(c);
    }
    if (*(u32 *)mp & 0x00100000) {
        u8 c[4] = {255, 255, 255, 255};
        mapSetPaperAmbColor(c);
    }

    switch (*(u8 *)(dispGetCurWork() + 1)) {
        case 4:
            animPoseDrawMtx(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], &m, 1, 0.0f, 1.0f);
            break;
        case 7:
            animPoseDrawMtx(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], &m, 2, 0.0f, 1.0f);
            break;
        case 10:
        default:
            animPoseDrawMtx(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], &m, 3, 0.0f, 1.0f);
            break;
    }

    mapResetPaperAmbColor();
    if (*(u32 *)(mp + 8) & 0x2000) {
        GXSetZScaleOffset(1.0f, 0.0f);
    }
}

void func_801291f8(void) {
    u8 *mp = ((u8 *)&lbl_80510458);
    u32 oldFlag;
    Vec3 off, pos;
    Mtx34 m, sMtx;
    u8 *entry;
    s32 i, idx;

    oldFlag = animPoseGetFlagF0(((s32 *)(mp + 0x24c))[(*(u32 *)(mp + 8) >> 31) & 1]);
    MarioGXColor col = animPoseGetMaterialEvtColor(((s32 *)(mp + 0x24c))[(*(u32 *)(mp + 8) >> 31) & 1]);

    sincosf(*(f32 *)(mp + 0x170), &off.x, &off.z);
    off.y = 0.0f;
    PSVECScale(&off, &off, 5.0f);

    animPoseSetFlagF0On(((s32 *)(mp + 0x24c))[(*(u32 *)(mp + 8) >> 31) & 1], 0x2000);

    idx = lbl_805ae8f4 - 1;
    if (idx < 0) {
        idx = 2;
    }

    for (i = 0; i < 3; i++) {
        entry = lbl_805119c8 + idx * 0x20;
        u8 alpha;
        if (*(s32 *)entry != 0) {
            f32 sc = (*(u32 *)((u8 *)&lbl_80510458) & 0x02000000) ? 0.8f : 2.0f;
            PSMTXScale(sMtx, sc * *(f32 *)(mp + 0xbc), sc * *(f32 *)(mp + 0xc0), sc * *(f32 *)(mp + 0xc4));
            PSMTXQuat(&m, entry + 0x10);
            PSMTXConcat(m, sMtx, m);
        } else {
            func_80128378(&m, *(f32 *)(entry + 0x10));
        }

        PSVECAdd((Vec3 *)(entry + 4), (Vec3 *)(mp + 0x8c), &pos);
        PSVECAdd(&pos, (Vec3 *)(mp + 0x98), &pos);
        PSVECAdd(&pos, &off, &pos);

        if (*(u16 *)(mp + 0x2c) == 0x2b) {
            if (i == 2) {
                alpha = 0x20;
            } else {
                alpha = (u8)(0x80 - i * 0x40);
            }
        } else {
            alpha = (u8)(0x80 - i * 0x2a);
        }

        func_80128fd4(&pos, m, alpha);

        idx--;
        if (idx < 0) {
            idx = 2;
        }
    }

    animPoseSetFlagF0Off(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], 0x2000);
    animPoseSetFlagF0On(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], oldFlag);
    animPoseSetMaterialEvtColor(((s32 *)(mp + 0x24c))[(*(u32 *)(((u8 *)&lbl_80510458) + 8) >> 31) & 1], col);
}


extern void *gp;
extern f32 reviseAngle(f32 angle);

void func_8012b7f8(Vec3 *out, f32 sx, f32 sy);
void func_8012b7f8(Vec3 *out, f32 sx, f32 sy) {
    u8 *mp = (u8 *)&lbl_80510458;
    Vec3 right;
    Vec3 fwd;
    Vec3 diff;
    Vec3 pos;
    f32 px, py, pz;

    sincosf(reviseAngle(*(f32 *)((u8 *)camGetPtr(5) + 0x180) + 90.0f), &right.x, &right.z);
    right.y = 0.0f;

    if (camCheck3d(5) != 0) {
        u8 *cam;
        f32 dx, dy;

        {
            u32 *dp = (u32 *)&pos;
            u32 *sp = (u32 *)(mp + 0x5c);
            dp[0] = sp[0];
            dp[1] = sp[1];
            dp[2] = sp[2];
        }
        cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
        GXProject(pos.x, pos.y, pos.z, (f32 (*)[4])(cam + 0x54), (f32 *)(cam + 0x38), (f32 *)(cam + 0x20), &px, &py, &pz);
        px -= 304.0f;
        py = 240.0f - py;
        dx = sx - px;
        dy = sy - py;
        PSVECScale(&right, &right, (47.0f * dx) / 80.0f);
        out->x = *(f32 *)(mp + 0x5c) + right.x;
        out->y = *(f32 *)(mp + 0x60) + (47.0f * dy) / 80.0f;
        out->z = *(f32 *)(mp + 0x64) + right.z;
    } else {
        u8 *cam = (u8 *)camGetPtr(5);
        f32 dot;

        sincosf(*(f32 *)((u8 *)camGetPtr(5) + 0x180), &fwd.x, &fwd.z);
        fwd.y = 0.0f;
        PSVECSubtract((Vec3 *)(mp + 0x5c), (Vec3 *)(cam + 0x15c), &diff);
        dot = PSVECDotProduct(&fwd, &diff);
        PSVECScale(&fwd, &diff, dot);
        PSVECAdd((Vec3 *)(cam + 0x15c), &diff, out);

        PSVECScale(&right, &right, (sx / (f32)*(u16 *)((u8 *)gp + 0x18)) * __fabsf(*(f32 *)(cam + 0xf8) - *(f32 *)(cam + 0xfc)));
        PSVECAdd(out, &right, out);
        out->y += (sy / (f32)*(u16 *)((u8 *)gp + 0x1a)) * __fabsf(*(f32 *)(cam + 0xf0) - *(f32 *)(cam + 0xf4));
    }
}


extern void *memset(void *dst, s32 val, u32 n);
extern void func_80130a50(void);
extern void func_80154c80(void);
extern void guideInit(void);
extern void fairyInit(void);
extern void func_801521ec(void);
extern void __assert(const char *file, s32 line, const char *cond);
extern const char lbl_803339a4[];
void marioInit(void);
void marioSetGravity(s32 type);

extern const u8 mario_rodata_pad0[0x110];
const u8 mario_rodata_pad0[0x110] = { 1 };
void marioInit(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    s32 i;

    memset(mp, 0, 0x156c);
    *(s32 *)(mp + 0x18) = 0;
    *(u8 *)(mp + 0x38) = 0;
    *(s32 *)(mp + 0x348) = -1;
    *(s32 *)(mp + 0x34c) = -1;
    *(s32 *)(mp + 0x350) = -1;
    *(s32 *)(mp + 0x354) = -1;
    *(s32 *)(mp + 0x14a8) = -1;
    *(f32 *)(mp + 0x248) = 1.0f;
    *(s32 *)(mp + 0x120) = 5;
    *(u8 *)(mp + 0x39) = 0;
    *(s32 *)(mp + 0x254) = -1;
    *(s32 *)(mp + 0x258) = -1;
    *(s32 *)(mp + 0x25c) = -1;
    *(s32 *)(mp + 0x24c) = -1;
    *(s32 *)(mp + 0x250) = -1;
    *(s32 *)(mp + 0x260) = -1;
    *(s32 *)(mp + 0x264) = -1;
    *(s32 *)(mp + 0x268) = -1;
    marioUpdateCharProperties();

    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        Vec3 one = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(mp + 0x5c) = zero;
        *(Vec3 *)(mp + 0xbc) = one;
        *(Vec3 *)(mp + 0xc8) = one;
        *(Vec3 *)(mp + 0xec) = *(Vec3 *)(mp + 0xe0);
        *(Vec3 *)(mp + 0xe0) = zero;
        *(f32 *)(mp + 0x1a4) = 20.0f;
    }

    marioChgPose(lbl_803339a4 + 0x33);
    marioChgMot(0);

    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(mp + 0x3d8) = zero;
    }
    *(s32 *)(mp + 0x1308) = -1;
    lbl_805ae8f4 = 0;

    {
        u8 *hist = lbl_805119c8;
        for (i = 0; i < 3; i++, hist += 0x20) {
        *(Vec3 *)(hist + 4) = *(Vec3 *)(mp + 0x5c);
        if (*(u32 *)(mp + 8) & 0x40) {
            f32 s;
            f32 cmtx[3][4];
            f32 smtx[3][4];
            *(s32 *)(hist + 0) = 1;
            if (*(u32 *)&lbl_80510458 & 0x02000000) {
                s = 0.8f;
            } else {
                s = 2.0f;
            }
            PSMTXScale(smtx, 1.0f / (s * *(f32 *)(mp + 0xbc)), 1.0f / (s * *(f32 *)(mp + 0xc0)), 1.0f / (s * *(f32 *)(mp + 0xc4)));
            PSMTXConcat(smtx, (const f32 (*)[4])(mp + 0x130c), cmtx);
            QUATMtx(hist + 0x10, cmtx);
        } else {
            *(s32 *)(hist + 0) = 0;
            *(f32 *)(hist + 0x10) = *(f32 *)(mp + 0x180);
        }
        }
    }

    func_80130a50();
    func_80154c80();
    guideInit();
    fairyInit();

    *(s32 *)(mp + 0x1360) = 0;
    {
        Vec3 vx = {1.0f, 0.0f, 0.0f};
        Vec3 vy = {0.0f, 1.0f, 0.0f};
        Vec3 vz = {0.0f, 0.0f, 1.0f};
        *(Vec3 *)(mp + 0x1364) = vx;
        *(Vec3 *)(mp + 0x1370) = vy;
        *(Vec3 *)(mp + 0x137c) = vz;
    }
    *(s32 *)(mp + 0x154c) = -1;
    *(s32 *)(mp + 0x1550) = -1;
    *(f32 *)(mp + 0x164) = 1.0f;
    func_801521ec();
}

extern const char lbl_803339a4[];
extern const u8 mario_rodata_pad1[0x1a0];
const u8 mario_rodata_pad1[0x1a0] = { 1 };
void marioSetGravity(s32 type) {
    Vec3 xTbl[4] = {
        {1.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
    };
    Vec3 yTbl[4] = {
        {0.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f},
    };
    u8 *mp = (u8 *)&lbl_80510458;

    if (!((type >= 0 && type < 4) ? 1 : 0)) {
        __assert(lbl_803339a4, 0x1982, lbl_803339a4 + 0x218);
    }

    {
        Vec3 vz = {0.0f, 0.0f, 1.0f};
        *(s32 *)(mp + 0x1360) = type;
        *(Vec3 *)(mp + 0x1364) = xTbl[type];
        *(Vec3 *)(mp + 0x1370) = yTbl[type];
        *(Vec3 *)(mp + 0x137c) = vz;
    }
}


extern s32 func_80176688(void);
extern f32 lbl_805ae8e8;
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern s32 pouchGetAttack(void);
extern s32 pouchCheckHaveItem(s32 id);
extern s32 pouchGetCardCount(s32 id);
extern void *npcGetTribe(s32 tribeId);

f32 func_80126e6c(void);
void marioMakeDispDir(void);
void func_80129dfc(void);
s32 marioCalcDamageToEnemy(s32 attackType, s32 tribeId);

#pragma dont_inline on
f32 func_80126e6c(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    f32 ang = *(f32 *)(mp + 0x174);
    f32 rel;
    f32 ret;
    s32 flag;
    s32 cond;

    if (*(u32 *)(mp + 8) & 0x20) {
        Vec3 v2;
        Vec3 v1;
        v1.x = PSVECDotProduct((const Vec3 *)(mp + 0x1364), (const Vec3 *)(mp + 0x5c));
        v1.y = PSVECDotProduct((const Vec3 *)(mp + 0x1370), (const Vec3 *)(mp + 0x5c));
        v1.z = PSVECDotProduct((const Vec3 *)(mp + 0x137c), (const Vec3 *)(mp + 0x5c));
        v2.x = PSVECDotProduct((const Vec3 *)(mp + 0x1364), (const Vec3 *)(mp + 0x155c));
        v2.y = PSVECDotProduct((const Vec3 *)(mp + 0x1370), (const Vec3 *)(mp + 0x155c));
        v2.z = PSVECDotProduct((const Vec3 *)(mp + 0x137c), (const Vec3 *)(mp + 0x155c));
        if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
            ang = func_801504e8(angleABf(v1.x, 0.0f, v2.x, 0.0f));
        } else {
            ang = func_801504e8(angleABf(v1.x, v1.z, v2.x, v2.z));
        }
    }

    rel = func_801504e8(ang - *(f32 *)(mp + 0x170));
    ret = (f32)(s32)(*(f32 *)(mp + 0x184) + 0.5f);
    if (!(*(u32 *)(mp + 8) & 0x01000000)) {
        if (ret == 290.0f || ret == 250.0f) {
            ret = 180.0f;
            if (rel >= 180.0f) {
                ret = 0.0f;
            }
        }
    }

    flag = 0;
    if (seqGetSeq() != 2) {
        cond = 0;
    } else if (*(s8 *)((u8 *)&lbl_80510458 + 0x35) != 0) {
        cond = 0;
    } else {
        cond = (func_80176688() != 0);
    }

    if (!cond || *(s8 *)((u8 *)&lbl_80510458 + 0x34) != 0 || (*(u32 *)(mp + 0) & 0x10)) {
        if (*(f32 *)(mp + 0x148) || (*(u32 *)(mp + 8) & 0x20)) {
            flag = 1;
        }
    } else {
        if (*(u16 *)(mp + 0x2c) == 5 && (*(u32 *)(mp + 0) & 0x01000000)) {
            flag = 1;
        } else {
            if (*(f32 *)(mp + 0x168)) {
                flag = 1;
            }
            if (*(u16 *)(mp + 0x2c) == 0x46 && *(f32 *)(mp + 0x148)) {
                flag = 1;
            }
            if (*(f32 *)(mp + 0x14b4) > 0.0f || (*(u16 *)(mp + 0x1498) & 0x200)) {
                flag = 0;
            }
        }
    }

    if (flag) {
        if (rel >= 190.0f && rel <= 350.0f) {
            ret = 0.0f;
        } else if (rel >= 10.0f && rel <= 170.0f) {
            ret = 180.0f;
        }
    }
    return ret;
}
#pragma dont_inline off

void marioMakeDispDir(void) {
    u8 *mp = (u8 *)&lbl_80510458;

    if (*(u32 *)(mp + 8) & 0x01000000) {
        return;
    }

    if (*(u32 *)(mp + 0) & 0x40000000) {
        if (!camCheck3d(*(s32 *)(mp + 0x120))) {
            *(f32 *)(mp + 0x184) = func_80126e6c();
        } else {
            *(f32 *)(mp + 0x184) = 270.0f;
        }
        *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
        return;
    }

    if (!(*(u32 *)(mp + 8) & 0x100)) {
        *(f32 *)(mp + 0x184) = func_80126e6c();
        if (*(u32 *)(mp + 8) & 0x200) {
            *(f32 *)(mp + 0x180) = *(f32 *)(mp + 0x184);
        }
        if (*(f32 *)(mp + 0x180) == *(f32 *)(mp + 0x184)) {
            *(u32 *)(mp + 0xc) &= ~0x100;
            return;
        }
    }

    if (*(u16 *)(mp + 0x2c) == 0x10) {
        if (*(f32 *)(mp + 0x180) <= 180.0f) {
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0x180) = 0.0f;
                *(u32 *)(mp + 0xc) &= ~0x100;
            } else if (*(f32 *)(mp + 0x184) == 180.0f) {
                *(f32 *)(mp + 0x180) = 180.0f;
                *(u32 *)(mp + 0xc) &= ~0x100;
            }
        } else {
            if (*(f32 *)(mp + 0x184) == 0.0f) {
                *(f32 *)(mp + 0x180) = 0.0f;
                *(u32 *)(mp + 0xc) &= ~0x100;
            } else {
                *(f32 *)(mp + 0x180) = 180.0f;
                *(u32 *)(mp + 0xc) &= ~0x100;
            }
        }
        return;
    }

    if (*(f32 *)(mp + 0x180) <= 180.0f) {
        f32 target = (f32)(s32)*(f32 *)(mp + 0x184);
        if (target == 0.0f) {
            f32 delta;
            if (*(u32 *)(mp + 0xc) & 0x400) {
                *(u32 *)(mp + 0xc) &= ~0x400;
                *(u32 *)(mp + 0xc) &= ~0x100;
            }
            *(u32 *)(mp + 0xc) |= 0x200;
            if ((*(u32 *)(mp + 0xc) & 0x100) == 0) {
                delta = (-30.0f - *(f32 *)(mp + 0x180)) * 0.125f * lbl_805ae8e8;
            } else {
                delta = (10.0f - *(f32 *)(mp + 0x180)) * 0.3f * lbl_805ae8e8;
            }
            *(f32 *)(mp + 0x180) += delta;
            if (!(*(u32 *)(mp + 0xc) & 0x100)) {
                if (*(f32 *)(mp + 0x180) < -20.0f) {
                    *(u32 *)(mp + 0xc) |= 0x100;
                }
            } else {
                if (*(f32 *)(mp + 0x180) >= 0.0f) {
                    *(f32 *)(mp + 0x180) = 0.0f;
                    *(u32 *)(mp + 0xc) &= ~0x100;
                }
            }
        } else if (target == 180.0f) {
            f32 delta;
            if (*(u32 *)(mp + 0xc) & 0x200) {
                *(u32 *)(mp + 0xc) &= ~0x300;
            }
            *(u32 *)(mp + 0xc) |= 0x400;
            if ((*(u32 *)(mp + 0xc) & 0x100) == 0) {
                delta = (210.0f - *(f32 *)(mp + 0x180)) * 0.125f * lbl_805ae8e8;
            } else {
                delta = (170.0f - *(f32 *)(mp + 0x180)) * 0.3f * lbl_805ae8e8;
            }
            *(f32 *)(mp + 0x180) += delta;
            if (!(*(u32 *)(mp + 0xc) & 0x100)) {
                if (*(f32 *)(mp + 0x180) > 200.0f) {
                    *(u32 *)(mp + 0xc) |= 0x100;
                }
            } else {
                if (*(f32 *)(mp + 0x180) <= 180.0f) {
                    *(f32 *)(mp + 0x180) = 180.0f;
                    *(u32 *)(mp + 0xc) &= ~0x100;
                }
            }
        }
    } else {
        if (*(f32 *)(mp + 0x184) == 0.0f) {
            f32 delta;
            if (*(u32 *)(mp + 0xc) & 0x400) {
                *(u32 *)(mp + 0xc) &= ~0x400;
                *(u32 *)(mp + 0xc) &= ~0x100;
            }
            *(u32 *)(mp + 0xc) |= 0x200;
            if ((*(u32 *)(mp + 0xc) & 0x100) == 0) {
                delta = (-30.0f - *(f32 *)(mp + 0x180)) * 0.125f * lbl_805ae8e8;
            } else {
                delta = (10.0f - *(f32 *)(mp + 0x180)) * 0.3f * lbl_805ae8e8;
            }
            *(f32 *)(mp + 0x180) += delta;
            if (!(*(u32 *)(mp + 0xc) & 0x100)) {
                if (*(f32 *)(mp + 0x180) < -20.0f) {
                    *(u32 *)(mp + 0xc) |= 0x100;
                }
            } else {
                if (*(f32 *)(mp + 0x180) >= 0.0f) {
                    *(f32 *)(mp + 0x180) = 0.0f;
                    *(u32 *)(mp + 0xc) &= ~0x100;
                }
            }
        } else if (*(f32 *)(mp + 0x184) == 180.0f) {
            f32 delta;
            if (*(u32 *)(mp + 0xc) & 0x200) {
                *(u32 *)(mp + 0xc) &= ~0x300;
            }
            *(u32 *)(mp + 0xc) |= 0x400;
            if ((*(u32 *)(mp + 0xc) & 0x100) == 0) {
                delta = (210.0f - *(f32 *)(mp + 0x180)) * 0.125f * lbl_805ae8e8;
            } else {
                delta = (170.0f - *(f32 *)(mp + 0x180)) * 0.3f * lbl_805ae8e8;
            }
            *(f32 *)(mp + 0x180) += delta;
            if (!(*(u32 *)(mp + 0xc) & 0x100)) {
                if (*(f32 *)(mp + 0x180) > 200.0f) {
                    *(u32 *)(mp + 0xc) |= 0x100;
                } else if (*(f32 *)(mp + 0x180) <= 180.0f) {
                    *(f32 *)(mp + 0x180) = 180.0f;
                    *(u32 *)(mp + 0xc) &= ~0x100;
                }
            }
        }
    }
}

void func_80129dfc(void) {
    u8 *mp = (u8 *)&lbl_80510458;

    if (*(u32 *)&lbl_80510458 & 0x10) {
        return;
    }
    if (camCheck3d(*(s32 *)(mp + 0x120))) {
        return;
    }

    if (*(u32 *)(mp + 0x1360) <= 1) {
        f32 ang = angleABf(0.0f, 0.0f, (f32)*(s8 *)(mp + 0x316), (f32)*(s8 *)(mp + 0x317));
        f32 s = (f32)sin(0.017453292f * ang);
        f32 v = *(f32 *)(mp + 0x168) * s;
        f32 diff;
        *(f32 *)(mp + 0x168) = __fabsf(v);
        diff = compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), *(f32 *)(mp + 0x16c));
        {
            f32 ad = __fabsf(diff);
            if (ad < 1.0f || ad > 179.0f) {
                *(f32 *)(mp + 0x168) = 0.0f;
                *(f32 *)(mp + 0x16c) = 0.0f;
            } else if (diff > 0.0f) {
                *(f32 *)(mp + 0x16c) = (f32)(s32)(func_801504e8(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180) + 90.0f) + 0.5f);
            } else {
                *(f32 *)(mp + 0x16c) = (f32)(s32)(func_801504e8(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180) - 90.0f) + 0.5f);
            }
        }
    } else {
        f32 ang = angleABf(0.0f, 0.0f, (f32)*(s8 *)(mp + 0x316), (f32)*(s8 *)(mp + 0x317));
        f32 c = (f32)cos(0.017453292f * ang);
        f32 v = *(f32 *)(mp + 0x168) * c;
        f32 diff;
        *(f32 *)(mp + 0x168) = __fabsf(v);
        diff = compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), *(f32 *)(mp + 0x16c));
        diff = __fabsf(diff);
        if (diff > 89.0f && diff < 91.0f) {
            *(f32 *)(mp + 0x168) = 0.0f;
            *(f32 *)(mp + 0x16c) = 0.0f;
        } else if (diff < 90.0f) {
            *(f32 *)(mp + 0x16c) = 90.0f;
        } else {
            *(f32 *)(mp + 0x16c) = 270.0f;
        }
    }
}

s32 marioCalcDamageToEnemy(s32 attackType, s32 tribeId) {
    s32 dmg = pouchGetAttack();
    u8 *mp = (u8 *)&lbl_80510458;

    if (attackType == 0xb) {
        dmg = 99;
    }

    switch (attackType) {
        case 0x13:
            dmg *= 2;
            break;
        case 0x0e:
            dmg *= 2;
            break;
        case 0x0f:
            if (*(u8 *)(mp + 0x38) == 2) {
                dmg *= 4;
            } else {
                dmg *= 2;
            }
            break;
        case 0x01:
            dmg *= 2;
            break;
        case 0x08:
            dmg *= 2;
            break;
        case 0x04:
            dmg *= 2;
            break;
        case 0x05:
            dmg *= 2;
            break;
    }

    if (*(u32 *)(mp + 0) & 0x40000000) {
        dmg *= 2;
    } else if (*(u32 *)(mp + 0x10) & 0x40) {
        dmg *= 2;
    }

    switch (*(s8 *)(mp + 0x38)) {
        case 0:
            if (pouchCheckHaveItem(0x20a)) {
                dmg *= pouchGetCardCount(0x20a) + 1;
            }
            break;
        case 1:
            if (pouchCheckHaveItem(0x20b)) {
                dmg *= pouchGetCardCount(0x20b) + 1;
            }
            break;
        case 2:
            if (pouchCheckHaveItem(0x1ca)) {
                dmg *= pouchGetCardCount(0x1ca) + 1;
            }
            if (attackType == 0) {
                dmg *= 2;
            }
            break;
        case 3:
            if (pouchCheckHaveItem(0x209)) {
                dmg *= pouchGetCardCount(0x209) + 1;
            }
            break;
    }

    if (tribeId >= 0) {
        s32 card = *(s32 *)((u8 *)npcGetTribe(tribeId) + 8);
        if (card != 0 && pouchCheckHaveItem(card)) {
            dmg *= pouchGetCardCount(card) + 1;
        }
    }

    switch (attackType) {
        case 0x12:
            dmg = (s32)((f32)dmg * 0.5f + 0.9f);
            break;
    }

    return dmg;
}


extern void func_80131ee8(void);

typedef struct MarioCharVec3 {
    f32 x, y, z;
} MarioCharVec3;

void marioUpdateCharProperties(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (lbl_80510458.flag0 & 0x40000000U) {
        s32 ch = *(s8 *)(mp + 0x38);
        f32 *tbl = (f32 *)((u8 *)lbl_804266c8 + ch * 0x14);
        switch (ch) {
            case 0:
            case 3:
                *(f32 *)(mp + 0x19c) = 150.0f;
                *(f32 *)(mp + 0x194) = 150.0f;
                *(f32 *)(mp + 0x1a0) = 200.0f;
                *(f32 *)(mp + 0x198) = 200.0f;
                break;
            case 1:
                *(f32 *)(mp + 0x19c) = 150.0f;
                *(f32 *)(mp + 0x194) = 150.0f;
                *(f32 *)(mp + 0x1a0) = 275.0f;
                *(f32 *)(mp + 0x198) = 275.0f;
                break;
            case 2:
                *(f32 *)(mp + 0x19c) = 200.0f;
                *(f32 *)(mp + 0x194) = 200.0f;
                *(f32 *)(mp + 0x1a0) = 290.0f;
                *(f32 *)(mp + 0x198) = 290.0f;
                break;
        }
        *(f32 *)(mp + 0x14c) = 1.5f * tbl[2];
        *(f32 *)(mp + 0x150) = 1.5f * tbl[3];
        *(f32 *)(mp + 0x158) = 1.5f * tbl[4];
        func_80131ee8();
    } else if (*(u32 *)(mp + 4) & 0x4000U) {
        s32 ch = *(s8 *)(mp + 0x38);
        f32 *tbl = (f32 *)((u8 *)lbl_804266c8 + ch * 0x14);
        if (ch == 2) {
            *(f32 *)(mp + 0x1a0) = 7.5f;
            *(f32 *)(mp + 0x198) = 7.5f;
        } else {
            *(f32 *)(mp + 0x1a0) = 5.0f;
            *(f32 *)(mp + 0x198) = 5.0f;
        }
        *(f32 *)(mp + 0x19c) = 7.5f;
        *(f32 *)(mp + 0x194) = 7.5f;
        *(f32 *)(mp + 0x14c) = tbl[2];
        *(f32 *)(mp + 0x150) = tbl[3];
        *(f32 *)(mp + 0x158) = tbl[4];
        func_80131ee8();
    } else {
        s32 ch = *(s8 *)(mp + 0x38);
        f32 *tbl = (f32 *)((u8 *)lbl_804266c8 + ch * 0x14);
        f32 v0 = tbl[0];
        f32 v1 = tbl[1];
        *(f32 *)(mp + 0x19c) = v0;
        *(f32 *)(mp + 0x194) = v0;
        *(f32 *)(mp + 0x1a0) = v1;
        *(f32 *)(mp + 0x198) = v1;
        *(f32 *)(mp + 0x14c) = tbl[2];
        *(f32 *)(mp + 0x150) = tbl[3];
        *(f32 *)(mp + 0x158) = tbl[4];
        if (*(u32 *)mp & 0x02000000U) {
            *(f32 *)(mp + 0x194) = 0.4f * v0;
            *(f32 *)(mp + 0x198) = 0.4f * v1;
        }
        {
            MarioCharVec3 one1 = {1.0f, 1.0f, 1.0f};
            MarioCharVec3 one2 = {1.0f, 1.0f, 1.0f};
            *(MarioCharVec3 *)(mp + 0xbc) = one1;
            *(MarioCharVec3 *)(mp + 0xc8) = one2;
        }
        *(u32 *)mp &= ~0x80000000U;
        func_80131ee8();
    }
}


extern const char lbl_803339a4[];

const char *toRearPose(const char *pose) {
    const char *base = lbl_803339a4;
    const char *res = NULL;
    if (strcmp(pose, base + 0x98) == 0) {
        res = base + 0xf0;
    } else if (strcmp(pose, base + 0x33) == 0) {
        res = base + 0xf5;
    } else if (strcmp(pose, base + 0xfa) == 0) {
        res = base + 0xfe;
    } else if (strcmp(pose, base + 0x103) == 0) {
        res = base + 0x107;
    } else if (strcmp(pose, base + 0x37) == 0) {
        res = base + 0x10c;
    } else if (strcmp(pose, base + 0x3b) == 0) {
        res = base + 0x111;
    } else if (strcmp(pose, base + 0x116) == 0) {
        res = base + 0x11a;
    } else if (strcmp(pose, base + 0x62) == 0) {
        res = base + 0x11f;
    } else if (strcmp(pose, base + 0x67) == 0) {
        res = base + 0x125;
    } else if (strcmp(pose, base + 0x8f) == 0) {
        res = base + 0x93;
    } else if (strcmp(pose, base + 0x8a) == 0) {
        res = base + 0x12b;
    } else if (strcmp(pose, base + 0x131) == 0) {
        res = base + 0x136;
    } else if (strcmp(pose, base + 0x85) == 0) {
        res = base + 0x13c;
    } else if (strcmp(pose, base + 0x142) == 0) {
        res = base + 0x147;
    } else if (strcmp(pose, base + 0x14d) == 0) {
        res = base + 0x151;
    } else if (strcmp(pose, base + 0x156) == 0) {
        res = base + 0x15b;
    } else if (strcmp(pose, base + 0x160) == 0) {
        res = base + 0x164;
    } else if (strcmp(pose, base + 0x169) == 0) {
        res = base + 0x16d;
    } else if (strcmp(pose, base + 0x172) == 0) {
        res = base + 0x176;
    } else if (strcmp(pose, base + 0x17b) == 0) {
        res = base + 0x180;
    } else if (strcmp(pose, base + 0x186) == 0) {
        res = base + 0x18a;
    } else if (strcmp(pose, base + 0x18f) == 0) {
        res = base + 0x193;
    } else if (strcmp(pose, base + 0x198) == 0) {
        res = base + 0x19c;
    } else if (strcmp(pose, base + 0x1a6) == 0) {
        res = base + 0x1a1;
    }
    return res;
}

const char *toFrontPose(const char *pose) {
    const char *base = lbl_803339a4;
    const char *res = NULL;
    if (strcmp(pose, base + 0xf0) == 0) {
        res = base + 0x98;
    } else if (strcmp(pose, base + 0xf5) == 0) {
        res = base + 0x33;
    } else if (strcmp(pose, base + 0xfe) == 0) {
        res = base + 0xfa;
    } else if (strcmp(pose, base + 0x107) == 0) {
        res = base + 0x103;
    } else if (strcmp(pose, base + 0x10c) == 0) {
        res = base + 0x37;
    } else if (strcmp(pose, base + 0x111) == 0) {
        res = base + 0x3b;
    } else if (strcmp(pose, base + 0x11a) == 0) {
        res = base + 0x116;
    } else if (strcmp(pose, base + 0x11f) == 0) {
        res = base + 0x62;
    } else if (strcmp(pose, base + 0x125) == 0) {
        res = base + 0x67;
    } else if (strcmp(pose, base + 0x93) == 0) {
        res = base + 0x8f;
    } else if (strcmp(pose, base + 0x12b) == 0) {
        res = base + 0x8a;
    } else if (strcmp(pose, base + 0x136) == 0) {
        res = base + 0x131;
    } else if (strcmp(pose, base + 0x13c) == 0) {
        res = base + 0x85;
    } else if (strcmp(pose, base + 0x147) == 0) {
        res = base + 0x142;
    } else if (strcmp(pose, base + 0x151) == 0) {
        res = base + 0x14d;
    } else if (strcmp(pose, base + 0x15b) == 0) {
        res = base + 0x156;
    } else if (strcmp(pose, base + 0x164) == 0) {
        res = base + 0x160;
    } else if (strcmp(pose, base + 0x16d) == 0) {
        res = base + 0x169;
    } else if (strcmp(pose, base + 0x176) == 0) {
        res = base + 0x172;
    } else if (strcmp(pose, base + 0x180) == 0) {
        res = base + 0x17b;
    } else if (strcmp(pose, base + 0x18a) == 0) {
        res = base + 0x186;
    } else if (strcmp(pose, base + 0x193) == 0) {
        res = base + 0x18f;
    } else if (strcmp(pose, base + 0x19c) == 0) {
        res = base + 0x198;
    } else if (strcmp(pose, base + 0x1a1) == 0) {
        res = base + 0x1a6;
    }
    return res;
}


extern const char *lbl_80426718[];
extern void animPoseRelease(s32 id);

void marioSetAnimGroup(s32 group);
void marioSetAnimGroup(s32 group) {
    u8 *mp = (u8 *)&lbl_80510458;
    s32 ch = *(s8 *)(mp + 0x38);
    if (!((group >= 0 && group < 2) ? 1 : 0)) {
        __assert(lbl_803339a4, 0x209, lbl_803339a4 + 8);
    }
    if (*(s32 *)(mp + 0x24c) >= 0) {
        animPoseRelease(*(s32 *)(mp + 0x24c));
    }
    *(s32 *)(mp + 0x24c) = animPoseEntry(*(const char **)((u8 *)lbl_804265e8 + ch * 8 + group * 4), 2);
    if (group == 0) {
        animPoseSetDispCallback(*(s32 *)(mp + 0x24c), (void *)func_8012217c, mp);
    }
    if (*(s32 *)(mp + 0x250) >= 0) {
        animPoseRelease(*(s32 *)(mp + 0x250));
    }
    if (*(const char **)((u8 *)lbl_80426608 + ch * 8 + group * 4) != NULL) {
        *(s32 *)(mp + 0x250) = animPoseEntry(*(const char **)((u8 *)lbl_80426608 + ch * 8 + group * 4), 2);
        if (group == 0) {
            animPoseSetDispCallback(*(s32 *)(mp + 0x250), (void *)func_801222a4, mp);
        }
    } else {
        *(s32 *)(mp + 0x250) = -1;
        *(u32 *)(mp + 8) &= ~0x80000000U;
    }
    if (group == 0) {
        func_80121f54();
    }
}

extern s32 animPaperPoseEntry(const char *name, s32 type);
extern void fairyOff(void);

s32 marioPaperOn(const char *name);
s32 marioPaperOn(const char *name) {
    s32 flag;
    u8 *mp = (u8 *)&lbl_80510458;
    if (*(s32 *)(mp + 0x260) >= 0) {
        animPaperPoseRelease(*(s32 *)(mp + 0x260));
        *(s32 *)(mp + 0x260) = -1;
    }
    *(u32 *)(mp + 8) |= 0x40000000U;
    *(s32 *)(mp + 0x260) = animPaperPoseEntry(name, 2);
    flag = (strcmp(name, lbl_803339a4 + 0xa5) != 0 &&
            strcmp(name, lbl_803339a4 + 0xac) != 0 &&
            strcmp(name, lbl_803339a4 + 0xb4) != 0);
    animPoseSetPaperAnimGroup(*(s32 *)(mp + 0x24c), name, flag);
    return 1;
}

void func_8012d9fc(s32 ch);
void func_8012d9fc(s32 ch) {
    u8 *mp = (u8 *)&lbl_80510458;
    u8 *gw = (u8 *)guideGetWork();
    if (((ch >= 0 && ch < 4) ? 1 : 0) == 0) {
        __assert(lbl_803339a4, 0x1eb0, lbl_803339a4 + 0x24e);
    }
    *(u8 *)(mp + 0x1508) = *(u8 *)(mp + 0x38);
    marioChangeCharacter(ch);
    *(u32 *)(mp + 4) |= 6U;
    *(u16 *)gw |= 0x80U;
    fairyOff();
    *(u32 *)(mp + 4) |= 8U;
}


s32 func_8012b218(s32 idx);
s32 func_8012b218(s32 idx) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (((idx >= 0 && idx < 2) ? 1 : 0) == 0) {
        __assert(lbl_803339a4, 0x18a0, lbl_803339a4 + 0x1ef);
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return 1;
    }
    if (func_80176a10() != 0) {
        return 1;
    }
    if (*(u16 *)(mp + 0x2c) == 0x24 && func_80167320() == 0) {
        return 1;
    }
    return 2;
}

s32 func_8012b2c4(s32 idx);
s32 func_8012b2c4(s32 idx) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (((idx >= 0 && idx < 2) ? 1 : 0) == 0) {
        __assert(lbl_803339a4, 0x18c1, lbl_803339a4 + 0x1ef);
    }
    if (*(u32 *)(mp + 4) & 0x00800000U) {
        return 1;
    }
    if (func_80176a10() != 0) {
        return 1;
    }
    if (*(u16 *)(mp + 0x2c) == 0x24 && func_80167320() == 0) {
        return 1;
    }
    return 2;
}


extern char *strcpy(char *, const char *);
extern void animPoseSetFlagF4Off(s32 id, u32 flag);
extern void animPoseSetMaterialLightFlagOn(s32 id, u32 flag);
extern void __memFree(s32 heap, void *ptr);
extern void func_8012244c(s32 arg);
extern void func_80130c80(s32 arg);
extern void func_801560f0(s32 arg);
extern void func_80130ac0(void);
extern void func_80154c84(void);
extern void guideReInit(void);
extern void fairyReInit(void);
extern void func_8015314c(void);

typedef struct {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u32 unk_04[6];
} MarioReInitA;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    f32 unk_08;
    u32 unk_0c[7];
    u32 unk_28;
    f32 unk_2c;
    u32 unk_30[6];
} MarioReInitB;

void marioReInit(void);
void marioReInit(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    s32 saved24c;
    s32 saved250;
    s32 saved254;
    s32 saved260;
    s32 saved264;
    s32 saved268;
    s32 saved18;
    u32 saved4;
    u32 saved8;
    u32 savedC;
    u16 saved2c;
    s8 saved38;
    s8 saved39;
    s32 saved120;
    f32 savedF[4];
    MarioReInitA savedA[10];
    s32 savedE70;
    s32 savedE74;
    MarioReInitB savedB[16];
    s32 saved1300;
    s32 saved1304;
    char savedName[0x40];
    Vec3 savedD4c;
    u8 saved1508;
    s32 i;

    saved250 = *(s32 *)(mp + 0x250);
    saved260 = *(s32 *)(mp + 0x260);
    savedF[0] = *(f32 *)(mp + 0x180);
    savedF[1] = *(f32 *)(mp + 0x184);
    savedF[2] = *(f32 *)(mp + 0x178);
    savedF[3] = *(f32 *)(mp + 0x174);
    saved254 = *(s32 *)(mp + 0x254);
    saved39 = *(s8 *)(mp + 0x39);
    saved38 = *(s8 *)(mp + 0x38);
    saved18 = *(s32 *)(mp + 0x18);
    saved120 = *(s32 *)(mp + 0x120);
    saved4 = *(u32 *)(mp + 4);
    saved8 = *(u32 *)(mp + 8);
    savedC = *(u32 *)(mp + 0xc);
    saved2c = *(u16 *)(mp + 0x2c);
    saved24c = *(s32 *)(mp + 0x24c);

    if (saved260 >= 0) {
        animPoseSetPaperAnimGroup(saved24c, 0, 0);
        animPoseRelease(*(s32 *)(mp + 0x260));
        saved260 = -1;
        *(s32 *)(mp + 0x260) = -1;
    }

    saved264 = *(s32 *)(mp + 0x264);
    saved268 = *(s32 *)(mp + 0x268);
    if (*(u32 *)(mp + 0) & 0x40000000U) {
        func_8012244c(0);
    }
    if (*(void **)(mp + 0x35c) != 0) {
        __memFree(0, *(void **)(mp + 0x35c));
        *(void **)(mp + 0x35c) = 0;
    }

    func_80130c80(3);
    for (i = 0; i < 10; i++) {
        savedA[i] = ((MarioReInitA *)(mp + 0xd58))[i];
    }
    savedE70 = *(s32 *)(mp + 0xe70);
    savedE74 = *(s32 *)(mp + 0xe74);

    func_801560f0(6);
    for (i = 0; i < 16; i++) {
        savedB[i] = ((MarioReInitB *)(mp + 0xe80))[i];
    }
    saved1300 = *(s32 *)(mp + 0x1300);
    saved1304 = *(s32 *)(mp + 0x1304);

    strcpy(savedName, (char *)(mp + 0xd0c));
    savedD4c = *(Vec3 *)(mp + 0xd4c);
    saved1508 = *(u8 *)(mp + 0x1508);

    memset(mp, 0, 0x156c);

    *(s32 *)(mp + 0x18) = saved18;
    *(s32 *)((u8 *)&lbl_80510458 + 0x348) = -1;
    *(s32 *)((u8 *)&lbl_80510458 + 0x34c) = -1;
    *(s32 *)((u8 *)&lbl_80510458 + 0x350) = -1;
    *(s32 *)((u8 *)&lbl_80510458 + 0x354) = -1;
    *(s32 *)(mp + 0x14a8) = -1;
    *(s8 *)(mp + 0x38) = saved38;
    *(u32 *)(mp + 8) = saved8 & 0x00c00000U;
    *(u32 *)(mp + 4) = saved4 & 0x0028400eU;
    *(u32 *)(mp + 0xc) = savedC;

    marioUpdateCharProperties();

    *(u32 *)(mp + 0xc) &= ~0x20U;
    *(u32 *)(mp + 0xc) &= ~0x0f000000U;
    *(s32 *)(mp + 0x250) = saved250;
    *(s32 *)(mp + 0x254) = saved254;
    *(s32 *)(mp + 0x120) = saved120;
    *(s8 *)(mp + 0x39) = saved39;
    *(f32 *)(mp + 0x248) = 1.0f;
    *(u16 *)(mp + 0x2c) = saved2c;
    *(f32 *)(mp + 0x180) = savedF[0];
    *(f32 *)(mp + 0x184) = savedF[1];
    *(f32 *)(mp + 0x178) = savedF[2];
    *(f32 *)(mp + 0x174) = savedF[3];
    *(s32 *)(mp + 0x258) = -1;
    *(s32 *)(mp + 0x25c) = -1;
    *(s32 *)(mp + 0x24c) = saved24c;
    *(s32 *)(mp + 0x260) = saved260;
    *(s32 *)(mp + 0x264) = saved264;
    *(s32 *)(mp + 0x268) = saved268;
    *(u32 *)(mp + 0) &= ~1U;

    if (saved24c >= 0) {
        animPoseSetFlagF0Off(saved24c, 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x250) >= 0) {
        animPoseSetFlagF0Off(*(s32 *)(mp + 0x250), 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x254) >= 0) {
        animPoseSetFlagF0Off(*(s32 *)(mp + 0x254), 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x24c) >= 0) {
        animPoseSetFlagF4Off(*(s32 *)(mp + 0x24c), 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x250) >= 0) {
        animPoseSetFlagF4Off(*(s32 *)(mp + 0x250), 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x254) >= 0) {
        animPoseSetFlagF4Off(*(s32 *)(mp + 0x254), 0xffffffffU);
    }
    if (*(s32 *)(mp + 0x24c) >= 0) {
        animPoseSetMaterialLightFlagOn(*(s32 *)(mp + 0x24c), 2);
    }
    if (*(s32 *)(mp + 0x250) >= 0) {
        animPoseSetMaterialLightFlagOn(*(s32 *)(mp + 0x250), 2);
    }
    if (*(s32 *)(mp + 0x254) >= 0) {
        animPoseSetMaterialLightFlagOn(*(s32 *)(mp + 0x254), 2);
    }

    if (*(u32 *)(mp + 4) & 0x4000U) {
        Vec3 v = {0.1f, 0.1f, 0.1f};
        *(Vec3 *)(mp + 0xbc) = v;
    } else {
        Vec3 v = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(mp + 0xbc) = v;
    }

    {
        Vec3 one = {1.0f, 1.0f, 1.0f};
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(mp + 0xc8) = one;
        *(s32 *)(mp + 0x3d4) = 0;
        *(Vec3 *)(mp + 0x3d8) = zero;
        *(s32 *)(mp + 0x1308) = -1;
    }

    for (i = 0; i < 10; i++) {
        if (savedA[i].unk_00 & 2) {
            ((MarioReInitA *)(mp + 0xd58))[i] = savedA[i];
        }
    }
    *(s32 *)(mp + 0xe70) = savedE70;
    *(s32 *)(mp + 0xe74) = savedE74;
    func_80130ac0();

    for (i = 0; i < 16; i++) {
        ((MarioReInitB *)(mp + 0xe80))[i] = savedB[i];
    }
    *(s32 *)(mp + 0x1300) = saved1300;
    *(s32 *)(mp + 0x1304) = saved1304;
    func_80154c84();

    strcpy((char *)(mp + 0xd0c), savedName);
    *(Vec3 *)(mp + 0xd4c) = savedD4c;
    *(u8 *)(mp + 0x1508) = saved1508;

    {
        Vec3 vx = {1.0f, 0.0f, 0.0f};
        Vec3 vy = {0.0f, 1.0f, 0.0f};
        Vec3 vz = {0.0f, 0.0f, 1.0f};
        *(s32 *)(mp + 0x1360) = 0;
        *(Vec3 *)(mp + 0x1364) = vx;
        *(Vec3 *)(mp + 0x1370) = vy;
        *(Vec3 *)(mp + 0x137c) = vz;
    }
    *(s32 *)(mp + 0x154c) = -1;
    *(s32 *)(mp + 0x1550) = -1;
    *(f32 *)(mp + 0x164) = 1.0f;

    {
        u8 *hist = lbl_805119c8;
        lbl_805ae8f4 = 0;
        for (i = 0; i < 3; i++, hist += 0x20) {
            u8 *m2 = (u8 *)&lbl_80510458;
            *(Vec3 *)(hist + 4) = *(Vec3 *)(m2 + 0x5c);
            if (*(u32 *)(m2 + 8) & 0x40U) {
                f32 s;
                f32 smtx[3][4];
                f32 cmtx[3][4];
                *(s32 *)(hist + 0) = 1;
                if (*(u32 *)(m2 + 0) & 0x02000000U) {
                    s = 0.8f;
                } else {
                    s = 2.0f;
                }
                PSMTXScale(smtx, 1.0f / (s * *(f32 *)(m2 + 0xbc)), 1.0f / (s * *(f32 *)(m2 + 0xc0)), 1.0f / (s * *(f32 *)(m2 + 0xc4)));
                PSMTXConcat(smtx, (const f32 (*)[4])(m2 + 0x130c), cmtx);
                QUATMtx(hist + 0x10, cmtx);
            } else {
                *(s32 *)(hist + 0) = 0;
                *(f32 *)(hist + 0x10) = *(f32 *)(m2 + 0x180);
            }
        }
    }

    func_801521ec();
    guideReInit();
    fairyReInit();
    func_8015314c();
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern s32 strncmp(const char *, const char *, u32);
extern void func_80154c88(void);
extern void func_801560f0(s32);
extern void func_80176918(void);
extern void func_8017719c(void);
extern void marioCalcCatchPos(void *);
extern void func_801d1b9c(void *, void *);
extern f32 func_80150688(f32);
extern void __assert2(const char *, s32, const char *, const char *, ...);
void marioOnMapChange(f32 x, f32 y, f32 z);
void marioUpdateCatch(void);

void marioOnMapChange(f32 x, f32 y, f32 z) {
    u8 *mp = (u8 *)&lbl_80510458;
    Vec3 pos;
    if (strncmp((const char *)((u8 *)gp + 0x44), (const char *)((u8 *)gp + 0xa4), 3) == 0) {
        func_80154c88();
    } else {
        func_801560f0(7);
        func_80154c88();
    }
    *(u32 *)mp |= 1U;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    *(Vec3 *)(mp + 0x5c) = pos;
    marioChgPose(lbl_803339a4 + 0x33);
    if (*(u32 *)mp & 0x02000000U) {
        if (*(u16 *)(mp + 0x2c) == 0x12) {
            *(u32 *)mp |= 0x00100000U;
            func_80176918();
        }
        marioChgMot(0);
    } else {
        switch (*(u16 *)(mp + 0x2c)) {
        case 0x12:
            func_8017719c();
            break;
        default:
            marioChgMot(0);
            break;
        }
    }
}

void marioUpdateCatch(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (*(void **)(mp + 0x3a4) != NULL) {
        f32 pos[3];
        marioCalcCatchPos(pos);
        s32 type = *(s32 *)(mp + 0x3a8);
        switch (type) {
        case 1:
            func_801d1b9c(*(void **)(mp + 0x3a4), pos);
            break;
        case 2: {
            u8 *obj = *(u8 **)(mp + 0x3a4);
            *(f32 *)(obj + 0x34) = pos[0];
            *(f32 *)(obj + 0x38) = pos[1];
            *(f32 *)(obj + 0x3c) = pos[2];
            *(f32 *)(obj + 0x44) = func_80150688(*(f32 *)(mp + 0x184));
            break;
        }
        case 3: {
            u8 *obj = *(u8 **)(mp + 0x3a4);
            *(f32 *)(obj + 0x18) = pos[0];
            *(f32 *)(obj + 0x1c) = pos[1];
            *(f32 *)(obj + 0x20) = pos[2];
            *(u32 *)obj |= 4U;
            break;
        }
        default:
            __assert2(lbl_803339a4, 0x17a3, lbl_803339a4 + 0x1cb, lbl_803339a4 + 0x1cd, type);
            break;
        }
    }
}
}

extern "C" {
extern const char *lbl_80426718[];
extern s32 strcmp(const char *, const char *);
void marioChgPose(const char *pose);

void marioChgPose(const char *pose) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (*(u32 *)(mp + 8) & 2U) {
        return;
    }
    if (*(void **)(mp + 0x28) != NULL) {
        pose = (*(const char *(**)(const char *))(mp + 0x28))(pose);
    }
    if (*(const char **)(mp + 0x1c) != NULL && strcmp(*(const char **)(mp + 0x1c), pose) == 0) {
        return;
    }
    if (!(*(u32 *)mp & 0x40000000U)) {
        *(const char **)(mp + 0x1c) = pose;
        *(u16 *)(mp + 0x24) = 0;
        *(u32 *)(mp + 0xc) |= 0x1000U;
        return;
    }
    {
        const char *mapped;
        if (strcmp(pose, lbl_803339a4 + 0x98) == 0) {
            mapped = lbl_80426718[0];
        } else if (strcmp(pose, lbl_803339a4 + 0x33) == 0) {
            mapped = lbl_80426718[1];
        } else if (strcmp(pose, lbl_803339a4 + 0x37) == 0) {
            mapped = lbl_80426718[2];
        } else if (strcmp(pose, lbl_803339a4 + 0x3b) == 0) {
            mapped = lbl_80426718[3];
        } else if (strcmp(pose, lbl_803339a4 + 0x9c) == 0 ||
                   strcmp(pose, lbl_803339a4 + 0x62) == 0 ||
                   strcmp(pose, lbl_803339a4 + 0x67) == 0) {
            mapped = lbl_80426718[4];
        } else if (strcmp(pose, lbl_803339a4 + 0xa1) != 0) {
            mapped = NULL;
        } else {
            mapped = lbl_80426718[5];
        }
        if (mapped != NULL) {
            *(const char **)(mp + 0x1c) = mapped;
            *(u16 *)(mp + 0x24) = 0;
            *(u32 *)(mp + 0xc) |= 0x1000U;
        }
    }
}

/* === Batch: 4 functions (2,300 B) === */
extern u8 lbl_805339f0[];
extern void *gp;
extern void func_80150478(void);
extern void spsndBGMOn(s32, u32);
extern void func_8023dda4(s32, s32);
extern f32 func_801318bc(void);
extern s32 fairyGetNumExtra(void);
extern void func_80131d88(void);
extern s32 shadowEntryMode(s32, f32, f32, f32, f32);
extern void shadowSetCollision(s32, s32);
extern f32 func_80150964(f32, f32);

void func_8012244c(s32 enable);
s32 func_80127f5c(Vec3 *pos, f32 *scalePtr, u32 flags, f32 groundY, f32 yOff);
void func_8012d230(s32 type, Vec3 *outPos, f32 *outAngle);

void func_8012244c(s32 enable) {
    u8 *mp = (u8 *)&lbl_80510458;
    if (enable != 0) {
        if (!(*(u32 *)mp & 0x40000000U)) {
            *(u32 *)mp |= 0x40000000U;
            marioSetAnimGroup(1);
            *(const char **)(mp + 0x1c) = NULL;
            marioChgPose(lbl_803339a4 + 0x33);
        } else {
            *(const char **)(mp + 0x1c) = NULL;
            marioChgPose(lbl_803339a4 + 0x33);
        }
    } else if (*(u32 *)mp & 0x40000000U) {
        *(u32 *)mp &= ~0x40000000U;
        if (camCheck3d(*(s32 *)(mp + 0x120)) == 1) {
            func_80150478();
        }
        {
            Vec3 one = {1.0f, 1.0f, 1.0f};
            *(Vec3 *)(mp + 0xbc) = one;
            *(Vec3 *)(mp + 0xc8) = one;
        }
        marioSetAnimGroup(0);
        *(const char **)(mp + 0x1c) = NULL;
        switch (*(u16 *)(mp + 0x2c)) {
            case 1:
                marioChgPose(lbl_803339a4 + 0x37);
                break;
            case 2:
                marioChgPose(lbl_803339a4 + 0x3b);
                break;
            default:
                marioChgPose(lbl_803339a4 + 0x33);
                break;
        }
        spsndBGMOn(0, *(u32 *)((u8 *)&lbl_805339f0 + 0x34));
        func_8023dda4(0, 1000);
        func_8023dda4(2, 1000);
        {
            u8 *guide = (u8 *)guideGetWork();
            Vec3 out, v2, v1;
            s32 i, nTotal;
            sincosf(*(f32 *)(mp + 0x170), &v1.x, &v1.z);
            v1.y = 0.0f;
            PSVECScale(&v1, &v2, 5.0f);
            PSVECScale((const Vec3 *)(mp + 0x1370), &v1, 0.5f * func_801318bc());
            PSVECAdd(&v2, &v1, &v2);
            PSVECAdd((const Vec3 *)(mp + 0x5c), &v2, &out);
            *(Vec3 *)(guide + 0x40) = out;
            *(u8 *)(guide + 2) &= ~1U;
            nTotal = fairyGetNum() + fairyGetNumExtra();
            for (i = 0; i < nTotal; i++) {
                u8 *f = (u8 *)fairyIdToPtr(i);
                if (f != NULL) {
                    *(Vec3 *)(f + 0x48) = out;
                    *(u16 *)f &= ~2U;
                }
            }
        }
    } else {
        *(const char **)(mp + 0x1c) = NULL;
        marioChgPose(lbl_803339a4 + 0x33);
    }
    marioUpdateCharProperties();
    if (enable == 0) {
        func_80131d88();
    }
}

s32 func_80127f5c(Vec3 *pos, f32 *scalePtr, u32 flags, f32 groundY, f32 yOff) {
    u8 *mp = (u8 *)&lbl_80510458;
    s32 noCol = 0;
    s32 id = -1;
    f32 baseRad;
    f32 zero;
    f32 posY;
    f32 dist;
    f32 rad;

    if ((u32)*(u16 *)(mp + 0x2c) == 0x27U || (u32)*(u16 *)(mp + 0x2c) == 0x28U) {
        baseRad = 7.9999995f * (*scalePtr) + (16.0f / 3.0f);
    } else if (*(u32 *)(mp + 4) & 0x4000U) {
        baseRad = 16.0f / 3.0f;
    } else {
        baseRad = 40.0f / 3.0f;
    }
    zero = 0.0f;
    if (*(s32 *)(mp + 0x1360) == 1) {
        posY = pos->y - yOff;
    } else {
        posY = pos->y;
    }
    if (flags & 0x04000000U) {
        if (strcmp((char *)gp + 0x44, lbl_803339a4 + 0xe9) != 0) {
            groundY = -10.0f;
        } else {
            groundY = 0.0f;
        }
        noCol = 1;
    }
    dist = posY - groundY;
    if (dist >= -2.0f) {
        rad = baseRad - dist / (40.0f / 3.0f);
        if (rad < 0.1f) {
            rad = 0.0f;
        }
        if (rad) {
            if (noCol != 0) {
                id = shadowEntryMode(2, pos->x + zero, groundY, pos->z + zero, rad);
                shadowSetCollision(id, 0);
            } else {
                id = shadowEntryMode(2, pos->x + zero, posY, pos->z + zero, rad);
            }
        }
    }
    return id;
}

void func_8012d230(s32 type, Vec3 *outPos, f32 *outAngle) {
    u8 *mp = (u8 *)&lbl_80510458;
    f32 dx, dy;
    f32 s, c;
    f32 ang;
    if (type != 1) {
        s32 ch = *(s8 *)(mp + 0x38);
        dx = ((const f32 *)(lbl_804265e8 + 0x1c8))[ch * 2];
        dy = ((const f32 *)(lbl_804265e8 + 0x1c8))[ch * 2 + 1];
    } else {
        s32 ch = *(s8 *)(mp + 0x38);
        dx = ((const f32 *)(lbl_804265e8 + 0x1e8))[ch * 2];
        dy = ((const f32 *)(lbl_804265e8 + 0x1e8))[ch * 2 + 1];
    }
    if (*(u32 *)mp & 0x02000000U) {
        dx = 0.4f * dx;
        dy = 0.4f * dy;
    }
    dx *= *(f32 *)(mp + 0xbc);
    dy *= *(f32 *)(mp + 0xc0);
    if (strcmp(*(const char **)(mp + 0x1c), lbl_803339a4 + 0x85) == 0) {
        u8 *ap = (u8 *)animPoseGetAnimPosePtr(*(s32 *)(mp + 0x24c + ((*(u32 *)((u8 *)&lbl_80510458 + 8) & 0x20000000U) ? 4 : 0)));
        s32 ch = *(s8 *)(mp + 0x38);
        f32 t = *(f32 *)(ap + 0x24);
        f32 addY = ((const f32 *)(lbl_804265e8 + 0x208))[ch];
        f32 addX = ((const f32 *)(lbl_804265e8 + 0x218))[ch];
        const f32 *kf = (const f32 *)(lbl_804265e8 + 0x228) + ch * 3;
        f32 rate;
        if (t <= kf[0]) {
            rate = t / kf[0];
        } else if (t < kf[1]) {
            rate = 1.0f;
        } else if (t <= kf[2]) {
            rate = (kf[2] - t) / (kf[2] - kf[1]);
        } else {
            rate = 0.0f;
        }
        if (*(u32 *)mp & 0x02000000U) {
            addX = 0.4f * addX;
            addY = 0.4f * addY;
        }
        addX *= *(f32 *)(mp + 0xbc);
        addY *= *(f32 *)(mp + 0xc0);
        dx += addX * rate;
        dy += addY * rate;
    }
    if (*(u32 *)(mp + 8) & 0x01000000U) {
        *outAngle = *(f32 *)(mp + 0x38c);
    } else {
        *outAngle = *(f32 *)(mp + 0x180);
    }
    if (camCheck3d(*(s32 *)((u8 *)&lbl_80510458 + 0x120)) == 0) {
        ang = func_80150688(*outAngle);
    } else {
        ang = func_80150964(*outAngle, (*(u32 *)(mp + 8) & 0x80000000U) ? -30.0f : 30.0f);
    }
    sincosf(ang, &s, &c);
    outPos->x = s * dx + *(f32 *)(mp + 0x5c);
    outPos->y = *(f32 *)(mp + 0x60) + dy;
    outPos->z = c * dx + *(f32 *)(mp + 0x64);
}

void marioCalcCatchPos(void *outPos) {
    u8 *mp = (u8 *)&lbl_80510458;
    f32 h;
    u8 *catchObj;
    Vec3 tmp;
    if (*(u32 *)&lbl_80510458 & 0x02000000U) {
        h = 2.0f * *(f32 *)(mp + 0xc0) + func_801318f8();
    } else {
        h = 5.0f * *(f32 *)(mp + 0xc0) + func_801318f8();
    }
    catchObj = *(u8 **)(mp + 0x3a4);
    if (catchObj == NULL) {
        PSVECScale((const Vec3 *)(mp + 0x1370), &tmp, h);
        PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)outPos);
        return;
    }
    switch (*(s32 *)(mp + 0x3a8)) {
        case 1: {
            f32 s, c;
            sincosf(reviseAngle(180.0f + func_80150688(*(f32 *)(mp + 0x180))), &s, &c);
            PSVECScale((const Vec3 *)(mp + 0x1370), &tmp, h + *(f32 *)(catchObj + 0x4a8));
            PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)outPos);
            PSVECScale((const Vec3 *)(mp + 0x1364), &tmp, s * (*(f32 *)(catchObj + 0x4a4) * (f32)(-(*(s32 *)(catchObj + 0x508)))));
            PSVECAdd((const Vec3 *)outPos, &tmp, (Vec3 *)outPos);
            PSVECScale((const Vec3 *)(mp + 0x137c), &tmp, c * (*(f32 *)(catchObj + 0x4a4) * (f32)(-(*(s32 *)(catchObj + 0x508)))));
            PSVECAdd((const Vec3 *)outPos, &tmp, (Vec3 *)outPos);
            break;
        }
        case 2:
            PSVECScale((const Vec3 *)(mp + 0x1370), &tmp, h);
            PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)outPos);
            break;
        case 3: {
            f32 offsets[4] = {5.0f, 1.0f, 0.0f, 5.0f};
            PSVECScale((const Vec3 *)(mp + 0x1370), &tmp, h - *(f32 *)(mp + 0xc0) * offsets[*(s8 *)(mp + 0x38)]);
            PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)outPos);
            break;
        }
        default:
            __assert2(lbl_803339a4, 0x17dd, lbl_803339a4 + 0x1cb, lbl_803339a4 + 0x1cd);
            break;
    }
}



extern void func_801299f8(void);
extern void func_80126034(void);
extern s32 marioTakeDamage(void * attacker, u32 flags, s32 dmg);
extern void * func_80133ca0(void * pos, void * outPos, f32 dist);
extern s32 func_8017670c(void);
extern void fairySetAnim(void * fairy, const char * name);
extern s32 func_8011ea48(void * fairy);
extern void func_80112a98(void);
extern void movePos(f32 * x, f32 * z, f32 speed, f32 angle);
extern f32 func_80118fc0(void);
extern s32 func_801513a4(void);
extern f32 func_80117c78(void);
extern void func_80131520(void);
extern void func_80131614(void);
extern void func_80131488(void);
extern f32 func_8015051c(f32 a);
extern void func_80138260(f32 speed, f32 angle);
extern f32 func_8013672c(void);
extern void func_80133b48(void);
extern s32 func_80116224(void);
extern void func_801162a8(void);
extern void func_8012f4c0(void);
extern void func_80115e20(void);
extern void func_80154f3c(s32 a, s32 b);
extern void * func_800bc828(s32 a, s32 dmg, f32 x, f32 y, f32 z);
extern void func_800bc998(void * eff, void * attacker);
extern void pouchAddHp(s32 delta);
extern s32 pouchGetHp(void);
extern void func_80161cf8(s32 a);
extern void func_8011759c(void * attacker);
extern void func_80113a10(void * attacker);
extern void func_80142fc4(void * attacker);
extern void func_80142f30(void * attacker);

void marioUpdateRespawnPos(void) {
    u8 * mp = ((u8 *)&lbl_80510458);
    u8 * hit;
    Vec3 hitPos;
    Vec3 gridPos;

    if (*(s32 *)(mp + 0x1360) != 0) {
        return;
    }
    if (strcmp((const char *)gp + 0x44, lbl_803339a4 + 0x3f) == 0 &&
        *(f32 *)((Vec3 *)(mp + 0x5c)) >= -400.0f && *(f32 *)((Vec3 *)(mp + 0x5c)) <= 100.0f) {
        return;
    }
    if (*(u32 *)(mp + 0) & 0x00800000) {
        return;
    }
    hit = 0;
    if (*(u16 *)(mp + 0x2c) == 0x45) {
        hit = (u8 *)func_80133ca0(mp + 0x5c, &hitPos, 1000.0f);
    } else {
        if ((*(u32 *)(mp + 0) & 0x00100000) && func_8017670c() == 0) {
            return;
        }
        if (*(u32 *)(mp + 0) & 0x00200000) {
            return;
        }
        if (*(void **)(mp + 0x3ec) != 0) {
            hit = (u8 *)func_80133ca0(mp + 0x5c, &hitPos, 10.0f);
        }
    }
    if (hit == 0) {
        return;
    }
    if (*(u16 *)(hit + 0) & 0x20) {
        return;
    }
    if (hitGetAttr(hit) & 0x200) {
        return;
    }
    {
        u32 attr = *(u32 *)(hit + 4);
        s32 ok;
        if (attr & 0x80000000) {
            ok = 0;
        } else if (attr & 0x2000) {
            ok = 2;
        } else {
            ok = ((attr & 0x04000006) == 0);
        }
        if (ok != 1) {
            return;
        }
    }
    if (hitPos.x >= 0.0f) {
        gridPos.x = 25.0f * (f32)((s32)hitPos.x / 25);
        *(f32 *)(mp + 0x3d8) = 12.5f + gridPos.x;
    } else {
        gridPos.x = 25.0f * (f32)((s32)hitPos.x / 25);
        *(f32 *)(mp + 0x3d8) = gridPos.x - 12.5f;
    }
    if (hitPos.z >= 0.0f) {
        if (*(u32 *)(mp + 0) & 0x02000000) {
            *(f32 *)(mp + 0x3e0) = *(f32 *)(mp + 0x64);
        } else {
            gridPos.z = 25.0f * (f32)((s32)hitPos.z / 25);
            *(f32 *)(mp + 0x3e0) = 12.5f + gridPos.z;
        }
    } else {
        if (*(u32 *)(mp + 0) & 0x02000000) {
            *(f32 *)(mp + 0x3e0) = *(f32 *)(mp + 0x64);
        } else {
            gridPos.z = 25.0f * (f32)((s32)hitPos.z / 25);
            *(f32 *)(mp + 0x3e0) = gridPos.z - 12.5f;
        }
    }
    *(f32 *)(mp + 0x3dc) = hitPos.y;
    if (*(u32 *)(mp + 4) & 0x100) {
        *(s32 *)(mp + 0x3e4) = 1;
    } else {
        *(s32 *)(mp + 0x3e4) = 0;
    }
}

void func_8012d494(void * fairyPtr) {
    u8 * fairy = (u8 *)fairyPtr;
    u8 * mp = ((u8 *)&lbl_80510458);
    f32 dt = lbl_805ae8e8;
    f32 speed = 3.0f * dt;
    Vec3 targetPos;
    f32 angle;

    if (*(u16 *)(fairy + 2) & 1) {
        *(u16 *)(fairy + 2) &= ~1;
        fairySetAnim(fairy, lbl_803339a4 + 0x23e);
        *(s32 *)(fairy + 0x30) = 0;
    }
    if (camCheck3d(*(s32 *)(((u8 *)&lbl_80510458) + 0x120)) == 0) {
        if (strcmp(*(const char **)(fairy + 0x10), lbl_803339a4 + 0x242) == 0) {
            if (func_8011ea48(fairy) != 0) {
                fairySetAnim(fairy, lbl_803339a4 + 0x23e);
            }
        } else {
            fairySetAnim(fairy, lbl_803339a4 + 0x23e);
        }
    } else {
        if (*(u32 *)(mp + 8) & 0x80000000) {
            if (strcmp(*(const char **)(fairy + 0x10), lbl_803339a4 + 0x242) == 0) {
                if (func_8011ea48(fairy) != 0) {
                    fairySetAnim(fairy, lbl_803339a4 + 0x23e);
                }
            } else {
                fairySetAnim(fairy, lbl_803339a4 + 0x23e);
            }
        } else {
            if (strcmp(*(const char **)(fairy + 0x10), lbl_803339a4 + 0x246) == 0) {
                if (func_8011ea48(fairy) != 0) {
                    fairySetAnim(fairy, lbl_803339a4 + 0x24a);
                }
            } else {
                fairySetAnim(fairy, lbl_803339a4 + 0x24a);
            }
        }
    }
    switch (*(s32 *)(fairy + 0x30)) {
        case 0:
            func_8012d230(0, &targetPos, &angle);
            *(Vec3 *)(fairy + 0x48) = targetPos;
            *(f32 *)(fairy + 0x78) = *(f32 *)(fairy + 0x7c) = angle;
            if (*(u16 *)(mp + 0x2c) == 0x10) {
                *(s32 *)(fairy + 0x30) = 10;
            }
            break;
        case 10:
            func_8012d230(1, &targetPos, &angle);
            if (((f32 (*)(const Vec3 *, const Vec3 *))PSVECDistance)(&targetPos, (const Vec3 *)(fairy + 0x48)) <= speed) {
                *(Vec3 *)(fairy + 0x48) = targetPos;
                *(s32 *)(fairy + 0x30) += 1;
            } else {
                Vec3 diff;
                PSVECSubtract(&targetPos, (const Vec3 *)(fairy + 0x48), &diff);
                PSVECNormalize(&diff, &diff);
                PSVECScale(&diff, &diff, speed);
                PSVECAdd((const Vec3 *)(fairy + 0x48), &diff, (Vec3 *)(fairy + 0x48));
            }
            *(f32 *)(fairy + 0x78) = *(f32 *)(fairy + 0x7c) = angle;
            break;
        case 11:
            func_8012d230(1, &targetPos, &angle);
            *(Vec3 *)(fairy + 0x48) = targetPos;
            *(f32 *)(fairy + 0x78) = *(f32 *)(fairy + 0x7c) = angle;
            if (*(u16 *)(mp + 0x2c) != 0x10) {
                *(s32 *)(fairy + 0x30) = 12;
            }
            break;
        case 12:
            func_8012d230(0, &targetPos, &angle);
            if (((f32 (*)(const Vec3 *, const Vec3 *))PSVECDistance)(&targetPos, (const Vec3 *)(fairy + 0x48)) <= speed) {
                *(Vec3 *)(fairy + 0x48) = targetPos;
                *(s32 *)(fairy + 0x30) = 0;
            } else {
                Vec3 diff;
                PSVECSubtract(&targetPos, (const Vec3 *)(fairy + 0x48), &diff);
                PSVECNormalize(&diff, &diff);
                PSVECScale(&diff, &diff, speed);
                PSVECAdd((const Vec3 *)(fairy + 0x48), &diff, (Vec3 *)(fairy + 0x48));
            }
            *(f32 *)(fairy + 0x78) = *(f32 *)(fairy + 0x7c) = angle;
            break;
    }
    *(f32 *)(fairy + 0x6c) = 0.0f;
}

void func_801299f8(void) {
    u8 * mp = ((u8 *)&lbl_80510458);
    s32 mot = *(u16 *)(mp + 0x2c);

    if (mot == 0xb || mot == 0xc) {
        if (*(f32 *)(mp + 0x148) > func_80118f40()) {
            mot = 2;
        } else {
            mot = 1;
        }
    } else if (mot == 7) {
        mot = (*(u32 *)(mp + 0) & 0x10000) ? 3 : 0xa;
    }

    switch (mot) {
        case 0:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_803339a4 + 0x186);
            } else {
                marioChgPose(lbl_803339a4 + 0x33);
                func_80112a98();
            }
            break;
        case 1:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_803339a4 + 0x172);
            } else if (*(u32 *)(mp + 4) & 0x00800000) {
                marioChgPose(lbl_803339a4 + 0x33);
            } else {
                marioChgPose(lbl_803339a4 + 0x37);
            }
            break;
        case 2:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                if (1.0f == *(f32 *)(mp + 0x248)) {
                    marioChgPose(lbl_803339a4 + 0x17b);
                } else {
                    marioChgPose(lbl_803339a4 + 0x172);
                }
            } else if (*(u32 *)(mp + 4) & 0x00800000) {
                marioChgPose(lbl_803339a4 + 0x33);
            } else if (1.0f == *(f32 *)(mp + 0x248)) {
                marioChgPose(lbl_803339a4 + 0x3b);
            } else {
                marioChgPose(lbl_803339a4 + 0x37);
            }
            break;
        case 3:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_803339a4 + 0x198);
            } else if (*(u32 *)(mp + 4) & 0x00800000) {
                marioChgPose(lbl_803339a4 + 0x33);
            } else {
                marioChgPose(lbl_803339a4 + 0x62);
            }
            break;
        case 10:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_803339a4 + 0x1a6);
            } else if (*(u32 *)(mp + 4) & 0x00800000) {
                marioChgPose(lbl_803339a4 + 0x33);
            } else {
                marioChgPose(lbl_803339a4 + 0x67);
            }
            break;
        case 0x45:
            if (func_80113cb0() != 0) {
                marioChgPose(lbl_803339a4 + 0x1aa);
            } else {
                marioChgPose(lbl_803339a4 + 0x131);
            }
            break;
        case 0x46:
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_803339a4 + 0x186);
            } else if (*(u32 *)(mp + 4) & 0x00800000) {
                marioChgPose(lbl_803339a4 + 0x33);
            } else if (func_801177e4() != 0) {
                marioChgPose(lbl_803339a4 + 0x1aa);
            } else if (*(u32 *)(mp + 4) & 0x00200000) {
                marioChgPose(lbl_803339a4 + 0x142);
            } else {
                marioChgPose(lbl_803339a4 + 0x131);
            }
            break;
        case 0x4b:
            marioChgPose(lbl_803339a4 + 0x1ae);
            break;
        case 0x29:
            marioChgPose(lbl_803339a4 + 0x1b2);
            break;
    }
}

void func_80126034(void) {
    u8 * mp = ((u8 *)&lbl_80510458);
    Vec3 vel;
    Vec3 wind;
    Vec3 scaled;

    if (*(u32 *)(((u8 *)&lbl_80510458) + 0) & 0x10) {
        movePos((f32 *)((Vec3 *)(mp + 0x5c)), (f32 *)(mp + 0x64), lbl_805ae8e8 * *(f32 *)(mp + 0x148), *(f32 *)(mp + 0x178));
        return;
    }
    if (*(s8 *)(mp + 0x35) != 0 || *(s8 *)(mp + 0x34) != 0) {
        return;
    }
    if (*(u32 *)(mp + 4) & 0x20) {
        f32 scale = lbl_805ae8e8;
        f32 v = *(f32 *)(mp + 0x148) - scale * (0.0033333334f * func_80118fc0());
        *(f32 *)(mp + 0x148) = v;
        if (v <= 0.0f) {
            *(f32 *)(mp + 0x148) = 0.0f;
        }
    }
    vel = *(Vec3 *)(mp + 0x1354);
    PSVECScale(&vel, &vel, lbl_805ae8e8 * *(f32 *)(mp + 0x148));
    if (*(f32 *)(mp + 0x14f0)) {
        s32 hasAngle = 0;
        f32 ang;
        if (camCheck3d(*(s32 *)(((u8 *)&lbl_80510458) + 0x120)) == 0) {
            if (*(f32 *)(mp + 0x14e4)) {
                ang = angleABf(0.0f, 0.0f, *(f32 *)(mp + 0x14e4), 0.0f);
                hasAngle = 1;
            }
        } else {
            if (*(f32 *)(mp + 0x14e4) || *(f32 *)(mp + 0x14ec)) {
                ang = angleABf(0.0f, 0.0f, *(f32 *)(mp + 0x14e4), *(f32 *)(mp + 0x14ec));
                hasAngle = 1;
            }
        }
        const char * mapName;
        if (hasAngle != 0 && func_801513a4() != 0 &&
            __fabsf(compAngle(*(f32 *)(mp + 0x16c), ang)) >= 90.0f &&
            (strncmp((mapName = *(const char **)(mp + 0x1c)), lbl_803339a4 + 0x85, 4) == 0 ||
             strncmp(mapName, lbl_803339a4 + 0x8a, 4) == 0)) {
            f32 mag = PSVecMag(&vel);
            f32 maxSpd = func_80117c78();
            f32 spd = 0.2f;
            f32 diff = mag - *(f32 *)(mp + 0x14f0);
            if (diff < 0.2f) {
            } else {
                spd += 1.3f * (diff / maxSpd);
            }
            spd *= lbl_805ae8e8;
            vel.x = -*(f32 *)(mp + 0x14e4) * spd;
            vel.y = -*(f32 *)(mp + 0x14e8) * spd;
            vel.z = -*(f32 *)(mp + 0x14ec) * spd;
        } else {
            PSVECScale((const Vec3 *)(mp + 0x14e4), &wind, lbl_805ae8e8 * *(f32 *)(mp + 0x14f0));
            PSVECAdd(&vel, &wind, &vel);
        }
    }
    if (vel.x || vel.z) {
        *(f32 *)(mp + 0x178) = angleABf(0.0f, 0.0f, vel.x, vel.z);
    }
    func_80131520();
    *(s32 *)(mp + 0x1bc) = 0;
    *(s32 *)(mp + 0x1cc) = 0;
    *(s32 *)(mp + 0x1d0) = 0;
    func_80131614();
    func_80131488();
    if (camCheck3d(*(s32 *)(((u8 *)&lbl_80510458) + 0x120)) == 0) {
        s32 canMoveY = 0;
        f32 moveAng;
        f32 moveSpd;
        if (vel.x) {
            moveAng = angleABf(0.0f, 0.0f, vel.x, 0.0f);
            moveSpd = __fabsf(vel.x);
        } else {
            moveAng = func_8015051c(*(f32 *)(mp + 0x184));
            moveSpd = 0.0f;
        }
        func_80138260(moveSpd, moveAng);
        func_8013672c();
        func_80133b48();
        if (vel.y > 0.0f) {
            if (*(s32 *)(mp + 0x1d4) == 0) {
                canMoveY = 1;
            }
        } else {
            if (*(s32 *)(mp + 0x1c4) == 0) {
                canMoveY = 1;
            }
        }
        if (canMoveY != 0) {
            *(f32 *)(mp + 0x60) += vel.y;
        }
    } else {
        s32 canMoveY = 0;
        s32 doMove = 0;
        if (vel.x || vel.z) {
            doMove = 1;
        } else if (0.0f == *(f32 *)(mp + 0x148) + *(f32 *)(mp + 0x14f0)) {
            doMove = 1;
        }
        if (doMove != 0) {
            func_80138260(*(f32 *)(mp + 0x148) + *(f32 *)(mp + 0x14f0), *(f32 *)(mp + 0x178));
        }
        func_8013672c();
        func_80133b48();
        if (vel.y > 0.0f) {
            if (*(s32 *)(mp + 0x1d4) == 0) {
                canMoveY = 1;
            }
        } else {
            if (*(s32 *)(mp + 0x1c4) == 0) {
                canMoveY = 1;
            }
        }
        if (canMoveY != 0) {
            *(f32 *)(mp + 0x60) += vel.y;
        }
    }
    scaled.x = *(f32 *)(mp + 0x1354) * *(f32 *)(mp + 0x148);
    scaled.y = *(f32 *)(mp + 0x1358) * *(f32 *)(mp + 0x148);
    scaled.z = *(f32 *)(mp + 0x135c) * *(f32 *)(mp + 0x148);
    if (*(s32 *)(mp + 0x1c0) != 0) {
        if (camCheck3d(*(s32 *)(((u8 *)&lbl_80510458) + 0x120)) == 0) {
            scaled.z = 0.0f;
            scaled.x = 0.0f;
        } else {
            f32 ax = __fabsf(scaled.x);
            f32 az = __fabsf(scaled.z);
            if (ax > az) {
                scaled.x = 0.0f;
            } else if (ax < az) {
                scaled.z = 0.0f;
            } else {
                scaled.z = 0.0f;
                scaled.x = 0.0f;
            }
        }
    }
    if (*(f32 *)(mp + 0x1358) > 0.0f && *(s32 *)(mp + 0x1d4) != 0) {
        scaled.y = 0.0f;
    }
    if (*(f32 *)(mp + 0x1358) < 0.0f && *(s32 *)(mp + 0x1c4) != 0) {
        scaled.y = 0.0f;
    }
    *(f32 *)(mp + 0x148) = PSVecMag(&scaled);
    if (*(f32 *)(mp + 0x148)) {
        PSVECNormalize(&scaled, &scaled);
    }
    *(Vec3 *)(mp + 0x1354) = scaled;
}

s32 marioTakeDamage(void * attacker, u32 flags, s32 dmg) {
    u32 was3d;
    u8 * mp = ((u8 *)&lbl_80510458);
    s32 statusHit;

    if (!(flags & 1)) {
        if ((seqGetSeq() != 2 ? 0 : (*(s8 *)(mp + 0x35) != 0 ? 0 : (func_80176688() != 0))) == 0 ||
            *(s8 *)(((u8 *)&lbl_80510458) + 0x34) != 0 ||
            (*(u32 *)(mp + 0) & 0x10)) {
            return 0;
        }
    }
    if (*(u16 *)(mp + 0x2c) == 0x44) {
        return 0;
    }
    if (*(u16 *)(mp + 0x2c) == 0x24 && func_80167320() == 0) {
        return 0;
    }
    if (func_80116224() != 0) {
        u8 * m2;
        func_801162a8();
        m2 = ((u8 *)&lbl_80510458);
        *(f32 *)(m2 + 0x48) = 60.0f;
        *(u32 *)(m2 + 8) = (*(u32 *)(m2 + 8) | 0x00100000) & ~0x00200000;
        return 0;
    }
    spsndSFXOn_3D(lbl_803339a4 + 0x1b7, (Vec3 *)(mp + 0x5c));
    {
        u8 * m2 = ((u8 *)&lbl_80510458);
        s32 r = irand(7500);
        if (pouchCheckPixlSelected(0xe5) == 0) {
            s32 idx;
            if (r < 2500) {
                idx = 0;
            } else if (r < 5000) {
                idx = 1;
            } else {
                idx = 2;
            }
            spsndSFXOn_3D(lbl_80426780[*(s8 *)(m2 + 0x38)][idx], (Vec3 *)(m2 + 0x5c));
        }
    }
    func_80130c80(1);
    func_801560f0(1);
    func_8012f4c0();
    marioDropCatch();
    was3d = (*(u32 *)(mp + 8) >> 24) & 1;
    func_80176918();
    func_80115e20();
    statusHit = 0;
    if (flags & 0x100) {
        func_80154f3c(8, 2);
        statusHit = 1;
    } else if (flags & 0x200) {
        func_80154f3c(2, 2);
        statusHit = 1;
    } else if (flags & 0x400) {
        func_80154f3c(4, 2);
        statusHit = 1;
    } else if (flags & 0x800) {
        func_80154f3c(0x10, 2);
        statusHit = 1;
    } else if (flags & 0x1000) {
        if (*(u16 *)(mp + 0x2c) != 0x22) {
            statusHit = 1;
        }
    } else if (flags & 0x2000) {
        if (*(u16 *)(mp + 0x2c) != 0x21) {
            statusHit = 1;
        }
    } else if (flags & 0x4000) {
        if (*(u16 *)(mp + 0x2c) != 0x20) {
            statusHit = 1;
        }
    } else if (flags & 0x8000) {
        if (*(u16 *)(mp + 0x2c) != 0x1f) {
            statusHit = 1;
        }
    } else if (flags & 0x10000) {
        func_80154f3c(1, 2);
        statusHit = 1;
    }
    if (*(u32 *)(mp + 0x10) & 0x20) {
        dmg /= 2;
    }
    if (!(flags & 4)) {
        func_800bc998(func_800bc828(0, dmg, *(f32 *)((Vec3 *)(mp + 0x5c)), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64)), attacker);
    }
    pouchAddHp(-dmg);
    if (pouchGetHp() == 0) {
        func_80161cf8(0);
        return 1;
    }
    if (*(u16 *)(mp + 0x2c) >= 0x23 && *(u16 *)(mp + 0x2c) <= 0x43) {
        switch (*(u16 *)(mp + 0x2c)) {
            case 0x2b:
            case 0x30:
                *(f32 *)(mp + 0x148) = func_80118f80();
                *(f32 *)(mp + 0x3d0) = 1440.0f;
                marioChgMot(2);
                break;
            default:
                marioChgMot(0);
                break;
        }
    }
    if (statusHit != 0) {
        if (flags & 0x1000) {
            marioChgMot(0x22);
            return 0;
        }
        if (flags & 0x2000) {
            u8 * m2;
            marioChgMot(0x21);
            *(f32 *)(mp + 0x1478) = 60.0f;
            m2 = ((u8 *)&lbl_80510458);
            *(f32 *)(m2 + 0x48) = 60.0f;
            *(u32 *)(m2 + 8) = (*(u32 *)(m2 + 8) | 0x00100000) & ~0x00200000;
            return 0;
        }
        if (flags & 0x4000) {
            u8 * m2;
            marioChgMot(0x20);
            *(f32 *)(mp + 0x1478) = 60.0f;
            m2 = ((u8 *)&lbl_80510458);
            *(f32 *)(m2 + 0x48) = 60.0f;
            *(u32 *)(m2 + 8) = (*(u32 *)(m2 + 8) | 0x00100000) & ~0x00200000;
            return 0;
        }
        if (flags & 0x8000) {
            u8 * m2;
            marioChgMot(0x1f);
            *(f32 *)(mp + 0x1478) = 60.0f;
            m2 = ((u8 *)&lbl_80510458);
            *(f32 *)(m2 + 0x48) = 60.0f;
            *(u32 *)(m2 + 8) = (*(u32 *)(m2 + 8) | 0x00100000) & ~0x00200000;
            return 0;
        }
    }
    if (*(u16 *)(mp + 0x2c) == 0x1f || *(u16 *)(mp + 0x2c) == 0x21) {
        u8 * m2 = ((u8 *)&lbl_80510458);
        *(f32 *)(m2 + 0x48) = 60.0f;
        *(u32 *)(m2 + 8) &= ~0x00300000;
        return 0;
    }
    if (flags & 0x20000) {
        if (flags & 2) {
            *(u32 *)(mp + 4) |= 0x00040000;
        }
        marioChgMot(0x1c);
        return 0;
    }
    if (attacker != 0) {
        if (flags & 2) {
            *(u32 *)(mp + 4) |= 0x00040000;
        }
        if ((flags & 8) && *(f32 *)(mp + 0x48)) {
            *(u32 *)(mp + 4) |= 0x00040000;
        }
        if (*(u32 *)(mp + 4) & 0x00400000) {
            func_8011759c(attacker);
        } else if (*(u32 *)(mp + 4) & 0x100) {
            func_80113a10(attacker);
        } else if (flags & 0x10000000) {
            func_80142fc4(attacker);
        } else {
            func_80142f30(attacker);
        }
        *(f32 *)(mp + 0x1478) = 0.0f;
    } else {
        s32 setInv = 1;
        if (flags & 2) {
            setInv = 0;
        }
        if ((flags & 8) && *(f32 *)(mp + 0x48)) {
            setInv = 0;
        }
        if (setInv != 0) {
            u8 * m2 = ((u8 *)&lbl_80510458);
            *(f32 *)(m2 + 0x48) = 180.0f;
            *(u32 *)(m2 + 8) &= ~0x00300000;
        }
        if (was3d != 0) {
            marioChgMot(0);
        }
    }
    return 0;
}


extern const char *animPoseGetCurrentAnim(s32 id);
extern void animPoseSetAnim(s32 id, const char *name, s32 force);
extern void animPoseSetPaperAnim(s32 id, const char *name, s32 force);
extern void animPoseMain(s32 id);
extern void dispEntry(s32 camId, s32 mode, void (*func)(s32, void *), void *param, f32 z);
extern void func_80133288(void);

extern u32 strlen(const char *s);
extern s32 sprintf(char *buf, const char *fmt, ...);
typedef struct { f32 x, y, z; } MarioPreVec;

void marioPreDisp(void);

void marioPreDisp(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    Vec3 pos;
    f32 z;
    s32 show;

    func_801275dc();
    if (*(s8 *)(mp + 0x34) == 0 && !(*(u32 *)(mp + 8) & 0x100U)) {
        marioMakeDispDir();
    }
    if ((s32)*(u8 *)(mp + 0x38) == 3) {
        u8 *m = (u8 *)&lbl_80510458;
        if (!(*(u32 *)m & 0x40000000U) && !(*(u32 *)(m + 0xc) & 0x00003000U)) {
            const char *anim = animPoseGetCurrentAnim(*(s32 *)(m + 0x24c + ((*(u32 *)(m + 8) >> 31) & 1) * 4));
            u32 len = strlen(anim);
            if (*(f32 *)(m + 0x180) >= 90.0f && *(f32 *)(m + 0x180) < 270.0f) {
                if (anim[len - 1] != 'R') {
                    *(u32 *)(m + 0xc) |= 0x1000U;
                }
            } else {
                if (anim[len - 1] == 'R') {
                    *(u32 *)(m + 0xc) |= 0x1000U;
                }
            }
        }
    }
    if (*(u32 *)(mp + 0xc) & 0x00003000U) {
        char buf[256];
        s32 isR = 0;
        const char *prefix;
        *(u32 *)(mp + 0xc) &= ~0x00003000U;
        if ((s32)*(u8 *)(mp + 0x38) == 3 && !(*(u32 *)mp & 0x40000000U) &&
            *(f32 *)(mp + 0x180) >= 90.0f && *(f32 *)(mp + 0x180) < 270.0f) {
            isR = 1;
        }
        if (*(u32 *)&lbl_80510458 & 0x40000000U) {
            switch (*(s8 *)((u8 *)&lbl_80510458 + 0x38)) {
                case 0: prefix = lbl_803339a4 + 0xbb; break;
                case 3: prefix = lbl_803339a4 + 0xc6; break;
                case 1: prefix = lbl_803339a4 + 0xd1; break;
                case 2: prefix = lbl_803339a4 + 0xd1; break;
                default: prefix = NULL; break;
            }
        } else {
            switch (*(s8 *)((u8 *)&lbl_80510458 + 0x38)) {
                case 0: prefix = lbl_803339a4 + 0xd2; break;
                case 3: prefix = lbl_803339a4 + 0xd9; break;
                case 1: prefix = lbl_803339a4 + 0xd1; break;
                case 2: prefix = lbl_803339a4 + 0xd1; break;
                default: prefix = NULL; break;
            }
        }
        sprintf(buf, lbl_803339a4 + 0xe0, prefix, *(const char **)(mp + 0x1c), isR ? (lbl_803339a4 + 0xe7) : (lbl_803339a4 + 0xd1));
        animPoseSetAnim(*(s32 *)(mp + 0x24c + ((*(u32 *)((u8 *)&lbl_80510458 + 8) >> 31) & 1) * 4), buf, 1);
        if (*(const char **)(mp + 0x20) != NULL) {
            animPoseSetPaperAnim(*(s32 *)(mp + 0x24c), *(const char **)(mp + 0x20), 1);
        }
        animPoseSetLocalTime(*(s32 *)(mp + 0x24c + ((*(u32 *)((u8 *)&lbl_80510458 + 8) >> 31) & 1) * 4), (f32)*(u16 *)(mp + 0x24));
    } else if (*(u32 *)(mp + 0xc) & 0x00004000U) {
        if (*(const char **)(mp + 0x20) != NULL) {
            animPoseSetPaperAnim(*(s32 *)(mp + 0x24c), *(const char **)(mp + 0x20), 1);
        }
        *(u32 *)(mp + 0xc) &= ~0x00004000U;
    }
    func_8012c948();
    animPoseMain(*(s32 *)(mp + 0x24c + ((*(u32 *)((u8 *)&lbl_80510458 + 8) >> 31) & 1) * 4));
    pos = *(Vec3 *)(mp + 0x5c);
    ((void (*)(const void *, const void *, void *))PSMTX44MultVec)((const f32 (*)[4])((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x94), (const Vec3 *)&pos, (Vec3 *)&pos);
    z = 5000.0f * pos.z + 5000.0f;
    if (z < 0.0f) {
        z = 0.0f;
    } else if (z > 10000.0f) {
        z = 10000.0f;
    }
    z *= -1.0f;
    show = 1;
    if (*(u32 *)mp & 0x40000000U) {
        if (*(f32 *)(mp + 0x3e8) < 180.0f && (*(s32 *)(mp + 0x30) % 32) > 24) {
            show = 0;
        }
    } else if (*(u16 *)(mp + 0x2c) == 0x1b || *(u16 *)(mp + 0x2c) == 0x1c ||
               func_80113cb0() != 0 || func_801177e4() != 0) {
        if (*(u16 *)(mp + 0x2c) != 0x22 && (*(s32 *)(mp + 0x30) % 5) < 2) {
            show = 0;
        }
    } else if (*(f32 *)(mp + 0x48) > 0.0f && !(*(u32 *)(mp + 8) & 0x00100000U)) {
        if (*(u32 *)(mp + 8) & 0x00200000U) {
            if (*(f32 *)(mp + 0x48) > 15.0f && (*(s32 *)(mp + 0x30) % 5) < 2) {
                show = 0;
            }
        } else if (*(u32 *)(mp + 0x30) & 2U) {
            show = 0;
        }
    }
    if (*(s8 *)((u8 *)&lbl_80510458 + 0x35) != 0 || *(s8 *)((u8 *)&lbl_80510458 + 0x34) != 0) {
        show = 1;
    }
    if (!(*(u32 *)(mp + 8) & 1U) && show != 0) {
        dispEntry(5, 4, (void (*)(s32, void *))marioDisp, mp, z);
        dispEntry(5, 7, (void (*)(s32, void *))marioDisp, mp, z);
        dispEntry(5, 10, (void (*)(s32, void *))marioDisp, mp, z);
    }
    if ((*(u32 *)(mp + 8) & 0x80U) && show != 0) {
        dispEntry(*(s32 *)(mp + 0x124), 4, (void (*)(s32, void *))marioDisp, mp, z);
        dispEntry(*(s32 *)(mp + 0x124), 7, (void (*)(s32, void *))marioDisp, mp, z);
        dispEntry(*(s32 *)(mp + 0x124), 10, (void (*)(s32, void *))marioDisp, mp, z);
    }
    if (*(s32 *)(mp + 0x1308) != -1 && show != 0) {
        dispEntry(1, 4, (void (*)(s32, void *))func_80128f2c, mp, z);
        dispEntry(1, 7, (void (*)(s32, void *))func_80128f2c, mp, z);
        dispEntry(1, 10, (void (*)(s32, void *))func_80128f2c, mp, z);
    }
    s32 disp2 = 0;
    if (*(u8 *)(mp + 0x14) != 0) {
        disp2 = 1;
    }
    if ((*(u8 *)(mp + 0x14) & 0xcU) && *(u16 *)(mp + 0x2c) == 0x19 && (*(u32 *)(mp + 8) & 1U)) {
        disp2 = 0;
    }
    if (disp2 != 0) {
        Vec3 v;
        f32 z2;
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        sincosf(*(f32 *)(mp + 0x170), &v.x, &v.z);
        v.y = 0.0f;
        PSVECScale((const Vec3 *)&v, (Vec3 *)&v, 5.0f);
        PSVECAdd((const Vec3 *)&pos, (const Vec3 *)&v, (Vec3 *)&pos);
        ((void (*)(const void *, const void *, void *))PSMTX44MultVec)((const f32 (*)[4])((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x94), (const Vec3 *)&pos, (Vec3 *)&pos);
        z2 = 5000.0f * pos.z + 5000.0f;
        if (z2 < 0.0f) {
            z2 = 0.0f;
        } else if (z2 > 10000.0f) {
            z2 = 10000.0f;
        }
        z2 = z2 * -1.0f;
        dispEntry(5, 10, (void (*)(s32, void *))func_801291f8, mp, z2);
    }
    func_80133288();
    if (!(*(u32 *)(mp + 8) & 0x1000U) && *(void **)(mp + 0x1dc) != NULL && !(*(u32 *)mp & 0x02000000U)) {
        u32 attr = hitGetAttr(*(void **)(mp + 0x1dc));
        func_80127f5c((Vec3 *)(mp + 0x5c), (f32 *)(mp + 0xbc), attr, *(f32 *)(mp + 0x1a8), func_801318f8());
    }
}


void func_80128378(void *mtx_v, f32 ang) {
    u8 *mp = (u8 *)&lbl_80510458;
    f32 (*mtx)[4] = (f32 (*)[4])mtx_v;
    f32 tmpMtx[3][4];
    f32 sign = 1.0f;
    f32 baseScale;
    f32 flipZ;
    f32 zOff;
    f32 dispAng;

    mtx[0][0] = *(f32 *)(mp + 0x1364);
    mtx[1][0] = *(f32 *)(mp + 0x1368);
    mtx[2][0] = *(f32 *)(mp + 0x136c);
    mtx[0][1] = *(f32 *)(mp + 0x1370);
    mtx[1][1] = *(f32 *)(mp + 0x1374);
    mtx[2][1] = *(f32 *)(mp + 0x1378);
    mtx[0][2] = *(f32 *)(mp + 0x137c);
    mtx[1][2] = *(f32 *)(mp + 0x1380);
    mtx[2][2] = *(f32 *)(mp + 0x1384);
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;

    baseScale = (*(u32 *)&lbl_80510458 & 0x02000000U) ? 0.800000011920929f : 2.0f;
    PSMTXScale(tmpMtx, *(f32 *)(mp + 0xbc) * baseScale, *(f32 *)(mp + 0xc0) * baseScale, *(f32 *)(mp + 0xc4) * baseScale);
    PSMTXConcat(mtx, tmpMtx, mtx);

    if (!(*(u32 *)(mp + 8) & 0x8U) && *(u16 *)(mp + 0x2c) == 0x11) {
        f32 a = func_801504e8(*(f32 *)(mp + 0xb0));
        flipZ = (a >= 90.0f && a <= 270.0f) ? -1.0f : 1.0f;
        PSMTXScale(tmpMtx, 1.0f, 1.0f, flipZ);
        PSMTXConcat(tmpMtx, mtx, mtx);
    }

    if (!(*(u32 *)(mp + 8) & 0x00000c00U)) {
        if (*(u32 *)(mp + 8) & 0x10U) {
            PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(tmpMtx, mtx, mtx);
        } else if (!(*(u32 *)(mp + 8) & 0x8U)) {
            f32 a = func_801504e8(ang);
            if (a >= 90.0f && a <= 270.0f) {
                PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
                PSMTXConcat(tmpMtx, mtx, mtx);
                sign *= -1.0f;
            }
        }
    } else {
        if (*(u32 *)(mp + 8) & 0x00000400U) {
            PSMTXScale(tmpMtx, 1.0f, 1.0f, 1.0f);
        } else {
            PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
            sign *= -1.0f;
        }
        PSMTXConcat(tmpMtx, mtx, mtx);
    }

    if (marioCheck3d() == 1) {
        s32 mode = *(s32 *)(mp + 0x1360);
        if (mode == 2 || mode == 3) {
            PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(tmpMtx, mtx, mtx);
            sign *= -1.0f;
        }
    }

    if (__fabsf(compAngle(0.0f, func_801504e8(*(f32 *)(mp + 0xb4)))) >= 90.0) {
        PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(tmpMtx, mtx, mtx);
        sign *= -1.0f;
    }
    if (__fabsf(compAngle(0.0f, reviseAngle(*(f32 *)(mp + 0xb0)))) >= 90.0f) {
        PSMTXScale(tmpMtx, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(tmpMtx, mtx, mtx);
        sign *= -1.0f;
    }

    zOff = 0.0f;
    if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
        switch ((s32)*(s8 *)(mp + 0x38)) {
        case 0:
            zOff = (sign < 0.0f) ? -4.0f : 4.0f;
            break;
        case 1:
            zOff = (sign < 0.0f) ? -2.0f : 2.0f;
            break;
        }
    }
    zOff *= *(f32 *)(mp + 0xc4);

    PSMTXTrans(tmpMtx, -*(f32 *)(mp + 0xa4), -*(f32 *)(mp + 0xa8), -*(f32 *)(mp + 0xac) + zOff);
    PSMTXConcat(tmpMtx, mtx, mtx);

    ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x137c), 0.01745329238474369f * *(f32 *)(mp + 0xb8));
    PSMTXConcat(tmpMtx, mtx, mtx);
    ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1364), 0.01745329238474369f * *(f32 *)(mp + 0xb0));
    PSMTXConcat(tmpMtx, mtx, mtx);

    dispAng = func_801504e8(ang - *(f32 *)(mp + 0x170));
    if (marioCheck3d() == 1) {
        s32 mode = *(s32 *)(mp + 0x1360);
        if (mode == 1) {
            ((void (*)(f32 (*)[4], char, f32))PSMTXRotRad)(tmpMtx, 'y', 0.01745329238474369f * dispAng);
        } else if (mode == 2) {
            Vec3 axis = { -1.0f, 0.0f, 0.0f };
            ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, &axis, 0.01745329238474369f * dispAng);
        } else {
            ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1370), 0.01745329238474369f * dispAng);
        }
    } else {
        ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1370), 0.01745329238474369f * dispAng);
    }
    PSMTXConcat(tmpMtx, mtx, mtx);

    ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1370), 0.01745329238474369f * func_801504e8(*(f32 *)(mp + 0xb4)));
    PSMTXConcat(tmpMtx, mtx, mtx);

    if (*(u32 *)(mp + 8) & 0x00000c00U) {
        f32 a = func_801504e8(ang);
        if (a >= 90.0f && a <= 270.0f) {
            f32 r = (*(u32 *)(mp + 8) & 0x00000400U) ? 180.0f : 0.0f;
            ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1370), 0.01745329238474369f * r);
            PSMTXConcat(tmpMtx, mtx, mtx);
        } else {
            f32 r = (*(u32 *)(mp + 8) & 0x00000400U) ? 0.0f : 180.0f;
            ((void (*)(f32 (*)[4], const Vec3 *, f32))PSMTXRotAxisRad)(tmpMtx, (const Vec3 *)(mp + 0x1370), 0.01745329238474369f * r);
            PSMTXConcat(tmpMtx, mtx, mtx);
        }
    }

    {
        f32 s, c;
        sincosf(*(f32 *)(mp + 0x170), &s, &c);
        PSMTXTrans(tmpMtx,
                   *(f32 *)(mp + 0xa4) - s * __fabsf(zOff),
                   *(f32 *)(mp + 0xa8),
                   *(f32 *)(mp + 0xac) - c * __fabsf(zOff));
        PSMTXConcat(tmpMtx, mtx, mtx);
    }
}


extern void func_80144ebc(void *p);
extern f32 func_801440f4(void);
extern f32 func_801440a0(void);
extern void func_80144bbc(f32 y, f32 a, f32 b, f32 c);
extern s32 func_8014651c(void);
extern f32 func_80113cfc(void);
extern void func_801360b8(void);
void func_80125998(void);

void func_80125998(void) {
    u8 *mp = (u8 *)&lbl_80510458;
    f32 spdScale = lbl_805ae8e8;
    s32 prevHit = *(s32 *)(mp + 0x1c0);
    f32 vx, vy, vz, vExtY;
    f32 ang, mag;
    f32 s, c;
    Vec3 tmp;

    func_80131520();
    *(s32 *)(mp + 0x1bc) = 0;
    *(s32 *)(mp + 0x1cc) = 0;
    *(s32 *)(mp + 0x1d0) = 0;
    if (*(u32 *)&lbl_80510458 & 2U) {
        return;
    }
    if (*(u32 *)mp & 0x10U) {
        f32 step;
        if (!(*(u32 *)mp & 0x20U) && *(u16 *)(mp + 0x2c) != 0x12) {
            *(f32 *)(mp + 0x174) = *(f32 *)(mp + 0x178);
        }
        sincosf(*(f32 *)(mp + 0x178), &s, &c);
        step = *(f32 *)(mp + 0x148) * spdScale;
        PSVECScale((const Vec3 *)(mp + 0x1364), &tmp, s * step);
        PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
        PSVECScale((const Vec3 *)(mp + 0x137c), &tmp, c * step);
        PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
        return;
    }

    if (func_80176a10() == 0 && (*(u32 *)mp & 0x400U)) {
        *(f32 *)(mp + 0x134) -= *(f32 *)(mp + 0x140);
        *(f32 *)(mp + 0x13c) -= *(f32 *)(mp + 0x144);
    }

    vx = 0.0f;
    vy = 0.0f;
    vExtY = 0.0f;
    if (!(*(u32 *)mp & 0x80U) && *(f32 *)(mp + 0x50) != 0.0f) {
        f32 push = *(f32 *)(mp + 0x168) * *(f32 *)(mp + 0x248);
        if (*(u32 *)mp & 0x00100000U) {
            push = 0.0f;
        } else if (*(u32 *)(mp + 0x10) & 2U) {
            push *= 0.009999999776482582f;
        } else {
            push *= 0.014999999664723873f;
            if (!(*(u32 *)mp & 0x00070000U)) {
                push *= 0.25f;
            }
            if (*(u32 *)mp & 0x02000000U) {
                push *= 0.4000000059604645f;
            }
            if (prevHit != 0 && __fabsf(compAngle(*(f32 *)(mp + 0x218), *(f32 *)(mp + 0x178))) >= 170.0f) {
                push *= 0.10000000149011612f;
            }
            {
                f32 ad = __fabsf(compAngle(*(f32 *)(mp + 0x16c), *(f32 *)(mp + 0x3c4)));
                if (ad > 1.0f && ad < 95.0f) {
                    push = 0.0f;
                }
            }
        }
        sincosf(*(f32 *)(mp + 0x16c), &s, &c);
        vx = push * s;
        vExtY = push * c;
    }

    {
        f32 moveSpd = *(f32 *)(mp + 0x148);
        if (*(void **)(mp + 0x1c4) != NULL) {
            if (hitGetAttr(*(void **)(mp + 0x1c4)) & 0x100U) {
                *(u32 *)mp |= 0x04000000U;
                moveSpd *= 0.75f;
            } else {
                *(u32 *)mp &= ~0x04000000U;
            }
        } else {
            *(u32 *)mp &= ~0x04000000U;
        }
        sincosf(*(f32 *)(mp + 0x178), &s, &c);
        vx += moveSpd * s;
        vz = moveSpd * c + vExtY;
    }

    if (!(*(u32 *)mp & 0x02080000U)) {
        if (0.0f != *(f32 *)(mp + 0x244)) {
            vx *= (f32)cos((f64)((3.1415927410125732f * *(f32 *)(mp + 0x238)) / 180.0f));
        }
        if (0.0f != *(f32 *)(mp + 0x23c)) {
            vz *= (f32)cos((f64)((3.1415927410125732f * *(f32 *)(mp + 0x238)) / 180.0f));
        }
    }

    if ((f32)sqrt((f64)(vx * vx + vz * vz)) != 0.0f) {
        ang = angleABf(0.0f, 0.0f, vx, vz);
    } else {
        ang = func_8015051c(*(f32 *)(mp + 0x180));
    }
    *(f32 *)(mp + 0x188) = ang;

    vx += *(f32 *)(mp + 0x134) / spdScale;
    vz += *(f32 *)(mp + 0x13c) / spdScale;
    if ((*(u32 *)(mp + 4) & 0x100U) && (*(u32 *)mp & 0x100U)) {
        *(f32 *)(mp + 0x138) = 0.0f;
    }

    {
        s32 useArc = 0;
        if (*(f32 *)(mp + 0x138) != 0.0f) {
            if ((*(u32 *)mp & 0x00010000U) && *(u16 *)(mp + 0x2c) != 0x45) {
                if (!(*(u32 *)(mp + 0xc) & 0x00080000U)) {
                    useArc = 1;
                }
            } else if (*(u32 *)mp & 0x00030000U) {
                useArc = 1;
            }
        }
        if (useArc != 0) {
            f32 ny;
            func_80144ebc(mp + 0xcd8);
            ny = *(f32 *)(mp + 0xcf4) + *(f32 *)(mp + 0x138);
            if (ny < 0.0f) {
                f32 lim = 1.5f * func_801440f4();
                if (ny < lim) {
                    ny = lim;
                }
            } else {
                f32 lim = 1.5f * func_801440a0();
                if (ny > lim) {
                    ny = lim;
                }
            }
            if (0.0f == *(f32 *)(mp + 0xcf8) && 0.0f == *(f32 *)(mp + 0xcfc) && 0.0f == *(f32 *)(mp + 0xd00)) {
                if (*(u32 *)mp & 0x00010000U) {
                    *(f32 *)(mp + 0xcf8) = 0.009999999776482582f;
                } else {
                    *(f32 *)(mp + 0xcf8) = -0.009999999776482582f;
                }
            }
            func_80144bbc(ny, *(f32 *)(mp + 0xcf8), *(f32 *)(mp + 0xcfc), *(f32 *)(mp + 0xd00));
        } else {
            *(f32 *)(mp + 0x60) += (vy + *(f32 *)(mp + 0x138));
        }
    }

    mag = (f32)sqrt((f64)(vx * vx + vz * vz));
    if (mag != 0.0f) {
        ang = angleABf(0.0f, 0.0f, vx, vz);
    } else {
        ang = func_8015051c(*(f32 *)(mp + 0x180));
    }

    if (!(*(u32 *)mp & 0x00100000U) && (*(u32 *)mp & 0x00030000U)) {
        f32 maxSpd;
        if (func_8014651c() != 0) {
            maxSpd = func_80113cfc();
        } else if (*(u32 *)(mp + 0x10) & 2U) {
            f32 s1 = func_80118fc0();
            f32 s2 = *(f32 *)(mp + 0x160);
            maxSpd = (s2 < s1) ? s1 : s2;
        } else if (*(u16 *)(mp + 0x2c) == 9 || (*(u16 *)(mp + 0x2e) == 9 && *(u16 *)(mp + 0x2c) == 0xa)) {
            maxSpd = *(f32 *)(mp + 0x15c);
        } else {
            f32 s1 = func_80119000();
            f32 s2 = *(f32 *)(mp + 0x160);
            maxSpd = (s2 < s1) ? s1 : s2;
        }
        if (mag > maxSpd) {
            mag = maxSpd;
        }
    }

    if (*(u32 *)mp & 0x1000U) {
        mag = 0.0f;
    }
    mag *= spdScale;
    *(f32 *)(mp + 0x154) = mag;

    if (*(u32 *)mp & 0x40U) {
        ang = *(f32 *)(mp + 0x17c);
        *(f32 *)(mp + 0x178) = ang;
    } else if ((*(u32 *)mp & 0x400U) && *(u16 *)(mp + 0x2c) != 0x47 && *(u16 *)(mp + 0x2c) != 0x48) {
        ang = *(f32 *)(mp + 0x178);
    }

    if ((*(u32 *)mp & 0x400U) && *(u16 *)(mp + 0x2c) != 0x47 && *(u16 *)(mp + 0x2c) != 0x48) {
        f32 s, c;
        Vec3 tmp;
        mag = *(f32 *)(mp + 0x148) * spdScale;
        sincosf(ang, &s, &c);
        PSVECScale((const Vec3 *)(mp + 0x1364), &tmp, mag * s);
        PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
        PSVECScale((const Vec3 *)(mp + 0x137c), &tmp, mag * c);
        PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
        return;
    }

    func_80138260(mag, ang);
    func_801360b8();
}


typedef struct { u8 r, g, b, a; } MarioTevColor;
extern void GXSetTevKColor(s32 id, MarioTevColor col);
extern void GXSetTevColor(s32 id, MarioTevColor col);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevKColorSel(s32 stage, s32 sel);
extern s32 func_80115f00(void);
extern u8 func_801161b0(void);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);

void func_8012c218(u8 * param) {
    u8 * mp = (u8 *)&lbl_80510458;
    s32 stage = *(s32 *)(param + 0x10);
    s32 v14 = *(s32 *)(param + 0x14);
    s32 v18 = *(s32 *)(param + 0x18);
    s32 v1c = *(s32 *)(param + 0x1c);

    if (*(u32 *)(mp + 8) & 0x10000000U) {
        MarioTevColor col = { 0, 0, 0, 255 };
        u8 v = *(u8 *)(mp + 0x14fc);
        col.r = v;
        col.g = v;
        col.b = v;
        GXSetTevKColor(1, col);
        GXSetTevOrder(stage, 0xff, 0xff, 4);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 0xe, 0xf, 0xf, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevKColorSel(stage, 0xd);
        stage++;
    } else if (func_80115f00() != 0) {
        u8 v = func_801161b0();
        MarioTevColor col = { 0, 0, 0, 255 };
        col.r = v;
        col.g = v;
        col.b = v;
        GXSetTevKColor(1, col);
        GXSetTevOrder(stage, 0xff, 0xff, 4);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 0xe, 0xf, 0xf, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevKColorSel(stage, 0xd);
        stage++;
    }

    if ((*(s8 *)((u8 *)&lbl_80510458 + 0x35) != 0 || *(s8 *)((u8 *)&lbl_80510458 + 0x34) != 0) &&
        !(*(u32 *)(mp + 8) & 0x00020000U)) {
        goto done;
    }

    if (*(u32 *)(mp + 0x10) & 0x60U) {
        MarioTevColor kc;

        GXSetTevColorOp(stage - 1, 0, 0, 0, 1, 2);
        GXSetTevColor(3, (MarioTevColor){ 0, 0, 68, 255 });
        GXSetTevOrder(stage, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage, 0xc, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 4, 6, 0xc, 0xf);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);

        GXSetTevKColor(2, (MarioTevColor){ 121, 0, 0, 255 });
        GXSetTevOrder(stage + 1, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage + 1, 8, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage + 1, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage + 1, 4, 0xe, 0xc, 0);
        GXSetTevAlphaIn(stage + 1, 7, 7, 7, 0);
        GXSetTevKColorSel(stage + 1, 0xe);

        GXSetTevKColor(3, (MarioTevColor){ 0, 120, 0, 255 });
        GXSetTevOrder(stage + 2, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage + 2, 0xa, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage + 2, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage + 2, 4, 0xe, 0xc, 0);
        GXSetTevAlphaIn(stage + 2, 7, 7, 7, 0);
        GXSetTevKColorSel(stage + 2, 0xf);

        if ((*(u32 *)(mp + 0x10) & 0x60U) == 0x60U) {
            kc.r = (u8)(s32)intplGetValue(0xb, 0.0f, 255.0f, *(s32 *)((u8 *)gp + 0x14), 0x1e);
            kc.g = 0;
            kc.b = (u8)(s32)intplGetValue(0xb, 255.0f, 0.0f, *(s32 *)((u8 *)gp + 0x14), 0x1e);
            GXSetTevKColor(1, kc);
        } else if (*(u32 *)(mp + 0x10) & 0x40U) {
            kc.r = (u8)(s32)intplGetValue(0xb, 0.0f, 255.0f, *(s32 *)((u8 *)gp + 0x14), 0x1e);
            kc.g = 0;
            kc.b = 0;
            GXSetTevKColor(1, kc);
        } else {
            kc.r = 0;
            kc.g = 0;
            kc.b = (u8)(s32)intplGetValue(0xb, 0.0f, 255.0f, *(s32 *)((u8 *)gp + 0x14), 0x1e);
            GXSetTevKColor(1, kc);
        }

        GXSetTevOrder(stage + 3, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage + 3, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage + 3, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage + 3, 0xe, 0xf, 0, 4);
        GXSetTevAlphaIn(stage + 3, 7, 7, 7, 0);
        GXSetTevKColorSel(stage + 3, 0xd);
        stage += 4;
    } else if (*(u32 *)(mp + 0x10) & 1U) {
        MarioTevColor kc;
        kc.r = (u8)(s32)intplGetValue(0xb, 192.0f, 72.0f, *(s32 *)((u8 *)gp + 0x14), 0x3c);
        kc.g = (u8)(s32)intplGetValue(0xb, 255.0f, 172.0f, *(s32 *)((u8 *)gp + 0x14), 0x3c);
        kc.b = (u8)(s32)intplGetValue(0xb, 192.0f, 88.0f, *(s32 *)((u8 *)gp + 0x14), 0x3c);
        GXSetTevKColor(1, kc);
        GXSetTevOrder(stage, 0xff, 0xff, 0xff);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        GXSetTevColorIn(stage, 0xf, 0xe, 0, 0xf);
        GXSetTevAlphaIn(stage, 7, 7, 7, 0);
        GXSetTevKColorSel(stage, 0xd);
        stage++;
    }

done:
    *(s32 *)(param + 0x10) = stage;
    *(s32 *)(param + 0x14) = v14;
    *(s32 *)(param + 0x18) = v18;
    *(s32 *)(param + 0x1c) = v1c;
}


extern u64 lbl_80510450;
extern void func_80131d88(void);
extern void func_8012ba68(void);
extern void func_80123f0c(void);
extern void func_80170384(void);
extern void func_801d10a4(void);
extern s32 pouchGetMaxHp(void);
extern s32 pouchGetHp(void);
extern s32 evtGetValue(void *, s32);
extern void evtSetValue(void *, s32, s32);
extern const char *msgSearch(const char *);
extern s32 msgWindow_Entry(const char *, s32, s32);
extern s32 windowCheckID(s32);
extern void spmarioSystemLevel(s32);
extern void func_80114fa4(void);
extern void func_80150c1c(void);
extern void func_801510a4(void *, void *);
extern void func_80129dfc(void);
extern void func_80152334(void);
extern void func_80152218(void);
extern void func_801311bc(void);
extern void marioHandleSqaush(void);
extern void func_80131ee8(void);
extern void func_8013d10c(void);
extern void func_8013d938(void);
extern u32 hitGetAttr(void *);
extern s32 func_801c85e4(void *);
extern void marioMotion(void);
extern void func_8012a168(void);
extern void func_8014a2bc(void);
extern void func_8012f3c0(void);
extern void func_8012244c(s32);
extern void sincosf(f32, f32 *, f32 *);
extern f32 func_801318bc(void);
extern void func_800ceb80(s32, f32, f32, f32);
extern s32 func_801522c8(void);
extern s32 func_80146e00(void);
extern void *func_801c3bc4(void *, s32, s32);
extern void PSVECSubtract(const Vec3 *, const Vec3 *, Vec3 *);
extern f32 func_801317a0(void);
extern f32 distABf(f32, f32, f32, f32);
extern void func_801c498c(s32, void *, Vec3 *, void *, Vec3 *);
extern s32 func_801522ec(void);
extern void func_80131700(void);
extern void func_801763d0(void);
extern void *func_80133478(void);
extern void marioUpdateCatch(void);
extern void func_80130b30(void);
extern void func_80154ce8(void);
extern void marioPreDisp(void);
extern void func_801501c4(void);
extern void func_801280f8(void);
extern void func_80125854(void);
extern void func_80152454(void);
extern void func_80125998(void);
extern void func_801360b8(void);
extern void func_8013c084(s32);
extern void func_8014209c(void);
extern void marioFall(void);
extern void func_80133a34(void);
extern void func_801335bc(void);
extern void func_80126034(void);
extern void func_80150ad4(void);
extern void marioSetFallPara(void);
extern void marioJump(void);
extern void func_80146e24(void);
extern s32 func_8013262c(void);
extern void func_801326c8(s32, Vec3 *);
extern f32 func_8013294c(s32);
extern f32 func_80132b48(s32);
extern f32 frand(f32);
extern void func_800ab688(s32, f32, f32, f32, f32);
extern void *effNameToPtr(const char *);
extern void *func_8009738c(s32, f32, f32, f32, f32);
extern void func_800974e4(void *);
extern void effSetName(void *, const char *);
extern const char *mobjGetModelName(void *);
extern s32 func_80161b78(void);
extern void seqSetSeq(s32, s32, s32);
extern void func_8013e1f8(void);
extern void func_80121e58(void);
extern void guideMain(void);
extern void fairyMain(void);
extern void func_80153188(void);


static inline void marioUpdateScreenPos_m(void) {
    u8 *m = (u8 *)&lbl_80510458;
    Vec3 p = *(Vec3 *)(m + 0x5c);
    u8 *cam = (u8 *)camGetPtr(*(s32 *)(m + 0x120));
    f32 sz, sy, sx;
    GXProject(p.x, p.y, p.z, *(Mtx34 *)(cam + 0x54), (const f32 *)(cam + 0x38), (const f32 *)(cam + 0x20), &sx, &sy, &sz);
    *(s32 *)(m + 0x128) = (s32)sx;
    *(s32 *)(m + 0x12c) = (s32)sy;
    *(s32 *)(m + 0x130) = (s32)sz;
}

static inline void marioClearRide_m(void) {
    u8 *m = (u8 *)&lbl_80510458;
    if (*(void **)(m + 0x3b0) != NULL) {
        *(void **)(m + 0x3b0) = NULL;
        *(u32 *)(m + 0xc) &= ~0x20000000U;
    }
}

static inline s32 marioCheckFireBlock_m(u8 *m) {
    u32 attr;
    if (m == NULL) return 0;
    if (!(*(u32 *)m & 1U)) return 0;
    if (*(void **)(m + 0x1c4) == NULL) return 0;
    if (*(u16 *)(m + 0x2c) == 0x24 && !func_80167320()) return 0;
    attr = *(u32 *)(*(u8 **)(m + 0x1c4) + 4);
    if (attr & 0x80000000U) return 0;
    if (attr & 0x2000U) return 2;
    return (attr & 0x04000006U) == 0;
}

static inline void marioUpdateZone_m(void) {
    u8 *m = (u8 *)&lbl_80510458;
    Vec3 p;
    f32 *tbl;
    s32 zone;
    if (*(u16 *)(m + 0x2c) == 0x19) {
        p = *(Vec3 *)(m + 0x3d8);
    } else {
        p = *(Vec3 *)(m + 0x5c);
    }
    tbl = *(f32 **)((u8 *)&lbl_80510458 + 0x1554);
    if (tbl == NULL) {
        zone = -1;
    } else {
        zone = 0;
        while (tbl[0] != 2147483648.0f) {
            if (tbl[0] <= p.z && p.z <= tbl[1]) {
                goto found;
            }
            tbl += 2;
            zone++;
        }
        zone = -1;
    }
found:
    if (zone != *(s32 *)(m + 0x1550)) {
        if (*(void **)(m + 0x1558) != NULL) {
            if (((s32 (*)(s32))(*(void **)(m + 0x1558)))(zone)) {
                *(s32 *)(m + 0x1550) = zone;
            }
        } else {
            *(s32 *)(m + 0x1550) = zone;
        }
    }
}

void marioMain(void);
void marioMain(void) {
    u8 *g = (u8 *)gp;
    u64 now = *(u64 *)(g + 0xf8);
    u32 dt = (u32)now - (u32)lbl_80510450;
    u32 usec = (dt * 8U) / ((*(u32 *)0x800000f8 >> 2) / 125000U);
    lbl_805ae8e8 = 60.0f * (f32)usec / 1000000.0f;
    if (lbl_805ae8e8 > 10.0f) {
        lbl_805ae8e8 = 60.0f / (f32)(*(s32 *)(g + 4));
    }
    lbl_80510450 = now;
    if (0.0f == lbl_805ae8e8) {
        lbl_805ae8e8 = 1.0e-5f;
    }

    if (*(u32 *)&lbl_80510458 & 1U) {
        u8 *mp = (u8 *)&lbl_80510458;
        f32 rnd;
        if (*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180) >= 0.0f) {
            rnd = 0.5f;
        } else {
            rnd = -0.5f;
        }
        *(f32 *)(mp + 0x170) = func_801504e8((f32)(s32)(1000.0f * *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180) + rnd) / 1000.0f);
        func_80131d88();
        func_8012ba68();
        marioUpdateZone_m();
        func_80123f0c();
        func_80170384();
        func_801d10a4();

        {
            f32 threshold = (f32)pouchGetMaxHp() / 5.0f;
            if (((f32)pouchGetHp() <= threshold || (pouchGetMaxHp() >= 25 && pouchGetHp() <= 5)) &&
                pouchGetHp() > 0 && !evtGetValue(NULL, (s32)0xf8405d24)) {
                if (!(*(u32 *)(mp + 4) & 0x1000000U)) {
                    if (!(*(u32 *)(mp + 0xc) & 1U)) {
                        u8 *m = (u8 *)&lbl_80510458;
                        if (*(s8 *)(m + 0x35) == 0 && *(s8 *)(m + 0x34) == 0 &&
                            *(u16 *)(mp + 0x2c) != 0x21 && *(u16 *)(mp + 0x2c) != 0x20 && *(u16 *)(mp + 0x2c) != 0x1f) {
                            *(s32 *)(mp + 0x1568) = msgWindow_Entry(msgSearch(lbl_803339a4 + 0x46), 0, 0);
                            *(u32 *)(mp + 4) |= 0x1000000U;
                            spmarioSystemLevel(2);
                            *(u32 *)mp |= 8U;
                            *(s8 *)(mp + 0x35) += 1;
                            *(u32 *)m |= 2U;
                            *(s8 *)(m + 0x34) += 1;
                        }
                    }
                } else if (!windowCheckID(*(s32 *)(mp + 0x1568))) {
                    evtSetValue(NULL, (s32)0xf8405d24, 1);
                    *(u32 *)(mp + 4) &= ~0x1000000U;
                    spmarioSystemLevel(0);
                    {
                        u8 *m = (u8 *)&lbl_80510458;
                        (*(u8 *)(m + 0x34))--;
                        if ((s8)*(u8 *)(m + 0x34) == 0) {
                            *(u32 *)m &= ~2U;
                        }
                    }
                    {
                        u8 *m = (u8 *)&lbl_80510458;
                        (*(u8 *)(m + 0x35))--;
                        if ((s8)*(u8 *)(m + 0x35) == 0) {
                            *(u32 *)m &= ~8U;
                        }
                    }
                }
            }
        }

        if (*(u32 *)mp & 2U) {
            if (*(u16 *)(mp + 0x2c) == 0x4c) {
                marioChgMot(0);
            }
            *(f32 *)(mp + 0x164) = 1.0f;
            func_80114fa4();
            goto post_update;
        }

        func_80150c1c();
        func_801510a4(mp + 0x16c, mp + 0x168);
        func_80129dfc();
        func_80152334();
        func_80152218();
        func_801311bc();
        marioHandleSqaush();
        func_80131ee8();
        func_8013d10c();
        func_8013d938();

        if (*(u32 *)(mp + 4) & 0x40000000U) {
            void *hit = !camCheck3d(*(s32 *)((u8 *)&lbl_80510458 + 0x120)) ? *(void **)(mp + 0x1f8) : *(void **)(mp + 0x1c0);
            if (hit == NULL || !(hitGetAttr(hit) & 0x400U)) {
                *(u32 *)(mp + 4) &= ~0x40000000U;
            }
        }

        if (*(void **)(mp + 0x3a4) != NULL && *(s32 *)(mp + 0x3a8) == 1) {
            u8 *npc = *(u8 **)(mp + 0x3a4);
            if (!(*(u32 *)(npc + 8) & 1U)) {
                *(s32 *)(mp + 0x3ac) = 0;
                *(void **)(mp + 0x3a4) = NULL;
            } else if (!func_801c85e4(mp)) {
                npcDropFromCatch(*(s32 *)(mp + 0x18));
                *(s32 *)(mp + 0x3ac) = 0;
                marioTakeDamage(NULL, 0, 1);
            }
        }

        marioMotion();
        func_8012a168();
        func_8014a2bc();
        func_8012f3c0();

        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(f32 *)(m + 0x48) > 0.0f) {
                *(f32 *)(m + 0x48) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x48) <= 0.0f) {
                    *(f32 *)(m + 0x48) = 0.0f;
                    *(u32 *)(m + 8) &= ~0x300000U;
                }
            }
        }
        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(f32 *)(m + 0x3e8) > 0.0f) {
                *(f32 *)(m + 0x3e8) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x3e8) <= 0.0f) {
                    f32 c, s;
                    Vec3 ep;
                    *(f32 *)(m + 0x3e8) = 0.0f;
                    func_8012244c(0);
                    sincosf(*(f32 *)(m + 0x170), &s, &c);
                    ep.x = 3.5f * s + *(f32 *)(m + 0x5c);
                    ep.z = 3.5f * c + *(f32 *)(m + 0x64);
                    ep.y = *(f32 *)(m + 0x60) + func_801318bc();
                    func_800ceb80(0, ep.x, ep.y, ep.z);
                    spsndSFXOn_3D(lbl_803339a4 + 0x4f, (Vec3 *)(m + 0x5c));
                }
            }
        }
        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(u32 *)(m + 4) & 0x80000000U) {
                *(f32 *)(m + 0x1350) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x1350) <= 0.0f) {
                    *(f32 *)(m + 0x1350) = 0.0f;
                    *(u32 *)(m + 4) &= ~0x80000000U;
                }
            }
        }
        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(f32 *)(m + 0x1478) > 0.0f) {
                *(f32 *)(m + 0x1478) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x1478) <= 0.0f) {
                    *(f32 *)(m + 0x1478) = 0.0f;
                }
            }
        }
        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(f32 *)(m + 0x148c) > 0.0f) {
                *(f32 *)(m + 0x148c) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x148c) <= 0.0f) {
                    *(f32 *)(m + 0x148c) = 0.0f;
                }
                if (*(void **)(m + 0x1c4) != NULL) {
                    *(f32 *)(m + 0x148c) = 0.0f;
                }
            }
        }
        {
            u8 *m = (u8 *)&lbl_80510458;
            if (*(f32 *)(m + 0x1490) > 0.0f) {
                *(f32 *)(m + 0x1490) -= lbl_805ae8e8;
                if (*(f32 *)(m + 0x1490) <= 0.0f) {
                    *(f32 *)(m + 0x1490) = 0.0f;
                }
            }
        }

        {
            u8 *ride = *(u8 **)(mp + 0x3b0);
            *(u8 **)(mp + 0x3c0) = ride;
            if (ride != NULL) {
                s32 a = func_801522c8();
                u8 *newRide = (u8 *)func_801c3bc4(mp, func_80146e00(), a);
                if (newRide == NULL && !func_801522c8()) {
                    marioClearRide_m();
                } else {
                    Vec3 diff, outPos;
                    f32 w;
                    PSVECSubtract((Vec3 *)(ride + 8), (Vec3 *)(mp + 0x3b4), &diff);
                    *(f32 *)(mp + 0x134) = diff.x;
                    *(f32 *)(mp + 0x13c) = diff.z;
                    w = func_801317a0();
                    if (distABf(*(f32 *)(mp + 0x134), *(f32 *)(mp + 0x13c), 0.0f, 0.0f) >= w) {
                        *(f32 *)(mp + 0x13c) = 0.0f;
                        *(f32 *)(mp + 0x134) = 0.0f;
                    }
                    func_801c498c(camCheck3d(*(s32 *)((u8 *)&lbl_80510458 + 0x120)), mp, (Vec3 *)(mp + 0x5c), ride, &outPos);
                    *(f32 *)(mp + 0x60) = outPos.y;
                    *(Vec3 *)(mp + 0x3b4) = *(Vec3 *)(ride + 8);
                    if (newRide != NULL) {
                        *(u8 **)(mp + 0x3b0) = newRide;
                        *(Vec3 *)(mp + 0x3b4) = *(Vec3 *)(newRide + 8);
                        if (func_801522ec()) {
                            *(u32 *)(mp + 0xc) |= 0x20000000U;
                        }
                    } else {
                        marioClearRide_m();
                    }
                }
            }
        }

        func_80131700();

        if (*(f32 *)(mp + 0x14b4) > 0.0f) {
            *(f32 *)(mp + 0x14b4) -= lbl_805ae8e8;
            if (*(f32 *)(mp + 0x14b4) < 0.0f) {
                *(f32 *)(mp + 0x14b4) = 0.0f;
                *(u16 *)(mp + 0x1498) |= 0x200U;
                switch (*(u16 *)(mp + 0x2c)) {
                    case 9:
                        marioChgPose(lbl_803339a4 + 0x62);
                        break;
                    case 0xa:
                        marioChgPose(lbl_803339a4 + 0x67);
                        break;
                    case 0x4a:
                        func_801763d0();
                        break;
                }
            }
            marioUpdateScreenPos_m();
            func_80133478();
            marioUpdateCatch();
            func_80130b30();
            func_80154ce8();
            func_80114fa4();
            marioPreDisp();
            func_801501c4();
            func_801280f8();
            func_80125854();
            goto end_seq;
        }

        {
            u16 mot = *(u16 *)(mp + 0x2c);
            if (mot == 0x1d) {
                marioUpdateScreenPos_m();
                func_80133478();
                func_80130b30();
                func_80154ce8();
                marioPreDisp();
                func_80152454();
                func_801280f8();
                func_80125854();
                goto end_seq;
            }
            if (mot == 0x14 || mot == 0x15 || mot == 0x16 || mot == 0x19 || mot == 0x18 || mot == 0x1e) {
                marioUpdateScreenPos_m();
                func_80133478();
                marioUpdateCatch();
                func_80130b30();
                func_80154ce8();
                func_80114fa4();
                func_80152454();
                marioPreDisp();
                func_801501c4();
                func_801280f8();
                *(void **)(mp + 0x1d4) = NULL;
                *(void **)(mp + 0x1c0) = NULL;
                *(void **)(mp + 0x1bc) = NULL;
                *(void **)(mp + 0x1cc) = NULL;
                *(void **)(mp + 0x1d0) = NULL;
                func_80125854();
                goto end_seq;
            }
            if (mot == 0x11) {
                func_80125998();
                marioUpdateScreenPos_m();
                *(void **)(mp + 0x1d8) = func_80133478();
                func_801360b8();
                func_8013c084(0);
                marioUpdateCatch();
                func_80130b30();
                func_80154ce8();
                func_80114fa4();
                marioUpdateRespawnPos();
                marioPreDisp();
                func_80152454();
                func_801501c4();
                func_801280f8();
                func_80125854();
                goto end_seq;
            }
            if (mot == 6) {
                marioUpdateCatch();
                func_80130b30();
                func_80154ce8();
                func_801501c4();
                func_80152454();
                marioPreDisp();
                func_8014209c();
                func_801280f8();
                func_80125854();
                goto end_seq;
            }
            if (mot == 0x4a) {
                func_80125998();
                func_8013672c();
                if (*(u32 *)mp & 0x20000U) {
                    marioFall();
                    func_80133a34();
                } else {
                    func_801335bc();
                }
                func_8013c084(0);
                marioUpdateCatch();
                func_80130b30();
                func_80154ce8();
                func_80114fa4();
                func_801501c4();
                func_80152454();
                marioPreDisp();
                func_801280f8();
                func_80125854();
                goto end_seq;
            }
        }

        if (*(u32 *)(mp + 4) & 0x400000U) {
            func_80126034();
            func_80114fa4();
            marioUpdateScreenPos_m();
            marioUpdateCatch();
            func_80130b30();
            func_80154ce8();
            func_801501c4();
            func_80150ad4();
            func_80152454();
            marioPreDisp();
            func_801280f8();
            func_80125854();
            goto end_seq;
        }

        if (*(u32 *)mp & 0x40000U) {
            func_80125998();
            marioUpdateScreenPos_m();
            func_8013672c();
            func_8013c084(0);
            if (*(f32 *)(mp + 0x50) > 100.0f) {
                marioChgMot(0xa);
                marioSetFallPara();
            }
        } else if (*(u32 *)mp & 0x10000U) {
            marioJump();
            func_80125998();
            marioUpdateScreenPos_m();
            if (*(f32 *)(mp + 0x50) > 5.0f || *(u16 *)(mp + 0x2c) == 0x45) {
                func_80133a34();
            }
            func_8013c084(0);
        } else if (*(u32 *)mp & 0x20000U) {
            func_80125998();
            marioUpdateScreenPos_m();
            if (*(u16 *)(mp + 0x2c) == 0xe) {
                f32 targetY = func_8013672c();
                if (*(void **)(mp + 0x1d4) != NULL) {
                    Vec3 delta;
                    f32 d = targetY - PSVECDotProduct((Vec3 *)(mp + 0x1370), (Vec3 *)(mp + 0x5c));
                    PSVECScale((Vec3 *)(mp + 0x1370), &delta, d);
                    PSVECAdd((Vec3 *)(mp + 0x5c), &delta, (Vec3 *)(mp + 0x5c));
                }
            } else {
                func_8013672c();
            }
            marioFall();
            if (*(u16 *)(mp + 0x2c) != 0xe && *(u16 *)(mp + 0x2c) != 0xf) {
                if (*(f32 *)(mp + 0x50) > 5.0f) {
                    func_80133a34();
                }
            } else {
                func_80133a34();
            }
            func_8013c084(0);
            func_80146e24();
        } else {
            func_80125998();
            marioUpdateScreenPos_m();
            func_8013672c();
            func_801335bc();
            func_8013c084(0);
        }

        if ((*(u32 *)mp & 0x40000000U) && *(f32 *)(mp + 0x48) > 0.0f) {
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                s32 idx = irand(1000) % func_8013262c();
                Vec3 p;
                f32 w, h, py;
                func_801326c8(idx, &p);
                w = func_8013294c(idx);
                h = func_80132b48(idx);
                py = (p.y - 0.5f * h) + frand(h);
                func_800ab688(0, (p.x - 0.5f * w) + frand(w), py, p.z, 1.0f);
            } else {
                f32 py = *(f32 *)(mp + 0x60) + frand(1.3f * *(f32 *)(mp + 0x198));
                f32 px = (*(f32 *)(mp + 0x5c) + frand(1.5f * *(f32 *)(mp + 0x194))) - 0.5f * (1.5f * *(f32 *)(mp + 0x194));
                func_800ab688(0, px, py, *(f32 *)(mp + 0x64), 1.0f);
            }
        }

        if (*(u32 *)mp & 0x80000000U) {
            const char *name = lbl_803339a4 + 0x6c;
            if (effNameToPtr(name) == NULL) {
                if (0.0f == *(f32 *)(mp + 0x1494) || *(f32 *)(mp + 0x1494) > 120.0f) {
                    void *eff = func_8009738c(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 1.0f);
                    func_800974e4(eff);
                    effSetName(eff, name);
                    *(f32 *)(mp + 0x1494) = 0.0f;
                }
                *(f32 *)(mp + 0x1494) = *(f32 *)(mp + 0x1494) + lbl_805ae8e8;
            }
        } else {
            *(f32 *)(mp + 0x1494) = 0.0f;
        }

        marioUpdateRespawnPos();

        {
            u16 mot = *(u16 *)(mp + 0x2c);
            if (mot != 0x14 && mot != 0x15 && mot != 0x16 && mot != 0x19) {
                switch (marioCheckFireBlock_m(mp)) {
                    case 0:
                        if (hitGetAttr(*(void **)(mp + 0x1c4)) & 0x04000000U) {
                            *(u32 *)(mp + 4) |= 0x800U;
                        } else if (hitGetAttr(*(void **)(mp + 0x1c4)) & 0x80000000U) {
                            if (strcmp(mobjGetModelName(*(void **)(*(u8 **)(mp + 0x1c4) + 0x100)), lbl_803339a4 + 0x78) == 0) {
                                *(u32 *)(mp + 4) &= ~0x800U;
                            }
                        }
                        break;
                    case 1:
                        *(u32 *)(mp + 4) &= ~0x800U;
                        break;
                    case 2:
                        *(u32 *)(mp + 4) &= ~0x800U;
                        marioChgMot(0x19);
                        break;
                }
            }
        }

post_update:
        marioUpdateCatch();
        func_80130b30();
        func_80154ce8();
        func_80150ad4();
        func_801501c4();
        marioPreDisp();
        func_80152454();
        func_8014209c();
        func_801280f8();
        func_80125854();
    }

end_seq:
    if (seqGetSeq() == 2 && func_80161b78()) {
        seqSetSeq(4, 0, 0);
    }
    func_8013e1f8();
    func_80121e58();
    guideMain();
    fairyMain();
    func_80153188();
}

}
