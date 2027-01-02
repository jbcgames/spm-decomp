#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 maxTimer;
    /* 0x14 */ void * handle;
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 type;
    /* 0x20 */ u8 endFlag;
    /* 0x24 */ s32 duration;
} EffEventEnmagicWork;

EffEntry * func_800aaff4(s32 type, f32 x, f32 y, f32 z, s32 duration);
void func_800ab0c4(EffEntry * entry);
void func_800ab0d4(EffEntry * entry);
void func_800ab228(s32 cameraId, void * param);

EffEntry * func_800aaff4(s32 type, f32 x, f32 y, f32 z, s32 duration) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_enmagic";
    EffEventEnmagicWork * wp = (EffEventEnmagicWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventEnmagicWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ab0d4;
    entry->flags |= 2;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->type = type;
    wp->state = 0;
    wp->timer = 0;
    wp->handle = func_8005fc64("event_enmagic", "A1");
    wp->maxTimer = func_8005fe84();
    wp->endFlag = 0;
    wp->duration = duration;
    return entry;
}

void func_800ab0c4(EffEntry * entry) {
    EffEventEnmagicWork * wp = (EffEventEnmagicWork *)entry->userWork;
    wp->endFlag = 1;
}

void func_800ab0d4(EffEntry * entry) {
    EffEventEnmagicWork * wp = (EffEventEnmagicWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (wp->state) {
        case 0:
            if (wp->timer > wp->maxTimer) {
                wp->timer = 0;
                wp->handle = func_8005fc64("event_enmagic", "B1");
                wp->maxTimer = func_8005fe84();
                wp->state++;
            }
            break;
        case 1:
            if (wp->endFlag || (wp->duration != -1 && wp->timer > wp->duration)) {
                wp->timer = 0;
                wp->handle = func_8005fc64("event_enmagic", "C1");
                wp->maxTimer = func_8005fe84();
                wp->state++;
            }
            break;
    }
    wp->timer++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800ab228, entry);
}

void func_800ab228(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffEventEnmagicWork * wp = (EffEventEnmagicWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx, wp->x, wp->y, wp->z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 0.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
