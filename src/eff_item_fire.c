#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <spm/spmario_snd.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 pad_05[3];
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 rotZ;
    /* 0x1C */ s32 handleA;
    /* 0x20 */ s32 handleB;
    /* 0x24 */ s32 duration;
    /* 0x28 */ s32 timer;
    /* 0x2C */ s32 maxCount;
    /* 0x30 */ s32 spawnCount;
    /* 0x34 */ s32 spawnTimer;
    /* 0x38 */ s32 spawnInterval;
    /* 0x3C */ u8 unk_3c[0x1C];
} EffItemFireWork;

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);
extern void func_8005fb68(s32);
extern EffEntry *func_800987a4(s32, f32, f32, f32, f32);
extern void func_8009897c(EffEntry *, s16);
extern void func_80094020(s32, f32, f32, f32, u8);

EffEntry *func_800a0d24(s32 type, s32 maxCount, s32 spawnInterval, u8 unk_04, f32 x, f32 y, f32 z, f32 scale);
void func_800a0e78(EffEntry *entry);
void func_800a0e84(EffEntry *entry);
void func_800a0e90(EffEntry *entry, s16 val);
void func_800a0e9c(EffEntry *entry);
void func_800a1104(s32 cameraId, EffEntry *entry);

EffEntry *func_800a0d24(s32 type, s32 maxCount, s32 spawnInterval, u8 unk_04, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry *entry = effEntry();
    *(const char **)entry->unknown_0x14 = "item_fire";
    EffItemFireWork *wp = (EffItemFireWork *)__memAlloc(4, sizeof(EffItemFireWork));
    entry->userWork = wp;
    entry->mainFunc = func_800a0e9c;
    entry->flags |= 2;

    wp->type = (s16)type;
    wp->handleA = func_8005fc64("item_fire", "A");
    wp->handleB = func_8005fc64("item_fire", "B");
    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotZ = 0.0f;
    wp->scale = scale;
    wp->duration = func_8005fe84((s32)((u32)wp->handleA | 0xFFFF));
    wp->maxCount = maxCount;
    wp->spawnTimer = spawnInterval;
    wp->spawnInterval = spawnInterval;
    wp->spawnCount = 0;
    wp->timer = 0;
    wp->unk_04 = unk_04;
    ((void (*)(void *))func_80063198)(wp->unk_3c);
    func_800a0e78(entry);
    wp->unk_02 = -1;
    return entry;
}

void func_800a0e78(EffEntry *entry) {
    EffItemFireWork *wp = (EffItemFireWork *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_3c);
}

void func_800a0e84(EffEntry *entry) {
    EffItemFireWork *wp = (EffItemFireWork *)entry->userWork;
    ((void (*)(void *))func_800631b8)(wp->unk_3c);
}

void func_800a0e90(EffEntry *entry, s16 val) {
    EffItemFireWork *wp = (EffItemFireWork *)entry->userWork;
    wp->unk_02 = val;
}

void func_800a0e9c(EffEntry *entry) {
    EffItemFireWork *wp = (EffItemFireWork *)entry->userWork;
    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    switch (wp->type) {
        case 0: {
            if (wp->timer > wp->duration) {
                effDelete(entry);
                return;
            }
            f32 sx, sy, rx;
            ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
                wp->unk_3c, 1, &wp->pos.x, &wp->pos.y, &wp->pos.z, 0, &sx, &sy, 0, &rx, &wp->rotZ, 0.0f, 0.3f);
            Vec3 pos2;
            Vec3 pos;
            pos.x = wp->pos.x;
            pos.y = wp->pos.y;
            pos.z = wp->pos.z;
            pos2.x = pos.x;
            pos2.y = pos.y;
            pos2.z = pos.z;
            if (wp->timer == 0) {
                spsndSFXOn_3D("SFX_I_FIRE1_1", &pos2);
            }
            wp->timer++;
            dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), (DispCallback *)func_800a1104, entry);
            break;
        }
        case 1: {
            if (wp->spawnCount >= wp->maxCount) {
                effDelete(entry);
                return;
            }
            wp->spawnTimer++;
            if (wp->spawnTimer >= wp->spawnInterval) {
                wp->spawnTimer = 0;
                wp->spawnCount++;
                f32 ry = frand(1.0f);
                f32 rx = frand(1.0f) - 0.5f;
                f32 px, py, pz, sx, sy, rx2, ry2;
                if (((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(
                        wp->unk_3c, 1, &px, &py, &pz, 0, &sx, &sy, 0, &rx2, &ry2, rx, ry) != 0) {
                    EffEntry *sub = func_800987a4(0, px, py, pz, wp->scale);
                    func_8009897c(sub, wp->unk_02);
                    func_80094020(1, px, py, pz, wp->unk_04);
                    Vec3 sfxPos;
                    sfxPos.x = px;
                    sfxPos.y = py;
                    sfxPos.z = pz;
                    spsndSFXOn_3D("SFX_I_FIRE1", &sfxPos);
                } else {
                    effDelete(entry);
                }
            }
            break;
        }
    }
}

void func_800a1104(s32 cameraId, EffEntry *entry) {
    EffItemFireWork *wp = (EffItemFireWork *)entry->userWork;
    Mtx34 mtx;
    Mtx34 tmp;
    Mtx34 camRot;
    f32 camRotY = *(f32 *)((u8 *)camGetPtr(cameraId) + 0x180);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(camRot, 'y', -camRotY * 0.017453292f);
    PSMTXTrans(mtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, camRot, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 10.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmp, wp->scale, wp->scale, 1.0f);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);
    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmp, 'z', 0.017453292f * wp->rotZ);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(mtx, tmp, mtx);

    func_8005fb68(0);
    func_8005f82c(wp->handleA, mtx, (f32)(wp->timer - 1));
    func_8005f82c(wp->handleB, mtx, (f32)(wp->timer - 1));
    func_8005fb68(-1);
}

}
