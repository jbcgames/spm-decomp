#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern s32 irand(s32 max);
extern void func_800c7944(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern void func_800c9788(void);

s32 func_801ee688(void);

s32 func_801ee688(void) {
    u8 *wp = npcGetWorkPtr();
    s32 n = *(s32 *)(wp + 4);
    u8 *cur = *(u8 **)(wp + 8);
    s32 count = 0;
    s32 i;
    for (i = 0; i < n; i++, cur += 0x748) {
        u32 flags = *(u32 *)(cur + 8);
        if ((flags & 1) && !(flags & 0x80000000) &&
            *(s32 *)(cur + 0x49c) == 0x138 &&
            *(s32 *)(cur + 0x2f8) == 1 &&
            *(f32 *)(cur + 0x444) > 0.0f &&
            *(s32 *)(cur + 0x40c) != 0) {
            count++;
        }
    }
    if (count <= 0) {
        return 2;
    }
    s32 pick = irand(count - 1);
    n = *(s32 *)(wp + 4);
    cur = *(u8 **)(wp + 8);
    u8 *target = 0;
    for (i = 0; i < n; i++, cur += 0x748) {
        u32 flags = *(u32 *)(cur + 8);
        if ((flags & 1) && !(flags & 0x80000000) && *(s32 *)(cur + 0x49c) == 0x138) {
            if (*(s32 *)(cur + 0x2f8) == 1 &&
                *(f32 *)(cur + 0x444) > 0.0f &&
                *(s32 *)(cur + 0x40c) != 0) {
                pick--;
                if (pick < 0) {
                    target = cur;
                }
            }
            if (target != 0) {
                break;
            }
        }
    }
    if (i >= n || target == 0) {
        return 2;
    }
    func_800c7944(0, *(f32 *)(cur + 0x2a0), *(f32 *)(cur + 0x2a4), *(f32 *)(cur + 0x2a8), 1.0f);
    func_800c9788();
    return 2;
}

} // extern "C"
