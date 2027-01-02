#include <common.h>

extern "C" {

extern u8 *lbl_805ae190;
extern s32 evtGetValue(u8 *evt, s32 arg);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *marioGetPtr(void);
extern void func_800c0b54(void *a, void *b);

typedef struct { f32 x, y, z; } Vec3f;

s32 func_801e6c00(u8 *evt, s32 isFirstCall);

s32 func_801e6c00(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    f32 scale = evtGetFloat(evt, args[1]);
    u8 *wp;
    s32 n, i;
    u8 *cur;
    u8 *found;
    Vec3f v;
    (void)isFirstCall;
    marioGetPtr();
    wp = lbl_805ae190;
    n = *(s32 *)(wp + 0);
    cur = *(u8 **)(wp + 4);
    found = NULL;
    for (i = 0; i < n; i++, cur += 0x220) {
        if ((*(u16 *)(cur + 2) & 1U) && *(s8 *)(cur + 0) == id) {
            found = cur;
            break;
        }
    }
    v.x = scale;
    v.y = scale;
    v.z = scale;
    *(Vec3f *)(found + 0x10) = v;
    *(u16 *)(found + 2) |= 8U;
    func_800c0b54(*(void **)(found + 0x21c), found + 0x10);
    return 2;
}

} // extern "C"
