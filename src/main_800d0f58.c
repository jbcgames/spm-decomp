#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_800d10fc(u8 *eff);
extern char lbl_8032bd20[];

u8 *func_800d0f58(s32 a0, f32 x, f32 y, f32 z, f32 a4);

u8 *func_800d0f58(s32 a0, f32 x, f32 y, f32 z, f32 a4) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032bd20;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x88);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800d10fc;
    *(u16 *)(eff + 0) |= 2;
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    *(s32 *)(data + 0) = a0;
    *(f32 *)(data + 4) = v.x;
    *(f32 *)(data + 8) = v.y;
    *(f32 *)(data + 0xc) = v.z;
    *(f32 *)(data + 0x10) = a4;
    *(s32 *)(data + 0x14) = 0;
    *(s32 *)(data + 0x20) = func_8005fc64(lbl_8032bd20, lbl_8032bd20 + 0xb);
    *(s32 *)(data + 0x78) = func_8005fc64(lbl_8032bd20, lbl_8032bd20 + 0xd);
    *(u8 *)(data + 0x24) = 0;
    *(u8 *)(data + 0x40) = 0;
    *(u8 *)(data + 0x5c) = 0;
    *(s16 *)(data + 0x7c) = 0;
    *(f32 *)(data + 0x80) = 10.0f;
    *(f32 *)(data + 0x84) = 2.2f;
    *(s32 *)(data + 0x1c) = 0;
    return eff;
}

} // extern "C"
