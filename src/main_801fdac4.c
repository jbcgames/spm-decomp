#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Node801FDAC4 {
    u16 type;
    u8 pad_02[0x6];
    Vec3 pos;
    u8 pad_14[0x390 - 0x14];
    struct Node801FDAC4 * next;
} Node801FDAC4;

typedef struct Mesh801FDAC4 {
    u8 pad_00[0x10];
    Vec3 verts[680];
} Mesh801FDAC4;

typedef struct Npc801FDAC4 {
    u8 pad_00[0x3fc];
    Vec3 vel3fc;
    u8 pad_408[0x444 - 0x408];
    f32 unk_444;
    u8 pad_448[0x518 - 0x448];
    Mesh801FDAC4 * unk_518;
    u8 pad_51c[0x674 - 0x51c];
    Vec3 vec674;
    f32 unk_680;
    u8 pad_684[0x714 - 0x684];
    Node801FDAC4 * unk_714;
} Npc801FDAC4;

static inline f32 easeOut801FDAC4(f32 t, f32 maxVal) {
    f32 inv = 1.0f - t;
    return maxVal - inv * inv * maxVal;
}

void func_801fdac4(Npc801FDAC4 * npc);

void func_801fdac4(Npc801FDAC4 * npc) {
    Vec3 delta = { 0.0f, 0.0f, 0.0f };
    f32 prevT;
    f32 u0;
    f32 u1;
    f32 s1;
    f32 s0;
    Node801FDAC4 * node;
    Mesh801FDAC4 * mesh;
    s32 i;

    prevT = npc->unk_680;
    npc->unk_680 -= npc->unk_444;
    if (npc->unk_680 <= 0.0f) {
        npc->unk_680 = 0.0f;
    }

    u0 = (0.35f - prevT) / 0.35f;
    u1 = (0.35f - npc->unk_680) / 0.35f;

    delta.x = npc->vec674.x;
    delta.y = npc->vec674.y;
    delta.z = npc->vec674.z;

    s1 = easeOut801FDAC4(u1, 75.0f);
    s0 = easeOut801FDAC4(u0, 75.0f);
    PSVECScale(&delta, &delta, s1 - s0);

    npc->vel3fc.x += delta.x;
    npc->vel3fc.y += delta.y;
    npc->vel3fc.z += delta.z;

    for (node = npc->unk_714; node != NULL; node = node->next) {
        if (node->type != 1) {
            node->pos.x += delta.x;
            node->pos.y += delta.y;
            node->pos.z += delta.z;
        }
    }

    mesh = npc->unk_518;
    if (mesh != NULL) {
        for (i = 0; i < 680; i++) {
            mesh->verts[i].x += delta.x;
            mesh->verts[i].y += delta.y;
            mesh->verts[i].z += delta.z;
        }
    }
}

}
