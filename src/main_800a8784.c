#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern void func_80061eb8(void *w, s32 a, void *x, void *y, void *z, s32 b, f32 *c, f32 *d, f32 e, f32 f, s32 g, void *h, void *i);
extern s32 camCheck3d(s32 id);
extern u8 *camGetPtr(s32 id);
extern void dispSetCurScissor(s32 id);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800a8940(s32 camId, void *param);

void func_800a8784(u8 *eff);

void func_800a8784(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (*(s32 *)(data + 0x24) > *(s32 *)(data + 0x5c)) {
        effDelete(eff);
        return;
    }
    f32 c, d, h;
    func_80061eb8(data, 1, data + 0x50, data + 0x54, data + 0x58, 0, &c, &d, 0.0f, 0.5f, 0, &h, data + 0x2c);
    *(u8 *)(data + 0x60) = 0;
    if (-90.0f == *(f32 *)(data + 0x2c) || 180.0f == *(f32 *)(data + 0x2c)) {
        if (camCheck3d(5) == 0) {
            *(u8 *)(data + 0x60) = (*(u8 *)(data + 0x60) != 1);
        }
    }
    *(f32 *)(data + 0x28) = 0.5f * (c + d);
    *(s32 *)(data + 0x24) += 1;
    f32 pos[3];
    f32 pos2[3];
    pos[0] = *(f32 *)(data + 0x50);
    pos[1] = *(f32 *)(data + 0x54);
    pos[2] = *(f32 *)(data + 0x58);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    if (*(s32 *)(data + 0) == 2) {
        u8 *npc = *(u8 **)(data + 8);
        if (npc != 0 && *(s32 *)(npc + 0x2ec) == 1 && *(s32 *)(camGetPtr(5) + 0x158) == 1) {
            if ((*(u32 *)(*(u8 **)(data + 8) + 0x654) & 1) == 0) {
                return;
            }
        }
    }
    if (*(s32 *)(data + 0x64) >= 0) {
        dispSetCurScissor(*(s32 *)(data + 0x64));
    }
    dispEntry(7, 0xa, dispCalcZ(pos2), (void *)func_800a8940, eff);
}

} // extern "C"
