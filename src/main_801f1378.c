#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern s32 hitCheckVecFilter(void *param, void *cb);
extern void func_801bcc8c(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern Vec lbl_8033e264;

s32 func_801f1378(u8 *evt);

s32 func_801f1378(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    s32 out = (*(s32 **)(evt + 0x14))[0];
    if (*(s32 *)(npc + 0x40c) == 0) {
        u8 buf[0x48];
        Vec pos = *(Vec *)(npc + 0x2a0);
        Vec dir = lbl_8033e264;
        pos.y += 5.0f;
        *(f32 *)(buf + 0x3c) = 40.0f;
        *(Vec *)(buf + 0xc) = pos;
        *(Vec *)(buf + 0x18) = dir;
        *(u8 **)(buf + 0x40) = npc;
        if (hitCheckVecFilter(buf, (void *)func_801bcc8c) == 0) {
            if (__fabsf(*(f32 *)(mario + 0x5c) - *(f32 *)(npc + 0x2a0)) <= 25.0 &&
                *(f32 *)(mario + 0x60) < *(f32 *)(npc + 0x2a4)) {
                evtSetValue(evt, out, 1);
                return 2;
            }
        }
    }
    evtSetValue(evt, out, 0);
    return 2;
}

} // extern "C"
