#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
struct Unk52 { f32 f; struct Vec3 v; u8 pad[0x24]; };
extern struct Unk52 lbl_8045ed78[];
extern s32 irand(s32 max);

void func_801ef5a8(struct Vec3 *out);

void func_801ef5a8(struct Vec3 *out)
{
    s32 r = irand(20);
    *out = lbl_8045ed78[r].v;
}

} // extern "C"
