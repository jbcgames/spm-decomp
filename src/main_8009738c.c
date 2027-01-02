#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(u32 id);
extern void func_80063198(void *p);
extern void func_8009751c(u8 *eff);
extern char lbl_80329428[];

u8 *func_8009738c(s32 a0, f32 x, f32 y, f32 z, f32 scale);

u8 *func_8009738c(s32 a0, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_80329428;
    u8 *data = (u8 *)__memAlloc(4, 0x54);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_8009751c;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0) = a0;
    *(s32 *)(data + 0x30) = func_8005fc64(lbl_80329428 + 0xa, 0);
    *(s32 *)(data + 0x28) = 0;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    *(f32 *)(data + 0x1c) = zero.x;
    *(f32 *)(data + 0x20) = zero.y;
    *(f32 *)(data + 0x24) = zero.z;
    *(f32 *)(data + 0x18) = 0.0f;
    *(f32 *)(data + 0x14) = scale;
    *(f32 *)(data + 0x10) = scale;
    *(s32 *)(data + 0x2c) = func_8005fe84(*(u32 *)(data + 0x30) | 0xffff);
    func_80063198(data + 0x34);
    *(u8 *)(data + 0x50) = 0;
    *(u8 *)(data + 0x51) = 0;
    *(u8 *)(data + 0x52) = 1;
    return eff;
}

} // extern "C"
