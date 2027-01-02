#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 evtGetFloat(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_80099ca8(s32 a0, f32 x, f32 y, f32 z);
extern void spsndSFXOn_3D(const char *name, Vec *pos);
extern char lbl_8033de80[];

s32 func_801ee25c(u8 *evt);

s32 func_801ee25c(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 a0 = evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 out = args[4];
    evtSetValue(evt, out, func_80099ca8(a0, x, y, z));
    if (a0 == 0) {
        Vec v2;
        Vec v;
        v.x = x;
        v.y = y;
        v.z = z;
        v2.x = (f32)v.x;
        v2.y = (f32)v.y;
        v2.z = (f32)v.z;
        spsndSFXOn_3D(lbl_8033de80 + 0x4d, &v2);
    }
    return 2;
}

} // extern "C"
