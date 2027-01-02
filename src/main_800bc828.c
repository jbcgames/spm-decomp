#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern void func_800bcb68(u8 *eff);
extern char lbl_8032b2d0[];

u8 *func_800bc828(s32 a0, s32 a1, f32 x, f32 y, f32 z);

u8 *func_800bc828(s32 a0, s32 a1, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032b2d0;
    u8 *data = (u8 *)__memAlloc(4, 0x24);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800bcb68;
    *(u16 *)(eff + 0) |= 2;
    *(s16 *)(data + 0x14) = (s16)a0;
    if (a0 == 0) {
        *(s32 *)(data + 0) = func_8005fc64(lbl_8032b2d0, lbl_8032b2d0 + 0xc);
        *(s32 *)(data + 4) = func_8005fc64(lbl_8032b2d0, lbl_8032b2d0 + 0xe);
    } else {
        *(s32 *)(data + 0) = func_8005fc64(lbl_8032b2d0, lbl_8032b2d0 + 0x10);
        *(s32 *)(data + 4) = 0;
    }
    Vec v;
    v.x = x; v.y = y; v.z = z;
    *(f32 *)(data + 8) = v.x;
    *(f32 *)(data + 0xc) = v.y;
    *(f32 *)(data + 0x10) = v.z;
    *(s16 *)(data + 0x16) = 0;
    *(s16 *)(data + 0x18) = (s16)func_8005fe84(*(s32 *)(data + 0));
    if (*(s32 *)(data + 4) != 0) {
        if (*(s16 *)(data + 0x18) < (s16)func_8005fe84(*(s32 *)(data + 4))) {
            *(s16 *)(data + 0x18) = (s16)func_8005fe84(*(s32 *)(data + 4));
        }
    }
    *(s32 *)(data + 0x1c) = a1;
    *(u8 *)(data + 0x20) = 0;
    *(u8 *)(data + 0x21) = 0;
    return eff;
}

} // extern "C"
