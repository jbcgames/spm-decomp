#include <common.h>

extern "C" {

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef f32 Mtx34[3][4];
typedef f32 Mtx44[4][4];

typedef struct CamEntryExact {
    /* 0x000 */ u32 f000;
    /* 0x004 */ s32 f004;
    /* 0x008 */ u16 f008;
    /* 0x00A */ u16 f00a;
    /* 0x010 */ s64 f010;
    /* 0x018 */ u16 f018[4];
    /* 0x020 */ f32 viewport[6];
    /* 0x038 */ f32 projection[7];
    /* 0x054 */ Mtx34 f054;
    /* 0x084 */ f32 f084;
    /* 0x088 */ f32 f088;
    /* 0x08C */ f32 f08c;
    /* 0x090 */ f32 f090;
    /* 0x094 */ Mtx44 f094;
    /* 0x0D8 */ s64 f0d8;
    /* 0x0E0 */ u32 f0e0;
    /* 0x0E4 */ u32 f0e4;
    /* 0x0E8 */ f32 f0e8;
    /* 0x0EC */ f32 f0ec;
    /* 0x0F0 */ f32 f0f0;
    /* 0x0F4 */ f32 f0f4;
    /* 0x0F8 */ f32 f0f8;
    /* 0x0FC */ f32 f0fc;
    /* 0x100 */ u32 f100[2];
    /* 0x108 */ u32 f108;
    /* 0x10C */ f32 f10c;
    /* 0x110 */ u32 f110;
    /* 0x114 */ u32 f114;
    /* 0x118 */ f32 f118;
    /* 0x11C */ f32 f11c;
    /* 0x120 */ f32 f120;
    /* 0x124 */ f32 f124;
    /* 0x128 */ f32 f128;
    /* 0x12C */ f32 f12c;
    /* 0x130 */ f32 f130;
    /* 0x134 */ u32 f134[8];
    /* 0x154 */ u32 f154;
    /* 0x158 */ s32 projectionType;
    /* 0x15C */ Vec3 f15c;
    /* 0x168 */ Vec3 f168;
    /* 0x174 */ Vec3 f174;
    /* 0x180 */ f32 targetAngle;
    /* 0x184 */ f32 f184;
    /* 0x188 */ f32 f188;
    /* 0x18C */ f32 f18c;
    /* 0x190 */ f32 f190;
    /* 0x194 */ f32 f194;
    /* 0x198 */ u32 f198;
    /* 0x19C */ Vec3 f19c;
    /* 0x1A8 */ Vec3 f1a8;
    /* 0x1B4 */ Vec3 f1b4;
    /* 0x1C0 */ f32 f1c0;
    /* 0x1C4 */ f32 f1c4;
    /* 0x1C8 */ f32 f1c8;
    /* 0x1CC */ f32 f1cc;
    /* 0x1D0 */ u32 f1d0;
    /* 0x1D4 */ Vec3 f1d4;
    /* 0x1E0 */ Vec3 f1e0;
    /* 0x1EC */ Vec3 f1ec;
    /* 0x1F8 */ f32 f1f8;
    /* 0x1FC */ f32 f1fc;
    /* 0x200 */ f32 f200;
    /* 0x204 */ f32 f204;
    /* 0x208 */ u32 f208;
    /* 0x20C */ Vec3 f20c;
    /* 0x218 */ Vec3 f218;
    /* 0x224 */ Vec3 f224;
    /* 0x230 */ Vec3 f230;
    /* 0x240 */ s64 f240;
    /* 0x248 */ u32 f248;
    /* 0x24C */ u32 f24c;
    /* 0x250 */ u32 f250;
    /* 0x254 */ u32 f254;
    /* 0x258 */ u32 f258;
    /* 0x25C */ u32 f25c;
    /* 0x260 */ Mtx34 f260;
    /* 0x290 */ s64 f290;
    /* 0x298 */ u32 f298;
    /* 0x29C */ f32 f29c;
    /* 0x2A0 */ f32 f2a0;
    /* 0x2A4 */ f32 f2a4;
    /* 0x2A8 */ u32 f2a8;
    /* 0x2B0 */ s64 f2b0;
    /* 0x2B8 */ u32 f2b8;
    /* 0x2BC */ u32 f2bc;
    /* 0x2C0 */ u32 f2c0;
    /* 0x2C4 */ f32 f2c4;
    /* 0x2C8 */ f32 f2c8;
    /* 0x2CC */ Vec3 f2cc;
    /* 0x2D8 */ f32 f2d8;
    /* 0x2DC */ f32 f2dc;
    /* 0x2E0 */ f32 f2e0;
    /* 0x2E4 */ f32 f2e4;
    /* 0x2E8 */ u32 f2e8;
} CamEntryExact;
SIZE_ASSERT(CamEntryExact, 0x2f0)

typedef struct MapWorkMin {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u16 flags;
} MapWorkMin;

typedef struct ZunbabaPart {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 poseId;
    /* 0x10 */ u8 unk_10[0x64];
    /* 0x74 */ Mtx34 mtx;
} ZunbabaPart;

typedef struct ZunbabaGlobal {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ ZunbabaPart * headPart;
    /* 0x0C */ s32 unk_0c;
} ZunbabaGlobal;

typedef struct AnimPoseMtxHolder {
    /* 0x00 */ Mtx34 * mtx;
} AnimPoseMtxHolder;

typedef struct AnimPoseMin {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u8 unk_004[0x178];
    /* 0x17C */ AnimPoseMtxHolder * mtxHolder;
} AnimPoseMin;

typedef struct SpmGlobalsMin {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u32 unk_14;
} SpmGlobalsMin;

extern ZunbabaGlobal * lbl_805ae9f0;
extern SpmGlobalsMin * gp;

MapWorkMin * mapGetWork(void);
void GXGetProjectionv(f32 * p);
void GXGetViewportv(f32 * vp);
void GXSetProjection(Mtx44 mtx, s32 type);
void GXSetProjectionv(const f32 * p);
void GXSetViewport(f32 xOrig, f32 yOrig, f32 wd, f32 ht, f32 nearZ, f32 farZ);
CamEntryExact * camGetCurPtr(void);
CamEntryExact * camGetPtr(s32 id);
void animPoseDrawMtx(s32 poseId, Mtx34 mtx, s32 xluMode, f32 rotY, f32 scale);
void animPoseSetFlagF0Off(s32 poseId, u32 flag);
s32 animPoseGetGroupIdx(s32 poseId, const char * name);
AnimPoseMin * animPoseGetAnimPosePtr(s32 poseId);
void animPoseWorldMatrixEvalOn(s32 poseId);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
s32 func_8005fc64(const char * name, const char * anim);
void func_8005f82c(s32 handle, Mtx34 mtx, f32 frame);

void func_801ddc38(s32 camId, ZunbabaPart * part);
void func_801df0cc(s32 camId, ZunbabaPart * part);

void func_801ddc38(s32 camId, ZunbabaPart * part) {
    MapWorkMin * mw = mapGetWork();
    s32 savedFlag = mw->flags & 1;
    f32 savedProj[7];
    f32 savedVp[6];
    CamEntryExact savedCam;

    GXGetProjectionv(savedProj);
    GXGetViewportv(savedVp);
    savedCam = *camGetCurPtr();

    if (camGetPtr(camId)->projectionType == 1 && lbl_805ae9f0->unk_0c == 3) {
        CamEntryExact * c10 = camGetPtr(10);
        GXSetProjection(c10->f094, c10->projectionType);
        *camGetCurPtr() = *c10;
        mw->flags &= ~1;
    }

    animPoseDrawMtx(part->poseId, part->mtx, 1, 0.0f, 10.0f);
    animPoseDrawMtx(part->poseId, part->mtx, 2, 0.0f, 10.0f);

    GXSetProjectionv(savedProj);
    GXSetViewport(savedVp[0], savedVp[1], savedVp[2], savedVp[3], savedVp[4], savedVp[5]);
    *camGetCurPtr() = savedCam;
    mw->flags |= (u16)savedFlag;
}

#define ZUNBABA_STR_POOL \
    "012345678901234567890123456789012345678901234567890123456789" \
    "\0antena_light" \
    "\0" "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "0123456789012345" \
    "\0zunbaba_weak_p\0A"

void func_801df0cc(s32 camId, ZunbabaPart * part) {
    MapWorkMin * mw = mapGetWork();
    s32 savedFlag = mw->flags & 1;
    f32 savedProj[7];
    f32 savedVp[6];
    CamEntryExact savedCam;

    GXGetProjectionv(savedProj);
    GXGetViewportv(savedVp);
    savedCam = *camGetCurPtr();

    if (camGetPtr(camId)->projectionType == 1 && lbl_805ae9f0->unk_0c == 3) {
        CamEntryExact * c10 = camGetPtr(10);
        GXSetProjection(c10->f094, c10->projectionType);
        *camGetCurPtr() = *c10;
        mw->flags &= ~1;
    }

    animPoseDrawMtx(part->poseId, part->mtx, 3, 0.0f, 10.0f);
    animPoseSetFlagF0Off(part->poseId, 0x2000);

    if (lbl_805ae9f0->headPart == part) {
        s32 grpIdx = animPoseGetGroupIdx(part->poseId, ZUNBABA_STR_POOL + 0x3d);
        if (grpIdx >= 0) {
            AnimPoseMin * pose = animPoseGetAnimPosePtr(part->poseId);
            if (pose->flags & 0x80) {
                Mtx34 m2;
                Mtx34 m1;
                PSMTXTrans(m1, -12.0f, 24.0f, 0.0f);
                PSMTXConcat(pose->mtxHolder->mtx[grpIdx], m1, m2);
                m2[0][0] = 1.0f;
                m2[0][1] = 0.0f;
                m2[0][2] = 0.0f;
                m2[1][0] = 0.0f;
                m2[1][1] = 1.0f;
                m2[1][2] = 0.0f;
                m2[2][0] = 0.0f;
                m2[2][1] = 0.0f;
                m2[2][2] = 1.0f;
                PSMTXRotRad(m1, 'y', 0.017453292f * -camGetPtr(camId)->targetAngle);
                PSMTXConcat(m2, m1, m2);
                func_8005f82c(func_8005fc64(ZUNBABA_STR_POOL + 0x123, ZUNBABA_STR_POOL + 0x132),
                              m2, (f32)gp->unk_14);
            } else {
                animPoseWorldMatrixEvalOn(part->poseId);
            }
        }
    }

    GXSetProjectionv(savedProj);
    GXSetViewport(savedVp[0], savedVp[1], savedVp[2], savedVp[3], savedVp[4], savedVp[5]);
    *camGetCurPtr() = savedCam;
    mw->flags |= (u16)savedFlag;
}

}
