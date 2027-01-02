#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern void * func_8005fc64(const char * group, const char * name);
extern s32 func_8005fe84(void);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 ox;
    /* 0x0C */ f32 oy;
    /* 0x10 */ s32 pad_10;
} EffDotKirakiraSub;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * handle;
    /* 0x18 */ s32 maxTimer;
    /* 0x1C */ EffDotKirakiraSub sub[1];
} EffDotKirakiraWork;

EffEntry * func_800ab688(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800ab7c4(EffEntry * entry);
void func_800ab89c(s32 cameraId, void * param);

EffEntry * func_800ab688(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "dot_kirakira";
    EffDotKirakiraWork * wp = (EffDotKirakiraWork *)__memAlloc(HEAP_EFFECT, sizeof(EffDotKirakiraWork));
    entry->userWork = wp;
    entry->mainFunc = func_800ab7c4;
    entry->flags |= 2;
    wp->type = type;
    wp->handle = func_8005fc64("dot_kirakira", "A");
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->scale = scale;
    wp->maxTimer = func_8005fe84();
    for (s32 i = 0; i < 1; i++) {
        wp->sub[i].active = 1;
        wp->sub[i].timer = -i * 10;
        wp->sub[i].ox = frand(10.0f) - 5.0f;
        wp->sub[i].oy = frand(10.0f) - 5.0f;
    }
    return entry;
}

void func_800ab7c4(EffEntry * entry) {
    s32 alive = 0;
    EffDotKirakiraWork * wp = (EffDotKirakiraWork *)entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 1; i++) {
        if (wp->sub[i].active) {
            if (wp->sub[i].timer > wp->maxTimer) {
                wp->sub[i].active = 0;
            } else {
                wp->sub[i].timer++;
                alive = 1;
            }
        }
    }
    if (!alive) {
        effDelete(entry);
        return;
    }
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->x;
    pos.y = wp->y;
    pos.z = wp->z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(CAM_ID_3D, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800ab89c, entry);
}

void func_800ab89c(s32, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffDotKirakiraWork * wp = (EffDotKirakiraWork *)entry->userWork;
    Mtx34 base;
    Mtx34 tmp;
    Mtx34 mtx;
    PSMTXTrans(base, wp->x, wp->y, wp->z + 50.0f);
    for (s32 i = 0; i < 1; i++) {
        if (wp->sub[i].active && wp->sub[i].timer > 0) {
            PSMTXTrans(tmp, wp->sub[i].ox, wp->sub[i].oy, 0.0f);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(base, tmp, mtx);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
            func_8005f82c(wp->handle, mtx, (f32)(wp->sub[i].timer - 1));
        }
    }
}

}
