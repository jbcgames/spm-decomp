#include <common.h>

extern "C" {

extern u8 lbl_80472840[];

f32 animPoseGetLoopTimes(s32 poseId);
f64 sin(f64 x);
f64 cos(f64 x);
void func_801c2558(u8 *part, void *arg);

void func_801f68ac(u8 *part, void *arg);

void func_801f68ac(u8 *part, void *arg) {
    u8 *npc = *(u8 **)(part + 0x388);
    f32 loop = animPoseGetLoopTimes(*(s32 *)(npc + 0x44));
    f32 baseX = *(f32 *)(lbl_80472840 + 0x84);
    f32 baseY = *(f32 *)(lbl_80472840 + 0x88);
    f32 baseZ = *(f32 *)(lbl_80472840 + 0x8c);

    *(f32 *)(part + 0x20) = baseX;
    *(f32 *)(part + 0x24) = baseY;
    *(f32 *)(part + 0x28) = baseZ;

    switch (*(s32 *)(npc + 0x10c)) {
        case 0:
            *(f32 *)(part + 0x20) = baseX + 5.0f;
            *(f32 *)(part + 0x24) += 2.0f * (f32)sin(6.2831855f * (loop / 0.33846155f - 0.2f)) + 1.2f;
            break;
        case 1:
        case 2:
            *(f32 *)(part + 0x20) = baseX + 4.0f;
            *(f32 *)(part + 0x24) = baseY + 4.0f;
            break;
        case 0x1a: {
            f32 t = 15.0f * loop;
            if (t < 6.5f) {
                *(f32 *)(part + 0x20) -= 36.0f * (f32)sin(1.5707964f * (t / 6.0f)) + 2.0f;
                *(f32 *)(part + 0x24) += 9.0f * (f32)cos(1.5707964f * (t / 6.0f)) - 3.0f;
            } else if (t < 11.5f) {
                *(f32 *)(part + 0x20) -= 44.0f * (f32)cos(3.1415927f * ((t - 7.0f) / 6.0f)) - 8.0f;
                *(f32 *)(part + 0x24) += 14.0f * (f32)sin(4.712389f * ((t - 7.0f) / 5.0f)) + 2.0f;
            } else {
                *(f32 *)(part + 0x20) = baseX + 35.0f;
                *(f32 *)(part + 0x24) = baseY - *(f32 *)(lbl_80472840 + 0x88);
            }
            break;
        }
        case 0x1b: {
            f32 t = 14.0f * loop;
            if (t < 3.5f) {
                *(f32 *)(part + 0x20) = baseX + 35.0f;
                *(f32 *)(part + 0x24) = baseY - *(f32 *)(lbl_80472840 + 0x88);
            } else if (t < 8.5f) {
                *(f32 *)(part + 0x20) += 30.0f * (f32)cos(1.5707964f * ((t - 4.0f) * 0.25f)) + 5.0f;
                *(f32 *)(part + 0x24) += 33.0f * (f32)sin(1.5707964f * ((t - 4.0f) * 0.25f)) - 25.0f;
            } else {
                *(f32 *)(part + 0x20) = baseX + 4.0f;
                *(f32 *)(part + 0x24) = baseY + 4.0f;
            }
            break;
        }
    }

    func_801c2558(part, arg);
}

}
