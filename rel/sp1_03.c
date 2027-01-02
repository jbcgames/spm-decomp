#define camGetPtr camGetPtr_unused
#define mapGetMapObj mapGetMapObj_unused
#define mapObjTranslate mapObjTranslate_unused
#define PSMTXRotRad PSMTXRotRad_unused
#define PSMTXMultVec PSMTXMultVec_unused

#include <common.h>
#include <spm/evtmgr.h>

#undef camGetPtr
#undef mapGetMapObj
#undef mapObjTranslate
#undef PSMTXRotRad
#undef PSMTXMultVec

#ifdef __cplusplus
extern "C" {
#endif

extern u8 * camGetPtr(s32 id);
extern u8 * mapGetMapObj(const char * name);
extern void mapObjTranslate(const char * name, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 mtx, s8 axis, f32 rad);
extern void PSMTXMultVec(Mtx34 mtx, Vec3 * src, Vec3 * dst);

s32 func_80c5b6d8(EvtEntry * entry, bool isFirstCall);

s32 func_80c5b6d8(EvtEntry * entry, bool isFirstCall)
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

#ifdef __cplusplus
}
#endif
