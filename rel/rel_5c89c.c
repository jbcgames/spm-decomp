#include <common.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct ArcadeEntry {
    u8 dir[4];
    u8 pad_04[0x0c];
    f32 f10;
    u32 pad_14;
} ArcadeEntry;

typedef struct ArcadeWork {
    s32 state;
    s32 sel;
    void * file;
    ArcadeEntry * entries;
    s32 count;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
    f32 f30;
    f32 f34;
    s32 f38;
    f32 f3c;
    EvtEntry * childEvt;
    s32 childEvtId;
    s32 tokens;
    u32 sfxHandle;
    s32 prevSel;
} ArcadeWork;

typedef struct SpMarioWork {
    u8 pad_00[0x1a];
    u16 fbHeight;
    u8 pad_1c[0x88];
    char mapName[0x20];
} SpMarioWork;

extern ArcadeWork * lbl_80f65be0;
extern SpMarioWork * gp;
extern ArcadeEntry lbl_80e5ce20[];
extern ArcadeEntry lbl_80e5ce80[];
extern EvtScriptCode lbl_80e5cf70[];
extern char lbl_80cf3cb4[];
extern const f32 lbl_80cf3dc0[];
extern GXColor lbl_80cf3b18;
extern GXColor lbl_80cf3b1c;
extern GXColor lbl_80cf3b20;
extern GXColor lbl_80cf3b24;

s32 pouchGetArcadeTokens(void);
void * __memAlloc(s32 heap, u32 size);
void __memFree(s32 heap, void * ptr);
const char * getSpmarioDVDRoot(void);
s32 fileAsyncf(s32 heap, s32 flags, const char * fmt, ...);
void * fileAllocf(s32 heap, const char * fmt, ...);
void fileFree(void * file);
void fadeEntry(s32 type, s32 duration, GXColor col);
s32 fadeIsFinish(void);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);
u32 wpadGetButtonsPressed(s32 chan);
u32 spsndSFXOn(const char * name);
void spsndSFXOff(u32 handle);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80ca151c(s32 camId, void * param);
void func_80040eb4(s32 animId, Mtx34 mtx, GXColor col);
s32 animGroupBaseAsync(const char * name, s32 unk1, s32 unk2);
s32 animPoseEntry(const char * name, s32 unk);
void animPoseSetFlagF0On(s32 id, u32 flag);
void animPoseSetAnim(s32 id, const char * anim, s32 force);
f32 animPoseGetLoopTimes(s32 id);
void animPoseRelease(s32 id);
void * wpadGetWork(void);
void * camGetPtr(s32 id);
const char * msgSearch(const char * name);
s32 msgWindow_Entry(const char * msg, s32 unk1, s32 unk2);
s32 windowCheckID(s32 id);

s32 func_80ca2198(void);
s32 func_80ca21dc(EvtEntry * entry, s32 firstCall);
void func_80ca2950(s32 camId, void * param);
s32 func_80ca29dc(EvtEntry * entry, s32 firstCall);

s32 func_80ca2198(void) {
    return pouchGetArcadeTokens() != lbl_80f65be0->tokens ? 0 : 2;
}

s32 func_80ca21dc(EvtEntry * entry, s32 firstCall) {
    EvtScriptCode * args = entry->pCurData;
    s32 arg0 = evtGetValue(entry, args[0]);
    s32 oldSel;
    s32 cur;

    if (firstCall) {
        lbl_80f65be0 = (ArcadeWork *)__memAlloc(1, sizeof(ArcadeWork));
        memset(lbl_80f65be0, 0, sizeof(ArcadeWork));

        if (evtGetValue(NULL, (s32)0xf8405dbb) != 0) {
            lbl_80f65be0->entries = lbl_80e5ce20;
            lbl_80f65be0->count = 4;
        } else {
            lbl_80f65be0->entries = lbl_80e5ce80;
            lbl_80f65be0->count = 3;
        }

        lbl_80f65be0->f14 = 0;
        lbl_80f65be0->f24 = lbl_80cf3dc0[0x04 / 4];
        lbl_80f65be0->f18 = 0xa;
        lbl_80f65be0->f28 = lbl_80cf3dc0[0x04 / 4];
        lbl_80f65be0->f1c = 0x14;
        lbl_80f65be0->f2c = lbl_80cf3dc0[0x04 / 4];
        lbl_80f65be0->f20 = 0x1e;
        lbl_80f65be0->f30 = lbl_80cf3dc0[0x04 / 4];

        if (strncmp(gp->mapName, lbl_80cf3cb4 + 0x66, 3) == 0) {
            lbl_80f65be0->sel = 0;
        } else if (strncmp(gp->mapName, lbl_80cf3cb4 + 0x6a, 3) == 0) {
            lbl_80f65be0->sel = 1;
        } else if (strncmp(gp->mapName, lbl_80cf3cb4 + 0x6e, 3) == 0) {
            lbl_80f65be0->sel = 2;
        } else if (strncmp(gp->mapName, lbl_80cf3cb4 + 0x72, 3) == 0) {
            lbl_80f65be0->sel = 3;
        } else {
            lbl_80f65be0->sel = 0;
        }

        lbl_80f65be0->f34 = lbl_80cf3dc0[0x80 / 4];
        lbl_80f65be0->f38 = 0;
        lbl_80f65be0->f3c = lbl_80f65be0->entries[lbl_80f65be0->sel].f10;
        lbl_80f65be0->tokens = pouchGetArcadeTokens();
        lbl_80f65be0->sfxHandle = (u32)-1;
        lbl_80f65be0->prevSel = lbl_80f65be0->sel;
    }

    switch (lbl_80f65be0->state) {
        case 0:
            if (fileAsyncf(4, 0, lbl_80cf3cb4 + 0x76, getSpmarioDVDRoot()) != 0) {
                lbl_80f65be0->file = fileAllocf(4, lbl_80cf3cb4 + 0x76, getSpmarioDVDRoot());
                if (arg0 == 0) {
                    fadeEntry(1, 0x12c, lbl_80cf3b18);
                }
                lbl_80f65be0->state++;
            }
            break;

        case 1:
            if (fadeIsFinish() != 0) {
                if (lbl_80f65be0->f38 < 0x10) {
                    lbl_80f65be0->f38++;
                    lbl_80f65be0->f34 = intplGetValue(
                        0xb, lbl_80f65be0->f38, 0x10,
                        lbl_80cf3dc0[0x80 / 4], lbl_80cf3dc0[0x04 / 4]
                    );
                } else {
                    lbl_80f65be0->state = 5;
                }
            }
            break;

        case 5: {
            u32 btn = wpadGetButtonsPressed(0);
            oldSel = lbl_80f65be0->sel;
            if (btn & 2) {
                lbl_80f65be0->sel = lbl_80f65be0->entries[oldSel].dir[0];
            } else if (btn & 1) {
                lbl_80f65be0->sel = lbl_80f65be0->entries[oldSel].dir[1];
            } else if (btn & 8) {
                lbl_80f65be0->sel = lbl_80f65be0->entries[oldSel].dir[2];
            } else if (btn & 4) {
                lbl_80f65be0->sel = lbl_80f65be0->entries[oldSel].dir[3];
            } else if (btn & 0x200) {
                lbl_80f65be0->state = 0xa;
            } else if (btn & 0x100) {
                spsndSFXOn(lbl_80cf3cb4 + 0x86);
                lbl_80f65be0->state = 0x14;
            }

            if (lbl_80f65be0->sel == 0xff) {
                lbl_80f65be0->sel = lbl_80f65be0->prevSel;
            }
            if (oldSel != lbl_80f65be0->sel) {
                spsndSFXOn(lbl_80cf3cb4 + 0x9b);
                lbl_80f65be0->prevSel = oldSel;
            }
            break;
        }

        case 0xa:
            fadeEntry(2, 0x12c, lbl_80cf3b1c);
            lbl_80f65be0->state++;
            break;

        case 0xb:
            if (fadeIsFinish() != 0) {
                fileFree(lbl_80f65be0->file);
                __memFree(1, lbl_80f65be0);
                evtSetValue(entry, args[1], -1);
                return 2;
            }
            break;

        case 0x14:
            lbl_80f65be0->childEvt = evtEntry(lbl_80e5cf70, 0, 0);
            lbl_80f65be0->childEvtId = *(s32 *)((u8 *)lbl_80f65be0->childEvt + 0x158);
            *(s32 *)((u8 *)lbl_80f65be0->childEvt + 0xc0) = lbl_80f65be0->sel;
            lbl_80f65be0->state++;
            break;

        case 0x15:
            if (evtCheckID(lbl_80f65be0->childEvtId) == 0) {
                switch (evtGetValue(NULL, (s32)0xfd050f80)) {
                    case -1:
                        lbl_80f65be0->state = 5;
                        break;
                    case 0:
                        lbl_80f65be0->state = 5;
                        break;
                    case 1:
                        lbl_80f65be0->state = 0x28;
                        break;
                }
            }
            break;

        case 0x28:
            fadeEntry(0x10002, 0x12c, lbl_80cf3b20);
            lbl_80f65be0->state++;
            break;

        case 0x29:
            if (fadeIsFinish() != 0) {
                fileFree(lbl_80f65be0->file);
                __memFree(1, lbl_80f65be0);
                evtSetValue(entry, args[1], lbl_80f65be0->sel);
                return 2;
            }
            break;
    }

    if (lbl_80f65be0->tokens != pouchGetArcadeTokens()) {
        if (lbl_80f65be0->sfxHandle == (u32)-1) {
            lbl_80f65be0->sfxHandle = spsndSFXOn(lbl_80cf3cb4 + 0xb5);
        }
    } else {
        if (lbl_80f65be0->sfxHandle != (u32)-1) {
            spsndSFXOff(lbl_80f65be0->sfxHandle);
            spsndSFXOn(lbl_80cf3cb4 + 0xcc);
            lbl_80f65be0->sfxHandle = (u32)-1;
        }
    }

    lbl_80f65be0->f3c += (lbl_80f65be0->entries[lbl_80f65be0->sel].f10 - lbl_80f65be0->f3c) * lbl_80cf3dc0[0x84 / 4];

    {
        cur = lbl_80f65be0->tokens;
        s32 target = pouchGetArcadeTokens();
        s32 diff = target - cur;
        if (diff != 0) {
            diff /= 10;
            if (diff == 0) {
                diff = target > cur ? 1 : -1;
            }
        }
        lbl_80f65be0->tokens += diff;
    }

    dispEntry(0xb, 4, lbl_80cf3dc0[0x88 / 4], (void *)func_80ca151c, NULL);
    return 0;
}

void func_80ca2950(s32 camId, void * param) {
    u8 * p = (u8 *)param;
    Mtx34 mtx;
    GXColor col = lbl_80cf3b24;

    (void)camId;
    col.a = (u8)*(s32 *)(p + 0x7c);
    PSMTXTrans(mtx, lbl_80cf3dc0[0x04 / 4], lbl_80cf3dc0[0x8c / 4], lbl_80cf3dc0[0x04 / 4]);
    func_80040eb4(*(s32 *)(p + 0x78), mtx, col);
}

static inline s32 checkPointed(void) {
    u8 * wpad = (u8 *)wpadGetWork();
    f32 halfW = ((f32)gp->fbHeight * *(f32 *)((u8 *)camGetPtr(0xb) + 0x18c)) / 2.0f;
    f32 halfH = (f32)gp->fbHeight / 2.0f;
    if (__fabs(*(f32 *)(wpad + 0x8c) * halfW) < halfW / 2.0f &&
        __fabs(*(f32 *)(wpad + 0x90) * halfH) < halfH / 2.0f &&
        *(s8 *)(wpad + 0xca) >= 2) {
        return 1;
    }
    return 0;
}

s32 func_80ca29dc(EvtEntry * entry, s32 firstCall) {
    s32 mode = evtGetValue(entry, entry->pCurData[0]);

    if (firstCall) {
        *(s32 *)((u8 *)entry + 0x74) = 0;
        *(s32 *)((u8 *)entry + 0x78) = -1;
    }

    switch (*(s32 *)((u8 *)entry + 0x74)) {
        case 0:
            if (animGroupBaseAsync(lbl_80cf3cb4 + 0xe2, 0, 0) != 0) {
                *(s32 *)((u8 *)entry + 0x78) = animPoseEntry(lbl_80cf3cb4 + 0xe2, 0);
                animPoseSetFlagF0On(*(s32 *)((u8 *)entry + 0x78), 0x60000000);
                animPoseSetAnim(*(s32 *)((u8 *)entry + 0x78), lbl_80cf3cb4 + 0xee, 1);
                *(s32 *)((u8 *)entry + 0x7c) = 0xff;
                (*(s32 *)((u8 *)entry + 0x74))++;
            }
            break;

        case 1:
            if (!(animPoseGetLoopTimes(*(s32 *)((u8 *)entry + 0x78)) < lbl_80cf3dc0[0x0c / 4])) {
                switch (mode) {
                    case 0:
                        animPoseSetAnim(*(s32 *)((u8 *)entry + 0x78), lbl_80cf3cb4 + 0xf2, 1);
                        (*(s32 *)((u8 *)entry + 0x74))++;
                        break;
                    case 1:
                        animPoseSetAnim(*(s32 *)((u8 *)entry + 0x78), lbl_80cf3cb4 + 0xf2, 1);
                        *(s32 *)((u8 *)entry + 0x74) = 0x1e;
                        break;
                    case 2:
                        *(s32 *)((u8 *)entry + 0x74) = 0x64;
                        *(s32 *)((u8 *)entry + 0x80) = 0;
                        break;
                }
            }
            break;

        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (checkPointed()) {
                *(s32 *)((u8 *)entry + 0x74) = 0xa;
            } else if (!(animPoseGetLoopTimes(*(s32 *)((u8 *)entry + 0x78)) < lbl_80cf3dc0[0x0c / 4])) {
                if (*(s32 *)((u8 *)entry + 0x74) < 6) {
                    animPoseSetAnim(*(s32 *)((u8 *)entry + 0x78), lbl_80cf3cb4 + 0xf2, 1);
                    (*(s32 *)((u8 *)entry + 0x74))++;
                } else {
                    *(s32 *)((u8 *)entry + 0x74) = 0xa;
                }
            }
            break;

        case 0xa:
            *(s32 *)((u8 *)entry + 0x7c) -= 0x10;
            if (*(s32 *)((u8 *)entry + 0x7c) < 0) {
                animPoseRelease(*(s32 *)((u8 *)entry + 0x78));
                return 2;
            }
            break;

        case 0x1e:
        case 0x1f:
        case 0x20:
            if (wpadGetButtonsPressed(0) & 0x800) {
                *(s32 *)((u8 *)entry + 0x74) = 0xa;
            } else if (!(animPoseGetLoopTimes(*(s32 *)((u8 *)entry + 0x78)) < lbl_80cf3dc0[0x0c / 4])) {
                if (*(s32 *)((u8 *)entry + 0x74) < 0x20) {
                    animPoseSetAnim(*(s32 *)((u8 *)entry + 0x78), lbl_80cf3cb4 + 0xf2, 1);
                    (*(s32 *)((u8 *)entry + 0x74))++;
                } else {
                    *(s32 *)((u8 *)entry + 0x74) = 0xa;
                }
            }
            break;

        case 0x64:
            *(s32 *)((u8 *)entry + 0x80) = msgWindow_Entry(msgSearch(lbl_80cf3cb4 + 0xf6), 0, 0);
            (*(s32 *)((u8 *)entry + 0x74))++;
            break;

        case 0x65:
            if (windowCheckID(*(s32 *)((u8 *)entry + 0x80)) == 0) {
                animPoseRelease(*(s32 *)((u8 *)entry + 0x78));
                return 2;
            }
            break;
    }

    if (*(s32 *)((u8 *)entry + 0x78) != -1) {
        dispEntry(0, 4, lbl_80cf3dc0[0x04 / 4], (void *)func_80ca2950, entry);
        dispEntry(0xb, 4, lbl_80cf3dc0[0x04 / 4], (void *)func_80ca2950, entry);
    }

    return 0;
}

}
