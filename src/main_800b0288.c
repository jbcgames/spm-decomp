#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_80063198(void *p);
extern void func_800b0428(u8 *eff);
extern char lbl_8032a610[];

u8 *func_800b0288(s32 type, f32 x, f32 y, f32 z);

u8 *func_800b0288(s32 type, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032a610;
    u8 *data = (u8 *)__memAlloc(4, 0x7c);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800b0428;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0x14) = type;
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    *(f32 *)(data + 0xc) = 1.0f;
    *(f32 *)(data + 0x10) = 0.0f;
    *(s32 *)(data + 0x18) = 0;
    *(u8 *)(data + 0x28) = 1;
    *(s32 *)(data + 0x2c) = func_8005fc64(lbl_8032a610, lbl_8032a610 + 0xb);
    *(s32 *)(data + 0x30) = 0;
    *(s32 *)(data + 0x34) = func_8005fe84(*(s32 *)(data + 0x2c));
    *(u8 *)(data + 0x38) = 0;
    *(s32 *)(data + 0x3c) = func_8005fc64(lbl_8032a610, lbl_8032a610 + 0xe);
    *(s32 *)(data + 0x40) = func_8005fc64(lbl_8032a610, lbl_8032a610 + 0x11);
    *(s32 *)(data + 0x44) = 0;
    *(s32 *)(data + 0x48) = 0;
    *(u8 *)(data + 0x4c) = 0;
    *(s32 *)(data + 0x50) = func_8005fc64(lbl_8032a610, lbl_8032a610 + 0x14);
    *(s32 *)(data + 0x54) = func_8005fc64(lbl_8032a610, lbl_8032a610 + 0x17);
    *(s32 *)(data + 0x58) = 0;
    *(s32 *)(data + 0x5c) = func_8005fe84(*(s32 *)(data + 0x50));
    if (*(s32 *)(data + 0x5c) < func_8005fe84(*(s32 *)(data + 0x54))) {
        *(s32 *)(data + 0x5c) = func_8005fe84(*(s32 *)(data + 0x54));
    }
    func_80063198(data + 0x60);
    return eff;
}

} // extern "C"
