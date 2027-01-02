#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern f32 func_801c38b4(u8 *npc);
extern f32 func_801c38a4(u8 *npc);
extern void PSVECNormalize(const Vec *src, Vec *dst);
extern u8 *hitCheckVecFilter(void *param, void *filter);
extern void spsndSFXOn_3D(const char *name, void *pos);
extern f64 fabs(f64 x);
extern Vec lbl_80343c2c;
extern Vec lbl_80343c38;
extern char lbl_80343c70[];

s32 func_80234bb8(u8 *evt);

s32 func_80234bb8(u8 *evt) {
    s32 hitFlag = 0;
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *hitObj = *(u8 **)(npc + 0x40c);
    if (hitObj == 0) {
        u8 hit[0x44];
        f32 halfH = 0.5f * func_801c38b4(npc);
        Vec v1 = lbl_80343c2c;
        Vec v2 = lbl_80343c38;
        *(f32 *)(hit + 0x3c) = halfH + (f32)fabs(v1.y);
        *(f32 *)(hit + 0xc) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(hit + 0x10) = *(f32 *)(npc + 0x2a4) + halfH;
        *(f32 *)(hit + 0x14) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(hit + 0x18) = v2.x;
        *(f32 *)(hit + 0x1c) = v2.y;
        *(f32 *)(hit + 0x20) = v2.z;
        PSVECNormalize((const Vec *)(hit + 0x18), (Vec *)(hit + 0x18));
        hitObj = hitCheckVecFilter(hit, *(void **)(npc + 0x6d0));
        if (hitObj == 0) {
            *(f32 *)(hit + 0xc) -= 0.4000000059604645f * func_801c38a4(npc);
            hitObj = hitCheckVecFilter(hit, *(void **)(npc + 0x6d0));
            if (hitObj == 0) {
                *(f32 *)(hit + 0xc) += 2.0f * (0.4000000059604645f * func_801c38a4(npc));
                hitObj = hitCheckVecFilter(hit, *(void **)(npc + 0x6d0));
            }
        }
    }
    if (hitObj != 0 && (*(u32 *)(hitObj + 4) & 0x00100000) == 0) {
        hitFlag = 1;
    }
    if (hitFlag != 0) {
        spsndSFXOn_3D(lbl_80343c70, npc + 0x2a0);
    }
    return 2;
}

} // extern "C"
