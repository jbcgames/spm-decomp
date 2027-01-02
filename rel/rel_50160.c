#define PSMTXConcat _unused_PSMTXConcat
#define OSTicksToCalendarTime _unused_OSTicksToCalendarTime
#include <common.h>
#include <msl/stdio.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXConcat
#undef OSTicksToCalendarTime

extern "C" {

typedef struct Rel50160CalTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
} Rel50160CalTime;

typedef struct Rel50160Evt {
    u8 pad_00[0x14];
    s32 * lwData;
} Rel50160Evt;

extern u8 * lbl_80f65bbc;
extern s32 lbl_80f65bb0;
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];
extern GXColor lbl_80cf1e10;
extern GXColor lbl_80cf1e14;
extern GXColor lbl_80cf1e18;
extern GXColor lbl_80cf1e1c;
extern GXColor lbl_80cf1e20;
u32 __OSBusClock : 0x800000F8;

void windowDispGX_System(s32 id, u8 alpha, f32 x, f32 y, f32 w, f32 h);
void FontDrawStart(void);
void FontDrawColor(GXColor col);
void FontDrawString(f32 x, f32 y, const char * str);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void iconDispGxCol(Mtx34 mtx, u16 flags, u16 iconId, GXColor col);
void iconNumberDispGx(Mtx34 mtx, s32 num, s32 digits, s32 align, GXColor col, s32 p6);
void OSTicksToCalendarTime(s64 ticks, Rel50160CalTime * cal);
s32 func_80ca3b4c(void * p1);
void evtSetValue(Rel50160Evt * evt, s32 var, s32 val);

void func_80c95a5c(s32 camId, void * param);
s32 func_80c95f10(Rel50160Evt * evt, s32 isFirstCall);

void func_80c95a5c(s32 camId, void * param) {
    u8 * w = lbl_80f65bbc;
    (void)camId;
    (void)param;

    if (w != NULL) {
        char buf[0x100];
        Mtx34 mTrans;
        Mtx34 mScale;
        Rel50160CalTime cal;
        GXColor col = lbl_80cf1e10;
        f32 x;
        f32 y;

        windowDispGX_System(
            3, 0xff,
            lbl_80cf2248[0x130 / 4] + *(f32 *)(w + 0x7138),
            lbl_80cf2248[0xd0 / 4],
            lbl_80cf2248[0x134 / 4],
            lbl_80cf2248[0x3c / 4]
        );

        x = lbl_80cf2248[0xa0 / 4] + *(f32 *)(lbl_80f65bbc + 0x7138);
        y = lbl_80cf2248[0x138 / 4];

        FontDrawStart();
        FontDrawColor(lbl_80cf1e14);
        sprintf(buf, lbl_80cf1e34 + 0x35c);
        FontDrawString(x, lbl_80cf2248[0x13c / 4] + y, buf);

        PSMTXTrans(mTrans, lbl_80cf2248[0x140 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        PSMTXScale(mScale, lbl_80cf2248[0x5c / 4], lbl_80cf2248[0x5c / 4], lbl_80cf2248[0x5c / 4]);
        PSMTXConcat(mTrans, mScale, mTrans);
        iconDispGxCol(mTrans, 0x10, 0x15e, col);

        OSTicksToCalendarTime((s64)(*(f32 *)(lbl_80f65bbc + 0x14)) * (s64)(__OSBusClock / 4), &cal);

        PSMTXTrans(mTrans, lbl_80cf2248[0x40 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, cal.min, 2, 3, col, 0);

        PSMTXTrans(mTrans, lbl_80cf2248[0x144 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconDispGxCol(mTrans, 0x10, 0x15d, col);

        PSMTXTrans(mTrans, lbl_80cf2248[0x148 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, cal.sec, 2, 3, col, 0);

        PSMTXTrans(mTrans, lbl_80cf2248[0xf0 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, *(s32 *)(w + 0x94), 6, 1, col, 0);

        y -= lbl_80cf2248[0x78 / 4];

        FontDrawStart();
        FontDrawColor(lbl_80cf1e18);
        sprintf(buf, lbl_80cf1e34 + 0x363);
        FontDrawString(x, lbl_80cf2248[0x13c / 4] + y, buf);

        PSMTXTrans(mTrans, lbl_80cf2248[0xf0 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, *(s32 *)(w + 0x90), 6, 1, col, 0);

        y -= lbl_80cf2248[0x78 / 4];
        sprintf(buf, lbl_80cf1e34 + 0x36c);

        FontDrawStart();
        FontDrawColor(lbl_80cf1e1c);
        FontDrawString(x, lbl_80cf2248[0x13c / 4] + y, buf);

        PSMTXTrans(mTrans, lbl_80cf2248[0xd0 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, func_80ca3b4c(w + 0xc4), 1, 1, col, 0);

        PSMTXTrans(mTrans, lbl_80cf2248[0xf0 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, *(s32 *)(w + 0x98), 6, 1, col, 0);

        y -= lbl_80cf2248[0x78 / 4];

        FontDrawStart();
        FontDrawColor(lbl_80cf1e20);
        sprintf(buf, lbl_80cf1e34 + 0x373);
        FontDrawString(x, lbl_80cf2248[0x13c / 4] + y, buf);

        PSMTXTrans(mTrans, lbl_80cf2248[0xf0 / 4] + x, y, lbl_80cf2248[0x0c / 4]);
        iconNumberDispGx(mTrans, *(s32 *)(w + 0x9c), 6, 1, col, 0);
    }
}

s32 func_80c95f10(Rel50160Evt * evt, s32 isFirstCall) {
    (void)isFirstCall;
    evtSetValue(evt, evt->lwData[0], lbl_80f65bb0);
    return 2;
}

}
