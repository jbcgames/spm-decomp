#include <common.h>

s32 func_802154fc(u8 *evt);
s32 func_802154fc(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    *(f32 *)(n + 0x51c) = 0.0f;
    *(f32 *)(n + 0x520) = 0.0f;
    return 2;
}

s32 func_80215514(u8 *evt);
s32 func_80215514(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    switch (*(s32 *)(n + 0x524)) {
    case 8:
    case 9:
    case 10:
        *(s32 *)(n + 0x524) = 0;
        break;
    }
    return 2;
}
