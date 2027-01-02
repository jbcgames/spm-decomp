#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_80063198(void *p);
extern void func_800a5978(u8 *eff);
extern char lbl_80329948[];

u8 *func_800a57c0(s32 type, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800a57c0(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_80329948;
    u8 *data = (u8 *)__memAlloc(4, 0x1f8);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a5978;
    *(u16 *)(eff + 0) |= 2;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x14) = 1.0f;
    *(s32 *)(data + 0) = type;
    *(f32 *)(data + 0x10) = scale;
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_80329948, lbl_80329948 + 0xe);
    *(s32 *)(data + 0x1c) = func_8005fc64(lbl_80329948, lbl_80329948 + 0x11);
    *(s32 *)(data + 0x20) = func_8005fe84(*(s32 *)(data + 0x18));
    *(s32 *)(data + 0x28) = 0;
    *(s32 *)(data + 0x24) = 0;
    *(s32 *)(data + 0x2c) = func_8005fc64(lbl_80329948, lbl_80329948 + 0x14);
    *(s32 *)(data + 0x30) = 0;
    *(s32 *)(data + 0x34) = func_8005fe84(*(s32 *)(data + 0x2c));
    for (s32 i = 0; i < 6; i++) {
        *(u8 *)(data + 0x38 + i * 0x18) = 0;
    }
    *(s32 *)(data + 0xc8) = func_8005fc64(lbl_80329948, lbl_80329948 + 0x16);
    *(s32 *)(data + 0xcc) = 0;
    *(s32 *)(data + 0xd0) = func_8005fe84(*(s32 *)(data + 0xc8));
    for (s32 i = 0; i < 11; i++) {
        *(u8 *)(data + 0xd4 + i * 0x18) = 0;
    }
    func_80063198(data + 0x1dc);
    return eff;
}

} // extern "C"
