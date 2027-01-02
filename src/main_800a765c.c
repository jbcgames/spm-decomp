#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern void func_80063198(void *p);
extern void func_800631ac(void *p);
extern void func_800a7840(u8 *eff);
extern char lbl_8032a110[];
extern s32 lbl_804092d0[];
extern s32 lbl_804092e4[];

u8 *func_800a765c(s32 a0, f32 x, f32 y, f32 z);

u8 *func_800a765c(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032a110;
    u8 *data = (u8 *)__memAlloc(4, 0xf4);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800a7840;
    *(u16 *)(eff + 0) |= 2;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(s32 *)(data + 0) = a0;
    *(s32 *)(data + 0xc0) = func_8005fc64(lbl_8032a110, lbl_8032a110 + 0xc);
    *(s32 *)(data + 0xc4) = func_8005fc64(lbl_8032a110, lbl_8032a110 + 0xe);
    *(s32 *)(data + 0xc8) = 0;
    *(s32 *)(data + 0x10) = lbl_804092d0[a0];
    *(s32 *)(data + 0x14) = lbl_804092e4[a0];
    s32 i;
    for (i = 0; i < *(s32 *)(data + 0x10); i++) {
        *(u8 *)(data + 0x18 + i * 8) = 1;
        *(s32 *)(data + 0x1c + i * 8) = 1;
    }
    func_80063198(data + 0xd8);
    func_800631ac(data + 0xd8);
    return eff;
}

} // extern "C"
