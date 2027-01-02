#include <common.h>

extern "C" {

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct S32Tbl20 {
    s32 v[20];
} S32Tbl20;

typedef struct Min01Obj {
    /* 0x00 */ s32 f00;
    /* 0x04 */ u32 flags;
    /* 0x08 */ s32 poseId;
    /* 0x0C */ u8 unk_0c[0x2C];
    /* 0x38 */ void (*cb)(struct Min01Obj *);
    /* 0x3C */ u8 unk_3c[0x0C];
    /* 0x48 */ void * eff;
} Min01Obj;

typedef struct Min01Player {
    /* 0x000 */ s32 charId;         // work+0x03c
    /* 0x004 */ s32 poseId;         // work+0x040
    /* 0x008 */ s32 poseId2;        // work+0x044
    /* 0x00C */ f32 slidePos;       // work+0x048
    /* 0x010 */ Vec3 pos;           // work+0x04c
    /* 0x01C */ Vec3 offset;        // work+0x058 (offset.y = work+0x05c)
    /* 0x028 */ f32 rotY;           // work+0x064
    /* 0x02C */ f32 dir;            // work+0x068
    /* 0x030 */ u32 flags;          // work+0x06c
    /* 0x034 */ u8 unk_34[0x1C];    // work+0x070
    /* 0x050 */ s32 f8c;            // work+0x08c
    /* 0x054 */ s32 score;          // work+0x090
    /* 0x058 */ s32 bonus1;         // work+0x094
    /* 0x05C */ s32 bonus2;         // work+0x098
    /* 0x060 */ s32 scoreCopy;      // work+0x09c
    /* 0x064 */ u8 unk_64[0x08];    // work+0x0a0
    /* 0x06C */ const char * model1; // work+0x0a8
    /* 0x070 */ const char * model2; // work+0x0ac
    /* 0x074 */ void * charData;    // work+0x0b0
    /* 0x078 */ u8 unk_78[0x10];    // work+0x0b4
    /* 0x088 */ u8 lifeWork[0x224]; // work+0x0c4
    /* 0x2AC */ u8 unk_2ac[0x28];   // work+0x2e8
    /* 0x2D4 */ Vec3 floatRot;      // work+0x310
    /* 0x2E0 */ u8 unk_2e0[0x0C];   // work+0x31c
    /* 0x2EC */ f32 starAngle;      // work+0x328
    /* 0x2F0 */ f32 starTimer;      // work+0x32c
    /* 0x2F4 */ f32 stunTimer;      // work+0x330
    /* 0x2F8 */ u32 starSfxId;      // work+0x334
    /* 0x2FC */ void * starEff;     // work+0x338
    /* 0x300 */ s32 animId;         // work+0x33c
    /* 0x304 */ f32 loopTimes;      // work+0x340
    /* 0x308 */ f32 prevLoopTimes;  // work+0x344
    /* 0x30C */ u8 unk_30c[0x08];   // work+0x348
} Min01Player;

typedef struct Min01Work {
    /* 0x0000 */ s32 state;
    /* 0x0004 */ f32 prevTimer;
    /* 0x0008 */ f32 timer;
    /* 0x000C */ f32 totalTime;
    /* 0x0010 */ u8 unk_10[0x04];
    /* 0x0014 */ f32 f14;
    /* 0x0018 */ u8 unk_18[0x08];
    /* 0x0020 */ s64 deltaTicks;
    /* 0x0028 */ s64 prevTicks;
    /* 0x0030 */ f32 dt;
    /* 0x0034 */ f32 tiltAngle;
    /* 0x0038 */ f32 rawTilt;
    /* 0x003C */ Min01Player player;
    /* 0x0350 */ Min01Obj objs[300];
    /* 0x5C20 */ u8 unk_5c20[0xC04];
    /* 0x6864 */ s32 f6864;
    /* 0x6868 */ u8 unk_6868[0x18];
    /* 0x6880 */ u8 f6880[8];
    /* 0x6888 */ s32 f6888;
    /* 0x688C */ u8 unk_688c[0xCC];
    /* 0x6958 */ u8 f6958[0x7D0];
    /* 0x7128 */ u8 f7128[0x0C];
    /* 0x7134 */ s32 f7134;
    /* 0x7138 */ u8 unk_7138[0x04];
    /* 0x713C */ f32 f713c;
    /* 0x7140 */ u8 f7140[0x3C];
    /* 0x717C */ s32 stage;
    /* 0x7180 */ s32 f7180;
    /* 0x7184 */ s32 slotCount;
    /* 0x7188 */ s32 targetCount;
    /* 0x718C */ s32 slots[20];
    /* 0x71DC */ f32 timers[20];
    /* 0x722C */ s32 f722c;
    /* 0x7230 */ s32 f7230;
} Min01Work;

typedef struct WpadWorkMin {
    u8 unk_00[0xC4];
    f32 accelX;
} WpadWorkMin;

typedef struct SpmGlobalsMin {
    u8 unk_00[0x04];
    s32 fps;
    u8 unk_08[0xF0];
    s64 sysTicks;
} SpmGlobalsMin;

typedef struct AnimGroupEntry {
    u32 f00;
    const char * name;
    u8 pad[0x38];
} AnimGroupEntry;

extern SpmGlobalsMin * gp;
extern Min01Work * lbl_80f65bbc;
extern s32 lbl_80f65bb4;
extern s32 lbl_80f65bb0;
extern s32 lbl_80f65bb8;
extern const f32 lbl_80cf2248[];
extern char lbl_80cf1e34[];
extern const Vec3 lbl_80cf1c40;
extern const GXColor lbl_80cf1c4c;
extern const GXColor lbl_80cf1c50;
extern const S32Tbl20 lbl_80cf1b58;
extern AnimGroupEntry lbl_80e58370[];

#define F(off) (lbl_80cf2248[(off) >> 2])

void func_80ca69d8(void * p);
void func_80ca7088(void * p, s32 v);
void func_80ca8800(void * p, void (*cb)(void));
void func_80ca8808(void * p, void (*cb)(void));
void func_80ca8810(void * p, void (*cb)(void));
void func_80c96564(void);
void func_80c96568(void);
void func_80c9656c(void);
void func_80ca4338(void * p, Vec3 * v);
WpadWorkMin * wpadGetWork(void);
void mapObjRotate(const char * name, f32 x, f32 y, f32 z);
s32 func_80ca70ac(void * p, f32 * dt);
void func_80ca6880(void * p);
void func_80ca6c14(void * p);
void func_80ca8080(void * p);
void __memFree(s32 heap, void * ptr);
void animPoseRelease(s32 id);
void effDelete(void * eff);
void func_80c9501c(void);
void animPoseMain(s32 id);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80c94eb0(s32 camId, void * param);
void func_80c9182c(void);
void func_80c91964(void);
void func_80ca3a08(void * p, f32 dt);
void func_80ca3c50(void * p, f32 dt);
void func_80c94268(void);
s32 animGroupBaseAsync(const char * name, s32 a, s32 b);
s32 animPoseEntry(const char * name, s32 a);
void animPoseSetDispCallback(s32 id, void * cb, void * param);
void func_80c92ccc(void);
void fadeEntry(s32 type, s32 duration, GXColor * col);
const char * func_801bfc14(void * charData, s32 animId);
void animPoseSetAnim(s32 poseId, const char * anim, s32 force);
s32 func_80ca3b4c(void * p);
void func_80ca3af0(void * p);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
void spsndSFXOn(const char * name);
void func_8024ea48(s32 v, f32 a, f32 b, f32 c);
void func_80ca8040(void * p);
void func_80c95668(void);
void func_80c939dc(s32 a, s32 b, s32 c);
void spsndSFXOff(u32 id);
void effSoftDelete(void * eff);
void func_80ca804c(void * p);
void func_8024e45c(s32 a, f32 b, f32 c, f32 d);
void func_80c96440(void);
void func_8024f138(s32 a, f32 b, f32 c, f32 d);
f32 reviseAngle(f32 a);
void spsndBGMOff_f_d_alt(s32 a, s32 b);
void func_802540cc(s32 a, f32 b, f32 c, f32 d);
void spsndBGMOn(s32 a, const char * name);
void func_802542a0(s32 a, f32 b, f32 c, f32 d);
s32 func_80c95804(void);
s32 func_80ca68f8(s32 a, s32 b);
void func_80ca6178(void * p, s32 a, s32 b);
void func_80ca6360(void * p, f32 dt);
void func_80ca69a4(s32 a);
void func_80ca435c(s32 camId, void * param);
void func_80c914a4(s32 camId, void * param);
void func_80ca69e4(void * p, f32 dt);

static inline s32 checkAllLoaded(void) {
    s32 i;
    if (animGroupBaseAsync(lbl_80f65bbc->player.model1, 0, 0) == 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (animGroupBaseAsync(lbl_80e58370[i].name, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}

static inline s32 checkSlotsAllSame(void) {
    Min01Work * wp = lbl_80f65bbc;
    s32 first = wp->slots[0];
    s32 i;
    if (first < 0) {
        return 0;
    }
    for (i = 0; i < wp->slotCount; i++) {
        if (first != wp->slots[i]) {
            return 0;
        }
    }
    return 1;
}

static inline void setPlayerAnim(s32 animId, s32 force) {
    Min01Work * wp = lbl_80f65bbc;
    if (wp->player.poseId >= 0) {
        if (force || wp->player.animId != animId) {
            animPoseSetAnim(wp->player.poseId, func_801bfc14(wp->player.charData, animId), force);
            wp->player.animId = animId;
            wp->player.loopTimes = F(0x0c);
            wp->player.prevLoopTimes = F(0x0c);
        }
    }
}

static inline s32 getTargetCount(s32 stage) {
    S32Tbl20 tbl = lbl_80cf1b58;
    return (stage >= 20) ? 0 : tbl.v[stage];
}

static inline void min01FirstCall(void) {
    f32 accel;
    lbl_80f65bb4 = 0;
    func_80ca69d8(&lbl_80f65bbc->f6958);
    func_80ca7088(&lbl_80f65bbc->f7140, 0);
    func_80ca8800(&lbl_80f65bbc->f7140, func_80c96564);
    func_80ca8808(&lbl_80f65bbc->f7140, func_80c96568);
    func_80ca8810(&lbl_80f65bbc->f7140, func_80c9656c);
    {
        Vec3 v = { -50.0f, -210.0f, 0.0f };
        func_80ca4338(&lbl_80f65bbc->f7128, &v);
    }
    accel = -wpadGetWork()->accelX;
    if (accel > F(0x24)) {
        accel = F(0x24);
    }
    if (accel < F(0x28)) {
        accel = F(0x28);
    }
    lbl_80f65bbc->rawTilt = F(0x04) * (accel * F(0x2c));
    lbl_80f65bbc->tiltAngle = lbl_80f65bbc->rawTilt;
    mapObjRotate(lbl_80cf1e34 + 0x59, F(0x0c), F(0x0c), lbl_80f65bbc->tiltAngle);
}

s32 func_80c8fae8(void * evt, s32 isFirstCall);

s32 func_80c8fae8(void * evt, s32 isFirstCall) {
    Min01Work * wp;

    (void)evt;

    if (isFirstCall != 0) {
        min01FirstCall();
    }

    wp = lbl_80f65bbc;
    wp->deltaTicks = gp->sysTicks - wp->prevTicks;
    wp->prevTicks = gp->sysTicks;
    wp->dt = F(0x30) * (f32)((wp->deltaTicks * 8000LL) / ((*(u32 *)0x800000F8 >> 2) / 125000));
    lbl_80f65bbc->dt *= F(0x34);
    if (lbl_80f65bbc->dt > F(0x38)) {
        lbl_80f65bbc->dt = F(0x08) / (f32)gp->fps;
    }

    if (func_80ca70ac(&lbl_80f65bbc->f7140, &lbl_80f65bbc->dt) != 0) {
        lbl_80f65bb4 = 1;
        return 2;
    }

    switch (lbl_80f65bbc->state) {
        case 0x08000000:
            lbl_80f65bbc->totalTime += lbl_80f65bbc->dt;
            break;
        case (s32)0xF0000002:
            func_80ca6880(&lbl_80f65bbc->f6880);
            func_80ca6c14(&lbl_80f65bbc->f6958);
            func_80ca8080(&lbl_80f65bbc->f7140);
            lbl_80f65bb0 = lbl_80f65bbc->player.score;
            __memFree(1, lbl_80f65bbc);
            lbl_80f65bbc = NULL;
            return 2;
    }

    {
        Min01Obj * obj = lbl_80f65bbc->objs;
        s32 i;
        for (i = 0; i < 300; i++, obj++) {
            if ((obj->flags & 1) && (obj->flags & 0x80000000U)) {
                obj->flags = 0;
                obj->f00 = -1;
                animPoseRelease(obj->poseId);
                obj->poseId = -1;
                if (obj->eff != NULL) {
                    effDelete(obj->eff);
                }
            }
    }
        }

    func_80c9501c();

    {
        s32 i;
        Min01Obj * obj = lbl_80f65bbc->objs;
        for (i = 0; i < 300; i++, obj++) {
            if ((obj->flags & 1) && !(obj->flags & 0x80000000U)) {
                if (obj->cb != NULL) {
                    obj->cb(obj);
                }
                if (obj->poseId != -1) {
                    if (lbl_80f65bbc->dt > F(0x0c)) {
                        animPoseMain(obj->poseId);
                    }
                    dispEntry(5, 4, F(0x0c), (void *)func_80c94eb0, obj);
                }
            }
    }
        }

    func_80c9182c();
    func_80c91964();
    func_80ca3a08(&wp->player.lifeWork, lbl_80f65bbc->dt);
    func_80ca3c50(&lbl_80f65bbc->f6864, lbl_80f65bbc->dt);

    {
        s32 i;
        for (i = 0; i < 20; i++) {
            if (lbl_80f65bbc->timers[i] > F(0x0c)) {
            lbl_80f65bbc->timers[i] -= lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timers[i] <= F(0x0c)) {
                    lbl_80f65bbc->timers[i] = F(0x0c);
                }
            }
        }
    }

    switch (lbl_80f65bbc->state) {
        case 0x00000000: {
            lbl_80f65bbc->state++;
            lbl_80f65bbc->stage = 0;
            lbl_80f65bbc->f7180 = 0;
            lbl_80f65bbc->slotCount = 0;
            lbl_80f65bbc->targetCount = getTargetCount(lbl_80f65bbc->stage);
            {
                s32 i;
                for (i = 0; i < 20; i++) {
                    lbl_80f65bbc->slots[i] = -1;
                    lbl_80f65bbc->timers[i] = F(0x0c);
                }
            }
            func_80c94268();
        }
        // fallthrough
        case 0x00000001:
            if (checkAllLoaded()) {
                wp->player.poseId = animPoseEntry(wp->player.model1, 0);
                wp->player.poseId2 = animPoseEntry(wp->player.model2, 0);
                animPoseSetDispCallback(wp->player.poseId, (void *)func_80c92ccc, NULL);
                animPoseSetDispCallback(wp->player.poseId2, (void *)func_80c92ccc, NULL);
                lbl_80f65bbc->state = 0x01000000;
            }
            break;

        case 0x02000000: {
            lbl_80f65bbc->stage++;
            lbl_80f65bbc->f7180 = 0;
            {
                s32 i;
                Min01Obj * obj = lbl_80f65bbc->objs;
                for (i = 0; i < 300; i++, obj++) {
                    if ((obj->flags & 1) && !(obj->flags & 0x80000000U)) {
                        obj->flags |= 0x80000000U;
                    }
                }
            }
            {
                s32 i;
                for (i = 0; i < 20; i++) {
                    lbl_80f65bbc->slots[i] = -1;
                    lbl_80f65bbc->timers[i] = F(0x0c);
                }
            }
            lbl_80f65bbc->slotCount = 0;
            lbl_80f65bbc->targetCount = getTargetCount(lbl_80f65bbc->stage);
            lbl_80f65bbc->timer = F(0x0c);
            wp->player.offset.y = F(0x3c);
            wp->player.slidePos = F(0x0c);
            wp->player.dir = F(0x10);
            if (lbl_80f65bbc->player.dir > F(0x0c)) {
                lbl_80f65bbc->player.rotY = F(0x40);
            } else {
                lbl_80f65bbc->player.rotY = F(0x0c);
            }
            { GXColor col = { 0, 0, 0, 0xFF }; fadeEntry(1, 300, &col); }
            lbl_80f65bbc->state++;
        }
        // fallthrough
        case 0x02000001:
            lbl_80f65bbc->state++;
            func_80c94268();
        // fallthrough
        case 0x02000002:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x44)) {
                lbl_80f65bbc->state = 0x01000000;
            }
            break;

        case 0x01000000:
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            wp->player.offset.y = F(0x3c);
            setPlayerAnim(0x1f, 0);
        // fallthrough
        case 0x01000001: {
            f32 t;
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->stage == 0) {
                s32 i;
                for (i = 1; i <= 3; i++) {
                    if (func_80ca3b4c(&wp->player.lifeWork) < i &&
                        lbl_80f65bbc->timer >= F(0x38) * (f32)i) {
                        func_80ca3af0(&wp->player.lifeWork);
                    }
                }
            }
            t = lbl_80f65bbc->timer - F(0x08);
            if (t > F(0x48)) {
                t = F(0x48);
            }
            if (t >= F(0x0c)) {
                wp->player.offset.y = intplGetValue(2, F(0x3c), F(0x0c), (s32)(F(0x4c) * t), 0x600);
            }
            if (lbl_80f65bbc->timer >= F(0x50)) {
                lbl_80f65bbc->state = 0x04000000;
                wp->player.offset.y = F(0x0c);
                switch (wp->player.charId) {
                    case 1:
                        spsndSFXOn(lbl_80cf1e34 + 0x5e);
                        break;
                    case 2:
                        spsndSFXOn(lbl_80cf1e34 + 0x70);
                        break;
                    case 3:
                        spsndSFXOn(lbl_80cf1e34 + 0x82);
                        break;
                    case 0:
                        spsndSFXOn(lbl_80cf1e34 + 0x94);
                        break;
                }
                setPlayerAnim(0x19, 0);
            }
            break;
        }

        case 0x04000000:
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            lbl_80f65bbc->prevTimer = F(0x0c);
            func_8024ea48(lbl_80f65bbc->stage + 1, F(0x0c), F(0x0c), F(0x0c));
            lbl_80f65bbc->f7230 = 1;
        // fallthrough
        case 0x04000001:
            lbl_80f65bbc->prevTimer = lbl_80f65bbc->timer;
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->prevTimer < F(0x24) && lbl_80f65bbc->timer >= F(0x24)) {
                spsndSFXOn(lbl_80cf1e34 + 0xa6);
            }
            if (lbl_80f65bbc->prevTimer < F(0x54) && lbl_80f65bbc->timer >= F(0x54)) {
                spsndSFXOn(lbl_80cf1e34 + 0xbd);
            }
            if (lbl_80f65bbc->timer >= F(0x58)) {
                lbl_80f65bbc->state = 0x08000000;
                wp->player.f8c = 1;
                func_80ca8040(&lbl_80f65bbc->f7140);
            }
            break;

        case 0x08000000:
            lbl_80f65bbc->f713c -= lbl_80f65bbc->dt;
            if (lbl_80f65bbc->f713c < F(0x0c)) {
                lbl_80f65bbc->f713c = F(0x0c);
            }
            func_80c95668();
            if (func_80ca3b4c(&wp->player.lifeWork) > 0) {
                if (lbl_80f65bbc->slotCount >= lbl_80f65bbc->targetCount) {
                    lbl_80f65bbc->state = 0x0A000000;
                    lbl_80f65bbc->f7230 = 0;
                }
            }
            break;

        case 0x08000001:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer > F(0x08)) {
                lbl_80f65bbc->state = 0x10000000;
            }
            break;

        case 0x0A000000: {
            lbl_80f65bbc->timer = F(0x0c);
            lbl_80f65bbc->prevTimer = F(0x0c);
            func_80c939dc(1, 0, 0);
            setPlayerAnim(0x19, 1);
            wp->player.starTimer = F(0x0c);
            wp->player.stunTimer = F(0x0c);
            wp->player.starAngle = F(0x0c);
            if (wp->player.starSfxId != (u32)-1) {
                spsndSFXOff(wp->player.starSfxId);
                wp->player.starSfxId = (u32)-1;
            }
            if (wp->player.starEff != NULL) {
                effSoftDelete(wp->player.starEff);
                wp->player.starEff = NULL;
            }
            if (lbl_80f65bbc->player.dir > F(0x0c)) {
                lbl_80f65bbc->player.rotY = F(0x40);
            } else {
                lbl_80f65bbc->player.rotY = F(0x0c);
            }
            {
                Vec3 z = { 0 };
                wp->player.floatRot = z;
            }
            if (checkSlotsAllSame()) {
                lbl_80f65bbc->f722c = 1;
            }
            func_80ca804c(&lbl_80f65bbc->f7140);
            lbl_80f65bbc->state++;
        }
        // fallthrough
        case 0x0A000001:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer < F(0x08)) {
                break;
            }
            if (checkSlotsAllSame()) {
                lbl_80f65bbc->state++;
                func_8024e45c(0, F(0x0c), F(0x0c), F(0x0c));
                spsndSFXOn(lbl_80cf1e34 + 0xd2);
                lbl_80f65bbc->f722c = 1;
                lbl_80f65bbc->timer = F(0x0c);
                func_80c96440();
            } else {
                lbl_80f65bbc->state += 2;
                lbl_80f65bbc->timer = F(0x0c);
                break;
            }
        // fallthrough
        case 0x0A000002:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x48)) {
                lbl_80f65bbc->state++;
                lbl_80f65bbc->f722c = 0;
                lbl_80f65bbc->timer = F(0x0c);
            }
            break;

        case 0x0A000003:
            lbl_80f65bbc->prevTimer = lbl_80f65bbc->timer;
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x08)) {
                setPlayerAnim(0x22, 1);
                lbl_80f65bbc->timer = F(0x0c);
                lbl_80f65bbc->prevTimer = F(0x0c);
                if (lbl_80f65bbc->stage < 19) {
                    lbl_80f65bbc->state++;
                    func_8024f138(lbl_80f65bbc->stage + 1, F(0x0c), F(0x0c), F(0x0c));
                } else {
                    lbl_80f65bbc->state = 0x0B000000;
                }
            }
            break;

        case 0x0A000004:
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
        // fallthrough
        case 0x0A000005:
            lbl_80f65bbc->prevTimer = lbl_80f65bbc->timer;
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->prevTimer < F(0x5c) && lbl_80f65bbc->timer >= F(0x5c)) {
                spsndSFXOn(lbl_80cf1e34 + 0xe4);
            }
            if (lbl_80f65bbc->timer >= F(0x08)) {
                Vec3 zero = { 0 };
                wp->player.floatRot = zero;
            } else {
                wp->player.floatRot.y = reviseAngle(
                    intplGetValue(5, F(0x0c), F(0x60), (s32)(F(0x4c) * lbl_80f65bbc->timer), 0x400));
            }
            if (lbl_80f65bbc->timer >= F(0x64)) {
                if (lbl_80f65bbc->stage < 19) {
                    lbl_80f65bbc->state++;
                    lbl_80f65bbc->timer = F(0x0c);
                    { GXColor col = { 0, 0, 0, 0xFF }; fadeEntry(2, 300, &col); }
                } else {
                    lbl_80f65bbc->state = 0x0B000000;
                }
            }
            break;

        case 0x0A000006:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x44)) {
                lbl_80f65bbc->state = 0x02000000;
            }
            break;

        case 0x0C000000:
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            spsndBGMOff_f_d_alt(1, 1000);
            func_80ca804c(&lbl_80f65bbc->f7140);
        // fallthrough
        case 0x0C000001:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer < F(0x08)) {
                break;
            }
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            func_802540cc(0, F(0x0c), F(0x0c), F(0x0c));
            spsndBGMOn(2, lbl_80cf1e34 + 0xfa);
        // fallthrough
        case 0x0C000002:
            lbl_80f65bbc->prevTimer = lbl_80f65bbc->timer;
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x68)) {
                lbl_80f65bbc->state = 0x10000000;
            }
            break;

        case 0x0B000000:
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            spsndBGMOff_f_d_alt(1, 1000);
        // fallthrough
        case 0x0B000001:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer < F(0x08)) {
                break;
            }
            lbl_80f65bb8 = 1;
            lbl_80f65bbc->state++;
            lbl_80f65bbc->timer = F(0x0c);
            func_802542a0(0, F(0x0c), F(0x0c), F(0x0c));
            spsndBGMOn(2, lbl_80cf1e34 + 0x10d);
        // fallthrough
        case 0x0B000002:
            lbl_80f65bbc->timer += lbl_80f65bbc->dt;
            if (lbl_80f65bbc->timer >= F(0x08)) {
                Vec3 zero = { 0 };
                wp->player.floatRot = zero;
            } else {
                wp->player.floatRot.y = reviseAngle(
                    intplGetValue(5, F(0x0c), F(0x60), (s32)(F(0x4c) * lbl_80f65bbc->timer), 0x400));
            }
            if (lbl_80f65bbc->timer >= F(0x68)) {
                lbl_80f65bbc->state = 0x10000000;
            }
            break;

        case 0x10000000:
            func_80ca804c(&lbl_80f65bbc->f7140);
            wp->player.bonus1 = ((s32)(F(0x6c) * lbl_80f65bbc->f14) / 10) * 10;
            wp->player.bonus2 = func_80ca3b4c(&wp->player.lifeWork) * 100;
            wp->player.scoreCopy = wp->player.score;
            lbl_80f65bbc->state = (s32)0xF0000000;
            break;

        case 0x10000001:
        case 0x10000002:
        case 0x10000003:
            if (func_80c95804() == 0) {
                lbl_80f65bbc->state = (s32)0xF0000000;
            }
            break;

        case (s32)0xF0000000: {
            Min01Work * wp2;
            s32 val;
            lbl_80f65bbc->state++;
            func_80ca6880(&lbl_80f65bbc->f6880);
            wp2 = lbl_80f65bbc;
            val = func_80ca68f8(wp2->f6864, 0);
            func_80ca6178(&wp2->f6880, wp2->f6864, val);
        }
        // fallthrough
        case (s32)0xF0000001:
            func_80ca6360(&lbl_80f65bbc->f6880, lbl_80f65bbc->dt);
            if (lbl_80f65bbc->f6888 == 7) {
                func_80ca69a4(func_80ca68f8(lbl_80f65bbc->f6864, 0));
                lbl_80f65bbc->state++;
            }
            break;
    }

    lbl_80f65bbc->f7134 = lbl_80f65bbc->stage + 1;
    dispEntry(11, 4, F(0x6c), (void *)func_80ca435c, &lbl_80f65bbc->f7128);
    dispEntry(11, 4, F(0x0c), (void *)func_80c914a4, NULL);
    func_80ca69e4(&lbl_80f65bbc->f6958, lbl_80f65bbc->dt);
    return 0;
}

}
