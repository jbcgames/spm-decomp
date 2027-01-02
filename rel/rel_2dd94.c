#include <common.h>
#include <spm/mario.h>

extern "C" {
void func_80c73690(void);

void func_80c73690(void) {
    u8 *mp = (u8 *)marioGetPtr();
    *(f32 *)(mp + 0x64) = -125.0f;
    *(f32 *)(mp + 0xe8) = -125.0f;
    *(f32 *)(mp + 0xf4) = -125.0f;
}
}
