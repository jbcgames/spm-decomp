#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern const char *msgSearch(const char *name);
extern char *strncpy(char *dst, const char *src, u32 n);
extern void func_800c5b0c(u8 *eff);
extern char lbl_8032b618[];
extern const char *lbl_80409fa4[];

u8 *func_800c59c8(s32 a0, f32 x, f32 y, f32 z);

u8 *func_800c59c8(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b618 + 0x80;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x78);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800c5b0c;
    const char *msg = lbl_80409fa4[a0 & 0xf];
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0) = a0;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(s32 *)(data + 0x40) = 0;
    *(s32 *)(data + 0x30) = 1000;
    *(s32 *)(data + 0x48) = 0;
    *(f32 *)(data + 0x2c) = 1.0f;
    if (msg != 0) {
        strncpy((char *)(data + 0x58), msgSearch(msg), 0x20);
    } else {
        *(u8 *)(data + 0x58) = 0;
    }
    *(u8 *)(data + 0x77) = 0;
    return eff;
}

} // extern "C"
