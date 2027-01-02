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
void* evtNpcNameToPtr(void*, s32);
void evtSetValue(void*, s32, s32);
void* npcGetWorkPtr(void);

s32 func_80205124(void* evt, s32 isFirstCall);
s32 func_80205124(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* target = (u8*)evtNpcNameToPtr(evt, evtGetValue(evt, args[0]));
    s32 outVar = args[1];
    s32 flag = evtGetValue(evt, args[2]);
    f32 xMax = F32(npc, 0x2a0);
    f32 xMin = F32(target, 0x2a0);
    u8* wp;
    s32 count;
    u8* entry;
    s32 i;
    (void)isFirstCall;

    if (xMax < xMin) {
        f32 tmp = xMax;
        xMax = xMin;
        xMin = tmp;
    }
    evtSetValue(evt, outVar, 1);
    wp = (u8*)npcGetWorkPtr();
    count = R32(wp, 0x4);
    entry = (u8*)PTR(wp, 0x8);
    for (i = 0; i < count; i++, entry += 0x748) {
        if (!(U32(entry, 0x8) & 1)) continue;
        if (F32(entry, 0x2a0) < xMin || F32(entry, 0x2a0) > xMax) continue;
        if (!(U32(entry, 0x10) & 3)) continue;
        if (R32(entry, 0x2f8) == 3) {
            return 2;
        }
        if (R32(entry, 0x2f8) == 2) {
            if (flag > 0) {
                if (R32(npc, 0x508) > 0) {
                    if (F32(entry, 0x2a0) <= F32(npc, 0x2a0) + 50.0f) return 2;
                } else {
                    if (F32(entry, 0x2a0) > F32(npc, 0x2a0) - 50.0f) return 2;
                }
            }
            if (R32(target, 0x508) > 0) {
                if (F32(entry, 0x2a0) < F32(target, 0x2a0) + 50.0f) return 2;
            } else {
                if (F32(entry, 0x2a0) > F32(target, 0x2a0) - 50.0f) return 2;
            }
        }
    }
    if (R32(target, 0x10c) == 0x19) {
        return 2;
    }
    evtSetValue(evt, outVar, 0);
    return 2;
}
}
