#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern f32 frand(f32 max);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_80063198(void *p);
extern void func_800631ac(void *p);
extern void func_800a9224(u8 *eff);
extern char lbl_8032a1a8[];

u8 *func_800a908c(s32 a0, f32 x, f32 y, f32 z);

u8 *func_800a908c(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032a1a8;
    u8 *data = (u8 *)__memAlloc(4, 0x4c);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a9224;
    *(u16 *)(eff + 0) |= 2;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x10) = 0.0f;
    *(f32 *)(data + 0x14) = 0.0f;
    *(f32 *)(data + 0x18) = 0.0f;
    *(f32 *)(data + 0x1c) = 2.0f - frand(0.7f);
    *(s32 *)(data + 0) = a0;
    *(s32 *)(data + 0x20) = 0;
    *(s32 *)(data + 0x24) = func_8005fc64(lbl_8032a1a8, lbl_8032a1a8 + 0xa);
    func_80063198(data + 0x28);
    func_800631ac(data + 0x28);
    *(f32 *)(data + 0x44) = 1.0f;
    *(f32 *)(data + 0x48) = 0.0f;
    return eff;
}

} // extern "C"
