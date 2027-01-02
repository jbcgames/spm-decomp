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
void* marioGetPtr(void);
s32 hitCheckVecFilter(void*, void*);
s32 func_801bcc8c(void*, void*);

s32 func_802172fc(void* evt, s32 isFirstCall);
s32 func_802172fc(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = (u8*)marioGetPtr();
    u8 hit[0x48];
    Vec dir;
    s32 i;
    (void)isFirstCall;

    if (F32(mario, 0x60) > F32(npc, 0x2a4)) {
        U32(npc, 0x8) |= 0x800;
        return 0;
    }
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    F32(hit, 0xc) = F32(npc, 0x2a0);
    F32(hit, 0x10) = F32(npc, 0x2a4) - F32(npc, 0x39c);
    F32(hit, 0x14) = F32(npc, 0x2a8);
    F32(hit, 0x18) = dir.x;
    F32(hit, 0x1c) = dir.y;
    F32(hit, 0x20) = dir.z;
    F32(hit, 0x3c) = 15.0f;
    PTR(hit, 0x40) = npc;

    for (i = 0; i < 17; i++) {
        if (F32(hit, 0x10) < F32(mario, 0x60) + 30.0f) {
            break;
        }
        if (F32(hit, 0x10) < 0.0f) {
            U32(npc, 0x8) |= 0x800;
            return 0;
        }
        if (R32(npc, 0x2ec) == 0) {
            F32(hit, 0xc) = F32(npc, 0x2a0);
        } else {
            F32(hit, 0x14) = F32(npc, 0x2a8);
        }
        if (hitCheckVecFilter(hit, (void*)func_801bcc8c)) {
            U32(npc, 0x8) |= 0x800;
            return 0;
        }
        if (R32(npc, 0x2ec) == 0) {
            F32(hit, 0xc) = F32(mario, 0x5c);
        } else {
            F32(hit, 0x14) = F32(mario, 0x64);
        }
        if (hitCheckVecFilter(hit, (void*)func_801bcc8c)) {
            U32(npc, 0x8) |= 0x800;
            return 0;
        }
        F32(hit, 0x10) -= 15.0f;
    }
    U32(npc, 0x8) &= ~0x800;
    return 0;
}
}
