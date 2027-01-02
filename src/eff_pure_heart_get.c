#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(u32 handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_8005fb68(s32 mode);
extern void func_8005fc48(s32 mode, f32 u, f32 v);
extern s32 func_80060c58(const char * name);

typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 maxTimer;
    /* 0x08 */ s32 type;
    /* 0x0C */ void * handleA;
    /* 0x10 */ void * handleB;
    /* 0x14 */ void * handleC;
    /* 0x18 */ s32 state;
    /* 0x1C */ u8 unk_1C;
} EffPureHeartGetWork;

EffEntry * func_800acc54(s32 type);
s32 func_800accd4(EffEntry * entry);
void func_800accfc(EffEntry * entry);
void func_800ace44(s32 cameraId, void * param);

EffEntry * func_800acc54(s32 type) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pure_heart_get";
    EffPureHeartGetWork * wp = (EffPureHeartGetWork *)__memAlloc(HEAP_EFFECT, sizeof(EffPureHeartGetWork));
    entry->userWork = wp;
    entry->mainFunc = func_800accfc;
    entry->flags |= 2;
    wp->type = type;
    wp->state = 0;
    wp->unk_1C = 0;
    return entry;
}

s32 func_800accd4(EffEntry * entry) {
    EffPureHeartGetWork * wp = (EffPureHeartGetWork *)entry->userWork;
    if (wp->state == 1) {
        wp->state++;
        return 1;
    }
    return 0;
}

void func_800accfc(EffEntry * entry) {
    EffPureHeartGetWork * wp = (EffPureHeartGetWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (wp->state) {
        case 0:
            if (func_80060c58("effdata_sub_pure_heart_get")) {
                wp->handleA = func_8005fc64("pure_heart_get", "A");
                wp->handleB = func_8005fc64("pure_heart_get", "B");
                wp->handleC = func_8005fc64("pure_heart_get", "C");
                wp->timer = 0;
                wp->maxTimer = func_8005fe84((u32)wp->handleA | 0xFFFF);
                wp->state++;
            }
            break;
        case 1:
            if (wp->unk_1C) {
                wp->state++;
            }
            break;
        case 2:
            if (wp->timer > wp->maxTimer) {
                func_80060c58(NULL);
                effDelete(entry);
            } else {
                wp->timer++;
                dispEntry(CAM_ID_2D, 4, 800.0f, func_800ace44, entry);
            }
            break;
    }
}

void func_800ace44(s32, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffPureHeartGetWork * wp = (EffPureHeartGetWork *)entry->userWork;
    if (!func_80060c58("effdata_sub_pure_heart_get")) {
        return;
    }
    Mtx34 mtx;
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(mtx, 2.0f, 2.0f, 1.0f);
    func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
    func_8005fb68(1);
    func_8005fc48(1, 0.0f, 0.02f * -(f32)wp->timer);
    func_8005f82c(wp->handleC, mtx, (f32)(wp->timer - 1));
    func_8005fc48(0, 0.0f, 0.0f);
    func_8005fb68(-1);
    func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
}

}
