#include <common.h>
#include <spm/mario.h>

extern "C" {
void func_80c571cc(s32 arg0, u8 *arg1);
void func_80c57234(s32 arg0, u8 *arg1);

void func_80c571cc(s32 arg0, u8 *arg1) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (arg0) {
        case 0:
            *(f32 *)(arg1 + 0x19c) = *(f32 *)(arg1 + 0x1a8) = *(f32 *)(mp + 0x5c);
            *(f32 *)(arg1 + 0x1a0) = *(f32 *)(arg1 + 0x1ac) = *(f32 *)(mp + 0x60) + 100.0f;
            break;
    }
}

void func_80c57234(s32 arg0, u8 *arg1) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (arg0) {
        case 0:
            *(f32 *)(arg1 + 0x19c) = *(f32 *)(arg1 + 0x1a8) = *(f32 *)(mp + 0x5c);
            *(f32 *)(arg1 + 0x1a0) = *(f32 *)(arg1 + 0x1ac) = *(f32 *)(mp + 0x60) + 100.0f;
            *(f32 *)(arg1 + 0x160) = *(f32 *)(arg1 + 0x16c) = *(f32 *)(mp + 0x60) + 100.0f;
            break;
    }
}
}
