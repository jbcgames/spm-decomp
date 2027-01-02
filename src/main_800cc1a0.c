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
typedef struct { f32 v[7][8]; } Tbl56;
extern Tbl56 lbl_8032ba40;
extern u8* gp;
void animPoseRelease(s32);
void effDelete(void*);
void* animPoseGetAnimPosePtr(s32);
void* animPoseGetAnimDataPtr(s32);
void animPoseMain(s32);
void animPoseSetFlagF0On(s32, u32);
void animPoseSetMaterialEvtColor(s32, GXColor*);
f32 animPoseGetLoopTimes(s32);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, void*, void*, f32);
void func_800cc374(s32, void*);

void func_800cc1a0(void* eff);
void func_800cc1a0(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    Vec pos;
    s32 type;
    pos.x = F32(work, 0x4);
    pos.y = F32(work, 0x8);
    pos.z = F32(work, 0xc);
    type = R32(work, 0x0);
    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= ~4;
        if (R32(work, 0x30) != -1) {
            animPoseRelease(R32(work, 0x30));
        }
        effDelete(eff);
        return;
    }
    if (R32(work, 0x30) != -1) {
        u8* pose = (u8*)animPoseGetAnimPosePtr(R32(work, 0x30));
        u8* data = (u8*)animPoseGetAnimDataPtr(R32(work, 0x30));
        Tbl56 tbl;
        f32 total;
        f32 start;
        f32 cur;
        animPoseMain(R32(work, 0x30));
        total = F32(PTR(data, 0x24), 0x8);
        tbl = lbl_8032ba40;
        cur = F32(pose, 0x24);
        start = tbl.v[type][R32(gp, 0x8)];
        if (cur > start) {
            f32 alpha = 1.0f - (cur - start) / (total - start);
            GXColor col;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            animPoseSetFlagF0On(R32(work, 0x30), 0x2000);
            col.r = 255;
            col.g = 255;
            col.b = 255;
            col.a = (u8)(s32)(255.0f * alpha);
            animPoseSetMaterialEvtColor(R32(work, 0x30), &col);
        }
        if (animPoseGetLoopTimes(R32(work, 0x30)) >= 1.0f) {
            animPoseRelease(R32(work, 0x30));
            effDelete(eff);
            return;
        }
    }
    dispEntry(11, 13, (void*)func_800cc374, eff, dispCalcZ(&pos));
}
}
