#include <common.h>

extern "C" {

extern void effDelete(u8 *eff);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern u8 *marioGetPtr(void);
extern f32 dispCalcZ(f32 *pos);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800c5cb0(s32 camId, void *param);

void func_800c5b0c(u8 *eff);

void func_800c5b0c(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        *(s32 *)(data + 0x30) = 8;
        return;
    }
    if (*(s32 *)(data + 0x40) < 600) {
        *(s32 *)(data + 0x40) += 1;
    }
    if (*(s32 *)(data + 0x40) < 8) {
        *(s32 *)(data + 0x48) = (*(s32 *)(data + 0x40) << 5) + 0x1f;
    }
    if (*(s32 *)(data + 0x40) > 300) {
        *(s32 *)(data + 0x48) = 0xff - ((*(s32 *)(data + 0x40) - 300) << 5);
        if (*(s32 *)(data + 0x48) < 0) {
            *(s32 *)(data + 0x48) = 0;
        }
    }
    if (*(s32 *)(data + 0) >= 0x10) {
        *(s32 *)(data + 0x48) = 0;
    }
    if (*(s32 *)(data + 0x30) < 1000) {
        *(s32 *)(data + 0x30) -= 1;
    }
    if (*(s32 *)(data + 0x30) < 8) {
        *(f32 *)(data + 0x2c) = (f32)*(s32 *)(data + 0x30) / 8.0f;
    }
    if (*(s32 *)(data + 0x30) < 0) {
        effDelete(eff);
        return;
    }
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0 || *(u16 *)(marioGetPtr() + 0x2c) == 0x19) {
        if (*(f32 *)(data + 8) <= -5000.0f) {
            return;
        }
    }
    f32 pos2[3];
    f32 pos[3];
    pos[0] = *(f32 *)(data + 4);
    pos[1] = *(f32 *)(data + 8);
    pos[2] = *(f32 *)(data + 0xc);
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2];
    dispEntry(5, 0xd, dispCalcZ(pos2), (void *)func_800c5cb0, eff);
}

} // extern "C"
