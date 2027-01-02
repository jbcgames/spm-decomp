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
void* memset(void*, s32, u32);
u8* npcEntryFromSetupEnemy(s32, Vec*, s32, void*);
s32 evtCheckID(s32);
void* npcGetScript(u8*, s32);
u8* evtEntry(void*, s32, s32);

s32 func_801fa3d0(u8* evt, s32 isFirst);
s32 func_801fa3d0(u8* evt, s32 isFirst) {
    s32* args = (s32*)PTR(evt, 0x14);
    f32 param = evtGetFloat(evt, args[0]);
    u8* npc = (u8*)PTR(evt, 0x168);
    Vec pos;
    u8 setup[0x60];
    if (isFirst) {
        pos.x = F32(npc, 0x2a0);
        pos.y = F32(npc, 0x2a4);
        pos.z = F32(npc, 0x2a8);
        if (R32(npc, 0x2ec) == 0) {
            pos.x += (f32)(R32(npc, 0x508) * 20);
        } else {
            pos.z += (f32)(R32(npc, 0x508) * 20);
        }
        pos.y += 18.0f;
        memset(setup, 0, 0x60);
        R32(setup, 4) = 4000;
        R32(setup, 8) = 4000;
        R32(setup, 0x50) = R32(npc, 0x508);
        R32(setup, 0x54) = R32(npc, 0x2ec);
        R32(setup, 0x58) = 4;
        s32 id;
        s32 tribe = R32(npc, 0x49c);
        if (tribe == 0x39) {
            id = 0xcb;
        } else if (tribe == 0x3b) {
            id = 0xa7;
        } else {
            id = 0x158;
        }
        u8* child = npcEntryFromSetupEnemy(0, &pos, id, setup);
        R32(child, 0x518) = (s32)(1024.0f * param) - 240000000;
        R32(child, 0x51c) = R32(npc, 0x508);
        R32(child, 0x520) = (s32)(1024.0f * F32(npc, 0x2a4)) - 240000000;
        U32(child, 0xc) |= 0x80000000U;
        PTR(evt, 0x74) = child;
        R32(evt, 0x78) = R32(child, 0x390);
    }
    u8* child = (u8*)PTR(evt, 0x74);
    if (R32(evt, 0x78) != 0) {
        if (evtCheckID(R32(evt, 0x78)) != 0) {
            return 0;
        }
        R32(evt, 0x78) = 0;
    }
    if (R32(evt, 0x78) == 0) {
        u8* e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        PTR(e, 0x168) = child;
        R32(child, 0x394) = R32(e, 0x158);
        R32(child, 0x42c) = 0;
        R32(child, 0x428) = 0;
        return 2;
    }
    return 0;
}
}
