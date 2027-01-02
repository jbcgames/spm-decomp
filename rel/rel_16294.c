#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {
void func_8025182c(s32, f32, f32, f32, f32);
void *camGetPtr(s32);
void *mapGetMapObj(const char *);
void mapObjTranslate(const char *, f32, f32, f32);
s32 func_80c5bb90(EvtEntry *evt, bool isFirstCall);
s32 func_80c5bc2c(EvtEntry *evt, bool isFirstCall);

s32 func_80c5bb90(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    (void)isFirstCall;
    func_8025182c(0, x, y, z, 1.0f);
    return 2;
}

s32 func_80c5bc2c(EvtEntry *evt, bool isFirstCall) {
    u8 *cam;
    u8 *obj;
    Mtx34 m;
    (void)evt;
    (void)isFirstCall;

    cam = (u8 *)camGetPtr(5);
    obj = (u8 *)mapGetMapObj("seiza_01");
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    v.x = ((*(f32 *)(cam + 0x15c) - 10.0f * *(f32 *)(*(u8 **)(obj + 0xc) + 0x30)) - -1750.0f) * 0.7f;
    v.y = (*(f32 *)(cam + 0x160) - 10.0f * *(f32 *)(*(u8 **)(obj + 0xc) + 0x34)) * 0.7f;
    Vec3 v2 = v;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(m, 'z', 0.017453292f * -*(f32 *)(*(u8 **)(obj + 0xc) + 0x2c));
    ((void (*)(Mtx34, Vec3 *, Vec3 *))PSMTXMultVec)(m, &v2, &v2);
    mapObjTranslate("seiza_01", v2.x, v2.y, 0.0f);
    return 0;
}
}
