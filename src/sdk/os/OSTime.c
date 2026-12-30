#include <common.h>

typedef s64 OSTime;
typedef u32 OSTick;

typedef struct OSCalendarTime {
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
} OSCalendarTime;

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OS_SYSTEM_TIME (*(OSTime *)0x800030D8)

#define BIAS 0xB2575

static const s32 YearDays[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
static const s32 LeapYearDays[12] = { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 };

OSTime OSGetTime(void);
OSTick OSGetTick(void);
OSTime __OSGetSystemTime(void);
OSTime __OSTimeToSystemTime(OSTime time);
void GetDates(s32 days, OSCalendarTime *td);
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td);

asm OSTime OSGetTime(void) {
    nofralloc
loop:
    mftbu r3
    mftb r4
    mftbu r5
    cmpw r3, r5
    bne loop
    blr
}

asm OSTick OSGetTick(void) {
    nofralloc
    mftb r3
    blr
}

OSTime __OSGetSystemTime(void) {
    s32 enabled;
    OSTime *timeAdjustAddr = (OSTime *)0x800030D8;
    OSTime result;

    enabled = OSDisableInterrupts();
    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}

OSTime __OSTimeToSystemTime(OSTime time) {
    s32 enabled;
    OSTime *timeAdjustAddr = (OSTime *)0x800030D8;
    OSTime result;

    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + time;
    OSRestoreInterrupts(enabled);
    return result;
}

static inline s32 IsLeapYear(s32 year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static inline s32 GetLeapDays(s32 year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

void GetDates(s32 days, OSCalendarTime *td) {
    s32 year;
    s32 n;
    s32 month;
    const s32 *mdays;

    td->wday = (days + 6) % 7;

    for (year = days / 365; days < (n = year * 365 + GetLeapDays(year)); year--) {
    }

    days -= n;
    td->year = year;
    td->yday = days;

    mdays = IsLeapYear(year) ? LeapYearDays : YearDays;
    for (month = 12; days < mdays[--month];) {
    }
    td->mon = month;
    td->mday = days - mdays[month] + 1;
}

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td) {
    s32 days;
    s32 secs;
    OSTime d;

    d = ticks % (OSTime)OS_TIMER_CLOCK;
    if (d < 0) {
        d += (OSTime)OS_TIMER_CLOCK;
    }
    td->usec = (s32)((d * 8) / (OS_TIMER_CLOCK / 125000) % 1000);
    td->msec = (s32)(d / (OS_TIMER_CLOCK / 1000) % 1000);

    ticks -= d;
    days = (s32)(ticks / (OSTime)OS_TIMER_CLOCK / 86400 + BIAS);
    secs = (s32)(ticks / (OSTime)OS_TIMER_CLOCK % 86400);
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }

    GetDates(days, td);

    td->hour = secs / 60 / 60;
    td->min = (secs / 60) % 60;
    td->sec = secs % 60;
}
