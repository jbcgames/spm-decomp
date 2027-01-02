#define PSMTXMultVec PSMTXMultVec_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <msl/math.h>
#undef PSMTXMultVec

extern "C" {

void PSMTXMultVec(void *, const Vec3 *, Vec3 *);

s32 func_80c500e8(EvtEntry *evt, bool isFirstCall);
s32 func_80c500e8(EvtEntry *evt, bool isFirstCall) {
    MarioWork *mp = marioGetPtr();
    MapObj *mo = mapGetMapObj("himo");
    ItemEntry *item = itemNameToPtr("kinoko");
    if (item == NULL) {
        return 2;
    }

    Vec3 v1, v2;
    if (isFirstCall) {
        *(f32 *)((u8 *)evt + 0x74) = *(f32 *)((u8 *)item + 0x14);
        PSMTXMultVec((u8 *)mo + 0x28, (Vec3 *)(*(u8 **)((u8 *)mo + 0xc) + 0x3c), &v2);
        PSMTXMultVec((u8 *)mo + 0x28, (Vec3 *)(*(u8 **)((u8 *)mo + 0xc) + 0x48), &v1);
        *(f32 *)((u8 *)evt + 0x78) = fabsf(v1.x - v2.x);
    }

    f32 len = *(f32 *)((u8 *)evt + 0x78);
    *(f32 *)((u8 *)item + 0x14) += ((80.0f + *(f32 *)((u8 *)mp + 0x5c)) - *(f32 *)((u8 *)item + 0x14)) / 10.0f;
    if (*(f32 *)((u8 *)item + 0x14) > 610.0f) {
        *(f32 *)((u8 *)item + 0x14) = 610.0f;
    }
    if (*(f32 *)((u8 *)item + 0x14) < -450.0f) {
        *(f32 *)((u8 *)item + 0x14) = -450.0f;
    }

    PSMTXMultVec((u8 *)mo + 0x28, (Vec3 *)(*(u8 **)((u8 *)mo + 0xc) + 0x48), &v1);
    mapObjScale("himo", fabsf(v1.x - *(f32 *)((u8 *)item + 0x14)) / len, 1.0f, 1.0f);
    mapObjScale("himo_02", fabsf(v1.x - *(f32 *)((u8 *)item + 0x14)) / len, 1.0f, 1.0f);
    return 0;
}

}
