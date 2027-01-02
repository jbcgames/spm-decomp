#define OSTicksToCalendarTime OSTicksToCalendarTime_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/os.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <msl/stdio.h>
#include <msl/string.h>
#undef OSTicksToCalendarTime

extern "C" {

struct MyOSCalendarTime {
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
};

void OSTicksToCalendarTime(s64 ticks, struct MyOSCalendarTime *td);

extern EvtScriptCode lbl_80d53f58;

const char *func_80c5027c(const char *s);
s32 func_80c502e4(EvtEntry *evt, bool isFirstCall);
s32 func_80c505b8(EvtEntry *evt, bool isFirstCall);
void func_80c5064c(s32 a, s32 *b);
s32 func_80c506a8(EvtEntry *evt, bool isFirstCall);

const char *func_80c5027c(const char *s) {
    if (*(u8 *)((u8 *)marioGetPtr() + 0x38) == 1 && strcmp(s, "S_1") == 0) {
        return "S_1B";
    }
    return s;
}

s32 func_80c502e4(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    s32 mode = evtGetValue(evt, args[0]);
    const char *src = (const char *)evtGetValue(evt, args[1]);
    char buf[256];

    if (mode != 0) {
        buf[0] = '\0';
        const char *p = msgSearch(src);
        while (*p != '\0') {
            char tmp[32];
            if (*(s32 *)((u8 *)gp + 8) != 0) {
                sprintf(tmp, "%d", *p - '0');
            } else {
                sprintf(tmp, "%d", *(u16 *)p - 0x824f);
            }
            strcat(buf, tmp);
            if (*(s32 *)((u8 *)gp + 8) != 0) {
                p += 1;
            } else {
                p += 2;
            }
        }
        src = buf;
    }

    s32 val;
    sscanf(src, "%d", &val);

    s32 digits[8];
    digits[7] = val / 10000000;
    val %= 10000000;
    digits[6] = val / 1000000;
    val %= 1000000;
    digits[5] = val / 100000;
    val %= 100000;
    digits[4] = val / 10000;
    val %= 10000;
    digits[3] = val / 1000;
    val %= 1000;
    digits[2] = val / 100;
    val %= 100;
    digits[1] = val / 10;
    digits[0] = val % 10;

    mapGrpFlagOn(0, "S_no", 1);
    for (s32 i = 0; i < 8; i++) {
        sprintf(buf, "no_%d_%d", i + 1, digits[i]);
        mapGrpFlagOff(0, buf, 1);
    }
    return 2;
}

s32 func_80c505b8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *a = (const char *)evtGetValue(evt, args[0]);
    const char *b = msgSearch((const char *)evtGetValue(evt, args[1]));
    if (strcmp(a, b) == 0) {
        evtSetValue(evt, args[2], 1);
    } else {
        evtSetValue(evt, args[2], 0);
    }
    return 2;
}

void func_80c5064c(s32 a, s32 *b) {
    u8 *p = *(u8 **)(*(u8 **)b + 0xf200);
    if (a == 3) {
        EvtEntry *e = evtEntry(&lbl_80d53f58, 0, 0);
        *(s32 *)(p + 0x98) = *(s32 *)(p + 0x98) + 1;
        *(s32 *)((u8 *)e + 0x98) = *(s32 *)(p + 0x98);
    }
}

s32 func_80c506a8(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    struct MyOSCalendarTime ct;
    OSTicksToCalendarTime(OSGetTime(), &ct);
    f32 sec = (f32)(ct.hour * 3600 + ct.min * 60 + ct.sec);
    mapObjRotate("tan", 0.0f, 0.0f, 360.0f * (-sec / 60.0f / 60.0f) / 12.0f);
    mapObjRotate("tyou", 0.0f, 0.0f, 360.0f * (-sec / 60.0f) / 60.0f);
    return 0;
}

}
