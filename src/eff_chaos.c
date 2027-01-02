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
    Vec3 pos;
    f32 scale;
    s32 timer;
    s32 maxTimer;
    s32 handle;
    s32 state;
    s32 type;
    u8 deleting;
    s32 camId;
} EffChaosWork;

static const char * lbl_804093d0[2] = {
    "chaos_start",
    "chaos_end",
};

void func_800ab430(EffEntry * entry);
void func_800ab57c(s32 cameraId, void * param);

EffEntry * func_800ab2ec(s32 type, f32 x, f32 y, f32 z);
void func_800ab3f0(EffEntry * entry, s32 camId);
void func_800ab3fc(EffEntry * entry, Vec3 * pos);

EffEntry * func_800ab2ec(s32 type, f32 x, f32 y, f32 z) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "chaos";
    EffChaosWork * wp = (EffChaosWork *)__memAlloc(HEAP_EFFECT, sizeof(EffChaosWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ab430;
    entry->flags |= 2;

    wp->camId = CAM_ID_3D;
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->type = type;
    wp->state = 0;
    wp->timer = 0;
    wp->handle = func_8005fc64(lbl_804093d0[type], "A");
    wp->maxTimer = func_8005fe84(wp->handle);
    wp->deleting = 0;
    wp->scale = 1.0f;
    return entry;
}

void func_800ab3f0(EffEntry * entry, s32 camId) {
    EffChaosWork * wp = (EffChaosWork *)entry->userWork;
    wp->camId = camId;
}

void func_800ab3fc(EffEntry * entry, Vec3 * pos) {
    if (entry->mainFunc == func_800ab430) {
        EffChaosWork * wp = (EffChaosWork *)entry->userWork;
        wp->pos.x = pos->x;
        wp->pos.y = pos->y;
        wp->pos.z = pos->z;
    }
}

void func_800ab430(EffEntry * entry) {
    EffChaosWork * wp = (EffChaosWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->deleting = 1;
    }
    if (wp->deleting) {
        wp->scale -= 1.0f / 60.0f;
        if (wp->scale < 0.0f) {
            effDelete(entry);
            return;
        }
    }
    switch (wp->state) {
        case 0:
            if (wp->timer > wp->maxTimer) {
                wp->timer = 0;
                wp->handle = func_8005fc64(lbl_804093d0[wp->type], "B");
                wp->maxTimer = func_8005fe84(wp->handle);
                wp->state++;
            }
            break;
        case 1:
            break;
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
    ((void (*)(s32, s8, f32, DispCallback *, void *))dispEntry)(wp->camId, 13, 10.0f + ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800ab57c, entry);
}

void func_800ab57c(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffChaosWork * wp = (EffChaosWork *)entry->userWork;
    Mtx34 mtx3;
    Mtx34 mtx2;
    Mtx34 mtx1;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mtx1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(cameraId) + 0x180));
    PSMTXTrans(mtx3, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx1, mtx3);
    if (wp->type == 1) {
        PSMTXTrans(mtx2, 0.0f, 0.0f, -40.0f);
    } else {
        PSMTXTrans(mtx2, 0.0f, 0.0f, 0.0f);
    }
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(mtx2, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx3, mtx2, mtx3);
    func_8005f82c(wp->handle, mtx3, (f32)(wp->timer - 1));
}

}
