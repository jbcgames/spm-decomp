#include <common.h>

extern "C" {

typedef struct {
    u8 pad00[0x14];
    s32 * pCurData;
} EvtEntry250E0;

typedef struct {
    u8 pad00[0x44];
    char mapName[32];
} Gp250E0;

typedef struct {
    u8 pad00[0x38];
    u8 charId;
} Mario250E0;

typedef struct {
    const char * mapName;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} SammerDef;

extern Gp250E0 * gp;
extern SammerDef sammerDefsCh6[30];
extern SammerDef sammerDefsEndgame[100];
extern SammerDef * lbl_80f65648;
extern char lbl_80cd4ef4[];

s32 evtGetValue(EvtEntry250E0 * entry, s32 expr);
void evtSetValue(EvtEntry250E0 * entry, s32 expr, s32 val);
s32 strcmp(const char * a, const char * b);
Mario250E0 * marioGetPtr(void);

s32 func_80c6a9dc(EvtEntry250E0 * entry);
const char * func_80c6ada0(const char * name);
const char * func_80c6adf4(const char * name);

s32 func_80c6a9dc(EvtEntry250E0 * entry) {
    s32 * args = entry->pCurData;
    s32 req;
    u32 i;
    switch (evtGetValue(entry, args[0])) {
        case 0:
            if (evtGetValue(entry, (s32)0xf5de0180) < 0x1a5) {
                const char * mapName = gp->mapName;
                SammerDef * def = sammerDefsCh6;
                for (i = 0; i < 30; i++, def++) {
                    if (strcmp(mapName, def->mapName) == 0) {
                        break;
                    }
                }
                lbl_80f65648 = NULL;
                if (i < 30) {
                    lbl_80f65648 = &sammerDefsCh6[i];
                }
                evtSetValue(entry, args[1], (s32)lbl_80f65648);
                if (sammerDefsCh6[i].f10 > evtGetValue(entry, (s32)0xf5de0180)) {
                    evtSetValue(entry, args[2], 0);
                } else {
                    evtSetValue(entry, args[2], 1);
                }
            } else {
                SammerDef * def = sammerDefsEndgame;
                const char * mapName = gp->mapName;
                for (i = 0; i < 100; i++, def++) {
                    if (strcmp(mapName, def->mapName) == 0) {
                        break;
                    }
                }
                lbl_80f65648 = NULL;
                if (i < 100) {
                    lbl_80f65648 = &sammerDefsEndgame[i];
                }
                evtSetValue(entry, args[1], (s32)lbl_80f65648);
                if (sammerDefsEndgame[i].f08 > evtGetValue(entry, (s32)0xf70f2e81)) {
                    evtSetValue(entry, args[2], 0);
                } else {
                    evtSetValue(entry, args[2], 1);
                }
            }
            break;
        case 1:
            if (lbl_80f65648 != NULL) {
                evtSetValue(entry, args[1], lbl_80f65648->f08);
            }
            break;
        case 2:
            if (lbl_80f65648 != NULL) {
                evtSetValue(entry, args[1], lbl_80f65648->f14);
                evtSetValue(entry, args[2], lbl_80f65648->f18);
                evtSetValue(entry, args[3], lbl_80f65648->f1c);
                evtSetValue(entry, args[4], lbl_80f65648->f20);
                evtSetValue(entry, args[5], lbl_80f65648->f24);
            }
            break;
        case 3:
            if (lbl_80f65648 != NULL) {
                if (evtGetValue(entry, (s32)0xf5de0180) < 0x1a5) {
                    req = lbl_80f65648->f10;
                    if (req != 0 && evtGetValue(entry, (s32)0xf5de0180) < req) {
                        evtSetValue(entry, (s32)0xf5de0180, req);
                    }
                } else {
                    evtSetValue(entry, (s32)0xf70f2e81, lbl_80f65648->f08);
                }
            }
            break;
        case 4:
            if (lbl_80f65648 != NULL) {
                evtSetValue(entry, args[1], lbl_80f65648->f04);
            }
            break;
        case 5:
            if (lbl_80f65648 != NULL) {
                evtSetValue(entry, args[1], lbl_80f65648[-2].f08);
                evtSetValue(entry, args[2], lbl_80f65648[-1].f08);
            }
            break;
        case 6:
            if (lbl_80f65648 != NULL) {
                if (evtGetValue(entry, (s32)0xf5de0180) < 0x1a5) {
                    req = lbl_80f65648->f0c;
                    if (req != 0 && evtGetValue(entry, (s32)0xf5de0180) < req) {
                        evtSetValue(entry, (s32)0xf5de0180, req);
                    }
                }
            }
            break;
    }
    return 2;
}

const char * func_80c6ada0(const char * name) {
    if (strcmp(name, lbl_80cd4ef4 + 0x44) != 0) {
        return name;
    }
    return lbl_80cd4ef4 + 0xd6;
}

const char * func_80c6adf4(const char * name) {
    if ((s32)marioGetPtr()->charId == 1 && strcmp(name, lbl_80cd4ef4 + 0x44) == 0) {
        return lbl_80cd4ef4 + 0xd6;
    }
    return name;
}

}
