#include <common.h>

extern "C" {

extern u8 *effEntryType(s32 type);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern f32 frand(f32 max);
extern void func_800b2668(u8 *eff);
extern char lbl_8032a698[];

u8 *func_800b24cc(f32 x, f32 y, f32 z, f32 scale);

u8 *func_800b24cc(f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntryType(1);
    if (eff == 0) {
        return 0;
    }
    *(char **)(eff + 0x14) = lbl_8032a698 + 0x1d;
    u8 *data = (u8 *)__memAlloc(4, 0x74);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800b2668;
    *(u16 *)(eff + 0) |= 2;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x10) = scale;
    *(f32 *)(data + 0x14) = 0.0f;
    *(s32 *)(data + 0x18) = func_8005fc64(lbl_8032a698 + 0xe, lbl_8032a698 + 0x30);
    *(f32 *)(data + 0x1c) = (f32)func_8005fe84(*(s32 *)(data + 0x18));
    *(f32 *)(data + 0x20) = 0.0f;
    u8 *p = data;
    for (s32 i = 0; i < 5; i++, p += 0x10) {
        *(f32 *)(p + 0x24) = 0.0f;
        *(f32 *)(p + 0x28) = 0.0f;
        *(f32 *)(p + 0x2c) = 2.0f * (frand(3.0f) - 1.5f);
        *(f32 *)(p + 0x30) = 0.6000000238418579f * (3.0f + frand(2.0f));
    }
    return eff;
}

} // extern "C"
