#include <common.h>
#include <msl/stdio.h>
#include <msl/string.h>
#define GXSetChanMatColor _hdr_GXSetChanMatColor
#define GXSetLineWidth _hdr_GXSetLineWidth
#define PSVECDistance _hdr_PSVECDistance
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#define mapSetFog _hdr_mapSetFog
#define mapSetBlend _hdr_mapSetBlend
#define mapSetBlend2 _hdr_mapSetBlend2
#define mapSetColor _hdr_mapSetColor
#define mapObjSetColor _hdr_mapObjSetColor
#define mapGrpSetColor _hdr_mapGrpSetColor
#include <spm/mapdrv.h>
#undef mapSetFog
#undef mapSetBlend
#undef mapSetBlend2
#undef mapSetColor
#undef mapObjSetColor
#undef mapGrpSetColor
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#undef GXSetChanMatColor
#undef GXSetLineWidth
#include <wii/mtx.h>
#undef PSVECDistance

extern "C" {

void mapSetFog(s32 groupId, s32 type, GXColor colour, f32 startZ, f32 endZ);
void mapSetBlend(GXColor colour);
void mapSetBlend2(GXColor colour);
void mapSetColor(GXColor colour);
void mapObjSetColor(const char * name, GXColor colour);
void mapGrpSetColor(const char * name, GXColor colour);
void mapObjSetOffScreen(const char * objName, const char * ofsName);
void mapGrpSetOffScreen(const char * objName, const char * ofsName);
void GXSetChanMatColor(s32 channel, GXColor colour);
void GXSetLineWidth(u8 width, s32 texOffsets);
f32 PSVECDistance(const Vec3 * a, const Vec3 * b);

static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z)
{
    *(volatile f32 *) 0xCC008000 = x;
    *(volatile f32 *) 0xCC008000 = y;
    *(volatile f32 *) 0xCC008000 = z;
}

#define EVT_FLOAT(val) ((s32)((val) * 1024.0f) - 240000000)

typedef struct
{
    /* 0x00 */ u16 flags;
    /* 0x04 */ const char * namePrefix;
    /* 0x08 */ s32 startIdx;
    /* 0x0C */ s32 endIdx;
    /* 0x10 */ u8 lineWidth;
    /* 0x14 */ f32 speed;
    /* 0x18 */ f32 progress;
    /* 0x1C */ s32 pointCount;
    /* 0x20 */ s32 curSeg;
    /* 0x24 */ Vec3 * points;
    /* 0x28 */ GXColor color;
} EvtMapLineWork;

s32 evt_mapobj_trans(EvtEntry * entry, bool isFirstCall);
s32 evt_mapobj_rotate(EvtEntry * entry, bool isFirstCall);
s32 func_800ed7f8(EvtEntry * entry, bool isFirstCall);
s32 evt_map_set_fog(EvtEntry * entry, bool isFirstCall);
s32 evt_map_fog_onoff(EvtEntry * entry, bool isFirstCall);
s32 func_800ed9b0(EvtEntry * entry, bool isFirstCall);
s32 func_800eda74(EvtEntry * entry, bool isFirstCall);
s32 func_800edab4(EvtEntry * entry, bool isFirstCall);
s32 evt_mapobj_color(EvtEntry * entry, bool isFirstCall);
s32 evt_map_playanim(EvtEntry * entry, bool isFirstCall);
s32 func_800edca8(EvtEntry * entry, bool isFirstCall);
s32 evt_map_checkanim(EvtEntry * entry, bool isFirstCall);
s32 func_800edd50(EvtEntry * entry, bool isFirstCall);
s32 func_800eddb4(EvtEntry * entry, bool isFirstCall);
s32 evt_map_set_playrate(EvtEntry * entry, bool isFirstCall);
s32 func_800ede70(EvtEntry * entry, bool isFirstCall);
s32 func_800edec8(EvtEntry * entry, bool isFirstCall);
s32 evt_mapobj_flag_onoff(EvtEntry * entry, bool isFirstCall);
s32 evt_mapobj_flag4_onoff(EvtEntry * entry, bool isFirstCall);
s32 func_800ee0b4(EvtEntry * entry, bool isFirstCall);
s32 func_800ee13c(EvtEntry * entry, bool isFirstCall);
s32 evt_mapobj_get_position(EvtEntry * entry, bool isFirstCall);
void func_800ee290(MapObj * obj, s32 val);
s32 func_800ee51c(EvtEntry * entry, bool isFirstCall);
s32 evt_mapdisp_onoff(EvtEntry * entry, bool isFirstCall);
void func_800ee59c(MapObj * obj, s32 mode, s32 noSiblings);
s32 evt_mapobj_blendmode(EvtEntry * entry, bool isFirstCall);
void func_800ee9f4(MapObj * obj, s32 val, s32 noSiblings);
s32 func_800eec8c(EvtEntry * entry, bool isFirstCall);
void func_800eee68(s32 camId, void * param);
s32 func_800ef198(EvtEntry * entry, bool isFirstCall);

s32 evt_mapobj_trans(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    mapObjTranslate(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_rotate(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    mapObjRotate(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_800ed7f8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    mapObjScale(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_map_set_fog(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 groupId = evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 startZ = evtGetFloat(entry, args[2]);
    f32 endZ = evtGetFloat(entry, args[3]);
    s32 r = evtGetValue(entry, args[4]);
    s32 g = evtGetValue(entry, args[5]);
    s32 b = evtGetValue(entry, args[6]);
    mapSetFog(groupId, type, (GXColor) { (u8) r, (u8) g, (u8) b, 0xFF }, startZ, endZ);
    return EVT_RET_CONTINUE;
}

s32 evt_map_fog_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0)
    {
        mapFogOn();
    }
    else
    {
        mapFogOff();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ed9b0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    s32 r = evtGetValue(entry, args[1]);
    s32 g = evtGetValue(entry, args[2]);
    s32 b = evtGetValue(entry, args[3]);
    s32 a = evtGetValue(entry, args[4]);
    if (type == 0)
    {
        mapSetBlend((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    }
    else
    {
        mapSetBlend2((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eda74(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) == 0)
    {
        mapBlendOff();
    }
    else
    {
        mapBlendOff2();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800edab4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 r = evtGetValue(entry, args[0]);
    s32 g = evtGetValue(entry, args[1]);
    s32 b = evtGetValue(entry, args[2]);
    s32 a = evtGetValue(entry, args[3]);
    mapSetColor((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_color(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    s32 r = evtGetValue(entry, args[2]);
    s32 g = evtGetValue(entry, args[3]);
    s32 b = evtGetValue(entry, args[4]);
    s32 a = evtGetValue(entry, args[5]);
    if (group == 0)
    {
        mapObjSetColor(name, (GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    }
    else
    {
        mapGrpSetColor(name, (GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    }
    return EVT_RET_CONTINUE;
}

s32 evt_map_playanim(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 param2 = evtGetValue(entry, args[1]);
    s32 level = evtGetValue(entry, args[2]);
    mapPlayAnimationLv(name, (u32) param2, level);
    return EVT_RET_CONTINUE;
}

s32 func_800edca8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    mapDeleteAnimation((const char *) evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_map_checkanim(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 finished;
    f32 remaining;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    mapCheckAnimation(name, &finished, &remaining);
    evtSetValue(entry, args[1], finished);
    evtSetValue(entry, args[2], (s32) remaining);
    return EVT_RET_CONTINUE;
}

s32 func_800edd50(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 all = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    if (all != 0)
    {
        mapPauseAnimationAll();
    }
    else
    {
        mapPauseAnimation(name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eddb4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 all = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    if (all != 0)
    {
        mapReStartAnimationAll();
    }
    else
    {
        mapReStartAnimation(name);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_map_set_playrate(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 rate = evtGetFloat(entry, args[1]);
    mapSetPlayRate(name, rate);
    return EVT_RET_CONTINUE;
}

s32 func_800ede70(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 progress = evtGetFloat(entry, args[1]);
    mapSetPlayProgress(name, progress);
    return EVT_RET_CONTINUE;
}

s32 func_800edec8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 duration = mapGetPlayDuration(name);
    evtSetValue(entry, args[1], (s32) duration);
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_flag_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    u32 mask = (u32) args[3];
    if (group == 0)
    {
        if (on == 0)
        {
            mapObjFlagOff(false, name, mask);
        }
        else
        {
            mapObjFlagOn(false, name, mask);
        }
    }
    else
    {
        if (on == 0)
        {
            mapGrpFlagOff(false, name, mask);
        }
        else
        {
            mapGrpFlagOn(false, name, mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_flag4_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    const char * name = (const char *) evtGetValue(entry, args[2]);
    u32 mask = (u32) args[3];
    if (group == 0)
    {
        if (on == 0)
        {
            mapObjFlag4Off(false, name, mask);
        }
        else
        {
            mapObjFlag4On(false, name, mask);
        }
    }
    else
    {
        if (on == 0)
        {
            mapGrpFlag4Off(false, name, mask);
        }
        else
        {
            mapGrpFlag4On(false, name, mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ee0b4(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    const char * objName = (const char *) evtGetValue(entry, args[1]);
    const char * ofsName = (const char *) evtGetValue(entry, args[2]);
    if (group == 0)
    {
        mapObjSetOffScreen(objName, ofsName);
    }
    else
    {
        mapGrpSetOffScreen(objName, ofsName);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ee13c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    const char * objName = (const char *) evtGetValue(entry, args[1]);
    const char * ofsName = (const char *) evtGetValue(entry, args[2]);
    if (group == 0)
    {
        mapObjClearOffScreen(objName, ofsName);
    }
    else
    {
        mapGrpClearOffScreen(objName, ofsName);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_get_position(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    Vec3 pos;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    mapObjGetPos(name, &pos);
    evtSetValue(entry, args[1], EVT_FLOAT(pos.x));
    evtSetValue(entry, args[2], EVT_FLOAT(pos.y));
    evtSetValue(entry, args[3], EVT_FLOAT(pos.z));
    return EVT_RET_CONTINUE;
}

void func_800ee290(MapObj * obj, s32 val)
{
    if (obj == NULL)
    {
        return;
    }
    *(s32 *) ((u8 *) obj + 0x140) = val;
    if (obj->firstChild != NULL)
    {
        func_800ee290(obj->firstChild, val);
    }
    if (obj->nextSibling != NULL)
    {
        func_800ee290(obj->nextSibling, val);
    }
}

s32 func_800ee51c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    MapEntryUnloadCb * cb = (MapEntryUnloadCb *) evtGetValue(entry, args[0]);
    MapWorkGroup * wp = mapGetWork();
    wp->entries[0].unloadCb = cb;
    return EVT_RET_CONTINUE;
}

s32 evt_mapdisp_onoff(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0)
    {
        mapDispOn();
    }
    else
    {
        mapDispOff();
    }
    return EVT_RET_CONTINUE;
}

void func_800ee59c(MapObj * obj, s32 mode, s32 noSiblings)
{
    obj->blendMode = (u8) mode;
    if (obj->firstChild != NULL)
    {
        func_800ee59c(obj->firstChild, mode, 0);
    }
    if (noSiblings == 0 && obj->nextSibling != NULL)
    {
        func_800ee59c(obj->nextSibling, mode, 0);
    }
}

s32 evt_mapobj_blendmode(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    s32 mode = evtGetValue(entry, args[2]);
    MapObj * obj = mapGetMapObj(name);
    if (group == 0)
    {
        obj->blendMode = (u8) mode;
    }
    else
    {
        func_800ee59c(obj, mode, 1);
    }
    return EVT_RET_CONTINUE;
}

void func_800ee9f4(MapObj * obj, s32 val, s32 noSiblings)
{
    obj->unknown_0x9[0] = (u8) val;
    if (obj->firstChild != NULL)
    {
        func_800ee9f4(obj->firstChild, val, 0);
    }
    if (noSiblings == 0 && obj->nextSibling != NULL)
    {
        func_800ee9f4(obj->nextSibling, val, 0);
    }
}

s32 func_800eec8c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 group = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);
    s32 val = evtGetValue(entry, args[2]);
    MapObj * obj = mapGetMapObj(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    if (group == 0)
    {
        obj->unknown_0x9[0] = (u8) val;
    }
    else
    {
        func_800ee9f4(obj, val, 1);
    }
    return EVT_RET_CONTINUE;
}

void func_800eee68(s32 camId, void * param)
{
    EvtMapLineWork * work = (EvtMapLineWork *) param;
    CamEntry * cam = camGetPtr(camId);
    f32 step;
    s32 i;

    GXSetBlendMode(0, 1, 0, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 3, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(4, work->color);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetNumTexGens(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetLineWidth(work->lineWidth, 0);
    GXLoadPosMtxImm(cam->viewMtx, 0);
    GXSetCurrentMtx(0);

    for (i = 0; i < work->curSeg; i++)
    {
        Vec3 * p0 = &work->points[i];
        Vec3 * p1 = &work->points[(u32) (i + 1)];
        f32 dist = PSVECDistance(p0, p1);
        if (0.0f != dist)
        {
            Vec3 v0;
            Vec3 v1;
            step = (1.0f / dist) * work->speed;
            if (i < work->curSeg - 1)
            {
                v0 = *p0;
                v1 = *p1;
            }
            else
            {
                Vec3 tmp;
                v0 = *p0;
                tmp.x = p0->x + work->progress * (p1->x - p0->x);
                tmp.y = p0->y + work->progress * (p1->y - p0->y);
                tmp.z = p0->z + work->progress * (p1->z - p0->z);
                v1 = tmp;
            }
            GXBegin(0xA8, 0, 2);
            GXPosition3f32(v0.x, v0.y, v0.z);
            GXPosition3f32(v1.x, v1.y, v1.z);
        }
    }

    if ((work->flags & 1) == 0)
    {
        if (step <= 0.0f)
        {
            step = 0.5f;
        }
        work->progress += step;
        if (work->progress > 1.0f)
        {
            work->curSeg++;
            if (work->curSeg < work->pointCount)
            {
                work->progress = 0.0f;
            }
            else
            {
                work->progress = 1.0f;
                work->curSeg = work->pointCount - 1;
                work->flags = 1;
            }
        }
    }
}

s32 func_800ef198(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * namePrefix = (const char *) evtGetValue(entry, args[0]);
    s32 startIdx = evtGetValue(entry, args[1]);
    s32 endIdx = evtGetValue(entry, args[2]);
    s32 lineWidth = evtGetValue(entry, args[3]);
    f32 speed = evtGetFloat(entry, args[4]);
    u8 r = (u8) evtGetValue(entry, args[5]);
    u8 g = (u8) evtGetValue(entry, args[6]);
    u8 b = (u8) evtGetValue(entry, args[7]);
    EvtMapLineWork * work;

    if (isFirstCall)
    {
        s32 i;
        char buf[64];
        work = (EvtMapLineWork *) __memAlloc(HEAP_MAP, sizeof(EvtMapLineWork));
        memset(work, 0, sizeof(EvtMapLineWork));
        work->flags = 0;
        work->namePrefix = namePrefix;
        work->startIdx = startIdx;
        work->endIdx = endIdx;
        work->lineWidth = (u8) lineWidth;
        work->speed = (60.0f * speed) / (f32) gp->fps;
        work->progress = 0.0f;
        work->pointCount = work->endIdx - work->startIdx + 1;
        work->curSeg = 0;
        work->points = (Vec3 *) __memAlloc(HEAP_MAP, (u32) work->pointCount * sizeof(Vec3));
        {
            GXColor col = { r, g, b, 0xFF };
            work->color = col;
        }
        for (i = 0; i < work->pointCount; i++)
        {
            sprintf(buf, "%s%d", namePrefix, work->startIdx + i);
            mapObjGetPos(buf, &work->points[i]);
        }
        entry->tempU[0] = (u32) work;
    }

    work = (EvtMapLineWork *) entry->tempU[0];
    if (work->flags & 1)
    {
        __memFree(HEAP_MAP, work->points);
        __memFree(HEAP_MAP, work);
        return EVT_RET_CONTINUE;
    }

    dispEntry(CAM_ID_3D, 4, 0.0f, func_800eee68, work);
    return EVT_RET_BLOCK_WEAK;
}

}
