#include <common.h>
#include <msl/math.h>

#define PSMTXConcat PSMTXConcat_unused
#define PSMTXInverse PSMTXInverse_unused
#define PSMTXInvXpose PSMTXInvXpose_unused
#define PSMTXRotRad PSMTXRotRad_unused
#define PSMTXRotAxisRad PSMTXRotAxisRad_unused
#define C_MTXLookAt C_MTXLookAt_unused
#define C_MTXLightFrustum C_MTXLightFrustum_unused
#define PSMTXMultVec PSMTXMultVec_unused
#define PSMTXMultVecSR PSMTXMultVecSR_unused
#define PSMTX44MultVec PSMTX44MultVec_unused
#define VECHalfAngle VECHalfAngle_unused
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSMTXInverse
#undef PSMTXInvXpose
#undef PSMTXRotRad
#undef PSMTXRotAxisRad
#undef C_MTXLookAt
#undef C_MTXLightFrustum
#undef PSMTXMultVec
#undef PSMTXMultVecSR
#undef PSMTX44MultVec
#undef VECHalfAngle

#define GXSetColorUpdate GXSetColorUpdate_unused
#define GXSetAlphaUpdate GXSetAlphaUpdate_unused
#define GXLoadTexMtxImm GXLoadTexMtxImm_unused
#define GXSetZScaleOffset GXSetZScaleOffset_unused
#define GXSetScissor GXSetScissor_unused
#define GXGetTexBufferSize GXGetTexBufferSize_unused
#include <wii/gx.h>
#undef GXSetColorUpdate
#undef GXSetAlphaUpdate
#undef GXLoadTexMtxImm
#undef GXSetZScaleOffset
#undef GXSetScissor
#undef GXGetTexBufferSize

#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

#define dispEntry dispEntry_unused
#define dispCalcZ dispCalcZ_unused
#define func_8005b52c func_8005b52c_unused
#include <spm/dispdrv.h>
#undef dispEntry
#undef dispCalcZ
#undef func_8005b52c

#define MAX_DISPOBJ 0x800

typedef struct
{
    u32 x;
    u32 y;
    u32 w;
    u32 h;
} DispScissorRect;

typedef struct
{
    /* 0x000 */ u8 pad_0x000[0x00C];
    /* 0x00C */ s32 unk_0x00c;
    /* 0x010 */ s32 unk_0x010;
    /* 0x014 */ u8 pad_0x014[0x018 - 0x014];
    /* 0x018 */ s32 unk_0x018;
    /* 0x01C */ s32 unk_0x01c;
    /* 0x020 */ s32 unk_0x020;
    /* 0x024 */ s32 unk_0x024;
    /* 0x028 */ u8 pad_0x028[0x02C - 0x028];
    /* 0x02C */ s32 unk_0x02c;
    /* 0x030 */ s32 unk_0x030;
    /* 0x034 */ u8 pad_0x034[0x03C - 0x034];
    /* 0x03C */ s32 unk_0x03c;
    /* 0x040 */ s32 unk_0x040;
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ f32 unk_0x048;
    /* 0x04C */ u8 unk_0x04c;
    /* 0x04D */ u8 pad_0x04d[0x050 - 0x04d];
    /* 0x050 */ s32 unk_0x050;
    /* 0x054 */ f32 unk_0x054;
    /* 0x058 */ u8 pad_0x058[0x064 - 0x058];
    /* 0x064 */ s32 unk_0x064;
    /* 0x068 */ u8 pad_0x068[0x074 - 0x068];
    /* 0x074 */ u8 unk_0x074;
    /* 0x075 */ u8 pad_0x075[0x088 - 0x075];
    /* 0x088 */ u8 unk_0x088[8];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u8 pad_0x094[0x098 - 0x094];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ s32 unk_0x09c;
    /* 0x0A0 */ u8 pad_0x0a0[0x0A4 - 0x0a0];
    /* 0x0A4 */ s32 unk_0x0a4;
    /* 0x0A8 */ s32 unk_0x0a8;
    /* 0x0AC */ u8 pad_0x0ac[0x0CC - 0x0ac];
    /* 0x0CC */ u8 unk_0x0cc;
    /* 0x0CD */ u8 pad_0x0cd[0x0D4 - 0x0cd];
    /* 0x0D4 */ SmartAllocation * unk_0x0d4;
    /* 0x0D8 */ s32 unk_0x0d8;
    /* 0x0DC */ u8 unk_0x0dc;
    /* 0x0DD */ u8 pad_0x0dd[0x0E0 - 0x0dd];
    /* 0x0E0 */ u8 unk_0x0e0;
    /* 0x0E1 */ u8 pad_0x0e1[0x0E9 - 0x0e1];
    /* 0x0E9 */ u8 unk_0x0e9;
    /* 0x0EA */ u8 pad_0x0ea[0x0EC - 0x0ea];
    /* 0x0EC */ s32 unk_0x0ec;
    /* 0x0F0 */ s32 unk_0x0f0;
    /* 0x0F4 */ s32 unk_0x0f4;
    /* 0x0F8 */ s32 unk_0x0f8;
    /* 0x0FC */ s32 unk_0x0fc;
} DispEnvWork;

typedef struct
{
    /* 0x00 */ Mtx34 * mtx0;
    /* 0x04 */ u32 unk_0x04;
    /* 0x08 */ Mtx34 * mtx8;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 rotY;
    /* 0x14 */ f32 rotZ;
} DispTexMtxParam;

extern "C" {
double acos(double x);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
u32 PSMTXInverse(const Mtx34 src, Mtx34 inv);
u32 PSMTXInvXpose(const Mtx34 src, Mtx34 invX);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXRotAxisRad(Mtx34 m, const Vec3 * axis, f32 rad);
void C_MTXLookAt(Mtx34 m, const Vec3 * camPos, const Vec3 * camUp, const Vec3 * target);
void C_MTXLightFrustum(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSMTXMultVec(const Mtx34 m, const Vec3 * src, Vec3 * dst);
void PSMTXMultVecSR(const Mtx34 m, const Vec3 * src, Vec3 * dst);
void PSMTX44MultVec(const Mtx44 m, const Vec3 * src, Vec3 * dst);
void VECHalfAngle(const Vec3 * a, const Vec3 * b, Vec3 * half);

void GXSetColorUpdate(u8 update_enable);
void GXSetAlphaUpdate(u8 update_enable);
void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, u32 type);
void GXSetZScaleOffset(f32 scale, f32 offset);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

void func_80060c58(s32 param);
void func_8005bf88(s32 param);

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam);
f32 dispCalcZ(Vec3 * pos);
DispCallback * func_8005b52c(void);
static int _sort(const void * a, const void * b);
void func_8005b534(Mtx34 src, Mtx34 dest);
void func_8005b60c(DispTexMtxParam * param, s32 type, u32 id1, u32 id2, u32 mtxType);
void func_8005bd04(DispEnvWork * work);
void func_8005bed8(void);
void func_8005bf08(void);
BOOL func_8005bf5c(void);
}

static DispScissorRect dispScissors[MAX_SCISSOR_NO];
static DispEntry * pDispWork;
static DispEntry ** pSortWork;
static s32 entry_n;
static DispEntry * currentWorkPtr;
static DispCallback * lbl_805ae7d8;
static s32 lbl_805ae7dc;
static DispEnvWork * lbl_805ae7e4;
static f32 lbl_805ae7e8;

void dispInit(void)
{
    pDispWork = (DispEntry *)__memAlloc(0, MAX_DISPOBJ * sizeof(DispEntry));
    pSortWork = (DispEntry **)__memAlloc(0, MAX_DISPOBJ * sizeof(DispEntry *));
    entry_n = 0;
    lbl_805ae7d8 = NULL;
    lbl_805ae7dc = 0;
}

void dispReInit(void)
{
    entry_n = 0;
    lbl_805ae7d8 = NULL;
}

void dispEntry(s32 cameraId, s32 renderMode, f32 z, DispCallback * callback, void * callbackParam)
{
    DispEntry * entry;
    s32 scissor;

    if (pDispWork == NULL)
    {
        return;
    }

    entry = &pDispWork[entry_n];
    scissor = lbl_805ae7dc;
    lbl_805ae7dc = 0;
    if (z != z)
    {
        return;
    }

    if (!((f32)fabs(z) <= 100000.0f))
    {
        __assert2("dispdrv.c", 63, "fabs(z) <= DISP_ZOFFSET", "ソート用のＺ値がオーバーしています [ z = %f ]\n", z);
    }

    entry->cameraId = (s8)cameraId;
    entry->renderMode = (s8)renderMode;
    entry->callback = callback;
    entry->callbackParam = (f32 *)callbackParam;
    entry->unknown_0x2[0] = (u8)scissor;

    switch (renderMode)
    {
        case 2:
        case 9:
        case 10:
        case 11:
        {
            f32 base = (f32)renderMode * 100000.0f;
            entry->order = base + z;
            break;
        }
        default:
        {
            f32 base = (f32)renderMode * 100000.0f;
            entry->order = base - z;
            break;
        }
    }

    pSortWork[entry_n] = entry;
    entry_n++;
    SPM_ASSERT_(86, entry_n < MAX_DISPOBJ, "dispdrv Entry Overflow");
}

void dispSetCurScissor(s32 scissorNo)
{
    SPM_ASSERT_(95, scissorNo < MAX_SCISSOR_NO, "シザリング番号の上限を超えています");
    lbl_805ae7dc = scissorNo + 1;
}

void dispSetScissor(s32 scissorNo, u32 x, u32 y, u32 w, u32 h)
{
    SPM_ASSERT_(103, scissorNo < MAX_SCISSOR_NO, "シザリング番号の上限を超えています");
    dispScissors[scissorNo].x = x;
    dispScissors[scissorNo].y = y;
    dispScissors[scissorNo].w = w;
    dispScissors[scissorNo].h = h;
}

static int _sort(const void * a, const void * b)
{
    const DispEntry * lhs = *(const DispEntry * const *)a;
    const DispEntry * rhs = *(const DispEntry * const *)b;
    if (lhs->order > rhs->order)
    {
        return 1;
    }
    if (lhs->order < rhs->order)
    {
        return -1;
    }
    return 0;
}

void dispSort(void)
{
    qqsort((char *)pSortWork, (u32)entry_n, sizeof(DispEntry *), (void *)_sort);
}

void dispDraw(s32 cameraId)
{
    s32 i;
    DispEntry * entry;

    lbl_805ae7d8 = NULL;
    for (i = 0; i < entry_n; i++)
    {
        entry = pSortWork[i];
        if ((u8)entry->cameraId == cameraId)
        {
            if (entry->unknown_0x2[0] != 0)
            {
                DispScissorRect * s = &dispScissors[entry->unknown_0x2[0]] - 1;
                GXSetScissor(s->x, s->y, s->w, s->h);
            }

            GXSetColorUpdate(1);
            switch (cameraId)
            {
                case 5:
                case 7:
                case 9:
                    GXSetAlphaUpdate(0);
                    break;
                default:
                    GXSetAlphaUpdate(1);
                    break;
            }

            GXSetZScaleOffset(1.0f, 0.0f);

            switch ((u8)entry->renderMode)
            {
                case 3:
                case 4:
                case 5:
                    GXSetBlendMode(0, 1, 0, 7);
                    GXSetZCompLoc(1);
                    GXSetAlphaCompare(7, 0, 0, 7, 0);
                    GXSetZMode(1, 3, 1);
                    break;
                case 0:
                    GXSetBlendMode(0, 1, 0, 0);
                    GXSetZCompLoc(1);
                    GXSetAlphaCompare(7, 0, 0, 7, 0);
                    GXSetZMode(0, 3, 0);
                    break;
                case 6:
                case 7:
                case 8:
                    GXSetBlendMode(0, 1, 0, 0);
                    GXSetZCompLoc(0);
                    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                    GXSetZMode(1, 3, 1);
                    break;
                case 1:
                    GXSetBlendMode(0, 1, 0, 0);
                    GXSetZCompLoc(0);
                    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                    GXSetZMode(0, 3, 0);
                    break;
                case 2:
                case 9:
                case 10:
                case 11:
                    GXSetBlendMode(1, 4, 5, 0);
                    GXSetZCompLoc(1);
                    GXSetAlphaCompare(7, 0, 0, 7, 0);
                    GXSetZMode(1, 3, 0);
                    break;
            }

            currentWorkPtr = entry;
            entry->callback(cameraId, entry->callbackParam);
            lbl_805ae7d8 = entry->callback;

            if (entry->unknown_0x2[0] != 0)
            {
                GXSetScissor(0, 0, 608, 480);
            }
        }
    }
}

f32 dispCalcZ(Vec3 * pos)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Vec3 tmp;
    f32 z;
    f32 maxZ;
    f32 half;

    maxZ = 10000.0f;
    half = maxZ / 2.0f;
    PSMTXMultVec(cam->viewMtx, pos, &tmp);
    PSMTX44MultVec(cam->projMtx, &tmp, &tmp);
    z = tmp.z * half + half;
    if (z < 0.0f)
    {
        z = 0.0f;
    }
    else if (z > maxZ)
    {
        z = maxZ;
    }
    z *= -1.0f;
    return z;
}

DispEntry * dispGetCurWork(void)
{
    return currentWorkPtr;
}

DispCallback * func_8005b52c(void)
{
    return lbl_805ae7d8;
}

void func_8005b534(Mtx34 src, Mtx34 dest)
{
    if ((src[0][0] == 0.0f && src[0][1] == 0.0f && src[0][2] == 0.0f) ||
        (src[1][0] == 0.0f && src[1][1] == 0.0f && src[1][2] == 0.0f) ||
        (src[2][0] == 0.0f && src[2][1] == 0.0f && src[2][2] == 0.0f))
    {
        PSMTXCopy(src, dest);
        return;
    }

    PSMTXInvXpose(src, dest);
    PSVECNormalize((Vec3 *)&dest[0][0], (Vec3 *)&dest[0][0]);
    PSVECNormalize((Vec3 *)&dest[1][0], (Vec3 *)&dest[1][0]);
    PSVECNormalize((Vec3 *)&dest[2][0], (Vec3 *)&dest[2][0]);
}

void func_8005b60c(DispTexMtxParam * param, s32 type, u32 id1, u32 id2, u32 mtxType)
{
    Mtx34 m0;

    switch (type)
    {
        case 0:
        {
            Mtx34 m2, m1;
            PSMTXRotRad(m0, 'Y', 0.017453292f * param->rotY);
            PSMTXRotRad(m1, 'Z', 0.017453292f * -param->rotZ);
            PSMTXConcat(m0, m1, m0);
            func_8005b534(m0, m0);
            PSMTXScale(m2, 0.5f, 0.5f, 1.0f);
            PSMTXConcat(m2, m0, m0);
            PSMTXTrans(m2, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(m2, m0, m0);
            GXLoadTexMtxImm(m0, id1, mtxType);
            break;
        }
        case 1:
        {
            Mtx34 m3;
            PSMTXRotRad(m0, 'Y', -1.5707964f);
            PSMTXConcat(m0, *param->mtx8, m0);
            func_8005b534(m0, m0);
            PSMTXScale(m3, 0.5f - 0.25f * param->scale, 0.5f, 1.0f);
            PSMTXConcat(m3, m0, m0);
            PSMTXTrans(m3, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(m3, m0, m0);
            GXLoadTexMtxImm(m0, id1, mtxType);
            break;
        }
        case 2:
        {
            f32 s;
            Mtx34 m4;
            Vec3 base = { 0.0f, 0.0f, -1.0f };
            f32 ax = 3.1415927f * param->rotY / 180.0f;
            f32 ay = 3.1415927f * param->rotZ / 180.0f;
            Vec3 dir;
            Vec3 half;

            dir.x = -(f32)cos(ay) * (f32)sin(ax);
            dir.y = -(f32)sin(ay);
            dir.z = -(f32)cos(ay) * (f32)cos(ax);
            PSMTXMultVecSR(*param->mtx0, &dir, &dir);
            VECHalfAngle(&dir, &base, &half);
            func_8005b534(*param->mtx8, m0);
            PSMTXIdentity(m4);
            m4[0][0] = half.x;
            m4[0][1] = half.y;
            m4[0][2] = half.z;
            PSMTXConcat(m4, m0, m0);
            s = 20.0f * param->scale;
            PSMTXScale(m4, s, 1.0f, 1.0f);
            PSMTXConcat(m4, m0, m0);
            PSMTXTrans(m4, 1.0f - s, 0.0f, 0.0f);
            PSMTXConcat(m4, m0, m0);
            GXLoadTexMtxImm(m0, id1, mtxType);
            break;
        }
        case 3:
        {
            Mtx34 m5, m6;
            Vec3 dir;
            Vec3 half;
            Vec3 axis;
            Vec3 base = { 0.0f, 0.0f, 1.0f };
            f32 ax = 3.1415927f * param->rotY / 180.0f;
            f32 ay = 3.1415927f * param->rotZ / 180.0f;
            f32 dot;

            dir.x = (f32)cos(ay) * (f32)sin(ax);
            dir.y = (f32)sin(ay);
            dir.z = (f32)cos(ay) * (f32)cos(ax);
            PSMTXMultVecSR(*param->mtx0, &dir, &dir);
            dot = PSVECDotProduct(&dir, &base);
            if (dot == -1.0f)
            {
                PSMTXScale(m0, 0.0f, 0.0f, 0.0f);
                GXLoadTexMtxImm(m0, id1, 1);
            }
            else
            {
                VECHalfAngle(&dir, &base, &half);
                half.x = -half.x;
                half.y = -half.y;
                half.z = -half.z;
                func_8005b534(*param->mtx8, m5);
                if (dot == 1.0f)
                {
                    PSMTXIdentity(m6);
                }
                else
                {
                    PSVECCrossProduct(&half, &base, &axis);
                    PSMTXRotAxisRad(m6, &axis, (f32)acos(PSVECDotProduct(&base, &half)));
                }
                PSMTXConcat(m6, m5, m0);
                PSMTXScale(m6, 2.0f * param->scale, 2.0f * param->scale, 1.0f);
                PSMTXConcat(m6, m0, m0);
                PSMTXTrans(m6, 0.5f, 0.5f, 0.0f);
                PSMTXConcat(m6, m0, m0);
                GXLoadTexMtxImm(m0, id1, mtxType);
            }
            break;
        }
        case 4:
        {
            Mtx34 m7;
            func_8005b534(*param->mtx8, m0);
            GXLoadTexMtxImm(m0, id1, 1);
            PSMTXScale(m7, 0.5f, 0.5f, 0.0f);
            PSMTXTrans(m0, 0.5f, 0.5f, 1.0f);
            PSMTXConcat(m0, m7, m0);
            GXLoadTexMtxImm(m0, id2, mtxType);
            break;
        }
        case 5:
        {
            Mtx44 m3;
            Mtx34 m2, m1, m4;
            Vec3 eye;
            Vec3 up;
            Vec3 target;

            lbl_805ae7e8 += 0.0001f;
            {
                Vec3 eyeInit = { 0.0f, 100.0f, 0.0f };
                eyeInit.x = 10.0f * (f32)sin(lbl_805ae7e8);
                eyeInit.z = 10.0f * (f32)cos(lbl_805ae7e8);
                eye = eyeInit;
            }

            {
                Vec3 upInit = { 0.0f, 0.0f, 0.0f };
                upInit.x = 10.0f * (f32)sin(lbl_805ae7e8);
                upInit.z = 10.0f * (f32)cos(lbl_805ae7e8);
                up = upInit;
            }

            {
                Vec3 targetInit = { 0.0f, 0.0f, -1.0f };
                target = targetInit;
            }

            C_MTXLookAt(m4, &eye, &target, &up);
            C_MTXLightFrustum((f32 (*)[4])m3, -32.0f, 32.0f, -32.0f, 32.0f, 300.0f, 0.5f, 0.5f, 0.5f, 0.5f);
            PSMTXInverse(*param->mtx0, m2);
            PSMTXConcat(m4, m2, m1);
            PSMTXConcat((f32 (*)[4])m3, m1, m0);
            GXLoadTexMtxImm(m0, id2, mtxType);
            break;
        }
    }
}

void func_8005bd04(DispEnvWork * work)
{
    u32 size;

    lbl_805ae7e4 = work;
    size = GXGetTexBufferSize(0x130, 0xf0, 4, 0, 0);
    lbl_805ae7e4->unk_0x0d4 = smartAlloc(size, 0);
    *(s32 *)((u8 *)lbl_805ae7e4 + 0x00) = 0;
    *(s32 *)((u8 *)lbl_805ae7e4 + 0x04) = 0;
    lbl_805ae7e4->unk_0x00c = 0;
    lbl_805ae7e4->unk_0x010 = 0;
    lbl_805ae7e4->unk_0x01c = 0;
    lbl_805ae7e4->unk_0x018 = 0;
    lbl_805ae7e4->unk_0x020 = 0;
    lbl_805ae7e4->unk_0x024 = 0;
    lbl_805ae7e4->unk_0x02c = -1;
    lbl_805ae7e4->unk_0x030 = 0;
    lbl_805ae7e4->unk_0x050 = -1;
    lbl_805ae7e4->unk_0x054 = 1.0f;
    lbl_805ae7e4->unk_0x064 = 0;
    *(GXColor *)(lbl_805ae7e4->unk_0x088 + 0) = (GXColor){0xff, 0xff, 0xff, 0xff};
    *(GXColor *)(lbl_805ae7e4->unk_0x088 + 4) = (GXColor){0xff, 0xff, 0xff, 0xff};
    lbl_805ae7e4->unk_0x0e0 = 0;
    lbl_805ae7e4->unk_0x074 = 0;
    lbl_805ae7e4->unk_0x090 = -1;
    lbl_805ae7e4->unk_0x03c = -1;
    lbl_805ae7e4->unk_0x040 = 0;
    lbl_805ae7e4->unk_0x098 = 0;
    lbl_805ae7e4->unk_0x09c = 1;
    lbl_805ae7e4->unk_0x0a4 = 0;
    lbl_805ae7e4->unk_0x044 = 0.0f;
    lbl_805ae7e4->unk_0x048 = 0.0f;
    lbl_805ae7e4->unk_0x04c = 0;
    lbl_805ae7e4->unk_0x0cc = 0;
    lbl_805ae7e4->unk_0x0a8 = 0;
    lbl_805ae7e4->unk_0x0d8 = 0;
    lbl_805ae7e4->unk_0x0dc = 0;
    lbl_805ae7e4->unk_0x0ec = 0;
    lbl_805ae7e4->unk_0x0f0 = 0;
    lbl_805ae7e4->unk_0x0f4 = 0;
    lbl_805ae7e4->unk_0x0f8 = 0;
    lbl_805ae7e4->unk_0x0fc = 0;
    lbl_805ae7e4->unk_0x0e9 = 0;
}

void func_8005bed8(void)
{
    func_80060c58(0);
    lbl_805ae7e4->unk_0x0e9 = 0;
}

void func_8005bf08(void)
{
    s32 i;
    func_8005bf88(0);
    for (i = 0; i < 1; i++)
    {
        if (lbl_805ae7e4->unk_0x0a8 != 0)
        {
            lbl_805ae7e4->unk_0x0a8 = 0;
            lbl_805ae7e4->unk_0x0cc = 0;
        }
    }
    lbl_805ae7e4->unk_0x0a4++;
}

BOOL func_8005bf5c(void)
{
    if (lbl_805ae7e4->unk_0x00c == 0)
    {
        return 0;
    }
    return lbl_805ae7e4->unk_0x010 != 0;
}
