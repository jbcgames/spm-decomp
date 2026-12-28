#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

f64 sqrt(f64);
f64 sin(f64);
f64 tan(f64);

typedef union
{
    u8 u8;
    f32 f32;
} GXFifoWrite;

#define GXWGFifo (*(volatile GXFifoWrite *)0xCC008000)

typedef struct
{
/* 0x00 */ Vec3 v0;
/* 0x0C */ Vec3 v1;
/* 0x18 */ Mtx34 mtx0;
/* 0x48 */ Mtx34 mtx1;
/* 0x78 */ Vec3 ctrlPts[4];
/* 0xA8 */ f32 splineDist[4];
/* 0xB8 */ Vec3 splineDeriv[4];
} HimoWork;
SIZE_ASSERT(HimoWork, 0xE8)

static s8 lbl_8042a400[2][3] = {
    { 1, 0, 0 },
    { -1, 0, 0 },
};

static s8 lbl_805ae140[3] = { 0, 0, 127 };
static u8 lbl_805ae160[4] = { 255, 255, 255, 255 };

static inline void vecNeg(const Vec3 * v, Vec3 * out)
{
    Vec3 tmp;
    Vec3 r;
    r.x = -v->x;
    r.y = -v->y;
    r.z = -v->z;
    tmp.x = v->x;
    tmp.y = v->y;
    tmp.z = v->z;
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

void func_801a5418(Mtx34 m0, Mtx34 m1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
void func_801a5834(s32 camId, HimoWork * work);

void func_801a5418(Mtx34 m0, Mtx34 m1, f32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    HimoWork work;
    f32 mag0;
    f32 mag2;
    Vec3 dir;
    Vec3 negDir;
    Vec3 diff;
    f32 phase;
    f32 invN;
    f32 invNm1;
    s32 n;
    s32 i;

    HimoWork * wp = &work;
    Vec3 * ctrlPts;
    Vec3 * p;

    work.v0.x = m0[0][3];
    work.v0.y = m0[1][3] + arg4;
    work.v0.z = m0[2][3];
    work.v1.x = m1[0][3];
    work.v1.y = m1[1][3] + arg5;
    work.v1.z = m1[2][3];

    mag0 = 0.5f * PSVecMag((Vec3 *)m0[0]);
    mag2 = 0.5f * PSVecMag((Vec3 *)m0[2]);
    arg3 *= 0.5f * (f32)sqrt(mag0 * mag0 + mag2 * mag2);

    PSMTXCopy(m0, work.mtx0);
    PSMTXCopy(m1, work.mtx1);

    dir.x = m0[0][0];
    dir.y = m0[0][1];
    dir.z = m0[0][2];
    if (0.0f == dir.x && 0.0f == dir.y && 0.0f == dir.z)
    {
        return;
    }

    PSVECNormalize(&dir, &dir);
    vecNeg(&dir, &negDir);

    phase = 2.5f * (f32)sin(0.1f * ((f32)gp->frameCounter * arg2));
    n = 4;
    invN = 1.0f / (f32)n;
    invNm1 = 1.0f / ((f32)n - 1.0f);
    PSVECSubtract(&wp->v1, &wp->v0, &diff);

    ctrlPts = wp->ctrlPts;
    p = ctrlPts;

    for (i = 0; i < 4; i++)
    {
        f32 t = (3.1415927f * (f32)i) * invN;
        f32 amp = 10.0f * (f32)sin(t) + phase;
        f32 w;

        if (i == 1)
        {
            w = arg3 * (0.2f * amp);
        }
        else if (i == 2)
        {
            w = arg3 * amp;
        }
        else
        {
            w = arg3 * ((-1.0f * (f32)(i & 1)) * amp);
        }

        p->x = (work.v0.x + invNm1 * (diff.x * (f32)i)) + negDir.x * w;
        p->y = (work.v0.y + invNm1 * (diff.y * (f32)i)) + negDir.y * w;
        p->z = (work.v0.z + invNm1 * (diff.z * (f32)i)) + negDir.z * w;
        p++;
    }

    ctrlPts[0].x = work.v0.x;
    ctrlPts[0].y = work.v0.y;
    ctrlPts[0].z = work.v0.z;
    ctrlPts[3].x = work.v1.x;
    ctrlPts[3].y = work.v1.y;
    ctrlPts[3].z = work.v1.z;

    ((void (*)(s32, Vec3 *, f32 *, Vec3 *))spline_maketable)(4, ctrlPts, wp->splineDist, wp->splineDeriv);
    func_801a5834(camGetCurNo(), wp);
}

void func_801a5834(s32 camId, HimoWork * work)
{
    Vec3 * ctrlPts = work->ctrlPts;
    f32 * splineDist = work->splineDist;
    Vec3 * splineDeriv = work->splineDeriv;
    CamEntry * cam = camGetPtr(camId);
    Mtx34 mtxBuf0;
    Mtx34 mtxBuf1;
    Mtx34 mtxTmp;
    Mtx34 * mtxA;
    Mtx34 * mtxB;
    Vec3 pos;
    f32 tanBase;
    f32 invHalfTan;
    f32 invSegs;
    f32 vPrev;
    f32 t;
    f32 oneMinusT;
    s32 segs;
    s32 i;

    GXClearVtxDesc();
    GXSetVtxDesc(0, 1);
    GXSetVtxDesc(9, 2);
    GXSetVtxDesc(10, 2);
    GXSetVtxDesc(11, 2);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 1, 0);
    GXSetVtxAttrFmt(0, 10, 0, 1, 7);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    ((void (*)(s32, const void *, u8))GXSetArray)(9, lbl_8042a400, 3);
    ((void (*)(s32, const void *, u8))GXSetArray)(10, lbl_805ae140, 3);
    ((void (*)(s32, const void *, u8))GXSetArray)(11, lbl_805ae160, 4);

    tanBase = (f32)tan(1.288053f);
    invHalfTan = 0.5f / tanBase;
    segs = 15;
    invSegs = 1.0f / (f32)segs;
    t = 0.0f;
    vPrev = invHalfTan * (tanBase + (f32)tan(3.1415927f * (0.82f * t) - 1.288053f));

    mtxA = &mtxBuf0;
    mtxB = &mtxBuf1;

    ((void (*)(f32, Vec3 *, s32, Vec3 *, f32 *, Vec3 *))spline_getvalue)(
        t, &pos, 4, ctrlPts, splineDist, splineDeriv);

    Mtx34 * mtxTmpPtr = &mtxTmp;
    oneMinusT = 1.0f - t;
    mtxTmp[0][0] = 10.0f * (oneMinusT * work->mtx0[0][0] + t * work->mtx1[0][0]);
    mtxTmp[0][1] = oneMinusT * work->mtx0[0][1] + t * work->mtx1[0][1];
    mtxTmp[0][2] = oneMinusT * work->mtx0[0][2] + t * work->mtx1[0][2];
    mtxTmp[0][3] = pos.x;
    mtxTmp[1][0] = 10.0f * (oneMinusT * work->mtx0[1][0] + t * work->mtx1[1][0]);
    mtxTmp[1][1] = oneMinusT * work->mtx0[1][1] + t * work->mtx1[1][1];
    mtxTmp[1][2] = oneMinusT * work->mtx0[1][2] + t * work->mtx1[1][2];
    mtxTmp[1][3] = pos.y;
    mtxTmp[2][0] = 10.0f * (oneMinusT * work->mtx0[2][0] + t * work->mtx1[2][0]);
    mtxTmp[2][1] = oneMinusT * work->mtx0[2][1] + t * work->mtx1[2][1];
    mtxTmp[2][2] = oneMinusT * work->mtx0[2][2] + t * work->mtx1[2][2];
    mtxTmp[2][3] = pos.z;
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, *mtxTmpPtr, *mtxA);

    for (i = 0; i < segs; i++)
    {
        Vec3 nextPos;
        f32 vNext;
        Mtx34 * swap;

        ((void (*)(f32, Vec3 *, s32, Vec3 *, f32 *, Vec3 *))spline_getvalue)(
            invSegs, &nextPos, 4, ctrlPts, splineDist, splineDeriv);

        GXLoadPosMtxImm(*mtxA, 0);

        oneMinusT = 1.0f - invSegs;
        mtxTmp[0][0] = 10.0f * (oneMinusT * work->mtx0[0][0] + invSegs * work->mtx1[0][0]);
        mtxTmp[0][1] = oneMinusT * work->mtx0[0][1] + invSegs * work->mtx1[0][1];
        mtxTmp[0][2] = oneMinusT * work->mtx0[0][2] + invSegs * work->mtx1[0][2];
        mtxTmp[0][3] = nextPos.x;
        mtxTmp[1][0] = 10.0f * (oneMinusT * work->mtx0[1][0] + invSegs * work->mtx1[1][0]);
        mtxTmp[1][1] = oneMinusT * work->mtx0[1][1] + invSegs * work->mtx1[1][1];
        mtxTmp[1][2] = oneMinusT * work->mtx0[1][2] + invSegs * work->mtx1[1][2];
        mtxTmp[1][3] = nextPos.y;
        mtxTmp[2][0] = 10.0f * (oneMinusT * work->mtx0[2][0] + invSegs * work->mtx1[2][0]);
        mtxTmp[2][1] = oneMinusT * work->mtx0[2][1] + invSegs * work->mtx1[2][1];
        mtxTmp[2][2] = oneMinusT * work->mtx0[2][2] + invSegs * work->mtx1[2][2];
        mtxTmp[2][3] = nextPos.z;
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(cam->viewMtx, *mtxTmpPtr, *mtxB);

        GXLoadPosMtxImm(*mtxB, 3);

        vNext = invHalfTan * (tanBase + (f32)tan(3.1415927f * (0.82f * invSegs) - 1.288053f));

        GXBegin(0x80, 0, 4);
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 1;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = vPrev;

        GXWGFifo.u8 = 3;
        GXWGFifo.u8 = 1;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = vNext;

        GXWGFifo.u8 = 3;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.f32 = 1.0f;
        GXWGFifo.f32 = vNext;

        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.u8 = 0;
        GXWGFifo.f32 = 1.0f;
        GXWGFifo.f32 = vPrev;

        vPrev = vNext;
        invSegs = (f32)(i + 2) / (f32)segs;
        pos = nextPos;

        swap = mtxA;
        mtxA = mtxB;
        mtxB = swap;
    }
}

}
