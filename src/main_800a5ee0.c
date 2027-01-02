#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_80063198(void *p);
extern void func_800a606c(u8 *eff);
extern char lbl_80329968[];

u8 *func_800a5ee0(s32 type, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800a5ee0(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_80329968;
    u8 *data = (u8 *)__memAlloc(4, 0x138);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a606c;
    *(u16 *)(eff + 0) |= 2;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x14) = 1.0f;
    *(s32 *)(data + 0) = type;
    *(f32 *)(data + 0x10) = scale;
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_80329968, lbl_80329968 + 0xe);
    *(s32 *)(data + 0x1c) = 0;
    *(s32 *)(data + 0x20) = func_8005fe84(*(s32 *)(data + 0x18));
    *(u8 *)(data + 0x24) = 0;
    *(u8 *)(data + 0x3c) = 0;
    *(u8 *)(data + 0x54) = 0;
    *(s32 *)(data + 0x6c) = func_8005fc64(lbl_80329968, lbl_80329968 + 0x10);
    *(s32 *)(data + 0x70) = 0;
    *(s32 *)(data + 0x74) = func_8005fe84(*(s32 *)(data + 0x6c));
    *(u8 *)(data + 0x78) = 0;
    *(u8 *)(data + 0x90) = 0;
    *(u8 *)(data + 0xa8) = 0;
    *(u8 *)(data + 0xc0) = 0;
    *(u8 *)(data + 0xd8) = 0;
    *(u8 *)(data + 0xf0) = 0;
    *(s32 *)(data + 0x108) = func_8005fc64(lbl_80329968, lbl_80329968 + 0x12);
    *(s32 *)(data + 0x10c) = func_8005fc64(lbl_80329968, lbl_80329968 + 0x15);
    *(s32 *)(data + 0x110) = func_8005fe84(*(s32 *)(data + 0x108));
    *(s32 *)(data + 0x118) = 0;
    *(s32 *)(data + 0x114) = 0;
    func_80063198(data + 0x11c);
    return eff;
}

} // extern "C"
