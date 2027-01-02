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
u8* npcGetWorkPtr(void);
void evtSetValue(u8*, s32, s32);
u8* npcIdToPtr(s32);
f64 fabs(f64);

s32 func_802061ec(u8* evt);
s32 func_802061ec(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    s32 outVar = args[0];
    u8* nw = npcGetWorkPtr();
    u8* p = (u8*)PTR(nw, 8);
    evtSetValue(evt, outVar, 0);
    for (s32 i = 0; i < R32(nw, 4); i++, p += 0x748) {
        u32 flg = U32(p, 8);
        if (!(flg & 1)) continue;
        if (flg & 0x40000000) continue;
        if (R32(npc, 0x2ec) != R32(p, 0x2ec)) continue;
        s32 tribe = R32(p, 0x49c);
        if (tribe != 0x46 && tribe != 0x48 && tribe != 0x4a && tribe != 0x4c) continue;
        if (R32(p, 0x2f8) != 2) continue;
        if (R32(p, 0x548) != 0) {
            s32 busy = 0;
            u8* other = npcIdToPtr(R32(p, 0x548));
            if (other && R32(other, 0x2f8) == 1 && R32(other, 0x53c) != R32(p, 0)) {
                busy = 1;
            }
            if (busy) continue;
        }
        s32 dim = R32(npc, 0x2ec);
        Vec pos;
        pos.x = F32(npc, 0x2a0);
        pos.y = F32(npc, 0x2a4);
        pos.z = F32(npc, 0x2a8);
        if (dim == 0) {
            pos.x += (f32)(R32(npc, 0x508) * 20);
        } else {
            pos.z += (f32)(R32(npc, 0x508) * 20);
        }
        if ((f32)fabs(pos.y - F32(p, 0x2a4)) <= 15.0f) {
            if ((f32)fabs(pos.x - F32(p, 0x2a0)) <= 20.0f) {
                if (dim != 1 || (f32)fabs(pos.z - F32(p, 0x2a8)) <= 20.0f) {
                    evtSetValue(evt, outVar, R32(p, 0));
                    return 2;
                }
            }
        }
    }
    return 2;
}
}
