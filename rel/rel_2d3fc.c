#define mapCheckAnimation _unused_mapCheckAnimation
#define mapPlayAnimationLv _unused_mapPlayAnimationLv
#define sin _unused_sin
#define npcIdToPtr _unused_npcIdToPtr
#define hitCheckFilter _unused_hitCheckFilter
#define intplGetValue _unused_intplGetValue
#define shadowEntry _unused_shadowEntry
#define gp _unused_gp

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef mapCheckAnimation
#undef mapPlayAnimationLv
#undef sin
#undef npcIdToPtr
#undef hitCheckFilter
#undef intplGetValue
#undef shadowEntry
#undef gp

extern "C" {

extern u8 * gp;
extern const char lbl_80cdf43c[];
extern const f32 lbl_80cdf610[];

extern void mapCheckAnimation(const char * name, s32 * a, f32 * b);
extern void mapPlayAnimationLv(const char * name, s32 a, s32 b);
extern f64 sin(f64 x);
extern u8 * npcIdToPtr(s32 id);
extern void * hitCheckFilter(void * filter, f32 * hx, f32 * hy, f32 * hz, f32 * dist, f32 * nx, f32 * ny, f32 * nz, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);
extern void shadowEntry(f32 x, f32 y, f32 z, f32 scale);

void func_80c72cf8(s32 arg0);
s32 func_80c72d5c(EvtEntry * entry, bool isFirstCall);
s32 func_80c72e10(EvtEntry * entry, bool isFirstCall);

void func_80c72cf8(s32 arg0)
{
    switch (arg0)
    {
        case 5:
        {
            s32 a;
            f32 b;
            mapCheckAnimation(lbl_80cdf43c + 0x1c4, &a, &b);
            if (a != 0)
            {
                mapPlayAnimationLv(lbl_80cdf43c + 0x1c4, 0, 0);
            }
            break;
        }
    }
}

s32 func_80c72d5c(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 base = evtGetFloat(entry, (s32)0xfe363c82);
    f32 s = (f32)sin((f32)(*(u32 *)(gp + 0x14)) / lbl_80cdf610[0x74 / 4]);
    evtSetFloat(entry, args[0], lbl_80cdf610[0x78 / 4] * s + base);
    return 2;
}

s32 func_80c72e10(EvtEntry * entry, bool isFirstCall)
{
    u8 * npc = npcIdToPtr(evtGetValue(entry, entry->pCurData[0]));
    if (npc == NULL)
    {
        return 2;
    }

    if (isFirstCall)
    {
        f32 hitX, hitY, hitZ, hitDist, nx, ny, nz;
        hitDist = lbl_80cdf610[0x7c / 4];
        hitCheckFilter(NULL, &hitX, &hitY, &hitZ, &hitDist, &nx, &ny, &nz,
            *(f32 *)(npc + 0x2a0), lbl_80cdf610[0x80 / 4], *(f32 *)(npc + 0x2a8),
            lbl_80cdf610[0x20 / 4], lbl_80cdf610[0x84 / 4], lbl_80cdf610[0x20 / 4]);
        *(f32 *)&entry->tempS[0] = hitY;
        entry->tempS[1] = 0;
        *(u32 *)(npc + 0xc) |= 0x10000000;
    }

    if (*(s32 *)(npc + 0x40c) != 0)
    {
        *(u32 *)(npc + 0xc) &= ~0x10000000;
        return 2;
    }

    f32 alpha = intplGetValue(0, entry->tempS[1], 120, lbl_80cdf610[0x20 / 4], lbl_80cdf610[0x44 / 4]);
    entry->tempS[1]++;
    if (entry->tempS[1] > 120)
    {
        entry->tempS[1] = 120;
    }

    f32 scale = lbl_80cdf610[0x88 / 4] * (lbl_80cdf610[0x8c / 4] * (*(f32 *)(npc + 0x3a0) / lbl_80cdf610[0x78 / 4]));
    shadowEntry(*(f32 *)(npc + 0x2a0), *(f32 *)&entry->tempS[0], *(f32 *)(npc + 0x2a8), scale * alpha);
    return 0;
}

}
