#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_802533a4(u8 *eff);
extern char lbl_8036f2a0[];
extern const char *lbl_804e8cd8[];

u8 *func_80253058(s32 a0, f32 x, f32 y, f32 z);

u8 *func_80253058(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8036f2a0;
    u8 *data = (u8 *)__memAlloc(4, 0x64);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_802533a4;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0xc) = a0;
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    *(s32 *)(data + 0x40) = 0;
    *(s32 *)(data + 0x44) = 0;
    *(s32 *)(data + 0x48) = 0;
    *(s32 *)(data + 0x4c) = 0;
    *(s32 *)(data + 0x50) = 0;
    *(s32 *)(data + 0x54) = 0;
    *(s32 *)(data + 0x58) = 0;
    const char **tbl = &lbl_804e8cd8[*(s32 *)(gp + 8) * 9];
    *(s32 *)(data + 0x10) = func_8005fc64(lbl_8036f2a0, tbl[0]);
    *(s32 *)(data + 0x14) = 0;
    s32 i;
    for (i = 0; i < 7; i++) {
        *(s32 *)(data + 0x18 + i * 4) = func_8005fc64(lbl_8036f2a0, tbl[1 + i]);
    }
    *(s32 *)(data + 0x34) = 0;
    *(s32 *)(data + 0x38) = func_8005fc64(lbl_8036f2a0, tbl[8]);
    *(s32 *)(data + 0x3c) = 0;
    *(s32 *)(data + 0x5c) = 0;
    *(f32 *)(data + 0x60) = 1000000.0f;
    return eff;
}

} // extern "C"
