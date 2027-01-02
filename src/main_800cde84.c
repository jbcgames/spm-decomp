#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern char lbl_8032bc30[];
extern void func_800cdfa0(u8 *eff);

u8 *func_800cde84(s32 a0, f32 x, f32 y, f32 z);

u8 *func_800cde84(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032bc30;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x710);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800cdfa0;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0) = a0;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(s32 *)(data + 0x20) = 0;
    *(s32 *)(data + 0x30) = 0;
    *(s32 *)(data + 0x40) = 0;
    s32 i;
    for (i = 0; i < 24; i++) {
        *(s32 *)(data + 0x50 + i * 0x48) = 0;
        *(s32 *)(data + 0x8c + i * 0x48) = 0;
    }
    *(s32 *)(data + 0x18) = -1;
    *(s32 *)(data + 0x1c) = -1;
    return eff;
}

} // extern "C"
