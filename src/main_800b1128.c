#include <common.h>

extern "C" {

extern u8 *effEntryType(s32 type);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_800b12d4(u8 *eff);
extern char lbl_8032a650[];
extern const char *lbl_804094e0[];

u8 *func_800b1128(s32 type, f32 x, f32 y, f32 z);

u8 *func_800b1128(s32 type, f32 x, f32 y, f32 z) {
    u8 *eff = effEntryType(1);
    if (eff == 0) {
        return 0;
    }
    *(char **)(eff + 0x14) = lbl_8032a650;
    u8 *data = (u8 *)__memAlloc(4, 0x114);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800b12d4;
    *(u16 *)(eff + 0) |= 2;
    f32 pos[3];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    *(f32 *)(data + 0) = pos[0];
    *(f32 *)(data + 4) = pos[1];
    *(f32 *)(data + 8) = pos[2];
    *(s32 *)(data + 0x40) = func_8005fc64(lbl_8032a650, lbl_8032a650 + 9);
    *(f32 *)(data + 0x3c) = (f32)func_8005fe84(*(s32 *)(data + 0x40));
    for (s32 i = 0; i < 16; i++) {
        *(s32 *)(data + 0x44 + i * 0xc) = 0;
    }
    *(s32 *)(data + 0x108) = func_8005fc64(lbl_8032a650, lbl_804094e0[type]);
    *(f32 *)(data + 0x10c) = (f32)func_8005fe84(*(s32 *)(data + 0x108));
    *(f32 *)(data + 0x104) = 0.0f;
    *(f32 *)(data + 0x110) = 0.0f;
    return eff;
}

} // extern "C"
