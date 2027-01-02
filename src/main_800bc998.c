#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioGetGravity(void);
extern s32 camCheck3d(s32 id);

void func_800bc998(u8 *eff, const f32 *pos);

void func_800bc998(u8 *eff, const f32 *pos) {
    u8 *data = *(u8 **)(eff + 0xc);
    u8 *mario = marioGetPtr();
    *(u8 *)(data + 0x20) = (u8)marioGetGravity();
    *(u8 *)(data + 0x21) = 0;
    if (pos == 0) {
        return;
    }
    if (camCheck3d(5) != 0) {
        switch (*(u8 *)(data + 0x20)) {
            case 0:
                if (*(f32 *)(mario + 0x64) < pos[2]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 1:
                if (*(f32 *)(mario + 0x64) > pos[2]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 2:
                if (*(f32 *)(mario + 0x64) > pos[2]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 3:
                if (*(f32 *)(mario + 0x64) < pos[2]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
        }
    } else {
        switch (*(u8 *)(data + 0x20)) {
            case 0:
                if (*(f32 *)(mario + 0x5c) < pos[0]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 1:
                if (*(f32 *)(mario + 0x5c) > pos[0]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 2:
                if (*(f32 *)(mario + 0x60) > pos[1]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
            case 3:
                if (*(f32 *)(mario + 0x60) < pos[1]) {
                    *(u8 *)(data + 0x21) = 1;
                }
                break;
        }
    }
}

} // extern "C"
