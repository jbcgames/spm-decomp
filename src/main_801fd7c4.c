#include <common.h>

extern "C" {

typedef struct {
    f32 x, y, z;
} Vec;

void PSVECScale(const Vec *src, Vec *dst, f32 scale);

void func_801fd7c4(u8 *npc);

void func_801fd7c4(u8 *npc) {
    Vec delta = {0.0f, 0.0f, 0.0f};
    f32 f31 = *(f32 *)(npc + 0x680);
    f32 t = *(f32 *)(npc + 0x668) - *(f32 *)(npc + 0x444);
    *(f32 *)(npc + 0x668) = t;
    if (t <= 0.0f) {
        *(f32 *)(npc + 0x668) = 0.0f;
    }

    delta.x = *(f32 *)(npc + 0x65c);
    delta.y = *(f32 *)(npc + 0x660);
    delta.z = *(f32 *)(npc + 0x664);
    PSVECScale(&delta, &delta, 60.0f * *(f32 *)(npc + 0x444));

    if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 0x1c && f31 < 0.3f) {
        if (*(s32 *)(npc + 0x40c) == 0) {
            *(f32 *)(npc + 0x668) = 0.3f;
        } else {
            *(f32 *)(npc + 0x668) = 0.0f;
        }
    }

    *(f32 *)(npc + 0x3fc) += delta.x;
    *(f32 *)(npc + 0x400) += delta.y;
    *(f32 *)(npc + 0x404) += delta.z;

    for (u8 *part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
        if (*(u16 *)(part + 0x0) != 1) {
            *(f32 *)(part + 0x8) += delta.x;
            *(f32 *)(part + 0xc) += delta.y;
            *(f32 *)(part + 0x10) += delta.z;
        }
    }

    u8 *arr = *(u8 **)(npc + 0x518);
    if (arr != 0) {
        for (s32 i = 0; i < 0x55; i++) {
            for (s32 j = 0; j < 8; j++) {
                Vec *v = (Vec *)(arr + 0x10) + j;
                v->x += delta.x;
                v->y += delta.y;
                v->z += delta.z;
            }
            arr += 0x60;
        }
    }
}

}
