#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_80099444(s32 a0, void *p1, void *p2, void *p3, void *p4, void *p5, void *p6, void *p7, s32 a8);
extern void func_80099070(u8 *eff);
extern char lbl_803294c0[];

u8 *func_80098ef4(f32 x, f32 y, f32 z);

u8 *func_80098ef4(f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_803294c0;
    u8 *data = (u8 *)__memAlloc(4, 0xe8);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_80099070;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0x14) = func_8005fc64(lbl_803294c0, lbl_803294c0 + 0xc);
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_803294c0, lbl_803294c0 + 0xf);
    *(s32 *)(data + 4) = 0;
    *(f32 *)(data + 8) = x;
    *(f32 *)(data + 0xc) = y;
    *(f32 *)(data + 0x10) = z;
    *(s32 *)(data + 0) = 0;
    *(f32 *)(data + 0x1c) = 0.0f;
    s32 i;
    for (i = 0; i < 6; i++) {
        u8 *p = data + 0x20 + i * 0x1c;
        func_80099444(i * 5, p + 0, p + 4, p + 8, p + 0xc, p + 0x10, p + 0x14, p + 0x18, 30);
    }
    *(u8 *)(data + 0xe4) = 0;
    return eff;
}

} // extern "C"
