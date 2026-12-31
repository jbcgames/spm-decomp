typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    INT32 ticks;
    UINT32 pad0;
    UINT32 param;
    UINT16 event;
    UINT16 in_use;
} TIMER_LIST_ENT;

typedef struct {
    UINT8 conn_state;
    UINT8 conn_flags;
    u8 pad0[2];
    UINT16 ctrl_cid;
    UINT16 intr_cid;
    u8 pad1[4];
    TIMER_LIST_ENT timer_entry;
} tHID_CONN;

typedef struct {
    BD_ADDR host_addr;
    u8 pad0[2];
    BOOLEAN host_known;
    UINT8 conn_tries;
    u8 pad1[6];
    tHID_CONN conn;
    u8 pad4[0xC4 - 0x34];
    void (*callback)(UINT8 event, UINT32 data, void *pdata);
    u8 pad5[0x141 - 0xC8];
    UINT8 trace_level;
    u8 pad6[2];
} tHID_DEV_CTB;

extern tHID_DEV_CTB lbl_8059cd90;

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR p_bd_addr);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);

UINT8 hidd_conn_initiate(void);
void hidd_proc_repage_timeout(void);

#pragma dont_inline on
UINT8 hidd_conn_initiate(void) {
    tHID_CONN *p_hcon = &lbl_8059cd90.conn;

    if (lbl_8059cd90.trace_level >= 4) {
        LogMsg_0(0x1E0003, "HID - Originate started");
    }

    p_hcon->ctrl_cid = 0;
    p_hcon->intr_cid = 0;
    p_hcon->conn_flags = 1;

    if ((p_hcon->ctrl_cid = L2CA_ConnectReq(0x0011, lbl_8059cd90.host_addr)) == 0) {
        if (lbl_8059cd90.trace_level >= 2) {
            LogMsg_0(0x1E0001, "HID - Originate failed");
        }
        return 14;
    }

    p_hcon->conn_state = 1;
    return 0;
}
#pragma dont_inline reset

void hidd_proc_repage_timeout(void) {
    if (lbl_8059cd90.trace_level >= 5) {
        LogMsg_0(0x1E0004, "hidd_proc_repage_timeout");
    }

    lbl_8059cd90.conn_tries++;

    if (hidd_conn_initiate() != 0) {
        if (lbl_8059cd90.conn_tries > 15) {
            lbl_8059cd90.host_known = FALSE;
            lbl_8059cd90.callback(1, 0, NULL);
        } else {
            btu_start_timer(&lbl_8059cd90.conn.timer_entry, 0x16, 1);
        }
    } else {
        lbl_8059cd90.callback(2, lbl_8059cd90.conn_tries, NULL);
    }
}
