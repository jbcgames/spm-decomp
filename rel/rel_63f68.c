#define marioGetPtr _unused_marioGetPtr
#define hitGetName _unused_hitGetName
#define strcmp _unused_strcmp

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef hitGetName
#undef strcmp

extern "C" {

extern u8 * marioGetPtr(void);
extern f32 func_801318f8(void);
extern u8 * func_80130e80(s32 id);
extern const char * hitGetName(void * hit);
extern s32 strcmp(const char * a, const char * b);

s32 func_80ca9864(EvtEntry * entry, bool isFirstCall);
s32 func_80ca98ec(EvtEntry * entry, bool isFirstCall);

s32 func_80ca9864(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    f32 z = evtGetFloat(entry, entry->pCurData[0]);
    u8 * mario = marioGetPtr();
    *(f32 *)(mario + 0xb4) = 0.0f;
    *(f32 *)(mario + 0xb0) = 0.0f;
    *(f32 *)(mario + 0xb8) = z;
    *(f32 *)(mario + 0xac) = 0.0f;
    *(f32 *)(mario + 0xa4) = 0.0f;
    *(f32 *)(mario + 0xa8) = func_801318f8() / 2.0f;
    return 2;
}

s32 func_80ca98ec(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    f32 dx = evtGetFloat(entry, args[2]);
    evtGetFloat(entry, args[3]);
    f32 dz = evtGetFloat(entry, args[4]);
    u8 * obj = func_80130e80(0);
    if (obj == NULL)
    {
        return 2;
    }
    void * hit = *(void **)(obj + 0x30);
    if (hit == NULL)
    {
        return 2;
    }
    if (strcmp(name1, hitGetName(hit)) != 0 && strcmp(name2, hitGetName(*(void **)(obj + 0x30))) != 0)
    {
        return 2;
    }
    *(f32 *)(obj + 0x34) += dx;
    *(f32 *)(obj + 0x3c) += dz;
    return 2;
}

}
