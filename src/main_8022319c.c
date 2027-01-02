#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 PSVECDistance(const Vec *a, const Vec *b);
extern s32 func_8012b498(void);

s32 func_8022319c(u8 *evt);

s32 func_8022319c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    if (*(s32 *)(npc + 0x510) == 0) {
        return 0;
    }
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (marioCheck3d() == 1) {
            return 0;
        }
    } else {
        if (marioCheck3d() == 0) {
            return 0;
        }
    }
    Vec np;
    Vec mp;
    np.x = *(f32 *)(npc + 0x2a0);
    np.y = *(f32 *)(npc + 0x2a4);
    np.z = *(f32 *)(npc + 0x2a8);
    mp.x = *(f32 *)(mario + 0x5c);
    mp.y = *(f32 *)(mario + 0x60);
    mp.z = *(f32 *)(mario + 0x64);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mp.z = np.z;
    }
    if (60.0f < PSVECDistance(&np, &mp)) {
        return 0;
    }
    if ((*(u32 *)(npc + 0xc) & 0x2000) == 0 && func_8012b498() != 0) {
        return 0;
    }
    *(s32 *)(npc + 0x514) = 1;
    *(u32 *)(npc + 0x398) |= 1;
    *(u32 *)(npc + 8) &= ~0x800;
    return 0;
}

} // extern "C"
