#include <msl/math.h>
#include <msl/string.h>
#define GXSetTevColorIn _hdr_GXSetTevColorIn
#define GXSetTevAlphaIn _hdr_GXSetTevAlphaIn
#define GXSetTevColorOp _hdr_GXSetTevColorOp
#define GXSetTevAlphaOp _hdr_GXSetTevAlphaOp
#define GXSetTevColor _hdr_GXSetTevColor
#define GXSetTevOrder _hdr_GXSetTevOrder
#define PSVECAdd _hdr_PSVECAdd
#define PSVECScale _hdr_PSVECScale
#define func_80090270 _hdr_func_80090270
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColor
#undef GXSetTevOrder
#undef PSVECAdd
#undef PSVECScale
#undef func_80090270

extern "C" {

typedef struct
{
    u8 data[0x1c];
} SearchEntryDef;

typedef struct
{
    MapObj * mapObj;
    u8 unknown_0x4[0xc];
    u32 tevStage;
} MapTevArg;

typedef struct
{
    EffEntry * eff[3];
    GXColor color;
} SearchRevealWork;

void GXSetTevOrder(u32 tevstage, u32 texcoord, u32 texmap, u32 color);
void GXSetTevColorOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, u32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColor(u32 id, GXColor color);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void PSVECScale(const Vec3 * src, Vec3 * dst, f32 scale);

void func_802497e8(SearchEntryDef * def);
s32 func_802498b0(void);
void func_800ee290(MapObj * obj, void * cb);
void func_80090270(const char * name, Vec3 * maxOut, Vec3 * minOut);
EffEntry * func_8024da38(s32 a);
void func_8024db34(EffEntry * eff, f32 x, f32 y, f32 z);
void func_8024a5e8(void);
void func_80243abc(void);
void func_80243aa8(void);

s32 func_8024a62c(EvtEntry * entry, bool isFirstCall);
s32 func_8024a6a8(EvtEntry * entry, bool isFirstCall);
void func_8024a6dc(MapTevArg * arg);
s32 func_8024a7c4(EvtEntry * entry, bool isFirstCall);
s32 func_8024ace4(EvtEntry * entry, bool isFirstCall);
s32 func_8024ad08(EvtEntry * entry, bool isFirstCall);

s32 func_8024a62c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    SearchEntryDef * p = (SearchEntryDef *) evtGetValue(entry, args[0]);
    s32 count = evtGetValue(entry, args[1]);
    for (s32 i = 0; i < count; i++, p++)
    {
        func_802497e8(p);
    }
    return EVT_RET_CONTINUE;
}

s32 func_8024a6a8(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    if (func_802498b0() != 0)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

void func_8024a6dc(MapTevArg * arg)
{
    u32 stage = arg->tevStage;
    GXSetTevOrder(stage, 0xff, 0xff, 0xff);
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(stage, 0, 0xf, 0xf, 4);
    GXSetTevAlphaIn(stage, 7, 7, 7, 0);
    GXSetTevColor(2, arg->mapObj->colour);
    arg->tevStage = stage + 1;
}

s32 func_8024a7c4(EvtEntry * entry, bool isFirstCall)
{
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    MapObj * mapObj = mapGetMapObj(name);
    if (mapObj == NULL)
    {
        return EVT_RET_CONTINUE;
    }

    SearchRevealWork * work;
    if (isFirstCall)
    {
        work = (SearchRevealWork *) __memAlloc(1, sizeof(SearchRevealWork));
        entry->tempU[2] = (u32) work;
        memset(work, 0, sizeof(SearchRevealWork));
        entry->tempS[0] = 0;
        *(OSTime *) &entry->unknown_0x18c[4] = entry->lifetime;
        GXColor col = { 0xff, 0xff, 0xff, 0xff };
        work->color = col;
        *(void **) mapObj->unknown_0x140 = (void *) func_8024a6dc;
        func_800ee290(mapObj->firstChild, (void *) func_8024a6dc);
        mapGrpFlagOff(false, name, 0x80);

        Vec3 bboxMax;
        Vec3 bboxMin;
        Vec3 center;
        CamEntry * cam = camGetPtr(CAM_ID_3D);
        Vec3 camDir = *(Vec3 *) &cam->viewMtx[2][0];
        func_80090270(name, &bboxMax, &bboxMin);
        Vec3 size;
        size.x = fabsf(bboxMax.x - bboxMin.x);
        size.y = fabsf(bboxMax.y - bboxMin.y);
        size.z = fabsf(bboxMax.z - bboxMin.z);

        for (s32 i = 0; i < 3; i++)
        {
            work->eff[i] = func_8024da38(0);
            PSVECAdd(&bboxMax, &bboxMin, &center);
            PSVECScale(&center, &center, 0.5f);
            if (strcmp(gp->mapName, "he1_01") == 0)
            {
                f32 dx = camDir.x * size.x;
                f32 dy = camDir.y * size.y;
                f32 dz = camDir.z * size.z;
                func_8024db34(work->eff[i], center.x + dx * 0.5f, bboxMax.y + dy * 0.5f, center.z + dz * 0.5f);
            }
            else
            {
                f32 dx = camDir.x * size.x;
                f32 dy = camDir.y * size.y;
                f32 dz = camDir.z * size.z;
                func_8024db34(work->eff[i], center.x + dx * 0.5f, bboxMax.y + dy * 0.5f, center.z + dz * 0.5f);
            }
        }
    }

    work = (SearchRevealWork *) entry->tempU[2];
    camGetPtr(CAM_ID_2D)->flag |= 0x4000;

    switch (entry->tempS[0])
    {
        case 0:
        {
            s32 msec = (s32) OSTicksToMilliseconds(entry->lifetime - *(OSTime *) &entry->unknown_0x18c[4]);
            if (msec < 600)
            {
                u8 c = (u8) (s32) intplGetValue(11, 0.0f, 255.0f, msec, 600);
                work->color.r = work->color.g = work->color.b = c;
                work->color.a = 0xff;
            }
            else
            {
                GXColor col = { 0xff, 0xff, 0xff, 0xff };
                work->color = col;
                *(OSTime *) &entry->unknown_0x18c[4] = entry->lifetime;
                entry->tempS[0]++;
            }
            GXColor col = work->color;
            mapGrpSetColor(name, &col);
            mapGrpFlagOff(false, name, 0x2000);
            break;
        }
        case 1:
            *(OSTime *) &entry->unknown_0x18c[4] = entry->lifetime;
            entry->tempS[0]++;
            break;
        case 2:
        {
            s32 msec = (s32) OSTicksToMilliseconds(entry->lifetime - *(OSTime *) &entry->unknown_0x18c[4]);
            if (msec < 1500)
            {
                u8 c = (u8) (s32) intplGetValue(11, 255.0f, 0.0f, msec, 1500);
                work->color.r = work->color.g = work->color.b = c;
                work->color.a = 0xff;
            }
            else
            {
                *(void **) mapObj->unknown_0x140 = NULL;
                func_800ee290(mapObj->firstChild, NULL);
                mapGrpFlagOn(false, name, 0x80);
                for (s32 i = 0; i < 3; i++)
                {
                    effSoftDelete(work->eff[i]);
                }
                GXColor col = { 0xff, 0xff, 0xff, 0xff };
                mapGrpSetColor(name, &col);
                mapGrpFlagOff(false, name, 0x2000);
                __memFree(1, work);
                camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                return EVT_RET_CONTINUE;
            }
            GXColor col = work->color;
            mapGrpSetColor(name, &col);
            mapGrpFlagOff(false, name, 0x2000);
            break;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_8024ace4(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    func_8024a5e8();
    return EVT_RET_CONTINUE;
}

s32 func_8024ad08(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(entry, entry->pCurData[0]) != 0)
    {
        func_80243abc();
    }
    else
    {
        func_80243aa8();
    }
    return EVT_RET_CONTINUE;
}

}
