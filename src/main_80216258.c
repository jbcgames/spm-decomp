#include <common.h>

extern "C" {

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx34[3][4];
typedef Mtx34 Mtx;

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);


void* animPoseGetAnimPosePtr(s32 id);
s32 func_8013262c(void);
void sincosf(f32 ang, f32* s, f32* c);
void func_801326c8(s32 idx, Vec* out);
f32 func_80132b48(s32 idx);
f32 func_8013294c(s32 idx);
extern f32 lbl_804ac800[];

s32 func_80216258(u8* npc);
s32 func_80216258(u8* npc) {
    animPoseGetAnimPosePtr(*(s32*)(npc + 0x44));
    s32 cnt = func_8013262c();
    for (s32 i = 1; i < 10; i++) {
        f32 s, c;
        sincosf(lbl_804ac800[i], &s, &c);
        Vec pos;
        pos.x = *(f32*)(npc + 0x2a0);
        pos.y = *(f32*)(npc + 0x2a4) + 23.0f - 39.0f * c;
        pos.z = *(f32*)(npc + 0x2a8);
        if (*(s32*)(npc + 0x2ec) == 0) {
            pos.x += 2.0f * (f32)*(s32*)(npc + 0x508) + 39.0f * s * (f32)*(s32*)(npc + 0x508);
        } else {
            pos.z += 2.0f * (f32)*(s32*)(npc + 0x508) + 39.0f * s * (f32)*(s32*)(npc + 0x508);
        }
        for (s32 j = 0; j < cnt; j++) {
            Vec bpos;
            func_801326c8(j, &bpos);
            f32 h = func_80132b48(j);
            f32 hw = 0.5f * func_8013294c(j);
            f32 hd = 0.5f * func_8013294c(j);
            if (bpos.x - hw <= pos.x + 15.0f && pos.x - 15.0f <= bpos.x + hw) {
                if (bpos.y + 0.5f * h >= pos.y - 15.0f && bpos.y - 0.5f * h <= pos.y + 15.0f) {
                    if (*(s32*)(npc + 0x2ec) == 1) {
                        if (bpos.z - hd > pos.z + 15.0f || pos.z - 15.0f > bpos.z + hd) {
                            continue;
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

}
