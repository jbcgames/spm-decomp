#include <common.h>

extern "C" {

typedef struct EvtEntry {
    u8 pad_00[0x14];
    s32 * pCurData;      // 0x14
    u8 pad_18[0x5c];
    u32 work;            // 0x74
} EvtEntry;

typedef struct EntryItem {
    const char * a;      // 0x00
    const char * b;      // 0x04
    f32 t;               // 0x08
} EntryItem;

typedef struct Work22944 {
    u32 count;           // 0x000
    void * buf;          // 0x004
    u8 pad_08[0x584];
    EntryItem * items;   // 0x58c
    s32 poseIds[12];     // 0x590
    u8 pad_5c0[0x50];
} Work22944;

extern Work22944 * lbl_80dc6148;
extern const char * lbl_80dc6150[];
extern char lbl_80cd4ef4[];
extern const f32 lbl_80cd4fd0[];

#define F(off) (lbl_80cd4fd0[(off) >> 2])

void * __memAlloc(s32 heap, u32 size);
void * memset(void * dst, s32 val, u32 size);
s32 animGroupBaseAsync(const char * name, s32 a, s32 b);
s32 animPoseEntry(const char * name, s32 a);
void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);
void evtSetValue(EvtEntry * evt, s32 expr, s32 val);

s32 func_80c68240(EvtEntry * evt, s32 isFirstCall);

s32 func_80c68240(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    s32 n = 0;

    if (isFirstCall) {
        lbl_80dc6148 = (Work22944 *)__memAlloc(1, 0x610);
        memset(lbl_80dc6148, 0, 0x610);
        evt->work = 0;
    }

    if (!animGroupBaseAsync(lbl_80dc6150[evt->work], 0, 0)) {
        return 0;
    }

    lbl_80dc6148->poseIds[evt->work] = animPoseEntry(lbl_80dc6150[evt->work], 0);
    evt->work++;
    if (evt->work < 12) {
        return 0;
    }

    lbl_80dc6148->count = 100;
    lbl_80dc6148->buf = __memAlloc(1, lbl_80dc6148->count * 0x48);
    memset(lbl_80dc6148->buf, 0, lbl_80dc6148->count * 0x48);

    lbl_80dc6148->items = (EntryItem *)__memAlloc(1, 0x900);
    memset(lbl_80dc6148->items, 0, 0x900);

    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x28;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x34;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x3c;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x28;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x34;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x3c;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x48;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x50;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 10; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x58;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x30;
        lbl_80dc6148->items[n].t = F(0x04) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x48;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x50;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }
    for (s32 i = 0; i < 12; i++) {
        lbl_80dc6148->items[n].a = lbl_80cd4ef4 + 0x58;
        lbl_80dc6148->items[n].b = lbl_80cd4ef4 + 0x44;
        lbl_80dc6148->items[n].t = F(0x08) * (f32)i;
        n++;
    }

    lbl_80dc6148->items[n].a = NULL;
    if (n >= 0xc0) {
        __assert2(lbl_80cd4ef4 + 0x01, 0x283, lbl_80cd4ef4 + 0x60, lbl_80cd4ef4 + 0x6a);
    }

    evtSetValue(evt, args[0], (s32)lbl_80dc6148->items);
    return 2;
}

}
