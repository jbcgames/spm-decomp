#define spsndSFXOn_3D _unused_spsndSFXOn_3D

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

#undef spsndSFXOn_3D

extern "C" {

extern u8 * lbl_80f65bd0;
extern s32 lbl_80f65bd4;
extern s32 lbl_80f65bdc;
extern f32 lbl_80e58b00[];

extern void * evtNpcNameToPtr(EvtEntry * entry, const char * name);
extern u8 * npcGetPartById(void * npc, s32 id);
extern void func_801c8d48(void * npc);
extern s32 irand(s32 max);
extern u8 * animPoseGetAnimPosePtr(s32 id);
extern u64 animTimeGetTime(s32 group);
extern void sincosf(f32 x, f32 * s, f32 * c);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);

extern void func_80ca6880(void * p);
extern void * func_80ca68f8(void * a, s32 b);
extern void func_80ca6178(void * a, void * b, void * c);
extern void func_80ca804c(void * p);
extern void func_80ca6360(void * p, f32 dt);
extern void func_80ca69a4(void * p);
extern void func_80ca7048(s32 val);

s32 func_80c9fff8(EvtEntry * entry, bool isFirstCall);
s32 func_80ca00c0(EvtEntry * entry, bool isFirstCall);
s32 func_80ca01c0(EvtEntry * entry, bool isFirstCall);
s32 func_80ca0360(EvtEntry * entry, bool isFirstCall);
s32 func_80ca0454(EvtEntry * entry, bool isFirstCall);
s32 func_80ca048c(EvtEntry * entry, bool isFirstCall);
s32 func_80ca04c4(EvtEntry * entry, bool isFirstCall);
s32 func_80ca04fc(EvtEntry * entry, bool isFirstCall);
s32 func_80ca0518(EvtEntry * entry, bool isFirstCall);
s32 func_80ca052c(EvtEntry * entry, bool isFirstCall);
s32 func_80ca0560(EvtEntry * entry, bool isFirstCall);
s32 func_80ca0598(EvtEntry * entry, bool isFirstCall);
void func_80ca0654(u8 * npc, s32 unused, u8 * arg2);
s32 func_80ca0828(EvtEntry * entry, bool isFirstCall);

s32 func_80c9fff8(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    void * npc1 = evtNpcNameToPtr(entry, name1);
    u8 * npc2 = (u8 *)evtNpcNameToPtr(entry, name2);
    *(s32 *)(npc2 + 0x304) = 2;
    *(s32 *)(npc2 + 0x30c) = 2;
    *(void **)(npc2 + 0x310) = npc1;
    *(u32 *)(npc2 + 0x398) |= 0x20;
    *(s32 *)(npc2 + 0x300) = 4;
    *(s32 *)(npc2 + 0x314) = 6;
    *(s32 *)(npc2 + 0x42c) = 0;
    *(s32 *)(npc2 + 0x428) = 0;
    *(s32 *)(npc2 + 0x41c) = 0;
    *(s32 *)(npc2 + 0x418) = 0;
    *(s32 *)(npc2 + 0x338) = -1;
    *(s32 *)(npc2 + 0x33c) = -1;
    func_801c8d48(npc2);
    return EVT_RET_CONTINUE;
}

s32 func_80ca00c0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 v0 = evtGetValue(entry, args[0]);
    s32 v1 = evtGetValue(entry, args[1]);
    EvtVar a2 = args[2];
    EvtVar a3 = args[3];
    u8 * w = lbl_80f65bd0;
    if (*(s32 *)(w + 4) == 0)
    {
        *(s32 *)(w + 0xc0) = 0;
        evtSetValue(entry, a2, v0);
        evtSetValue(entry, a3, v1);
    }
    else if (*(s32 *)(w + 0xc0) <= 0)
    {
        *(s32 *)(w + 0xc0) = 1;
        evtSetValue(entry, a2, v1);
        evtSetValue(entry, a3, v0);
    }
    else
    {
        *(s32 *)(w + 0xc0) = 0;
        evtSetValue(entry, a2, v0);
        evtSetValue(entry, a3, v1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80ca01c0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    u8 * npc = (u8 *)evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, entry->pCurData[0]));
    u8 * part = npcGetPartById(npc, 1);
    *(u32 *)(npc + 0x88) &= ~0x80;
    *(u32 *)(part + 0x98) |= 0x80;
    s32 res = 1;
    if (*(s32 *)(lbl_80f65bd0 + 0x30) > 2)
    {
        if (*(s32 *)(lbl_80f65bd0 + 0x30) >= 100)
        {
            res = 10;
        }
        else if (*(s32 *)(lbl_80f65bd0 + 0x30) == 99)
        {
            res = 7;
        }
        else if (*(s32 *)(lbl_80f65bd0 + 0x30) == 98)
        {
            res = 5;
        }
        else
        {
            s32 weights[5] = { 40, 0, 0, 0, 0 };
            if (*(s32 *)(lbl_80f65bd0 + 0x30) >= 3)
            {
                weights[1] = *(s32 *)(lbl_80f65bd0 + 0x30) + 10;
                if (weights[1] > 50)
                {
                    weights[1] = 50;
                }
            }
            if (*(s32 *)(lbl_80f65bd0 + 0x30) >= 11)
            {
                weights[2] = *(s32 *)(lbl_80f65bd0 + 0x30);
                if (weights[2] > 60)
                {
                    weights[2] = 60;
                }
            }
            if (*(s32 *)(lbl_80f65bd0 + 0x30) >= 21)
            {
                weights[3] = *(s32 *)(lbl_80f65bd0 + 0x30) - 10;
                if (weights[3] > 70)
                {
                    weights[3] = 70;
                }
            }
            if (*(s32 *)(lbl_80f65bd0 + 0x30) >= 31)
            {
                weights[4] = *(s32 *)(lbl_80f65bd0 + 0x30) - 20;
            }
            s32 sum = 0;
            for (s32 i = 0; i < 5; i++) sum += weights[i];
            s32 r = irand(sum - 1);
            s32 i;
            for (i = 0; i < 5; i++)
            {
                r -= weights[i];
                if (r < 0)
                {
                    break;
                }
            }
            if (i >= 5)
            {
                i = 0;
            }
            res = i + 1;
        }
    }
    *(s32 *)(lbl_80f65bd0 + 0xb4) = res;
    return EVT_RET_CONTINUE;
}

s32 func_80ca0360(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    *(s32 *)(lbl_80f65bd0 + 0xb4) = 1;
    for (s32 i = 0; i < 10; i++)
    {
        *(s32 *)(lbl_80f65bd0 + 0x64 + i * 4) = 0;
    }
    *(s32 *)(lbl_80f65bd0 + 0xc98) = 0;
    for (s32 i = 0; i < 10; i++)
    {
        *(f32 *)(*(u8 **)(lbl_80f65bd0 + 0x3c + i * 4) + 0x650) = 1.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80ca0454(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    evtSetValue(entry, entry->pCurData[0], *(s32 *)(lbl_80f65bd0 + 0x10));
    return EVT_RET_CONTINUE;
}

s32 func_80ca048c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    *(s32 *)(lbl_80f65bd0 + 0x10) = evtGetValue(entry, entry->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 func_80ca04c4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    evtSetValue(entry, entry->pCurData[0], *(s32 *)(lbl_80f65bd0 + 0x30));
    return EVT_RET_CONTINUE;
}

s32 func_80ca04fc(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    (*(s32 *)(lbl_80f65bd0 + 0x30))++;
    return EVT_RET_CONTINUE;
}

s32 func_80ca0518(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    lbl_80f65bdc = 1;
    return EVT_RET_CONTINUE;
}

s32 func_80ca052c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bdc);
    return EVT_RET_CONTINUE;
}

s32 func_80ca0560(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    evtSetValue(entry, entry->pCurData[0], *(s32 *)(lbl_80f65bd0 + 0xb4));
    return EVT_RET_CONTINUE;
}

s32 func_80ca0598(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    if (isFirstCall)
    {
        func_80ca6880(lbl_80f65bd0 + 0x394);
        u8 * w = lbl_80f65bd0;
        void * p = func_80ca68f8(*(void **)(w + 0x2f0), 2);
        func_80ca6178(w + 0x394, *(void **)(w + 0x2f0), p);
        func_80ca804c(lbl_80f65bd0 + 0xc3c);
    }
    func_80ca6360(lbl_80f65bd0 + 0x394, *(f32 *)(lbl_80f65bd0 + 0x28));
    if (*(s32 *)(lbl_80f65bd0 + 0x39c) == 7)
    {
        func_80ca69a4(func_80ca68f8(*(void **)(lbl_80f65bd0 + 0x2f0), 2));
        func_80ca6880(lbl_80f65bd0 + 0x394);
        return EVT_RET_CONTINUE;
    }
    return 0;
}

void func_80ca0654(u8 * npc, s32 unused, u8 * arg2)
{
    (void)unused;
    f32 dist = 29.0f;
    u8 * part;
    switch (*(s32 *)(npc + 0x49c))
    {
        case 0x1cb:
            part = npcGetPartById(npc, 2);
            break;
        case 0x1cc:
            part = npcGetPartById(npc, 2);
            break;
        case 0x1cd:
            part = npcGetPartById(npc, 3);
            dist = 45.0f;
            break;
        default:
            part = npcGetPartById(npc, 2);
            break;
    }
    if (*(s32 *)(arg2 + 0xc8) != 0x13)
    {
        *(u32 *)(part + 0x2c) |= 1;
        return;
    }
    u8 * ap = animPoseGetAnimPosePtr(*(s32 *)arg2);
    u64 dt = animTimeGetTime(*(s32 *)(ap + 0xc)) - *(u64 *)(ap + 0x18);
    s32 frame = (s32)(60.0f * (0.001f * (f32)dt));
    frame++;
    if (frame < 0)
    {
        frame = 0;
    }
    if (frame > 9)
    {
        frame = 9;
    }
    f32 s, c;
    sincosf(lbl_80e58b00[frame], &s, &c);
    *(f32 *)(part + 0x20) = 2.0f;
    *(f32 *)(part + 0x24) = 23.0f;
    *(f32 *)(part + 0x28) = 0.0f;
    *(f32 *)(part + 0x20) += dist * s;
    *(f32 *)(part + 0x24) += -dist * c;
    if (frame == 7)
    {
        spsndSFXOn_3D("SFX_F_HAMMER_HIT1", (Vec3 *)(npc + 0x2a0));
        func_80ca7048(100);
    }
    *(u32 *)(part + 0x2c) &= ~1;
}

s32 func_80ca0828(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bd4);
    return EVT_RET_CONTINUE;
}

}
