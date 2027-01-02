#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern void effDelete(u8 *eff);
extern s32 func_80061eb8(u8 *a0, s32 a1, f32 *px, f32 *py, f32 *pz, u8 *a5, f32 *a6, f32 *a7, f32 f1, f32 f2, s32 a8, f32 *a9, f32 *a10);
extern void dispSetCurScissor(s32 id);
extern f32 dispCalcZ(Vec *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 z, void *cb, void *param);
extern void func_800b32f0(s32 camId, void *param);

void func_800b31c4(u8 *eff);

void func_800b31c4(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0x14) > *(s32 *)(data + 0xc)) {
        effDelete(eff);
        return;
    }
    Vec pos;
    f32 v24, v20, v1c, v18;
    if (func_80061eb8(data + 0x44, 1, &pos.x, &pos.y, &pos.z, data + 0x38, &v24, &v20, 0.0f, 0.5f, 0, &v1c, &v18) != 0) {
        *(f32 *)(data + 0x2c) = pos.x;
        *(f32 *)(data + 0x30) = pos.y;
        *(f32 *)(data + 0x34) = pos.z;
        *(f32 *)(data + 0x20) = v18;
        *(f32 *)(data + 0x18) = (v24 > v20) ? v24 : v20;
        *(s32 *)(data + 0x14) += 1;
        if (*(s32 *)(data + 0x10) >= 0) {
            dispSetCurScissor(*(s32 *)(data + 0x10));
        }
        dispEntry(*(s32 *)(data + 0x28), 10, dispCalcZ(&pos), (void *)func_800b32f0, eff);
    }
}

} // extern "C"
