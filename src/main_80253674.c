#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_80253a98(u8 *eff);
extern char lbl_8036f520[];
extern u8 lbl_804e8df8[];
extern u8 *gp;

u8 *func_80253674(s32 val, f32 x, f32 y, f32 z);

u8 *func_80253674(s32 val, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8036f520;
    u8 *data = (u8 *)__memAlloc(4, 0x8c);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_80253a98;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0xc) = val;
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    for (s32 i = 0; i < 10; i++) {
        *(s32 *)(data + 0x5c + i * 4) = 0;
    }
    const char **tbl = (const char **)(lbl_804e8df8 + *(s32 *)(gp + 8) * 0x38);
    *(s32 *)(data + 0x10) = func_8005fc64(lbl_8036f520, tbl[0]);
    *(s32 *)(data + 0x14) = 0;
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_8036f520, tbl[1]);
    *(s32 *)(data + 0x1c) = 0;
    for (s32 i = 0; i < 8; i++) {
        *(s32 *)(data + 0x20 + i * 4) = func_8005fc64(lbl_8036f520, tbl[2 + i]);
    }
    *(s32 *)(data + 0x40) = 0;
    for (s32 i = 0; i < 3; i++) {
        *(s32 *)(data + 0x44 + i * 4) = func_8005fc64(lbl_8036f520, tbl[10 + i]);
    }
    *(s32 *)(data + 0x50) = 0;
    *(s32 *)(data + 0x54) = func_8005fc64(lbl_8036f520, tbl[13]);
    *(s32 *)(data + 0x58) = 0;
    *(s32 *)(data + 0x84) = 0;
    *(f32 *)(data + 0x88) = 1000000.0f;
    return eff;
}

} // extern "C"
