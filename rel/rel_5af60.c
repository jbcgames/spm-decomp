#include <common.h>
#include <msl/stdio.h>
#define PSVECAdd _unused_PSVECAdd
#include <wii/mtx.h>
#undef PSVECAdd
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel5af60Work {
    u8 pad_00[0x0c];
    s32 idx;
    u8 pad_10[0x20];
    s32 floor;
} Rel5af60Work;

typedef struct MapWorkEntry {
    u8 pad_00[0x94];
    void * f94;
    u32 pad_98;
    void * f9c;
    u8 pad_a0[0x104];
} MapWorkEntry;

typedef struct MapDataEntry {
    u32 unk_00;
    const char * f04;
} MapDataEntry;

extern Rel5af60Work * lbl_80f65bd0;
extern char lbl_80cf2eec[];

extern Vec3 lbl_80cf2e80;
extern Vec3 lbl_80cf2e8c;
extern Vec3 lbl_80cf2e98;
extern Vec3 lbl_80cf2ea4;
extern Vec3 lbl_80cf2eb0;
extern Vec3 lbl_80cf2ebc;
extern Vec3 lbl_80cf2ec8;

void * func_80083aa4(void);
void * mapGetWork(void);
void __memFree(s32 heap, void * ptr);
void mapUnLoad(void);
void func_8004e608(s32);
void camUnloadRoad(void);
void func_8004e0d4(void);
void mobjReset(s32);
u32 * camGetPtr(s32 id);
MapDataEntry * mapDataPtr(const char * name);
s32 mapLoad(const char * name);
const char * getMapdataDvdRoot(void);
s32 DVDConvertPathToEntrynum(const char * path);
s32 func_8004e10c(const char * path, s32 idx);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void effSpmConfetti(s32 type, s32 param, f32 x, f32 y, f32 z);

s32 func_80ca085c(EvtEntry * entry, s32 firstCall);
s32 func_80ca0c7c(EvtEntry * entry);

static inline const char * getFloorMapName(void) {
    switch (lbl_80f65bd0->floor) {
        case 0x15:
            return lbl_80cf2eec + 0x18c;
        case 0x29:
            return lbl_80cf2eec + 0x193;
        case 0x3d:
            return lbl_80cf2eec + 0x19a;
        case 0x51:
            return lbl_80cf2eec + 0x1a1;
        default:
            return NULL;
    }
}

s32 func_80ca085c(EvtEntry * entry, s32 firstCall) {
    char buf1[0x100];
    char buf2[0x100];
    s32 * statePtr = (s32 *)((u8 *)entry + 0x74);

    if (firstCall) {
        switch (lbl_80f65bd0->floor) {
            default:
                return 2;
            case 0x15:
            case 0x29:
            case 0x3d:
            case 0x51:
                *statePtr = 0;
                break;
        }
    }

    switch (*statePtr) {
        case 0: {
            (*statePtr)++;
            if (func_80083aa4() == NULL) {
                MapWorkEntry * wp = (MapWorkEntry *)mapGetWork();
                s32 i;
                for (i = 0; i < *(s32 *)wp; i++) {
                    if (wp[i].f94 != NULL) {
                        __memFree(1, wp[i].f94);
                        wp[i].f94 = NULL;
                    }
                    if (wp[i].f9c != NULL) {
                        __memFree(1, wp[i].f9c);
                        wp[i].f9c = NULL;
                    }
                }
            } else {
                __memFree(1, func_80083aa4());
            }
            mapUnLoad();
            func_8004e608(-1);
            camUnloadRoad();
            func_8004e0d4();
            mobjReset(0);
            *camGetPtr(5) |= 0x40000;
            break;
        }
        case 1: {
            if (mapLoad(mapDataPtr(getFloorMapName())->f04) == 0) {
                break;
            }
            (*statePtr)++;
        }
        case 2: {
            const char * name = getFloorMapName();
            sprintf(buf1, lbl_80cf2eec + 0x1a8, getMapdataDvdRoot(), name);
            if (DVDConvertPathToEntrynum(buf1) != -1) {
                *statePtr += 3;
            } else {
                (*statePtr)++;
            }
            break;
        }
        case 3: {
            (*statePtr)++;
            lbl_80f65bd0->idx = 0;
            break;
        }
        case 4: {
            MapDataEntry * md = mapDataPtr(getFloorMapName());
            sprintf(buf2, lbl_80cf2eec + 0x1b2, md->f04, lbl_80f65bd0->idx);
            if (func_8004e10c(buf2, lbl_80f65bd0->idx) == 0) {
                break;
            }
            lbl_80f65bd0->idx++;
            if (lbl_80f65bd0->idx < 0x12) {
                break;
            }
            (*statePtr)++;
        }
        case 5: {
            *camGetPtr(5) &= ~0x40000;
            return 2;
        }
    }

    return 0;
}

s32 func_80ca0c7c(EvtEntry * entry) {
    Vec3 pos;
    Vec3 out;
    Vec3 off;
    EvtScriptCode * args = entry->pCurData;
    s32 n = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);

    pos.x = x;
    pos.y = y;
    pos.z = z;

    if (n > 7) {
        Vec3 tmp = lbl_80cf2e80;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 5) {
        Vec3 tmp = lbl_80cf2e8c;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 4) {
        Vec3 tmp = lbl_80cf2e98;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 3) {
        Vec3 tmp = lbl_80cf2ea4;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 2) {
        Vec3 tmp = lbl_80cf2eb0;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 1) {
        Vec3 tmp = lbl_80cf2ebc;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }
    if (n > 0) {
        Vec3 tmp = lbl_80cf2ec8;
        off.x = tmp.x;
        off.y = tmp.y;
        off.z = tmp.z;
        PSVECAdd(&pos, &off, &out);
        effSpmConfetti(2, 0x78, out.x, out.y, out.z);
    }

    return 2;
}

}
