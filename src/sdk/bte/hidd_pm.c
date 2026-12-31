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
    UINT16 max;
    UINT16 min;
    UINT16 attempt;
    UINT16 timeout;
    UINT8 mode;
} tHID_DEV_PWR_MD;

typedef struct {
    BD_ADDR host_addr;
    u8 pad0[0x34 - 6];
    TIMER_LIST_ENT pm_timer;
    tHID_DEV_PWR_MD pm_params[3];
    UINT8 cur_pm_mode;
    u8 pad1[1];
    UINT16 cur_pm_interval;
    BOOLEAN pm_ctrl_busy;
    UINT8 cur_pm_idx;
    tHID_DEV_PWR_MD final_pm;
    u8 pad2[0xC4 - 0x7A];
    void (*callback)(UINT8 event, UINT32 data, void *pdata);
    u8 pad3[0x140 - 0xC8];
    BOOLEAN reg_flag;
    UINT8 trace_level;
    u8 pad4[2];
} tHID_DEV_CTB;

extern tHID_DEV_CTB lbl_8059cd90;

extern void *memcpy(void *, const void *, unsigned long);
extern UINT8 BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tHID_DEV_PWR_MD *p_mode);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);

BOOLEAN hidd_pm_set_now(tHID_DEV_PWR_MD *p_req_mode);
void hidd_pm_proc_mode_change(UINT8 hci_status, UINT8 mode, UINT16 interval);
void hidd_pm_inact_timeout(void);

BOOLEAN hidd_pm_set_now(tHID_DEV_PWR_MD *p_req_mode) {
    tHID_DEV_PWR_MD act_pm = {0, 0, 0, 0, 0};
    UINT8 status = 0;

    if (lbl_8059cd90.pm_ctrl_busy ||
        ((p_req_mode->mode == lbl_8059cd90.cur_pm_mode) &&
         ((p_req_mode->mode == 0) ||
          ((lbl_8059cd90.cur_pm_interval >= p_req_mode->min) &&
           (lbl_8059cd90.cur_pm_interval <= p_req_mode->max))))) {
        lbl_8059cd90.final_pm.mode = 0xFF;
        return TRUE;
    }

    switch (p_req_mode->mode) {
        case 0:
            if (lbl_8059cd90.cur_pm_mode == 2) {
                status = BTM_SetPowerMode(0x80, lbl_8059cd90.host_addr, &act_pm);
                lbl_8059cd90.pm_ctrl_busy = TRUE;
            } else if (lbl_8059cd90.cur_pm_mode == 3) {
                status = BTM_SetPowerMode(0x80, lbl_8059cd90.host_addr, &act_pm);
                lbl_8059cd90.pm_ctrl_busy = TRUE;
            }
            break;

        case 2:
            if (lbl_8059cd90.cur_pm_mode != 0) {
                hidd_pm_set_now(&act_pm);
            } else {
                status = BTM_SetPowerMode(0x80, lbl_8059cd90.host_addr, p_req_mode);
                lbl_8059cd90.pm_ctrl_busy = TRUE;
            }
            break;

        case 3:
            if (lbl_8059cd90.cur_pm_mode != 0) {
                hidd_pm_set_now(&act_pm);
            } else {
                status = BTM_SetPowerMode(0x80, lbl_8059cd90.host_addr, p_req_mode);
                lbl_8059cd90.pm_ctrl_busy = TRUE;
            }
            break;
    }

    if (status == 0 || status == 1) {
        return TRUE;
    }

    status += 0x37;
    if (lbl_8059cd90.callback) {
        lbl_8059cd90.callback(4, lbl_8059cd90.cur_pm_idx, &status);
    }
    return FALSE;
}

void hidd_pm_proc_mode_change(UINT8 hci_status, UINT8 mode, UINT16 interval) {
    if (!lbl_8059cd90.reg_flag) {
        return;
    }

    lbl_8059cd90.pm_ctrl_busy = FALSE;
    if (hci_status != 0) {
        if (lbl_8059cd90.callback) {
            lbl_8059cd90.callback(4, lbl_8059cd90.cur_pm_idx, &hci_status);
        }
        return;
    }

    lbl_8059cd90.cur_pm_mode = mode;
    lbl_8059cd90.cur_pm_interval = interval;

    if (lbl_8059cd90.final_pm.mode != 0xFF) {
        if ((lbl_8059cd90.final_pm.mode != mode) ||
            ((lbl_8059cd90.final_pm.mode != 0) &&
             ((interval < lbl_8059cd90.final_pm.min) || (interval > lbl_8059cd90.final_pm.max)))) {
            hidd_pm_set_now(&lbl_8059cd90.final_pm);
        } else {
            lbl_8059cd90.final_pm.mode = 0xFF;
        }
    } else if (mode == 0) {
        memcpy(&lbl_8059cd90.final_pm, &lbl_8059cd90.pm_params[0], sizeof(tHID_DEV_PWR_MD));
        hidd_pm_set_now(&lbl_8059cd90.pm_params[0]);
        lbl_8059cd90.cur_pm_idx = 0;
        lbl_8059cd90.pm_timer.param = (UINT32)hidd_pm_inact_timeout;
        btu_start_timer(&lbl_8059cd90.pm_timer, 0x16, 60);
    }

    if (lbl_8059cd90.callback) {
        lbl_8059cd90.callback(3, mode, &interval);
    }
}

void hidd_pm_inact_timeout(void) {
    memcpy(&lbl_8059cd90.final_pm, &lbl_8059cd90.pm_params[1], sizeof(tHID_DEV_PWR_MD));
    hidd_pm_set_now(&lbl_8059cd90.pm_params[1]);
    lbl_8059cd90.cur_pm_idx = 1;
}
