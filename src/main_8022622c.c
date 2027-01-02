#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

f64 sin(f64);
f64 cos(f64);
f32 frand(f32);
s32 irand(s32);
f32 PSVECDistance(Vec *, Vec *);
f32 angleABf(f32, f32, f32, f32);
void func_801e4540(Vec *, Vec *, f32 *, f32 *);

s32 func_8022622c(u8 *evt, s32 isFirstCall);

s32 func_8022622c(u8 *evt, s32 isFirstCall) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *wk = *(u8 **)(npc + 0x514);
    f32 *ang1 = (f32 *)(wk + 0x48);
    f32 *ang2 = (f32 *)(wk + 0x4c);

    if (isFirstCall != 0) {
        *(f32 *)(npc + 0x3b8) = *(f32 *)(npc + 0x528);
        *(Vec *)(wk + 0x3c) = *(Vec *)(npc + 0x2a0);
        *(f32 *)(npc + 0x45c) = 0.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(s32 *)(evt + 0x74) = 0;
    }

    switch (*(s32 *)(evt + 0x74)) {
        case 0:
            if (*(f32 *)(npc + 0x44c) >= *(f32 *)(npc + 0x45c)) {
                *(s32 *)(evt + 0x74) = 10;
            }
            if (*(s32 *)(npc + 0x2ec) == 0) {
                *(f32 *)(npc + 0x3f0) = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)sin((f64)(0.01745329238474369f * *ang1)));
                *(f32 *)(npc + 0x3f4) = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos((f64)(0.01745329238474369f * *ang1)));
                *(f32 *)(npc + 0x3f8) = 0.0f;
            } else {
                *(f32 *)(npc + 0x3f0) = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * ((f32)sin((f64)(0.01745329238474369f * *ang1)) * (f32)sin((f64)(0.01745329238474369f * *ang2))));
                { f32 c2 = (f32)cos((f64)(0.01745329238474369f * *ang2)); f32 s1 = (f32)sin((f64)(0.01745329238474369f * *ang1)); *(f32 *)(npc + 0x3f4) = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (s1 * -c2)); }
                *(f32 *)(npc + 0x3f8) = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)cos((f64)(0.01745329238474369f * *ang1)));
            }
            break;
        case 10:
            *(f32 *)(npc + 0x45c) = 1.0f + frand(0.5f);
            *(f32 *)(npc + 0x44c) = 0.0f;
            *(s32 *)(evt + 0x74) = 11;
        case 11:
            if (*(f32 *)(npc + 0x44c) >= *(f32 *)(npc + 0x45c)) {
                *(s32 *)(evt + 0x74) = 20;
            }
            break;
        case 20:
            if (50.0f < PSVECDistance((Vec *)(npc + 0x2a0), (Vec *)(wk + 0x3c))) {
                if (*(s32 *)(npc + 0x2ec) == 0) {
                    *ang1 = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(wk + 0x3c), *(f32 *)(wk + 0x40));
                } else {
                    func_801e4540((Vec *)(npc + 0x2a0), (Vec *)(wk + 0x3c), ang1, ang2);
                }
            } else {
                *ang1 = (f32)irand(359);
                *ang2 = (f32)irand(359);
            }
            *(f32 *)(npc + 0x45c) = 1.5f + frand(2.0f);
            *(f32 *)(npc + 0x44c) = 0.0f;
            *(s32 *)(evt + 0x74) = 0;
            break;
    }

    *(f32 *)(npc + 0x528) = *(f32 *)(npc + 0x3b8);
    return 0;
}

}
