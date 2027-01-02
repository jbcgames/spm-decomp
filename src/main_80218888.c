#include <common.h>

extern "C" {

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx34[3][4];
typedef Mtx34 Mtx;

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);


void func_802183dc(void* npc, Vec* v);

void func_80218888(u8* npc);
void func_80218888(u8* npc) {
    u8* w = *(u8**)(npc + 0x510);
    Vec v1 = { 0.0f, 0.0f, 0.0f };
    Vec v2 = { 0.0f, 0.0f, 0.0f };
    switch (*(s32*)(w + 0x78)) {
        case 0:
            v1.x = *(f32*)(w + 0x38);
            break;
        case 1:
            v1.y = *(f32*)(w + 0x3c);
            break;
        case 2:
            v1.z = *(f32*)(w + 0x40);
            break;
        case 3:
            v1.x = *(f32*)(w + 0x38);
            v2.y = *(f32*)(w + 0x3c);
            break;
        case 4:
            v1.z = *(f32*)(w + 0x40);
            v2.y = *(f32*)(w + 0x3c);
            break;
        case 5:
            v1.y = *(f32*)(w + 0x3c);
            v2.x = *(f32*)(w + 0x38);
            break;
        case 6:
            v1.y = *(f32*)(w + 0x3c);
            v2.z = *(f32*)(w + 0x40);
            break;
    }
    func_802183dc(npc, &v1);
    func_802183dc(npc, &v2);
}

}
