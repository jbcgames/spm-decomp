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
u8* marioGetPtr(void);
void evtSetValue(u8*, s32, s32);
f32 func_801318bc(void);
f32 func_801c38b4(u8*);
u8* camGetPtr(s32);
f32 func_801c38a4(u8*);
f32 func_801317a0(void);
f32 func_801c38c4(u8*);
f64 fabs(f64);

s32 func_801f0d9c(u8* evt);
s32 func_801f0d9c(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    s32 outVar = args[0];
    s32 hit = 0;
    u8* mario = marioGetPtr();
    u8* npc = (u8*)PTR(evt, 0x168);
    evtSetValue(evt, outVar, 0);
    if (F32(npc, 0x454) < F32(npc, 0x464)) {
        return 2;
    }
    Vec npos, mpos;
    mpos.x = F32(mario, 0x5c);
    mpos.y = F32(mario, 0x60);
    mpos.z = F32(mario, 0x64);
    mpos.y += 0.5f * func_801318bc();
    npos.x = F32(npc, 0x2a0);
    npos.y = F32(npc, 0x2a4);
    npos.z = F32(npc, 0x2a8);
    npos.y += 0.5f * func_801c38b4(npc);
    if (F32(mario, 0x48) <= 0.0f) {
        f32 hy = 0.5f * func_801c38b4(npc) + 0.5f * func_801318bc();
        if ((f32)fabs(mpos.y - npos.y) < 30.0f + hy) {
            if (R32(camGetPtr(5), 0x158) != 1) {
                f32 hz = 0.5f * func_801c38a4(npc) + 0.5f * func_801317a0();
                if ((f32)fabs(mpos.z - npos.z) < 50.0f + hz) {
                    f32 hx = 0.4000000059604645f * func_801c38c4(npc) + 0.4000000059604645f * func_801317a0();
                    if ((f32)fabs(mpos.x - npos.x) < hx) {
                        hit = 1;
                    }
                }
            } else {
                f32 hx = 0.5f * func_801c38a4(npc) + 0.5f * func_801317a0();
                if ((f32)fabs(mpos.x - npos.x) < 50.0f + hx) {
                    hit = 1;
                }
            }
        }
    }
    if (hit) {
        evtSetValue(evt, outVar, 1);
    }
    return 2;
}
}
