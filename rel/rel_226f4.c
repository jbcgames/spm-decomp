#include <common.h>
#include <msl/string.h>

extern "C" {

typedef struct Rel24154Item {
    f32 x;
    f32 y;
    f32 z;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 speed;
    f32 angle;
    s32 timer;
    s32 animIdx;
    s64 startTime;
    s32 f30;
    u8 jumping;
    u8 pad_35[3];
    f32 grav;
    s16 jumpTimer;
    u8 pad_3e[2];
    f32 velY;
    u32 pad_44;
} Rel24154Item;

typedef struct Rel24154AnimInfo {
    char name[0x10];
    char anim[0x10];
    f32 duration;
    s32 startFrame;
    s32 frameCount;
} Rel24154AnimInfo;

typedef struct Rel24154AnimTableEntry {
    const char * name;
    const char * anim;
    f32 duration;
} Rel24154AnimTableEntry;

typedef struct Rel24154Work {
    s32 count;
    Rel24154Item * items;
    Rel24154AnimInfo anims[32];
    s32 animCount;
    Rel24154AnimTableEntry * animTable;
    s32 poses[12];
} Rel24154Work;

typedef struct SpMarioTime {
    u8 pad_00[0xf8];
    s64 time;
} SpMarioTime;

extern Rel24154Work * lbl_80dc6148;
extern char lbl_80cd4ef4[];
extern SpMarioTime * gp;

void __assert2(const char * file, s32 line, const char * cond, const char * fmt, ...);
s32 rand(void);

void func_80c67ff0(void);
void func_80c6814c(Rel24154Item * item, const char * name, const char * anim);

void func_80c67ff0(void) {
    char nameBuf[0x20];
    char animBuf[0x20];
    Rel24154AnimTableEntry * entry = lbl_80dc6148->animTable;
    s32 idx = 0;
    s32 startIdx;

    strcpy(nameBuf, lbl_80cd4ef4);
    strcpy(animBuf, lbl_80cd4ef4);
    lbl_80dc6148->animCount = -1;

    do {
        if (strcmp(entry->name, nameBuf) != 0 || strcmp(entry->anim, animBuf) != 0) {
            strcpy(nameBuf, entry->name);
            strcpy(animBuf, entry->anim);
            startIdx = idx;
            lbl_80dc6148->animCount++;
        }
        strcpy(lbl_80dc6148->anims[lbl_80dc6148->animCount].name, nameBuf);
        strcpy(lbl_80dc6148->anims[lbl_80dc6148->animCount].anim, animBuf);
        lbl_80dc6148->anims[lbl_80dc6148->animCount].startFrame = startIdx;
        lbl_80dc6148->anims[lbl_80dc6148->animCount].frameCount = (idx - startIdx) + 1;
        idx++;
        lbl_80dc6148->anims[lbl_80dc6148->animCount].duration = entry->duration;
        entry++;
    } while (entry->name != NULL);

    lbl_80dc6148->animCount++;
}

void func_80c6814c(Rel24154Item * item, const char * name, const char * anim) {
    s32 n = lbl_80dc6148->animCount;
    Rel24154Work * w = lbl_80dc6148;
    Rel24154AnimInfo * info = w->anims;
    s32 i;
    for (i = 0; i < n; i++, info++) {
        if (strcmp(info->name, name) == 0 &&
            strcmp(info->anim, anim) == 0) {
            break;
        }
    }
    if (i >= w->animCount) {
        __assert2(lbl_80cd4ef4 + 1, 0x207, lbl_80cd4ef4 + 0xa, lbl_80cd4ef4 + 0xc, name, anim);
        return;
    }
    if (item->animIdx != i) {
        item->animIdx = (s16)i;
        item->startTime = gp->time + rand();
    }
}

}
