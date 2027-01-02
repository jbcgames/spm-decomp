#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern f32 frand(f32 max);
extern s32 irand(s32 max);
extern void func_8009f360(u8 *eff);
extern char lbl_803296d8[];

u8 *func_8009f178(s32 a0, s32 a1, f32 x, f32 y, f32 z);

u8 *func_8009f178(s32 a0, s32 a1, f32 x, f32 y, f32 z) {
    (void)a0;
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_803296d8;
    u8 *data = (u8 *)__memAlloc(4, 0x9c);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_8009f360;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0x20) = func_8005fc64(lbl_803296d8, lbl_803296d8 + 0xe);
    *(s32 *)(data + 0x24) = func_8005fc64(lbl_803296d8, lbl_803296d8 + 0x11);
    *(s32 *)(data + 0x28) = func_8005fc64(lbl_803296d8, lbl_803296d8 + 0x14);
    *(s32 *)(data + 0x10) = 0;
    *(f32 *)(data + 0x14) = x;
    *(f32 *)(data + 0x18) = y;
    *(f32 *)(data + 0x1c) = z;
    *(u8 *)(data + 0x30) = (u8)a1;
    *(s32 *)(data + 0) = 0;
    *(s32 *)(data + 4) = func_8005fe84(*(s32 *)(data + 0x20));
    *(s32 *)(data + 8) = func_8005fe84(*(s32 *)(data + 0x24));
    *(s32 *)(data + 0xc) = func_8005fe84(*(s32 *)(data + 0x28));
    *(s32 *)(data + 0x2c) = 0;
    *(u8 *)(data + 0x31) = 1;
    *(s32 *)(data + 0x34) = func_8005fc64(lbl_803296d8, lbl_803296d8 + 0x17);
    *(s16 *)(data + 0x38) = (s16)func_8005fe84(*(s32 *)(data + 0x34));
    u8 *p = data;
    for (s32 i = 0; i < 4; i++, p += 0x18) {
        *(u8 *)(p + 0x4e) = 1;
        *(f32 *)(p + 0x3c) = -14.0f - frand(8.0f);
        *(f32 *)(p + 0x40) = 0.0f;
        *(s16 *)(p + 0x4c) = (s16)((-i) * 6 - irand(4));
        *(f32 *)(p + 0x44) = -frand(1.0f) - 0.30000001192092896f;
        *(f32 *)(p + 0x48) = 0.800000011920929f + frand(1.2000000476837158f);
    }
    return eff;
}

} // extern "C"
