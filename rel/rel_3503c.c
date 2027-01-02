#define gp _unused_gp
#define camGetPtr _unused_camGetPtr
#define marioGetPtr _unused_marioGetPtr
#define npcNameToPtr _unused_npcNameToPtr
#define evtNpcNameToPtr_NoAssert _unused_evtNpcNameToPtr_NoAssert
#define effNameToPtr _unused_effNameToPtr
#define effSetName _unused_effSetName
#define spsndCheckBgmPlaying _unused_spsndCheckBgmPlaying
#define intplGetValue _unused_intplGetValue
#define memcpy _unused_memcpy
#define strcmp _unused_strcmp
#define sin _unused_sin
#define fabs _unused_fabs

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef gp
#undef camGetPtr
#undef marioGetPtr
#undef npcNameToPtr
#undef evtNpcNameToPtr_NoAssert
#undef effNameToPtr
#undef effSetName
#undef spsndCheckBgmPlaying
#undef intplGetValue
#undef memcpy
#undef strcmp
#undef sin
#undef fabs

extern "C" {

extern u8 * gp;
extern s32 lbl_80f65800;
extern f32 lbl_80f65804;
extern u8 lbl_80f65808[0x60];
extern u8 lbl_8042a988[0x60];

extern void * evtNpcNameToPtr_NoAssert(EvtEntry * entry, const char * name);
extern f64 sin(f64 x);
extern s32 spsndCheckBgmPlaying(s32 id);
extern void func_8023d218(s32 id, u16 rate);
extern void * func_80094e44(s32 a, f32 x, f32 y, f32 z);
extern void effSetName(void * eff, const char * name);
extern void func_800953e0(void * eff, s32 a, s32 b, s32 c, s32 d);
extern void * effNameToPtr(const char * name);
extern void func_80095244(void * eff, f32 x, f32 y, f32 z);
extern void func_80095258(void * eff, f32 * x, f32 * y, f32 * z);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
extern void func_80095444(void * eff, s32 val);
extern void func_800952fc(void * eff, f32 val);
extern void * func_8009a45c(f32 x, f32 y, f32 z);
extern void func_8009a6e4(void * eff, s32 a, const char * name);
extern void func_8009a6f0(void * eff, s32 val);
extern void * func_8009ad28(s32 a, f32 x, f32 y, f32 z);
extern void * func_800b357c(s32 a, f32 x, f32 y, f32 z);
extern void * memcpy(void * dst, const void * src, u32 n);
extern void * npcNameToPtr(const char * name);
extern void func_80043b90(s32 poseId);
extern void func_80043ca4(s32 poseId);
extern void * marioGetPtr(void);
extern s32 strcmp(const char * a, const char * b);
extern void * camGetPtr(s32 id);
extern f32 func_801318f8(void);

s32 func_80c7a938(EvtEntry * entry, bool isFirstCall);
s32 func_80c7a9dc(EvtEntry * entry, bool isFirstCall);
s32 func_80c7ab1c(EvtEntry * entry, bool isFirstCall);
s32 func_80c7ab78(EvtEntry * entry, bool isFirstCall);
s32 func_80c7ac04(EvtEntry * entry, bool isFirstCall);
s32 func_80c7acb0(EvtEntry * entry, bool isFirstCall);
s32 func_80c7ad34(EvtEntry * entry, bool isFirstCall);
s32 func_80c7af64(EvtEntry * entry, bool isFirstCall);
s32 func_80c7afc8(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b034(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b078(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b0f0(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b128(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b1e4(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b288(EvtEntry * entry, bool isFirstCall);
s32 func_80c7b2f8(EvtEntry * entry, bool isFirstCall);
const char * func_80c7b35c(const char * name);
s32 func_80c7b3cc(EvtEntry * entry, bool isFirstCall);

s32 func_80c7a938(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    u8 * npc = (u8 *)evtNpcNameToPtr_NoAssert(entry, "me");
    if (npc != NULL)
    {
        f32 s = (f32)sin((f32)*(u32 *)(gp + 0x14) / 20.0f);
        *(f32 *)(npc + 0x2a4) += (s / 2.0f) / 3.0f;
    }
    return 2;
}

s32 func_80c7a9dc(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    if (isFirstCall)
    {
        lbl_80f65800 = 0x5622;
        lbl_80f65804 = 0.0f;
    }
    if (!spsndCheckBgmPlaying(1))
    {
        return 2;
    }
    f32 s = (f32)sin(lbl_80f65804);
    f32 cur = (f32)lbl_80f65800;
    f32 next = cur - (22050.0f / (2000.0f / (1000.0f / (f32)*(s32 *)(gp + 4))) - 100.0f * s);
    lbl_80f65804 += 0.1f;
    lbl_80f65800 = (s32)next;
    if (lbl_80f65800 < 100)
    {
        lbl_80f65800 = 100;
    }
    func_8023d218(1, (u16)lbl_80f65800);
    if (lbl_80f65800 <= 100)
    {
        return 2;
    }
    return 0;
}

s32 func_80c7ab1c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    void * eff = func_80094e44(0x10, 0.0f, 0.0f, 0.0f);
    effSetName(eff, name);
    return 2;
}

s32 func_80c7ab78(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    void * eff = func_80094e44(type, 0.0f, 0.0f, 0.0f);
    func_800953e0(eff, 0, 0, 1, 0);
    effSetName(eff, name);
    return 2;
}

s32 func_80c7ac04(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    void * eff = effNameToPtr(name);
    func_80095244(eff, x, y, z);
    return 2;
}

s32 func_80c7acb0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    void * eff = effNameToPtr(name);
    f32 x, y, z;
    func_80095258(eff, &x, &y, &z);
    evtSetFloat(entry, args[1], x);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], z);
    return 2;
}

s32 func_80c7ad34(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    f32 h = evtGetFloat(entry, args[4]);
    s32 dur = evtGetValue(entry, args[5]);
    void * eff = effNameToPtr(name);
    f32 curX, curY, curZ;
    if (isFirstCall)
    {
        func_80095258(eff, &curX, &curY, &curZ);
        *(f32 *)((u8 *)entry + 0x80) = curX;
        f32 sy = curY;
        *(f32 *)((u8 *)entry + 0x84) = sy;
        *(f32 *)((u8 *)entry + 0x88) = curZ;
        *(u64 *)((u8 *)entry + 0x190) = *(u64 *)((u8 *)entry + 0x0);
        f32 a = -4.0f * h;
        *(f32 *)((u8 *)entry + 0x78) = a;
        *(f32 *)((u8 *)entry + 0x7c) = (y - sy) - a;
    }
    s32 elapsed = (s32)((*(u32 *)((u8 *)entry + 0x4) - *(u32 *)((u8 *)entry + 0x194)) / ((*(u32 *)0x800000f8 >> 2) / 1000));
    if (elapsed < dur)
    {
        f32 t = (f32)elapsed / (f32)dur;
        curX = intplGetValue(0, *(f32 *)((u8 *)entry + 0x80), x, elapsed, dur);
        curZ = intplGetValue(0, *(f32 *)((u8 *)entry + 0x88), z, elapsed, dur);
        curY = *(f32 *)((u8 *)entry + 0x84) + t * (*(f32 *)((u8 *)entry + 0x7c) + *(f32 *)((u8 *)entry + 0x78) * t);
        func_80095244(eff, curX, curY, curZ);
        return 0;
    }
    func_80095244(eff, x, y, z);
    return 2;
}

s32 func_80c7af64(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    void * eff = effNameToPtr(name);
    func_80095444(eff, val);
    return 2;
}

s32 func_80c7afc8(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    void * eff = effNameToPtr(name);
    func_800952fc(eff, val);
    return 2;
}

s32 func_80c7b034(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    void * eff = effNameToPtr(name);
    func_800953e0(eff, 1, 0, 0, 0);
    return 2;
}

s32 func_80c7b078(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    void * eff = func_8009a45c(0.0f, 0.0f, 0.0f);
    func_8009a6e4(eff, *(s32 *)((u8 *)entry + 0x158), name);
    effSetName(eff, name);
    return 2;
}

s32 func_80c7b0f0(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    const char * name = (const char *)evtGetValue(entry, entry->pCurData[0]);
    void * eff = effNameToPtr(name);
    func_8009a6f0(eff, 0);
    return 2;
}

s32 func_80c7b128(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    f32 x = evtGetFloat(entry, args[2]);
    f32 y = evtGetFloat(entry, args[3]);
    f32 z = evtGetFloat(entry, args[4]);
    void * eff = func_8009ad28(type, x, y, z);
    effSetName(eff, name);
    return 2;
}

s32 func_80c7b1e4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    void * eff = func_800b357c(0, x, y, z);
    effSetName(eff, name);
    return 2;
}

s32 func_80c7b288(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    memcpy(lbl_80f65808, lbl_8042a988, 0x60);
    *(s32 *)(lbl_80f65808 + 0x10) = 1;
    evtSetValue(entry, args[0], (s32)lbl_80f65808);
    return 2;
}

s32 func_80c7b2f8(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    s32 flag = evtGetValue(entry, entry->pCurData[0]);
    u8 * npc = (u8 *)npcNameToPtr("jigen");
    if (flag != 0)
    {
        func_80043b90(*(s32 *)(npc + 0x44));
    }
    else
    {
        func_80043ca4(*(s32 *)(npc + 0x44));
    }
    return 2;
}

const char * func_80c7b35c(const char * name)
{
    u8 * mario = (u8 *)marioGetPtr();
    if ((s32)*(u8 *)(mario + 0x38) != 1)
    {
        return name;
    }
    if (strcmp(name, "S_1") != 0)
    {
        return name;
    }
    return "S_1B";
}

s32 func_80c7b3cc(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    u8 * cam = (u8 *)camGetPtr(5);
    u8 * mario = (u8 *)marioGetPtr();
    f32 y = 170.0f + *(f32 *)(cam + 0x160);
    if (y > 525.0f)
    {
        y = 525.0f;
    }
    f32 top = y + *(f32 *)(cam + 0xf4);
    f32 bot = y + *(f32 *)(cam + 0xf0);
    f32 mh = func_801318f8();
    f32 my = *(f32 *)(mario + 0x60);
    if (!(my + mh < top))
    {
        if (bot < my)
        {
        }
        else
        {
            y += (f32)__fabsf((my + mh) - top);
        }
    }
    evtSetFloat(entry, args[0], y);
    return 2;
}

}
