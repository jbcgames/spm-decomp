#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *, s32);
extern void spsndSFXOn_3D(const char *, void *);

void func_80229f84(u8 *npc, u8 *work);

void func_80229f84(u8 *npc, u8 *work) {
    u8 *part = npcGetPartById(npc, 2);
    if (*(u32 *)(work + 0x364) & 4) {
        return;
    }

    u8 *p = work;
    for (s32 i = 0; i < 0x12; i++, p += 0x30) {
        switch (*(s32 *)(p + 4)) {
        case 0:
            *(s32 *)(p + 4) = 1;
        case 1:
            *(s32 *)(p + 4) = 2;
            *(f32 *)(p + 0x2c) = 5.0f;
            *(f32 *)(p + 0x28) = 0.0f;
            *(f32 *)(p + 0x14) = 0.0f;
        case 2:
            *(f32 *)(p + 0x28) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(p + 0x28) >= *(f32 *)(p + 0x2c)) {
                *(s32 *)(p + 4) = 3;
            }
            break;
        case 9:
            *(s32 *)(p + 4) = 10;
            *(f32 *)(p + 0x2c) = 0.5f;
            *(f32 *)(p + 0x28) = 0.0f;
            *(f32 *)(p + 0x14) = 1.0f;
            if (i == 0) {
                spsndSFXOn_3D("SFX_BS_HANA_FACE_CLOSE1", *(u8 **)(part + 0x388) + 0x2a0);
            }
        case 10:
            *(f32 *)(p + 0x28) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(p + 0x28) >= *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x28) = *(f32 *)(p + 0x2c);
            }
            *(f32 *)(p + 0x18) = 90.0f - (90.0f * *(f32 *)(p + 0x28)) / *(f32 *)(p + 0x2c);
            if (*(f32 *)(p + 0x28) < *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x14) = 1.0f - *(f32 *)(p + 0x28) / *(f32 *)(p + 0x2c);
            } else {
                *(f32 *)(p + 0x14) = 0.0f;
                *(s32 *)(p + 4) = 1;
            }
            break;
        case 3:
            *(s32 *)(p + 4) = 4;
            *(f32 *)(p + 0x2c) = 1.0f;
            *(f32 *)(p + 0x28) = 0.0f;
            *(f32 *)(p + 0x14) = 0.0f;
            if (i == 0) {
                spsndSFXOn_3D("SFX_BS_HANA_FACE_OPEN1", *(u8 **)(part + 0x388) + 0x2a0);
            }
        case 4:
            *(f32 *)(p + 0x28) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(p + 0x28) >= *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x28) = *(f32 *)(p + 0x2c);
            }
            *(f32 *)(p + 0x18) = (90.0f * *(f32 *)(p + 0x28)) / *(f32 *)(p + 0x2c);
            if (*(f32 *)(p + 0x28) < *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x14) = *(f32 *)(p + 0x28) / *(f32 *)(p + 0x2c);
            } else {
                *(f32 *)(p + 0x14) = 1.0f;
                *(s32 *)(p + 4) = 5;
            }
            break;
        case 5:
            *(s32 *)(p + 4) = 6;
            *(f32 *)(p + 0x2c) = 3.0f;
            *(f32 *)(p + 0x28) = 0.0f;
            *(f32 *)(p + 0x14) = 1.0f;
        case 6:
            if (!(*(u32 *)(work + 0x364) & 1)) {
                *(f32 *)(p + 0x28) += *(f32 *)(npc + 0x444);
                if (*(f32 *)(p + 0x28) >= *(f32 *)(p + 0x2c)) {
                    *(s32 *)(p + 4) = 7;
                }
            }
            break;
        case 7:
            *(s32 *)(p + 4) = 8;
            *(f32 *)(p + 0x2c) = 1.0f;
            *(f32 *)(p + 0x28) = 0.0f;
            *(f32 *)(p + 0x14) = 1.0f;
            if (i == 0) {
                spsndSFXOn_3D("SFX_BS_HANA_FACE_CLOSE1", *(u8 **)(part + 0x388) + 0x2a0);
            }
        case 8:
            *(f32 *)(p + 0x28) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(p + 0x28) >= *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x28) = *(f32 *)(p + 0x2c);
            }
            *(f32 *)(p + 0x18) = 90.0f - (90.0f * *(f32 *)(p + 0x28)) / *(f32 *)(p + 0x2c);
            if (*(f32 *)(p + 0x28) < *(f32 *)(p + 0x2c)) {
                *(f32 *)(p + 0x14) = 1.0f - *(f32 *)(p + 0x28) / *(f32 *)(p + 0x2c);
            } else {
                *(f32 *)(p + 0x14) = 0.0f;
                *(s32 *)(p + 4) = 1;
            }
            break;
        }
    }
}

}
