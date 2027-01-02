#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef f32 Mtx[3][4];

typedef struct {
    u8 pad00[0x14];
    u32 frameCount;
    u8 pad18[0x2];
    u16 fbWidth;
    u8 pad1c[0xa8];
    s32 field_0xc4;
} GlobalWork800ccc6c;

typedef struct {
    u8 pad000[0x18c];
    f32 field_0x18c;
} Cam800ccc6c;

typedef struct {
    s32 type;
    Vec3 pos;
    f32 scale;
    s32 field_0x14;
    f32 vy;
    f32 gravity;
    s32 animPoseId;
    s32 state;
    s32 timer;
    f32 vx;
    s32 sfxId;
} EffSheepData;

typedef struct EffEntry800ccc6c {
    u16 flags;
    u8 pad02[0x6];
    s32 count;
    EffSheepData *data;
    void (*mainFunc)(struct EffEntry800ccc6c *entry);
    const char *name;
} EffEntry800ccc6c;

extern "C" {
extern GlobalWork800ccc6c *gp;

EffEntry800ccc6c *effEntry(void);
void *__memAlloc(s32 heap, u32 size);
s32 irand(s32 max);
f32 frand(f32 max);
Cam800ccc6c *camGetPtr(s32 id);
void animPoseRelease(s32 id);
void spsndSFXOff(s32 id);
void effDelete(EffEntry800ccc6c *entry);
s32 animGroupBaseAsync(const char *name, s32 param2, void *param3);
s32 animPoseEntry(const char *name, s32 param2);
void animPoseSetAnim(s32 id, const char *anim, s32 param3);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseMain(s32 id);
s32 spsndSFXOn_3D(const char *name, Vec3 *pos);
void spsndSetSfxPlayerPos(s32 id, Vec3 *pos);
void *func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800c977c(void *eff, s32 param2);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void animPoseDrawMtx(s32 id, Mtx m, s32 xluMode, f32 rotY, f32 scale);

EffEntry800ccc6c *func_800ccc6c(s32 param1, f32 x, f32 y, f32 z);
void func_800ccfa4(EffEntry800ccc6c *entry);
void func_800cd440(s32 camId, void *param);
}

EffEntry800ccc6c *func_800ccc6c(s32 param1, f32 x, f32 y, f32 z) {
    EffEntry800ccc6c *entry = effEntry();
    entry->name = "sheep";
    entry->count = 101;
    EffSheepData *data = (EffSheepData *)__memAlloc(4, entry->count * sizeof(EffSheepData));
    entry->data = data;
    entry->mainFunc = func_800ccfa4;
    entry->flags |= 2;

    data->type = param1;
    data->pos.x = x;
    data->pos.y = y;
    data->pos.z = z;
    data->scale = 1.0f;
    data->state = 0;
    data->animPoseId = -1;

    EffSheepData *p = data + 1;
    for (s32 i = 1; i < entry->count; i++, p++) {
        p->type = (irand(100) < 20) ? 1 : 0;
        p->pos.x = -400.0f;
        p->pos.y = -200.0f + frand(400.0f);
        p->pos.z = 0.0f;
        p->animPoseId = -1;
        p->state = 0;
        p->scale = 1.5f * ((f32)(irand(5) + 8) / 10.0f);
        p->vx = (f32)(irand(20) + 30) / 10.0f;
        p->timer = i + irand(40);
        p->pos.z = (f32)(100 - irand(200));

        if (p->type != 0) {
            s32 frames = (s32)((f32)(irand(25) + 25) / p->vx);
            p->field_0x14 = frames;
            p->gravity = 0.1f;
            p->vy = p->gravity * (f32)frames / 2.0f;
        }

        if (entry->count - 1 == i) {
            p->pos.y = 0.0f;
            p->pos.z = 0.0f;
            p->type = 0;
            p->scale = 1.0f;
            p->timer = entry->count + 200;
        }

        Cam800ccc6c *cam = camGetPtr(11);
        p->pos.x *= (f32)gp->fbWidth * cam->field_0x18c / 608.0f;
    }

    return entry;
}

void func_800ccfa4(EffEntry800ccc6c *entry) {
    EffSheepData *data;
    EffSheepData *p;
    s32 i;
    s32 finished;
    s32 is3D;
    Vec3 basePos;

    data = entry->data;
    finished = 0;
    is3D = gp->field_0xc4 != 0;
    basePos.x = data->pos.x;
    basePos.y = data->pos.y;
    basePos.z = data->pos.z;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        if (data->animPoseId != -1) {
            animPoseRelease(data->animPoseId);
        }
        spsndSFXOff(entry->data[1].sfxId);
        s32 last = entry->count - 1;
        spsndSFXOff(entry->data[last].sfxId);
        effDelete(entry);
        return;
    }

    if (!animGroupBaseAsync("EFF_hituji", is3D, NULL)) {
        return;
    }

    if (data->animPoseId == -1) {
        data->animPoseId = animPoseEntry("EFF_hituji", is3D);
        animPoseSetAnim(data->animPoseId, "A_1", 1);
        animPoseSetFlagF0On(data->animPoseId, 0x60000000);
    }

    if (data->animPoseId != -1) {
        animPoseMain(data->animPoseId);
    }

    p = data + 1;
    for (i = 1; i < entry->count; i++, p++) {
        switch (p->state) {
            case 0:
                p->timer--;
                if (p->timer < 0) {
                    p->timer = 0;
                    if (i == 1) {
                        Vec3 pos;
                        pos.x = basePos.x + p->pos.x;
                        pos.y = basePos.y + p->pos.y;
                        pos.z = basePos.z + p->pos.z;
                        p->sfxId = spsndSFXOn_3D("SFX_I_NEMURE_HITUGI1", &pos);
                    } else if (i == entry->count - 1) {
                        Vec3 pos;
                        pos.x = basePos.x + p->pos.x;
                        pos.y = basePos.y + p->pos.y;
                        pos.z = basePos.z + p->pos.z;
                        p->sfxId = spsndSFXOn_3D("SFX_I_NEMURE_HITUGI2", &pos);
                    }
                    p->state++;
                }
                break;

            case 1:
                if (i == 1 || i == entry->count - 1) {
                    Vec3 pos;
                    pos.x = basePos.x + p->pos.x;
                    pos.y = basePos.y + p->pos.y;
                    pos.z = basePos.z + p->pos.z;
                    spsndSetSfxPlayerPos(p->sfxId, &pos);
                }
                if (p->pos.x < 500.0f) {
                    p->pos.x += p->vx;
                    if (p->type == 1) {
                        p->pos.y += p->vy;
                        p->vy -= p->gravity;
                        if (p->pos.y < 0.0f) {
                            p->pos.y = 0.0f;
                            p->vy *= -1.0f;
                        }
                    }
                } else {
                    p->state++;
                }
                if ((gp->frameCount + i) % 10 == 0) {
                    void *eff = func_800c7944(0, basePos.x + p->pos.x, 10.0f + (basePos.y + p->pos.y), basePos.z + p->pos.z, 0.3f + (f32)irand(30) / 100.0f);
                    func_800c977c(eff, 11);
                }
                break;

            case 2:
                if (i == entry->count - 2) {
                    spsndSFXOff(entry->data[1].sfxId);
                }
                if (i == entry->count - 1) {
                    spsndSFXOff(p->sfxId);
                }
                p->state++;
                break;

            case 3:
                finished++;
                break;
        }
    }

    if (finished >= entry->count - 1) {
        if (entry->data->animPoseId != -1) {
            animPoseRelease(entry->data->animPoseId);
        }
        effDelete(entry);
    } else {
        dispEntry(11, 4, func_800cd440, entry, 800.0f);
    }
}

void func_800cd440(s32 camId, void *param) {
    (void)camId;
    EffEntry800ccc6c *entry = (EffEntry800ccc6c *)param;
    EffSheepData *data = entry->data;
    s32 i;
    s32 animPoseId = data->animPoseId;
    if (animPoseId == -1) {
        return;
    }

    Mtx transMtx;
    Mtx scaleMtx;
    Mtx baseMtx;
    PSMTXTrans(baseMtx, data->pos.x, data->pos.y, data->pos.z);

    data++;
    for (i = 1; i < entry->count; i++, data++) {
        PSMTXTrans(transMtx, data->pos.x, data->pos.y, data->pos.z);
        PSMTXScale(scaleMtx, data->scale, data->scale, data->scale);
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        PSMTXConcat(baseMtx, transMtx, transMtx);
        animPoseDrawMtx(animPoseId, transMtx, 1, 0.0f, 10.0f);
        animPoseDrawMtx(animPoseId, transMtx, 2, 0.0f, 10.0f);
        animPoseDrawMtx(animPoseId, transMtx, 3, 0.0f, 10.0f);
    }
}
