#define camGetPtr camGetPtr_unused
#define mapGetMapObj mapGetMapObj_unused
#define mapObjTranslate mapObjTranslate_unused
#define mapObjGetPos mapObjGetPos_unused
#define hitObjGetPos hitObjGetPos_unused
#define PSMTXRotRad PSMTXRotRad_unused
#define PSMTXMultVec PSMTXMultVec_unused
#define pouchAddXp pouchAddXp_unused
#define __assert2 __assert2_unused

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

#undef camGetPtr
#undef mapGetMapObj
#undef mapObjTranslate
#undef mapObjGetPos
#undef hitObjGetPos
#undef PSMTXRotRad
#undef PSMTXMultVec
#undef pouchAddXp
#undef __assert2

#ifdef __cplusplus
extern "C" {
#endif

extern u8 * camGetPtr(s32 id);
extern u8 * mapGetMapObj(const char * name);
extern void mapObjTranslate(const char * name, f32 x, f32 y, f32 z);
extern void mapObjGetPos(const char * name, Vec3 * out);
extern void hitObjGetPos(const char * name, Vec3 * out);
extern void PSMTXRotRad(Mtx34 mtx, s8 axis, f32 rad);
extern void PSMTXMultVec(Mtx34 mtx, Vec3 * src, Vec3 * dst);
extern void pouchAddXp(s32 xp);
extern void func_800d17c8(s32 a, s32 xp, s32 mult, f32 x, f32 y, f32 z);
extern void __assert2(const char * file, s32 line, const char * cond, const char * fmt, ...);

s32 func_80c5b2f8(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b3ec(EvtEntry * entry, bool isFirstCall);
s32 func_80c5b4b4(EvtEntry * entry, bool isFirstCall);

s32 func_80c5b2f8(EvtEntry * entry, bool isFirstCall)
{
    u8 * cam = camGetPtr(5);
    u8 * obj = mapGetMapObj("seiza_01");
    u8 * model = *(u8 **)(obj + 0xc);
    f32 dx = *(f32 *)(cam + 0x15c) - 10.0f * *(f32 *)(model + 0x30);
    f32 dy = *(f32 *)(cam + 0x160) - 10.0f * *(f32 *)(model + 0x34);
    Mtx34 rot;
    Vec3 v;
    Vec3 tmp = { 0.0f, 0.0f, 0.0f };
    (void)entry;
    (void)isFirstCall;

    tmp.x = 0.7f * dx;
    tmp.y = 0.7f * dy;
    v = tmp;
    PSMTXRotRad(rot, 'z', 0.017453292f * -*(f32 *)(*(u8 **)(obj + 0xc) + 0x2c));
    PSMTXMultVec(rot, &v, &v);
    mapObjTranslate("seiza_01", v.x, v.y, 0.0f);
    return 0;
}

s32 func_80c5b3ec(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    s32 xp = evtGetValue(entry, args[3]);
    u8 * mp = (u8 *)marioGetPtr();
    s32 mult = 1;
    (void)isFirstCall;

    if (*(u32 *)(mp + 0x10) & 0xc00)
    {
        mult = 3;
    }
    pouchAddXp(xp * mult);
    func_800d17c8(1, xp, mult, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_80c5b4b4(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char ** tbl = (const char **)evtGetValue(entry, args[0]);
    s32 count = 0;
    s32 n, i, j;
    const char ** p = tbl;
    (void)isFirstCall;

    while (*p != NULL)
    {
        p++;
        count++;
    }

    n = count / 3;
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            u8 * o1 = mapGetMapObj(tbl[i * 3]);
            u8 * o2 = mapGetMapObj(tbl[j * 3]);
            if (o1 != NULL || o2 != NULL)
            {
                Vec3 v1, v2;
                const char * tmp;

                mapObjGetPos(tbl[i * 3], &v1);
                mapObjGetPos(tbl[j * 3], &v2);
                if (v1.x == v2.x)
                {
                    __assert2("sp1_02.c", 0x160, "v1.x != v2.x", "\x82\xaa\x81[\x82\xf1 %s %s", tbl[i * 3], tbl[j * 3]);
                }
                if (v1.x > v2.x)
                {
                    tmp = tbl[i * 3];
                    tbl[i * 3] = tbl[j * 3];
                    tbl[j * 3] = tmp;
                }

                hitObjGetPos(tbl[i * 3 + 1], &v1);
                hitObjGetPos(tbl[j * 3 + 1], &v2);
                if (v1.x == v2.x)
                {
                    __assert2("sp1_02.c", 0x169, "v1.x != v2.x", "\x82\xaa\x81[\x82\xf1 %s %s", tbl[i * 3 + 1], tbl[j * 3 + 1]);
                }
                if (v1.x > v2.x)
                {
                    tmp = tbl[i * 3 + 1];
                    tbl[i * 3 + 1] = tbl[j * 3 + 1];
                    tbl[j * 3 + 1] = tmp;
                }

                hitObjGetPos(tbl[i * 3 + 2], &v1);
                hitObjGetPos(tbl[j * 3 + 2], &v2);
                if (v1.x == v2.x)
                {
                    __assert2("sp1_02.c", 0x172, "v1.x != v2.x", "\x82\xaa\x81[\x82\xf1 %s %s", tbl[i * 3 + 2], tbl[j * 3 + 2]);
                }
                if (v1.x > v2.x)
                {
                    tmp = tbl[i * 3 + 2];
                    tbl[i * 3 + 2] = tbl[j * 3 + 2];
                    tbl[j * 3 + 2] = tmp;
                }
            }
        }
    }

    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
