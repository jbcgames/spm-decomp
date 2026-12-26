#include <common.h>
#define PSVECScale _orig_PSVECScale
#define PSVECAdd _orig_PSVECAdd
#include <wii/mtx.h>
#undef PSVECScale
#undef PSVECAdd
#ifdef __cplusplus
extern "C" {
s32 func_800265f8(s32 id, char *buf);
#endif
void PSVECScale(const Vec3 * src, Vec3 * dst, f32 scale);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
extern "C" { extern const char lbl_80322ac8[]; }



#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern void __memFree(s32 heap, void * ptr);
extern char * strstr(const char * haystack, const char * needle);
extern s32 evtGetValue(void * evt, s32 var);
extern f32 evtGetFloat(void * evt, s32 var);
extern s32 evtSetValue(void * evt, s32 var, s32 val);
extern void * marioGetPtr(void);
extern void * camGetPtr(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void dispSetScissor(s32 camId, s32 x, s32 y, s32 w, s32 h);
extern void * npcIdToPtr(s32 id);
extern void * effNameToPtr(const char * name);
extern void effSetName(void * eff, const char * name);
extern void * guideGetWork(void);
extern void * fairyIdToPtr(s32 id);
extern void func_8002d8a8(const char * name);
extern void func_8002d914(const char * name);
extern void func_800353c4(const char * name);
extern void func_8004f5c8(const char * name);
extern void func_8004f5f0(const char * name);
extern void func_80057e4c(s32 camId, s32 a1, s32 a2);
extern s32 func_80057ec4(s32 camId);
extern void func_80063374(const char * name);
extern void func_8006339c(const char * name);
extern void func_800698ac(const char * name);
extern void func_80074f80(const char * name);
extern void func_80074fe8(const char * name);
extern void func_8008f2a4(const char * name);
extern void func_8008f324(const char * name);
extern void func_800a7e94(void * eff, s32 val);
extern void * func_800a82c0(s32 id);
extern void func_800a83a0(void * ptr);
extern void func_800a83b0(void * ptr, s32 val);
extern void func_800aa49c(s32 id, f32 x, f32 y, f32 z);
extern void * func_800adc1c(s32 id, f32 x, f32 y, f32 z);
extern void func_800add38(void * ptr);
extern void func_800add44(void * ptr, s32 val);
extern void * func_800ae004(s32 id, f32 x, f32 y, f32 z);
extern void func_800ae120(void * ptr);
extern void func_800ae12c(void * ptr, s32 val);
extern void * func_800b3014(s32 id);
extern void func_800b31a0(void * ptr);
extern void func_800b31b8(void * ptr, s32 val);
extern void * func_800c015c(s32 id);
extern void func_800c02e8(void * ptr);
extern void func_800c02f4(void * ptr, s32 x, s32 y, s32 w, s32 h);
extern void func_80154f3c(s32 a0, s32 a1);
extern void func_801561d4(s32 a0, s32 a1);
extern void func_80157708(s32 val);
extern void func_801589f0(s32 val);
extern void func_801c37e4(const char * name);
extern void func_801c3848(const char * name);
extern void * func_8024de6c(s32 id, f32 x, f32 y, f32 z);
extern void func_8024df78(void * ptr);
extern void func_8024df84(void * ptr, s32 val);
extern void func_8024df90(void * ptr);

typedef struct EvtEntryMin {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 * pCurData;
} EvtEntryMin;

typedef struct ItemEventDataEntry {
    s32 itemId;
    void * useEvt;
    const char * useMsg;
} ItemEventDataEntry;

typedef struct ItemEventNpcRef {
    s32 npcId;
    u8 unk_04[0x08];
} ItemEventNpcRef;

typedef struct ItemEventScissor {
    u8 unk_00[0x78];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} ItemEventScissor;

typedef struct ItemEventWork {
    /* 0x00 */ ItemEventNpcRef * npcRefs;
    /* 0x04 */ u8 unk_04[0x04];
    /* 0x08 */ ItemEventScissor * scissor;
    /* 0x0c */ void * unk_0c;
    /* 0x10 */ Vec3 sfxPos;
    /* 0x1c */ u8 unk_1c;
} ItemEventWork;

typedef struct ItemDataEntryMin {
    u8 unk_00[0x1c];
    u16 hpGain;
    u8 unk_1e[0x0e];
} ItemDataEntryMin;

extern ItemEventWork * lbl_805adf00;
extern ItemEventDataEntry itemEventDataTable[0x21];
extern u8 lbl_803ff190[];
extern ItemDataEntryMin itemDataTable[];
extern u8 * gp;

/* Forward prototypes */
void * getItemUseEvt(s32 itemId);
const char * getItemUseMsg(s32 itemId);
s32 evt_item_event_free_work(EvtEntryMin * evt, s32 isFirstCall);
void itemEventDataExit(void);
s32 func_80025b70(EvtEntryMin * evt, s32 isFirstCall);
s32 evt_item_event_apply_statuses(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80025c50(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800264d4(EvtEntryMin * evt, s32 isFirstCall);
s32 func_8002650c(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80026550(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80026584(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80027410(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80027484(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800274b4(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80027cd4(EvtEntryMin * evt, s32 isFirstCall);
void func_80027d38(const char * name, s32 enable);
void func_80027ed8(const char * name, s32 enable);
s32 func_800283bc(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80028418(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80028460(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800284d8(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80028550(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800285bc(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800286a0(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80028724(EvtEntryMin * evt, s32 isFirstCall);
s32 func_8002912c(EvtEntryMin * evt, s32 isFirstCall);
s32 evt_item_event_get_item_hp_gain(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800292f8(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80029374(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800293a8(EvtEntryMin * evt, s32 isFirstCall);

void * getItemUseEvt(s32 itemId) {
    u32 i;
    for (i = 0; i < 0x21; i++) {
        if (itemId == itemEventDataTable[i].itemId) {
            break;
        }
    }
    if (i >= 0x21) {
        return lbl_803ff190;
    }
    return itemEventDataTable[i].useEvt;
}

const char * getItemUseMsg(s32 itemId) {
    u32 i;
    for (i = 0; i < 0x21; i++) {
        if (itemId == itemEventDataTable[i].itemId) {
            break;
        }
    }
    if (i >= 0x21) {
        return NULL;
    }
    return itemEventDataTable[i].useMsg;
}

s32 evt_item_event_free_work(EvtEntryMin * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    __memFree(1, lbl_805adf00->npcRefs);
    lbl_805adf00->npcRefs = NULL;
    return 2;
}

void itemEventDataExit(void) {
    lbl_805adf00->npcRefs = NULL;
}

s32 func_80025b70(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    s32 idx;
    u8 * npc;
    (void)isFirstCall;
    idx = evtGetValue(evt, args[0]);
    npc = (u8 *)npcIdToPtr(lbl_805adf00->npcRefs[idx].npcId);
    if (npc != NULL) {
        evtSetValue(evt, args[1], (s32)(npc + 0x24));
    } else {
        evtSetValue(evt, args[1], 0);
    }
    return 2;
}

s32 evt_item_event_apply_statuses(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    s32 a0;
    s32 a1;
    (void)isFirstCall;
    a0 = evtGetValue(evt, args[0]);
    a1 = evtGetValue(evt, args[1]);
    func_80154f3c(a0, a1);
    return 2;
}

s32 func_80025c50(EvtEntryMin * evt, s32 isFirstCall) {
    s32 val;
    (void)isFirstCall;
    val = evtGetValue(evt, evt->pCurData[0]);
    func_801561d4(val, 8);
    return 2;
}

s32 func_800264d4(EvtEntryMin * evt, s32 isFirstCall) {
    const char * name;
    (void)isFirstCall;
    name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    spsndSFXOn_3D(name, &lbl_805adf00->sfxPos);
    return 2;
}

s32 func_8002650c(EvtEntryMin * evt, s32 isFirstCall) {
    const char * name;
    (void)isFirstCall;
    name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    func_800698ac(name);
    func_800353c4(name);
    return 2;
}

s32 func_80026550(EvtEntryMin * evt, s32 isFirstCall) {
    u8 * mp;
    (void)evt;
    (void)isFirstCall;
    mp = (u8 *)marioGetPtr();
    lbl_805adf00->unk_1c = (u8)(*(u32 *)(mp + 8) >> 31);
    return 2;
}

s32 func_80026584(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    u32 f4;
    (void)isFirstCall;
    f4 = *(u32 *)((u8 *)marioGetPtr() + 4);
    if ((f4 & 0x100) || (f4 & 0x400000)) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }
    return 2;
}

s32 func_80027410(EvtEntryMin * evt, s32 isFirstCall) {
    u8 * mp;
    (void)evt;
    mp = (u8 *)marioGetPtr();
    camGetPtr(*(s32 *)(mp + 0x120));
    if (isFirstCall != 0) {
        func_80057e4c(*(s32 *)(mp + 0x120), 0x12c, 0xb);
    }
    if (func_80057ec4(*(s32 *)(mp + 0x120))) {
        return 0;
    }
    return 2;
}

s32 func_80027484(EvtEntryMin * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    animPoseSetFlagF0On(*(s32 *)((u8 *)marioGetPtr() + 0x24c), 0x40000000);
    return 2;
}

s32 func_800274b4(EvtEntryMin * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    animPoseSetFlagF0Off(*(s32 *)((u8 *)marioGetPtr() + 0x24c), 0x40000000);
    return 2;
}

s32 func_80027cd4(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name;
    s32 val;
    (void)isFirstCall;
    name = (const char *)evtGetValue(evt, args[0]);
    val = evtGetValue(evt, args[1]);
    func_800a7e94(effNameToPtr(name), val);
    return 2;
}

void func_80027d38(const char * name, s32 enable) {
    if (enable != 0) {
        func_8004f5c8(name);
        func_8008f2a4(name);
        func_8002d8a8(name);
        func_801c37e4(name);
        func_80063374(name);
    } else {
        func_8004f5f0(name);
        func_8008f324(name);
        func_8002d914(name);
        func_801c3848(name);
        func_8006339c(name);
    }
}

void func_80027ed8(const char * name, s32 enable) {
    if (enable != 0) {
        func_8004f5c8(name);
        func_8008f2a4(name);
        func_8002d8a8(name);
        func_80074f80(name);
        func_80063374(name);
    } else {
        func_8004f5f0(name);
        func_8008f324(name);
        func_8002d914(name);
        func_80074fe8(name);
        func_8006339c(name);
    }
}

s32 func_800283bc(EvtEntryMin * evt, s32 isFirstCall) {
    const char * name;
    void * eff;
    (void)isFirstCall;
    name = (const char *)evtGetValue(evt, evt->pCurData[0]);
    eff = func_800b3014(3);
    func_800b31a0(eff);
    effSetName(eff, name);
    return 2;
}

s32 func_80028418(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    if (evtGetValue(evt, evt->pCurData[0]) != 0) {
        func_801589f0(1);
    } else {
        func_801589f0(0);
    }
    return 2;
}

s32 func_80028460(EvtEntryMin * evt, s32 isFirstCall) {
    ItemEventScissor * sc = lbl_805adf00->scissor;
    void * eff;
    (void)evt;
    (void)isFirstCall;
    eff = func_800adc1c(0, 0.0f, 0.0f, 0.0f);
    func_800add38(eff);
    func_800add44(eff, 0);
    dispSetScissor(0, sc->x, sc->y, sc->w, sc->h);
    return 2;
}

s32 func_800284d8(EvtEntryMin * evt, s32 isFirstCall) {
    ItemEventScissor * sc = lbl_805adf00->scissor;
    void * eff;
    (void)evt;
    (void)isFirstCall;
    eff = func_800ae004(0, 0.0f, 0.0f, 0.0f);
    func_800ae120(eff);
    func_800ae12c(eff, 0);
    dispSetScissor(0, sc->x, sc->y, sc->w, sc->h);
    return 2;
}

s32 func_80028550(EvtEntryMin * evt, s32 isFirstCall) {
    ItemEventScissor * sc = lbl_805adf00->scissor;
    void * eff;
    (void)evt;
    (void)isFirstCall;
    eff = func_800a82c0(2);
    func_800a83a0(eff);
    func_800a83b0(eff, 0);
    dispSetScissor(0, sc->x, sc->y, sc->w, sc->h);
    return 2;
}

s32 func_800285bc(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    if (evtGetValue(evt, evt->pCurData[0]) != 0) {
        func_80157708(1);
    } else {
        func_80157708(0);
    }
    return 2;
}

s32 func_800286a0(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    f32 x, y, z;
    (void)isFirstCall;
    x = evtGetFloat(evt, args[0]);
    y = evtGetFloat(evt, args[1]);
    z = evtGetFloat(evt, args[2]);
    func_800aa49c(0, x, y, z);
    return 2;
}

s32 func_80028724(EvtEntryMin * evt, s32 isFirstCall) {
    ItemEventScissor * sc;
    (void)evt;
    (void)isFirstCall;
    func_800b31b8(func_800b3014(0), 0);
    sc = lbl_805adf00->scissor;
    dispSetScissor(0, sc->x, sc->y, sc->w, sc->h);
    return 2;
}

s32 func_8002912c(EvtEntryMin * evt, s32 isFirstCall) {
    ItemEventScissor * sc;
    (void)isFirstCall;
    lbl_805adf00->unk_0c = func_800c015c(evtGetValue(evt, evt->pCurData[0]));
    func_800c02e8(lbl_805adf00->unk_0c);
    sc = lbl_805adf00->scissor;
    func_800c02f4(lbl_805adf00->unk_0c, sc->x, sc->y, sc->w, sc->h);
    return 2;
}

s32 evt_item_event_get_item_hp_gain(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    s32 id;
    (void)isFirstCall;
    id = evtGetValue(evt, args[0]);
    evtSetValue(evt, args[1], itemDataTable[id].hpGain);
    return 2;
}

s32 func_800292f8(EvtEntryMin * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * sub;
    (void)isFirstCall;
    sub = (const char *)evtGetValue(evt, args[0]);
    if (strstr((const char *)(gp + 0x44), sub) != NULL) {
        evtSetValue(evt, args[1], 1);
    } else {
        evtSetValue(evt, args[1], 0);
    }
    return 2;
}

s32 func_80029374(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    func_800b31a0(func_800b3014(evtGetValue(evt, evt->pCurData[0])));
    return 2;
}

s32 func_800293a8(EvtEntryMin * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_8024df78(func_8024de6c(0, 0.0f, 0.0f, 0.0f));
    if (!(*(u16 *)guideGetWork() & 0x80)) {
        func_8024df90(func_8024de6c(0, 0.0f, 0.0f, 0.0f));
    }
    if (fairyIdToPtr(0) != NULL) {
        func_8024df84(func_8024de6c(0, 0.0f, 0.0f, 0.0f), 0);
    }
    return 2;
}


extern s32 evtSetFloat(void * evt, s32 var, f32 val);
extern f32 func_801318f8(void);
extern void * func_800a7d64(s32 a0, f32 x, f32 y, f32 z, s32 a4);
extern void func_801c3720(const char * name, const char * a1);
extern void marioGetGravUnitDown(Vec3 * out);
extern void * func_800cd558(s32 a0, s32 a1, s32 a2, f32 x, f32 y, f32 z);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void * evtNpcNameToPtr_NoAssert(void * evt, const char * name);
extern void func_801d2554(void);
extern s32 camCheck3d(s32 id);
extern void func_801c7f68(s32 is3d, void * npc, s32 a2, s32 a3, s32 a4, s32 a5);
extern void pouchAddXp(s32 xp);
extern void func_800d17c8(s32 a0, s32 a1, s32 a2, f32 x, f32 y, f32 z);
extern void * func_800a1260(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale);
extern void func_800a13f0(void * a0, s32 a1, const char * name);
extern void func_800a1464(void * a0, s32 a1);
extern f32 func_80150688(f32 angle);
extern void sincosf(f32 angle, f32 * outSin, f32 * outCos);

s32 func_80027b74(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80027c14(EvtEntryMin * evt, s32 isFirstCall);
void func_80028f8c(const char * name, s32 flag);
s32 func_8002904c(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80025d9c(EvtEntryMin * evt, s32 isFirstCall);
void func_80027db4(s32 a0, Vec3 * outPos);
s32 func_80027f54(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800291f0(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800276e8(EvtEntryMin * evt, s32 isFirstCall);

s32 func_80027b74(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 pos;
    Vec3 offset;
    PSVECScale((Vec3 *)(mp + 0x1370), &offset, 20.0f + func_801318f8());
    PSVECAdd((Vec3 *)(mp + 0x5c), &offset, &pos);
    evtSetFloat(evt, args[0], pos.x);
    evtSetFloat(evt, args[1], pos.y);
    evtSetFloat(evt, args[2], pos.z);
    return 2;
}

s32 func_80027c14(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    s32 a4 = evtGetValue(evt, args[4]);
    void * eff = func_800a7d64(0, x, y, z, a4);
    effSetName(eff, name);
    return 2;
}

void func_80028f8c(const char * name, s32 flag) {
    if (flag != 0) {
        u8 * npc = (u8 *)npcIdToPtr(**(s32 **)lbl_805adf00);
        func_8004f5c8(name);
        func_8008f2a4(name);
        func_8002d8a8(name);
        func_801c37e4(name);
        if (npc != NULL) {
            func_801c3720((const char *)(npc + 0x24), name);
        }
        func_80074f80(name);
        func_80063374(name);
    } else {
        func_8004f5f0(name);
        func_8008f324(name);
        func_8002d914(name);
        func_801c3848(name);
        func_80074fe8(name);
        func_8006339c(name);
    }
}

s32 func_8002904c(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 pos;
    Vec3 down;
    marioGetGravUnitDown(&down);
    PSVECScale(&down, &pos, -(7.0f + func_801318f8()));
    PSVECAdd(&pos, (Vec3 *)(mp + 0x5c), &pos);
    void * eff = func_800cd558(a0, a1, 0x3c, pos.x, pos.y, pos.z);
    *(void **)((u8 *)lbl_805adf00 + 0xc) = eff;
    f32 ang = angleABf(0.0f, 0.0f, down.x, down.y);
    *(f32 *)(*(u8 **)(*(u8 **)((u8 *)lbl_805adf00 + 0xc) + 0xc) + 0x18) = ang;
    return 2;
}

s32 func_80025d9c(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    evtGetValue(evt, args[0]);
    const char * name = (const char *)evtGetValue(evt, args[1]);
    evtGetValue(evt, args[2]);
    s32 a2 = evtGetValue(evt, args[3]);
    s32 a3 = evtGetValue(evt, args[4]);
    s32 a4 = evtGetValue(evt, args[5]);
    s32 a5 = evtGetValue(evt, args[6]);
    void * npc = evtNpcNameToPtr_NoAssert(evt, name);
    if (npc == NULL) {
        return 2;
    }
    func_801d2554();
    func_801c7f68(camCheck3d(5) != 0, npc, a2, a3, a4, a5);
    return 2;
}

void func_80027db4(s32 a0, Vec3 * outPos) {
    u8 * mp = (u8 *)marioGetPtr();
    f32 s, c;
    f32 scale;
    Vec3 tmp;
    if (a0 != 0) {}
    sincosf(func_80150688(*(f32 *)(mp + 0x184)), &s, &c);
    scale = 1.0f;
    PSVECScale((Vec3 *)(mp + 0x1364), &tmp, s * scale);
    PSVECAdd((Vec3 *)(mp + 0x5c), &tmp, outPos);
    PSVECScale((Vec3 *)(mp + 0x137c), &tmp, c * scale);
    PSVECAdd(outPos, &tmp, outPos);
    if (camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
        u8 * cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
        Vec3 camVec = *(Vec3 *)(cam + 0x74);
        if (*((u8 *)lbl_805adf00 + 0x1c) != 0) {
            PSVECScale(&camVec, &camVec, -1.0f);
            PSVECAdd(outPos, &camVec, outPos);
        } else {
            PSVECAdd(outPos, &camVec, outPos);
        }
    }
}

s32 func_80027f54(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 mode = evtGetValue(evt, args[0]);
    Vec3 pos;
    f32 w, h;
    func_80027db4(mode, &pos);
    w = (mode == 0) ? 18.0f : 80.0f;
    h = (mode == 0) ? 18.0f : 60.0f;
    evtSetFloat(evt, args[1], pos.x);
    evtSetFloat(evt, args[2], pos.y);
    evtSetFloat(evt, args[3], pos.z);
    evtSetFloat(evt, args[4], w);
    evtSetFloat(evt, args[5], h);
    return 2;
}

s32 func_800291f0(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 itemId = evtGetValue(evt, args[0]);
    s32 bonus = evtGetValue(evt, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    u8 * item = (u8 *)itemDataTable + itemId * 0x2c;
    if (*(s16 *)(item + 0x1e) != 0 || bonus != 0) {
        Vec3 pos = *(Vec3 *)(mp + 0x5c);
        s32 mult = 1;
        pos.y += 5.0f + func_801318f8();
        if (*(u32 *)(mp + 0x10) & 0x00000c00U) {
            mult = 3;
        }
        if (*(s16 *)(item + 0x1e) + bonus > 0) {
            pouchAddXp(mult * (*(s16 *)(item + 0x1e) + bonus));
        }
        func_800d17c8(1, *(s16 *)(item + 0x1e) + bonus, mult, pos.x, pos.y, pos.z);
    }
    return 2;
}

s32 func_800276e8(EvtEntryMin * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 idx = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    s32 a3 = evtGetValue(evt, args[3]);
    u8 * entry = *(u8 **)(void *)lbl_805adf00 + idx * 0xc;
    u8 * npc = (u8 *)npcIdToPtr(*(s32 *)entry);
    u8 * cam = *(u8 **)(*(u8 **)(void *)lbl_805adf00 + idx * 0xc + 4);
    if (idx >= 0x20) {
        return 2;
    }
    if (npc == NULL) {
        return 2;
    }
    void * eff = func_800a1260(a1, a2, a3, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800a13f0(eff, -1, (const char *)(npc + 0x24));
    func_800a1464(eff, idx);
    dispSetScissor(idx, *(s32 *)(cam + 0x78), *(s32 *)(cam + 0x7c), *(s32 *)(cam + 0x80), *(s32 *)(cam + 0x84));
    return 2;
}


extern s32 evtSetFloat(void * evt, s32 var, f32 val);
extern f32 func_801318f8(void);
extern void * func_800a7d64(s32 a0, f32 x, f32 y, f32 z, s32 a4);
extern void func_801c3720(const char * name, const char * a1);
extern void marioGetGravUnitDown(Vec3 * out);
extern void * func_800cd558(s32 a0, s32 a1, s32 a2, f32 x, f32 y, f32 z);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void * evtNpcNameToPtr_NoAssert(void * evt, const char * name);
extern void func_801d2554(void);
extern s32 camCheck3d(s32 id);
extern void func_801c7f68(s32 is3d, void * npc, s32 a2, s32 a3, s32 a4, s32 a5);
extern void pouchAddXp(s32 xp);
extern void func_800d17c8(s32 a0, s32 a1, s32 a2, f32 x, f32 y, f32 z);
extern void * func_800a1260(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale);
extern void func_800a13f0(void * a0, s32 a1, const char * name);
extern void func_800a1464(void * a0, s32 a1);
extern f32 func_80150688(f32 angle);
extern void sincosf(f32 angle, f32 * outSin, f32 * outCos);

s32 func_80027b74(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80027c14(EvtEntryMin * evt, s32 isFirstCall);
void func_80028f8c(const char * name, s32 flag);
s32 func_8002904c(EvtEntryMin * evt, s32 isFirstCall);
s32 func_80025d9c(EvtEntryMin * evt, s32 isFirstCall);
void func_80027db4(s32 a0, Vec3 * outPos);
s32 func_80027f54(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800291f0(EvtEntryMin * evt, s32 isFirstCall);
s32 func_800276e8(EvtEntryMin * evt, s32 isFirstCall);




extern void * func_800a0d24(s32 a, s32 b, s32 c, s32 d, f32 f1, f32 f2, f32 f3, f32 f4);
extern void func_800a0e84(void * p, s32 a, void * pos);
extern void func_800a0e90(void * p, s32 idx);
extern void func_800a0e78(void * p);
extern void dispSetScissor(s32 idx, s32 x, s32 y, s32 w, s32 h);
extern void marioGetScreenPos(Vec3 * pos, f32 * sx, f32 * sy, f32 * sz);
extern void func_80153978(s8 id, s32 a, s32 * x, s32 * y, s32 * w, s32 * h, s32 b);

s32 func_800274e4(u8 * evt, s32 isFirstCall);
s32 func_800274e4(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    s32 a3 = evtGetValue(evt, args[3]);
    (void)isFirstCall;
    if (idx >= 0) {
        u8 * entry = *(u8 **)(void *)lbl_805adf00 + idx * 0xc;
        u8 * npc = (u8 *)npcIdToPtr(*(s32 *)(entry + 0));
        u8 * info = *(u8 **)(*(u8 **)(void *)lbl_805adf00 + idx * 0xc + 4);
        void * p;
        if (idx >= 0x20) {
            return 2;
        }
        if (npc == NULL) {
            return 2;
        }
        p = func_800a0d24(a1, a2, a3, 0, 0.0f, 0.0f, 0.0f, 1.0f);
        func_800a0e84(p, -1, npc + 0x24);
        func_800a0e90(p, idx);
        dispSetScissor(idx, *(s32 *)(info + 0x78), *(s32 *)(info + 0x7c), *(s32 *)(info + 0x80), *(s32 *)(info + 0x84));
    } else {
        u8 * mp = (u8 *)marioGetPtr();
        Vec3 pos;
        s32 x, y, w, h;
        f32 sx, sy, sz;
        void * p;
        pos.x = *(f32 *)(mp + 0x5c);
        pos.y = *(f32 *)(mp + 0x60);
        pos.z = *(f32 *)(mp + 0x64);
        marioGetScreenPos(&pos, &sx, &sy, &sz);
        *(s32 *)(mp + 0x128) = (s32)sx;
        *(s32 *)(mp + 0x12c) = (s32)sy;
        *(s32 *)(mp + 0x130) = (s32)sz;
        func_80153978(*(s8 *)(mp + 0x38), 1, &x, &y, &w, &h, 1);
        p = func_800a0d24(a1, a2, a3, 0, 0.0f, 0.0f, 0.0f, 1.0f);
        func_800a0e78(p);
        func_800a0e90(p, 0);
        dispSetScissor(0, x, y, w, h);
    }
    return 2;
}


extern void * func_800a0d24(s32 a, s32 b, s32 c, s32 d, f32 f1, f32 f2, f32 f3, f32 f4);
extern void func_800a0e84(void * p, s32 a, void * pos);
extern void func_800a0e90(void * p, s32 idx);
extern void func_800a0e78(void * p);
extern void dispSetScissor(s32 idx, s32 x, s32 y, s32 w, s32 h);
extern void marioGetScreenPos(Vec3 * pos, f32 * sx, f32 * sy, f32 * sz);
extern void func_80153978(s8 id, s32 a, s32 * x, s32 * y, s32 * w, s32 * h, s32 b);



extern void FontGetMessageWidthLine(const char *msg, u16 *lines);
extern u16 FontGetMessageWidth(const char *msg);
extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawMessageMtx(const f32 mtx[3][4], const char *msg);
extern void *func_800a2fe4(s32 a0, s32 a1, s32 a2, s32 a3, f32 f0, f32 f1, f32 f2, f32 f3);
extern void func_800a315c(void *eff, s32 a1, void *ptr);
extern void func_800a3168(void *eff, s32 a1);
extern void dispSetScissor(s32 a0, s32 x, s32 y, s32 w, s32 h);

void func_8002691c(u8 *win);
void func_8002691c(u8 *win) {
    char buf[0x100];
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    u16 lines;
    f32 msgW, maxW;

    func_800265f8(*(s32 *)(win + 0x5c), buf);
    FontGetMessageWidthLine(buf, &lines);
    lines++;
    msgW = (f32)FontGetMessageWidth(buf);
    maxW = *(f32 *)(win + 0xc) - 20.0f;
    if (msgW > maxW) {
        ((void (*)(f32[3][4], f32, f32, f32))PSMTXScale)(scaleMtx, maxW / msgW, 1.0f, 1.0f);
        msgW = maxW;
    } else {
        ((void (*)(f32[3][4], f32, f32, f32))PSMTXScale)(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    ((void (*)(f32[3][4], f32, f32, f32))PSMTXTrans)(transMtx,
               *(f32 *)(win + 4) + (*(f32 *)(win + 0xc) - msgW) / 2.0f,
               *(f32 *)(win + 8) - (*(f32 *)(win + 0x10) - 24.0f * (f32)lines) / 2.0f,
               0.0f);
    ((void (*)(const f32[3][4], const f32[3][4], f32[3][4]))PSMTXConcat)(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)*(s32 *)(win + 0x34));
    FontDrawMessageMtx(transMtx, buf);
}

s32 func_800277fc(u8 *evt, s32 isFirstCall);
s32 func_800277fc(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    s32 a3 = evtGetValue(evt, args[3]);
    s32 a4 = evtGetValue(evt, args[4]);
    u8 *npc = (u8 *)npcIdToPtr(*(s32 *)(*(u8 **)(void *)lbl_805adf00 + idx * 0xc));
    u8 *win = *(u8 **)(*(u8 **)(void *)lbl_805adf00 + idx * 0xc + 4);
    void *eff;
    (void)isFirstCall;

    if (!npc) {
        return 2;
    }
    eff = func_800a2fe4(a1, a3, a4, 0, 0.0f, 0.0f, 0.0f, (f32)a2);
    func_800a315c(eff, -1, npc + 0x24);
    func_800a3168(eff, 0);
    dispSetScissor(0, *(s32 *)(win + 0x78), *(s32 *)(win + 0x7c), *(s32 *)(win + 0x80), *(s32 *)(win + 0x84));
    return 2;
}


extern void func_801c4afc(void *npc, Vec3 *minV, Vec3 *maxV);
extern f32 frand(f32 max);
extern void func_800a3a60(s32 a0, f32 x, f32 y, f32 z, f32 s);
s32 func_8002792c(void *evt, s32 isFirstCall);

s32 func_8002792c(void *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    (void)isFirstCall;

    if (a2 == 0) {
        void *npc = npcIdToPtr(lbl_805adf00->npcRefs[a0].npcId);
        if (npc == 0) {
            return 2;
        }
        {
            Vec3 minV;
            Vec3 maxV;
            f32 x, y, z;
            Vec3 pos;
            func_801c4afc(npc, &minV, &maxV);
            x = minV.x + frand(maxV.x - minV.x);
            y = minV.y + frand(maxV.y - minV.y);
            z = minV.z + frand(maxV.z - minV.z);
            func_800a3a60(a1, x, y, z, 1.0f);
            pos.x = x;
            pos.y = y;
            pos.z = z;
            spsndSFXOn_3D("SFX_I_KIRAKIRA1", &pos);
        }
    } else {
        u8 *mp = (u8 *)marioGetPtr();
        u8 *cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
        Vec3 camVec = *(Vec3 *)(cam + 0x74);
        f32 x, y, z;
        Vec3 pos;
        if (camVec.z != 0.0f) {
            x = *(f32 *)(mp + 0x5c) + (-200.0f + frand(400.0f));
            y = *(f32 *)(mp + 0x60) + frand(400.0f);
            z = *(f32 *)(mp + 0x64) + (-50.0f + frand(55.0f));
        } else {
            x = *(f32 *)(mp + 0x5c) + (-50.0f + frand(100.0f));
            y = *(f32 *)(mp + 0x60) + frand(400.0f);
            z = *(f32 *)(mp + 0x64) + (-200.0f + frand(400.0f));
        }
        func_800a3a60(a1, x, y, z, 1.0f);
        pos.x = x;
        pos.y = y;
        pos.z = z;
        spsndSFXOn_3D("SFX_I_KIRAKIRA1", &pos);
    }
    return 2;
}


extern s32 func_80068b84(const char *name, f32 x, f32 y, f32 w, f32 h);
extern u8 *func_80068254(const char *name);
extern int sprintf(char *buf, const char *fmt, ...);
s32 func_8002574c(void *evt, s32 isFirstCall);

s32 func_8002574c(void *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    char name[0x100];
    (void)isFirstCall;

    if (idx == -1) {
        u8 *mp = (u8 *)marioGetPtr();
        Vec3 pos;
        f32 sx, sy, sz;
        s32 rx, ry, rw, rh;
        u8 *frm;

        sprintf(name, "frm_%03d", idx);
        pos = *(Vec3 *)(mp + 0x5c);
        marioGetScreenPos(&pos, &sx, &sy, &sz);
        *(s32 *)(mp + 0x128) = (s32)sx;
        *(s32 *)(mp + 0x12c) = (s32)sy;
        *(s32 *)(mp + 0x130) = (s32)sz;
        func_80153978(*(s8 *)(mp + 0x38), 1, &rx, &ry, &rw, &rh, 1);
        *(s32 *)((u8 *)lbl_805adf00 + 8) = func_80068b84(name, (f32)rx, (f32)ry, (f32)rw, (f32)rh);
        frm = func_80068254(name);
        *(f32 *)(frm + 0xe8) = 1.5f;
        spsndSFXOn_3D("SFX_I_LINE_DRAW1", (Vec3 *)(mp + 0x5c));
    } else {
        u8 *npc = (u8 *)npcIdToPtr(lbl_805adf00->npcRefs[idx].npcId);
        Vec3 minV, maxV;
        Vec3 pMin, pMax;
        f32 minX, minY, minZ;
        f32 maxX, maxY, maxZ;
        u8 *frm;

        sprintf(name, "frm_%03d", idx);
        func_801c4afc(npc, &minV, &maxV);
        if (*(void (**)(u8 *, Vec3 *, Vec3 *))(npc + 0x6b8) != 0) {
            (*(void (**)(u8 *, Vec3 *, Vec3 *))(npc + 0x6b8))(npc, &minV, &maxV);
        }
        minV.x -= 10.0f;
        minV.y -= 10.0f;
        minV.z -= 10.0f;
        maxV.x += 10.0f;
        maxV.y += 10.0f;
        maxV.z += 10.0f;
        pMin = minV;
        marioGetScreenPos(&pMin, &minX, &minY, &minZ);
        pMax = maxV;
        marioGetScreenPos(&pMax, &maxX, &maxY, &maxZ);
        *(s32 *)((u8 *)lbl_805adf00->npcRefs + idx * 0xc + 4) = func_80068b84(
            name,
            (f32)(s32)minX,
            (f32)(s32)maxY,
            (f32)(s32)(maxX - minX),
            (f32)(s32)(minY - maxY)
        );
        frm = func_80068254(name);
        *(f32 *)(frm + 0xe8) = 1.5f;
        spsndSFXOn_3D("SFX_I_LINE_DRAW1", (Vec3 *)(npc + 0x2a0));
    }
    return 2;
}


extern void func_80157b04(f32 val);
s32 func_80025c84(u8 *evt, s32 isFirstCall);

s32 func_80025c84(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u32 mask = (u32)evtGetValue(evt, args[0]);
    s32 sec = evtGetValue(evt, args[1]);
    u8 *p = *(u8 **)((u8 *)marioGetPtr() + 0x1300);

    if (isFirstCall != 0) {
        return 0;
    }
    while (p != NULL) {
        if ((*(u32 *)p & 1U) && (*(u32 *)(p + 4) & mask)) {
            *(f32 *)(p + 8) = 60.0f * (f32)sec;
            if (*(u32 *)(p + 4) & 0x100U) {
                func_80157b04(60.0f * (f32)sec);
            }
        }
        p = *(u8 **)(p + 0x20);
    }
    return 2;
}


extern void *memset(void *dst, s32 val, u32 size);
extern s32 marioCheck3d(void);
extern void *npcEntryFromSetupEnemy(s32 a, void *pos, s32 id, void *setup);
extern void evtDeleteID(s32 id);
extern void *evtEntryType(void *script, s32 a, s32 b, s32 c);
extern s32 evtCheckID(s32 id);
extern void *npcGetScript(void *npc, s32 idx);
extern void *evtEntry(void *script, s32 a, s32 b);
extern void *func_801c2480(void *npc, s32 idx);
extern s32 marioCalcDamageToEnemy(s32 dmg, s32 arg);
extern void func_801c3b6c(void *part, f32 v);
extern void func_801c3b80(void *part, f32 v);
extern void func_801c3b94(void *part, f32 v);
extern void func_801ca300(void *p);
extern u8 lbl_804914e0[];
extern u8 lbl_804918c4[];
extern u8 lbl_8048f5f8[];
extern void func_80205a28(void);
extern struct { s32 id; s32 weight; } lbl_803fe948[19];

s32 func_80028040(u8 *evt, s32 isFirstCall);
extern s32 rand(void);
s32 func_80028774(void);

s32 func_80028040(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 type = evtGetValue(evt, args[0]);
    u8 *mp = (u8 *)marioGetPtr();
    f32 pos[3];
    u8 setup[0x60];

    if (isFirstCall != 0) {
        u8 *npc;
        u8 *childEvt;
        func_80027db4(type, (Vec3 *)pos);
        memset(setup, 0, sizeof(setup));
        *(s32 *)(setup + 0x04) = 0xfa0;
        *(s32 *)(setup + 0x08) = 0xfa0;
        if (*(f32 *)(mp + 0x184) >= 90.0f && *(f32 *)(mp + 0x184) <= 270.0f) {
            *(s32 *)(setup + 0x50) = 1;
        } else {
            *(s32 *)(setup + 0x50) = -1;
        }
        if (marioCheck3d() == 0) {
            *(s32 *)(setup + 0x54) = 0;
        } else {
            *(s32 *)(setup + 0x54) = 1;
        }
        *(s32 *)(setup + 0x58) = 0xffff;
        switch (*(s32 *)(mp + 0x1360)) {
            case 0: *(f32 *)(setup + 0x5c) = 0.0f; break;
            case 1: *(f32 *)(setup + 0x5c) = 180.0f; break;
            case 2: *(f32 *)(setup + 0x5c) = 270.0f; break;
            case 3: *(f32 *)(setup + 0x5c) = 90.0f; break;
        }
        npc = (u8 *)npcEntryFromSetupEnemy(0, pos, (type != 0) ? 0xf1 : 0xf2, setup);
        *(u8 **)(evt + 0x74) = npc;
        evtDeleteID(*(s32 *)(npc + 0x390));
        childEvt = (u8 *)evtEntryType(lbl_804914e0, 0, 0x20, 0);
        *(u8 **)(childEvt + 0x168) = npc;
        *(s32 *)(npc + 0x390) = *(s32 *)(childEvt + 0x158);
        *(s32 *)(evt + 0x78) = *(s32 *)(childEvt + 0x158);
        animPoseSetFlagF0On(*(s32 *)(npc + 0x44), 0x60000000U);
        if (*(u32 *)(mp + 4) & 0x100U) {
            *(u32 *)(npc + 0x46c) |= 0x20U;
        }
    }

    {
        u8 *npc = *(u8 **)(evt + 0x74);
        if (*(s32 *)(evt + 0x78) != 0) {
            if (evtCheckID(*(s32 *)(evt + 0x78)) != 0) {
                return 0;
            }
            *(s32 *)(evt + 0x78) = 0;
        }
        if (*(s32 *)(evt + 0x78) == 0) {
            u8 *childEvt = (u8 *)evtEntry(npcGetScript(npc, 1), 0, 0x20);
            *(u8 **)(childEvt + 0x168) = npc;
            *(s32 *)(npc + 0x394) = *(s32 *)(childEvt + 0x158);
            *(s32 *)(npc + 0x42c) = 0;
            *(s32 *)(npc + 0x428) = 0;
            if (type == 0) {
                u8 *part = (u8 *)func_801c2480(npc, 0);
                if (part != NULL) {
                    *(s32 *)(part + 0x378) = marioCalcDamageToEnemy(0x14, -1);
                }
                part = (u8 *)func_801c2480(npc, 1);
                if (part != NULL) {
                    *(s32 *)(part + 0x378) = marioCalcDamageToEnemy(0x14, -1);
                }
            } else {
                u8 *part = (u8 *)func_801c2480(npc, 0);
                if (part != NULL) {
                    *(s32 *)(part + 0x378) = marioCalcDamageToEnemy(0x14, -1) * 2;
                }
                part = (u8 *)func_801c2480(npc, 1);
                if (part != NULL) {
                    *(s32 *)(part + 0x378) = marioCalcDamageToEnemy(0x14, -1) * 2;
                }
                *(void **)(part + 0x50) = lbl_8048f5f8;
                *(f32 *)(npc + 0xec) = 4.0f;
                *(f32 *)(npc + 0xe8) = 4.0f;
                *(f32 *)(npc + 0xe4) = 4.0f;
                func_801c3b6c(part, 96.0f);
                func_801c3b80(part, 64.0f);
                func_801c3b94(part, 64.0f);
                *(f32 *)(npc + 0x3a0) = 96.0f / *(f32 *)(npc + 0xe4);
                *(f32 *)(npc + 0x39c) = 64.0f / *(f32 *)(npc + 0xe8);
                *(f32 *)(npc + 0x3a4) = 96.0f / *(f32 *)(npc + 0xec);
            }
            func_801ca300(npc + 0x44);
            *(void **)(npc + 0x370) = lbl_804918c4;
            *(void (**)(void))(npc + 0x6c0) = func_80205a28;
            evtSetValue(evt, args[1], (s32)(npc + 0x24));
            return 2;
        }
    }
    return 0;
}

typedef struct {
    s32 id;
    s32 weight;
} ItemWeightEntry;

#pragma opt_unroll_loops off
s32 func_80028774(void) {
    s32 total = 0;
    s32 i, r, acc;
    for (i = 0; i < 0x13; i++) {
        total += ((ItemWeightEntry *)lbl_803fe948)[i].weight;
    }
    r = rand() % total;
    acc = 0;
    for (i = 0; i < 0x13; i++) {
        if (r < acc + ((ItemWeightEntry *)lbl_803fe948)[i].weight) {
            return ((ItemWeightEntry *)lbl_803fe948)[i].id;
        }
        acc += ((ItemWeightEntry *)lbl_803fe948)[i].weight;
    }
    return ((ItemWeightEntry *)lbl_803fe948)[0].id;
}
#pragma opt_unroll_loops reset


s32 func_800265f8(s32 id, char *buf);
extern const char *msgSearch(const char *key);
extern void evtMsgFmtInt(char *buf, s32 val);


s32 func_800265f8(s32 id, char *buf) {
    switch (id) {
        case 0x59:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x5f), 5);
            evtMsgFmtInt(buf, 5);
            break;
        case 0x5a:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x6b), 1);
            evtMsgFmtInt(buf, 1);
            break;
        case 0x4b:
        case 0x6d:
        case 0x71:
        case 0x9b:
        case 0xa2:
        case 0xb5:
        case 0xb7:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x77));
            break;
        case 0x4a:
        case 0x68:
        case 0x8c:
        case 0x99:
        case 0x9d:
        case 0xb6:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x83));
            break;
        case 0x4c:
        case 0x97:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x8f));
            break;
        case 0x49:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0x9b));
            break;
        case 0x55:
        case 0x7b:
        case 0x87:
        case 0xc2:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0xa7));
            break;
        case 0x7c:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0xb3));
            break;
        case 0xc6:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0xbf));
            break;
        case 0x9e:
        case 0xd7:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0xcb));
            break;
        case 0:
            sprintf(buf, msgSearch(lbl_80322ac8 + 0xd7));
            break;
        default:
            return 0;
    }
    return 1;
}


extern void pouchResetFlip(void);
extern s32 strncmp(const char *a, const char *b, u32 n);

s32 evt_item_event_get_return_pipe_info(u8 *evt, s32 isFirstCall);
s32 evt_item_event_get_return_pipe_info(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    pouchResetFlip();
    if (strncmp((const char *)((u8 *)gp + 0x44), lbl_80322ac8 + 0x12d, 2) == 0) {
        evtSetValue(evt, args[0], (s32)(lbl_80322ac8 + 0x130));
        evtSetValue(evt, args[1], (s32)(lbl_80322ac8 + 0x137));
    } else {
        evtSetValue(evt, args[0], (s32)(lbl_80322ac8 + 0x13f));
        evtSetValue(evt, args[1], (s32)(lbl_80322ac8 + 0x146));
    }
    return 2;
}


extern s32 pausewinEntry(f32, f32, f32, f32, s32, s32, s32, s32, s32, void *, s32, s32);
extern void pausewinAppear(s32);
extern u8 *pausewinGetEntry(s32);
extern u32 lbl_803fbdd0[];
extern s32 pausewinCheckVisible(s32);
extern u32 wpadGetButtonsPressed(s32);
extern void pausewinDelete(s32);
s32 func_80026a70(u8 *evt, s32 isFirstCall);

s32 func_80026a70(u8 *evt, s32 isFirstCall) {
    s32 itemId = evtGetValue(evt, **(s32 **)(evt + 0x14));
    if (isFirstCall != 0) {
        char buf[0x100];
        u16 lines;
        if (func_800265f8(itemId, buf) == 0) {
            return 2;
        }
        FontGetMessageWidthLine(buf, &lines);
        *(s32 *)(evt + 0x74) = pausewinEntry(-200.0f, 104.0f, 400.0f, (f32)((lines + 1) * 0x26), 1, 0, 0, 0, 0, (void *)func_8002691c, 0, 0);
        *(s32 *)(evt + 0x78) = 0;
        pausewinAppear(*(s32 *)(evt + 0x74));
        *(s32 *)(pausewinGetEntry(*(s32 *)(evt + 0x74)) + 0x5c) = itemId;
        switch (itemId) {
            case 0:
            case 0x59:
            case 0x5a:
                *(s32 *)(evt + 0x7c) = -1;
                break;
            default:
                *(s32 *)(evt + 0x7c) = *(s32 *)(((u8 *)evtEntryType(lbl_803fbdd0, 0, 0, 0)) + 0x158);
                break;
        }
    }
    switch (*(s32 *)(evt + 0x78)) {
        case 0:
            if (pausewinCheckVisible(*(s32 *)(evt + 0x74)) != 0) {
                *(s32 *)(evt + 0x78) += 1;
            }
            break;
        case 1:
            if (*(s32 *)(evt + 0x7c) != -1 && evtCheckID(*(s32 *)(evt + 0x7c)) != 0) {
                break;
            }
            if (wpadGetButtonsPressed(0) & 0x300U) {
                pausewinDelete(*(s32 *)(evt + 0x74));
                return 2;
            }
            break;
    }
    return 0;
}


#ifdef __cplusplus
}
#endif

extern "C" {
extern s32 func_800697ec(const char *);
extern void func_800698ac(const char *);
extern u8 *func_8015ea1c(void *);
extern void animPoseSetAnim(s32, const char *, s32);
extern f32 animPoseGetLoopTimes(s32);
s32 func_80025ac4(u8 *evt, s32 isFirstCall);
s32 func_80025b20(u8 *evt, s32 isFirstCall);
s32 func_80028604(u8 *evt, s32 isFirstCall);

s32 func_80025ac4(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    char buf[0x100];
    s32 *args = *(s32 **)(evt + 0x14);
    sprintf(buf, lbl_80322ac8 + 0x30, evtGetValue(evt, args[0]));
    return func_800697ec(buf) ? 2 : 0;
}

s32 func_80025b20(u8 *evt, s32 isFirstCall) {
    (void)isFirstCall;
    char buf[0x100];
    s32 *args = *(s32 **)(evt + 0x14);
    sprintf(buf, lbl_80322ac8 + 0x30, evtGetValue(evt, args[0]));
    func_800698ac(buf);
    return 2;
}

s32 func_80028604(u8 *evt, s32 isFirstCall) {
    u8 *wk = func_8015ea1c(evt);
    if (isFirstCall != 0) {
        animPoseSetAnim(*(s32 *)(wk + 8), lbl_80322ac8 + 0xf3, 1);
    }
    if (animPoseGetLoopTimes(*(s32 *)(wk + 8)) >= 1.0f) {
        spsndSFXOn_3D(lbl_80322ac8 + 0xf9, (Vec3 *)(wk + 0x14));
        spsndSFXOn_3D(lbl_80322ac8 + 0x10d, (Vec3 *)(wk + 0x14));
        return 2;
    }
    return 0;
}
extern u8 lbl_803fbd9c[];
extern void func_80069334(s32, s32);
extern void func_80069420(s32);
extern s32 func_8006958c(s32);
extern f64 tan(f64);
extern u8 * mapGetWork(void);
extern s32 func_800533cc(s32, Vec3 *, Vec3 *, Vec3 *);
extern void func_80057da0(s32, Vec3, Vec3, s32, s32);
extern void GXProject(f32, f32, f32, void *, void *, void *, f32 *, f32 *, f32 *);
extern void GXGetScissor(u32 *, u32 *, u32 *, u32 *);
extern void GXSetScissor(u32, u32, u32, u32);
typedef struct { u8 r, g, b, a; } IedColor;
extern void iconDispGxCol(void *, s32, u16, IedColor *);
extern void * __memAlloc(s32, u32);
extern s32 spsndSFXOn(const char *);
extern void spsndSFX_flagOn(s32, s32);
extern f32 intplGetValue(s32, f32, f32, s32, s32);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void __assert2(const char *, s32, const char *, const char *, ...);
extern void func_801d0640(void *, s32, s32, Vec3, Vec3, s32, u32);
extern void getScreenPoint(Vec3 *, Vec3 *);
extern f32 reviseAngle(f32);
extern u8 * npcNameToPtr(const char *);
extern void offscreenEntry(s32);
extern void func_800354d8(s32, s32);
extern void func_80068358(s32, s32, const char *, f32, f32, f32, f32);
extern void func_800691c0(s32, s32);
extern void func_80069284(s32, s32);

s32 func_80026364(u8 * evt, s32 isFirstCall);
s32 func_80027020(u8 * evt, s32 isFirstCall);
s32 func_80026c1c(u8 * evt, s32 isFirstCall);
void func_80028828(s32 camId, u8 * wk);
s32 func_80028bc0(u8 * evt, s32 isFirstCall);
s32 func_80025250(u8 * evt, s32 isFirstCall);
s32 func_80025e80(u8 * evt, s32 isFirstCall);

s32 func_80026364(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);

    if (isFirstCall != 0) {
        func_80069334(a0, a1);
        func_80069420(a0);
        if (a2 == 0) {
            spsndSFXOn_3D(lbl_80322ac8 + 0x4e, (Vec3 *)((u8 *)lbl_805adf00 + 0x10));
        } else {
            u8 * child = (u8 *)evtEntryType(lbl_803fbd9c, 0, 0, 0);
            *(u8 **)(evt + 0x74) = child;
            *(s32 *)(child + 0x98) = (s32)(1024.0f * *(f32 *)((u8 *)lbl_805adf00 + 0x10)) - 240000000;
            *(s32 *)(*(u8 **)(evt + 0x74) + 0x9c) = (s32)(1024.0f * *(f32 *)((u8 *)lbl_805adf00 + 0x14)) - 240000000;
            *(s32 *)(*(u8 **)(evt + 0x74) + 0xa0) = (s32)(1024.0f * *(f32 *)((u8 *)lbl_805adf00 + 0x18)) - 240000000;
        }
        return 0;
    }

    if (func_8006958c(a0) == 0) {
        return 0;
    }
    if (a2 != 0) {
        evtDeleteID(*(s32 *)(*(u8 **)(evt + 0x74) + 0x158));
    }
    return 2;
}

s32 func_80027020(u8 * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    u8 * mario = (u8 *)marioGetPtr();
    u8 * cam = (u8 *)camGetPtr(*(s32 *)(mario + 0x120));
    Vec3 targetPos, camPos, dir, grav, mapMax, mapMin, p1, p2;
    f32 dist;

    marioGetGravUnitDown(&grav);
    {
        u8 * c = (u8 *)camGetPtr(*(s32 *)(mario + 0x120));
        dir.x = *(f32 *)(c + 0x74);
        dir.y = *(f32 *)(c + 0x78);
        dir.z = *(f32 *)(c + 0x7c);
        ((void (*)(const void *, void *))PSVECNormalize)(&dir, &dir);
    }

    if (camCheck3d(*(s32 *)(mario + 0x120)) != 0) {
        f32 d = *(f32 *)(cam + 0x184);
        f32 baseY = *(f32 *)(mario + 0x60) - 94.91000366210938f * grav.y;
        f32 diffY = 123.08000183105469f - 94.91000366210938f;
        dist = d;
        targetPos.x = *(f32 *)(mario + 0x5c);
        targetPos.y = baseY;
        targetPos.z = *(f32 *)(mario + 0x64);
        camPos.x = targetPos.x + d * dir.x;
        camPos.y = (baseY + d * dir.y) - (diffY - d * dir.y) * grav.y;
        camPos.z = targetPos.z + d * dir.z;
    } else {
        f32 d = *(f32 *)(cam + 0x184);
        dist = d;
        targetPos.x = *(f32 *)(mario + 0x5c);
        targetPos.x = targetPos.x - 101.26000213623047f * grav.x;
        targetPos.y = *(f32 *)(mario + 0x60) - 101.26000213623047f * grav.y;
        targetPos.z = *(f32 *)(mario + 0x64) - 101.26000213623047f * grav.z;
        camPos.x = targetPos.x + d * dir.x;
        camPos.y = targetPos.y + d * dir.y;
        camPos.z = targetPos.z + d * dir.z;
    }

    if (!(*(u32 *)cam & 0x00200000U)) {
        f32 halfW = dist * (f32)tan((f64)(0.01745329238474369f * (*(f32 *)(cam + 0x188) * 0.5f))) * *(f32 *)(cam + 0x18c);
        f32 negHalfW = -halfW;
        mapMax = *(Vec3 *)((u8 *)mapGetWork() + 0x120);
        mapMin = *(Vec3 *)((u8 *)mapGetWork() + 0x174);
        if (func_800533cc(camCheck3d(*(s32 *)(mario + 0x120)), (Vec3 *)(mario + 0x5c), &p1, &p2) != 0) {
            f32 d2 = ((f32 (*)(const void *, const void *))PSVECDistance)(&p1, &p2);
            f32 hw = d2 * (f32)tan((f64)(0.01745329238474369f * (*(f32 *)(cam + 0x188) * 0.5f))) * *(f32 *)(cam + 0x18c);
            f32 nhw = -hw;
            mapMin.y = p2.y;
            mapMax.y = p2.y;
            mapMax.x = p2.x + hw;
            mapMin.x = p2.x + nhw;
            mapMin.z = p2.z + nhw;
            mapMax.z = p2.z + hw;
        } else {
            mapMax.x -= 5.0f;
            mapMax.z -= 5.0f;
            mapMin.x += 5.0f;
            mapMin.z += 5.0f;
        }
        if ((f32)__fabs(dir.x) > 0.5f) {
            if (targetPos.z + negHalfW < mapMin.z) targetPos.z = mapMin.z - negHalfW;
            if (targetPos.z + halfW > mapMax.z) targetPos.z = mapMax.z - halfW;
            if (camPos.z + negHalfW < mapMin.z) camPos.z = mapMin.z - negHalfW;
            if (camPos.z + halfW > mapMax.z) camPos.z = mapMax.z - halfW;
        } else {
            if (targetPos.x + negHalfW < mapMin.x) targetPos.x = mapMin.x - negHalfW;
            if (targetPos.x + halfW > mapMax.x) targetPos.x = mapMax.x - halfW;
            if (camPos.x + negHalfW < mapMin.x) camPos.x = mapMin.x - negHalfW;
            if (camPos.x + halfW > mapMax.x) camPos.x = mapMax.x - halfW;
        }
    }

    func_80057da0(*(s32 *)(mario + 0x120), camPos, targetPos, 300, 11);
    return 2;
}

s32 func_80026c1c(u8 * evt, s32 isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    static const f32 sDist[4] = {400.0f, 430.0f, 500.0f, 400.0f};
    static const f32 sOffY[4] = {60.0f, 65.0f, 75.0f, 60.0f};
    u8 * mario = (u8 *)marioGetPtr();
    u8 * cam = (u8 *)camGetPtr(*(s32 *)(mario + 0x120));
    Vec3 targetPos, camPos, dir, grav, mapMax, mapMin, p1, p2;
    f32 dist;

    marioGetGravUnitDown(&grav);
    {
        u8 * c = (u8 *)camGetPtr(*(s32 *)(mario + 0x120));
        dir.x = *(f32 *)(c + 0x74);
        dir.y = *(f32 *)(c + 0x78);
        dir.z = *(f32 *)(c + 0x7c);
        ((void (*)(const void *, void *))PSVECNormalize)(&dir, &dir);
    }

    if (camCheck3d(*(s32 *)(mario + 0x120)) != 0) {
        f32 baseY = *(f32 *)(mario + 0x60) - 57.0f * grav.y;
        f32 diffY = 78.0f - 57.0f;
        dist = 210.0f;
        targetPos.x = *(f32 *)(mario + 0x5c);
        targetPos.y = baseY;
        targetPos.z = *(f32 *)(mario + 0x64);
        camPos.x = targetPos.x + dist * dir.x;
        camPos.y = (baseY + dist * dir.y) - diffY * grav.y;
        camPos.z = targetPos.z + dist * dir.z;
    } else {
        s32 idx = *(s8 *)(mario + 0x38);
        f32 off = sOffY[idx];
        dist = sDist[idx];
        targetPos.x = *(f32 *)(mario + 0x5c) - off * grav.x;
        targetPos.y = *(f32 *)(mario + 0x60) - off * grav.y;
        targetPos.z = *(f32 *)(mario + 0x64) - off * grav.z;
        camPos.x = targetPos.x + dist * dir.x;
        camPos.y = targetPos.y + dist * dir.y;
        camPos.z = targetPos.z + dist * dir.z;
    }

    if (!(*(u32 *)cam & 0x00200000U)) {
        f32 halfW = dist * (f32)tan((f64)(0.01745329238474369f * (*(f32 *)(cam + 0x188) * 0.5f))) * *(f32 *)(cam + 0x18c);
        f32 negHalfW = -halfW;
        mapMax = *(Vec3 *)((u8 *)mapGetWork() + 0x120);
        mapMin = *(Vec3 *)((u8 *)mapGetWork() + 0x174);
        if (func_800533cc(camCheck3d(*(s32 *)(mario + 0x120)), (Vec3 *)(mario + 0x5c), &p1, &p2) != 0) {
            f32 d2 = ((f32 (*)(const void *, const void *))PSVECDistance)(&p1, &p2);
            f32 hw = d2 * (f32)tan((f64)(0.01745329238474369f * (*(f32 *)(cam + 0x188) * 0.5f))) * *(f32 *)(cam + 0x18c);
            f32 nhw = -hw;
            mapMin.y = p2.y;
            mapMax.y = p2.y;
            mapMax.x = p2.x + hw;
            mapMin.x = p2.x + nhw;
            mapMin.z = p2.z + nhw;
            mapMax.z = p2.z + hw;
        } else {
            mapMax.x -= 5.0f;
            mapMax.z -= 5.0f;
            mapMin.x += 5.0f;
            mapMin.z += 5.0f;
        }
        if ((f32)__fabs(dir.x) > 0.5f) {
            if (targetPos.z + negHalfW < mapMin.z) targetPos.z = mapMin.z - negHalfW;
            if (targetPos.z + halfW > mapMax.z) targetPos.z = mapMax.z - halfW;
            if (camPos.z + negHalfW < mapMin.z) camPos.z = mapMin.z - negHalfW;
            if (camPos.z + halfW > mapMax.z) camPos.z = mapMax.z - halfW;
        } else {
            if (targetPos.x + negHalfW < mapMin.x) targetPos.x = mapMin.x - negHalfW;
            if (targetPos.x + halfW > mapMax.x) targetPos.x = mapMax.x - halfW;
            if (camPos.x + negHalfW < mapMin.x) camPos.x = mapMin.x - negHalfW;
            if (camPos.x + halfW > mapMax.x) camPos.x = mapMax.x - halfW;
        }
    }

    func_80057da0(*(s32 *)(mario + 0x120), camPos, targetPos, 300, 11);
    return 2;
}

void func_80028828(s32 camId, u8 * wk) {
    u8 * cam = (u8 *)camGetPtr(camId);
    u8 * mario = (u8 *)marioGetPtr();
    f32 h = func_801318f8();
    Vec3 pos;
    f32 sx, sy, sz;
    u32 scX, scY, scW, scH;
    s32 i;
    f32 baseY;

    pos.x = *(f32 *)(mario + 0x5c);
    pos.y = *(f32 *)(mario + 0x60);
    pos.z = *(f32 *)(mario + 0x64);
    switch (*(s32 *)(mario + 0x1360)) {
        case 0: pos.y = (pos.y + h) + 12.0f; break;
        case 1: pos.y = (pos.y - h) - 12.0f; break;
        case 2: pos.x = (pos.x + h) + 12.0f; break;
        case 3: pos.x = (pos.x - h) - 12.0f; break;
    }

    GXProject(pos.x, pos.y, pos.z, cam + 0x54, cam + 0x38, cam + 0x20, &sx, &sy, &sz);
    GXGetScissor(&scX, &scY, &scW, &scH);
    switch (*(s32 *)(mario + 0x1360)) {
        case 0: GXSetScissor((u32)(sx - 20.0f), (u32)(sy - 40.0f), 0x28, 0x28); break;
        case 1: GXSetScissor((u32)(sx - 20.0f), (u32)sy, 0x28, 0x28); break;
        case 2: GXSetScissor((u32)sx, (u32)(sy - 20.0f), 0x28, 0x28); break;
        case 3: GXSetScissor((u32)(sx - 40.0f), (u32)(sy - 20.0f), 0x28, 0x28); break;
    }

    baseY = pos.y;
    for (i = 0; i < *(s32 *)(wk + 8); i++) {
        IedColor col = {0xff, 0xff, 0xff, 0xff};
        f32 y = *(f32 *)(wk + 4) + (-24.0f * (f32)i + baseY);
        f32 mtx[3][4];
        f32 rot[3][4];
        while (y > 72.0f + baseY) {
            y -= 24.0f * (f32)*(s32 *)(wk + 8);
        }
        ((void (*)(void *, f32, f32, f32))PSMTXTrans)(mtx, pos.x, y, pos.z);
        ((void (*)(void *, char, f32))PSMTXRotRad)(rot, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(*(s32 *)(mario + 0x120)) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXConcat)(mtx, rot, mtx);
        {
            s32 itemId = (*(s32 **)(wk + 0x18))[i];
            u16 iconId = *(u16 *)((u8 *)itemDataTable + itemId * 0x2c + 4);
            iconDispGxCol(mtx, 0x60, iconId, &col);
        }
    }
    GXSetScissor(scX, scY, scW, scH);
}

s32 func_80028bc0(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * wk;

    if (isFirstCall != 0) {
        s32 i, j, idx;
        wk = (u8 *)__memAlloc(1, 0x20);
        memset(wk, 0, 0x20);
        *(s32 *)(wk + 0) = 0;
        *(f32 *)(wk + 4) = 0.0f;
        *(s64 *)(wk + 0x10) = *(s64 *)(evt + 0);
        *(s32 *)(wk + 0x1c) = 0;
        for (i = 0; i < 19; i++) {
            *(s32 *)(wk + 0x1c) += ((s32 (*)[2])lbl_803fe948)[i][1];
        }
        *(s32 **)(wk + 0x18) = (s32 *)__memAlloc(1, (u32)(*(s32 *)(wk + 0x1c) * 4));
        idx = 0;
        for (i = 0; i < 19; i++) {
            for (j = 0; j < ((s32 (*)[2])lbl_803fe948)[i][1]; j++) {
                (*(s32 **)(wk + 0x18))[idx++] = ((s32 (*)[2])lbl_803fe948)[i][0];
            }
        }
        for (i = 0; i < 100; i++) {
            s32 a = rand() % *(s32 *)(wk + 0x1c);
            s32 b = rand() % *(s32 *)(wk + 0x1c);
            s32 tmp = (*(s32 **)(wk + 0x18))[a];
            (*(s32 **)(wk + 0x18))[a] = (*(s32 **)(wk + 0x18))[b];
            (*(s32 **)(wk + 0x18))[b] = tmp;
        }
        *(s32 *)(wk + 8) = 20;
        *(s32 *)(wk + 0xc) = rand() % *(s32 *)(wk + 8);
        *(u8 **)(evt + 0x74) = wk;
        spsndSFX_flagOn(spsndSFXOn(lbl_80322ac8 + 0x121), 0x800);
    }

    wk = *(u8 **)(evt + 0x74);
    switch (*(s32 *)(wk + 0)) {
        case 0: {
            u32 busClock = *(u32 *)0x800000f8;
            u32 elapsed = (*(u32 *)(evt + 4) - *(u32 *)(wk + 0x14)) / ((busClock >> 2) / 1000);
            f32 limit = 5000.0f * *(f32 *)((u8 *)gp + 0x1c);
            if ((f32)elapsed > limit) {
                elapsed = (u32)limit;
            }
            *(f32 *)(wk + 4) = intplGetValue(
                4, 0.0f,
                3.0f * (24.0f * (f32)*(s32 *)(wk + 8)) + 24.0f * (f32)*(s32 *)(wk + 0xc),
                (s32)elapsed,
                (s32)(5000.0f * *(f32 *)((u8 *)gp + 0x1c))
            );
            if ((f32)elapsed >= 5000.0f * *(f32 *)((u8 *)gp + 0x1c)) {
                *(s32 *)(wk + 0) += 1;
            }
            break;
        }
        case 1: {
            s32 itemId = (*(s32 **)(wk + 0x18))[*(s32 *)(wk + 0xc)];
            u32 i;
            void * evtPtr;
            evtSetValue(evt, args[0], itemId);
            itemId = (*(s32 **)(wk + 0x18))[*(s32 *)(wk + 0xc)];
            for (i = 0; i < 33; i++) {
                if (*(s32 *)((u8 *)itemEventDataTable + i * 0xc) == itemId) {
                    break;
                }
            }
            if (i >= 33) {
                evtPtr = lbl_803ff190;
            } else {
                evtPtr = *(void **)((u8 *)itemEventDataTable + i * 0xc + 4);
            }
            evtSetValue(evt, args[1], (s32)evtPtr);
            __memFree(1, *(void **)(wk + 0x18));
            __memFree(1, wk);
            return 2;
        }
    }
    dispEntry(7, 4, (void *)func_80028828, wk, 0.0f);
    return 0;
}

s32 func_80025250(u8 * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = *(s32 **)(evt + 0x14);
    u32 mask = (u32)evtGetValue(evt, args[0]);
    s32 outVar = args[1];
    s32 arg2 = evtGetValue(evt, args[2]);
    u8 * mario = (u8 *)marioGetPtr();
    u8 * cam = (u8 *)camGetPtr(5);
    u8 ** list;
    u8 * hitList[80];
    Vec3 minPos, maxPos;
    s32 i;

    if (*(void **)((u8 *)lbl_805adf00 + 0) != NULL) {
        __assert2(lbl_80322ac8, 0xf5, lbl_80322ac8 + 0x12, lbl_80322ac8 + 0x1a);
    }

    list = (u8 **)__memAlloc(1, 0x140);
    memset(list, 0, 0x140);

    if (camCheck3d(5) == 0) {
        minPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xf8);
        minPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf4);
        minPos.z = *(f32 *)(cam + 0x170) - 1000.0f;
        maxPos.x = *(f32 *)(cam + 0x168) + *(f32 *)(cam + 0xfc);
        maxPos.y = *(f32 *)(cam + 0x16c) + *(f32 *)(cam + 0xf0);
        maxPos.z = 1000.0f + *(f32 *)(cam + 0x170);
    } else {
        Vec3 vMin = {-1000.0f, -125.0f, 0.0f};
        Vec3 vMax = {1000.0f, 250.0f, 0.0f};
        f32 mtx[3][4];
        vMin.z = 100.0f + *(f32 *)(cam + 0xf8);
        vMax.z = 100.0f + *(f32 *)(cam + 0xfc);
        ((void (*)(void *, char, f32))PSMTXRotRad)(mtx, 'y', 0.01745329238474369f * *(f32 *)((u8 *)camGetPtr(*(s32 *)(mario + 0x120)) + 0x180));
        ((void (*)(const void *, const void *, void *))PSMTXMultVec)(mtx, &vMin, &minPos);
        ((void (*)(const void *, const void *, void *))PSMTXMultVec)(mtx, &vMax, &maxPos);
        if (minPos.x > maxPos.x) { f32 t = minPos.x; minPos.x = maxPos.x; maxPos.x = t; }
        if (minPos.y > maxPos.y) { f32 t = minPos.y; minPos.y = maxPos.y; maxPos.y = t; }
        if (minPos.z > maxPos.z) { f32 t = minPos.z; minPos.z = maxPos.z; maxPos.z = t; }
        ((void (*)(const void *, const void *, void *))PSVECAdd)(&minPos, mario + 0x5c, &minPos);
        ((void (*)(const void *, const void *, void *))PSVECAdd)(&maxPos, mario + 0x5c, &maxPos);
    }

    func_801d0640(list, 0x28, camCheck3d(5) != 0, minPos, maxPos, arg2, mask | 0x000e011eU);
    memset(hitList, 0, 0x140);
    *(s32 *)((u8 *)lbl_805adf00 + 4) = 0;

    for (i = 0; i < 80; i++) {
        u8 * entry = list[i];
        if (entry != NULL && *(u8 **)(entry + 0x388) != NULL) {
            func_801c4afc(*(u8 **)(entry + 0x388), &minPos, &maxPos);
            getScreenPoint(&minPos, &minPos);
            getScreenPoint(&maxPos, &maxPos);
            if (minPos.z > 0.0f && minPos.z < 1.0f && maxPos.z > 0.0f && maxPos.z < 1.0f) {
                f32 fbH = (f32)*(u16 *)((u8 *)gp + 0x1a);
                f32 halfW = (fbH * *(f32 *)((u8 *)camGetPtr(5) + 0x18c)) * 0.5f;
                if ((f32)__fabs(minPos.x) < halfW || (f32)__fabs(maxPos.x) < halfW) {
                    f32 halfH = fbH * 0.5f;
                    if ((f32)__fabs(minPos.y) < halfH || (f32)__fabs(maxPos.y) < halfH) {
                        hitList[*(s32 *)((u8 *)lbl_805adf00 + 4)] = *(u8 **)(entry + 0x388);
                        *(s32 *)((u8 *)lbl_805adf00 + 4) += 1;
                    }
                }
            }
        }
    }

    *(void **)((u8 *)lbl_805adf00 + 0) = __memAlloc(1, (u32)(*(s32 *)((u8 *)lbl_805adf00 + 4) * 0xc));
    memset(*(void **)((u8 *)lbl_805adf00 + 0), 0, (u32)(*(s32 *)((u8 *)lbl_805adf00 + 4) * 0xc));
    for (i = 0; i < *(s32 *)((u8 *)lbl_805adf00 + 4); i++) {
        *(s32 *)(*(u8 **)((u8 *)lbl_805adf00 + 0) + i * 0xc) = *(s32 *)hitList[i];
    }
    __memFree(1, list);
    evtSetValue(evt, outVar, *(s32 *)((u8 *)lbl_805adf00 + 4));
    return 2;
}

s32 func_80025e80(u8 * evt, s32 isFirstCall) {
    s32 * args = *(s32 **)(evt + 0x14);
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    f32 x = evtGetFloat(evt, args[2]);
    f32 y = evtGetFloat(evt, args[3]);
    f32 z = evtGetFloat(evt, args[4]);
    f32 w = evtGetFloat(evt, args[5]);
    f32 h = evtGetFloat(evt, args[6]);
    const char * npcName = (const char *)evtGetValue(evt, args[7]);
    s32 a8 = evtGetValue(evt, args[8]);

    if (isFirstCall != 0) {
        u8 * mario = (u8 *)marioGetPtr();
        f32 halfW = 0.5f * w + 2.5f;
        f32 s, c;
        f32 sx0, sy0, sx1, sy1, sz;

        sincosf(reviseAngle(90.0f + *(f32 *)(mario + 0x170)), &s, &c);
        if (w != -1.0f && h != -1.0f) {
            Vec3 grav, pt, base;
            f32 mtx[3][4];
            marioGetGravUnitDown(&grav);
            ((void (*)(void *, char, f32))PSMTXRotRad)(mtx, 'z', 0.01745329238474369f * angleABf(0.0f, 0.0f, grav.x, grav.y));
            pt.x = -halfW * s;
            pt.y = 2.5f + h;
            pt.z = -halfW * c;
            ((void (*)(const void *, const void *, void *))PSMTXMultVec)(mtx, &pt, &pt);
            base.x = x; base.y = y; base.z = z;
            ((void (*)(const void *, const void *, void *))PSVECAdd)(&pt, &base, &pt);
            marioGetScreenPos(&pt, &sx0, &sy0, &sz);

            pt.x = halfW * s;
            pt.y = 0.0f;
            pt.z = halfW * c;
            ((void (*)(const void *, const void *, void *))PSMTXMultVec)(mtx, &pt, &pt);
            base.x = x; base.y = y; base.z = z;
            ((void (*)(const void *, const void *, void *))PSVECAdd)(&pt, &base, &pt);
            marioGetScreenPos(&pt, &sx1, &sy1, &sz);

            if (sy0 > sy1) { f32 t = sy0; sy0 = sy1; sy1 = t; }
            if (sx0 > sx1) { f32 t = sx0; sx0 = sx1; sx1 = t; }
            *(f32 *)((u8 *)lbl_805adf00 + 0x10) = x;
            *(f32 *)((u8 *)lbl_805adf00 + 0x14) = y;
            *(f32 *)((u8 *)lbl_805adf00 + 0x18) = z;
        } else {
            u8 * npc = (u8 *)npcNameToPtr(npcName);
            Vec3 bMin, bMax;
            f32 tx0, ty0, tz0, tx1, ty1, tz1;
            func_801c4afc(npc, &bMin, &bMax);
            if (*(void **)(npc + 0x6b8) != NULL) {
                ((void (*)(u8 *, Vec3 *, Vec3 *))(*(void **)(npc + 0x6b8)))(npc, &bMin, &bMax);
            }
            bMin.x -= 10.0f; bMin.y -= 10.0f; bMin.z -= 10.0f;
            bMax.x += 10.0f; bMax.y += 10.0f; bMax.z += 10.0f;
            marioGetScreenPos(&bMin, &tx0, &ty0, &tz0);
            marioGetScreenPos(&bMax, &tx1, &ty1, &tz1);
            sx0 = tx0; sy0 = ty1; sx1 = tx1; sy1 = ty0;
            if (ty1 > ty0) { sy0 = ty0; sy1 = ty1; }
            if (tx0 > tx1) { sx0 = tx1; sx1 = tx0; }
            *(f32 *)((u8 *)lbl_805adf00 + 0x10) = *(f32 *)(npc + 0x2a0);
            *(f32 *)((u8 *)lbl_805adf00 + 0x14) = *(f32 *)(npc + 0x2a4);
            *(f32 *)((u8 *)lbl_805adf00 + 0x18) = *(f32 *)(npc + 0x2a8);
        }
        offscreenEntry(a0);
        func_800354d8(a0, 1);
        func_80068358(a0, a1, lbl_80322ac8 + 0x4a, sx0, sy0, sx1 - sx0, sy1 - sy0);
        func_800691c0(a0, a0);
        func_80069284(a0, a8);
        spsndSFXOn_3D(lbl_80322ac8 + 0x39, (Vec3 *)((u8 *)lbl_805adf00 + 0x10));
    }

    if (func_8006958c(a0) == 0) {
        return 0;
    }
    return 2;
}

}
