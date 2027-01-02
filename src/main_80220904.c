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
s32 evtGetValue(u8*, s32);
void evtSetValue(u8*, s32, s32);
f64 fabs(f64);

s32 func_80220904(u8* evt);
s32 func_80220904(u8* evt) {
    u8* npc = (u8*)PTR(evt, 0x168);
    s32* args = (s32*)PTR(evt, 0x14);
    f32 x = (f32)R32(npc, 0x51c);
    f32 y = (f32)R32(npc, 0x520);
    f32 z = (f32)R32(npc, 0x524);
    f32 mode = (f32)evtGetValue(evt, args[0]);
    f32 range = (f32)evtGetValue(evt, args[1]);
    f32 diff;
    if (mode == 0.0f) {
        if (R32(npc, 0x2ec) == 0) {
            diff = (x + (range * 0.5f) * (f32)R32(npc, 0x508)) - F32(npc, 0x2a0);
            x = F32(npc, 0x2a0) + diff;
        } else {
            diff = (z + (range * 0.5f) * (f32)R32(npc, 0x508)) - F32(npc, 0x2a8);
            z = F32(npc, 0x2a8) + diff;
        }
    } else {
        diff = (y + (range * 0.5f) * (f32)R32(npc, 0x518)) - F32(npc, 0x2a4);
        y = F32(npc, 0x2a4) + diff;
    }
    s32 dist = (s32)(f32)fabs(diff);
    evtSetValue(evt, args[2], (s32)x);
    evtSetValue(evt, args[3], (s32)y);
    evtSetValue(evt, args[4], (s32)z);
    evtSetValue(evt, args[5], dist * 20);
    return 2;
}
}
