#include <common.h>

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef struct OSAlarm OSAlarm;
typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef void (*OSAlarmHandler)(OSAlarm *alarm, OSContext *context);

struct OSAlarm {
    OSAlarmHandler handler;
    u32 tag;
    s64 fire;
    OSAlarm *prev;
    OSAlarm *next;
    s64 period;
    s64 start;
    void *userData;
};

typedef struct OSAlarmQueue {
    OSAlarm *head;
    OSAlarm *tail;
} OSAlarmQueue;

static OSAlarmQueue AlarmQueue;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern s64 __OSGetSystemTime(void);
extern s64 __OSTimeToSystemTime(s64 time);
extern void PPCMtdec(u32 val);
extern void OSLoadContext(OSContext *context);
extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void OSDisableScheduler(void);
extern void OSEnableScheduler(void);
extern void __OSReschedule(void);
extern BOOL __DVDTestAlarm(const OSAlarm *alarm);

void OSCreateAlarm(OSAlarm *alarm);
static void SetTimer(OSAlarm *alarm);
static void InsertAlarm(OSAlarm *alarm, s64 fire, OSAlarmHandler handler);
void OSSetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler);
void OSSetPeriodicAlarm(OSAlarm *alarm, s64 start, s64 period, OSAlarmHandler handler);
void OSCancelAlarm(OSAlarm *alarm);
static void DecrementerExceptionCallback(u8 exception, OSContext *context);
static void DecrementerExceptionHandler(u8 exception, OSContext *context);
BOOL func_8026f810(BOOL final);
void OSSetAlarmUserData(OSAlarm *alarm, void *userData);
void *OSGetAlarmUserData(const OSAlarm *alarm);

static void SetTimer(OSAlarm *alarm) {
    s64 delta;

    delta = alarm->fire - __OSGetSystemTime();
    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000LL) {
        PPCMtdec((u32)delta);
    } else {
        PPCMtdec(0x7FFFFFFF);
    }
}

void OSCreateAlarm(OSAlarm *alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

static void InsertAlarm(OSAlarm *alarm, s64 fire, OSAlarmHandler handler) {
    OSAlarm *next;
    OSAlarm *prev;

    if (alarm->period > 0) {
        s64 time = __OSGetSystemTime();
        fire = alarm->start;
        if (alarm->start < time) {
            fire += alarm->period * ((time - alarm->start) / alarm->period + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = AlarmQueue.head; next != NULL; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }

        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev != NULL) {
            prev->next = alarm;
        } else {
            AlarmQueue.head = alarm;
            SetTimer(alarm);
        }
        return;
    }

    alarm->next = NULL;
    prev = AlarmQueue.tail;
    AlarmQueue.tail = alarm;
    alarm->prev = prev;
    if (prev != NULL) {
        prev->next = alarm;
    } else {
        AlarmQueue.head = AlarmQueue.tail = alarm;
        SetTimer(alarm);
    }
}

void OSSetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    alarm->period = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(enabled);
}

void OSSetPeriodicAlarm(OSAlarm *alarm, s64 start, s64 period, OSAlarmHandler handler) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    alarm->period = period;
    alarm->start = __OSTimeToSystemTime(start);
    InsertAlarm(alarm, 0, handler);
    OSRestoreInterrupts(enabled);
}

void OSCancelAlarm(OSAlarm *alarm) {
    OSAlarm *next;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    if (alarm->handler == NULL) {
        OSRestoreInterrupts(enabled);
        return;
    }

    next = alarm->next;
    if (next == NULL) {
        AlarmQueue.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }

    if (alarm->prev != NULL) {
        alarm->prev->next = next;
    } else {
        AlarmQueue.head = next;
        if (next != NULL) {
            SetTimer(next);
        }
    }

    alarm->handler = NULL;
    OSRestoreInterrupts(enabled);
}

static void DecrementerExceptionCallback(u8 exception, OSContext *context) {
    OSAlarm *alarm;
    OSAlarm *next;
    OSAlarmHandler handler;
    s64 time;
    OSContext exceptionContext;
    (void)exception;

    time = __OSGetSystemTime();
    alarm = AlarmQueue.head;
    if (alarm == NULL) {
        OSLoadContext(context);
    }

    if (time < alarm->fire) {
        SetTimer(alarm);
        OSLoadContext(context);
    }

    next = alarm->next;
    AlarmQueue.head = next;
    if (next == NULL) {
        AlarmQueue.tail = NULL;
    } else {
        next->prev = NULL;
    }

    handler = alarm->handler;
    alarm->handler = NULL;
    if (alarm->period > 0) {
        InsertAlarm(alarm, 0, handler);
    }

    if (AlarmQueue.head != NULL) {
        SetTimer(AlarmQueue.head);
    }

    OSDisableScheduler();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    handler(alarm, context);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}

static asm void DecrementerExceptionHandler(register u8 exception, register OSContext *context) {
    nofralloc
    stw r0, 0x0(context)
    stw r1, 0x4(context)
    stw r2, 0x8(context)
    stmw r6, 0x18(context)
    mfspr r0, GQR1
    stw r0, 0x1A8(context)
    mfspr r0, GQR2
    stw r0, 0x1AC(context)
    mfspr r0, GQR3
    stw r0, 0x1B0(context)
    mfspr r0, GQR4
    stw r0, 0x1B4(context)
    mfspr r0, GQR5
    stw r0, 0x1B8(context)
    mfspr r0, GQR6
    stw r0, 0x1BC(context)
    mfspr r0, GQR7
    stw r0, 0x1C0(context)
    stwu r1, -0x8(r1)
    b DecrementerExceptionCallback
}

BOOL func_8026f810(BOOL final) {
    OSAlarm *alarm;
    OSAlarm *next;

    if (final) {
        alarm = AlarmQueue.head;
        next = (alarm != NULL) ? alarm->next : NULL;
        while (alarm != NULL) {
            if (!__DVDTestAlarm(alarm)) {
                OSCancelAlarm(alarm);
            }
            alarm = next;
            next = (alarm != NULL) ? alarm->next : NULL;
        }
    }
    return TRUE;
}

void OSSetAlarmUserData(OSAlarm *alarm, void *userData) {
    alarm->userData = userData;
}

void *OSGetAlarmUserData(const OSAlarm *alarm) {
    return alarm->userData;
}
