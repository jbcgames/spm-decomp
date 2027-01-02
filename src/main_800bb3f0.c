#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);
extern void func_800bb6fc(u8 *eff);
extern char lbl_8032b288[];

u8 *func_800bb3f0(s32 a0, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800bb3f0(s32 a0, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b288;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x48);
    *(u8 **)(eff + 0xc) = data;
    memset(data, 0, 0x48);
    *(void **)(eff + 0x10) = (void *)func_800bb6fc;
    *(s32 *)(data + 0) = a0;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x20) = scale;
    *(f32 *)(data + 0x10) = 0.0f;
    *(f32 *)(data + 0x14) = 0.0f;
    *(f32 *)(data + 0x18) = 3.0f;
    *(u8 *)(data + 0x3c) = 0;
    *(f32 *)(data + 0x44) = 0.0f;
    *(f32 *)(data + 0x40) = 0.0f;
    *(s32 *)(data + 0x1c) = 0;
    *(s32 *)(data + 0x38) = 0x20;
    if (a0 == 2) {
        *(f32 *)(data + 0x20) *= 1.5f;
    }
    return eff;
}

} // extern "C"
