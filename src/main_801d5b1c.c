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
f32 evtGetFloat(u8*, s32);
void evtSetValue(u8*, s32, s32);
u8* npcGetWorkPtr(void);
void PSVECSubtract(Vec*, Vec*, Vec*);
f32 PSVecMag(Vec*);

s32 func_801d5b1c(u8* evt);
s32 func_801d5b1c(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    f32 x0 = evtGetFloat(evt, args[0]);
    f32 y0 = evtGetFloat(evt, args[1]);
    evtGetFloat(evt, args[2]);
    f32 x1 = evtGetFloat(evt, args[3]);
    f32 y1 = evtGetFloat(evt, args[4]);
    f32 z1 = evtGetFloat(evt, args[5]);
    s32 outVar = args[6];
    u8* npc = (u8*)PTR(evt, 0x168);
    evtSetValue(evt, outVar, 0);
    if (R32(npc, 0x2ec) != 0) {
        return 2;
    }
    u8* nw = npcGetWorkPtr();
    u8* p = (u8*)PTR(nw, 8);
    for (s32 i = 0; i < R32(nw, 4); i++, p += 0x748) {
        u32 flg = U32(p, 8);
        if (!(flg & 1)) continue;
        if (R32(p, 0x2ec) != 0) continue;
        if (flg & 0x80000000) continue;
        if (p == npc) continue;
        if (x1 >= x0 && F32(p, 0x2a0) < F32(npc, 0x2a0)) continue;
        if (x1 < x0 && F32(p, 0x2a0) >= F32(npc, 0x2a0)) continue;
        if (y1 >= y0 && F32(p, 0x2a4) < F32(npc, 0x2a4)) continue;
        if (y1 < y0 && F32(p, 0x2a4) >= F32(npc, 0x2a4)) continue;
        Vec dst, diff;
        dst.x = x1;
        dst.y = y1;
        dst.z = z1;
        PSVECSubtract((Vec*)(p + 0x2a0), &dst, &diff);
        diff.z = 0.0f;
        if (!(PSVecMag(&diff) > 30.0f)) {
            evtSetValue(evt, outVar, 1);
            break;
        }
    }
    return 2;
}
}
