#include <common.h>

extern "C" {

typedef struct Vec3_A460 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_A460;

typedef struct Part8020A460 {
    u8 pad_00[0x20];
    Vec3_A460 pos;   // 0x20
} Part8020A460;

typedef struct Npc8020A460 {
    u8 pad_00[0x444];
    f32 dt;          // 0x444
} Npc8020A460;

typedef struct Evt8020A460 {
    u8 pad_00[0x74];
    f32 timer;       // 0x74
    f32 duration;    // 0x78
    Vec3_A460 start9; // 0x7c
    Vec3_A460 start8; // 0x88
    u8 pad_94[0xd4];
    Npc8020A460 * npc; // 0x168
} Evt8020A460;

extern Part8020A460 * npcGetPartById(Npc8020A460 * npc, s32 partId);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);

s32 func_8020a460(Evt8020A460 * evt, s32 isFirstCall);

s32 func_8020a460(Evt8020A460 * evt, s32 isFirstCall) {
    Npc8020A460 * npc = evt->npc;
    Vec3_A460 tmp = { 0.0f, 0.0f, 0.0f };
    Part8020A460 * p9 = npcGetPartById(npc, 9);
    Part8020A460 * p8 = npcGetPartById(npc, 8);

    if (isFirstCall != 0) {
        evt->timer = 0.0f;
        evt->duration = 0.5f;
        evt->start9.x = p9->pos.x;
        evt->start9.y = p9->pos.y;
        evt->start9.z = p9->pos.z;
        evt->start8.x = p8->pos.x;
        evt->start8.y = p8->pos.y;
        evt->start8.z = p8->pos.z;
    }

    evt->timer += npc->dt;
    if (evt->timer >= evt->duration) {
        evt->timer = evt->duration;
    }

    tmp.x = intplGetValue(11, evt->start9.x, 85.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    tmp.y = intplGetValue(11, evt->start9.y, 60.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    tmp.z = intplGetValue(11, evt->start9.z, 100.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    p9->pos.x = tmp.x;
    p9->pos.y = tmp.y;
    p9->pos.z = tmp.z;

    tmp.x = intplGetValue(11, evt->start8.x, -50.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    tmp.y = intplGetValue(11, evt->start8.y, 60.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    tmp.z = intplGetValue(11, evt->start8.z, -100.0f, (s32)(1024.0f * evt->timer), (s32)(1024.0f * evt->duration));
    p8->pos.x = tmp.x;
    p8->pos.y = tmp.y;
    p8->pos.z = tmp.z;

    if (evt->timer >= evt->duration) {
        return 2;
    }
    return 0;
}

}
