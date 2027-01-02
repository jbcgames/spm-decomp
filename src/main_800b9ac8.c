#include <common.h>

extern "C" {

extern s32 func_80060c58(const char *path);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_800603b0(s32 id, s32 a1);
extern s32 func_8005fe84(u32 id);
extern void effDelete(u8 *eff);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void *cb, void *param);
extern void func_800b9c90(s32 camId, void *param);
extern char lbl_8032b198[];

void func_800b9ac8(u8 *eff);

void func_800b9ac8(u8 *eff) {
    u8 *data = *(u8 **)(eff + 0xc);
    if (*(u16 *)(eff + 0) & 4) {
        *(u16 *)(eff + 0) &= ~4;
        *(s32 *)(data + 0x34) = 1;
    }
    switch (*(s32 *)(data + 0x28)) {
        case 0:
            if (func_80060c58(lbl_8032b198 + 0xc) != 0) {
                *(s32 *)(data + 0x10) = func_8005fc64(lbl_8032b198, lbl_8032b198 + 0x24);
                *(s32 *)(data + 0x14) = func_8005fc64(lbl_8032b198, lbl_8032b198 + 0x26);
                *(s32 *)(data + 0x18) = func_8005fc64(lbl_8032b198, lbl_8032b198 + 0x28);
                *(s32 *)(data + 0x1c) = func_8005fc64(lbl_8032b198, lbl_8032b198 + 0x2a);
                *(s32 *)(data + 0x20) = func_8005fc64(lbl_8032b198, lbl_8032b198 + 0x2c);
                *(s32 *)(data + 0x24) = func_800603b0(*(s32 *)(data + 0x20), 0);
                *(s32 *)(data + 0) = 0;
                *(s32 *)(data + 4) = func_8005fe84(*(u32 *)(data + 0x10) | 0xffff);
                *(s32 *)(data + 0x28) += 1;
            }
            break;
        case 1:
            if (*(u8 *)(data + 0x2c) != 0) {
                *(s32 *)(data + 0x28) += 1;
            } else if (*(s32 *)(data + 0x34) != 0) {
                *(s32 *)(data + 0x28) += 1;
            }
            break;
        case 2:
            *(s32 *)(data + 0) += 1;
            if (*(s32 *)(data + 0x34) == 1) {
                *(f32 *)(data + 0x30) -= 0.01666666753590107f;
                if (*(f32 *)(data + 0x30) <= 0.0f) {
                    func_80060c58(0);
                    effDelete(eff);
                    return;
                }
            } else if (*(s32 *)(data + 0x34) == 2) {
                func_80060c58(0);
                effDelete(eff);
                return;
            }
            dispEntry(0xb, 4, -1.0f, (void *)func_800b9c90, eff);
            break;
    }
}

} // extern "C"
