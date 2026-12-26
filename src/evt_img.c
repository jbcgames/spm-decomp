#define animPoseSetFlagF0On _hdr_animPoseSetFlagF0On
#define animPoseSetMaterialEvtColor _hdr_animPoseSetMaterialEvtColor
#define animTimeGetTime _hdr_animTimeGetTime
#define offscreenNameToId _hdr_offscreenNameToId
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/os.h>
#undef animPoseSetFlagF0On
#undef animPoseSetMaterialEvtColor
#undef animTimeGetTime
#undef offscreenNameToId

extern "C" {

typedef struct
{
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
} RenderModeObj;

typedef struct
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 y;
    /* 0x08 */ u8 unknown_0x8[0x10 - 0x8];
    /* 0x10 */ s32 offscreenId;
    /* 0x14 */ s32 field_0x14;
    /* 0x18 */ s32 field_0x18;
    /* 0x1C */ u8 unknown_0x1c[0x40 - 0x1c];
    /* 0x40 */ s32 field_0x40;
} ImgCapture;

typedef struct
{
    /* 0x000 */ ImgCapture captures[3];
    /* 0x0CC */ u32 flags;
    /* 0x0D0 */ u8 unknown_0xd0[0xe4 - 0xd0];
    /* 0x0E4 */ u16 width;
    /* 0x0E6 */ u16 height;
    /* 0x0E8 */ f32 posX;
    /* 0x0EC */ f32 posY;
    /* 0x0F0 */ u8 unknown_0xf0[0xfc - 0xf0];
    /* 0x0FC */ f32 field_0xfc;
    /* 0x100 */ u8 unknown_0x100[0x104 - 0x100];
    /* 0x104 */ s32 paperPoseId;
    /* 0x108 */ const char * paperAnim;
    /* 0x10C */ u8 unknown_0x10c[0x110 - 0x10c];
    /* 0x110 */ OSTime animStartTime;
    /* 0x118 */ f32 animProgress;
    /* 0x11C */ u8 unknown_0x11c[0x150 - 0x11c];
    /* 0x150 */ s32 field_0x150;
    /* 0x154 */ s32 field_0x154;
} ImgEntry;

RenderModeObj * DEMOGetRenderModeObj(void);
s32 offscreenNameToId(const char * name);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseSetMaterialEvtColor(s32 id, GXColor color);
OSTime animTimeGetTime(s32 type);
void func_80076c8c(const char * name, s32 type);
ImgEntry * func_8007706c(const char * name, s32 type);
void func_80077178(ImgEntry * img);
void func_80077188(ImgEntry * img, s32 type);

s32 evt_img_entry(EvtEntry * entry, bool isFirstCall);
s32 evt_img_set_position(EvtEntry * entry, bool isFirstCall);
s32 evt_img_set_paper(EvtEntry * entry, bool isFirstCall);
s32 evt_img_set_paper_anim(EvtEntry * entry, bool isFirstCall);
s32 evt_img_alloc_capture(EvtEntry * entry, bool isFirstCall);
s32 evt_img_free_capture(EvtEntry * entry, bool isFirstCall);
s32 evt_img_clear_virtual_space(EvtEntry * entry, bool isFirstCall);
s32 evt_img_release(EvtEntry * entry, bool isFirstCall);
s32 evt_img_wait_animend(EvtEntry * entry, bool isFirstCall);
s32 func_800ec998(EvtEntry * entry, bool isFirstCall);
s32 func_800eca64(EvtEntry * entry, bool isFirstCall);
s32 func_800ecae0(EvtEntry * entry, bool isFirstCall);
s32 func_800ecb5c(EvtEntry * entry, bool isFirstCall);
s32 func_800ecbd8(EvtEntry * entry, bool isFirstCall);

s32 evt_img_entry(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(entry, entry->pCurData[0]);
    func_80076c8c(name, *(s32 *) gp->unknown_0xc4 != 0);
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_position(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    img->posX = x;
    img->posY = y;
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_paper(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    const char * paperName = (const char *) evtGetValue(entry, args[1]);
    s32 type = *(s32 *) gp->unknown_0xc4 != 0;
    ImgEntry * img = func_8007706c(name, type);
    img->paperPoseId = animPaperPoseGetId(paperName, type);
    img->animStartTime = animTimeGetTime(type);
    animPoseSetFlagF0On(img->paperPoseId, 0x60000000);
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_paper_anim(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    const char * animName = (const char *) evtGetValue(entry, args[1]);
    s32 type = *(s32 *) gp->unknown_0xc4 != 0;
    ImgEntry * img = func_8007706c(name, type);
    img->paperAnim = animName;
    img->animStartTime = animTimeGetTime(type);
    return EVT_RET_CONTINUE;
}

s32 evt_img_alloc_capture(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 idx = evtGetValue(entry, args[1]);
    const char * ofsName = (const char *) evtGetValue(entry, args[2]);
    s32 a3 = evtGetValue(entry, args[3]);
    s32 x = evtGetValue(entry, args[4]);
    s32 y = evtGetValue(entry, args[5]);
    s32 w = evtGetValue(entry, args[6]);
    s32 h = evtGetValue(entry, args[7]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    ImgCapture * cap = &img->captures[idx];
    s32 ofsId;
    if (ofsName != NULL)
    {
        ofsId = offscreenNameToId(ofsName);
    }
    else
    {
        ofsId = -1;
    }

    if (cap->flags & 4)
    {
        return EVT_RET_CONTINUE;
    }

    x -= x & 1;
    y -= y & 1;
    w += w & 1;
    h += h & 1;

    for (s32 i = 0; i < 3; i++)
    {
        if (i != idx && (img->captures[i].flags & 4))
        {
            if (img->width != (u16) w || img->height != (u16) h)
            {
                return EVT_RET_CONTINUE;
            }
        }
    }

    if (x == 0 && y == 0 && w == 0 && h == 0 && ofsId != -1)
    {
        img->width = 0;
        img->height = 0;
        cap->x = 0;
        cap->y = 0;
        if (idx == 2)
        {
            cap->field_0x14 = 0x27;
            cap->field_0x18 = 1;
        }
        else
        {
            cap->field_0x14 = 6;
            cap->field_0x18 = 6;
        }
        img->flags |= 4;
    }
    else
    {
        if (x < 0 || y < 0 || w <= 0 || h <= 0 ||
            x + w > DEMOGetRenderModeObj()->fbWidth ||
            y + h > DEMOGetRenderModeObj()->efbHeight)
        {
            return EVT_RET_CONTINUE;
        }
        img->width = (u16) w;
        img->height = (u16) h;
        cap->x = (u16) x;
        cap->y = (u16) y;
        if (idx == 2)
        {
            cap->field_0x14 = 0x27;
            cap->field_0x18 = 1;
        }
        else
        {
            cap->field_0x14 = 6;
            cap->field_0x18 = 6;
        }
    }

    cap->offscreenId = ofsId;
    cap->flags = 0x14;
    cap->field_0x40 = a3;
    if (a3 != 0)
    {
        cap->flags |= 0x100;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_img_free_capture(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 flag = evtGetValue(entry, args[1]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    if (flag != 0)
    {
        img->flags &= ~2;
    }
    else
    {
        img->flags |= 2;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_img_clear_virtual_space(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(entry, entry->pCurData[0]);
    func_80077178(func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0));
    return EVT_RET_CONTINUE;
}

s32 evt_img_release(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(entry, entry->pCurData[0]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    func_80077188(img, *(s32 *) gp->unknown_0xc4 != 0);
    return EVT_RET_CONTINUE;
}

s32 evt_img_wait_animend(EvtEntry * entry, bool isFirstCall)
{
    const char * name = (const char *) evtGetValue(entry, entry->pCurData[0]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    if (isFirstCall)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    if (img->animProgress < 1.0f)
    {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ec998(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    u8 r = (u8) evtGetValue(entry, args[1]);
    u8 g = (u8) evtGetValue(entry, args[2]);
    u8 b = (u8) evtGetValue(entry, args[3]);
    u8 a = (u8) evtGetValue(entry, args[4]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    animPoseSetFlagF0On(img->paperPoseId, 0x2000);
    animPoseSetMaterialEvtColor(img->paperPoseId, (GXColor) { r, g, b, a });
    return EVT_RET_CONTINUE;
}

s32 func_800eca64(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    img->field_0xfc = val;
    return EVT_RET_CONTINUE;
}

s32 func_800ecae0(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    img->field_0x150 = val;
    return EVT_RET_CONTINUE;
}

s32 func_800ecb5c(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    img->field_0x154 = val;
    return EVT_RET_CONTINUE;
}

s32 func_800ecbd8(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *) evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32) evtGetValue(entry, args[2]);
    ImgEntry * img = func_8007706c(name, *(s32 *) gp->unknown_0xc4 != 0);
    if (on != 0)
    {
        img->flags |= mask;
    }
    else
    {
        img->flags &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

}
