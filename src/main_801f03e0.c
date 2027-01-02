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
void evtSetValue(u8*, s32, s32);
s32 func_80131054(s32);
s32 func_801310c4(void);
u8* func_80131124(s32);
s32 marioGetPaneForPos(Vec*);
void PSVECSubtract(Vec*, Vec*, Vec*);
f32 PSVecMag(Vec*);

s32 func_801f03e0(u8* evt);
s32 func_801f03e0(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    s32 outVar = args[0];
    evtSetValue(evt, outVar, -1);
    Vec diff, pos;
    pos.x = F32(npc, 0x2a0);
    pos.y = F32(npc, 0x2a4);
    pos.z = F32(npc, 0x2a8);
    if (R32(npc, 0x2ec) == 0) {
        pos.x += 20.0f * (f32)R32(npc, 0x508);
    } else {
        pos.z += 20.0f * (f32)R32(npc, 0x508);
    }
    for (s32 id = func_80131054(0); id >= 0; id = func_801310c4()) {
        u8* item = func_80131124(id);
        if (!item) return 2;
        u16 flg = U16(item, 0);
        if (flg & 0x30) continue;
        if (R16(item, 2) != R32(npc, 0x2ec)) continue;
        if (flg & 0x200) continue;
        if (R32(npc, 0x2ec) == 0) {
            if (marioGetPaneForPos((Vec*)(npc + 0x2a0)) != marioGetPaneForPos((Vec*)(item + 0x34))) continue;
        }
        PSVECSubtract((Vec*)(item + 0x34), &pos, &diff);
        if (R32(npc, 0x2ec) == 0) {
            diff.z = 0.0f;
            if (PSVecMag(&diff) < 12.0f) {
                evtSetValue(evt, outVar, id);
                return 2;
            }
        } else {
            if (PSVecMag(&diff) < 24.0f && diff.x <= 0.0f) {
                evtSetValue(evt, outVar, id);
                return 2;
            }
        }
    }
    return 2;
}
}
