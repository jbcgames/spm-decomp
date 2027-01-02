#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern f32 frand(f32 max);
extern s32 func_8005fe84(u32 id);
extern void func_80063198(void *p);
extern void func_800631ac(void *p);
extern void func_800a3174(u8 *eff);
extern char lbl_80329860[];

u8 *func_800a2fe4(s16 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800a2fe4(s16 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_80329860;
    u8 *data = (u8 *)__memAlloc(4, 0x60);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a3174;
    *(u16 *)(eff + 0) |= 2;
    *(s16 *)(data + 0) = a0;
    *(s32 *)(data + 0x20) = func_8005fc64(lbl_80329860, lbl_80329860 + 0xd);
    *(s32 *)(data + 0x24) = func_8005fc64(lbl_80329860, lbl_80329860 + 0x10);
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x18) = 0.0f;
    *(f32 *)(data + 0x1c) = frand(360.0f);
    *(f32 *)(data + 0x14) = scale;
    *(f32 *)(data + 0x10) = scale;
    *(s32 *)(data + 0x28) = func_8005fe84(*(u32 *)(data + 0x20) | 0xffff);
    *(s32 *)(data + 0x30) = a1;
    *(s32 *)(data + 0x38) = a2;
    *(s32 *)(data + 0x3c) = a2;
    *(s32 *)(data + 0x34) = 0;
    *(s32 *)(data + 0x2c) = 0;
    func_80063198(data + 0x40);
    func_800631ac(*(u8 **)(eff + 0xc) + 0x40);
    *(s32 *)(data + 0x5c) = -1;
    *(u8 *)(data + 2) = (u8)((*(u8 *)(data + 2) & ~0x80) | ((a3 & 1) << 7));
    return eff;
}

} // extern "C"
