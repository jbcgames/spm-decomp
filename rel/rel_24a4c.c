#include <common.h>
#define PSMTXConcat _unused_PSMTXConcat
#include <wii/mtx.h>
#undef PSMTXConcat

extern "C" {
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    s32 f20;
    s32 f24;
    u8 pad28[0x8];
    s32 f30;
    u8 f34;
    u8 pad35[0x13];
} Entry48;

typedef struct {
    s32 count;
    Entry48 * entries;
    u8 pad08[0x10];
    char names[32][0x2c];
    u8 pad598[0x10];
    s32 animIds[6];
} Work24a4c;

typedef struct {
    u32 flags;
    u8 pad04[0x8];
    Mtx34 * mtx;
    u8 pad10[0x4];
    f32 angle;
    u8 pad18[0x8];
} ExtPose;

typedef struct {
    u8 pad00[0x14];
    s32 * pCurData;
    u8 pad18[0x5c];
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
} EvtEntry24a4c;

typedef struct {
    u8 pad000[0x2a0];
    Vec3 pos;
} Npc24a4c;

extern Work24a4c * lbl_80dc6148;
extern char lbl_80cd4ef4[];
extern const f32 lbl_80cd4fd0[];

void extLoadRenderMode(void);
void extLoadVertex(void);
void extLoadTexture(void);
void extLoadTev(void);
void extDraw(void);
void extLoadTextureExit(void);
ExtPose * extGetPosePtr(void);
void animPoseSetAnim(s32 id, const char * name, s32 flag);
void animPoseMain(s32 id);
void animPoseDrawMtx(s32 id, Mtx34 * mtx, s32 flag, f32 rot, f32 scale);
f32 reviseAngle(f32 angle);
s32 strcmp(const char * a, const char * b);
void dispEntry(s32 camId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);
s32 irand(s32 max);
f32 frand(f32 max);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
Npc24a4c * npcNameToPtr(const char * name);
void * func_80094e44(s32 type, f32 x, f32 y, f32 z);
void func_80095288(void * eff, u8 alpha);
s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
f32 intplGetValue(s32 mode, f32 min, f32 max, s32 progress, s32 maxProgress);
void effDelete(void * eff);
void func_8023b38c(s32 sfxId, s32 time);
s32 evtGetValue(EvtEntry24a4c * entry, s32 expr);
s32 func_800ab978(s32 val);
s32 func_800ab9f8(s32 id);
s32 spsndSFXOn(const char * name);

s32 func_80c6a348(void);
void func_80c6a384(s32 camId, void * param);
void func_80c6a564(void);
s32 func_80c6a584(EvtEntry24a4c * entry, s32 firstCall);
s32 func_80c6a704(EvtEntry24a4c * entry, s32 firstCall);
s32 func_80c6a8e0(EvtEntry24a4c * entry, s32 firstCall);
const char * func_80c6a96c(const char * name);

s32 func_80c6a348(void) {
    Entry48 * e = lbl_80dc6148->entries;
    s32 i = 0;
    while (i < lbl_80dc6148->count) {
        e->f04 = e->f10;
        i++;
        e++;
    }
    return 2;
}

void func_80c6a384(s32 camId, void * param) {
    (void)camId;
    (void)param;
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    extLoadTextureExit();

    s32 i;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            animPoseSetAnim(lbl_80dc6148->animIds[i], lbl_80cd4ef4 + 0x44, 0);
        } else {
            animPoseSetAnim(lbl_80dc6148->animIds[i], lbl_80cd4ef4 + 0x30, 0);
        }
        animPoseMain(lbl_80dc6148->animIds[i]);
    }

    Entry48 * e;
    ExtPose * pose = extGetPosePtr();
    e = lbl_80dc6148->entries;
    for (i = 0; i < lbl_80dc6148->count; i++, pose++, e++) {
        if (!(pose->flags & 1)) {
            f32 ang = reviseAngle(pose->angle);
            if (ang > lbl_80cd4fd0[25] && ang <= lbl_80cd4fd0[26]) {
                Mtx34 mtx;
                PSMTXScale(mtx, lbl_80cd4fd0[24], lbl_80cd4fd0[24], lbl_80cd4fd0[27]);
                PSMTXConcat(*pose->mtx, mtx, *pose->mtx);
            }
            Work24a4c * wp = lbl_80dc6148;
            if (strcmp(wp->names[e->f24], lbl_80cd4ef4 + 0x44) == 0) {
                animPoseDrawMtx(wp->animIds[e->f30], pose->mtx, 2, lbl_80cd4fd0[0], lbl_80cd4fd0[1]);
            } else {
                animPoseDrawMtx(wp->animIds[e->f30 + 3], pose->mtx, 2, lbl_80cd4fd0[0], lbl_80cd4fd0[1]);
            }
        }
    }
}

void func_80c6a564(void) {
    dispEntry(9, 7, lbl_80cd4fd0[0], func_80c6a384, 0);
}

s32 func_80c6a584(EvtEntry24a4c * entry, s32 firstCall) {
    Entry48 * e;
    s32 i;
    s32 done;
    if (firstCall) {
        entry->f74 = 0;
    }
    switch (entry->f74) {
        case 0:
            extGetPosePtr();
            e = lbl_80dc6148->entries;
            for (i = 0; i < lbl_80dc6148->count; i++, e++) {
                e->f0c = lbl_80cd4fd0[28];
                e->f20 = irand(0x3c);
                e->f1c = angleABf(e->f00, e->f08, e->f0c, e->f14);
                e->f18 = lbl_80cd4fd0[2] + frand(lbl_80cd4fd0[17]);
                e->f34 = 0;
                e->f04 = e->f10;
            }
            entry->f74 = 1;
            break;
        case 1:
            done = 0;
            extGetPosePtr();
            e = lbl_80dc6148->entries;
            for (i = 0; i < lbl_80dc6148->count; i++, e++) {
                if (distABf(e->f00, e->f08, e->f0c, e->f14) <= e->f18) {
                    done++;
                }
            }
            if (done >= lbl_80dc6148->count) {
                return 2;
            }
            break;
    }
    return 0;
}

s32 func_80c6a704(EvtEntry24a4c * entry, s32 firstCall) {
    void * eff;
    Npc24a4c * npc = npcNameToPtr(lbl_80cd4ef4 + 0x74);
    if (firstCall) {
        eff = func_80094e44(5, npc->pos.x, lbl_80cd4fd0[29] + npc->pos.y, lbl_80cd4fd0[14] + npc->pos.z);
        func_80095288(eff, 0);
        entry->f74 = (s32)eff;
        entry->f78 = 0;
        entry->f7c = 0;
        entry->f80 = spsndSFXOn_3D(lbl_80cd4ef4 + 0x79, &npc->pos);
    }
    eff = (void *)entry->f74;
    switch (entry->f78) {
        case 0:
            func_80095288(eff, (u8)(s32)intplGetValue(0xb, lbl_80cd4fd0[0], lbl_80cd4fd0[30], entry->f7c, 0x1e));
            entry->f7c++;
            if (entry->f7c > 0x1e) {
                entry->f7c = 0;
                entry->f78++;
            }
            break;
        case 1:
            entry->f7c++;
            if (entry->f7c > 0x78) {
                entry->f78++;
                entry->f7c = 0;
            }
            break;
        case 2:
            func_80095288(eff, (u8)(s32)intplGetValue(0xb, lbl_80cd4fd0[30], lbl_80cd4fd0[0], entry->f7c, 0x1e));
            entry->f7c++;
            if (entry->f7c > 0x1e) {
                effDelete(eff);
                func_8023b38c(entry->f80, 1000);
                return 2;
            }
            break;
    }
    return 0;
}

s32 func_80c6a8e0(EvtEntry24a4c * entry, s32 firstCall) {
    s32 val = evtGetValue(entry, entry->pCurData[0]);
    if (firstCall) {
        entry->f74 = func_800ab978(val);
    }
    if (!func_800ab9f8(entry->f74)) {
        return 0;
    }
    spsndSFXOn(lbl_80cd4ef4 + 0x8c);
    spsndSFXOn(lbl_80cd4ef4 + 0xa4);
    spsndSFXOn(lbl_80cd4ef4 + 0xba);
    return 2;
}

const char * func_80c6a96c(const char * name) {
    if (strcmp(name, lbl_80cd4ef4 + 0x44) == 0) {
        return lbl_80cd4ef4 + 0xc8;
    }
    if (strcmp(name, lbl_80cd4ef4 + 0xd2) != 0) {
        return name;
    }
    return lbl_80cd4ef4 + 0xcd;
}

}
