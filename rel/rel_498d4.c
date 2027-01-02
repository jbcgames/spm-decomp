#include <common.h>
#include <msl/stdio.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel498d4AnimEntry {
    u32 f00;
    const char * name;
    u8 pad_08[0x38];
} Rel498d4AnimEntry;

extern s32 lbl_80f65ba0;
extern s32 lbl_80f65ba8;
extern u8 * lbl_80f65bac;
extern s32 lbl_80f65bb4;
extern s32 lbl_80f65bb8;
extern u8 * lbl_80f65bbc;
extern char lbl_80cf1448[];
extern const f32 lbl_80cf17b8[];
extern GXColor lbl_80cf143c;
extern GXColor lbl_80cf1440;
extern Rel498d4AnimEntry lbl_80e58370[];

void windowDispGX_System(s32 type, f32 x, f32 y, f32 w, f32 h, u8 alpha);
void FontDrawStart(void);
void FontDrawColor(GXColor col);
u16 FontGetMessageWidthLine(const char * str, s32 * outLines);
void FontDrawString(f32 x, f32 y, const char * str);
void iconDispGxCol(Mtx34 mtx, s32 flags, u16 iconId, GXColor col);
s32 irand(s32 max);
u32 spsndSFXOn(const char * name);
u8 * marioGetPtr(void);
s32 animGroupBaseAsync(const char * name, s32 unk1, s32 unk2);

s32 func_80c8f1d0(EvtEntry * entry, s32 firstCall);
void func_80c8f204(void);
s32 func_80c8f414(EvtEntry * entry, s32 firstCall);
void func_80c8f448(void);
s32 func_80c8f5f4(EvtEntry * entry, s32 firstCall);
s32 func_80c8f628(EvtEntry * entry, s32 firstCall);
s32 func_80c8f65c(void);

s32 func_80c8f1d0(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65ba0);
    return 2;
}

static inline u16 getMsgWidth(const char * str) {
    s32 lines;
    return FontGetMessageWidthLine(str, &lines);
}

void func_80c8f204(void) {
    char bufs[5][0x100];
    Mtx34 mtx;
    s32 i;

    sprintf(bufs[0], lbl_80cf1448 + 0x1da);
    sprintf(bufs[1], lbl_80cf1448 + 0x1fa);
    sprintf(bufs[2], lbl_80cf1448 + 0x213);
    sprintf(bufs[3], lbl_80cf1448 + 0x23c);
    sprintf(bufs[4], lbl_80cf1448 + 0x243);

    windowDispGX_System(
        3,
        lbl_80cf17b8[0xfc / 4],
        lbl_80cf17b8[0x60 / 4],
        lbl_80cf17b8[0x100 / 4],
        lbl_80cf17b8[0x5c / 4],
        0xff
    );

    FontDrawStart();
    FontDrawColor(lbl_80cf143c);

    for (i = 0; i < 5; i++) {
        u16 w = getMsgWidth(bufs[i]);
        s32 y = 0x5f - i * 0x1b;
        if (i >= 3) {
            y -= 0x1b;
        }
        FontDrawString((f32)(-(s32)w / 2), (f32)y, bufs[i]);
    }

    if (*(s32 *)(lbl_80f65bac + 0x1fa88) == 0) {
        PSMTXTrans(mtx, lbl_80cf17b8[0x104 / 4], lbl_80cf17b8[0x108 / 4], lbl_80cf17b8[0]);
    } else {
        PSMTXTrans(mtx, lbl_80cf17b8[0x104 / 4], lbl_80cf17b8[0x10c / 4], lbl_80cf17b8[0]);
    }
    iconDispGxCol(mtx, 4, 0xb3, lbl_80cf1440);
}

s32 func_80c8f414(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65ba8);
    return 2;
}

void func_80c8f448(void) {
    s32 r = irand(2);
    spsndSFXOn(lbl_80cf1448 + 0x24e);

    switch (*(s8 *)(marioGetPtr() + 0x38)) {
        case 1:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1448 + 0x262);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1448 + 0x278);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1448 + 0x28e);
                    break;
            }
            break;
        case 2:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1448 + 0x2a4);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1448 + 0x2ba);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1448 + 0x2d0);
                    break;
            }
            break;
        case 3:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1448 + 0x2e6);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1448 + 0x2fc);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1448 + 0x312);
                    break;
            }
            break;
        default:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1448 + 0x328);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1448 + 0x33e);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1448 + 0x354);
                    break;
            }
            break;
    }
}

s32 func_80c8f5f4(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bb4);
    return 2;
}

s32 func_80c8f628(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bb8);
    return 2;
}

static inline s32 checkAnims(void) {
    s32 i;
    if (animGroupBaseAsync(*(const char **)(lbl_80f65bbc + 0xa8), 0, 0) == 0) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (animGroupBaseAsync(lbl_80e58370[i].name, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}

s32 func_80c8f65c(void) {
    return checkAnims() ? 2 : 0;
}

}
