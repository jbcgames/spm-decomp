#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_80063198(void *p);
extern void func_800631ac(void *p);
extern void func_800a1470(u8 *eff);
extern char lbl_803297e8[];

u8 *func_800a1260(s32 type, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800a1260(s32 type, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_803297e8;
    u8 *data = (u8 *)__memAlloc(4, 0x50);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a1470;
    *(u16 *)(eff + 0) |= 2;
    *(u8 *)(data + 0x25) &= ~0x80;
    *(u8 *)(data + 0x24) = (u8)type;
    if (type == 0) {
        *(s32 *)(data + 0x20) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0xe);
    } else {
        *(s32 *)(data + 0x20) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0x10);
    }
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    *(f32 *)(data + 0x18) = 0.0f;
    *(f32 *)(data + 0x1c) = 0.0f;
    *(f32 *)(data + 0x14) = scale;
    *(f32 *)(data + 0x10) = scale;
    *(f32 *)(data + 0xc) = scale;
    *(s16 *)(data + 0x26) = (s16)func_8005fe84(*(s32 *)(data + 0x20));
    *(s16 *)(data + 0x2a) = (s16)a1;
    *(s16 *)(data + 0x2e) = (s16)a2;
    *(s16 *)(data + 0x30) = (s16)a2;
    *(s16 *)(data + 0x2c) = 0;
    *(s16 *)(data + 0x28) = 0;
    *(s16 *)(data + 0x32) = -1;
    *(u8 *)(data + 0x25) = (u8)((*(u8 *)(data + 0x25) & ~0x40) | ((a3 & 1) << 6));
    func_80063198(data + 0x34);
    if (type != 3) {
        func_800631ac(*(u8 **)(eff + 0xc) + 0x34);
    }
    return eff;
}

} // extern "C"
