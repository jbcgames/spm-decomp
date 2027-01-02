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


f32 evtGetFloat(void* evt, s32 arg);
s32 func_80255334(s32 type, f32 x, f32 y, f32 z);
void func_802554ec(s32 id, s32 a, void* b);

s32 func_8024b3b4(u8* evt);
s32 func_8024b3b4(u8* evt) {
    s32* args = *(s32**)(evt + 0x14);
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    u8* npc = *(u8**)(evt + 0x168);
    s32 type;
    switch (*(s32*)(npc + 0x49c)) {
        case 0x1bd:
            type = 1;
            break;
        case 0x1c0:
            type = 1;
            break;
        case 0x1bb:
            type = 2;
            break;
        case 0x1c1:
            type = 2;
            break;
        case 0x1b9:
        case 0x1bf:
            type = 0;
            break;
        default:
            type = 0;
            break;
    }
    s32 id = func_80255334(type, x, y, z);
    *(s32*)(npc + 0x510) = id;
    func_802554ec(id, -1, npc + 0x24);
    return 2;
}

}
