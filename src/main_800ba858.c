#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 n);
extern void func_800bac00(u8 *eff);
extern char lbl_8032b268[];

u8 *func_800ba858(s32 type, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800ba858(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b268;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x44);
    *(u8 **)(eff + 0xc) = data;
    memset(data, 0, 0x44);
    *(void **)(eff + 0x10) = (void *)func_800bac00;
    *(s32 *)(data + 0) = type;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x18) = 1.0f;
    *(f32 *)(data + 0x1c) = 0.6299999952316284f;
    switch (type) {
        case 0:
        case 3:
            *(f32 *)(data + 0x24) = scale;
            *(f32 *)(data + 0x10) = 0.0f;
            break;
        case 1:
            *(f32 *)(data + 0x24) = scale;
            *(f32 *)(data + 0x10) = 0.0f;
            break;
        case 2:
            *(f32 *)(data + 0x24) = 1.5f * scale;
            *(f32 *)(data + 0x10) = 0.0f;
            *(f32 *)(data + 0x18) = 0.10000000149011612f;
            break;
    }
    *(f32 *)(data + 0x14) = 0.0f;
    *(u8 *)(data + 0x38) = 0;
    *(f32 *)(data + 0x40) = 0.0f;
    *(f32 *)(data + 0x3c) = 0.0f;
    *(s32 *)(data + 0x20) = 0;
    *(s32 *)(data + 0x34) = 0x14;
    return eff;
}

} // extern "C"
