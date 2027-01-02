#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXRotRad
#undef PSMTXConcat

extern "C" {

typedef struct Rel57ddcGp {
    u8 pad_00[0x08];
    s32 language;
    u8 pad_0c[0xb8];
    s32 fc4;
} Rel57ddcGp;

typedef struct Rel57ddcEff {
    u16 flags;
    u8 pad_02[0x06];
    s32 f08;
    void * work;
    void * mainFunc;
    const char * name;
} Rel57ddcEff;

typedef struct Rel57ddcWork {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 scale;
    u8 pad_20[0x10];
    s32 poseId;
    u8 pad_34[0x30];
} Rel57ddcWork;

typedef struct Rel57ddcTbl {
    f32 v[7][8];
} Rel57ddcTbl;

extern Rel57ddcGp * gp;
extern const char * const * lbl_80e58cd0[];
extern const char lbl_80cf2eec[];
extern const f32 lbl_80cf30a8[];
extern const Rel57ddcTbl lbl_80cf2b28;
extern const GXColor lbl_80cf2c08;

s32 animGroupBaseAsync(const char * name, s32 param2, s32 param3);
u8 * animGetPtr(void);
Rel57ddcEff * effEntry(void);
void effDelete(Rel57ddcEff * eff);
void * __memAlloc(s32 heap, u32 size);
s32 animPoseEntry(const char * name, s32 param2);
void animPoseSetAnim(s32 id, const char * anim, s32 param3);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseSetGXFunc(s32 id, void (*func)(s32), s32 param3);
void animPoseRelease(s32 id);
u8 * animPoseGetAnimPosePtr(s32 id);
u8 * animPoseGetAnimDataPtr(s32 id);
void animPoseMain(s32 id);
void animPoseSetMaterialEvtColor(s32 id, GXColor col);
f32 animPoseGetLoopTimes(s32 id);
f32 dispCalcZ(const Vec3 * pos);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
u8 * camGetPtr(s32 camId);
void PSMTXRotRad(Mtx34 mtx, char axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 param3, f32 p4, f32 p5);

s32 func_80c9d6d8(s32 param);
void func_80c9d760(s32 param);
Rel57ddcEff * func_80c9d7e0(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_80c9d96c(Rel57ddcEff * eff);
void func_80c9db5c(s32 camId, Rel57ddcEff * eff);

s32 func_80c9d6d8(s32 param) {
    s32 i;
    s32 ok = 1;
    for (i = 0; i < 7; i++) {
        const char * name = lbl_80e58cd0[gp->language][i];
        if (name != NULL) {
            if (!animGroupBaseAsync(name, param, 0)) {
                ok = 0;
            }
        }
    }
    return ok;
}

void func_80c9d760(s32 param) {
    u8 * anim = animGetPtr();
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    *(s32 *)(anim + 0xe0) = param;
}

Rel57ddcEff * func_80c9d7e0(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    Rel57ddcEff * eff = effEntry();
    Rel57ddcWork * work;

    if (type >= 5) {
        type = 0;
    }

    eff->name = lbl_80cf2eec;
    eff->f08 = 1;
    work = (Rel57ddcWork *)__memAlloc(4, sizeof(Rel57ddcWork));
    eff->work = work;
    memset(work, 0, sizeof(Rel57ddcWork));
    eff->mainFunc = (void *)func_80c9d96c;
    eff->flags |= 2;

    work->type = type;
    work->x = x;
    work->y = y;
    work->z = z;
    work->f10 = lbl_80cf30a8[0];
    work->f14 = lbl_80cf30a8[0];
    work->f18 = lbl_80cf30a8[0];
    work->scale = scale;
    work->poseId = -1;

    work->poseId = animPoseEntry(lbl_80e58cd0[gp->language][type], gp->fc4 != 0);
    animPoseSetAnim(work->poseId, lbl_80cf2eec + 5, 1);
    animPoseSetFlagF0On(work->poseId, 0x60000000);
    animPoseSetGXFunc(work->poseId, func_80c9d760, 0);
    return eff;
}

void func_80c9d96c(Rel57ddcEff * eff) {
    Rel57ddcWork * work = (Rel57ddcWork *)eff->work;
    Vec3 pos;
    s32 type;

    pos.x = work->x;
    pos.y = work->y;
    pos.z = work->z;
    type = work->type;

    if (eff->flags & 4) {
        eff->flags &= ~4;
        if (work->poseId != -1) {
            animPoseRelease(work->poseId);
        }
        effDelete(eff);
        return;
    }

    if (work->poseId != -1) {
        u8 * pose = animPoseGetAnimPosePtr(work->poseId);
        u8 * data = animPoseGetAnimDataPtr(work->poseId);
        f32 total;
        Rel57ddcTbl tbl;
        f32 start;

        animPoseMain(work->poseId);
        total = *(f32 *)(*(u8 **)(data + 0x24) + 0x08);
        tbl = lbl_80cf2b28;
        start = tbl.v[type][gp->language];

        if (*(f32 *)(pose + 0x24) > start) {
            f32 alpha = lbl_80cf30a8[0] - (*(f32 *)(pose + 0x24) - start) / (total - start);
            if (alpha < lbl_80cf30a8[1]) {
                alpha = lbl_80cf30a8[1];
            }
            animPoseSetFlagF0On(work->poseId, 0x2000);
            {
                GXColor col = { 0xff, 0xff, 0xff, 0xff };
                col.a = (u8)(lbl_80cf30a8[2] * alpha);
                animPoseSetMaterialEvtColor(work->poseId, col);
            }
        }

        if (animPoseGetLoopTimes(work->poseId) >= lbl_80cf30a8[0]) {
            animPoseRelease(work->poseId);
            effDelete(eff);
            return;
        }
    }

    dispEntry(0xb, 0xd, dispCalcZ(&pos), (void *)func_80c9db5c, eff);
}

void func_80c9db5c(s32 camId, Rel57ddcEff * eff) {
    Rel57ddcWork * work = (Rel57ddcWork *)eff->work;
    Mtx34 mTrans;
    Mtx34 mRot;
    Mtx34 mScale;
    Mtx34 mOut;

    PSMTXTrans(mTrans, work->x, work->y, work->z);
    PSMTXRotRad(mRot, 'y', lbl_80cf30a8[0x0c / 4] * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXScale(mScale, work->scale, work->scale, work->scale);
    PSMTXConcat(mTrans, mRot, mOut);
    PSMTXConcat(mOut, mScale, mOut);

    PSMTXScale(mScale, lbl_80cf30a8[0x10 / 4], lbl_80cf30a8[0x10 / 4], lbl_80cf30a8[0x10 / 4]);
    PSMTXConcat(mOut, mScale, mOut);

    animPoseDrawMtx(work->poseId, mOut, 1, lbl_80cf30a8[1], lbl_80cf30a8[0]);
    animPoseDrawMtx(work->poseId, mOut, 2, lbl_80cf30a8[1], lbl_80cf30a8[0]);
    animPoseDrawMtx(work->poseId, mOut, 3, lbl_80cf30a8[1], lbl_80cf30a8[0]);
}

}
