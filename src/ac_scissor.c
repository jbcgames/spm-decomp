#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#define PSMTXConcat _hdr_PSMTXConcat
#define PSMTXInverse _hdr_PSMTXInverse
#define PSMTXRotAxisRad _hdr_PSMTXRotAxisRad
#define PSVECAdd _hdr_PSVECAdd
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSMTXInverse
#undef PSMTXRotAxisRad
#undef PSVECAdd
#define GXSetLineWidth _hdr_GXSetLineWidth
#define GXGetProjectionv _hdr_GXGetProjectionv
#define GXGetViewportv _hdr_GXGetViewportv
#define GXSetProjectionv _hdr_GXSetProjectionv
#define GXSetViewport _hdr_GXSetViewport
#include <wii/gx.h>
#undef GXSetLineWidth
#undef GXGetProjectionv
#undef GXGetViewportv
#undef GXSetProjectionv
#undef GXSetViewport
#include <wii/os.h>
#include <spm/acdrv.h>
#define animPoseSetFlagF0On _hdr_animPoseSetFlagF0On
#include <spm/animdrv.h>
#undef animPoseSetFlagF0On
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#define HSV2RGB _hdr_HSV2RGB
#include <spm/fontmgr.h>
#undef HSV2RGB
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>

extern "C" {

void animPoseSetFlagF0On(s32 id, u32 flag);
f64 tan(f64 x);
f32 func_8015ea78(s32 cutCount);
f32 func_8015eab8(s32 cutCount);
f32 func_8015eb00(s32 cutCount);
void func_8015eb48(s32 cutCount, Vec3 * pos);
GXColor HSV2RGB(GXColor hsv);
void GXSetLineWidth(u32 width, s32 tex_offsets);
void GXGetProjectionv(f32 * proj);
void GXGetViewportv(f32 * vp);
void GXSetProjectionv(const f32 * proj);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXInverse(const Mtx34 src, Mtx34 inv);
void PSMTXRotAxisRad(Mtx34 m, const Vec3 * axis, f32 rad);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);

typedef union
{
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;

static volatile PPCWGPipe * const sWG = (volatile PPCWGPipe *)0xCC008000;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    sWG->f32 = x;
    sWG->f32 = y;
    sWG->f32 = z;
}

typedef struct
{
/* 0x00 */ bool active;
/* 0x04 */ Vec2 pos;
/* 0x0C */ Vec2 prevPos;
/* 0x14 */ Vec2 trail[3];
/* 0x2C */ s32 trailIdx;
/* 0x30 */ f32 unk30;
/* 0x34 */ f32 unk34;
} ScissorCursor;
SIZE_ASSERT(ScissorCursor, 0x38)

typedef struct
{
/* 0x00 */ Vec2 v[3];
} ScissorTri;
SIZE_ASSERT(ScissorTri, 0x18)

typedef struct
{
/* 0x00 */ s32 poseId;
/* 0x04 */ Vec3 pos;
/* 0x10 */ Vec3 drawPos;
/* 0x1C */ f32 scale;
/* 0x20 */ f32 width;
/* 0x24 */ f32 height;
/* 0x28 */ f32 baseWidth;
/* 0x2C */ f32 baseHeight;
/* 0x30 */ f32 angle;
} ScissorTarget;
SIZE_ASSERT(ScissorTarget, 0x34)

typedef struct
{
/* 0x0000 */ s32 state;
/* 0x0004 */ s32 timer;
/* 0x0008 */ s16 animStep;
/* 0x000A */ s8 wait1;
/* 0x000B */ s8 wait2;
/* 0x000C */ s32 cutCount;
/* 0x0010 */ ScissorCursor cursor;
/* 0x0048 */ Vec2 points[512];
/* 0x1048 */ s32 pointCount;
/* 0x104C */ ScissorTri tris[512];
/* 0x404C */ s32 triCount;
/* 0x4050 */ ScissorTarget target;
} AcScissorWork;
SIZE_ASSERT(AcScissorWork, 0x4084)

static const Vec2 lbl_803f5db8 = { -1000.0f, -1000.0f };

typedef struct
{
/* 0x000 */ u32 flag;
/* 0x004 */ s32 cam_no;
/* 0x008 */ u16 cameraMode;
/* 0x00A */ u16 unk_00a;
/* 0x010 */ s64 unk_010;
/* 0x018 */ u16 scissor[4];
/* 0x020 */ u32 viewport[6];
/* 0x038 */ u32 projection[7];
/* 0x054 */ Mtx34 viewMtx;
/* 0x084 */ f32 unk_084;
/* 0x088 */ f32 unk_088;
/* 0x08C */ f32 unk_08c;
/* 0x090 */ f32 unk_090;
/* 0x094 */ Mtx44 projMtx;
/* 0x0D8 */ s64 unk_0d8;
/* 0x0E0 */ u32 unk_0e0;
/* 0x0E4 */ u32 unk_0e4;
/* 0x0E8 */ f32 unk_0e8;
/* 0x0EC */ f32 unk_0ec;
/* 0x0F0 */ f32 top;
/* 0x0F4 */ f32 bottom;
/* 0x0F8 */ f32 left;
/* 0x0FC */ f32 right;
/* 0x100 */ u32 unk_100[2];
/* 0x108 */ u32 unk_108;
/* 0x10C */ f32 unk_10c;
/* 0x110 */ u32 unk_110;
/* 0x114 */ u32 unk_114;
/* 0x118 */ f32 unk_118;
/* 0x11C */ f32 unk_11c;
/* 0x120 */ f32 unk_120;
/* 0x124 */ f32 unk_124;
/* 0x128 */ f32 unk_128;
/* 0x12C */ f32 unk_12c;
/* 0x130 */ f32 unk_130;
/* 0x134 */ u32 unk_134[8];
/* 0x154 */ u32 unk_154;
/* 0x158 */ GXProjectionType projectionType;
/* 0x15C */ u32 unk_15c[3];
/* 0x168 */ u32 unk_168[3];
/* 0x174 */ u32 unk_174[3];
/* 0x180 */ f32 targetAngle;
/* 0x184 */ f32 targetDistance;
/* 0x188 */ f32 fovY;
/* 0x18C */ f32 aspect;
/* 0x190 */ f32 near;
/* 0x194 */ f32 far;
/* 0x198 */ s32 isOrthoToggle;
/* 0x19C */ u32 unk_19c[3];
/* 0x1A8 */ u32 unk_1a8[3];
/* 0x1B4 */ u32 unk_1b4[3];
/* 0x1C0 */ f32 unk_1c0;
/* 0x1C4 */ f32 unk_1c4;
/* 0x1C8 */ f32 unk_1c8;
/* 0x1CC */ f32 unk_1cc;
/* 0x1D0 */ u32 unk_1d0;
/* 0x1D4 */ u32 unk_1d4[3];
/* 0x1E0 */ u32 unk_1e0[3];
/* 0x1EC */ u32 unk_1ec[3];
/* 0x1F8 */ f32 unk_1f8;
/* 0x1FC */ f32 unk_1fc;
/* 0x200 */ f32 unk_200;
/* 0x204 */ f32 unk_204;
/* 0x208 */ u32 unk_208;
/* 0x20C */ u32 unk_20c[3];
/* 0x218 */ u32 unk_218[3];
/* 0x224 */ u32 unk_224[3];
/* 0x230 */ u32 unk_230[3];
/* 0x240 */ s64 zoomStartTime;
/* 0x248 */ u32 unk_248;
/* 0x24C */ u32 unk_24c;
/* 0x250 */ u32 unk_250;
/* 0x254 */ u32 unk_254;
/* 0x258 */ u32 unk_258;
/* 0x25C */ u32 unk_25c;
/* 0x260 */ Mtx34 unk_260;
/* 0x290 */ s64 unk_290;
/* 0x298 */ u32 unk_298;
/* 0x29C */ f32 unk_29c;
/* 0x2A0 */ f32 unk_2a0;
/* 0x2A4 */ f32 unk_2a4;
/* 0x2A8 */ u32 unk_2a8;
/* 0x2B0 */ s64 unk_2b0;
/* 0x2B8 */ u32 unk_2b8;
/* 0x2BC */ u32 unk_2bc;
/* 0x2C0 */ u32 unk_2c0;
/* 0x2C4 */ f32 unk_2c4;
/* 0x2C8 */ f32 unk_2c8;
/* 0x2CC */ u32 unk_2cc[2];
/* 0x2D4 */ u32 unk_2d4;
/* 0x2D8 */ f32 unk_2d8;
/* 0x2DC */ f32 unk_2dc;
/* 0x2E0 */ f32 unk_2e0;
/* 0x2E4 */ f32 unk_2e4;
/* 0x2E8 */ u32 unk_2e8;
} CamEntryExact;
SIZE_ASSERT(CamEntryExact, 0x2f0)

void func_8001e69c(AcEntry * entry);
void func_8001e7cc(AcEntry * entry);
void func_8001efd8(AcEntry * entry);
void func_8001f014(s32 camId, AcEntry * entry);
void func_8001f238(s32 camId, void * param);
void func_8001f344(s32 camId, void * param);
void func_800208a0(ScissorCursor * cursor);
void func_800209e0(ScissorTarget * target);
bool func_80020c3c(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out);
bool func_80021380(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out);
bool func_80021490(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out);
bool func_80021570(Vec2 * a, Vec2 * b, Vec2 * pts, s32 numPts);
void func_80021a30(AcScissorWork * wp, Vec2 * pts, s32 numPts);
bool func_80021ffc(AcScissorWork * wp);
bool func_800221f8(AcScissorWork * wp);
bool func_80022408(AcScissorWork * wp, Vec2 * pt);

void func_8001e69c(AcEntry * entry)
{
    AcScissorWork * wp;
    ScissorCursor * cursor;

    marioGetPtr();
    camGetPtr(CAM_ID_3D);
    entry->results = 0;
    entry->flags |= AC_FLAG_POINTER;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(AcScissorWork));
    wp = (AcScissorWork *)entry->acDefEntry;
    memset(wp, 0, sizeof(AcScissorWork));
    wp->state = 0;
    wp->timer = 620;
    cursor = &wp->cursor;
    func_800208a0(cursor);
    cursor->active = false;
    wp->target.poseId = animPoseEntry("e_killer_k2", 0);
    animPoseSetAnim(wp->target.poseId, "O_1_a", true);
    animPoseSetFlagF0On(wp->target.poseId, 0x60000000);
    wp->target.scale = func_8015ea78(0);
    wp->target.width = wp->target.baseWidth = func_8015eab8(0);
    wp->target.height = wp->target.baseHeight = func_8015eb00(0);
    func_8015eb48(0, &wp->target.pos);
    wp->target.drawPos.x = wp->target.pos.x;
    wp->target.drawPos.y = wp->target.pos.y;
    wp->target.drawPos.z = wp->target.pos.z;
    wp->target.drawPos.y += wp->target.height * 0.5f;
    wp->target.angle = 90.0f;
}

void func_8001e7cc(AcEntry * entry)
{
    AcScissorWork * wp = (AcScissorWork *)entry->acDefEntry;
    ScissorCursor * cursor = &wp->cursor;
    Vec2 * points = wp->points;
    ScissorTarget * target = &wp->target;
    WpadWork * wpad = wpadGetWork();

    cursor->active = false;
    if (wpad->statuses[0][0].dpdStatus >= 2)
    {
        CamEntry * cam;
        cursor->active = true;
        cam = camGetPtr(CAM_ID_2D);
        f32 aspect = cam->aspect;
        cursor->pos.x = wpad->statuses[0][0].pointingPos.x * ((f32)gp->framebufferHeight * aspect);
        cursor->pos.x *= 0.5f;
        cursor->pos.y = wpad->statuses[0][0].pointingPos.y * (f32)(-gp->framebufferHeight);
        cursor->pos.y *= 0.5f;
    }

    switch (wp->state)
    {
        case 0:
            entry->results = 1;
            wp->state = 10;
            cursor->prevPos = cursor->pos;
            cursor->trail[0] = cursor->pos;
            cursor->trail[1] = cursor->pos;
            cursor->trail[2] = cursor->pos;
            cursor->trailIdx = 0;
            break;

        case 10:
            target->angle -= 360.0f / (f32)gp->fps;
            if (target->angle <= 0.0f)
            {
                target->angle = 0.0f;
                wp->state = 20;
            }
            break;

        case 20:
            wp->timer--;
            if (wp->timer < 0)
            {
                wp->state = 50;
            }
            else if (!cursor->active)
            {
                s32 k;
                for (k = 0; k < 3; k++)
                {
                    cursor->trail[k] = (Vec2){ -1000.0f, -1000.0f };
                }
                cursor->trailIdx = 0;
            }
            else
            {
                if (gp->frameCounter % 10 == 0)
                {
                    if (fabsf(cursor->pos.x - cursor->prevPos.x) >= 5.0f ||
                        fabsf(cursor->pos.y - cursor->prevPos.y) >= 5.0f)
                    {
                        spsndSFXOn("SFX_I_AC_LINE_DRAW1");
                    }
                }
                if (gp->frameCounter % 2 == 0 && wp->pointCount < 512)
                {
                    if (cursor->pos.x != cursor->prevPos.x || cursor->pos.y != cursor->prevPos.y)
                    {
                        points[wp->pointCount] = cursor->pos;
                        wp->pointCount++;
                        cursor->prevPos = cursor->pos;
                    }
                }
                if (gp->frameCounter % 3 == 0)
                {
                    cursor->trail[cursor->trailIdx] = cursor->pos;
                    cursor->trailIdx++;
                    if (cursor->trailIdx >= 3)
                    {
                        cursor->trailIdx = 0;
                    }
                }
                if (func_80021ffc(wp))
                {
                    Vec2 * copy = (Vec2 *)__memAlloc(HEAP_MAP, wp->pointCount * sizeof(Vec2));
                    memcpy(copy, wp->points, wp->pointCount * sizeof(Vec2));
                    wp->triCount = 0;
                    func_80021a30(wp, copy, wp->pointCount);
                    DCFlushRange(wp->tris, sizeof(wp->tris));
                    if (func_800221f8(wp))
                    {
                        if (wp->cutCount < 4)
                        {
                            wp->cutCount++;
                            wp->state = 30;
                        }
                    }
                    else
                    {
                        wp->state = 40;
                    }
                    {
                        s32 k;
                        for (k = 0; k < 3; k++)
                        {
                            cursor->trail[k] = (Vec2){ -1000.0f, -1000.0f };
                        }
                    }
                    cursor->trailIdx = 0;
                    wp->pointCount = 0;
                }
                else if (wp->pointCount >= 512)
                {
                    wp->pointCount = 0;
                }
            }
            break;

        case 30:
            spsndSFXOn_3D("SFX_I_OBAKE_BIG1", &target->pos);
            wp->animStep = 0;
            wp->state++;
            /* fallthrough */
        case 31:
        {
            f32 prevScale = func_8015ea78(wp->cutCount - 1);
            f32 nextScale = func_8015ea78(wp->cutCount);
            bool changed = false;
            s32 step;
            s32 rem;

            wp->animStep++;
            step = wp->animStep / 10;
            rem = wp->animStep % 10;
            if (rem == 4)
            {
                target->scale = prevScale + (f32)(step + 1) * (nextScale - prevScale) / 3.0f;
                changed = true;
            }
            else if (rem == 9)
            {
                target->scale = prevScale + (f32)step * (nextScale - prevScale) / 3.0f;
                changed = true;
            }
            else if (rem == 0 && step >= 4)
            {
                target->scale = nextScale;
                wp->pointCount = 0;
                wp->state = 50;
                changed = true;
            }
            if (changed)
            {
                target->width = target->baseWidth * target->scale;
                target->height = target->baseHeight * target->scale;
                target->pos.y = target->drawPos.y - 0.5f * target->height;
            }
            break;
        }

        case 40:
            spsndSFXOn("SFX_I_AC_BUTTON_NG1");
            wp->wait1 = 0;
            wp->state++;
            /* fallthrough */
        case 41:
            wp->wait1++;
            if (wp->wait1 > 15)
            {
                wp->pointCount = 0;
                wp->state = 20;
            }
            break;

        case 50:
            target->angle += 1080.0f / (f32)gp->fps;
            if (target->angle >= 450.0f)
            {
                target->angle = 90.0f;
                wp->wait2 = 0;
                wp->state = 60;
            }
            break;

        case 60:
            wp->wait2++;
            if (wp->wait2 > 10)
            {
                if (wp->cutCount >= 4 || wp->timer < 0)
                {
                    wp->state = 70;
                }
                else
                {
                    func_800209e0(target);
                    wp->state = 10;
                }
            }
            break;

        case 70:
            entry->results = wp->cutCount + 2;
            wp->state++;
            break;

        case 71:
            break;
    }

    if (wp->state < 70 && cursor->active)
    {
        dispEntry(CAM_ID_2D, 10, 700.0f, func_8001f238, entry);
    }
    if (wp->state > 0 && wp->state < 60)
    {
        dispEntry(CAM_ID_2D, 4, 700.0f, func_8001f344, entry);
    }
}

void func_8001efd8(AcEntry * entry)
{
    AcScissorWork * wp = (AcScissorWork *)entry->acDefEntry;
    animPoseRelease(wp->target.poseId);
    __memFree(HEAP_MAP, wp);
}

void func_8001f014(s32 camId, AcEntry * entry)
{
    s32 hueOffset;
    Vec2 * pts;
    AcScissorWork * wp;
    s32 i;

    wp = (AcScissorWork *)entry->acDefEntry;
    GXSetCullMode(0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXLoadPosMtxImm(camGetPtr(camId)->viewMtx, 0);
    GXSetCurrentMtx(0);
    GXSetLineWidth(16, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);

    pts = wp->points;
    for (i = 0, hueOffset = 0; i < wp->pointCount - 1; i++, hueOffset += 2)
    {
        const GXColor hsv = { (u8)(((gp->frameCounter + hueOffset) % 127) * 2), 255, 255, 255 };
        GXColor rgb = HSV2RGB(hsv);
        GXSetChanMatColor(4, &rgb);
        GXBegin(0xa8, 0, 2);
        GXPosition3f32(pts->x, pts->y, 0.0f);
        pts++;
        GXPosition3f32(pts->x, pts->y, 0.0f);
    }

    if (wp->state < 70 && wp->cursor.active)
    {
        Vec3 pos;
        pos.x = wp->cursor.pos.x;
        pos.y = wp->cursor.pos.y - 14.0f;
        pos.z = 0.0f;
        iconDispGx(0.6f, &pos, 0x10, 0x1b);
    }
}

void func_8001f238(s32 camId, void * param)
{
    AcEntry * entry = (AcEntry *)param;
    AcScissorWork * wp = (AcScissorWork *)entry->acDefEntry;
    ScissorCursor * cursor = &wp->cursor;
    s32 idx;
    s32 i;
    Mtx34 scaleMtx;
    Mtx34 transMtx;

    (void)camId;
    idx = cursor->trailIdx - 1;
    if (idx < 0)
    {
        idx = 2;
    }
    for (i = 0; i < 3; i++)
    {
        PSMTXScale(scaleMtx, 0.6f, 0.6f, 1.0f);
        PSMTXTrans(transMtx, cursor->trail[idx].x, cursor->trail[idx].y - 14.0f, 0.0f);
        PSMTXConcat(transMtx, scaleMtx, scaleMtx);
        iconDispGxCol(scaleMtx, 0x10, 0x1b, (GXColor){ 255, 255, 255, (u8)(128 - i * 42) });
        idx--;
        if (idx < 0)
        {
            idx = 2;
        }
    }
}

void func_8001f344(s32 camId, void * param)
{
    AcEntry * entry = (AcEntry *)param;
    AcScissorWork * wp = (AcScissorWork *)entry->acDefEntry;
    CamEntryExact * cam5 = (CamEntryExact *)camGetPtr(CAM_ID_3D);
    f32 vp[6];
    f32 proj[7];
    CamEntryExact savedCam;
    Vec3 axis;
    Mtx34 mtx;
    Mtx34 tmpMtx;
    Mtx34 transMtx;
    Mtx34 invMtx;
    Mtx34 rotMtx;

    (void)camId;
    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    savedCam = *(CamEntryExact *)camGetCurPtr();
    GXSetProjection(cam5->projMtx, cam5->projectionType);
    *(CamEntryExact *)camGetCurPtr() = *cam5;

    PSMTXScale(mtx, 2.0f * wp->target.scale, 2.0f * wp->target.scale, 2.0f * wp->target.scale);
    PSMTXInverse(cam5->viewMtx, invMtx);
    invMtx[0][3] = 0.0f;
    invMtx[1][3] = 0.0f;
    invMtx[2][3] = 0.0f;
    axis.x = invMtx[0][1];
    axis.y = invMtx[1][1];
    axis.z = invMtx[2][1];
    PSMTXRotAxisRad(rotMtx, &axis, DEG_TO_RAD(wp->target.angle));
    PSMTXConcat(rotMtx, invMtx, tmpMtx);
    PSMTXConcat(tmpMtx, mtx, mtx);
    PSMTXTrans(transMtx, wp->target.pos.x, wp->target.pos.y, wp->target.pos.z);
    PSMTXConcat(transMtx, mtx, mtx);

    animPoseSetFlagF0On(wp->target.poseId, 0x2000);
    animPoseSetMaterialEvtColor(wp->target.poseId, (GXColor){ 255, 255, 255, *((u8 *)entry + 0x23) });
    animPoseDrawMtx(wp->target.poseId, mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(wp->target.poseId, mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(wp->target.poseId, mtx, 3, 0.0f, 1.0f);

    GXSetProjectionv(proj);
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    *(CamEntryExact *)camGetCurPtr() = savedCam;
}

void func_800208a0(ScissorCursor * cursor)
{
    f32 angle = frand(359.0f);
    f32 dist = frand(1.0f);
    f32 sinx;
    f32 cosx;

    sincosf(angle, &sinx, &cosx);
    if (sinx > 0.0f)
    {
        cursor->pos.x = 50.0f + dist * (75.0f * sinx);
    }
    else if (sinx < 0.0f)
    {
        cursor->pos.x = -50.0f + dist * (-75.0f * -sinx);
    }
    else
    {
        cursor->pos.x = 0.0f;
    }

    if (cosx > 0.0f)
    {
        cursor->pos.y = 50.0f + dist * (25.0f * cosx);
    }
    else if (cosx < 0.0f)
    {
        cursor->pos.y = -50.0f + dist * (-50.0f * -cosx);
    }
    else
    {
        cursor->pos.y = 0.0f;
    }

    cursor->prevPos = cursor->pos;
    cursor->trail[0] = cursor->pos;
    cursor->trail[1] = cursor->pos;
    cursor->trail[2] = cursor->pos;
    cursor->trailIdx = 0;
    cursor->unk30 = 0.0f;
    cursor->unk34 = 0.0f;
}

void func_800209e0(ScissorTarget * target)
{
    MarioWork * mario = marioGetPtr();
    CamEntry * cam = camGetPtr(mario->camId);
    Vec3 fwd;
    Vec3 right;
    Vec3 up;
    Vec3 diff;
    Mtx34 invMtx;
    f32 depth;
    f32 minX, maxX, minY, maxY;
    f32 rx, ry;
    f32 halfW, halfH;

    PSMTXInverse(cam->viewMtx, invMtx);
    right.x = invMtx[0][0];
    right.y = invMtx[1][0];
    right.z = invMtx[2][0];
    up.x = invMtx[0][1];
    up.y = invMtx[1][1];
    up.z = invMtx[2][1];
    fwd.x = -invMtx[0][2];
    fwd.y = -invMtx[1][2];
    fwd.z = -invMtx[2][2];

    PSVECSubtract(&mario->position, &cam->pos, &diff);
    depth = PSVECDotProduct(&fwd, &diff);

    if (!marioCheck3d())
    {
        minX = 50.0f + (cam->left + 0.5f * target->width);
        maxX = (cam->right - 0.5f * target->width) - 50.0f;
        minY = 50.0f + cam->bottom;
        maxY = (cam->top - target->height) - 75.0f;
    }
    else
    {
        halfH = (f32)tan(DEG_TO_RAD(0.5f * cam->fovY)) * fabsf(depth);
        halfW = halfH * cam->aspect;
        minX = 50.0f + (-halfW + 0.5f * target->width);
        maxX = (halfW - 0.5f * target->width) - 50.0f;
        minY = 50.0f + (-halfH);
        maxY = (halfH - target->height) - 75.0f;
    }

    rx = minX + frand(maxX - minX);
    ry = minY + frand(maxY - minY);

    PSVECScale(&fwd, &diff, depth);
    PSVECAdd(&cam->pos, &diff, &target->pos);
    PSVECScale(&right, &diff, rx);
    PSVECAdd(&target->pos, &diff, &target->pos);
    PSVECScale(&up, &diff, ry);
    PSVECAdd(&target->pos, &diff, &target->pos);

    target->drawPos.x = target->pos.x;
    target->drawPos.y = target->pos.y;
    target->drawPos.z = target->pos.z;
    target->drawPos.y += target->height * 0.5f;
}

bool func_80020c3c(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out)
{
    Vec2 aMin;
    Vec2 aMax;
    Vec2 bMin;
    Vec2 bMax;
    s32 typeA, typeB;

    if (a1->x <= a2->x)
    {
        aMin.x = a1->x;
        aMax.x = a2->x;
    }
    else
    {
        aMin.x = a2->x;
        aMax.x = a1->x;
    }

    if (a1->y <= a2->y)
    {
        aMin.y = a1->y;
        aMax.y = a2->y;
    }
    else
    {
        aMin.y = a2->y;
        aMax.y = a1->y;
    }

    if (b1->x <= b2->x)
    {
        bMin.x = b1->x;
        bMax.x = b2->x;
    }
    else
    {
        bMin.x = b2->x;
        bMax.x = b1->x;
    }

    if (b1->y <= b2->y)
    {
        bMin.y = b1->y;
        bMax.y = b2->y;
    }
    else
    {
        bMin.y = b2->y;
        bMax.y = b1->y;
    }

    if (a2->y == a1->y)
    {
        typeA = 2;
    }
    else if (a2->x == a1->x)
    {
        typeA = 1;
    }
    else
    {
        typeA = 0;
    }

    if (b2->y == b1->y)
    {
        typeB = 2;
    }
    else if (b2->x == b1->x)
    {
        typeB = 1;
    }
    else
    {
        typeB = 0;
    }

    if (typeA == 0 && typeB == 0)
    {
        f32 ix, iy;
        f32 adx = a2->x - a1->x;
        f32 ady = a2->y - a1->y;
        f32 bdx = b2->x - b1->x;
        f32 bdy = b2->y - b1->y;

        if (fabsf(adx) > fabsf(ady))
        {
            f32 ma = ady / adx;
            if (fabsf(bdx) > fabsf(bdy))
            {
                f32 mb = bdy / bdx;
                f32 denom = (ma != mb) ? (ma - mb) : 1.0e-6f;
                ix = ((b1->y - a1->y) + (ma * a1->x - mb * b1->x)) / denom;
                iy = a1->y + ma * (ix - a1->x);
            }
            else
            {
                f32 mb = bdx / bdy;
                f32 denom = (1.0f != ma * mb) ? (1.0f - ma * mb) : 1.0e-6f;
                ix = (b1->x + mb * ((a1->y + -ma * a1->x) - b1->y)) / denom;
                iy = a1->y + ma * (ix - a1->x);
            }
        }
        else
        {
            f32 na = adx / ady;
            if (fabsf(bdx) > fabsf(bdy))
            {
                f32 mb = bdy / bdx;
                f32 denom = (1.0f != na * mb) ? (1.0f - na * mb) : 1.0e-6f;
                iy = (b1->y + mb * ((a1->x + -na * a1->y) - b1->x)) / denom;
                ix = a1->x + na * (iy - a1->y);
            }
            else
            {
                f32 mb = bdx / bdy;
                f32 denom = (na != mb) ? (na - mb) : 1.0e-6f;
                iy = ((b1->x - a1->x) + (na * a1->y - mb * b1->y)) / denom;
                ix = a1->x + na * (iy - a1->y);
            }
        }

        out->x = ix;
        out->y = iy;
        if (ix < aMin.x || ix > aMax.x || iy < aMin.y || iy > aMax.y)
        {
            return false;
        }
        if (ix < bMin.x || ix > bMax.x || iy < bMin.y || iy > bMax.y)
        {
            return false;
        }
        return true;
    }
    else if (typeA == 0 && typeB == 1)
    {
        f32 ma = (a2->y - a1->y) / (a2->x - a1->x);
        f32 ix = b1->x;
        f32 iy = a1->y + ma * (ix - a1->x);
        out->x = ix;
        out->y = iy;
        if (ix < aMin.x || ix > aMax.x || iy < bMin.y || iy > bMax.y)
        {
            return false;
        }
        return true;
    }
    else if (typeA == 1 && typeB == 0)
    {
        f32 mb = (b2->y - b1->y) / (b2->x - b1->x);
        f32 ix = a1->x;
        f32 iy = b1->y + mb * (ix - b1->x);
        out->x = ix;
        out->y = iy;
        if (ix < bMin.x || ix > bMax.x || iy < aMin.y || iy > aMax.y)
        {
            return false;
        }
        return true;
    }
    else if (typeA == 0 && typeB == 2)
    {
        f32 ma = (a2->y - a1->y) / (a2->x - a1->x);
        f32 iy = b1->y;
        f32 ix = (iy - a1->y + ma * a1->x) / ma;
        out->x = ix;
        out->y = iy;
        if (ix < bMin.x || ix > bMax.x || iy < aMin.y || iy > aMax.y)
        {
            return false;
        }
        return true;
    }
    else if (typeA == 2 && typeB == 0)
    {
        f32 mb = (b2->y - b1->y) / (b2->x - b1->x);
        f32 iy = a1->y;
        f32 ix = (iy - b1->y + mb * b1->x) / mb;
        out->x = ix;
        out->y = iy;
        if (ix < aMin.x || ix > aMax.x || iy < bMin.y || iy > bMax.y)
        {
            return false;
        }
        return true;
    }
    else if (typeA == 1 && typeB == 1)
    {
        if (a1->x == b1->x)
        {
            *out = *b1;
            if (a1->y >= bMin.y && a1->y <= bMax.y)
            {
                return true;
            }
            if (a2->y >= bMin.y && a2->y <= bMax.y)
            {
                return true;
            }
        }
        return false;
    }
    else if (typeA == 1 && typeB == 2)
    {
        out->x = a1->x;
        out->y = b1->y;
        if (a1->x >= bMin.x && a1->x <= bMax.x && b1->y >= aMin.y && b1->y <= aMax.y)
        {
            return true;
        }
        return false;
    }
    else if (typeA == 2 && typeB == 1)
    {
        out->x = b1->x;
        out->y = a1->y;
        if (b1->x >= aMin.x && b1->x <= aMax.x && a1->y >= bMin.y && a1->y <= bMax.y)
        {
            return true;
        }
        return false;
    }
    else if (typeA == 2 && typeB == 2)
    {
        if (a1->y == b1->y)
        {
            *out = *b1;
            if (a1->x >= bMin.x && a1->x <= bMax.x)
            {
                return true;
            }
            if (a2->x >= bMin.x && a2->x <= bMax.x)
            {
                return true;
            }
        }
        return false;
    }
    return false;
}

bool func_80021380(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out)
{
    Vec2 extA1;
    Vec2 extA2;

    if (a2->x != a1->x)
    {
        f32 m = (a2->y - a1->y) / (a2->x - a1->x);
        if (a1->x >= a2->x)
        {
            extA1.x = a1->x + 1000.0f;
            extA1.y = a1->y + m * 1000.0f;
            extA2.x = a2->x - 1000.0f;
            extA2.y = a2->y - m * 1000.0f;
        }
        else
        {
            extA1.x = a1->x - 1000.0f;
            extA1.y = a1->y - m * 1000.0f;
            extA2.x = a2->x + 1000.0f;
            extA2.y = a2->y + m * 1000.0f;
        }
    }
    else
    {
        if (a1->y >= a2->y)
        {
            extA1.x = a1->x;
            extA1.y = 1000.0f;
            extA2.x = a2->x;
            extA2.y = -1000.0f;
        }
        else
        {
            extA1.x = a1->x;
            extA1.y = -1000.0f;
            extA2.x = a2->x;
            extA2.y = 1000.0f;
        }
    }
    return func_80020c3c(&extA1, &extA2, b1, b2, out);
}

bool func_80021490(Vec2 * a1, Vec2 * a2, Vec2 * b1, Vec2 * b2, Vec2 * out)
{
    if (a1->x == b1->x && a1->y == b1->y)
    {
        *out = *a1;
        return true;
    }
    if (a1->x == b2->x && a1->y == b2->y)
    {
        *out = *a1;
        return true;
    }
    if (a2->x == b1->x && a2->x == b1->y)
    {
        *out = *a2;
        return true;
    }
    if (a2->x == b2->x && a2->x == b2->y)
    {
        *out = *a2;
        return true;
    }
    return func_80021380(a1, a2, b1, b2, out);
}

bool func_80021570(Vec2 * a, Vec2 * b, Vec2 * pts, s32 numPts)
{
    s32 i;
    s32 j;
    s32 count;
    f32 xs[512];
    f32 ys[512];
    Vec2 hit;
    Vec2 * p1;
    Vec2 * p2;

    for (i = 0; i < numPts; i++)
    {
        p1 = &pts[i];
        p2 = &pts[(i + 1) % numPts];
        bool intersects;

        if (a->x == p1->x && a->y == p1->y)
        {
            intersects = false;
        }
        else if (a->x == p2->x && a->y == p2->y)
        {
            intersects = false;
        }
        else if (b->x == p1->x && b->y == p1->y)
        {
            intersects = false;
        }
        else if (b->x == p2->x && b->y == p2->y)
        {
            intersects = false;
        }
        else
        {
            intersects = func_80020c3c(a, b, p1, p2, &hit);
        }

        if (intersects)
        {
            return false;
        }
    }

    xs[0] = -1000.0f;
    ys[0] = -1000.0f;
    count = 1;
    for (i = 0; i < numPts; i++)
    {
        p1 = &pts[i];
        p2 = &pts[(i + 1) % numPts];
        Vec2 ea, eb;

        ea.x = a->x + 1.0f;
        ea.y = a->y;
        eb.x = b->x + 1.0f;
        eb.y = b->y;

        if (func_80021490(&ea, &eb, p1, p2, &hit))
        {
            bool isVertex = false;
            if (p1->x == hit.x && p1->y == hit.y)
            {
                Vec2 * prev = (i == 0) ? &pts[numPts - 1] : &pts[i - 1];
                Vec2 tmp;
                if (func_80021380(a, b, prev, p2, &tmp))
                {
                    isVertex = true;
                }
            }
            if (isVertex)
            {
                for (j = 0; j < numPts; j++)
                {
                    if (hit.x == xs[j] && hit.y == ys[j])
                    {
                        break;
                    }
                }
                if (j == numPts)
                {
                    xs[count] = hit.x;
                    ys[count] = hit.y;
                    count++;
                }
            }
            else
            {
                xs[count] = hit.x;
                ys[count] = hit.y;
                count++;
            }
        }
    }

    xs[count] = 1000.0f;
    ys[count] = 1000.0f;

    if (a->x != b->x)
    {
        f32 midX;
        for (i = 0; i < count; i++)
        {
            for (j = i + 1; j < count + 1; j++)
            {
                if (xs[i] > xs[j])
                {
                    f32 tx = xs[i];
                    f32 ty = ys[i];
                    xs[i] = xs[j];
                    ys[i] = ys[j];
                    xs[j] = tx;
                    ys[j] = ty;
                }
            }
        }
        midX = (a->x + b->x) * 0.5f;
        for (i = 0; i < count; i++)
        {
            if (midX >= xs[i] && midX < xs[i + 1])
            {
                return (i & 1) != 0;
            }
        }
    }
    else
    {
        f32 midY;
        for (i = 0; i < count; i++)
        {
            for (j = i + 1; j < count + 1; j++)
            {
                if (ys[i] > ys[j])
                {
                    f32 ty = ys[i];
                    f32 tx = xs[i];
                    ys[i] = ys[j];
                    xs[i] = xs[j];
                    xs[j] = tx;
                    ys[j] = ty;
                }
            }
        }
        midY = (a->y + b->y) * 0.5f;
        for (i = 0; i < count; i++)
        {
            if (midY >= ys[i] && midY < ys[i + 1])
            {
                return (i & 1) != 0;
            }
        }
    }
    return false;
}

void func_80021a30(AcScissorWork * wp, Vec2 * pts, s32 numPts)
{
    Vec2 * newPts1, * newPts2;
    s32 numNewPt1, numNewPt2;
    Vec2 * p1, * p2;
    s32 j, i, k;

    if (numPts == 3)
    {
        ScissorTri * tri = &wp->tris[wp->triCount];
        tri->v[0] = pts[0];
        tri->v[1] = pts[1];
        tri->v[2] = pts[2];
        wp->triCount++;
        __memFree(HEAP_MAP, pts);
        return;
    }

    p1 = pts;
    for (i = 0; i < numPts; i++)
    {
        for (j = 2; j < numPts - 1; j++)
        {
            s32 idx2 = (i + j) % numPts;
            p2 = &pts[idx2];
            if (func_80021570(p1, p2, pts, numPts))
            {
                numNewPt1 = j + 1;
                newPts1 = (Vec2 *)__memAlloc(HEAP_MAP, numNewPt1 * sizeof(Vec2));

                for (k = 0; k < numNewPt1; k++)
                {
                    newPts1[k] = pts[(i + k) % numPts];
                }

                numNewPt2 = (numPts - j) + 1;
                newPts2 = (Vec2 *)__memAlloc(HEAP_MAP, numNewPt2 * sizeof(Vec2));
                newPts2[0] = pts[i];
                for (k = 0; k < numNewPt2 - 1; k++)
                {
                    newPts2[k + 1] = pts[(i + j + k) % numPts];
                }

                SPM_ASSERT_(0x5cb, numNewPt1 > 2, "\x92\xb8\x93_\x82\xaa\x82Q\x8c\xc2\x88\xc8\x89\xba\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xb5\x82\xdc\x82\xc1\x82\xc4\x82\xdc\x82\xb7");
                SPM_ASSERT_(0x5cc, numNewPt2 > 2, "\x92\xb8\x93_\x82\xaa\x82Q\x8c\xc2\x88\xc8\x89\xba\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xb5\x82\xdc\x82\xc1\x82\xc4\x82\xdc\x82\xb7");

                __memFree(HEAP_MAP, pts);
                func_80021a30(wp, newPts1, numNewPt1);
                func_80021a30(wp, newPts2, numNewPt2);
                return;
            }
        }
        p1++;
    }

    {
        ScissorTri * tri = &wp->tris[wp->triCount];
        tri->v[0] = pts[0];
        tri->v[1] = pts[1];
        tri->v[2] = pts[2];
        wp->triCount++;
        __memFree(HEAP_MAP, pts);
    }
}

bool func_80021ffc(AcScissorWork * wp)
{
    Vec2 * pts = wp->points;
    s32 i, j;
    Vec2 hit;

    if (wp->pointCount > 3)
    {
        for (i = 0; i < wp->pointCount - 3; i++)
        {
            if (func_80020c3c(&pts[i], &pts[i + 1], &pts[wp->pointCount - 2], &pts[wp->pointCount - 1], &hit))
            {
                Vec2 * last = &pts[wp->pointCount - 1];
                *last = hit;
                pts[i] = *last;
                for (j = 0; j < i; j++)
                {
                    pts[j] = pts[i];
                }
                return true;
            }
        }
    }
    return false;
}

bool func_800221f8(AcScissorWork * wp)
{
    Vec3 worldPos;
    Vec3 p;
    Vec3 screenPos;
    f32 width;
    f32 height;
    s32 hitCount;
    s32 i, j;

    worldPos = wp->target.pos;
    width = wp->target.width;
    height = wp->target.height;
    hitCount = 0;

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            p.x = (worldPos.x - 0.5f * width) + width * (f32)i / 9.0f;
            p.y = worldPos.y + height * (f32)j / 9.0f;
            p.z = worldPos.z;
            Vec3 arg = p;
            marioGetScreenPos(&arg, &screenPos.x, &screenPos.y, &screenPos.z);
            screenPos.x -= 304.0f;
            screenPos.y = 240.0f - screenPos.y;
            if (func_80022408(wp, (Vec2 *)&screenPos))
            {
                hitCount++;
            }
        }
    }

    return ((f32)hitCount / 100.0f) > 0.8f;
}

bool func_80022408(AcScissorWork * wp, Vec2 * pt)
{
    ScissorTri * tris = wp->tris;
    f32 cross[3];

    for (s32 i = 0; i < wp->triCount; i++)
    {
        for (s32 j = 0; j < 3; j++)
        {
            s32 next = (j + 1) % 3;
            cross[j] = (pt->x - tris[i].v[j].x) * (tris[i].v[next].y - tris[i].v[j].y) -
                       (pt->y - tris[i].v[j].y) * (tris[i].v[next].x - tris[i].v[j].x);
        }
        if ((cross[0] > 0.0f && cross[1] > 0.0f && cross[2] > 0.0f) ||
            (cross[0] < 0.0f && cross[1] < 0.0f && cross[2] < 0.0f))
        {
            return true;
        }
    }
    return false;
}

}
