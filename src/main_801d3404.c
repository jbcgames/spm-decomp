#include <common.h>

s32 func_801d3404(u8 *evt);
s32 func_801d3404(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(s32 *)(n + 0x2ec) == 0) {
        *(f32 *)(n + 0xbc) = 0.0f;
    } else {
        *(f32 *)(n + 0xb4) = 0.0f;
    }
    *(f32 *)(n + 0x530) = 0.0f;
    return 2;
}
