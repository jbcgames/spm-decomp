#include <common.h>

extern "C" {

typedef struct { f32 v[4]; } Float4;
typedef struct { u16 v[4]; } U16_4;
extern const Float4 lbl_8036ebf8;
extern const U16_4 lbl_8036ec08;
extern void iconDispGxAlpha(f32 *pos, u32 iconId, s32 a, u8 alpha, f32 scale);

void func_8024d274(s32 camId, u8 *eff);

void func_8024d274(s32 camId, u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    Float4 xs = lbl_8036ebf8;
    U16_4 ids = lbl_8036ec08;
    s32 i;
    (void)camId;
    if (*(u8 *)(wp + 0x18) != 0) {
        for (i = 0; i < 4; i++) {
            f32 pos[3];
            pos[0] = *(f32 *)(wp + 0x10) + xs.v[i];
            pos[1] = *(f32 *)(wp + 0x14);
            pos[2] = 0.0f;
            iconDispGxAlpha(pos, ids.v[i] | 0x10U, 0x20, 0xff, 1.0f);
        }
    }
}

} // extern "C"
