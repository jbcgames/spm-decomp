#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern f32 frand(f32 max);
extern s32 irand(s32 max);
extern void func_800d0628(u8 *eff);
extern char lbl_8032bd10[];

u8 *func_800d0484(s32 type, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800d0484(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032bd10;
    *(s32 *)(eff + 8) = 7;
    u8 *data = (u8 *)__memAlloc(4, (u32)(*(s32 *)(eff + 8) * 0x28));
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800d0628;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0) = type;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x18) = scale;
    *(f32 *)(data + 0x14) = scale;
    *(s32 *)(data + 0x20) = 0;
    u8 *p = data + 0x28;
    for (s32 i = 1; i < *(s32 *)(eff + 8); i++, p += 0x28) {
        *(f32 *)(p + 4) = 0.0f;
        *(f32 *)(p + 8) = 0.0f;
        *(f32 *)(p + 0xc) = 0.0f;
        *(s32 *)(p + 0x1c) = 0xff;
        *(s32 *)(p + 0x20) = 0;
        *(f32 *)(p + 0x18) = 0.0f;
        *(f32 *)(p + 0x14) = 0.0f;
        if (i == 1) {
            *(s32 *)(p + 0) = 2;
            *(s32 *)(p + 0x24) = 5;
            *(f32 *)(p + 0x10) = frand(360.0f);
        } else if (i < *(s32 *)(eff + 8) - 1) {
            *(s32 *)(p + 0) = 1;
            *(s32 *)(p + 0x24) = irand(4);
            *(f32 *)(p + 0x10) = frand(360.0f);
        } else {
            *(s32 *)(p + 0) = 0;
            *(s32 *)(p + 0x24) = 0;
            *(f32 *)(p + 0x10) = 0.0f;
        }
    }
    return eff;
}

} // extern "C"
