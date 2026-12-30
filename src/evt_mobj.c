#include <common.h>

#ifdef __cplusplus
extern "C" {
extern const char lbl_803303e0[];
#endif

extern s32 evtGetValue(u8 * evt, s32 arg);
extern void evtSetValue(u8 * evt, s32 arg, s32 val);
extern void evtSetFloat(u8 * evt, s32 arg, f32 val);
extern void mobjDelete(const char * name);
extern u8 * mobjNameToPtr(const char * name);
extern u8 * mobjNameToPtrNoAssert(const char * name);
extern void mobjHitOn(const char * name);
extern void mobjHitOff(const char * name);
extern void func_8002d8a8(const char * name);
extern void func_8002d914(const char * name);
extern void spsndSFXOff(s32 sfx);
extern void __memFree(s32 heap, void * ptr);
extern s32 strcmp(const char * a, const char * b);
extern s32 animGroupBaseAsync(const char * name, s32 a, s32 b);
extern void mobjEntry(const char * name, const char * model);
extern void func_8002d720(const char * name, u32 attr);
extern void func_8002d7d8(const char * name, u32 attr);
extern const char * mobjGetModelName(u8 * mop);
extern void marioKeyOff(void);
extern void marioKeyOn(void);
extern void animPoseSetAnim(s32 id, const char * name, s32 flag);
extern f32 animPoseGetLoopTimes(s32 id);
extern s32 offscreenNameToId(const char * name);
extern void * mobjRunEvent(u8 * mop, void * script);
extern void func_800aa838(s32 a, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 s);
extern void npcFreezeAll(void);
extern void func_80077c48(void);
extern s32 evtCheckID(s32 id);
extern void func_801d2384(void);
extern void func_80077c90(void);

extern s32 mobj_zyo(u8 * mop);

// Forward prototypes
s32 mobj_arrow(u8 * mop);
s32 func_800f8214(u8 * mop);
s32 evt_mobj_delete(u8 * evt, s32 isFirstCall);
void func_800fab28(const char * name, f32 * x, f32 * y, f32 * z);
s32 evt_mobj_hit_onoff(u8 * evt, s32 isFirstCall);
s32 func_800f3980(u8 * evt, s32 isFirstCall);
void func_800fac0c(const char * name);
s32 func_800f379c(u8 * evt, s32 isFirstCall);
s32 evt_mobj_set_interact_script(u8 * evt, s32 isFirstCall);
s32 evt_mobj_set_item(u8 * evt, s32 isFirstCall);
s32 func_800f3fa8(u8 * evt, s32 isFirstCall);
s32 evt_mobj_check(u8 * evt, s32 isFirstCall);
s32 func_800f429c(u8 * evt, s32 isFirstCall);
s32 evt_mobj_exec_cancel(u8 * evt, s32 isFirstCall);
s32 evt_mobj_entry(u8 * evt, s32 isFirstCall);
void func_800fab88(const char * name, f32 x, f32 y, f32 z);
s32 func_800f3714(u8 * evt, s32 isFirstCall);
s32 func_800f5a48(u8 * evt, s32 isFirstCall);
s32 evt_mobj_set_anim(u8 * evt, s32 isFirstCall);
s32 evt_mobj_wait_animation_end(u8 * evt, s32 isFirstCall);
s32 evt_mobj_get_position(u8 * evt, s32 isFirstCall);
s32 func_800f38d8(u8 * evt, s32 isFirstCall);
s32 mobj_hunmer_blk(u8 * mop);
s32 mobj_kan(u8 * mop);
s32 evt_mobj_flag_onoff(u8 * evt, s32 isFirstCall);

s32 mobj_arrow(u8 * mop) {
    (void)mop;
    return 0;
}

s32 func_800f8214(u8 * mop) {
    (void)mop;
    return 0;
}

s32 evt_mobj_delete(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    mobjDelete((const char *)evtGetValue(evt, args[0]));
    return 2;
}

void func_800fab28(const char * name, f32 * x, f32 * y, f32 * z) {
    f32 * p = *(f32 **)(mobjNameToPtr(name) + 0x230);
    *x = p[0];
    *y = p[1];
    *z = p[2];
}

s32 evt_mobj_hit_onoff(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 on = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (on) {
        mobjHitOn(name);
    } else {
        mobjHitOff(name);
    }
    return 2;
}

s32 func_800f3980(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 on = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (on) {
        func_8002d8a8(name);
    } else {
        func_8002d914(name);
    }
    return 2;
}

void func_800fac0c(const char * name) {
    u8 * work = *(u8 **)(mobjNameToPtr(name) + 0x230);
    if (*(u32 *)(work + 0x24) != 0xffffffffU) {
        spsndSFXOff(*(s32 *)(work + 0x24));
        *(s32 *)(work + 0x24) = -1;
    }
    __memFree(1, work);
    mobjDelete(name);
}

s32 func_800f379c(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * mop = mobjNameToPtr((const char *)evtGetValue(evt, args[0]));
    (void)isFirstCall;
    evtSetValue(evt, args[1], (s32)(mop + 0x60));
    evtSetValue(evt, args[2], (s32)(mop + 0xe8));
    return 2;
}

s32 evt_mobj_set_interact_script(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    void * script = (void *)evtGetValue(evt, args[1]);
    u8 * mop = mobjNameToPtrNoAssert(name);
    (void)isFirstCall;
    if (mop != NULL) {
        *(void **)(mop + 0x244) = script;
    }
    return 2;
}

s32 evt_mobj_set_item(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 item = evtGetValue(evt, args[1]);
    u8 * mop = mobjNameToPtrNoAssert(name);
    (void)isFirstCall;
    if (mop != NULL) {
        *(s32 *)(mop + 0x210) = item;
    }
    return 2;
}

s32 func_800f3fa8(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 * mop = mobjNameToPtrNoAssert(name);
    (void)isFirstCall;
    if (mop != NULL) {
        *(s32 *)(mop + 0x21c) = val;
    }
    return 2;
}

s32 evt_mobj_check(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    (void)isFirstCall;
    if (mobjNameToPtrNoAssert(name) == NULL) {
        evtSetValue(evt, args[1], 0);
    } else {
        evtSetValue(evt, args[1], 1);
    }
    return 2;
}

s32 func_800f429c(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 * mop = mobjNameToPtrNoAssert(name);
    (void)isFirstCall;
    if (mop != NULL) {
        *(s32 *)(mop + 0x54) = val;
    }
    return 2;
}

s32 evt_mobj_exec_cancel(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    u8 * mop;
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    *(u32 *)(mop + 0) |= 0x2000U;
    return 2;
}

s32 evt_mobj_entry(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    const char * model = (const char *)evtGetValue(evt, args[1]);
    (void)isFirstCall;
    if (!animGroupBaseAsync(model, 0, 0)) {
        return 0;
    }
    mobjEntry(name, model);
    return 2;
}

void func_800fab88(const char * name, f32 x, f32 y, f32 z) {
    f32 * p = *(f32 **)(mobjNameToPtr(name) + 0x230);
    f32 v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
}

s32 func_800f3714(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 on = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    u32 attr = (u32)evtGetValue(evt, args[2]);
    (void)isFirstCall;
    if (on) {
        func_8002d720(name, attr);
    } else {
        func_8002d7d8(name, attr);
    }
    return 2;
}

s32 func_800f5a48(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * mop = mobjNameToPtr((const char *)evtGetValue(evt, args[0]));
    (void)isFirstCall;
    if (strcmp(mobjGetModelName(mop), lbl_803303e0 + 0x13c) != 0) {
        return 2;
    }
    if (*(void **)(mop + 0x240) == NULL) {
        *(s32 (**)(u8 *))(mop + 0x240) = mobj_zyo;
    }
    *(u32 *)(mop + 0) |= 8U;
    marioKeyOff();
    *(s32 *)(mop + 0x24c) = 3;
    return 2;
}

s32 evt_mobj_set_anim(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    const char * anim = (const char *)evtGetValue(evt, args[1]);
    u8 * mop;
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    animPoseSetAnim(*(s32 *)(mop + 0x48), anim, 0);
    return 2;
}

s32 evt_mobj_wait_animation_end(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    u8 * mop;
    (void)isFirstCall;
    evtGetValue(evt, args[1]);
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    if (animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) < 1.0f) {
        return 0;
    }
    return 2;
}

s32 evt_mobj_get_position(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    u8 * mop;
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    evtSetFloat(evt, args[1], *(f32 *)(mop + 0x18));
    evtSetFloat(evt, args[2], *(f32 *)(mop + 0x1c));
    evtSetFloat(evt, args[3], *(f32 *)(mop + 0x20));
    return 2;
}

s32 func_800f38d8(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    const char * offName = (const char *)evtGetValue(evt, args[1]);
    u8 * mop;
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    if (offName == NULL) {
        *(s32 *)(mop + 0x20c) = -1;
    } else {
        *(s32 *)(mop + 0x20c) = offscreenNameToId(offName);
    }
    return 2;
}

s32 mobj_hunmer_blk(u8 * mop) {
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mop + 0) & 8U)) {
                break;
            }
            mobjRunEvent(mop, *(void **)(mop + 0x244));
            if (*(s32 *)(mop + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mop + 0x254), 1);
            }
            func_800aa838(7, *(f32 *)(mop + 0x18), *(f32 *)(mop + 0x1c), *(f32 *)(mop + 0x20),
                          0.0f, 0.0f, 0.0f, 1.0f);
            *(s32 *)(mop + 0x24c) = 0x63;
        case 0x63:
            mobjDelete((const char *)(mop + 8));
            break;
    }
    return 0;
}

s32 mobj_kan(u8 * mop) {
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (*(u32 *)(mop + 0) & 8U) {
                marioKeyOff();
                npcFreezeAll();
                func_80077c48();
                mobjRunEvent(mop, *(void **)(mop + 0x244));
                *(s32 *)(mop + 0x24c) += 1;
            }
            break;
        case 1:
            if (evtCheckID(*(s32 *)(mop + 0x23c)) != 1) {
                marioKeyOn();
                func_801d2384();
                func_80077c90();
                *(s32 *)(mop + 0x23c) = 0;
                *(u32 *)(mop + 0) &= ~8U;
                *(s32 *)(mop + 0x24c) = 0;
            }
            break;
    }
    return 0;
}

s32 evt_mobj_flag_onoff(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 on = evtGetValue(evt, args[0]);
    s32 isFlag2 = evtGetValue(evt, args[1]);
    const char * name = (const char *)evtGetValue(evt, args[2]);
    u32 mask = (u32)args[3];
    u8 * mop = mobjNameToPtr(name);
    (void)isFirstCall;
    if (on) {
        if (isFlag2) {
            *(u32 *)(mop + 4) |= mask;
        } else {
            *(u32 *)(mop + 0) |= mask;
        }
    } else {
        if (isFlag2) {
            *(u32 *)(mop + 4) &= ~mask;
        } else {
            *(u32 *)(mop + 0) &= ~mask;
        }
    }
    return 2;
}


extern f32 evtGetFloat(u8 * evt, s32 arg);
extern void mobjSetPosition(const char * name, f32 x, f32 y, f32 z);
extern void mobjCalcMtx(u8 * mop);
extern s32 mobj_jumpstand(u8 * mop);
extern const char * lbl_8041ac90[];
extern const char * lbl_8041ac98[];

s32 evt_mobj_jumpstand(u8 * evt, s32 isFirstCall);
s32 evt_mobj_hunmer_blk(u8 * evt, s32 isFirstCall);

s32 evt_mobj_jumpstand(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f32 power = evtGetFloat(evt, args[2]);
    f32 x = evtGetFloat(evt, args[3]);
    f32 y = evtGetFloat(evt, args[4]);
    f32 z = evtGetFloat(evt, args[5]);
    s32 script = evtGetValue(evt, args[6]);
    s32 flag = args[7];
    u8 * mop;
    (void)isFirstCall;
    if (animGroupBaseAsync(lbl_8041ac90[type], 0, 0) == 0) {
        return 0;
    }
    mobjEntry(name, lbl_8041ac90[type]);
    mop = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    *(void **)(mop + 0x240) = (void *)mobj_jumpstand;
    *(s32 *)(mop + 0x244) = script;
    *(u32 *)(mop + 0) |= 0x24U;
    *(u32 *)(mop + 0) |= 0x00800000U;
    *(s32 *)(mop + 0x254) = flag;
    *(s32 *)(mop + 0x24c) = 0;
    *(f32 *)(mop + 0x228) = power;
    mobjCalcMtx(mop);
    return 2;
}

s32 evt_mobj_hunmer_blk(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f64 x = evtGetFloat(evt, args[2]);
    f64 y = evtGetFloat(evt, args[3]);
    f64 z = evtGetFloat(evt, args[4]);
    s32 script = evtGetValue(evt, args[5]);
    s32 flag = args[6];
    u8 * mop;
    f32 pos[3];
    (void)isFirstCall;
    if (evtGetValue(evt, flag) != 0) {
        return 2;
    }
    if (animGroupBaseAsync(lbl_8041ac98[type], 0, 0) == 0) {
        return 0;
    }
    mobjEntry(name, lbl_8041ac98[type]);
    mop = mobjNameToPtr(name);
    u32 flags = *(u32 *)(mop + 0) | 0x24U;
    *(volatile u32 *)(mop + 0) = flags;
    *(f32 *)(mop + 0x18) = (f32)x;
    *(f32 *)(mop + 0x1c) = (f32)y;
    *(f32 *)(mop + 0x20) = (f32)z;
    *(void **)(mop + 0x240) = (void *)mobj_hunmer_blk;
    *(s32 *)(mop + 0x244) = script;
    *(s32 *)(mop + 0x248) = 0;
    *(u32 *)(mop + 0) = flags | 0x00100000U;
    *(s32 *)(mop + 0x254) = flag;
    *(s32 *)(mop + 0x24c) = 0;
    *(volatile f32 *)(pos + 0) = (f32)x;
    *(volatile f32 *)(pos + 1) = (f32)y;
    *(volatile f32 *)(pos + 2) = (f32)z;
    return 2;
}


extern u8 * marioGetPtr(void);
extern const char * animPoseGetCurrentAnim(s32 id);
extern void func_80142c90(f32 power);
extern void spsndSFXOn_3D(const char * name, void * pos);

s32 mobj_jump_kumo(u8 * mop);
s32 func_800f7ac0(u8 * mop);
s32 evt_mobj_set_position(u8 * evt, s32 isFirstCall);
s32 evt_mobj_set_rotation(u8 * evt, s32 isFirstCall);
s32 evt_mobj_set_scale(u8 * evt, s32 isFirstCall);
s32 mobj_big_jump_kumo(u8 * mop);

s32 mobj_jump_kumo(u8 * mop) {
    marioGetPtr();
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mop + 0x48)), (lbl_803303e0 + 0x19)) == 0) {
                if (animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) >= 1.0f) {
                    animPoseSetAnim(*(s32 *)(mop + 0x48), (lbl_803303e0 + 0x73), 1);
                }
            }
            if (*(u32 *)(mop + 0) & 8U) {
                func_80142c90(*(f32 *)(mop + 0x228));
                spsndSFXOn_3D((lbl_803303e0 + 0xda), mop + 0x18);
                animPoseSetAnim(*(s32 *)(mop + 0x48), (lbl_803303e0 + 0x19), 1);
                *(u32 *)(mop + 0) &= ~8U;
            }
            break;
    }
    return 0;
}

s32 func_800f7ac0(u8 * mop) {
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (*(u32 *)(mop + 0) & 8U) {
                *(u32 *)(mop + 0) &= ~0x100U;
                animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x19, 1);
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1cb, mop + 0x18);
                if (*(void **)(mop + 0x244) != NULL) {
                    mobjRunEvent(mop, *(void **)(mop + 0x244));
                }
                *(s32 *)(mop + 0x24c) += 1;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x73, 1);
            *(u32 *)(mop + 0) &= ~8U;
            *(s32 *)(mop + 0x24c) = 0;
            break;
    }
    return 0;
}

s32 evt_mobj_set_position(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    u8 * mop;
    f32 pos[3];
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    *(f32 *)(mop + 0x18) = pos[0];
    *(f32 *)(mop + 0x1c) = pos[1];
    *(f32 *)(mop + 0x20) = pos[2];
    *(u32 *)(mop + 0) |= 4U;
    return 2;
}

s32 evt_mobj_set_rotation(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    u8 * mop;
    f32 pos[3];
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    *(f32 *)(mop + 0x30) = pos[0];
    *(f32 *)(mop + 0x34) = pos[1];
    *(f32 *)(mop + 0x38) = pos[2];
    *(u32 *)(mop + 0) |= 4U;
    return 2;
}

s32 evt_mobj_set_scale(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    u8 * mop;
    f32 pos[3];
    (void)isFirstCall;
    if (strcmp(name, lbl_803303e0) != 0) {
        mop = mobjNameToPtr(name);
    } else {
        mop = *(u8 **)(evt + 0x16c);
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    *(f32 *)(mop + 0x24) = pos[0];
    *(f32 *)(mop + 0x28) = pos[1];
    *(f32 *)(mop + 0x2c) = pos[2];
    *(u32 *)(mop + 0) |= 4U;
    return 2;
}

s32 mobj_big_jump_kumo(u8 * mop) {
    marioGetPtr();
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (*(u32 *)(mop + 0) & 8U) {
                mobjRunEvent(mop, *(void **)(mop + 0x244));
                animPoseSetAnim(*(s32 *)(mop + 0x48), (lbl_803303e0 + 0x19), 1);
                *(u32 *)(mop + 0) &= ~8U;
                *(s32 *)(mop + 0x24c) += 1;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) < 1.0f) {
                if (!evtCheckID(*(s32 *)(mop + 0x23c))) {
                    if (*(u32 *)(mop + 0) & 8U) {
                        mobjRunEvent(mop, *(void **)(mop + 0x244));
                        animPoseSetAnim(*(s32 *)(mop + 0x48), (lbl_803303e0 + 0x19), 1);
                        *(u32 *)(mop + 0) &= ~8U;
                    }
                }
            } else {
                if (evtCheckID(*(s32 *)(mop + 0x23c)) != 1) {
                    animPoseSetAnim(*(s32 *)(mop + 0x48), (lbl_803303e0 + 0x73), 1);
                    *(s32 *)(mop + 0x24c) = 0;
                }
            }
            break;
    }
    return 0;
}


typedef struct EvtMobjVec3 {
    f32 x, y, z;
} EvtMobjVec3;
static inline EvtMobjVec3 makeEvtMobjVec(f32 x, f32 y, f32 z) {
    EvtMobjVec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

s32 func_800f4018(u8 *evt, s32 isFirstCall);
s32 func_800f4018(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *mobj = (u8 *)mobjNameToPtr((const char *)evtGetValue(evt, args[0]));
    f32 tx = evtGetFloat(evt, args[1]);
    f32 ty = evtGetFloat(evt, args[2]);
    f32 tz = evtGetFloat(evt, args[3]);
    f32 height = evtGetFloat(evt, args[4]);
    s32 duration = evtGetValue(evt, args[5]);
    s32 elapsed;

    if (isFirstCall) {
        f32 a = -4.0f * height;
        *(f32 *)((u8 *)evt + 0x84) = *(f32 *)(mobj + 0x18);
        *(f32 *)((u8 *)evt + 0x88) = *(f32 *)(mobj + 0x1c);
        *(f32 *)((u8 *)evt + 0x8c) = *(f32 *)(mobj + 0x20);
        *(u32 *)((u8 *)evt + 0x194) = *(u32 *)((u8 *)evt + 4);
        *(u32 *)((u8 *)evt + 0x190) = *(u32 *)((u8 *)evt + 0);
        *(f32 *)((u8 *)evt + 0x78) = a;
        *(f32 *)((u8 *)evt + 0x7c) = (ty - *(f32 *)((u8 *)evt + 0x88)) - a;
    }

    elapsed = (s32)((*(u32 *)((u8 *)evt + 4) - *(u32 *)((u8 *)evt + 0x194)) / ((*(u32 *)0x800000f8 >> 2) / 1000U));
    if (elapsed < duration) {
        f32 t = (f32)elapsed / (f32)duration;
        f32 inv = 1.0f - t;
        *(f32 *)(mobj + 0x18) = *(f32 *)((u8 *)evt + 0x84) * inv + tx * t;
        *(f32 *)(mobj + 0x20) = *(f32 *)((u8 *)evt + 0x8c) * inv + tz * t;
        *(f32 *)(mobj + 0x1c) = *(f32 *)((u8 *)evt + 0x88) + t * (*(f32 *)((u8 *)evt + 0x78) * t + *(f32 *)((u8 *)evt + 0x7c));
        return 0;
    }
    {
        EvtMobjVec3 v;
        v.x = tx;
        v.y = ty;
        v.z = tz;
        *(f32 *)(mobj + 0x18) = v.x;
        *(f32 *)(mobj + 0x1c) = v.y;
        *(f32 *)(mobj + 0x20) = v.z;
    }
    *(u32 *)(mobj + 0) |= 4U;
    return 2;
}


extern u8 *gp;
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(void *mtx, char axis, f32 rad);
extern void PSMTXConcat(const void *a, const void *b, void *ab);
extern void animPoseMain(s32 id);
extern void animPoseDrawMtx(s32 id, void *mtx, s32 xlu, f32 rotY, f32 scale);

void func_800f97f0(s32 camId, u8 *mobj);
void func_800f97f0(s32 camId, u8 *mobj) {
    typedef struct { f32 x, y, z; } Vec3;
    typedef struct {
        s32 unk0;
        f32 speed;
        f32 angle;
        s32 numFire;
        s32 poseId[16];
        Vec3 pos[16];
        u8 flag[16];
        u8 axis[16];
        f32 rot[16];
        s32 effId;
    } FireWork;
    FireWork *work = *(FireWork **)(mobj + 0x230);
    f32 baseMtx[3][4];
    f32 rotMtx[3][4];
    f32 itemMtx[3][4];
    f32 tmpMtx[3][4];
    s32 i;
    (void)camId;

    PSMTXTrans(baseMtx, *(f32 *)(mobj + 0x18), 12.5f + *(f32 *)(mobj + 0x1c), *(f32 *)(mobj + 0x20));
    PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * work->angle);
    PSMTXConcat(baseMtx, rotMtx, baseMtx);

    for (i = 0; i < work->numFire; i++) {
        PSMTXTrans(itemMtx, 0.0f, 18.0f * (f32)i, 25.0f + (f32)i);
        PSMTXConcat(baseMtx, itemMtx, itemMtx);
        if (work->axis[i] != 0) {
            PSMTXRotRad(tmpMtx, 'x', 0.01745329238474369f * work->rot[i]);
            PSMTXConcat(itemMtx, tmpMtx, itemMtx);
        } else {
            PSMTXRotRad(tmpMtx, 'y', 0.01745329238474369f * work->rot[i]);
            PSMTXConcat(itemMtx, tmpMtx, itemMtx);
        }
        PSMTXRotRad(tmpMtx, 'z', 0.01745329238474369f * (f32)(*(u32 *)(gp + 0x14) * 10U));
        PSMTXConcat(itemMtx, tmpMtx, itemMtx);

        animPoseMain(work->poseId[i]);
        animPoseDrawMtx(work->poseId[i], itemMtx, 1, 0.0f, 2.0f);
        animPoseDrawMtx(work->poseId[i], itemMtx, 2, 0.0f, 2.0f);
        animPoseDrawMtx(work->poseId[i], itemMtx, 3, 0.0f, 2.0f);

        work->pos[i].x = itemMtx[0][3];
        work->pos[i].y = itemMtx[1][3];
        work->pos[i].z = itemMtx[2][3];

        if (work->flag[i] != 0) {
            work->rot[i] += 5.0f;
            if (work->rot[i] >= 120.0f) {
                work->flag[(i + 1 < work->numFire) ? (i + 1) : 0] = 1;
            }
            if (work->rot[i] >= 360.0f) {
                work->rot[i] = 0.0f;
                work->flag[i] = 0;
                work->axis[i] = (u8)(1 - work->axis[i] != 0);
            }
        }
    }
}


typedef struct EmGXColor {
    u8 r, g, b, a;
} EmGXColor;
extern s32 mobj_save_blk(u8 *mobj);
extern u8 lbl_8041b6d8[];
extern u8 *camGetPtr(s32 id);
extern void PSMTXScale(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXMultVec(const void *mtx, const f32 *src, f32 *dst);
extern void func_8005fab0(EmGXColor col);
extern void func_8005f82c(s32 id, void *mtx, f32 a);

s32 evt_mobj_save_blk(u8 *evt, s32 isFirstCall);
s32 evt_mobj_save_blk(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 arg4 = evtGetValue(evt, args[4]);
    const char *model = lbl_803303e0 + 0x683;
    u8 *mobj;
    (void)isFirstCall;

    if (!animGroupBaseAsync(model, 0, 0)) {
        return 0;
    }
    mobjEntry(name, model);
    mobj = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    *(void (**)(u8 *))(mobj + 0x240) = (void (*)(u8 *))mobj_save_blk;
    *(s32 *)(mobj + 0x244) = arg4;
    *(u8 **)(mobj + 0x248) = lbl_8041b6d8;
    *(u32 *)(mobj + 0) |= 0x00010000U;
    *(u32 *)(mobj + 0) |= 0x4U;
    *(u32 *)(mobj + 0) |= 0x01000000U;
    *(u32 *)(mobj + 4) |= 0x401U;
    *(s32 *)(mobj + 0x254) = 0;
    *(s32 *)(mobj + 0x24c) = 0;
    mobjCalcMtx(mobj);
    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
    return 2;
}

void func_800f9b14(s32 camId, u8 *mobj);
void func_800f9b14(s32 camId, u8 *mobj) {
    u8 *work = *(u8 **)(mobj + 0x230);
    f32 x = *(f32 *)(mobj + 0x18);
    f32 y = 12.5f + *(f32 *)(mobj + 0x1c);
    f32 z = *(f32 *)(mobj + 0x20);
    f32 camRotMtx[3][4];
    f32 workMtx[3][4];
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    f32 rotMtx[3][4];
    f32 scale;
    s32 j, i;

    PSMTXRotRad(camRotMtx, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXTrans(transMtx, 0.0f, 0.0f, 10.0f);
    scale = 1.0f;

    for (i = 0; i < 10; i++) {
        s32 g, a;
        PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * (*(f32 *)(work + 8) - (f32)i * (2.0f * (*(f32 *)(work + 4) * *(f32 *)(gp + 0x1c)))));
        PSMTXScale(scaleMtx, scale, scale, scale);
        g = 0xff - i * 0x19;
        a = 0xff - i * 0x14;
        if (a >= 0) {
            EmGXColor col = {0xff, 0, 0, 0};
            col.g = (u8)g;
            col.b = (u8)g;
            col.a = (u8)a;
            func_8005fab0(col);
            for (j = 0; j < *(s32 *)(work + 0xc); j++) {
                f32 vec[3] = {0.0f, 0.0f, 0.0f};
                vec[1] = 18.0f * (f32)j;
                vec[2] = 25.0f + (f32)j;
                if (i <= (j * 10) / *(s32 *)(work + 0xc)) {
                    PSMTXMultVec(rotMtx, vec, vec);
                    vec[0] += x;
                    vec[1] += y;
                    vec[2] += z;
                    camRotMtx[0][3] = vec[0];
                    camRotMtx[1][3] = vec[1];
                    camRotMtx[2][3] = vec[2];
                    PSMTXConcat(camRotMtx, transMtx, workMtx);
                    PSMTXConcat(workMtx, scaleMtx, workMtx);
                    func_8005f82c(*(s32 *)(work + 0x170), workMtx, 0.0f);
                }
            }
        }
    }
    func_8005fab0((EmGXColor){0xff, 0xff, 0xff, 0xff});
}


typedef struct EmVec3 {
    f32 x, y, z;
} EmVec3;

s32 mobj_fire_block(u8 *mobj);
extern s32 mobj_kaze(u8 *mobj);

extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 n);
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);
extern s32 rand(void);
extern s32 animPoseEntry(const char *name, s32 group);
extern void animPoseSetMaterialLightFlagOn(s32 id, s32 flag);
extern s32 func_8005fc64(const char *a, const char *b);
extern void mobjHitEntry(u8 *mobj, s32 type);
extern void hitDelete(const char *name);
extern void hitObjFlagOn(s32 type, const char *name, u32 flag);
extern void hitObjAttrOff(s32 type, const char *name, u32 attr);
extern void hitObjAttrOn(s32 type, const char *name, u32 attr);
extern s32 strncmp(const char *a, const char *b, u32 n);
extern u8 *gp;

s32 evt_mobj_fire_block(u8 *evt, s32 isFirstCall);
s32 evt_mobj_kaze(u8 *evt, s32 isFirstCall);
s32 evt_mobj_kan(u8 *evt, s32 isFirstCall);

s32 evt_mobj_fire_block(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 numFire = evtGetValue(evt, args[4]);
    f32 angle = evtGetFloat(evt, args[5]);
    f32 speed = evtGetFloat(evt, args[6]);
    s32 a7 = evtGetValue(evt, args[7]);
    s32 flagArg = args[8];
    typedef struct {
        s32 unk0;
        f32 speed;
        f32 angle;
        s32 numFire;
        s32 poseId[16];
        EmVec3 pos[16];
        u8 flag[16];
        u8 axis[16];
        f32 rot[16];
        s32 effId;
    } FireWork;
    u8 *mobj;
    FireWork *work;
    s32 i;
    (void)isFirstCall;

    if (animGroupBaseAsync(lbl_803303e0 + 0x551, 0, 0) == 0) {
        return 0;
    }
    if (animGroupBaseAsync(lbl_803303e0 + 0x55e, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, lbl_803303e0 + 0x551);
    mobj = (u8 *)mobjNameToPtr(name);
    *(u32 *)(mobj + 0) |= 0x6;
    *(u32 *)(mobj + 0) |= 0x00010000;
    *(EmVec3 *)(mobj + 0x18) = (EmVec3){x, y, z};
    *(EmVec3 *)(mobj + 0x24) = (EmVec3){0.2f, 0.2f, 0.2f};
    *(void (**)(u8 *))(mobj + 0x240) = (void (*)(u8 *))mobj_fire_block;
    *(s32 *)(mobj + 0x244) = a7;
    *(s32 *)(mobj + 0x248) = 0;
    *(s32 *)(mobj + 0x254) = flagArg;
    *(s32 *)(mobj + 0x24c) = 0;
    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x569, 1);

    if (evtGetValue(evt, flagArg) != 0) {
        *(s32 *)(mobj + 0x24c) = 99;
    }
    if (speed == 0.0f) {
        speed = 1.0f;
    }

    work = (FireWork *)__memAlloc(1, 0x174);
    *(FireWork **)(mobj + 0x230) = work;
    memset(work, 0, 0x174);
    if (numFire >= 16) {
        __assert2(lbl_803303e0 + 0x7b, 0x1236, lbl_803303e0 + 0x578, lbl_803303e0 + 0x585);
    }
    work->numFire = numFire;
    work->unk0 = 0;
    if (angle == -1.0f) {
        work->angle = (f32)(rand() % 360);
    } else {
        work->angle = angle;
    }
    work->speed = speed;

    for (i = 0; i < numFire; i++) {
        s32 poseId = animPoseEntry(lbl_803303e0 + 0x55e, 0);
        work->poseId[i] = poseId;
        animPoseSetAnim(poseId, lbl_803303e0 + 0x594, 1);
        if (i == 0) {
            work->flag[i] = 1;
        } else {
            work->flag[i] = 0;
        }
        animPoseSetMaterialLightFlagOn(work->poseId[i], 1);
        {
            EmVec3 initPos = {0.0f, -10000.0f, 0.0f};
            work->pos[i] = initPos;
        }
        work->rot[i] = 0.0f;
        work->axis[i] = 0;
    }

    work->effId = func_8005fc64(lbl_803303e0 + 0x5a1, lbl_803303e0 + 0x5ad);
    return 2;
}

s32 evt_mobj_kaze(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char *name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    u8 *mobj;
    (void)isFirstCall;

    if (animGroupBaseAsync(lbl_803303e0 + 0x649, 0, 0) == 0) {
        return 0;
    }
    if (animGroupBaseAsync(lbl_803303e0 + 0x65b, 0, 0) == 0) {
        return 0;
    }

    switch (type) {
        case 0:
            mobjEntry(name, lbl_803303e0 + 0x649);
            mobj = (u8 *)mobjNameToPtr(name);
            break;
        case 1:
            mobjEntry(name, lbl_803303e0 + 0x65b);
            mobj = (u8 *)mobjNameToPtr(name);
            break;
    }

    mobjSetPosition(name, x, y, z);
    *(s32 (**)(u8 *))(mobj + 0x240) = mobj_kaze;
    *(u32 *)(mobj + 0) |= 4;
    *(u32 *)(mobj + 4) |= 3;
    *(s32 *)(mobj + 0x24c) = 0;
    {
        EmVec3 scale = {1.2f, 1.2f, 1.2f};
        *(EmVec3 *)(mobj + 0x24) = scale;
    }
    mobjHitEntry(mobj, 2);
    *(u32 *)(mobj + 0) |= 0x200;
    hitDelete((const char *)(mobj + 0x60));
    *(s32 *)(mobj + 0x5c) = 0;

    if (type == 1) {
        *(u32 *)(mobj + 0) |= 0x200;
        hitDelete((const char *)(mobj + 0xe8));
        *(s32 *)(mobj + 0xe4) = 0;
    } else {
        hitObjFlagOn(0, (const char *)(mobj + 0xe8), 2);
    }

    mobjCalcMtx(mobj);
    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);

    mobj = *(u8 **)(mobj + 0x230) = (u8 *)__memAlloc(1, 0x28);
    memset(mobj, 0, 0x28);
    *(EmVec3 *)(mobj + 0) = (EmVec3){x, y, z};
    *(EmVec3 *)(mobj + 0xc) = (EmVec3){x, y, z};
    *(EmVec3 *)(mobj + 0x18) = (EmVec3){0.0f, 0.0f, 0.0f};
    *(s32 *)(mobj + 0x24) = -1;
    return 2;
}

s32 evt_mobj_kan(u8 *evt, s32 isFirstCall) {
    u8 *mobj;
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char *name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    s32 a5 = evtGetValue(evt, args[5]);
    s32 a6 = args[6];
    const char *model = lbl_803303e0 + 0x160;
    (void)isFirstCall;

    if (strncmp((const char *)(gp + 0x44), lbl_803303e0 + 0x15c, 3) == 0) {
        model = lbl_803303e0 + 0x169;
    }
    if (animGroupBaseAsync(model, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, model);
    mobj = (u8 *)mobjNameToPtr(name);
    mobjHitEntry(mobj, 3);

    if (type != 0) {
        *(u32 *)(mobj + 0) |= 0x400;
        *(f32 *)(mobj + 0x34) = 270.0f;
        hitDelete((const char *)(mobj + 0xe8));
        *(s32 *)(mobj + 0xe4) = 0;
        hitObjAttrOff(0, (const char *)(mobj + 0x170), 0x40000000);
        hitObjAttrOn(0, (const char *)(mobj + 0x170), 0x20000000);
    }

    mobjSetPosition(name, x, y, z);
    *(s32 (**)(u8 *))(mobj + 0x240) = mobj_kan;
    *(s32 *)(mobj + 0x244) = a5;
    *(u32 *)(mobj + 0) |= 4;
    *(u32 *)(mobj + 0) |= 0x00400000;
    *(s32 *)(mobj + 0x254) = a6;
    *(s32 *)(mobj + 0x24c) = 0;
    mobjCalcMtx(mobj);
    return 2;
}


extern s32 mobj_arrow(u8 *mobj);
extern s32 mobj_zyo(u8 *mobj);
extern s32 mobj_eria_block(u8 *mobj);
extern void mobjDelete(const char *name);
s32 evt_mobj_arrow(u8 *evt, s32 isFirstCall);
s32 evt_mobj_zyo(u8 *evt, s32 isFirstCall);
s32 evt_mobj_eria_block(u8 *evt, s32 isFirstCall);

s32 evt_mobj_arrow(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 a4 = args[4];
    const char *model = (lbl_803303e0 + 0x175);
    u8 *mobj;
    (void)isFirstCall;

    if (strncmp((const char *)(gp + 0x44), (lbl_803303e0 + 0x15c), 3) == 0) {
        model = (lbl_803303e0 + 0x180);
    }
    if (animGroupBaseAsync(model, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, model);
    mobj = (u8 *)mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    *(s32 (**)(u8 *))(mobj + 0x240) = mobj_arrow;
    *(s32 *)(mobj + 0x244) = 0;
    *(u32 *)(mobj + 0) |= 4;
    *(s32 *)(mobj + 0x254) = a4;
    *(s32 *)(mobj + 0x24c) = 99;
    return 2;
}

s32 evt_mobj_zyo(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 itemId = evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    f32 rotY = evtGetFloat(evt, args[5]);
    s32 a6 = evtGetValue(evt, args[6]);
    s32 a7 = evtGetValue(evt, args[7]);
    s32 flagArg = args[8];
    const char *model = (lbl_803303e0 + 0x13c);
    u8 *mobj;
    (void)isFirstCall;

    if (flagArg != 0 && evtGetValue(evt, flagArg) != 0) {
        return 2;
    }
    if (animGroupBaseAsync(model, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, model);
    mobj = (u8 *)mobjNameToPtr(name);
    mobjHitEntry(mobj, 3);
    *(s32 *)(mobj + 0x210) = itemId;
    mobjSetPosition(name, x, y, z);
    *(f32 *)(mobj + 0x34) = rotY;
    *(s32 (**)(u8 *))(mobj + 0x240) = mobj_zyo;
    *(s32 *)(mobj + 0x244) = a6;
    *(s32 *)(mobj + 0x248) = a7;
    *(u32 *)(mobj + 0) |= 0x00010000;
    *(u32 *)(mobj + 0) |= 4;
    *(u32 *)(mobj + 0) |= 0x00400000;
    *(s32 *)(mobj + 0x254) = flagArg;
    *(s32 *)(mobj + 0x24c) = 0;
    mobjCalcMtx(mobj);
    animPoseSetAnim(*(s32 *)(mobj + 0x48), (lbl_803303e0 + 0x73), 1);
    return 2;
}

s32 evt_mobj_eria_block(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 a4 = evtGetValue(evt, args[4]);
    s32 flagArg = args[5];
    const char *model = (lbl_803303e0 + 0x541);
    u8 *mobj;
    (void)isFirstCall;

    if (animGroupBaseAsync(model, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, model);
    mobj = (u8 *)mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    *(s32 (**)(u8 *))(mobj + 0x240) = mobj_eria_block;
    *(s32 *)(mobj + 0x244) = a4;
    *(u32 *)(mobj + 0) |= 4;
    *(u32 *)(mobj + 0) |= 0x01000000;
    *(s32 *)(mobj + 0x254) = flagArg;
    *(s32 *)(mobj + 0x24c) = 0;
    *(u32 *)(mobj + 0) |= 0x40;
    *(u32 *)(mobj + 4) |= 0x400;
    mobjCalcMtx(mobj);
    animPoseSetAnim(*(s32 *)(mobj + 0x48), (lbl_803303e0 + 0x73), 1);
    if (flagArg != 0 && evtGetValue(evt, flagArg) != 0) {
        mobjDelete(name);
    }
    return 2;
}


extern s32 spmarioGetSystemLevel(void);
extern s32 func_8012b090(void);
extern s32 marioChkKey(void);
extern s32 marioCtrlOnChk(void);
extern s32 func_80158930(void);
extern f32 func_801318bc(void);
extern s32 camCheck3d(s32 id);
extern f64 sqrt(f64 x);
extern void marioTakeDamage(void *pos, s32 a, s32 b);
extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void *param, f32 z);

s32 mobj_fire_block(u8 *mobj);

s32 mobj_fire_block(u8 *mobj) {
    u8 *work = *(u8 **)(mobj + 0x230);
    u8 *mp;

    if (*(s32 *)(mobj + 0x24c) < 10) {
        marioGetPtr();
        if (spmarioGetSystemLevel() == 0) {
            *(f32 *)(work + 8) += *(f32 *)(work + 4) * *(f32 *)(gp + 0x1c);
        }
    }

    mp = marioGetPtr();
    if (spmarioGetSystemLevel() == 0 && mp != NULL && func_8012b090() && marioChkKey() && marioCtrlOnChk() && !func_80158930()) {
        typedef struct {
            u8 pad0[0xc];
            s32 numFire;
            u8 pad10[0x40];
            EmVec3 pos[16];
        } FireWork;
        FireWork *fw = (FireWork *)work;
        s32 i;
        for (i = 1; i < fw->numFire; i++) {
            s32 j;
            for (j = 0; j < 3; j++) {
                f32 dx = fw->pos[i].x - *(f32 *)(mp + 0x5c);
                f32 dy = fw->pos[i].y - (*(f32 *)(mp + 0x60) + (f32)j * (func_801318bc() / 2.0f));
                f32 dz = fw->pos[i].z - *(f32 *)(mp + 0x64);
                f32 dist;
                if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
                    dist = (f32)sqrt(dx * dx + dy * dy);
                } else {
                    dist = (f32)sqrt(dx * dx + dy * dy + dz * dz);
                }
                if (dist < 10.0f) {
                    marioTakeDamage(&fw->pos[i], 0, 1);
                    goto done;
                }
            }
        }
    }

done:
    dispEntry(5, 7, (void (*)(s32, void *))func_800f97f0, mobj, 0.0f);
    dispEntry(5, 10, (void (*)(s32, void *))func_800f9b14, mobj, 0.0f);
    return 0;
}


extern s32 lbl_8041b108[];
extern s32 irand(s32 max);
s32 mobj_blk_decideItem(u8 *mobj);
typedef struct {
    s32 id;
    s32 weight;
} BlkItemWeight;

s32 mobj_blk_decideItem(u8 *mobj) {
    BlkItemWeight *tbl = *(BlkItemWeight **)(mobj + 0x210);
    s32 total;
    s32 count;
    s32 r;
    s32 acc;
    s32 i;
    if ((s32)tbl < 0) {
        /* pointer table */
    } else if (tbl == NULL) {
        tbl = (BlkItemWeight *)lbl_8041b108;
    } else {
        s32 id = (s32)tbl;
        return (id == 0x226) ? 0 : id;
    }
    total = 0;
    count = 0;
    while (tbl[count].id != 0) {
        total += tbl[count].weight;
        count++;
    }
    if (total == 0) {
        __assert2(lbl_803303e0 + 0x7b, 0x9cd, lbl_803303e0 + 0x18b, lbl_803303e0 + 0x18f);
    }
    r = irand(total - 1);
    acc = 0;
    for (i = 0; i < count; i++) {
        acc += tbl[i].weight;
        if (r < acc) {
            return tbl[i].id;
        }
    }
    __assert2(lbl_803303e0 + 0x7b, 0x9db, lbl_803303e0 + 0x1a0, lbl_803303e0 + 0x1a2);
    return 0;
}


extern s32 marioGetGravity(void);
extern void spmarioSystemLevel(s32);
extern void swCoinSet(s32);

s32 func_800f821c(u8 *mobj);
s32 func_800f8a08(u8 *mobj);
s32 mobj_save_blk(u8 *mobj);
s32 func_800f7bac(u8 *mobj);
s32 mobj_jumpstand(u8 *mobj);

s32 func_800f821c(u8 *mobj) {
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (*(u32 *)mobj & 8U) {
                switch (*(s32 *)(mobj + 0x230)) {
                    case 0:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                        break;
                    case 1:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x77, 1);
                        break;
                    case 2:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x22a, 1);
                        break;
                    case 3:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2c2, 1);
                        break;
                }
                if (*(void **)(mobj + 0x244) != 0) {
                    mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                }
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 1:
            if (!(animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f)) {
                *(s32 *)(mobj + 0x230) = (*(s32 *)(mobj + 0x230) + 1) % 4;
                switch (*(s32 *)(mobj + 0x230)) {
                    case 0:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                        break;
                    case 1:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0xd6, 1);
                        break;
                    case 2:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2c6, 1);
                        break;
                    case 3:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2ca, 1);
                        break;
                }
                *(u32 *)mobj &= ~8U;
                *(s32 *)(mobj + 0x24c) = 0;
            }
            break;
    }
    return 0;
}

s32 func_800f8a08(u8 *mobj) {
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            switch (*(s32 *)(mobj + 0x230)) {
                case 0:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                    break;
                case 1:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0xd6, 1);
                    break;
                case 2:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2c6, 1);
                    break;
                case 3:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2ca, 1);
                    break;
            }
            *(s32 *)(mobj + 0x24c) += 1;
            break;
        case 1:
            if (*(u32 *)mobj & 8U) {
                mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                switch (*(s32 *)(mobj + 0x230)) {
                    case 0:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                        break;
                    case 1:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x77, 1);
                        break;
                    case 2:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x22a, 1);
                        break;
                    case 3:
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x2c2, 1);
                        break;
                }
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 2:
            if (!(animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f)) {
                *(u32 *)mobj &= ~8U;
                *(s32 *)(mobj + 0x24c) = 0;
            }
            break;
    }
    return 0;
}

s32 mobj_save_blk(u8 *mobj) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (*(u32 *)mobj & 8U) {
                if (*(s32 *)(mp + 0x3a4) != 0) {
                    *(u32 *)mobj &= ~8U;
                } else if (*(u16 *)(mp + 0x2c) == 0x4c) {
                    *(u32 *)mobj &= ~8U;
                } else {
                    marioKeyOff();
                    spmarioSystemLevel(1);
                    spsndSFXOn_3D(lbl_803303e0 + 0x66e, mobj + 0x18);
                    if (marioGetGravity() == 1) {
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x77, 1);
                    } else {
                        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                    }
                    *(s32 *)(mobj + 0x24c) += 1;
                }
            }
            break;
        case 1:
            if (!(animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f)) {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                if (*(void **)(mobj + 0x244) != 0) {
                    mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                    *(s32 *)(mobj + 0x24c) += 1;
                } else {
                    *(s32 *)(mobj + 0x24c) = 3;
                }
            }
            break;
        case 2:
            if (evtCheckID(*(s32 *)(mobj + 0x23c)) != 1) {
                *(s32 *)(mobj + 0x23c) = 0;
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 3:
            mobjRunEvent(mobj, *(void **)(mobj + 0x248));
            *(s32 *)(mobj + 0x24c) += 1;
            break;
        case 4:
            if (evtCheckID(*(s32 *)(mobj + 0x23c)) != 1) {
                spmarioSystemLevel(0);
                *(u32 *)mobj &= ~8U;
                marioKeyOn();
                *(s32 *)(mobj + 0x24c) = 0;
            }
            break;
    }
    return 0;
}

s32 func_800f7bac(u8 *mobj) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (*(u32 *)mobj & 8U) {
                if (*(u32 *)(mp + 4) & 0x100U) {
                    *(u32 *)mobj &= ~8U;
                } else {
                    *(u32 *)mobj &= ~0x100U;
                    spsndSFXOn_3D(lbl_803303e0 + 0x271, mobj + 0x18);
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                    if (*(void **)(mobj + 0x244) != 0) {
                        mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                    }
                    if (*(s32 *)(mobj + 0x254) != 0) {
                        if (*(s32 *)(mobj + 0x254) != -1) {
                            evtSetValue(0, *(s32 *)(mobj + 0x254), 1);
                        }
                    } else {
                        swCoinSet(*(s32 *)(mobj + 0x238));
                    }
                    *(s32 *)(mobj + 0x24c) += 1;
                }
            }
            break;
        case 1:
            if (!(animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f)) {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                *(u32 *)mobj &= ~8U;
                *(s32 *)(mobj + 0x24c) = 0x63;
            }
            break;
        case 0x63:
            if (*(u32 *)mobj & 8U) {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                spsndSFXOn_3D(lbl_803303e0 + 0x1cb, mobj + 0x18);
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 0x64:
            if (!(animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f)) {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                *(u32 *)mobj &= ~8U;
                *(s32 *)(mobj + 0x24c) = 0x63;
            }
            break;
    }
    return 0;
}

s32 mobj_jumpstand(u8 *mobj) {
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mobj + 0x48)), lbl_803303e0 + 0x19) == 0 &&
                animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) >= 1.0f) {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
            }
            if (*(u32 *)mobj & 8U) {
                if (!marioChkKey() || !marioCtrlOnChk() || spmarioGetSystemLevel() != 0) {
                    *(u32 *)mobj &= ~8U;
                } else {
                    if (strcmp(mobjGetModelName(mobj), lbl_803303e0 + 0xee) != 0) {
                        marioKeyOff();
                    }
                    mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                    if (strcmp(mobjGetModelName(mobj), lbl_803303e0 + 0xee) == 0) {
                        func_80142c90(*(f32 *)(mobj + 0x228));
                        spsndSFXOn_3D(lbl_803303e0 + 0x101, mobj + 0x18);
                    }
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                    *(u32 *)mobj &= ~8U;
                    *(s32 *)(mobj + 0x24c) += 1;
                }
            }
            break;
        case 1:
            if (strcmp(mobjGetModelName(mobj), lbl_803303e0 + 0xee) != 0) {
                if (evtCheckID(*(s32 *)(mobj + 0x23c)) == 1) {
                    break;
                }
                marioKeyOn();
            }
            *(s32 *)(mobj + 0x24c) = 0;
            break;
    }
    return 0;
}

extern s32 swCoinGet(s32 id);
extern void swCoinClear(s32 id);
extern void func_801560f0(u32 mask);
extern void func_80058404(s32 id, s32 flag);
extern void func_800acf78(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void spsndSFX_flagOn(s32 sfx, u32 flag);
extern void func_801bf6a4(void *h1, void *h2);
extern void func_8007cfc0(u8 *mobj);
extern s32 func_8012b4ac(void);
extern s32 func_801707a8(void);
extern void marioChgPose(const char *name);
extern s32 func_800af230(s32 a);
extern s32 func_800af2b0(s32 a);
extern u8 lbl_8041b62c[];

extern const char *hitGetName(void *h);
extern s32 spsndSFXOn(const char *name);
extern void *evtEntry(void *script, s32 priority, u32 flags);
s32 func_800f7d7c(u8 *mobj);
s32 mobj_eria_block(u8 *mobj);

s32 func_800f7d7c(u8 *mobj) {
    s32 i;
    s32 flag;
    u8 *mp;
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (*(u32 *)mobj & 8U) {
                mp = (u8 *)marioGetPtr();
                if (*(void **)(mp + 0x1c4) != NULL) {
                    for (i = 0; i < 3; i++) {
                        void **hp = (void **)(mobj + i * 0x88 + 0x5c);
                        if (*hp != NULL) {
                            if (strcmp(hitGetName(*(void **)(mp + 0x1c4)), hitGetName(*hp)) == 0) {
                                break;
                            }
                        }
                    }
                    if (i < 3) {
                        *(u32 *)mobj &= ~8U;
                        break;
                    }
                }
                spsndSFXOn_3D(lbl_803303e0 + 0x285, mobj + 0x18);
                if (*(u32 *)mobj & 0x200U) {
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                } else {
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x77, 1);
                }
                *(f32 *)(mobj + 0x34) = 0.0f;
                if (*(void **)(mobj + 0x244) != NULL) {
                    mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                }
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mobj + 0x48)) < 1.0f) {
                break;
            }
            {
                animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                flag = 0;
                if (*(void **)(mobj + 0x5c) != NULL && (*(u32 *)((u8 *)(*(void **)(mobj + 0x5c)) + 4) & 0x10000000U)) {
                    flag = 1;
                }
                if (*(void **)(mobj + 0xe4) != NULL && (*(u32 *)((u8 *)(*(void **)(mobj + 0xe4)) + 4) & 0x10000000U)) {
                    flag = 1;
                }
                if (*(void **)(mobj + 0x16c) != NULL && (*(u32 *)((u8 *)(*(void **)(mobj + 0x16c)) + 4) & 0x10000000U)) {
                    flag = 1;
                }
                mobjHitEntry(mobj, 0);
                if (*(u32 *)mobj & 0x200U) {
                    *(u32 *)mobj = (*(u32 *)mobj & ~0x200U) | 0x400U;
                    *(f32 *)(mobj + 0x34) = 270.0f;
                    hitDelete((const char *)(mobj + 0xe8));
                    *(void **)(mobj + 0xe4) = NULL;
                } else {
                    *(u32 *)mobj = (*(u32 *)mobj & ~0x400U) | 0x200U;
                    hitDelete((const char *)(mobj + 0x60));
                    *(void **)(mobj + 0x5c) = NULL;
                }
                if (flag != 0) {
                    func_8002d720((const char *)(mobj + 8), 0x10000000U);
                }
                if (*(s32 *)(mobj + 0x254) != 0) {
                    if (*(s32 *)(mobj + 0x254) != -1) {
                        if (evtGetValue(NULL, *(s32 *)(mobj + 0x254)) != 0) {
                            evtSetValue(NULL, *(s32 *)(mobj + 0x254), 0);
                        } else {
                            evtSetValue(NULL, *(s32 *)(mobj + 0x254), 1);
                        }
                    }
                } else {
                    if (swCoinGet(*(s32 *)(mobj + 0x238)) != 0) {
                        swCoinClear(*(s32 *)(mobj + 0x238));
                    } else {
                        swCoinSet(*(s32 *)(mobj + 0x238));
                    }
                }
                *(u32 *)mobj &= ~8U;
                *(s32 *)(mobj + 0x24c) = 0;
            }
            break;
    }
    return 0;
}

s32 mobj_eria_block(u8 *mobj) {
    u8 *mp = (u8 *)marioGetPtr();
    switch (*(s32 *)(mobj + 0x24c)) {
        case 0:
            if (*(u32 *)mobj & 8U) {
                if (*(s32 *)(mp + 0x3a4) != 0) {
                    *(u32 *)mobj &= ~8U;
                } else {
                    u8 *ev;
                    func_801560f0(8U);
                    marioKeyOff();
                    if (camCheck3d(*(s32 *)((u8 *)marioGetPtr() + 0x120)) != 0) {
                        func_80058404(*(s32 *)((u8 *)marioGetPtr() + 0x120), 1);
                        spsndSFXOn(lbl_803303e0 + 0x150);
                    }
                    *(u32 *)mobj &= ~0x100U;
                    spsndSFXOn_3D(lbl_803303e0 + 0x4f6, mobj + 0x18);
                    func_800acf78(0, *(f32 *)(mobj + 0x18), *(f32 *)(mobj + 0x1c) + 95.0f, *(f32 *)(mobj + 0x20), 1.0f);
                    *(s32 *)(mobj + 0x230) = 0;
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x19, 1);
                    spsndSFX_flagOn(spsndSFXOn(lbl_803303e0 + 0x512), 0x204U);
                    func_801bf6a4(*(void **)(mobj + 0x5c), *(void **)(mobj + 0xe4));
                    func_8007cfc0(mobj);
                    ev = (u8 *)evtEntry(lbl_8041b62c, 0, 0);
                    *(s32 *)(mobj + 0x234) = *(s32 *)(ev + 0x158);
                    *(s32 *)(mobj + 0x24c) += 1;
                }
            }
            break;
        case 1:
            *(s32 *)(mobj + 0x230) += 1;
            if (func_8012b4ac() == 0 && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                if (*(void **)(mp + 0x1c4) == NULL || func_801707a8() != 0) {
                    break;
                }
                marioChgPose(lbl_803303e0 + 0x525);
                *(u32 *)(mp + 8) |= 2U;
            }
            *(s32 *)(mobj + 0x228) = func_800af230(0);
            *(s32 *)(mobj + 0x24c) += 1;
            break;
        case 2:
            if (++(*(s32 *)(mobj + 0x230)) > 0xb4 && func_800af2b0(*(s32 *)(mobj + 0x228)) != 0) {
                spsndSFXOn(lbl_803303e0 + 0x529);
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 3:
            if (++(*(s32 *)(mobj + 0x230)) >= 0x258 && evtCheckID(*(s32 *)(mobj + 0x234)) == 0) {
                if (*(void **)(mobj + 0x244) != NULL) {
                    mobjRunEvent(mobj, *(void **)(mobj + 0x244));
                }
                *(s32 *)(mobj + 0x24c) += 1;
            }
            break;
        case 0x63:
            mobjDelete((const char *)(mobj + 8));
            break;
        case 4:
            break;

    }
    return 0;
}

extern s32 func_8012dab0(void);
extern void func_8002de94(void *mobj);
extern s32 func_800f7680(u8 *mobj);
extern s32 mobj_blk(u8 *mobj);
extern s32 func_800f71d8(u8 *mobj);
extern s32 func_800f8030(u8 *mobj);
extern s32 func_800f8408(u8 *mobj);
extern s32 swGetCoinId(void);
extern u32 strlen(const char *s);
extern s32 sprintf(char *buf, const char *fmt, ...);

s32 evt_mobj_blk(u8 *evt, s32 isFirstCall);
s32 evt_mobj_blk(u8 *evt, s32 isFirstCall) {
    char buf[128];
    const char *model;
    s32 *args = *(s32 **)(evt + 0x14);
    u32 type = (u32)evtGetValue(evt, args[0]);
    const char *name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    s32 itemId = evtGetValue(evt, args[5]);
    s32 script = evtGetValue(evt, args[6]);
    s32 flagVar = args[7];
    u8 *mobj;
    (void)isFirstCall;

    if (func_8012dab0() != 0) {
        return 2;
    }

    switch (type & 0xfffU) {
        case 0:
            if (type & 0x4000U) {
                model = lbl_803303e0 + 0x313;
            } else {
                model = lbl_803303e0 + 0x324;
            }
            break;
        case 1:
            if (type & 0x4000U) {
                model = lbl_803303e0 + 0x331;
            } else {
                model = lbl_803303e0 + 0x347;
            }
            break;
        case 2:
            model = lbl_803303e0 + 0x371;
            if (type & 0x4000U) {
                model = lbl_803303e0 + 0x359;
            }
            type = (type & ~0xfffU) | 1U;
            break;
        case 3:
            if (type & 0x4000U) {
                model = lbl_803303e0 + 0x385;
            } else {
                model = lbl_803303e0 + 0x39c;
            }
            break;
        case 4:
            model = lbl_803303e0 + 0x3af;
            break;
        case 6:
            model = lbl_803303e0 + 0x3bd;
            break;
        case 7:
            model = lbl_803303e0 + 0x260;
            break;
        case 5:
            model = lbl_803303e0 + 0x3ce;
            break;
        case 8:
        case 9:
            model = lbl_803303e0 + 0x3de;
            break;
        case 10:
        case 11:
            model = lbl_803303e0 + 0x3f0;
            break;
        case 12:
        case 13:
            model = lbl_803303e0 + 0x2af;
            break;
        case 14:
        case 15:
            model = lbl_803303e0 + 0x407;
            break;
        case 16:
        case 17:
            model = lbl_803303e0 + 0x41a;
            break;
        case 18:
            model = lbl_803303e0 + 0x42a;
            break;
        case 19:
            model = lbl_803303e0 + 0x440;
            break;
        case 20:
            model = lbl_803303e0 + 0x456;
            break;
        case 21:
            model = lbl_803303e0 + 0x46c;
            break;
        case 22:
            model = lbl_803303e0 + 0x482;
            break;
        case 23:
            model = lbl_803303e0 + 0x492;
            break;
        case 24:
            model = lbl_803303e0 + 0x4a2;
            break;
        case 25:
            model = lbl_803303e0 + 0x2a1;
            break;
        case 26:
            model = lbl_803303e0 + 0x4b0;
            break;
        case 27:
            model = lbl_803303e0 + 0x4bf;
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            model = lbl_803303e0 + 0x4ce;
            break;
        default:
            __assert2(lbl_803303e0 + 0x7b, 0xf23, lbl_803303e0 + 0x1a0, lbl_803303e0 + 0x4e2);
            break;
    }

    switch (type & 0xfffU) {
        case 9:
        case 12:
        case 13:
        case 25:
            break;
        default:
            if (strncmp((const char *)(gp + 0x44), lbl_803303e0 + 0x4eb, strlen(lbl_803303e0 + 0x4eb)) == 0) {
                sprintf(buf, lbl_803303e0 + 0x4ee, model);
                model = buf;
            }
            break;
    }

    if (animGroupBaseAsync(model, 0, 0) == 0) {
        return 0;
    }

    mobjEntry(name, model);
    mobj = (u8 *)mobjNameToPtr(name);
    if (type & 0x4000U) {
        *(u32 *)(mobj + 4) |= 0x100U;
    }
    type &= ~0x4000U;
    mobjSetPosition(name, x, y, z);
    *(u32 *)(mobj + 4) |= 0x20U;
    if ((s32)(type & 0xfffU) == 6) {
        *(u32 *)(mobj + 4) |= 0x80U;
    }
    switch ((s32)(type & 0xfffU)) {
        case 0:
        case 7:
            func_8002de94(mobj);
            break;
    }
    if (type & 0x8000U) {
        *(u32 *)(mobj + 0) |= 0x100U;
    }

    switch ((s32)(type & 0xfffU)) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
            *(void **)(mobj + 0x240) = (void *)func_800f7680;
            *(u32 *)(mobj + 0) |= 0x06200000U;
            break;
        case 1:
        case 10:
        case 11:
            *(void **)(mobj + 0x240) = (void *)mobj_blk;
            *(u32 *)(mobj + 4) |= 0x400U;
            *(u32 *)(mobj + 0) |= 0x06000000U;
            break;
        case 3:
            *(void **)(mobj + 0x240) = (void *)func_800f71d8;
            break;
        case 4:
            *(void **)(mobj + 0x240) = (void *)func_800f7ac0;
            break;
        case 5:
            *(void **)(mobj + 0x240) = (void *)func_800f7bac;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
        case 19:
        case 20:
        case 21:
            *(void **)(mobj + 0x240) = (void *)func_800f8030;
            break;
        case 16:
        case 17:
            *(void **)(mobj + 0x240) = (void *)func_800f7d7c;
            break;
        case 22:
            *(void **)(mobj + 0x240) = (void *)func_800f8214;
            *(u32 *)(mobj + 0) |= 0x10000020U;
            break;
        case 23:
            *(void **)(mobj + 0x240) = (void *)func_800f821c;
            *(s32 *)(mobj + 0x230) = 0;
            break;
        case 24:
        case 25:
            *(void **)(mobj + 0x240) = (void *)func_800f8030;
            *(u32 *)(mobj + 4) |= 0x400U;
            break;
        case 26:
        case 27:
            *(void **)(mobj + 0x240) = (void *)func_800f8408;
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            *(void **)(mobj + 0x240) = (void *)func_800f8a08;
            *(s32 *)(mobj + 0x230) = (s32)((s32)(type & 0xfffU) - 28);
            break;
        case 2:
            break;
    }

    switch ((s32)(type & 0xfffU)) {
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 26:
        case 27:
            *(u32 *)(mobj + 0) |= 0x200U;
            mobjHitEntry(mobj, 0);
            hitDelete((const char *)(mobj + 0x60));
            *(void **)(mobj + 0x5c) = NULL;
            break;
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
            *(u32 *)(mobj + 0) |= 0x400U;
            *(f32 *)(mobj + 0x34) = 270.0f;
            mobjHitEntry(mobj, 0);
            hitDelete((const char *)(mobj + 0xe8));
            *(void **)(mobj + 0xe4) = NULL;
            break;
    }

    *(s32 *)(mobj + 0x244) = script;
    *(u32 *)(mobj + 0) |= 4U;
    *(u32 *)(mobj + 0) |= 0xe9100000U;
    *(u32 *)(mobj + 4) |= 1U;
    *(s32 *)(mobj + 0x254) = flagVar;
    *(s32 *)(mobj + 0x24c) = 0;

    switch ((s32)(type & 0xfffU)) {
        case 26:
        case 27:
            *(u32 *)(mobj + 0) &= ~0xfef00000U;
            break;
    }
    switch ((s32)(type & 0xfffU)) {
        case 7:
            *(u32 *)(mobj + 0) &= ~0xfff00000U;
            *(u32 *)(mobj + 0) |= 0x0a300000U;
            break;
    }

    *(s32 *)(mobj + 0x210) = itemId;
    mobjCalcMtx(mobj);
    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
    *(s32 *)(mobj + 0x238) = swGetCoinId();

    if (flagVar != -1) {
        if ((flagVar != 0 && evtGetValue(evt, flagVar) != 0) || swCoinGet(*(s32 *)(mobj + 0x238)) != 0) {
            *(u32 *)(mobj + 0) &= ~0x100U;
            switch ((s32)(type & 0xfffU)) {
                case 0:
                case 6:
                case 7:
                case 8:
                case 9:
                    mobjDelete(name);
                    break;
                case 1:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0xd6, 1);
                    *(s32 *)(mobj + 0x24c) = 0x5a;
                    break;
                case 3:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0xd6, 1);
                    *(s32 *)(mobj + 0x24c) = 0x5a;
                    break;
                case 10:
                case 11:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0xd6, 1);
                    *(s32 *)(mobj + 0x24c) = 0x5a;
                    break;
                case 4:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                    *(s32 *)(mobj + 0x24c) = 0;
                    break;
                case 5:
                case 14:
                case 15:
                case 18:
                case 19:
                case 20:
                case 21:
                    animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_803303e0 + 0x73, 1);
                    *(s32 *)(mobj + 0x24c) = 0x63;
                    break;
                case 12:
                case 13:
                    mobjDelete(name);
                    break;
                case 16:
                    mobjHitEntry(mobj, 0);
                    *(u32 *)(mobj + 0) &= ~0x200U;
                    *(u32 *)(mobj + 0) |= 0x400U;
                    *(f32 *)(mobj + 0x34) = 270.0f;
                    hitDelete((const char *)(mobj + 0xe8));
                    *(void **)(mobj + 0xe4) = NULL;
                    break;
                case 17:
                    mobjHitEntry(mobj, 0);
                    *(u32 *)(mobj + 0) &= ~0x400U;
                    *(u32 *)(mobj + 0) |= 0x200U;
                    *(f32 *)(mobj + 0x34) = 0.0f;
                    hitDelete((const char *)(mobj + 0x60));
                    *(void **)(mobj + 0x5c) = NULL;
                    break;
                case 2:
                    break;
            }
        }
    }

    return 2;
}

#ifdef __cplusplus
}
#endif

extern "C" {
void pouchAddCoin(s32 n);
void *itemEntry(const char *name, s32 type, s32 mode, f32 x, f32 y, f32 z, s32 a, s32 b);
s32 func_800f71d8(u8 *mop);
}
s32 func_800f71d8(u8 *mop) {
    switch (*(s32 *)(mop + 0x24c)) {
        case 0:
            if (*(u32 *)(mop + 0) & 8U) {
                *(u32 *)(mop + 0) &= ~0x100U;
                if (*(u32 *)(mop + 4) & 0x40U) {
                    animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x19, 1);
                    if (*(s32 *)(mop + 0x254) != 0) {
                        if (*(s32 *)(mop + 0x254) != -1) {
                            evtSetValue(NULL, *(s32 *)(mop + 0x254), 1);
                        }
                    } else {
                        swCoinSet(*(s32 *)(mop + 0x238));
                    }
                    *(s32 *)(mop + 0x230) = 0xd8;
                    *(s32 *)(mop + 0x234) = 0;
                    *(u32 *)(mop + 0) &= ~8U;
                    *(u32 *)(mop + 4) &= ~0x40U;
                    *(s32 *)(mop + 0x24c) = 1;
                } else {
                    animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x19, 1);
                    if (*(s32 *)(mop + 0x254) != 0) {
                        if (*(s32 *)(mop + 0x254) != -1) {
                            evtSetValue(NULL, *(s32 *)(mop + 0x254), 1);
                        }
                    } else {
                        swCoinSet(*(s32 *)(mop + 0x238));
                    }
                    if (*(void **)(mop + 0x244) != NULL) {
                        mobjRunEvent(mop, *(void **)(mop + 0x244));
                    } else {
                        u32 *item;
                        func_801bf6a4(*(void **)(mop + 0x5c), *(void **)(mop + 0xe4));
                        func_8007cfc0(mop);
                        spsndSFXOn_3D(lbl_803303e0 + 0x1e2, mop + 0x18);
                        spsndSFXOn_3D(lbl_803303e0 + 0x1cb, mop + 0x18);
                        pouchAddCoin(1);
                        item = (u32 *)itemEntry(NULL, 1, 4, *(f32 *)(mop + 0x18), *(f32 *)(mop + 0x1c), *(f32 *)(mop + 0x20), 0, 0);
                        *(s32 *)(mop + 0x230) = 0xd8;
                        *(s32 *)(mop + 0x234) = 1;
                        if (item != NULL) {
                            switch (marioGetGravity()) {
                                case 0: *item |= 0x10000000U; break;
                                case 2: *item |= 0x40000000U; break;
                                case 1: *item |= 0x20000000U; break;
                                case 3: *item |= 0x80000000U; break;
                            }
                        }
                    }
                    *(s32 *)(mop + 0x24c) += 1;
                    *(u32 *)(mop + 0) &= ~8U;
                }
            }
            break;
        case 1:
            if (*(s32 *)(mop + 0x230) > 0) {
                *(s32 *)(mop + 0x230) -= 1;
            }
            if (*(s32 *)(mop + 0x230) <= 0) {
                *(s32 *)(mop + 0x234) = 0x3e7;
            }
            if (*(u32 *)(mop + 0) & 8U) {
                u32 *item;
                func_801bf6a4(*(void **)(mop + 0x5c), *(void **)(mop + 0xe4));
                func_8007cfc0(mop);
                spsndSFXOn_3D(lbl_803303e0 + 0x1e2, mop + 0x18);
                spsndSFXOn_3D(lbl_803303e0 + 0x1cb, mop + 0x18);
                pouchAddCoin(1);
                item = (u32 *)itemEntry(NULL, 1, 4, *(f32 *)(mop + 0x18), *(f32 *)(mop + 0x1c), *(f32 *)(mop + 0x20), 0, 0);
                *(s32 *)(mop + 0x234) += 1;
                if (item != NULL) {
                    switch (marioGetGravity()) {
                        case 0: *item |= 0x10000000U; break;
                        case 2: *item |= 0x40000000U; break;
                        case 1: *item |= 0x20000000U; break;
                        case 3: *item |= 0x80000000U; break;
                    }
                }
                *(u32 *)(mop + 0) &= ~8U;
                animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x19, 1);
                if (*(s32 *)(mop + 0x234) >= 0x3e8) {
                    *(s32 *)(mop + 0x24c) = 0x14;
                }
            }
            break;
        case 0x14:
            if (animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0xd6, 1);
            *(s32 *)(mop + 0x24c) = 0x5a;
            break;
        case 0x5a:
            if (*(u32 *)(mop + 0) & 8U) {
                func_801bf6a4(*(void **)(mop + 0x5c), *(void **)(mop + 0xe4));
                func_8007cfc0(mop);
                spsndSFXOn_3D(lbl_803303e0 + 0x1cb, mop + 0x18);
                animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0x22a, 1);
                *(u32 *)(mop + 0) &= ~8U;
                *(s32 *)(mop + 0x24c) += 1;
            }
            break;
        case 0x5b:
            if (!(*(u32 *)(mop + 0) & 8U)) {
                *(s32 *)(mop + 0x24c) = 0x5a;
            } else if (!(animPoseGetLoopTimes(*(s32 *)(mop + 0x48)) < 1.0f)) {
                animPoseSetAnim(*(s32 *)(mop + 0x48), lbl_803303e0 + 0xd6, 1);
                *(u32 *)(mop + 0) &= ~8U;
                *(s32 *)(mop + 0x24c) = 0x5a;
            }
            break;
    }
    return 0;
}

extern "C" {
extern const char * lbl_8041ac40[];
extern const char * lbl_8041ac88[];
extern s32 mobj_sui_15(u8 *);
extern s32 mobj_sui(u8 *);
extern s32 mobj_hip_kui(u8 *);
extern s32 mobj_thako(u8 *);
extern void mobjCalcMtx2(void *);
extern f32 intplGetValue(s32, f32, f32, s32, s32);
extern void func_8015edf8(void *, f32, f32, f32);
extern void spsndSetSfxPlayerPos(s32, void *);
extern void func_800b5938(s32, f32, f32, f32, f32);
extern void PSVECSubtract(const void *, const void *, void *);

s32 evt_mobj_sui(u8 * evt, s32 isFirstCall);
s32 evt_mobj_jump_kumo(u8 * evt, s32 isFirstCall);
s32 evt_mobj_hip_kui(u8 * evt, s32 isFirstCall);
s32 evt_mobj_thako(u8 * evt, s32 isFirstCall);
s32 func_800f8030(u8 * mobj);
s32 mobj_kaze(u8 * mobj);

s32 evt_mobj_jump_kumo(u8 * evt, s32 isFirstCall);
s32 evt_mobj_hip_kui(u8 * evt, s32 isFirstCall);
s32 evt_mobj_thako(u8 * evt, s32 isFirstCall);
s32 func_800f8030(u8 * mobj);
s32 mobj_kaze(u8 * mobj);

s32 evt_mobj_sui(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    void * script = (void *)evtGetValue(evt, args[5]);
    s32 flag = args[6];
    void * extra = (void *)evtGetValue(evt, args[7]);
    u8 * mp;
    (void)isFirstCall;

    if (!animGroupBaseAsync(lbl_8041ac40[type], 0, 0)) {
        return 0;
    }

    mobjEntry((const char *)name, lbl_8041ac40[type]);
    mp = (u8 *)mobjNameToPtr((const char *)name);
    switch (type) {
        case 4:
        case 5:
        case 17:
            *(u32 *)(mp + 0) |= 0x200;
            hitDelete((const char *)(mp + 0x60));
            *(void **)(mp + 0x5c) = NULL;
            break;
        case 6:
        case 7:
            *(u32 *)(mp + 0) |= 0x400;
            *(f32 *)(mp + 0x34) = 270.0f;
            hitDelete((const char *)(mp + 0xe8));
            *(void **)(mp + 0xe4) = NULL;
            break;
    }

    mobjSetPosition((const char *)name, x, y, z);
    switch (type) {
        case 15:
        case 16:
            *(void **)(mp + 0x240) = (void *)mobj_sui_15;
            *(void **)(mp + 0x230) = extra;
            break;
        default:
            *(void **)(mp + 0x240) = (void *)mobj_sui;
            break;
    }
    *(void **)(mp + 0x244) = script;

    *(u32 *)(mp + 0) |= 4U;
    *(u32 *)(mp + 0) |= 0xeab00000U;
    *(s32 *)(mp + 0x254) = flag;
    *(s32 *)(mp + 0x24c) = 0;

    switch (type) {
        case 2:
        case 3:
            *(u32 *)(mp + 0) &= ~0xfdf00000U;
            break;
    }
    switch (type) {
        case 13:
        case 14: {
            struct { f32 x, y, z; } sc = { 0.5f, 0.5f, 1.0f };
            *(f32 *)(mp + 0x24) = sc.x;
            *(f32 *)(mp + 0x28) = sc.y;
            *(f32 *)(mp + 0x2c) = sc.z;
            *(u32 *)(mp + 0) |= 0x800;
            break;
        }
    }

    switch (type) {
        case 16:
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            break;
        default:
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            break;
    }

    mobjCalcMtx(mp);
    if (flag != 0 && evtGetValue(evt, flag) != 0) {
        mobjDelete(name);
    }
    return 2;
}

s32 evt_mobj_jump_kumo(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * mp;
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    f32 power = evtGetFloat(evt, args[5]);
    void * script = (void *)evtGetValue(evt, args[6]);
    (void)isFirstCall;

    if (!animGroupBaseAsync(lbl_8041ac88[type], 0, 0)) {
        return 0;
    }

    mobjEntry((const char *)name, lbl_8041ac88[type]);
    mp = (u8 *)mobjNameToPtr((const char *)name);
    if (type == 0) {
        mobjHitEntry(mp, 2);
    } else {
        mobjHitEntry(mp, 4);
    }
    hitDelete((const char *)(mp + 0x60));
    *(void **)(mp + 0x5c) = NULL;
    mobjSetPosition((const char *)name, x, y, z);
    if (type == 0) {
        *(void **)(mp + 0x240) = (void *)mobj_jump_kumo;
    } else {
        *(void **)(mp + 0x240) = (void *)mobj_big_jump_kumo;
    }
    *(void **)(mp + 0x244) = script;
    u32 flags = *(u32 *)(mp + 0);
    flags |= 0x40U;
    *(u32 *)(mp + 0) = flags;
    *(u32 *)(mp + 0) |= 0x00800000U;
    *(s32 *)(mp + 0x24c) = 0;
    *(f32 *)(mp + 0x228) = power;
    if (type == 0) {
        *(f32 *)(mp + 0x24) = *(f32 *)(mp + 0x28) = *(f32 *)(mp + 0x2c) = 0.75f;
    }
    mobjCalcMtx(mp);
    if (type == 0) {
        *(f32 *)(mp + 0x1f8) = 70.0f * *(f32 *)(mp + 0x28);
        mobjCalcMtx2(mp);
    } else {
        *(f32 *)(mp + 0x1f8) = 95.0f * *(f32 *)(mp + 0x28);
        mobjCalcMtx2(mp);
    }
    animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
    if (*(u8 **)(mp + 0x5c) != NULL) {
        *(u32 *)(*(u8 **)(mp + 0x5c) + 4) |= 0x00100000U;
    }
    if (*(u8 **)(mp + 0xe4) != NULL) {
        *(u32 *)(*(u8 **)(mp + 0xe4) + 4) |= 0x00100000U;
    }
    if (*(u8 **)(mp + 0x16c) != NULL) {
        *(u32 *)(*(u8 **)(mp + 0x16c) + 4) |= 0x00100000U;
    }
    return 2;
}

s32 evt_mobj_hip_kui(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    void * script1 = (void *)evtGetValue(evt, args[5]);
    void * script2 = (void *)evtGetValue(evt, args[6]);
    s32 flag = args[7];
    u8 * mp;
    (void)isFirstCall;

    if (!animGroupBaseAsync(lbl_803303e0 + 0x62a, 0, 0)) {
        return 0;
    }

    mobjEntry((const char *)name, lbl_803303e0 + 0x62a);
    mp = (u8 *)mobjNameToPtr((const char *)name);
    mobjSetPosition((const char *)name, x, y, z);
    *(void **)(mp + 0x240) = (void *)mobj_hip_kui;
    *(void **)(mp + 0x244) = script1;
    *(void **)(mp + 0x248) = script2;
    *(u32 *)(mp + 0) |= 0x02000000U;
    *(u32 *)(mp + 4) |= 1U;
    *(s32 *)(mp + 0x254) = flag;
    *(s32 *)(mp + 0x24c) = 0;
    mobjCalcMtx(mp);

    switch (type) {
        case 0:
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            *(f32 *)(mp + 0x1f8) = 50.0f;
            mobjCalcMtx2(mp);
            break;
        case 1:
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            *(f32 *)(mp + 0x1f8) = 75.0f;
            mobjCalcMtx2(mp);
            break;
    }

    if (flag != 0 && evtGetValue(evt, flag) != 0) {
        if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x73) == 0) {
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            *(f32 *)(mp + 0x1f8) = 10.0f;
            mobjCalcMtx2(mp);
        } else {
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
            *(f32 *)(mp + 0x1f8) = 10.0f;
            mobjCalcMtx2(mp);
        }
        *(s32 *)(mp + 0x24c) = 2;
    }
    return 2;
}

s32 evt_mobj_thako(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    void * script1 = (void *)evtGetValue(evt, args[5]);
    void * script2 = (void *)evtGetValue(evt, args[6]);
    void * work = (void *)evtGetValue(evt, args[7]);
    s32 flag = args[8];
    u8 * mp;
    const char * models[4] = { "MOBJ_thako", "MOBJ_big_thako", "MOBJ_gw_ta", "MOBJ_gw_ta_big" };
    const char * model;
    (void)isFirstCall;

    model = models[type];
    if (strncmp((const char *)gp + 0x44, lbl_803303e0 + 0x15c, 3) == 0) {
        type += 2;
        model = models[type];
    }

    if (!animGroupBaseAsync(model, 0, 0)) {
        return 0;
    }

    mobjEntry((const char *)name, model);
    mp = (u8 *)mobjNameToPtr((const char *)name);
    mobjHitEntry(mp, 6);
    mobjSetPosition((const char *)name, x, y, z);
    *(void **)(mp + 0x240) = (void *)mobj_thako;
    *(void **)(mp + 0x244) = script1;
    *(void **)(mp + 0x248) = script2;
    *(void **)(mp + 0x230) = work;
    *(u32 *)(mp + 0) |= 0x46U;
    *(u32 *)(mp + 0) |= 0x00400000U;
    *(s32 *)(mp + 0x254) = flag;
    *(s32 *)(mp + 0x24c) = 0;
    mobjCalcMtx(mp);

    if (flag != 0 && (evtGetValue(evt, flag) != 0 || flag == 1)) {
        *(s32 *)(mp + 0x24c) = 99;
    }
    return 2;
}

s32 func_800f8030(u8 * mp) {
    const char * name;
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (*(u32 *)(mp + 0) & 8U) {
                *(u32 *)(mp + 0) &= ~0x100U;
                name = mobjGetModelName(mp);
                if (strcmp(name, lbl_803303e0 + 0x2a1) == 0 || strcmp(name, lbl_803303e0 + 0x2af) == 0) {
                    spsndSFXOn_3D(lbl_803303e0 + 3, mp + 0x18);
                }
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                if (*(void **)(mp + 0x244) != NULL) {
                    mobjRunEvent(mp, *(void **)(mp + 0x244));
                }
                *(s32 *)(mp + 0x24c) += 1;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            name = mobjGetModelName(mp);
            if (strcmp(name, lbl_803303e0 + 0x2a1) == 0 || strcmp(name, lbl_803303e0 + 0x2af) == 0) {
                func_800b5938(1, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 1.0f);
            } else {
                func_800b5938(0, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 1.0f);
            }
            name = mobjGetModelName(mp);
            if (strcmp(name, lbl_803303e0 + 0x2a1) == 0 || strcmp(name, lbl_803303e0 + 0x2af) == 0) {
                mobjDelete((const char *)(mp + 8));
            }
            break;
    }
    return 0;
}

s32 mobj_kaze(u8 * mp) {
    u8 * wk = *(u8 **)(mp + 0x230);
    u8 * mario = (u8 *)marioGetPtr();

    *(f32 *)(mp + 0x18) = *(f32 *)(wk + 0);
    *(f32 *)(mp + 0x1c) = *(f32 *)(wk + 4);
    *(f32 *)(mp + 0x20) = *(f32 *)(wk + 8);
    mobjCalcMtx(mp);
    PSVECSubtract(mp + 0x18, wk + 0xc, wk + 0x18);
    *(f32 *)(wk + 0xc) = *(f32 *)(mp + 0x18);
    *(f32 *)(wk + 0x10) = *(f32 *)(mp + 0x1c);
    *(f32 *)(wk + 0x14) = *(f32 *)(mp + 0x20);
    *(f32 *)(mp + 0x1c) += 16.0f;
    *(f32 *)(mp + 0x24) = (f32)intplGetValue(11, 0.95f, 1.0f, *(s32 *)((u8 *)gp + 0x14) + *(s32 *)(mp + 0x48) * 7, 40);
    *(f32 *)(mp + 0x28) = *(f32 *)(mp + 0x24);

    if (*(void **)(mp + 0xe4) != NULL) {
        if (*(void **)(mario + 0x1c4) == *(void **)(mp + 0xe4)) {
            *(f32 *)(mario + 0x134) = *(f32 *)(wk + 0x18);
            *(f32 *)(mario + 0x138) = *(f32 *)(wk + 0x1c);
            *(f32 *)(mario + 0x13c) = *(f32 *)(wk + 0x20);
            if (*(u32 *)(wk + 0x24) == 0xffffffffU) {
                *(s32 *)(wk + 0x24) = ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x637, mp + 0x18);
            }
        }
        func_8015edf8(*(void **)(mp + 0xe4), *(f32 *)(wk + 0x18), *(f32 *)(wk + 0x1c), *(f32 *)(wk + 0x20));
    } else {
        if (*(u32 *)(wk + 0x24) != 0xffffffffU) {
            spsndSFXOff(*(s32 *)(wk + 0x24));
            *(s32 *)(wk + 0x24) = -1;
        }
    }

    if (*(u32 *)(wk + 0x24) != 0xffffffffU) {
        spsndSetSfxPlayerPos(*(s32 *)(wk + 0x24), mp + 0x18);
    }
    return 0;
}


extern void func_8002ed90(void);
extern void func_8002ed80(void);
extern void marioChgMot(s32 mot);
extern void effSmallStar(s32 a, s32 b, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz);
extern const char * animPoseGetCurrentAnim(s32 id);
extern void spsndSetFlag(u32 flag);
extern void spsndClearFlag(u32 flag);
extern s32 pouchCheckHaveItem(s32 item);
extern void pouchRemoveItem(s32 item);
extern const char * msgSearch(const char * name);
extern s32 msgWindow_Entry(const char * msg, s32 a, s32 b);
extern u8 * evtEntryType(void * script, s32 a, s32 b, s32 c);
extern void * hitCheckFilter(void * cb, f32 * hx, f32 * hy, f32 * hz, f32 * dist, f32 * nx, f32 * ny, f32 * nz, f32 sx, f32 sy, f32 sz, f32 dx, f32 dy, f32 dz);
extern s32 windowCheckID(s32 id);
extern s32 pouchCheckPixlSelected(s32 item);
extern void func_800caf74(s32 type, f32 x, f32 y, f32 z);
extern u8 * animPoseGetAnimBaseDataPtr(s32 id);
extern void func_8002dfc4(void);
extern u8 lbl_8041aca8[];
extern f64 fabs(f64 x);

s32 mobj_sui_15(u8 * mp) {
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            func_8002ed90();
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            if (*(u32 *)(mp + 0x250) == 0x800000U || *(u32 *)(mp + 0x250) == 0x2000000U) {
                marioChgMot(8);
            }
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 3, mp + 0x18);
            effSmallStar(0, 4, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 0.0f, -1.0f, 0.0f);
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x73) == 0) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
            }
            {
                const char ** list = *(const char ***)(mp + 0x230);
                if (list != NULL) {
                    while (*list != NULL) {
                        u8 * p = mobjNameToPtrNoAssert(*list);
                        if (strcmp((const char *)(mp + 8), *list) == 0) {
                            __assert2(lbl_803303e0 + 0x7b, 0x28e, lbl_803303e0 + 0x86, lbl_803303e0 + 0xa5, mp + 8);
                        }
                        if (p != NULL) {
                            if (strcmp(mobjGetModelName(p), mobjGetModelName(mp)) == 0) {
                                if (strcmp(animPoseGetCurrentAnim(*(s32 *)(p + 0x48)), lbl_803303e0 + 0x73) == 0) {
                                    animPoseSetAnim(*(s32 *)(p + 0x48), lbl_803303e0 + 0x19, 1);
                                } else {
                                    animPoseSetAnim(*(s32 *)(p + 0x48), lbl_803303e0 + 0x77, 1);
                                }
                            }
                        }
                        list++;
                    }
                }
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                break;
            }
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x19) == 0) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            }
            {
                const char ** list = *(const char ***)(mp + 0x230);
                if (list != NULL) {
                    while (*list != NULL) {
                        u8 * p = mobjNameToPtrNoAssert(*list);
                        if (p != NULL) {
                            if (strcmp(mobjGetModelName(p), mobjGetModelName(mp)) == 0) {
                                if (strcmp(animPoseGetCurrentAnim(*(s32 *)(p + 0x48)), lbl_803303e0 + 0x19) == 0) {
                                    animPoseSetAnim(*(s32 *)(p + 0x48), lbl_803303e0 + 0xd6, 1);
                                } else {
                                    animPoseSetAnim(*(s32 *)(p + 0x48), lbl_803303e0 + 0x73, 1);
                                }
                            }
                        }
                        list++;
                    }
                }
            }
            if (*(s32 *)(mp + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            }
            func_8002ed80();
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            break;
    }
    return 0;
}

s32 mobj_hip_kui(u8 * mp) {
    u8 * mario = (u8 *)marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            if (*(u32 *)(mario + 4) & 0x100U) {
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x5dc, mp + 0x18);
            } else {
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x5f6, mp + 0x18);
            }
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x73) == 0) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
            }
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            if (*(s32 *)(mp + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x19) == 0) {
                *(f32 *)(mp + 0x1f8) = 50.0f * (1.0f - animPoseGetLoopTimes(*(s32 *)(mp + 0x48)));
            } else {
                *(f32 *)(mp + 0x1f8) = 75.0f * (1.0f - animPoseGetLoopTimes(*(s32 *)(mp + 0x48)));
            }
            if (*(f32 *)(mp + 0x1f8) < 10.0f) {
                *(f32 *)(mp + 0x1f8) = 10.0f;
            }
            mobjCalcMtx2(mp);
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                break;
            }
            if (func_801707a8() != 0) {
                break;
            }
            *(u32 *)(mp + 0) &= ~8U;
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 2:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            if (func_801707a8() != 0) {
                break;
            }
            mobjRunEvent(mp, *(void **)(mp + 0x248));
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x60c, mp + 0x18);
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x19) == 0) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x622, 1);
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x626, 1);
            }
            if (*(s32 *)(mp + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 0);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 3:
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x622) == 0) {
                f32 h = 40.0f * animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) + 10.0f;
                *(f32 *)(mp + 0x1f8) = h;
                if (h > 50.0f) {
                    *(f32 *)(mp + 0x1f8) = 50.0f;
                }
            } else {
                f32 h = 65.0f * animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) + 10.0f;
                *(f32 *)(mp + 0x1f8) = h;
                if (h > 75.0f) {
                    *(f32 *)(mp + 0x1f8) = 75.0f;
                }
            }
            mobjCalcMtx2(mp);
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                break;
            }
            if (strcmp(animPoseGetCurrentAnim(*(s32 *)(mp + 0x48)), lbl_803303e0 + 0x622) == 0) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            }
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            break;
        case 99:
            break;
    }
    return 0;
}

s32 mobj_sui(u8 * mp) {
    const char * name;
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            func_8002ed90();
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            if (*(u32 *)(mp + 0x250) == 0x800000U || *(u32 *)(mp + 0x250) == 0x2000000U) {
                marioChgMot(8);
            }
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 3, mp + 0x18);
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            effSmallStar(0, 4, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 0.0f, -1.0f, 0.0f);
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            name = mobjGetModelName(mp);
            if (strcmp(name, lbl_803303e0 + 0x1d) == 0 ||
                strcmp(name, lbl_803303e0 + 0x28) == 0 ||
                strcmp(name, lbl_803303e0 + 0x37) == 0 ||
                strcmp(name, lbl_803303e0 + 0x44) == 0 ||
                strcmp(name, lbl_803303e0 + 0x56) == 0 ||
                strcmp(name, lbl_803303e0 + 0x63) == 0) {
                *(u32 *)(mp + 0) |= 0x4000U;
                mobjHitOff((const char *)(mp + 8));
            }
            name = mobjGetModelName(mp);
            if (strcmp(name, lbl_803303e0 + 0x1d) == 0 ||
                strcmp(name, lbl_803303e0 + 0x37) == 0 ||
                strcmp(name, lbl_803303e0 + 0x44) == 0 ||
                strcmp(name, lbl_803303e0 + 0x56) == 0 ||
                strcmp(name, lbl_803303e0 + 0x63) == 0) {
                func_800b5938(1, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 0.5f);
            } else if (strcmp(name, lbl_803303e0 + 0x28) == 0) {
                func_800b5938(1, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 1.0f);
            } else {
                func_800b5938(0, *(f32 *)(mp + 0x18), 12.5f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 1.0f);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 2:
            if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            if (*(s32 *)(mp + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            }
            func_8002ed80();
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            name = mobjGetModelName(mp);
            if (strcmp(name, lbl_803303e0 + 0x1d) == 0 ||
                strcmp(name, lbl_803303e0 + 0x28) == 0 ||
                strcmp(name, lbl_803303e0 + 0x37) == 0 ||
                strcmp(name, lbl_803303e0 + 0x44) == 0 ||
                strcmp(name, lbl_803303e0 + 0x56) == 0 ||
                strcmp(name, lbl_803303e0 + 0x63) == 0) {
                mobjDelete((const char *)(mp + 8));
            }
            break;
    }
    return 0;
}

s32 mobj_zyo(u8 * mp) {
    u8 * mario = (u8 *)marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            {
                u16 mot = *(u16 *)(mario + 0x2c);
                if (mot == 0x45) {
                    *(u32 *)(mp + 0) &= ~8U;
                    break;
                }
                if (mot == 0x2a) {
                    *(u32 *)(mp + 0) &= ~8U;
                    break;
                }
                if (mot == 0x1b || mot == 0x1c) {
                    *(u32 *)(mp + 0) &= ~8U;
                    break;
                }
            }
            if (spmarioGetSystemLevel() != 0) {
                *(u32 *)(mp + 0) &= ~8U;
                break;
            }
            spmarioSystemLevel(1);
            marioKeyOff();
            spsndSetFlag(0x80);
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                break;
            }
            if (*(u32 *)(mp + 0) & 0x2000U) {
                *(u32 *)(mp + 0) &= ~0x2000U;
                *(u32 *)(mp + 0) &= ~8U;
                spsndClearFlag(0x80);
                spmarioSystemLevel(0);
                marioKeyOn();
                *(s32 *)(mp + 0x23c) = 0;
                *(s32 *)(mp + 0x24c) = 0;
            } else {
                *(s32 *)(mp + 0x23c) = 0;
                (*(s32 *)(mp + 0x24c))++;
            }
            break;
        case 2:
            if (pouchCheckHaveItem(*(s32 *)(mp + 0x210)) != 0) {
                pouchRemoveItem(*(s32 *)(mp + 0x210));
                (*(s32 *)(mp + 0x24c))++;
            } else {
                *(s32 *)(mp + 0x234) = msgWindow_Entry(msgSearch(lbl_803303e0 + 0x11c), 0, 0);
                *(s32 *)(mp + 0x24c) = 10;
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x126, mp + 0x18);
            }
            break;
        case 3:
            {
                u8 * ev = evtEntryType(lbl_8041aca8, 0, 0, 0);
                *(s32 *)(ev + 0x98) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                (*(s32 *)(mp + 0x24c))++;
            }
            break;
        case 4:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            *(f32 *)(mp + 0x228) = 0.0f;
            *(f32 *)(mp + 0x22c) = 0.5f;
            *(s32 *)(mp + 0x230) = 0;
            if (*(s32 *)(mp + 0x254) != 0) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            }
            mobjRunEvent(mp, *(void **)(mp + 0x248));
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 5:
            {
                f32 hx, hy, hz, dist, nx, ny, nz;
                dist = 1.0f + (f32)__fabs(*(f32 *)(mp + 0x228));
                if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz,
                                   *(f32 *)(mp + 0x18), 1.0f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20),
                                   0.0f, *(f32 *)(mp + 0x228), 0.0f) != NULL) {
                    *(f32 *)(mp + 0x1c) = hy;
                    *(f32 *)(mp + 0x228) *= -0.8f;
                    (*(s32 *)(mp + 0x230))++;
                } else {
                    *(f32 *)(mp + 0x1c) += *(f32 *)(mp + 0x228);
                    *(f32 *)(mp + 0x228) -= *(f32 *)(mp + 0x22c);
                }
                if (*(s32 *)(mp + 0x230) >= 4) {
                    *(s32 *)(mp + 0x230) = 20;
                    (*(s32 *)(mp + 0x24c))++;
                }
            }
            break;
        case 6:
            if (*(s32 *)(mp + 0x230) > 0) {
                (*(s32 *)(mp + 0x230))--;
                if (*(s32 *)(mp + 0x230) & 2) {
                    *(u32 *)(mp + 0) |= 0x4000U;
                } else {
                    *(u32 *)(mp + 0) &= ~0x4000U;
                }
            } else {
                *(u32 *)(mp + 0) |= 0x4000U;
                if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                    break;
                }
                spsndClearFlag(0x80);
                spmarioSystemLevel(0);
                marioKeyOn();
                mobjDelete((const char *)(mp + 8));
            }
            break;
        case 10:
            if (windowCheckID(*(s32 *)(mp + 0x234)) != 0) {
                break;
            }
            *(u32 *)(mp + 0) &= ~8U;
            spsndClearFlag(0x80);
            spmarioSystemLevel(0);
            marioKeyOn();
            *(s32 *)(mp + 0x24c) = 0;
            break;
    }
    return 0;
}

s32 func_800f7680(u8 * mp) {
    marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            if ((*(u32 *)(mp + 4) & 0x80U) && (*(u32 *)(mp + 4) & 0x40U)) {
                if (*(s32 *)(mp + 0x254) != 0) {
                    if (*(s32 *)(mp + 0x254) != -1) {
                        evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
                    }
                } else {
                    swCoinSet(*(s32 *)(mp + 0x238));
                }
                mobjDelete((const char *)(mp + 8));
                break;
            }
            if (*(u32 *)(mp + 0x250) == 0x40000000U || (*(u32 *)(mp + 4) & 0x40U)) {
                func_801bf6a4(*(void **)(mp + 0x5c), *(void **)(mp + 0xe4));
                func_8007cfc0(mp);
                *(u32 *)(mp + 0x230) = *(u32 *)(mp + 0) & 0x8000U;
                *(u32 *)(mp + 0) &= ~0x8000U;
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                if (!(*(u32 *)(mp + 4) & 0x40U)) {
                    ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1cb, mp + 0x18);
                }
                *(u32 *)(mp + 4) &= ~0x40U;
                *(s32 *)(mp + 0x24c) = 5;
            } else {
                mobjRunEvent(mp, *(void **)(mp + 0x244));
                if (*(s32 *)(mp + 0x254) != 0) {
                    if (*(s32 *)(mp + 0x254) != -1) {
                        evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
                    }
                } else {
                    swCoinSet(*(s32 *)(mp + 0x238));
                }
                *(s32 *)(mp + 0x24c) = 10;
            }
            break;
        case 5:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            *(u32 *)(mp + 0) |= *(u32 *)(mp + 0x230);
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            break;
        case 10:
            if (pouchCheckPixlSelected(0xe5) != 0) {
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x22e, mp + 0x18);
            } else {
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1b5, mp + 0x18);
            }
            if (*(u32 *)(mp + 4) & 0x1000U) {
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x247, mp + 0x18);
            }
            if (*(u8 **)(mp + 0x5c) != NULL) {
                **(u16 **)(mp + 0x5c) |= 1;
            }
            if (*(u8 **)(mp + 0xe4) != NULL) {
                **(u16 **)(mp + 0xe4) |= 1;
            }
            {
                f32 w = *(f32 *)(mp + 0x1fc);
                s32 n = ((s32)(w / 25.0f) + 1) >> 1;
                f32 halfW = w / 2.0f;
                f32 x = *(f32 *)(mp + 0x18);
                f32 y = 12.5f + *(f32 *)(mp + 0x1c);
                f32 z0 = (*(f32 *)(mp + 0x20) + halfW) - 12.5f;
                f32 step = w / (f32)n;
                s32 i;
                if (*(u32 *)(mp + 4) & 0x100U) {
                    for (i = 0; i < n; i++) {
                        func_800caf74(9, x, y, z0 - step * (f32)i);
                    }
                } else if (strcmp((const char *)(animPoseGetAnimBaseDataPtr(*(s32 *)(mp + 0x48)) + 4), lbl_803303e0 + 0x260) == 0) {
                    for (i = 0; i < n; i++) {
                        func_800caf74(14, x, y, z0 - step * (f32)i);
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        func_800caf74(8, x, y, z0 - step * (f32)i);
                    }
                }
            }
            func_801bf6a4(*(void **)(mp + 0x5c), *(void **)(mp + 0xe4));
            func_8007cfc0(mp);
            *(s32 *)(mp + 0x24c) = 99;
            break;
        case 99:
            mobjDelete((const char *)(mp + 8));
            func_8002dfc4();
            break;
    }
    return 0;
}

s32 mobj_thako(u8 * mp) {
    u8 * base = (u8 *)lbl_8041ac40;
    u8 * mario = (u8 *)marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            marioKeyOff();
            npcFreezeAll();
            func_80077c48();
            {
                u8 * ev = (u8 *)evtEntry(base + 0x178, 0, 0);
                *(s32 *)(mp + 0x23c) = *(s32 *)(ev + 0x158);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (evtCheckID(*(s32 *)(mp + 0x23c)) != 0) {
                break;
            }
            marioKeyOn();
            *(s32 *)(mp + 0x23c) = 0;
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 2:
            if (*(s32 *)(mp + 0x23c) != 0) {
                if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                    break;
                }
                if (*(u32 *)(mp + 0) & 0x2000U) {
                    *(u32 *)(mp + 0) &= ~0x2000U;
                    *(u32 *)(mp + 0) &= ~8U;
                    marioKeyOn();
                    func_801d2384();
                    func_80077c90();
                    *(s32 *)(mp + 0x23c) = 0;
                    *(s32 *)(mp + 0x24c) = 0;
                    break;
                }
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 3:
            if (strcmp(mobjGetModelName(mp), lbl_803303e0 + 0x145) != 0) {
                if (camCheck3d(*(s32 *)((u8 *)marioGetPtr() + 0x120)) != 0) {
                    func_80058404(*(s32 *)((u8 *)marioGetPtr() + 0x120), 1);
                    spsndSFXOn(lbl_803303e0 + 0x150);
                }
            }
            if (strcmp(mobjGetModelName(mp), lbl_803303e0 + 0x145) == 0) {
                if (*(u32 *)(mario + 4) & 0x100U) {
                    u8 * ev = evtEntryType(base + 0x118, 0, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                } else {
                    u8 * ev = evtEntryType(base + 0xf8, 0, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                }
            } else {
                if (*(u32 *)(mario + 4) & 0x100U) {
                    u8 * ev = evtEntryType(base + 0x158, 0, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                } else {
                    u8 * ev = evtEntryType(base + 0x138, 0, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                }
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            if (*(s32 *)(mp + 0x230) == 0) {
                *(s32 *)(mp + 0x23c) = 0;
                mobjRunEvent(mp, *(void **)(mp + 0x248));
            } else {
                u8 * ev;
                *(s32 *)(mp + 0x23c) = 0;
                ev = (u8 *)mobjRunEvent(mp, base + 0x18c);
                *(s32 *)(ev + 0x98) = *(s32 *)(mp + 0x230);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 4:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            if (*(s32 *)(mp + 0x23c) != 0) {
                if (evtCheckID(*(s32 *)(mp + 0x23c)) == 1) {
                    break;
                }
            }
            marioKeyOn();
            func_801d2384();
            func_80077c90();
            *(s32 *)(mp + 0x23c) = 0;
            *(s32 *)(mp + 0x24c) = 99;
        case 99:
            mobjHitEntry(mp, 7);
            *(f32 *)(mp + 0x1f8) *= 1.4f;
            mobjCalcMtx2(mp);
            evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            *(volatile u32 *)(mp + 0) |= 8U;
            {
                u8 *p5c = *(u8 * volatile *)(mp + 0x5c);
                if (p5c != NULL) {
                    *(u32 *)(p5c + 4) &= ~0x80000000U;
                }
            }
            if (*(u8 **)(mp + 0xe4) != NULL) {
                *(u32 *)(*(u8 **)(mp + 0xe4) + 4) &= ~0x80000000U;
            }
            if (*(u8 **)(mp + 0x16c) != NULL) {
                *(u32 *)(*(u8 **)(mp + 0x16c) + 4) &= ~0x80000000U;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
            (*(s32 *)(mp + 0x24c))++;
            break;
    }
    return 0;
}


extern void marioDropCatch(void);
extern void func_800b7678(s32 type, f32 x, f32 y, f32 z);
extern void marioCtrlOff(void);
extern void marioCtrlOn(void);
extern f32 func_801318f8(void);
extern void marioSetGravity(s32 g);
extern void func_80133dbc(void);
extern s32 mobj_blk_decideItem(u8 * mp);
extern void * itemEntry(const char * name, s32 item, s32 mode, f32 x, f32 y, f32 z, s32 a, s32 b);
extern void pouchAddCoin(s32 n);
extern f64 cos(f64 x);
extern f64 sin(f64 x);
extern u8 lbl_8041b050[];
extern u8 lbl_8041b0ac[];

s32 func_800f8408(u8 * mp) {
    u8 * mario = (u8 *)marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            if (*(u16 *)(mario + 0x2c) == 0xe) {
                *(u32 *)(mp + 0) &= ~8U;
                break;
            }
            marioDropCatch();
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x2ce, mp + 0x18);
            {
                struct Pos3 { f32 x, y, z; };
                struct Pos3 pos = *(struct Pos3 *)(mp + 0x18);
                pos.y += 15.0f;
                func_800b7678(11, pos.x, pos.y, pos.z);
            }
            mobjRunEvent(mp, *(void **)(mp + 0x244));
            if (*(s32 *)(mp + 0x254) != 0 && *(s32 *)(mp + 0x254) != -1) {
                evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
            }
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x2e6, mp + 0x18);
            marioKeyOff();
            {
                const char * mapName = (const char *)(gp + 0x44);
                if (strcmp(mapName, lbl_803303e0 + 0x2fe) == 0 ||
                    strcmp(mapName, lbl_803303e0 + 0x305) == 0 ||
                    strcmp(mapName, lbl_803303e0 + 0x30c) == 0) {
                    animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                    *(s32 *)(mp + 0x24c) = 10;
                } else {
                    switch (marioGetGravity()) {
                        case 0:
                            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                            break;
                        case 2:
                            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
                            break;
                        case 1:
                            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x22a, 1);
                            break;
                        case 3:
                            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x2c2, 1);
                            break;
                    }
                    *(s32 *)(mp + 0x24c) = 20;
                }
            }
            *(s32 *)(mp + 0x230) = 0;
            break;
        case 10:
            if (++(*(s32 *)(mp + 0x230)) > 10) {
                *(s32 *)(mp + 0x230) = 0;
                marioCtrlOff();
                *(u32 *)camGetPtr(11) |= 0x4000U;
                (*(s32 *)(mp + 0x24c))++;
            }
            break;
        case 11:
            if (marioGetGravity() == 0) {
                *(f32 *)(mario + 0xa8) = func_801318f8() / 2.0f;
            } else {
                *(f32 *)(mario + 0xa8) = -func_801318f8() / 2.0f;
            }
            *(f32 *)(mario + 0xb0) = (f32)intplGetValue(11, 0.0f, 180.0f, (*(s32 *)(mp + 0x230))++, 60);
            if (*(s32 *)(mp + 0x230) > 60) {
                *(f32 *)(mario + 0xa8) = 0.0f;
                *(f32 *)(mario + 0xb0) = 0.0f;
                if (marioGetGravity() == 0) {
                    marioSetGravity(1);
                    *(f32 *)(mario + 0x60) += func_801318f8();
                } else {
                    marioSetGravity(0);
                    *(f32 *)(mario + 0x60) -= func_801318f8();
                }
                marioCtrlOn();
                marioKeyOn();
                func_80133dbc();
                *(u32 *)camGetPtr(11) &= ~0x4000U;
                *(s32 *)(mp + 0x24c) = 30;
            }
            break;
        case 20:
            if (++(*(s32 *)(mp + 0x230)) > 10) {
                *(s32 *)(mp + 0x230) = 0;
                marioCtrlOff();
                *(u32 *)camGetPtr(11) |= 0x4000U;
                (*(s32 *)(mp + 0x24c))++;
            }
            break;
        case 21:
            switch (marioGetGravity()) {
                case 0:
                    *(f32 *)(mario + 0xa8) = func_801318f8() / 2.0f;
                    break;
                case 2:
                    *(f32 *)(mario + 0xa4) = func_801318f8() / 2.0f;
                    break;
                case 1:
                    *(f32 *)(mario + 0xa8) = -func_801318f8() / 2.0f;
                    break;
                case 3:
                    *(f32 *)(mario + 0xa4) = -func_801318f8() / 2.0f;
                    break;
            }
            if (*(f32 *)(mario + 0x180) < 90.0) {
                *(f32 *)(mario + 0xb8) = (f32)intplGetValue(11, 0.0f, -90.0f, (*(s32 *)(mp + 0x230))++, 30);
            } else {
                *(f32 *)(mario + 0xb8) = (f32)intplGetValue(11, 0.0f, 90.0f, (*(s32 *)(mp + 0x230))++, 30);
            }
            if (*(s32 *)(mp + 0x230) > 30) {
                *(f32 *)(mario + 0xa4) = 0.0f;
                *(f32 *)(mario + 0xa8) = 0.0f;
                *(f32 *)(mario + 0xb8) = 0.0f;
                switch (marioGetGravity()) {
                    case 0:
                        *(f32 *)(mario + 0x180) = 180.0f - *(f32 *)(mario + 0x180);
                        *(f32 *)(mario + 0x184) = *(f32 *)(mario + 0x180);
                        *(f32 *)(mario + 0x5c) -= func_801318f8() / 2.0f;
                        *(f32 *)(mario + 0x60) += func_801318f8() / 2.0f;
                        marioSetGravity(2);
                        break;
                    case 2:
                        *(f32 *)(mario + 0x5c) += func_801318f8() / 2.0f;
                        *(f32 *)(mario + 0x60) += func_801318f8() / 2.0f;
                        marioSetGravity(1);
                        break;
                    case 1:
                        *(f32 *)(mario + 0x180) = 180.0f - *(f32 *)(mario + 0x180);
                        *(f32 *)(mario + 0x184) = *(f32 *)(mario + 0x180);
                        *(f32 *)(mario + 0x5c) += func_801318f8() / 2.0f;
                        *(f32 *)(mario + 0x60) -= func_801318f8() / 2.0f;
                        marioSetGravity(3);
                        break;
                    case 3:
                        *(f32 *)(mario + 0x5c) -= func_801318f8() / 2.0f;
                        *(f32 *)(mario + 0x60) -= func_801318f8() / 2.0f;
                        marioSetGravity(0);
                        break;
                }
                marioCtrlOn();
                marioKeyOn();
                func_80133dbc();
                *(u32 *)camGetPtr(11) &= ~0x4000U;
                *(s32 *)(mp + 0x24c) = 30;
            }
            break;
        case 30:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x73, 1);
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 0;
            break;
    }
    return 0;
}

s32 mobj_blk(u8 * mp) {
    u8 * mario = (u8 *)marioGetPtr();
    switch (*(s32 *)(mp + 0x24c)) {
        case 0:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            *(u32 *)(mp + 0) &= ~0x100U;
            if ((*(u32 *)(mario + 0) & 0x40000000U) || (*(u32 *)(mp + 4) & 0x8000U)) {
                f32 w = *(f32 *)(mp + 0x1fc);
                s32 n = ((s32)(w / 25.0f) + 1) >> 1;
                f32 x = *(f32 *)(mp + 0x18);
                f32 y = 12.5f + *(f32 *)(mp + 0x1c);
                f32 half = w / 2.0f;
                f32 z0 = (*(f32 *)(mp + 0x20) + half) - 12.5f;
                f32 step = w / (f32)n;
                s32 i;
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1b5, mp + 0x18);
                if (*(u32 *)(mp + 4) & 0x100U) {
                    for (i = 0; i < n; i++) {
                        func_800caf74(9, x, y, z0 - step * (f32)i);
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        func_800caf74(8, x, y, z0 - step * (f32)i);
                    }
                }
                if (*(s32 *)(mp + 0x254) != 0) {
                    if (*(s32 *)(mp + 0x254) != -1) {
                        evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
                    }
                } else {
                    swCoinSet(*(s32 *)(mp + 0x238));
                }
                mobjDelete((const char *)(mp + 8));
                break;
            }
            if (*(u32 *)(mp + 4) & 0x40U) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
                if (*(s32 *)(mp + 0x254) != 0) {
                    if (*(s32 *)(mp + 0x254) != -1) {
                        evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
                    }
                } else {
                    swCoinSet(*(s32 *)(mp + 0x238));
                }
                *(u32 *)(mp + 0) &= ~8U;
                *(u32 *)(mp + 4) &= ~0x40U;
                *(s32 *)(mp + 0x24c) = 90;
                break;
            }
            ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1cb, mp + 0x18);
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x19, 1);
            {
                s32 item = mobj_blk_decideItem(mp);
                if (item == 0x224) {
                    u8 * ev = (u8 *)evtEntry(lbl_8041b050, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(mp + 8);
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa4) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                    *(void **)(mp + 0x218) = NULL;
                } else if (item == 0x225) {
                    u8 * ev = (u8 *)evtEntry(lbl_8041b0ac, 0, 0);
                    *(s32 *)(ev + 0x98) = (s32)(mp + 8);
                    *(s32 *)(ev + 0x9c) = (s32)(1024.0f * *(f32 *)(mp + 0x18)) - 240000000;
                    *(s32 *)(ev + 0xa0) = (s32)(1024.0f * *(f32 *)(mp + 0x1c)) - 240000000;
                    *(s32 *)(ev + 0xa4) = (s32)(1024.0f * *(f32 *)(mp + 0x20)) - 240000000;
                    *(void **)(mp + 0x218) = NULL;
                } else if (item == 1) {
                    if (marioGetGravity() == 1) {
                        *(void **)(mp + 0x218) = itemEntry(NULL, 1, 4, *(f32 *)(mp + 0x18), *(f32 *)(mp + 0x1c) - 25.0f, *(f32 *)(mp + 0x20), 0, 0);
                    } else {
                        *(void **)(mp + 0x218) = itemEntry(NULL, 1, 4, *(f32 *)(mp + 0x18), 25.0f + *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20), 0, 0);
                    }
                    ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1e2, mp + 0x18);
                    pouchAddCoin(1);
                } else if (item != 0) {
                    f32 rad = 0.01745329238474369f * *(f32 *)(camGetPtr(5) + 0x180);
                    s32 mode;
                    s32 flag;
                    if (item != 0x227) {
                        flag = 0;
                    } else {
                        item = 6;
                        flag = 1;
                    }
                    switch (item) {
                        case 3:
                        case 4:
                        case 6:
                        case 7:
                        case 8:
                        case 10:
                            mode = 5;
                            break;
                        default:
                            mode = 7;
                            break;
                    }
                    if (*(u32 *)(mp + 4) & 0x10U) {
                        char buf[64];
                        f32 c, s;
                        sprintf(buf, lbl_803303e0 + 0x1f5, mp + 8);
                        c = (f32)cos(rad);
                        s = (f32)sin(rad);
                        *(void **)(mp + 0x218) = itemEntry(buf, item, mode, *(f32 *)(mp + 0x18) + s, *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20) - c, *(s32 *)(mp + 0x21c), 0);
                    } else {
                        f32 c = (f32)cos(rad);
                        f32 s = (f32)sin(rad);
                        *(void **)(mp + 0x218) = itemEntry(NULL, item, mode, *(f32 *)(mp + 0x18) + s, *(f32 *)(mp + 0x1c), *(f32 *)(mp + 0x20) - c, *(s32 *)(mp + 0x21c), 0);
                    }
                    if (flag != 0) {
                        **(u32 **)(mp + 0x218) |= 0x8000U;
                    }
                }
            }
            if (*(u32 **)(mp + 0x218) != NULL) {
                u32 * it = *(u32 **)(mp + 0x218);
                switch (marioGetGravity()) {
                    case 0:
                        *it |= 0x10000000U;
                        break;
                    case 2:
                        *it |= 0x40000000U;
                        break;
                    case 1:
                        *it |= 0x20000000U;
                        break;
                    case 3:
                        *it |= 0x80000000U;
                        break;
                }
            }
            func_801bf6a4(*(void **)(mp + 0x5c), *(void **)(mp + 0xe4));
            func_8007cfc0(mp);
            if (*(void **)(mp + 0x244) != NULL) {
                mobjRunEvent(mp, *(void **)(mp + 0x244));
            }
            if (*(s32 *)(mp + 0x254) != 0) {
                if (*(s32 *)(mp + 0x254) != -1) {
                    evtSetValue(NULL, *(s32 *)(mp + 0x254), 1);
                }
            } else {
                swCoinSet(*(s32 *)(mp + 0x238));
            }
            if (*(s32 *)(mp + 0x210) == 9) {
                animGroupBaseAsync(lbl_803303e0 + 0x1fa, 2, 0);
                animGroupBaseAsync(lbl_803303e0 + 0x206, 2, 0);
                animGroupBaseAsync(lbl_803303e0 + 0x212, 2, 0);
                animGroupBaseAsync(lbl_803303e0 + 0x21e, 2, 0);
            }
            (*(s32 *)(mp + 0x24c))++;
            break;
        case 1:
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 90;
            break;
        case 90:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                break;
            }
            if ((*(u32 *)(mario + 0) & 0x40000000U) || (*(u32 *)(mp + 4) & 0x8000U)) {
                f32 w = *(f32 *)(mp + 0x1fc);
                s32 n = ((s32)(w / 25.0f) + 1) >> 1;
                f32 x = *(f32 *)(mp + 0x18);
                f32 y = 12.5f + *(f32 *)(mp + 0x1c);
                f32 half = w / 2.0f;
                f32 z0 = (*(f32 *)(mp + 0x20) + half) - 12.5f;
                f32 step = w / (f32)n;
                s32 i;
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1b5, mp + 0x18);
                if (*(u32 *)(mp + 4) & 0x100U) {
                    for (i = 0; i < n; i++) {
                        func_800caf74(9, x, y, z0 - step * (f32)i);
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        func_800caf74(8, x, y, z0 - step * (f32)i);
                    }
                }
                mobjDelete((const char *)(mp + 8));
                break;
            }
            if (*(u32 *)(mp + 4) & 0x40U) {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
                *(u32 *)(mp + 4) &= ~0x40U;
                (*(s32 *)(mp + 0x24c))++;
            } else {
                animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0x77, 1);
                ((s32 (*)(const char *, void *))spsndSFXOn_3D)(lbl_803303e0 + 0x1cb, mp + 0x18);
                func_801bf6a4(*(void **)(mp + 0x5c), *(void **)(mp + 0xe4));
                func_8007cfc0(mp);
                (*(s32 *)(mp + 0x24c))++;
            }
            break;
        case 91:
            if (!(*(u32 *)(mp + 0) & 8U)) {
                *(s32 *)(mp + 0x24c) = 90;
                break;
            }
            if (animPoseGetLoopTimes(*(s32 *)(mp + 0x48)) < 1.0f) {
                break;
            }
            animPoseSetAnim(*(s32 *)(mp + 0x48), lbl_803303e0 + 0xd6, 1);
            *(u32 *)(mp + 0) &= ~8U;
            *(s32 *)(mp + 0x24c) = 90;
            break;
    }
    return 0;
}

}
