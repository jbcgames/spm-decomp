#include <common.h>

extern "C" {

typedef struct {
    const char *pose;
    const char *anim;
} PoseAnimPair;

extern PoseAnimPair lbl_8040a6f8[];

u8 *effEntry(void);
u8 *marioGetPtr(void);
void *__memAlloc(s32 heap, s32 size);
s32 animPoseEntry(const char *name, s32 group);
void animPoseSetAnim(s32 id, const char *anim, s32 flag);
s32 rand(void);
f32 func_801317a0(void);
f32 func_801318f8(void);
f32 frand(f32 max);
f64 sin(f64 x);
f64 cos(f64 x);
void func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800cee68(u8 *eff);

u8 *func_800ceb80(s32 type, f32 x, f32 y, f32 z);

u8 *func_800ceb80(s32 type, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    u8 *mario = marioGetPtr();
    *(const char **)(eff + 0x14) = "UltraMario2";
    s32 count = 0x21;
    *(s32 *)(eff + 0x8) = count;
    u8 *work = (u8 *)__memAlloc(4, count * 0x38);
    *(u8 **)(eff + 0xc) = work;
    *(void (**)(u8 *))(eff + 0x10) = func_800cee68;
    *(u16 *)(eff + 0x0) |= 2;

    *(s32 *)(work + 0x0) = type;
    *(f32 *)(work + 0xc) = x;
    *(f32 *)(work + 0x10) = y;
    *(f32 *)(work + 0x14) = z;
    *(s32 *)(work + 0x4) = 0x3c;
    *(s32 *)(work + 0x8) = 0;

    s32 poseId = animPoseEntry(lbl_8040a6f8[*(s8 *)(mario + 0x38)].pose, 0);
    *(s32 *)(work + 0x34) = poseId;
    animPoseSetAnim(poseId, lbl_8040a6f8[*(s8 *)(mario + 0x38)].anim, 1);
    *(s32 *)(work + 0x2c) = 0xff;

    u8 *p = work + 0x38;
    s32 delay = 4;
    for (s32 i = 1; i < *(s32 *)(eff + 0x8); i++) {
        f32 angle = (f32)(rand() % 360);
        f32 w = func_801317a0();
        f32 h = func_801318f8();
        *(f32 *)(p + 0xc) = -w * 0.5f + frand(w * 0.5f - (-w * 0.5f));
        *(f32 *)(p + 0x10) = frand(h);
        *(f32 *)(p + 0x14) = -w * 0.5f + frand(w * 0.5f - (-w * 0.5f));
        *(f32 *)(p + 0x18) = 4.0f * (f32)sin(0.017453292f * angle);
        *(f32 *)(p + 0x1c) = 4.0f * (f32)cos(0.017453292f * angle);
        *(f32 *)(p + 0x20) = 14.0f;
        *(f32 *)(p + 0x24) = 1.0f;
        *(s32 *)(p + 0x2c) = 0xff;
        *(s32 *)(p + 0x30) = delay;
        delay += 3;
        *(s32 *)(p + 0x34) = poseId;
        p += 0x38;
    }

    func_800c7944(8, x, y, z, 2.0f);
    return eff;
}

}
