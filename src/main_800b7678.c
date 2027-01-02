#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id, s32 a1);
extern void func_800b77c0(u8 *eff);
extern char lbl_8032b128[];

u8 *func_800b7678(s32 a0, f32 x, f32 y, f32 z);

u8 *func_800b7678(s32 a0, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b128;
    u8 *data = (u8 *)__memAlloc(4, 0x30);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800b77c0;
    *(u16 *)(eff + 0) |= 2;
    if (a0 >= 10) {
        Vec v;
        v.x = x;
        v.y = y;
        v.z = z;
        a0 -= 10;
        *(f32 *)(data + 0x24) = v.x;
        *(f32 *)(data + 0x28) = v.y;
        *(f32 *)(data + 0x2c) = v.z;
        *(u8 *)(data + 0x20) = 1;
    }
    *(s32 *)(data + 0x10) = a0;
    const char *sub = (a0 != 0) ? (lbl_8032b128 + 0x14) : (lbl_8032b128 + 0x16);
    s32 id = func_8005fc64(lbl_8032b128 + 0xa, sub);
    *(s32 *)(data + 0xc) = id;
    s32 mode = (a0 == 2) ? 2 : 1;
    *(f32 *)(data + 0) = x;
    *(f32 *)(data + 4) = y;
    *(f32 *)(data + 8) = z;
    *(s32 *)(data + 0x18) = mode;
    *(s32 *)(data + 0x14) = 0;
    *(s32 *)(data + 0x1c) = func_8005fe84(id, mode);
    return eff;
}

} // extern "C"
