#include <common.h>

extern "C" {

typedef struct Vec3_02F4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_02F4;

typedef struct Part802002F4 {
    u16 id;           // 0x00
    u8 pad_02[0x1e];
    Vec3_02F4 pos;    // 0x20
    u32 flags2c;      // 0x2c
    u8 pad_30[0x68];
    u32 flags98;      // 0x98
    u8 pad_9c[0x2ec];
    void * owner;     // 0x388
} Part802002F4;

extern Part802002F4 * npcGetPartById(void * npc, s32 partId);
extern void PSVECSubtract(const Vec3_02F4 * a, const Vec3_02F4 * b, Vec3_02F4 * ab);
extern void func_801c2558(Part802002F4 * part, s32 arg1);

void func_802002f4(Part802002F4 * part, s32 arg1);

void func_802002f4(Part802002F4 * part, s32 arg1) {
    s32 idx = part->id - 5;
    Part802002F4 * head = npcGetPartById(part->owner, 4);
    Vec3_02F4 base;
    Vec3_02F4 diff;
    Vec3_02F4 pos;

    base = (Vec3_02F4){ 0.0f, 34.8f, 0.0f };
    PSVECSubtract(&head->pos, &base, &diff);

    s32 maxFlag = 0;
    s32 count = (s32)__fabsf((11.0f + diff.y) / 12.0f);
    if (count < 3) {
        count = 3;
    } else if (count > 6) {
        count = 6;
        maxFlag = 1;
    }

    if (maxFlag != 0) {
        part->flags98 &= ~0x80;
        pos.x = base.x + (diff.x * (f32)(idx + 1)) / (f32)(count + 1);
        pos.y = base.y + (diff.y * (f32)(idx + 1)) / (f32)(count + 1);
        pos.z = (f32)idx + (1.0f + (base.z + (diff.z * (f32)(idx + 1)) / (f32)(count + 1)));
        part->flags2c &= ~6;
        part->pos.x = pos.x;
        part->pos.y = pos.y;
        part->pos.z = pos.z;
    } else if (idx >= count) {
        part->flags98 |= 0x80;
        part->flags2c |= 6;
    } else {
        part->flags98 &= ~0x80;
        pos.x = base.x + (diff.x * (f32)(idx + 1)) / (f32)(count + 1);
        pos.y = base.y + (diff.y * (f32)(idx + 1)) / (f32)(count + 1);
        pos.z = (f32)idx + (1.0f + (base.z + (diff.z * (f32)(idx + 1)) / (f32)(count + 1)));
        part->flags2c &= ~6;
        part->pos.x = pos.x;
        part->pos.y = pos.y;
        part->pos.z = pos.z;
    }

    func_801c2558(part, arg1);
}

}
