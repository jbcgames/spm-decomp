#include <common.h>

extern "C" {

typedef struct { const char *a; const char *b; } Pair;

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern s32 func_8005fc64(const char *a0, const char *a1);
extern s32 func_8005fe84(s32 id);
extern s32 irand(s32 max);
extern void func_80063198(void *p);
extern void func_800631ac(void *p);
extern void func_800b31c4(u8 *eff);
extern char lbl_8032a778[];
extern Pair lbl_804094f0[];

u8 *func_800b3014(s32 type);

u8 *func_800b3014(s32 type) {
    u8 *eff = effEntry();
    *(char **)(eff + 0x14) = lbl_8032a778;
    u8 *data = (u8 *)__memAlloc(4, 0x60);
    *(u8 **)(eff + 0xc) = data;
    *(void **)(eff + 0x10) = (void *)func_800b31c4;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 4) = func_8005fc64(lbl_804094f0[type].a, lbl_804094f0[type].b);
    if (type == 4) {
        *(s32 *)(data + 8) = func_8005fc64(lbl_804094f0[type].a, lbl_8032a778 + 9);
    } else {
        *(s32 *)(data + 8) = 0;
    }
    *(s32 *)(data + 0xc) = func_8005fe84(*(s32 *)(data + 4));
    if (*(s32 *)(data + 8) != 0) {
        if (*(s32 *)(data + 0xc) < func_8005fe84(*(s32 *)(data + 8))) {
            *(s32 *)(data + 0xc) = func_8005fe84(*(s32 *)(data + 8));
        }
    }
    *(s32 *)(data + 0x10) = -1;
    *(s32 *)(data + 0x14) = 0;
    if (type == 2) {
        *(f32 *)(data + 0x24) = (f32)irand(0x168);
    } else {
        *(f32 *)(data + 0x24) = 0.0f;
    }
    func_80063198(data + 0x44);
    func_800631ac(data + 0x44);
    if (type == 4) {
        *(f32 *)(data + 0x1c) = -5.0f;
        *(u8 *)(data + 0) = 1;
    } else {
        *(f32 *)(data + 0x1c) = 3.0f;
        *(u8 *)(data + 0) = 0;
    }
    *(s32 *)(data + 0x28) = (type == 4) ? 5 : 7;
    return eff;
}

} // extern "C"
