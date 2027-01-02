#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {


extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    u8 active;
    s32 timer;
} EffEventGuideSlot;

typedef struct {
    s32 type;
    Vec3 pos;
    s32 handle;
    f32 scale;
    s32 spawnTimer;
    s32 maxTimer;
    EffEventGuideSlot slots[3];
} EffEventGuideWork;

void func_80098528(EffEntry * entry);
void func_800986b8(s32 cameraId, void * param);

EffEntry * func_80098418(s32 type, f32 x, f32 y, f32 z);

EffEntry * func_80098418(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_guide";
    EffEventGuideWork * wp = (EffEventGuideWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventGuideWork));
    entry->userWork = wp;
    entry->mainFunc = func_80098528;
    entry->flags |= 2;

    wp->handle = func_8005fc64("event_guide", "A");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scale = 1.0f;
    wp->type = type;
    wp->spawnTimer = 0;
    wp->maxTimer = func_8005fe84(wp->handle);
    for (s32 i = 0; i < 3; i++) {
        wp->slots[i].timer = 0;
        wp->slots[i].active = 0;
    }
    return entry;
}

void func_80098528(EffEntry * entry) {
    EffEventGuideWork * wp = (EffEventGuideWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 3; i++) {
        if (!wp->slots[i].active) {
            if (wp->spawnTimer >= 30) {
                wp->spawnTimer = 0;
                wp->slots[i].timer = 0;
                wp->slots[i].active = 1;
            } else {
                continue;
            }
        }
        if (wp->slots[i].timer > wp->maxTimer) {
            wp->slots[i].active = 0;
        }
        wp->slots[i].timer++;
    }
    wp->spawnTimer++;
    wp->scale += 0.01f;
    if (wp->scale > 1.0f) {
        wp->scale = 1.0f;
    }
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800986b8, entry);
}

void func_800986b8(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventGuideWork * wp = (EffEventGuideWork *)entry->userWork;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx2, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx2, mtx1, mtx2);

    for (s32 i = 0; i < 3; i++) {
        if (wp->slots[i].active) {
            func_8005f82c(wp->handle, mtx2, (f32)(wp->slots[i].timer - 1));
        }
    }
}

}
