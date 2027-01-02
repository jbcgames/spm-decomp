#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern char lbl_8033aedc[];
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void spsndSFXOn_3D(const char *name, struct Vec3 *pos);
extern void func_800987a4(s32 a, f32 x, f32 y, f32 z, f32 s);

s32 func_801e1c50(u8 *evt, s32 isFirstCall);

s32 func_801e1c50(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    struct Vec3 pos;
    (void)isFirstCall;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    spsndSFXOn_3D(lbl_8033aedc + 0x17a, &pos);
    func_800987a4(0, x, y, z, 3.0f);
    return 2;
}

} // extern "C"
