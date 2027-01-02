#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(u32 id);
extern void func_8024ebd4(u8 *eff);
extern char lbl_8036ee40[];
extern u8 lbl_804e8af8[];
extern u8 *lbl_805aea38;
extern u8 *gp;

u8 *func_8024ea48(s32 num, f32 x, f32 y, f32 z);

u8 *func_8024ea48(s32 num, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8036ee40;
    u8 *data = (u8 *)__memAlloc(4, 0x28);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_8024ebd4;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0x14) = num;
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    lbl_805aea38 = lbl_804e8af8 + *(s32 *)(gp + 8) * 0x1c;
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 0));
    if (num < 10) {
        *(s32 *)(data + 0x1c) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 0x18));
    } else if (num < 100) {
        *(s32 *)(data + 0x1c) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 0x10));
        *(s32 *)(data + 0x20) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 0x14));
    } else {
        *(s32 *)(data + 0x1c) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 4));
        *(s32 *)(data + 0x20) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 8));
        *(s32 *)(data + 0x24) = func_8005fc64(lbl_8036ee40, *(const char **)(lbl_805aea38 + 0xc));
    }
    *(s32 *)(data + 0xc) = 0;
    *(s32 *)(data + 0x10) = func_8005fe84(*(u32 *)(data + 0x18) | 0xffff);
    return eff;
}

} // extern "C"
