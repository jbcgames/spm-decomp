#include <common.h>
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];
typedef f32 Mtx44[4][4];

extern "C" {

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
    /* 0x158 */ u32 f158;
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

typedef struct Eff800b7870Work {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 handle;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ Vec3 unk_24;
} Eff800b7870Work;

typedef struct EffEntryMin {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ Eff800b7870Work * work;
} EffEntryMin;

void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
CamEntryExact * camGetPtr(s32 camId);
void GXGetViewportv(f32 * vp);
void GXGetProjectionv(f32 * p);
void GXSetViewport(f32 xOrig, f32 yOrig, f32 wd, f32 ht, f32 nearZ, f32 farZ);
void GXSetProjectionv(const f32 * p);
void getScreenPoint(Vec3 * pos, Vec3 * out);
void func_8005fbe4(s32 arg0);
void func_8005fc3c(s32 arg0);
void func_8005f82c(s32 handle, Mtx34 mtx, f32 frame);

void func_800b7870(s32 cameraId, EffEntryMin * entry);

void func_800b7870(s32 cameraId, EffEntryMin * entry) {
    Mtx34 transMtx;
    Mtx34 rotMtx;
    f32 savedVp[6];
    f32 savedProj[7];
    Vec3 screenPt;
    Eff800b7870Work * work = entry->work;
    CamEntryExact * cam2d = camGetPtr(11);

    CamEntryExact savedCam = *camGetPtr(cameraId);

    if (work->unk_10 == 3) {
        PSMTXRotRad(rotMtx, 'y', 0.017453292f * -camGetPtr(cameraId)->targetAngle);
        PSMTXTrans(transMtx, work->pos.x, work->pos.y, work->pos.z);
        PSMTXConcat(transMtx, rotMtx, transMtx);
        func_8005fbe4(1);
        func_8005fc3c(6);
        func_8005f82c(work->handle, transMtx, (f32)(work->unk_14 - 1));
        func_8005fbe4(0);
    } else {
        GXGetViewportv(savedVp);
        GXGetProjectionv(savedProj);
        GXSetViewport(cam2d->viewport[0], cam2d->viewport[1], cam2d->viewport[2],
                      cam2d->viewport[3], cam2d->viewport[4], cam2d->viewport[5]);
        GXSetProjectionv(cam2d->projection);
        cam2d = camGetPtr(11);
        *camGetPtr(cameraId) = *cam2d;
        if (work->unk_20 != 0) {
            getScreenPoint(&work->unk_24, &screenPt);
            PSMTXTrans(transMtx, screenPt.x, screenPt.y, screenPt.z);
        } else {
            PSMTXTrans(transMtx, work->pos.x, work->pos.y, work->pos.z);
        }
        func_8005fbe4(1);
        func_8005fc3c(6);
        func_8005f82c(work->handle, transMtx, (f32)(work->unk_14 - 1));
        func_8005fbe4(0);
        *camGetPtr(cameraId) = savedCam;
        GXSetViewport(savedVp[0], savedVp[1], savedVp[2],
                      savedVp[3], savedVp[4], savedVp[5]);
        GXSetProjectionv(savedProj);
    }
}

}
