#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern u8 *camGetPtr(s32 id);
extern void PSMTXMultVec(const void *m, const Vec *src, Vec *dst);
extern void PSMTX44MultVec(const void *m, const Vec *src, Vec *dst);
extern s32 marioCheck3d(void);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_80218284(u8 *evt);

s32 func_80218284(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    u8 *cam = camGetPtr(5);
    Vec src, dst;
    s32 out = 0;
    src.x = *(f32 *)(npc + 0x2a0);
    src.y = *(f32 *)(npc + 0x2a4);
    src.z = *(f32 *)(npc + 0x2a8);
    PSMTXMultVec(cam + 0x54, &src, &dst);
    PSMTX44MultVec(cam + 0x94, &dst, &dst);
    dst.x = dst.x * (*(f32 *)(cam + 0x28) * 0.5f);
    dst.y = dst.y * (*(f32 *)(cam + 0x2c) * 0.5f);
    dst.x += 304.0f - *(f32 *)(cam + 0x28) * 0.5f;
    dst.y += 240.0f - *(f32 *)(cam + 0x2c) * 0.5f;
    if (dst.x > 344.0f || dst.x < -344.0f) {
        out = 1;
    } else if (dst.y > 280.0f || dst.y < -280.0f) {
        out = 1;
    }
    if (marioCheck3d() == 1) {
        if (__fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c)) > 200.0f) {
            out = 1;
        }
    }
    evtSetValue(evt, args[0], out);
    return 2;
}

} // extern "C"
