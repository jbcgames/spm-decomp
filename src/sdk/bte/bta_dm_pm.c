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

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    UINT32 param;
    INT32 ticks;
    UINT16 event;
    UINT16 in_use;
    u8 pad[4];
} TIMER_LIST_ENT;

typedef struct {
    UINT8 hci_version;
    UINT16 hci_revision;
    UINT8 lmp_version;
    UINT16 manufacturer;
    UINT16 lmp_subversion;
} tBTM_VERSION_INFO;

typedef struct {
    UINT16 max;
    UINT16 min;
    UINT16 attempt;
    UINT16 timeout;
    UINT8 mode;
} tBTM_PM_PWR_MD;

typedef struct {
    UINT8 id;
    UINT8 app_id;
    UINT8 spec_idx;
} tBTA_DM_PM_CFG;

typedef struct {
    UINT8 power_mode;
    UINT16 timeout;
} tBTA_DM_PM_ACTN;

typedef struct {
    UINT8 allow_mask;
    UINT8 ssr;
    tBTA_DM_PM_ACTN actn_tbl[9][2];
} tBTA_DM_PM_SPEC;

typedef struct {
    BD_ADDR peer_bdaddr;
    UINT8 id;
    UINT8 app_id;
    UINT8 state;
} tBTA_DM_SRVCS;

typedef struct {
    UINT8 count;
    tBTA_DM_SRVCS conn_srvc[5];
} tBTA_DM_CONNECTED_SRVCS;

typedef struct {
    BD_ADDR peer_bdaddr;
    UINT8 pad[3];
    UINT8 pm_mode_attempted;
    UINT8 pm_mode_failed;
} tBTA_DM_PEER_DEVICE;

typedef struct {
    TIMER_LIST_ENT timer;
    BD_ADDR peer_bdaddr;
    BOOLEAN in_use;
} tBTA_PM_TIMER;

typedef struct {
    tBTA_DM_PEER_DEVICE peer_device[7];
    UINT8 count;
    u8 pad1[0x95 - 0x4E];
    UINT8 pm_id;
    u8 pad2[2];
    tBTA_PM_TIMER pm_timer[3];
} tBTA_DM_CB;

typedef struct {
    u8 pad[4];
    UINT16 policy_settings;
    u8 pad2[4];
} tBTA_DM_CFG;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    UINT8 status;
    UINT16 value;
    UINT8 hci_status;
} tBTA_DM_PM_BTM_STATUS;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
} tBTA_DM_PM_TIMER;

extern tBTA_DM_CONNECTED_SRVCS lbl_80599fb8;
extern tBTA_DM_CB bta_dm_cb;
extern tBTA_DM_PM_CFG *lbl_805ae530;
extern tBTA_DM_PM_SPEC *lbl_805ae534;
extern tBTM_PM_PWR_MD *lbl_805ae538;
extern tBTA_DM_CFG lbl_803f2d98;
extern UINT8 appl_trace_level;

extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern void bta_sys_pm_register(void (*p_cback)(UINT8, UINT8, UINT8, BD_ADDR));
extern UINT8 BTM_PmRegister(UINT8 mask, UINT8 *p_pm_id, void (*p_cb)(BD_ADDR, UINT8, UINT16, UINT8));
extern UINT8 BTM_ReadLocalVersion(tBTM_VERSION_INFO *p_vers);
extern UINT8 BTM_SetLinkPolicy(BD_ADDR remote_bda, UINT16 *settings);
extern int bdcmp(const BD_ADDR a, const BD_ADDR b);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern void bta_sys_stop_timer(TIMER_LIST_ENT *p_tle);
extern void bta_sys_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern UINT8 BTM_ReadPowerMode(BD_ADDR remote_bda, UINT8 *p_mode);
extern UINT8 BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tBTM_PM_PWR_MD *p_mode);
extern void *GKI_getbuf(UINT16 size);
extern void bta_sys_sendmsg(void *p_msg);

void bta_dm_init_pm(void);
void bta_dm_disable_pm(void);
void bta_dm_pm_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_dm_pm_set_mode(BD_ADDR peer_addr, UINT8 timed_out);
void bta_dm_pm_btm_cback(BD_ADDR bd_addr, UINT8 status, UINT16 value, UINT8 hci_status);
void bta_dm_pm_timer_cback(void *p_tle);
void bta_dm_pm_btm_status(tBTA_DM_PM_BTM_STATUS *p_data);
void bta_dm_pm_timer(tBTA_DM_PM_TIMER *p_data);

void bta_dm_init_pm(void) {
    memset(&lbl_80599fb8, 0, sizeof(tBTA_DM_CONNECTED_SRVCS));
    if (lbl_805ae530[0].app_id != 0) {
        bta_sys_pm_register(bta_dm_pm_cback);
        BTM_PmRegister(3, &bta_dm_cb.pm_id, bta_dm_pm_btm_cback);
    }
}

void bta_dm_disable_pm(void) {
    BTM_PmRegister(4, &bta_dm_cb.pm_id, NULL);
}

void bta_dm_pm_cback(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    UINT8 j, i;
    tBTM_VERSION_INFO vers;
    UINT16 policy_setting;

    if (BTM_ReadLocalVersion(&vers) == 0 && vers.manufacturer == 0x0F && vers.hci_version < 3) {
        if (status == 4) {
            policy_setting = (UINT16)(lbl_803f2d98.policy_settings & 0x0B);
            BTM_SetLinkPolicy(peer_addr, &policy_setting);
        } else if (status == 5) {
            policy_setting = lbl_803f2d98.policy_settings;
            BTM_SetLinkPolicy(peer_addr, &policy_setting);
        }
    }

    for (i = 1; i <= lbl_805ae530[0].app_id; i++) {
        if ((lbl_805ae530[i].id == id) &&
            ((lbl_805ae530[i].app_id == 0xFF) || (lbl_805ae530[i].app_id == app_id))) {
            break;
        }
    }

    if (i > lbl_805ae530[0].app_id) {
        return;
    }

    for (j = 0; j < 3; j++) {
        if (bta_dm_cb.pm_timer[j].in_use && !bdcmp(bta_dm_cb.pm_timer[j].peer_bdaddr, peer_addr)) {
            bta_sys_stop_timer(&bta_dm_cb.pm_timer[j].timer);
            bta_dm_cb.pm_timer[j].in_use = FALSE;
            break;
        }
    }

    if (lbl_805ae534[lbl_805ae530[i].spec_idx].actn_tbl[status][0].power_mode == 0) {
        return;
    }

    for (j = 0; j < lbl_80599fb8.count; j++) {
        if ((lbl_80599fb8.conn_srvc[j].id == id) &&
            (lbl_80599fb8.conn_srvc[j].app_id == app_id) &&
            !bdcmp(lbl_80599fb8.conn_srvc[j].peer_bdaddr, peer_addr)) {
            break;
        }
    }

    if (lbl_805ae534[lbl_805ae530[i].spec_idx].actn_tbl[status][0].power_mode == 0x10) {
        if (j != lbl_80599fb8.count) {
            for (; j < lbl_80599fb8.count; j++) {
                memcpy(&lbl_80599fb8.conn_srvc[j], &lbl_80599fb8.conn_srvc[j + 1], sizeof(tBTA_DM_SRVCS));
            }
            lbl_80599fb8.count--;
        }
    } else if (j == lbl_80599fb8.count) {
        if (lbl_80599fb8.count == 5) {
            if (appl_trace_level >= 2) {
                LogMsg_0(0x501, "bta_dm_act no more connected service cbs");
            }
            return;
        }
        lbl_80599fb8.conn_srvc[j].id = id;
        lbl_80599fb8.conn_srvc[j].app_id = app_id;
        bdcpy(lbl_80599fb8.conn_srvc[j].peer_bdaddr, peer_addr);
        lbl_80599fb8.count++;
    }

    for (i = 0; i < bta_dm_cb.count; i++) {
        if (!bdcmp(bta_dm_cb.peer_device[i].peer_bdaddr, peer_addr)) {
            bta_dm_cb.peer_device[i].pm_mode_attempted = 0;
            bta_dm_cb.peer_device[i].pm_mode_failed = 0;
            break;
        }
    }

    lbl_80599fb8.conn_srvc[j].state = status;
    bta_dm_pm_set_mode(peer_addr, 0);
}

void bta_dm_pm_set_mode(BD_ADDR peer_addr, UINT8 timed_out) {
    UINT8 pm_action = 0;
    UINT16 timeout = 0;
    UINT8 failed_pm = 0;
    tBTA_DM_PEER_DEVICE *p_peer_device = NULL;
    UINT8 allowed_modes = 0;
    UINT8 attempted_modes = 0;
    UINT8 i, j;
    UINT8 mode;
    tBTM_PM_PWR_MD pm_md;
    tBTA_DM_PM_SPEC *p_pm_spec;

    if (!bta_dm_cb.count) {
        return;
    }

    for (i = 0; i < bta_dm_cb.count; i++) {
        if (!bdcmp(bta_dm_cb.peer_device[i].peer_bdaddr, peer_addr)) {
            p_peer_device = &bta_dm_cb.peer_device[i];
            failed_pm = p_peer_device->pm_mode_failed;
            break;
        }
    }

    if (p_peer_device == NULL) {
        return;
    }

    for (i = 0; i < lbl_80599fb8.count; i++) {
        if (!bdcmp(lbl_80599fb8.conn_srvc[i].peer_bdaddr, peer_addr)) {
            for (j = 1; j <= lbl_805ae530[0].app_id; j++) {
                if ((lbl_805ae530[j].id == lbl_80599fb8.conn_srvc[i].id) &&
                    ((lbl_805ae530[j].app_id == 0xFF) ||
                     (lbl_805ae530[j].app_id == lbl_80599fb8.conn_srvc[i].app_id))) {
                    break;
                }
            }

            p_pm_spec = &lbl_805ae534[lbl_805ae530[j].spec_idx];
            allowed_modes |= p_pm_spec->allow_mask;

            if (!(p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][0].power_mode & failed_pm)) {
                attempted_modes |= p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][0].power_mode;
                if (p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][0].power_mode > pm_action) {
                    pm_action = p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][0].power_mode;
                    timeout = p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][0].timeout;
                }
            } else if (!(p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][1].power_mode & failed_pm)) {
                attempted_modes |= p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][1].power_mode;
                if (p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][1].power_mode > pm_action) {
                    pm_action = p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][1].power_mode;
                    timeout = p_pm_spec->actn_tbl[lbl_80599fb8.conn_srvc[i].state][1].timeout;
                }
            }
        }
    }

    if (pm_action & 3) {
        if (!(allowed_modes & pm_action)) {
            pm_action = (UINT8)((allowed_modes & attempted_modes) & 3);
            if (!pm_action) {
                timeout = 0;
            }
        }
    }

    if (timed_out == 0 && timeout != 0) {
        for (i = 0; i < 3; i++) {
            if (!bta_dm_cb.pm_timer[i].in_use) {
                bta_dm_cb.pm_timer[i].in_use = TRUE;
                bdcpy(bta_dm_cb.pm_timer[i].peer_bdaddr, peer_addr);
                bta_dm_cb.pm_timer[i].timer.param = (UINT32)bta_dm_pm_timer_cback;
                bta_sys_start_timer(&bta_dm_cb.pm_timer[i].timer, 0, timeout);
                return;
            }
        }
        if (i == 3) {
            if (appl_trace_level >= 2) {
                LogMsg_0(0x501, "bta_dm_act no more pm timers");
            }
            return;
        }
    }

    if (pm_action == 0) {
        return;
    }

    if (pm_action == 1) {
        p_peer_device->pm_mode_attempted = 1;
        BTM_ReadPowerMode(peer_addr, &mode);
        if (mode != 3) {
            BTM_SetPowerMode(bta_dm_cb.pm_id, peer_addr, &lbl_805ae538[1]);
        }
    } else if (pm_action == 2) {
        p_peer_device->pm_mode_attempted = 2;
        BTM_ReadPowerMode(peer_addr, &mode);
        if (mode != 2) {
            BTM_SetPowerMode(bta_dm_cb.pm_id, peer_addr, &lbl_805ae538[0]);
        }
    } else if (pm_action == 4) {
        pm_md.mode = 0;
        BTM_SetPowerMode(bta_dm_cb.pm_id, peer_addr, &pm_md);
    }
}

void bta_dm_pm_btm_cback(BD_ADDR bd_addr, UINT8 status, UINT16 value, UINT8 hci_status) {
    tBTA_DM_PM_BTM_STATUS *p_buf;

    if ((p_buf = (tBTA_DM_PM_BTM_STATUS *)GKI_getbuf(sizeof(tBTA_DM_PM_BTM_STATUS))) != NULL) {
        p_buf->hdr.event = 0x109;
        p_buf->status = status;
        p_buf->value = value;
        p_buf->hci_status = hci_status;
        bdcpy(p_buf->bd_addr, bd_addr);
        bta_sys_sendmsg(p_buf);
    }
}

void bta_dm_pm_timer_cback(void *p_tle) {
    tBTA_DM_PM_TIMER *p_buf;
    UINT8 i;

    for (i = 0; i < 3; i++) {
        if (bta_dm_cb.pm_timer[i].in_use && (&bta_dm_cb.pm_timer[i].timer == p_tle)) {
            bta_dm_cb.pm_timer[i].in_use = FALSE;
            break;
        }
    }

    if (i == 3) {
        return;
    }

    if ((p_buf = (tBTA_DM_PM_TIMER *)GKI_getbuf(sizeof(tBTA_DM_PM_TIMER))) != NULL) {
        p_buf->hdr.event = 0x10A;
        bdcpy(p_buf->bd_addr, bta_dm_cb.pm_timer[i].peer_bdaddr);
        bta_sys_sendmsg(p_buf);
    }
}

void bta_dm_pm_btm_status(tBTA_DM_PM_BTM_STATUS *p_data) {
    UINT8 i;

    for (i = 0; i < 3; i++) {
        if (bta_dm_cb.pm_timer[i].in_use && !bdcmp(bta_dm_cb.pm_timer[i].peer_bdaddr, p_data->bd_addr)) {
            bta_sys_stop_timer(&bta_dm_cb.pm_timer[i].timer);
            bta_dm_cb.pm_timer[i].in_use = FALSE;
            break;
        }
    }

    switch (p_data->status) {
        case 0:
            if (p_data->hci_status != 0) {
            for (i = 0; i < bta_dm_cb.count; i++) {
                if (!bdcmp(bta_dm_cb.peer_device[i].peer_bdaddr, p_data->bd_addr)) {
                    if (bta_dm_cb.peer_device[i].pm_mode_attempted & 3) {
                        bta_dm_cb.peer_device[i].pm_mode_failed |= (UINT8)(bta_dm_cb.peer_device[i].pm_mode_attempted & 3);
                        bta_dm_pm_set_mode(p_data->bd_addr, 0);
                    }
                    break;
                }
            }
        } else {
            bta_dm_pm_set_mode(p_data->bd_addr, 0);
        }
            break;
        default:
            break;
    }
}

void bta_dm_pm_timer(tBTA_DM_PM_TIMER *p_data) {
    bta_dm_pm_set_mode(p_data->bd_addr, 1);
}
