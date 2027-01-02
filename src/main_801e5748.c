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
extern u8* lbl_805ae190;
void evtDeleteID(s32);
void hitDelete(void*);
void effSoftDelete(void*);
void __memFree(s32, void*);
void* npcIdToPtr(s32);
f32 func_801c38b4(void*);
void func_800c7944(s32, f32, f32, f32, f32);
void func_801aaca4(void*);

void func_801e5748(void* npc);
void func_801e5748(void* npc) {
    s32 i, j;
    evtDeleteID(R32(npc, 0x51c));
    R32(npc, 0x51c) = 0;
    if (R32(npc, 0x520) != 0) {
        u8* entry;
        evtDeleteID(R32(npc, 0x520));
        R32(npc, 0x520) = 0;
        entry = (u8*)PTR(lbl_805ae190, 0x4);
        for (i = 0; i < R32(lbl_805ae190, 0x0); i++, entry += 0x220) {
            if (U16(entry, 0x2) & 1) {
                U16(entry, 0x2) &= ~1;
                for (j = 0; j < 4; j++) {
                    hitDelete(entry + 0x2c + j * 0x10);
                }
                effSoftDelete(PTR(entry, 0x21c));
                PTR(entry, 0x21c) = 0;
            }
        }
    }
    if (R32(npc, 0x49c) != 0x11f && R32(npc, 0x49c) != 0x122 && R32(npc, 0x49c) != 0x125) {
        if (PTR(lbl_805ae190, 0x4) != 0) {
            __memFree(1, PTR(lbl_805ae190, 0x4));
            PTR(lbl_805ae190, 0x4) = 0;
        }
    }
    for (i = 11; i <= 13; i++) {
        s32 id = R32(npc, 0x510 + i * 4);
        if (id > 0) {
            u8* child = (u8*)npcIdToPtr(id);
            if (child != 0) {
                f32 h = func_801c38b4(child);
                func_800c7944(0, F32(child, 0x2a0), F32(child, 0x2a4) + 0.5f * h, F32(child, 0x2a8), 2.0f);
                func_801aaca4(child);
            }
        }
        R32(npc, 0x510 + i * 4) = 0;
    }
    for (i = 5; i <= 7; i++) {
        s32 id = R32(npc, 0x510 + i * 4);
        if (id > 0) {
            u8* child = (u8*)npcIdToPtr(id);
            if (child != 0) {
                f32 h = func_801c38b4(child);
                func_800c7944(0, F32(child, 0x2a0), F32(child, 0x2a4) + 0.5f * h, F32(child, 0x2a8), 2.0f);
                func_801aaca4(child);
            }
        }
        R32(npc, 0x510 + i * 4) = 0;
    }
}
}
