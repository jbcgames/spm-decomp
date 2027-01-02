#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void * handle);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ Vec3 pos;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 maxTimer[3];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ void * handles[3];
    /* 0x34 */ s32 state;
    /* 0x38 */ s32 camId;
    /* 0x3C */ s32 softDeleted;
    /* 0x40 */ s32 mode;
} EffMiniSpinWork;

EffEntry * func_802547d8(s32 unk24, s32 camId, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY);
void func_802548f0(EffEntry * entry, f32 x, f32 y, f32 z);
void func_80254904(EffEntry * entry);
void func_80254ab0(s32 cameraId, void * param);
void func_80254b74(s32 cameraId, void * param);
s32 func_80254c44(EffEntry * entry);
void func_80254c50(EffEntry * entry, s32 mode);

EffEntry * func_802547d8(s32 unk24, s32 camId, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "mini_spin";
    EffMiniSpinWork * wp = (EffMiniSpinWork *)__memAlloc(HEAP_EFFECT, sizeof(EffMiniSpinWork));
    entry->userWork = wp;
    entry->mainFunc = func_80254904;
    entry->flags |= 2;
    wp->unk24 = unk24;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->scaleX = scaleX;
    wp->scaleY = scaleY;
    wp->handles[0] = func_8005fc64("mini_spin", "A");
    wp->handles[1] = func_8005fc64("mini_spin", "B");
    wp->handles[2] = func_8005fc64("mini_spin", "C");
    wp->timer = 0;
    wp->maxTimer[0] = func_8005fe84(wp->handles[0]);
    wp->maxTimer[1] = func_8005fe84(wp->handles[1]);
    wp->maxTimer[2] = func_8005fe84(wp->handles[2]);
    wp->state = 0;
    wp->camId = camId;
    wp->softDeleted = 0;
    wp->mode = 0;
    return entry;
}

void func_802548f0(EffEntry * entry, f32 x, f32 y, f32 z) {
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
}

void func_80254904(EffEntry * entry) {
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        wp->softDeleted = 1;
        return;
    }
    switch (wp->state) {
        case 0:
            if (wp->timer > wp->maxTimer[0]) {
                wp->timer = 0;
                wp->state++;
            }
            break;
        case 1:
            if (wp->timer > wp->maxTimer[1]) {
                wp->timer = 0;
                if (wp->mode == 1) {
                    wp->state++;
                }
            }
            break;
        case 2:
            if (wp->timer > wp->maxTimer[2]) {
                wp->mode = 2;
                wp->state++;
            }
            break;
        case 3:
            if (wp->softDeleted != 0) {
                effDelete(entry);
            }
            return;
    }
    if (wp->softDeleted != 0) {
        effDelete(entry);
        return;
    }
    wp->timer++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    if (wp->camId != 11) {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80254b74, entry);
    } else {
        ((void (*)(s32, s32, f32, DispCallback *, void *))dispEntry)(wp->camId, 4, 800.0f, func_80254ab0, entry);
    }
}

void func_80254ab0(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXScale(tmp, 2.0f, 2.0f, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    PSMTXScale(tmp, wp->scaleX, wp->scaleY, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handles[wp->state], mtx, (f32)(wp->timer - 1));
}

void func_80254b74(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 rotY;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(rotY, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, rotY, mtx);
    PSMTXScale(tmp, wp->scaleX, wp->scaleY, wp->scaleX);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    func_8005f82c(wp->handles[wp->state], mtx, (f32)(wp->timer - 1));
}

s32 func_80254c44(EffEntry * entry) {
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    return wp->mode;
}

void func_80254c50(EffEntry * entry, s32 mode) {
    EffMiniSpinWork * wp = (EffMiniSpinWork *)entry->userWork;
    wp->mode = mode;
}

}
