typedef unsigned char UINT8;
typedef signed char INT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
#include <msl/stdarg.h>

typedef UINT8 BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    void (*init)(UINT8 btu_task_id, UINT8 hci_task_id, UINT16 msg_evt);
    void (*open)(void *p_cfg);
    void (*close)(void);
    void (*send)(BT_HDR *p_msg);
} tHCISU_IF;

typedef struct {
    u8 data[0x30];
} OSAlarm;

extern const tHCISU_IF *lbl_805af048;
extern void *lbl_805af04c;
extern UINT8 lbl_805af050;
extern void (*lbl_805af054)(int);
extern int lbl_805ae508;
extern char lbl_805ae558[4];
extern u8 lbl_805ae560[8];
extern const tHCISU_IF lbl_803f2d80;
extern char lbl_805984e0[];
extern UINT8 lbl_80598cc0[0x1000];
extern OSAlarm lbl_80599cc0;

extern void GKI_freebuf(void *p_buf);
extern void GKI_send_msg(UINT8 task_id, UINT8 mbox, void *msg);
extern void RFCOMM_Init(void);
extern void GAP_Init(void);
extern void HID_DevInit(void);
extern void HID_HostInit(void);
extern int vsprintf(char *s, const char *format, va_list arg);
extern int sprintf(char *s, const char *format, ...);
extern void OSReport(const char *msg, ...);
extern void btu_task_msg_handler(void);
extern void OSSwitchFiber(u32 addr, u32 stack);
extern void GKI_init(void);
extern void GKI_enable(void);
extern void BTE_Init(void);
extern void GKI_delay(UINT32 ms);
extern void btu_task_init(void);
extern void OSCreateAlarm(OSAlarm *alarm);
extern s64 OSGetTime(void);
extern void OSSetPeriodicAlarm(OSAlarm *alarm, s64 start, s64 period, void (*handler)(OSAlarm *, void *));
extern void GKI_run(void *p_task_data);
extern BOOLEAN BTA_DmIsDeviceUp(void);
extern void OSCancelAlarm(OSAlarm *alarm);
extern void GKI_shutdown(void);

void bte_hcisu_send(BT_HDR *p_msg, UINT16 event);
void bte_hcisu_task(UINT32 param);
void bte_hcisu_close(void);
void bta_ci_hci_msg_handler(void *p_msg);
void BTE_InitStack(void);
void LogMsg(UINT32 trace_set_mask, const char *fmt_str, ...);
void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);
void LogMsg_5(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5);
void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);
void BTUInterruptHandler(OSAlarm *alarm, void *context);
int BTA_Init(void);
void BTA_CleanUp(void (*p_cb)(int));

void bte_hcisu_send(BT_HDR *p_msg, UINT16 event) {
    p_msg->event = event;
    if (lbl_805af048 != NULL) {
        lbl_805af048->send(p_msg);
    } else {
        GKI_freebuf(p_msg);
    }
}

#pragma dont_inline on
void bte_hcisu_task(UINT32 param) {
    (void)param;
    if (lbl_805af048 != NULL) {
        if (lbl_805af048->init != NULL) {
            lbl_805af048->init(2, 1, 0x800);
        }
        if (lbl_805af048->open != NULL) {
            lbl_805af048->open(lbl_805af04c);
        }
    }
}

void bte_hcisu_close(void) {
    if (lbl_805af048 != NULL) {
        if (lbl_805af048->close != NULL) {
            lbl_805af048->close();
        }
    }
}

#pragma dont_inline off
void bta_ci_hci_msg_handler(void *p_msg) {
    GKI_send_msg(2, 0, p_msg);
}

void BTE_InitStack(void) {
    RFCOMM_Init();
    GAP_Init();
    HID_DevInit();
    HID_HostInit();
}

void LogMsg(UINT32 trace_set_mask, const char *fmt_str, ...) {
    va_list ap;
    (void)trace_set_mask;

    va_start(ap, fmt_str);
    vsprintf(lbl_805984e0, fmt_str, ap);
    va_end(ap);

    sprintf(lbl_805984e0, lbl_805ae558, lbl_805984e0);
    OSReport(lbl_805984e0);
}

void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str);
    }
}

void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1);
    }
}

void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1, p2);
    }
}

void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3);
    }
}

void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4);
    }
}

void LogMsg_5(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4, p5);
    }
}

void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6) {
    if (!lbl_805af050) {
        LogMsg(trace_set_mask, fmt_str, p1, p2, p3, p4, p5, p6);
    }
}

void BTUInterruptHandler(OSAlarm *alarm, void *context) {
    (void)alarm;
    (void)context;
    OSSwitchFiber((u32)btu_task_msg_handler, (u32)(lbl_80598cc0 + 0x1000));
}

int BTA_Init(void) {
    lbl_805af054 = NULL;
    GKI_init();
    GKI_enable();
    BTE_Init();
    lbl_805af04c = lbl_805ae560;
    lbl_805af048 = &lbl_803f2d80;
    bte_hcisu_task(0);

    while (lbl_805ae508 != 0) {
        GKI_delay(100);
    }

    btu_task_init();
    OSCreateAlarm(&lbl_80599cc0);
    OSSetPeriodicAlarm(&lbl_80599cc0, OSGetTime(), ((*(u32 *)0x800000F8) / 4 / 1000) * 2, BTUInterruptHandler);
    GKI_run(NULL);

    while (!BTA_DmIsDeviceUp()) {
        GKI_delay(2000);
    }

    return 0;
}

void BTA_CleanUp(void (*p_cb)(int)) {
    lbl_805af054 = p_cb;
    OSCancelAlarm(&lbl_80599cc0);
    bte_hcisu_close();
    GKI_shutdown();
}
