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
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ s32 type;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 maxTimer;
    /* 0x18 */ void * handle;
} EffEventQuizWork;

EffEntry * func_800b406c(s32 type, f32 x, f32 y, f32 z);
void func_800b4174(EffEntry * entry);
void func_800b41fc(s32 cameraId, void * param);

EffEntry * func_800b406c(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "event_quiz";
    EffEventQuizWork * wp = (EffEventQuizWork *)__memAlloc(HEAP_EFFECT, sizeof(EffEventQuizWork));
    entry->userWork = wp;
    entry->mainFunc = func_800b4174;
    entry->flags |= 2;
    wp->type = type;
    Vec3 pos = { x, y, z };
    wp->pos = pos;
    wp->handle = func_8005fc64("event_quiz", "A");
    wp->maxTimer = func_8005fe84();
    wp->timer = 0;
    return entry;
}

void func_800b4174(EffEntry * entry) {
    EffEventQuizWork * wp = (EffEventQuizWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (wp->timer > wp->maxTimer) {
        effDelete(entry);
        return;
    }
    wp->timer++;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&wp->pos), func_800b41fc, entry);
}

void func_800b41fc(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffEventQuizWork * wp = (EffEventQuizWork *)entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    func_8005f82c(wp->handle, mtx, (f32)(wp->timer - 1));
}

}
