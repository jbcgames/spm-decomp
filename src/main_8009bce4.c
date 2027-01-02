#include <common.h>

typedef struct {
    u8 r, g, b, a;
} GXColor;

typedef f32 Mtx[3][4];

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0xf0];
    f32 top;       // 0xf0
    f32 bottom;    // 0xf4
    f32 left;      // 0xf8
    f32 right;     // 0xfc
    u8 pad100[0x58];
    s32 projType;  // 0x158
    u8 pad15c[0x24];
    f32 unk180;    // 0x180
    u8 pad184[0x4];
    f32 fovy;      // 0x188
} CamWork;

typedef struct {
    s32 active;
    f32 val;
    f32 x;
    f32 y;
    u8 pad10[0x8];
} Sub18; // size 0x18

typedef struct {
    s32 active;
    f32 val;
    f32 scale;
    f32 rotZ;
    s32 idx;
} Sub14; // size 0x14

typedef struct {
    s32 active;
    f32 val;
    f32 x;
    f32 y;
    u8 pad10[0x10];
} Sub20; // size 0x20

typedef struct {
    u8 pad0[0x4];        // 0x000
    f32 scale;           // 0x004
    u8 pad8[0x4];        // 0x008
    Vec pos;             // 0x00c
    u8 pad18[0x8];       // 0x018
    s32 pose20;          // 0x020
    u8 pad24[0xc];       // 0x024
    Sub18 c[8];          // 0x030..0x0f0
    s32 poseF0;          // 0x0f0
    u8 padF4[0xc];       // 0x0f4
    Sub18 a[6];          // 0x100..0x190
    s32 pose190;         // 0x190
    u8 pad194[0x4];      // 0x194
    s32 unk198;          // 0x198
    f32 unk19c;          // 0x19c
    s32 pose1A0[7];      // 0x1a0..0x1bc
    Sub14 b[2];          // 0x1bc..0x1e4
    s32 pose1E4;         // 0x1e4
    u8 pad1E8[0xc];      // 0x1e8
    Sub20 d[8];          // 0x1f4..0x2f4
    s32 pose2F4;         // 0x2f4
    u8 pad2F8[0x10];     // 0x2f8
    Sub20 e[16];         // 0x308..0x508 -> wait: 0x308 + 16*0x20 = 0x508! Wait: col505 is at 0x505!
} EffWork8009bce4Raw;

typedef struct {
    u8 pad0[0x4];        // 0x000
    f32 scale;           // 0x004
    u8 pad8[0x4];        // 0x008
    Vec pos;             // 0x00c
    u8 pad18[0x8];       // 0x018
    s32 pose20;          // 0x020
    u8 pad24[0xc];       // 0x024
    Sub18 c[8];          // 0x030..0x0f0
    s32 poseF0;          // 0x0f0
    u8 padF4[0xc];       // 0x0f4
    Sub18 a[6];          // 0x100..0x190
    s32 pose190;         // 0x190
    u8 pad194[0x4];      // 0x194
    s32 unk198;          // 0x198
    f32 unk19c;          // 0x19c
    s32 pose1A0[7];      // 0x1a0..0x1bc
    Sub14 b[2];          // 0x1bc..0x1e4
    s32 pose1E4;         // 0x1e4
    u8 pad1E8[0xc];      // 0x1e8
    Sub20 d[8];          // 0x1f4..0x2f4
    s32 pose2F4;         // 0x2f4
    u8 pad2F8[0x10];     // 0x2f8
    Sub20 e[16];         // 0x308..0x508
} EffWork8009bce4;

typedef struct {
    u8 pad0[0xc];
    EffWork8009bce4 *wp;
} EffEntry8009bce4;

#ifdef __cplusplus
extern "C" {
#endif
CamWork *camGetPtr(s32 id);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void func_8005f82c(s32 id, Mtx mtx, f32 frame);
void gxsubInit_Cam(CamWork *cam);
void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
void GXSetChanMatColor(s32 chan, GXColor mat_color);
double tan(double x);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXBegin(u8 type, s32 vtxfmt, u16 nverts);
void func_8009bce4(s32 camId, EffEntry8009bce4 *entry);
#ifdef __cplusplus
}
#endif

#define GX_FIFO_F32 (*(volatile f32 *)0xCC008000)

static inline void gxPos3f32(f32 x, f32 y, f32 z) {
    GX_FIFO_F32 = x;
    GX_FIFO_F32 = y;
    GX_FIFO_F32 = z;
}

void func_8009bce4(s32 camId, EffEntry8009bce4 *entry) {
    EffWork8009bce4 *wp = entry->wp;
    Mtx mtxTrans;
    Mtx mtxTmp;
    Mtx mtxTmp2;
    Mtx mtxScaled;
    Mtx mtxRotY;
    s32 i;

    PSMTXRotRad(mtxRotY, 'y', 0.017453292f * -camGetPtr(camId)->unk180);
    PSMTXTrans(mtxTrans, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXConcat(mtxTrans, mtxRotY, mtxTrans);
    PSMTXScale(mtxTmp, wp->scale, wp->scale, 1.0f);
    PSMTXConcat(mtxTrans, mtxTmp, mtxScaled);

    if (wp->scale != 0.0f) {
        for (i = 0; i < 6; i++) {
            if (wp->a[i].active != 0 && wp->a[i].val > 0.0f) {
                PSMTXTrans(mtxTmp, wp->a[i].x, wp->a[i].y, -10.0f);
                PSMTXConcat(mtxScaled, mtxTmp, mtxTmp);
                func_8005f82c(wp->poseF0, mtxTmp, wp->a[i].val - 1.0f);
            }
        }
    }

    for (i = 0; i < 2; i++) {
        if (wp->b[i].active != 0) {
            PSMTXTrans(mtxTmp, 0.0f, 0.0f, -10.0f);
            PSMTXConcat(mtxTrans, mtxTmp, mtxTmp2);
            PSMTXScale(mtxTmp, wp->b[i].scale, wp->b[i].scale, 1.0f);
            PSMTXConcat(mtxTmp2, mtxTmp, mtxTmp2);
            PSMTXRotRad(mtxTmp, 'z', 0.017453292f * wp->b[i].rotZ);
            PSMTXConcat(mtxTmp2, mtxTmp, mtxTmp2);
            func_8005f82c(wp->pose1A0[wp->b[i].idx], mtxTmp2, wp->b[i].val - 1.0f);
        }
    }

    if (wp->scale != 0.0f && wp->unk198 != 0) {
        PSMTXTrans(mtxTmp, 0.0f, 0.0f, -10.0f);
        PSMTXConcat(mtxScaled, mtxTmp, mtxTmp);
        func_8005f82c(wp->pose190, mtxTmp, wp->unk19c - 1.0f);
    }

    if (wp->scale != 0.0f) {
        for (i = 0; i < 8; i++) {
            if (wp->c[i].active != 0 && wp->c[i].val > 0.0f) {
                PSMTXTrans(mtxTmp, wp->c[i].x, wp->c[i].y, 0.1f * (f32)i + 10.0f);
                PSMTXConcat(mtxScaled, mtxTmp, mtxTmp);
                func_8005f82c(wp->pose20, mtxTmp, wp->c[i].val - 1.0f);
            }
        }
    }

    if (wp->scale != 0.0f) {
        for (i = 0; i < 8; i++) {
            if (wp->d[i].active != 0 && wp->d[i].val > 0.0f) {
                PSMTXTrans(mtxTmp, wp->d[i].x, wp->d[i].y, 10.0f);
                PSMTXConcat(mtxScaled, mtxTmp, mtxTmp);
                func_8005f82c(wp->pose1E4, mtxTmp, wp->d[i].val - 1.0f);
            }
        }
    }

    if (wp->scale != 0.0f) {
        CamWork *cam = camGetPtr(camId);
        u8 *raw = (u8 *)wp;
        GXColor col;
        f32 w = 608.0f;
        f32 h = 480.0f;
        col.r = raw[0x505];
        col.g = raw[0x506];
        col.b = raw[0x507];
        col.a = raw[0x508];

        gxsubInit_Cam(cam);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
        GXSetChanMatColor(4, col);

        if (cam->projType == 0) {
            PSMTXTrans(mtxTmp, 0.0f, 0.0f, (-h / 2.0f) / (f32)tan(0.017453292f * (cam->fovy / 2.0f)));
        } else {
            PSMTXTrans(mtxTmp, 0.0f, 0.0f, -100.0f);
            PSMTXScale(mtxTmp2, (cam->right - cam->left) / w, (cam->top - cam->bottom) / h, 1.0f);
            PSMTXConcat(mtxTmp, mtxTmp2, mtxTmp);
        }

        GXLoadPosMtxImm(mtxTmp, 0);
        GXSetCurrentMtx(0);
        GXBegin(0x80, 0, 4);
        gxPos3f32(-w / 2.0f, -h / 2.0f, 0.0f);
        gxPos3f32(w / 2.0f, -h / 2.0f, 0.0f);
        gxPos3f32(w / 2.0f, h / 2.0f, 0.0f);
        gxPos3f32(-w / 2.0f, h / 2.0f, 0.0f);
    }

    if (wp->scale != 0.0f) {
        for (i = 0; i < 16; i++) {
            if (wp->e[i].active != 0 && wp->e[i].val > 0.0f) {
                PSMTXTrans(mtxTmp, wp->e[i].x, wp->e[i].y, 10.0f);
                PSMTXConcat(mtxTrans, mtxTmp, mtxTmp);
                func_8005f82c(wp->pose2F4, mtxTmp, wp->e[i].val - 1.0f);
            }
        }
    }
}
