#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ void * animHandle;
    /* 0x18 */ s32 maxFrame;
    /* 0x1C */ s32 frame;
} EffZunbabaWork;

extern void * func_8005fc64(const char * name, s32 param_2);
extern s32 func_8005fe84(void);
extern void func_8005fb5c(s32 param_1);
extern void func_8005f82c(void * handle, Mtx34 mtx, f32 frame);
extern void func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);

static const char * const lbl_804091e8[6] = {
    "zunbaba_cloud1",
    "zunbaba_cloud2",
    "zunbaba_cloud3",
    "zunbaba_smoke1",
    "zunbaba_smoke1",
    NULL,
};

EffEntry * func_800930d4(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_80093200(EffEntry * entry);
void func_80093408(s32 cameraId, void * param);

EffEntry * func_800930d4(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "zunbaba";
    EffZunbabaWork * wp = (EffZunbabaWork *)__memAlloc(HEAP_EFFECT, sizeof(EffZunbabaWork));
    entry->userWork = wp;
    entry->mainFunc = func_80093200;
    const char * name = lbl_804091e8[type];
    entry->flags |= 2;
    wp->animHandle = func_8005fc64(name, 0);
    wp->pos.x = x;
    wp->pos.y = y - 2.0f;
    wp->pos.z = z;
    wp->type = type;
    wp->maxFrame = func_8005fe84();
    wp->frame = 0;
    wp->scale = scale;
    if ((u32)(type - 3) <= 1) {
        wp->maxFrame += 0x168;
    }
    return entry;
}

void func_80093200(EffEntry * entry) {
    EffZunbabaWork * wp = (EffZunbabaWork *)entry->userWork;

    if (entry->flags & EFF_FLAG_SOFT_DELETED) {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (wp->frame > wp->maxFrame) {
        effDelete(entry);
        return;
    }

    Vec3 pos2;
    if ((u32)(wp->type - 3) <= 1 && (wp->frame & 0x3F) == 0) {
        Mtx34 rotMtx;
        Vec3 vec;
        f32 scale = wp->scale;
        ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
            rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(CAM_ID_3D)->targetAngle));
        if (wp->type == 3) {
            vec.x = -0.4f * wp->scale * 100.0f;
            vec.y = 0.0f;
            vec.z = 1.0f;
            ((void (*)(Mtx34, Vec3 *, Vec3 *))PSMTXMultVec)(rotMtx, &vec, &vec);
            func_800c7944(0x18, wp->pos.x + vec.x, wp->pos.y + vec.y, wp->pos.z + vec.z, 3.5f * scale);
        }
        if (wp->type == 4) {
            vec.x = 0.4f * wp->scale * 100.0f;
            vec.y = 0.0f;
            vec.z = 1.0f;
            ((void (*)(Mtx34, Vec3 *, Vec3 *))PSMTXMultVec)(rotMtx, &vec, &vec);
            func_800c7944(0x18, wp->pos.x + vec.x, wp->pos.y + vec.y, wp->pos.z + vec.z, 3.5f * scale);
        }
    }

    wp->frame++;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    if ((u32)(wp->type - 3) > 1) {
        dispEntry(CAM_ID_3D, 10, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_80093408, entry);
    }
}

void func_80093408(s32 cameraId, void * param) {
    EffEntry * entry = (EffEntry *)param;
    EffZunbabaWork * wp = (EffZunbabaWork *)entry->userWork;
    Mtx34 mtx1;
    Mtx34 mtx2;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, char, f32))PSMTXRotRad)(
        rotMtx, 'y', (f32)DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle));
    PSMTXTrans(mtx1, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, rotMtx, mtx1);
    PSMTXTrans(mtx2, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx1, mtx2, mtx1);

    func_8005fb5c(1);
    func_8005f82c(wp->animHandle, mtx1, (f32)(wp->frame - 1));
    func_8005fb5c(2);
    func_8005f82c(wp->animHandle, mtx1, (f32)(wp->frame - 1));
    func_8005fb5c(-1);
}

}
