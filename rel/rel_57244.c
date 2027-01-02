#define PSMTXConcat _unused_PSMTXConcat
#define OSTicksToCalendarTime _unused_OSTicksToCalendarTime
#include <common.h>
#include <msl/stdio.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef PSMTXConcat
#undef OSTicksToCalendarTime

extern "C" {

typedef struct Rel57244CalTime {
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
} Rel57244CalTime;

extern u8 * lbl_80f65bcc;
extern const f32 lbl_80cf2810[];
extern const char lbl_80cf25bc[];
extern GXColor lbl_80cf25a0;
extern GXColor lbl_80cf25a4;
extern GXColor lbl_80cf25a8;
extern GXColor lbl_80cf25ac;
extern GXColor lbl_80cf25b0;
u32 __OSBusClock : 0x800000F8;

void windowDispGX_System(s32 id, u8 alpha, f32 x, f32 y, f32 w, f32 h);
void FontDrawStart(void);
void FontDrawColor(GXColor col);
void FontDrawString(f32 x, f32 y, const char * str);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void iconDispGxCol(Mtx34 mtx, u16 flags, u16 iconId, GXColor col);
void iconNumberDispGx(Mtx34 mtx, s32 num, s32 digits, s32 align, GXColor col, s32 p6);
void OSTicksToCalendarTime(s64 ticks, Rel57244CalTime * cal);
s32 func_80ca3b4c(void * p1);

void func_80c9cb40(s32 camId, void * param);

void func_80c9cb40(s32 camId, void * param) {
    char buf[0x100];
    Mtx34 mTrans;
    Mtx34 mScale;
    Rel57244CalTime cal;
    GXColor col = lbl_80cf25a0;
    u8 * w = lbl_80f65bcc;
    f32 x;
    f32 y;
    (void)camId;
    (void)param;

    windowDispGX_System(
        3, 0xff,
        lbl_80cf2810[0xc8 / 4] + *(f32 *)(w + 0xb54),
        lbl_80cf2810[0x9c / 4],
        lbl_80cf2810[0xcc / 4],
        lbl_80cf2810[0x98 / 4]
    );

    x = lbl_80cf2810[0xd0 / 4];
    y = lbl_80cf2810[0xd4 / 4];

    FontDrawStart();
    FontDrawColor(lbl_80cf25a4);
    sprintf(buf, lbl_80cf25bc + 0x1f9);
    FontDrawString(x + *(f32 *)(w + 0xb54), lbl_80cf2810[0xa8 / 4] + y, buf);

    PSMTXTrans(mTrans, lbl_80cf2810[0xd8 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    PSMTXScale(mScale, lbl_80cf2810[0x54 / 4], lbl_80cf2810[0x54 / 4], lbl_80cf2810[0x54 / 4]);
    PSMTXConcat(mTrans, mScale, mTrans);
    iconDispGxCol(mTrans, 0x10, 0x15e, col);

    OSTicksToCalendarTime(
        (s64)(*(f32 *)(lbl_80f65bcc + 0x40)) * (s64)(__OSBusClock / 4),
        &cal
    );

    PSMTXTrans(mTrans, lbl_80cf2810[0x34 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, cal.min, 2, 3, col, 0);

    PSMTXTrans(mTrans, lbl_80cf2810[0xdc / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconDispGxCol(mTrans, 0x10, 0x15d, col);

    PSMTXTrans(mTrans, lbl_80cf2810[0xe0 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, cal.sec, 2, 3, col, 0);

    PSMTXTrans(mTrans, lbl_80cf2810[0x98 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, *(s32 *)(w + 0xb40), 6, 1, col, 0);

    y -= lbl_80cf2810[0xe4 / 4];

    FontDrawStart();
    FontDrawColor(lbl_80cf25a8);
    sprintf(buf, lbl_80cf25bc + 0x200, *(s32 *)(lbl_80f65bcc + 0x48));
    FontDrawString(x + *(f32 *)(w + 0xb54), lbl_80cf2810[0xa8 / 4] + y, buf);

    PSMTXTrans(mTrans, lbl_80cf2810[0x98 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, *(s32 *)(w + 0xb44), 6, 1, col, 0);

    y -= lbl_80cf2810[0xe4 / 4];
    sprintf(buf, lbl_80cf25bc + 0x216);

    FontDrawStart();
    FontDrawColor(lbl_80cf25ac);
    FontDrawString(x + *(f32 *)(w + 0xb54), lbl_80cf2810[0xa8 / 4] + y, buf);

    PSMTXTrans(mTrans, lbl_80cf2810[0x9c / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, func_80ca3b4c(lbl_80f65bcc + 0x910), 1, 1, col, 0);

    PSMTXTrans(mTrans, lbl_80cf2810[0x98 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, *(s32 *)(w + 0xb48), 6, 1, col, 0);

    y -= lbl_80cf2810[0xe4 / 4];

    PSMTXTrans(mTrans, lbl_80cf2810[0x98 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, *(s32 *)(w + 0xb4c), 6, 1, col, 0);

    y -= lbl_80cf2810[0xe4 / 4];

    FontDrawStart();
    FontDrawColor(lbl_80cf25b0);
    sprintf(buf, lbl_80cf25bc + 0x21d);
    FontDrawString(x + *(f32 *)(w + 0xb54), lbl_80cf2810[0xa8 / 4] + y, buf);

    PSMTXTrans(mTrans, lbl_80cf2810[0x98 / 4] + x + *(f32 *)(w + 0xb54), y, lbl_80cf2810[0x10 / 4]);
    iconNumberDispGx(mTrans, *(s32 *)(w + 0xb50), 6, 1, col, 0);
}

}
