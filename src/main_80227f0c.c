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
extern u8* lbl_805aea10;
extern u8 lbl_804c7068[];
u8* npcIdToPtr(s32);
u8* npcGetPartById(u8*, s32);
u8* npcAddPart(u8*, void*);

void func_80227f0c(void);
void func_80227f0c(void) {
    for (s32 i = 0; i < 4; i++) {
        u8* target;
        s32 isZero = (i == 0);
        if (isZero) {
            target = (u8*)PTR(lbl_805aea10, 0x20);
        } else {
            target = npcIdToPtr((i + 9) | 0x10000000);
        }
        u8* p1 = npcGetPartById((u8*)PTR(lbl_805aea10, 0x20), 1);
        u8* p2 = npcGetPartById(target, isZero ? 2 : 1);
        if (p1 && p2) {
            for (s32 j = 0; j < 10; j++) {
                u8* dst = lbl_805aea10 + i * 0x78 + j * 0xc;
                F32(dst, 0x104) = F32(p1, 8) + ((f32)j * (F32(p2, 8) - F32(p1, 8))) / (f32)10;
                F32(dst, 0x108) = F32(p1, 0xc) + ((f32)j * (F32(p2, 0xc) - F32(p1, 0xc))) / (f32)10;
                F32(dst, 0x10c) = F32(p1, 0x10) + ((f32)j * (F32(p2, 0x10) - F32(p1, 0x10))) / (f32)10;
            }
        }
    }
    for (s32 i = 0; i < 10; i++) {
        R32(lbl_805aea10, 0x9ac + i * 4) = 0;
    }
    for (s32 i = 0; i < 10; i++) {
        R16(lbl_804c7068, 0) = (s16)(i + 4);
        R32(lbl_804c7068, 4) = i;
        u8* src = lbl_805aea10 + i * 0xc;
        F32(lbl_804c7068, 8) = F32(src, 0x104);
        F32(lbl_804c7068, 0xc) = F32(src, 0x108);
        F32(lbl_804c7068, 0x10) = F32(src, 0x10c);
        u8* part = npcAddPart((u8*)PTR(lbl_805aea10, 0x20), lbl_804c7068);
        R32(part, 0x378) = 2;
    }
}
}
