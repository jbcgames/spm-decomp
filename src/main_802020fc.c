#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 hitCheckVecFilter(void *param, void *filter);
extern f64 fabs(f64 x);
extern Vec lbl_8033fd50;
extern Vec lbl_8033fd5c;

s32 func_802020fc(u8 *evt);

s32 func_802020fc(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 hit[0x4c];
    Vec p1;
    Vec p2;
    p1.x = evtGetFloat(evt, args[0]);
    p1.y = evtGetFloat(evt, args[1]);
    p1.z = evtGetFloat(evt, args[2]);
    p2.x = evtGetFloat(evt, args[3]);
    p2.y = evtGetFloat(evt, args[4]);
    p2.z = evtGetFloat(evt, args[5]);
    s32 outVar = args[6];
    evtSetValue(evt, outVar, 0);
    f32 dx = p2.x - p1.x;
    *(f32 *)(hit + 0xc) = p1.x;
    *(f32 *)(hit + 0x10) = p1.y;
    *(f32 *)(hit + 0x14) = p1.z;
    *(f32 *)(hit + 0x3c) = (f32)fabs(dx);
    if (dx >= 0.0f) {
        Vec d = lbl_8033fd50;
        *(f32 *)(hit + 0x18) = d.x;
        *(f32 *)(hit + 0x1c) = d.y;
        *(f32 *)(hit + 0x20) = d.z;
    } else {
        Vec d = lbl_8033fd5c;
        *(f32 *)(hit + 0x18) = d.x;
        *(f32 *)(hit + 0x1c) = d.y;
        *(f32 *)(hit + 0x20) = d.z;
    }
    *(u8 **)(hit + 0x40) = npc;
    if (hitCheckVecFilter(hit, *(void **)(npc + 0x6d0)) != 0) {
        evtSetValue(evt, outVar, 1);
    }
    return 2;
}

} // extern "C"
