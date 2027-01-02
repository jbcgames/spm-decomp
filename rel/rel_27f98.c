#include <common.h>

extern "C" {

typedef struct EvtEntry EvtEntry;

typedef struct SelOpt {
    s32 a;
    s32 b;
} SelOpt;

typedef struct SelEntry {
    u16 flags;
    u8 pad_02[0x12];
    SelOpt opts[16];
    s32 choice;
    u32 pad_98;
} SelEntry;

typedef struct SelWork {
    u8 pad_00[0x8];
    SelEntry * entries;
    u8 pad_0c[0x48];
    u32 flags;
} SelWork;

typedef struct MarioWork {
    u8 pad_00[0x38];
    s8 character;
} MarioWork;

struct EvtEntry {
    u8 pad_00[0x14];
    s32 * pCurData;
    u8 pad_18[0x5c];
    s32 work[4];
    u8 pad_84[0xec];
    s32 windowId;
    u8 pad_174[0x14];
    s32 unk_188;
};

extern SelWork * lbl_80f65660;
extern const char lbl_80cdf43c[];
extern const f32 lbl_80cdf610[];

extern s32 windowCheckID(s32 id);
extern const char * msgSearch(const char * name);
extern s32 msgWindow_Entry(const char * msg, s32 type, s16 param);
extern void msgWindow_Add(const char * msg, s32 id);
extern void msgWindow_Continue(s32 id);
extern s32 func_80c6cccc(s32 a, s32 b, f32 x, f32 y, f32 z, f32 w);
extern s32 pouchCountUseItems(void);
extern MarioWork * marioGetPtr(void);
extern void evtSetValue(EvtEntry * evt, s32 arg, s32 val);

#define S(off) (lbl_80cdf43c + (off))
#define F(off) (lbl_80cdf610[(off) >> 2])

static inline s32 selCheck(s32 id) {
    if (lbl_80f65660->entries[id].flags & 4) {
        return -1;
    } else if (lbl_80f65660->entries[id].flags & 2) {
        return lbl_80f65660->entries[id].choice;
    } else {
        return -2;
    }
}

static inline s32 selGetA(s32 id) {
    s32 idx = selCheck(id);
    return lbl_80f65660->entries[id].opts[idx].a;
}

static inline s32 selGetB(s32 id) {
    s32 idx = selCheck(id);
    return lbl_80f65660->entries[id].opts[idx].b;
}

static inline void selClose(s32 id) {
    lbl_80f65660->entries[id].flags = 0;
}

static inline void selReset(s32 id) {
    lbl_80f65660->entries[id].flags &= ~4;
    lbl_80f65660->entries[id].flags &= ~2;
}

s32 func_80c6d894(EvtEntry * evt, s32 isFirstCall);

s32 func_80c6d894(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;

    if (isFirstCall) {
        evt->work[0] = 0;
    }

    if (windowCheckID(evt->windowId) != 0) {
        return 0;
    }

    switch (evt->work[0]) {
        case 0:
            msgWindow_Add(msgSearch(S(0xe7)), evt->windowId);
            evt->work[1] = func_80c6cccc(0, 0x20, F(0x58), F(0x5c), F(0x28), F(0x20));
            evt->work[0]++;
            break;

        case 1:
            switch (selCheck(evt->work[1])) {
                case -2:
                    break;

                case -1:
                    selClose(evt->work[1]);
                    evt->work[0] = 0;
                    break;

                case 0:
                    if (lbl_80f65660->flags & 0x2000) {
                        msgWindow_Add(msgSearch(S(0xf8)), evt->windowId);
                        evt->work[0] = 5;
                    } else {
                        msgWindow_Add(msgSearch(S(0x109)), evt->windowId);
                        evt->work[2] = func_80c6cccc(1, 0, F(0x60), F(0x64), F(0x28), F(0x20));
                        evt->work[0] = 10;
                    }
                    break;

                case 1:
                    if (lbl_80f65660->flags & 0x4000) {
                        msgWindow_Add(msgSearch(S(0xf8)), evt->windowId);
                        evt->work[0] = 5;
                    } else {
                        msgWindow_Add(msgSearch(S(0x11a)), evt->windowId);
                        evt->work[2] = func_80c6cccc(2, 0, F(0x60), F(0x64), F(0x28), F(0x20));
                        evt->work[0] = 20;
                    }
                    break;

                case 2:
                    msgWindow_Add(msgSearch(S(0x12b)), evt->windowId);
                    evt->work[2] = func_80c6cccc(3, 0, F(0x60), F(0x64), F(0x28), F(0x20));
                    evt->work[0] = 30;
                    break;

                case 3:
                    if (pouchCountUseItems() > 0) {
                        msgWindow_Add(msgSearch(S(0x13c)), evt->windowId);
                        evt->work[2] = func_80c6cccc(4, 0, F(0x60), F(0x64), F(0x28), F(0x20));
                        evt->work[0] = 40;
                    } else {
                        msgWindow_Add(msgSearch(S(0x14d)), evt->windowId);
                        evt->work[0] = 5;
                    }
                    break;

                case 4:
                    msgWindow_Add(msgSearch(S(0x15e)), evt->windowId);
                    evt->work[2] = func_80c6cccc(5, 0, F(0x60), F(0x64), F(0x28), F(0x20));
                    evt->work[0] = 50;
                    break;

                case 5:
                    evtSetValue(evt, args[0], 5);
                    evtSetValue(evt, args[1], 0);
                    evtSetValue(evt, args[2], 0);
                    evtSetValue(evt, args[3], 0);
                    evtSetValue(evt, args[4], 0);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;

        case 5:
            msgWindow_Continue(evt->windowId);
            evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
            selReset(evt->work[1]);
            evt->work[0] = 1;
            break;

        case 10:
            switch (selCheck(evt->work[2])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Continue(evt->windowId);
                    evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
                    selClose(evt->work[2]);
                    selReset(evt->work[1]);
                    evt->work[0] = 1;
                    break;

                default:
                    evtSetValue(evt, args[0], 0);
                    evtSetValue(evt, args[1], selGetA(evt->work[2]));
                    evtSetValue(evt, args[2], selGetB(evt->work[2]));
                    evtSetValue(evt, args[3], 0);
                    evtSetValue(evt, args[4], 0);
                    selClose(evt->work[2]);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;

        case 20:
            switch (selCheck(evt->work[2])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Continue(evt->windowId);
                    evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
                    selClose(evt->work[2]);
                    selReset(evt->work[1]);
                    evt->work[0] = 1;
                    break;

                default:
                    if (marioGetPtr()->character == 3 && (lbl_80f65660->flags & 0x2000)) {
                        msgWindow_Add(msgSearch(S(0xf8)), evt->windowId);
                        selClose(evt->work[2]);
                        evt->work[0] = 5;
                    } else if (marioGetPtr()->character == 2 || marioGetPtr()->character == 3) {
                        msgWindow_Add(msgSearch(S(0x16f)), evt->windowId);
                        evt->work[3] = func_80c6cccc(1, 0, F(0x68), F(0x6c), F(0x70), F(0x20));
                        evt->work[0]++;
                    } else {
                        evtSetValue(evt, args[0], 1);
                        evtSetValue(evt, args[1], selGetA(evt->work[2]));
                        evtSetValue(evt, args[2], selGetB(evt->work[2]));
                        evtSetValue(evt, args[3], 0);
                        evtSetValue(evt, args[4], 0);
                        selClose(evt->work[2]);
                        selClose(evt->work[1]);
                        return 2;
                    }
                    break;
            }
            break;

        case 21:
            switch (selCheck(evt->work[3])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Add(msgSearch(S(0x16f)), evt->windowId);
                    selClose(evt->work[3]);
                    selReset(evt->work[2]);
                    evt->work[0]--;
                    break;

                default:
                    evtSetValue(evt, args[0], 1);
                    evtSetValue(evt, args[1], selGetA(evt->work[2]));
                    evtSetValue(evt, args[2], selGetB(evt->work[2]));
                    evtSetValue(evt, args[3], selGetA(evt->work[3]));
                    evtSetValue(evt, args[4], selGetB(evt->work[3]));
                    selClose(evt->work[3]);
                    selClose(evt->work[2]);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;

        case 30:
            switch (selCheck(evt->work[2])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Continue(evt->windowId);
                    evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
                    selClose(evt->work[2]);
                    selReset(evt->work[1]);
                    evt->work[0] = 1;
                    break;

                default:
                    if (selGetB(evt->work[2]) == 0xe0 &&
                        (lbl_80f65660->flags & 0x2000)) {
                        msgWindow_Add(msgSearch(S(0xf8)), evt->windowId);
                        selClose(evt->work[2]);
                        evt->work[0] = 5;
                    } else {
                        switch (selGetB(evt->work[2])) {
                            case 0xdd:
                            case 0xde:
                            case 0xe0:
                            case 0xe2:
                            case 0xe3:
                            case 0xe6:
                                msgWindow_Add(msgSearch(S(0x180)), evt->windowId);
                                evt->work[3] = func_80c6cccc(1, 0, F(0x68), F(0x6c), F(0x70), F(0x20));
                                evt->work[0]++;
                                break;

                            default:
                                evtSetValue(evt, args[0], 2);
                                evtSetValue(evt, args[1], selGetA(evt->work[2]));
                                evtSetValue(evt, args[2], selGetB(evt->work[2]));
                                evtSetValue(evt, args[3], 0);
                                evtSetValue(evt, args[4], 0);
                                selClose(evt->work[2]);
                                selClose(evt->work[1]);
                                return 2;
                        }
                    }
                    break;
            }
            break;

        case 31:
            switch (selCheck(evt->work[3])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Add(msgSearch(S(0x180)), evt->windowId);
                    selClose(evt->work[3]);
                    selReset(evt->work[2]);
                    evt->work[0]--;
                    break;

                default:
                    evtSetValue(evt, args[0], 2);
                    evtSetValue(evt, args[1], selGetA(evt->work[2]));
                    evtSetValue(evt, args[2], selGetB(evt->work[2]));
                    evtSetValue(evt, args[3], selGetA(evt->work[3]));
                    evtSetValue(evt, args[4], selGetB(evt->work[3]));
                    selClose(evt->work[3]);
                    selClose(evt->work[2]);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;

        case 40:
            switch (selCheck(evt->work[2])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Continue(evt->windowId);
                    evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
                    selClose(evt->work[2]);
                    selReset(evt->work[1]);
                    evt->work[0] = 1;
                    break;

                default:
                    if (selGetB(evt->work[2]) == 0x47 ||
                        selGetB(evt->work[2]) == 0x48) {
                        msgWindow_Add(msgSearch(S(0xf8)), evt->windowId);
                        selClose(evt->work[2]);
                        evt->work[0] = 5;
                    } else if (selGetB(evt->work[2]) == 0x46) {
                        msgWindow_Add(msgSearch(S(0x191)), evt->windowId);
                        evt->work[3] = func_80c6cccc(1, 0, F(0x68), F(0x6c), F(0x70), F(0x20));
                        evt->work[0] = 45;
                    } else {
                        evtSetValue(evt, args[0], 3);
                        evtSetValue(evt, args[1], selGetA(evt->work[2]));
                        evtSetValue(evt, args[2], selGetB(evt->work[2]));
                        evtSetValue(evt, args[3], 0);
                        evtSetValue(evt, args[4], 0);
                        selClose(evt->work[2]);
                        selClose(evt->work[1]);
                        return 2;
                    }
                    break;
            }
            break;

        case 45:
            switch (selCheck(evt->work[3])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Add(msgSearch(S(0x13c)), evt->windowId);
                    selClose(evt->work[3]);
                    selReset(evt->work[2]);
                    evt->work[0] = 40;
                    break;

                default:
                    evtSetValue(evt, args[0], 3);
                    evtSetValue(evt, args[1], selGetA(evt->work[2]));
                    evtSetValue(evt, args[2], selGetB(evt->work[2]));
                    evtSetValue(evt, args[3], selGetA(evt->work[3]));
                    evtSetValue(evt, args[4], selGetB(evt->work[3]));
                    selClose(evt->work[3]);
                    selClose(evt->work[2]);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;

        case 50:
            switch (selCheck(evt->work[2])) {
                case -2:
                    break;

                case -1:
                    msgWindow_Continue(evt->windowId);
                    evt->windowId = msgWindow_Entry(msgSearch(S(0xe7)), 0, (s16)evt->unk_188);
                    selClose(evt->work[2]);
                    selReset(evt->work[1]);
                    evt->work[0] = 1;
                    break;

                default:
                    evtSetValue(evt, args[0], 4);
                    evtSetValue(evt, args[1], selGetA(evt->work[2]));
                    evtSetValue(evt, args[2], selGetB(evt->work[2]));
                    evtSetValue(evt, args[3], 0);
                    evtSetValue(evt, args[4], 0);
                    selClose(evt->work[2]);
                    selClose(evt->work[1]);
                    return 2;
            }
            break;
    }

    return 0;
}

}
