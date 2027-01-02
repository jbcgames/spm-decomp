#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern void func_800c0b80(u8 *eff);
extern char lbl_8032b4f0[];

u8 *func_800c0a04(s32 a0, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2);

u8 *func_800c0a04(s32 a0, f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b4f0;
    u8 *data = (u8 *)__memAlloc(4, 0x28);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800c0b80;
    *(u16 *)(eff + 0) |= 2;
    Vec v1, v2;
    v1.x = x1; v1.y = y1; v1.z = z1;
    v2.x = x2; v2.y = y2; v2.z = z2;
    *(s32 *)(data + 0) = a0;
    *(f32 *)(data + 8) = v1.x;
    *(f32 *)(data + 0xc) = v1.y;
    *(f32 *)(data + 0x10) = v1.z;
    *(f32 *)(data + 0x14) = v2.x;
    *(f32 *)(data + 0x18) = v2.y;
    *(f32 *)(data + 0x1c) = v2.z;
    *(s32 *)(data + 4) = 0;
    *(u8 *)(data + 0x20) = 1;
    *(u8 *)(data + 0x21) = 0;
    *(f32 *)(data + 0x24) = 1.0f;
    return eff;
}

} // extern "C"
