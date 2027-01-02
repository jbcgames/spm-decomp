#define marioGetPtr _unused_marioGetPtr
#define marioChgMot _unused_marioChgMot

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef marioChgMot

extern "C" {

extern u8 * marioGetPtr(void);
extern void marioChgMot(s32 mot);

s32 func_80ca9a20(EvtEntry * entry, bool isFirstCall);

s32 func_80ca9a20(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    EvtVar * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * mario = marioGetPtr();
    *(f32 *)(mario + 0x5c) = x;
    *(f32 *)(mario + 0x60) = y;
    *(f32 *)(mario + 0x64) = z;
    *(f32 *)(mario + 0x21c) = 180.0f;
    marioChgMot(0xd);
    return 2;
}

}
