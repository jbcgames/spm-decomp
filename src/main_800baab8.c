#include <common.h>

extern "C" {

extern void func_80063198(void *p);
extern void func_800631b8(void *p, s32 a1, s32 a2);
extern s32 func_80061eb8(void *a0, s32 a1, f32 *px, f32 *py, f32 *pz, f32 *a5, f32 *a6, f32 *a7, f32 f1, f32 f2, s32 a8, f32 *a9, f32 *a10);
extern s32 camCheck3d(s32 id);

void func_800baab8(u8 *eff, s32 a1, s32 a2);

void func_800baab8(u8 *eff, s32 a1, s32 a2) {
    u8 *data = *(u8 **)(eff + 0xc);
    f32 v20, v1c, v18;
    u8 work[0x24];
    *(u8 *)(data + 0x38) = 0;
    func_80063198(work);
    func_800631b8(work, a1, a2);
    func_80061eb8(work, 0, (f32 *)(data + 4), (f32 *)(data + 8), (f32 *)(data + 0xc), &v20, &v1c, &v18, 0.1f, 0.0f, 0, (f32 *)(data + 0x3c), (f32 *)(data + 0x40));
    func_80061eb8(work, 0, (f32 *)(data + 4), (f32 *)(data + 8), (f32 *)(data + 0xc), 0, &v1c, &v18, 0.0f, 0.0f, 0, (f32 *)(data + 0x3c), (f32 *)(data + 0x40));
    if (*(f32 *)(data + 0x40) == -90.0f || *(f32 *)(data + 0x40) == 180.0f) {
        if (camCheck3d(5) == 0) {
            *(u8 *)(data + 0x38) = (*(u8 *)(data + 0x38) ^ 1) != 0;
        }
    }
    *(f32 *)(data + 0x10) = v20;
    *(f32 *)(data + 0x14) = 1.5f;
}

} // extern "C"
