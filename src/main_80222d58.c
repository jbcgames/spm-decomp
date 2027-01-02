#include <common.h>

extern void effSoftDelete(void *);

void func_80222d58(u8 *n);
void func_80222d58(u8 *n) {
    *(u32 *)(n + 8) &= ~0x800U;
    if (*(s32 *)(n + 0x2ec) == 0) {
        *(f32 *)(n + 0x550) = 240.0f;
        *(f32 *)(n + 0x55c) = 240.0f;
        *(f32 *)(n + 0x554) = 120.0f;
        *(f32 *)(n + 0x560) = 120.0f;
        *(f32 *)(n + 0x558) = 40.0f;
        *(f32 *)(n + 0x564) = 40.0f;
    } else {
        *(f32 *)(n + 0x550) = 40.0f;
        *(f32 *)(n + 0x55c) = 40.0f;
        *(f32 *)(n + 0x554) = 120.0f;
        *(f32 *)(n + 0x560) = 120.0f;
        *(f32 *)(n + 0x558) = 240.0f;
        *(f32 *)(n + 0x564) = 240.0f;
    }
}

void func_80222dc0(u8 *n);
void func_80222dc0(u8 *n) { effSoftDelete(*(void **)(n + 0x518)); }
