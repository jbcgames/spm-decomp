typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;
typedef double f64;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
typedef struct { u8 r, g, b, a; } GXColor;
#define R32(p, o) (*(s32*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define R16(p, o) (*(s16*)((u8*)(p) + (o)))
#define U16(p, o) (*(u16*)((u8*)(p) + (o)))
#define R8(p, o) (*(s8*)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F32(p, o) (*(f32*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
s32 evtGetValue(void*, s32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXMultVecSR(Mtx, Vec*, Vec*);

s32 func_801d95dc(void* evt, s32 isFirstCall);
s32 func_801d95dc(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    f32 x, y, z;
    Vec v;
    Mtx mtx;
    (void)isFirstCall;

    x = (f32)evtGetValue(evt, args[0]);
    y = (f32)evtGetValue(evt, args[1]);
    z = (f32)evtGetValue(evt, args[2]);

    v.x = F32(npc, 0x2a0) - F32(npc, 0x538);
    v.y = F32(npc, 0x2a4) - F32(npc, 0x53c);
    v.z = F32(npc, 0x2a8) - F32(npc, 0x540);
    PSMTXRotRad(mtx, 'z', -F32(npc, 0x618) * 0.01745329238474369f);
    PSMTXMultVecSR(mtx, &v, &v);
    v.x = x - v.x;
    v.y = y - v.y;
    v.z = z - v.z;

    if (R32(npc, 0x2ec) == 0) {
        f32 ax = v.x < 0.0f ? -v.x : v.x;
        if (1.0f < ax) {
            if (v.x <= 0.0f) {
                R32(npc, 0x508) = 1;
            } else {
                R32(npc, 0x508) = -1;
            }
        }
    } else {
        f32 az = v.z < 0.0f ? -v.z : v.z;
        if (1.0f < az) {
            if (v.z <= 0.0f) {
                R32(npc, 0x508) = 1;
            } else {
                R32(npc, 0x508) = -1;
            }
        }
    }
    return 2;
}
}
