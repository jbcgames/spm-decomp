
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 tBTM_STATUS;
typedef UINT8 tBTM_PM_MODE;
typedef UINT8 tBTM_PM_STATUS;
typedef void (tBTM_PM_STATUS_CBACK)(BD_ADDR p_bda, tBTM_PM_STATUS status, UINT16 value, UINT8 hci_status);
typedef void (tBTM_CMPL_CB)(void *p1);

#define TRUE 1
#define FALSE 0
#define NULL 0

#define MAX_L2CAP_LINKS 4
#define BTM_MAX_PM_RECORDS 2
#define BTM_PM_SET_ONLY_ID 0x80

#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_NO_RESOURCES 3
#define BTM_MODE_UNSUPPORTED 4
#define BTM_ILLEGAL_VALUE 5
#define BTM_UNKNOWN_ADDR 7
#define BTM_DEV_RESET 12
#define BTM_CMD_STORED 13

#define BTM_PM_REG_SET 1
#define BTM_PM_REG_NOTIF 2
#define BTM_PM_DEREG 4

#define BTM_PM_MD_ACTIVE 0
#define BTM_PM_MD_HOLD 1
#define BTM_PM_MD_SNIFF 2
#define BTM_PM_MD_PARK 3
#define BTM_PM_MD_FORCE 0x10

#define BTM_PM_ST_ACTIVE 0
#define BTM_PM_ST_HOLD 1
#define BTM_PM_ST_SNIFF 2
#define BTM_PM_ST_PARK 3
#define BTM_PM_ST_PENDING 4
#define BTM_PM_STS_ERROR 5

#define HCI_CMD_POOL_ID 2
#define BTM_SEC_ENCRYPTED 0x04
#define BTM_ACL_SWKEY_STATE_MODE_CHANGE 1
#define BTM_ACL_SWKEY_STATE_ENCRYPTION_OFF 2
#define BTM_ACL_SWKEY_STATE_IDLE 0

typedef struct {
    UINT16 max;
    UINT16 min;
    UINT16 attempt;
    UINT16 timeout;
    tBTM_PM_MODE mode;
    UINT8 pad;
} tBTM_PM_PWR_MD;

typedef struct {
    tBTM_PM_PWR_MD req_mode[BTM_MAX_PM_RECORDS];
    tBTM_PM_PWR_MD set_mode;
    UINT16 interval;
    UINT8 state;
    BOOLEAN chg_ind;
} tBTM_PM_MCB;

typedef struct {
    tBTM_PM_STATUS_CBACK *cback;
    UINT8 mask;
    UINT8 pad[3];
} tBTM_PM_RCB;

typedef struct {
    UINT16 hci_handle;
    UINT16 pkt_types_mask;
    UINT16 restore_pkt_types;
    UINT16 pad_06;
    BD_ADDR remote_addr;
    UINT8 pad_0e[0x119 - 0x0e];
    BOOLEAN in_use;
    UINT8 link_role;
    UINT8 switch_role_state;
} tACL_CONN;

typedef struct {
    UINT8 status;
    UINT8 pad[7];
    tBTM_CMPL_CB *p_switch_role_cb;
} tBTM_ROLE_SWITCH_CMPL;

typedef struct {
    UINT8 pad_00[0x34];
    tACL_CONN acl_db[MAX_L2CAP_LINKS];
    UINT8 pad_acl[0x28];
    tBTM_PM_MCB pm_mode_db[MAX_L2CAP_LINKS];
    tBTM_PM_RCB pm_reg_db[BTM_MAX_PM_RECORDS];
    UINT8 pm_pend_link;
    UINT8 pm_pend_id;
    UINT8 pad_566[0x624 - 0x566];
    tBTM_ROLE_SWITCH_CMPL switch_role_ref_data;
    UINT8 pad_630[0x27c0 - 0x630];
    UINT8 trace_level;
    UINT8 pad_27c1[3];
} tBTM_CB;

typedef struct {
    UINT8 pad_00[0x76];
    UINT8 sec_flags;
} tBTM_SEC_DEV_REC;

extern tBTM_CB btm_cb;
extern const UINT8 btm_pm_md_byte[3];
extern const UINT8 btm_pm_md_bit[3];
extern const UINT8 btm_pm_md_comp_matrix[9];

extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memset(void *s, int c, unsigned long n);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);
extern UINT8 *BTM_ReadLocalFeatures(void);
extern UINT8 btm_handle_to_acl_index(UINT16 hci_handle);
extern UINT8 btm_num_sco_links_active(void);
extern tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);
extern void btsnd_hcic_exit_sniff_mode(void *buffer, UINT16 handle);
extern void btsnd_hcic_exit_park_mode(void *buffer, UINT16 handle);
extern void btsnd_hcic_hold_mode(void *buffer, UINT16 handle, UINT16 max_hold_period, UINT16 min_hold_period);
extern void btsnd_hcic_sniff_mode(void *buffer, UINT16 handle, UINT16 max_sniff_period, UINT16 min_sniff_period, UINT16 sniff_attempt, UINT16 sniff_timeout);
extern void btsnd_hcic_park_mode(void *buffer, UINT16 handle, UINT16 beacon_max_interval, UINT16 beacon_min_interval);
extern void btsnd_hcic_change_conn_type(UINT16 handle, UINT16 packet_types);
extern BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);
extern BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

tBTM_STATUS BTM_PmRegister(UINT8 mask, UINT8 *p_pm_id, tBTM_PM_STATUS_CBACK *p_cb);
tBTM_STATUS BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tBTM_PM_PWR_MD *p_mode);
tBTM_STATUS BTM_ReadPowerMode(BD_ADDR remote_bda, tBTM_PM_MODE *p_mode);
void btm_pm_reset(void);
void btm_pm_sm_alloc(UINT8 ind);
tBTM_PM_PWR_MD *btm_pm_compare_modes(tBTM_PM_PWR_MD *p_md1, tBTM_PM_PWR_MD *p_md2, tBTM_PM_PWR_MD *p_res);
tBTM_PM_MODE btm_pm_get_set_mode(UINT8 pm_id, tBTM_PM_MCB *p_cb, tBTM_PM_PWR_MD *p_mode, tBTM_PM_PWR_MD *p_res);
tBTM_STATUS btm_pm_snd_md_req(UINT8 pm_id, int link_ind, tBTM_PM_PWR_MD *p_mode);
void btm_pm_proc_cmd_status(UINT8 status);
void btm_pm_proc_mode_change(UINT8 hci_status, UINT16 hci_handle, UINT8 mode, UINT16 interval);

static int btm_pm_find_acl_ind(BD_ADDR remote_bda) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT8 xx;

    for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
        if ((p->in_use) && (!memcmp(p->remote_addr, remote_bda, 6))) {
            break;
        }
    }
    return xx;
}

tBTM_STATUS BTM_PmRegister(UINT8 mask, UINT8 *p_pm_id, tBTM_PM_STATUS_CBACK *p_cb) {
    int xx;

    if (mask & BTM_PM_DEREG) {
        if (*p_pm_id >= BTM_MAX_PM_RECORDS) {
            return BTM_ILLEGAL_VALUE;
        }
        btm_cb.pm_reg_db[*p_pm_id].mask = 0;
        return BTM_SUCCESS;
    }

    for (xx = 0; xx < BTM_MAX_PM_RECORDS; xx++) {
        if (btm_cb.pm_reg_db[xx].mask == 0) {
            if (mask & BTM_PM_REG_NOTIF) {
                if (p_cb == NULL) {
                    return BTM_ILLEGAL_VALUE;
                }
                btm_cb.pm_reg_db[xx].cback = p_cb;
            }
            btm_cb.pm_reg_db[xx].mask = mask;
            *p_pm_id = (UINT8)xx;
            return BTM_SUCCESS;
        }
    }

    return BTM_NO_RESOURCES;
}

tBTM_STATUS BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tBTM_PM_PWR_MD *p_mode) {
    UINT8 *p_features;
    int ind;
    int acl_ind;
    tBTM_PM_MCB *p_cb = NULL;
    tBTM_PM_MODE mode;
    int temp_pm_id;

    if (pm_id >= BTM_MAX_PM_RECORDS) {
        pm_id = BTM_PM_SET_ONLY_ID;
    }

    if (p_mode == NULL) {
        return BTM_ILLEGAL_VALUE;
    }

    mode = (tBTM_PM_MODE)(p_mode->mode & ~BTM_PM_MD_FORCE);

    acl_ind = btm_pm_find_acl_ind(remote_bda);
    if (acl_ind == MAX_L2CAP_LINKS) {
        return BTM_UNKNOWN_ADDR;
    }

    p_cb = &btm_cb.pm_mode_db[acl_ind];

    if (mode != BTM_PM_MD_ACTIVE) {
        ind = mode - BTM_PM_MD_HOLD;
        p_features = BTM_ReadLocalFeatures();
        if (!(p_features[btm_pm_md_byte[ind]] & btm_pm_md_bit[ind])) {
            return BTM_MODE_UNSUPPORTED;
        }
    }

    if (mode == p_cb->state) {
        if ((mode == BTM_PM_MD_ACTIVE) ||
            ((p_mode->max >= p_cb->interval) && (p_mode->min <= p_cb->interval))) {
            return BTM_SUCCESS;
        }
    }

    temp_pm_id = pm_id;
    if ((pm_id != BTM_PM_SET_ONLY_ID) && (btm_cb.pm_reg_db[pm_id].mask & BTM_PM_REG_SET)) {
        p_cb->req_mode[pm_id] = *p_mode;
        p_cb->chg_ind = TRUE;
    }

    if ((p_cb->state == BTM_PM_ST_HOLD) ||
        (p_cb->state == BTM_PM_ST_PENDING) ||
        (btm_cb.pm_pend_link != MAX_L2CAP_LINKS)) {
        return BTM_CMD_STORED;
    }

    return btm_pm_snd_md_req((UINT8)temp_pm_id, acl_ind, p_mode);
}

tBTM_STATUS BTM_ReadPowerMode(BD_ADDR remote_bda, tBTM_PM_MODE *p_mode) {
    int acl_ind;

    if ((acl_ind = btm_pm_find_acl_ind(remote_bda)) == MAX_L2CAP_LINKS) {
        return BTM_UNKNOWN_ADDR;
    }

    *p_mode = btm_cb.pm_mode_db[acl_ind].state;
    return BTM_SUCCESS;
}

void btm_pm_reset(void) {
    int xx;
    tBTM_PM_STATUS_CBACK *cb = NULL;

    if ((btm_cb.pm_pend_id != BTM_PM_SET_ONLY_ID) &&
        (btm_cb.pm_reg_db[btm_cb.pm_pend_id].mask & BTM_PM_REG_NOTIF)) {
        cb = btm_cb.pm_reg_db[btm_cb.pm_pend_id].cback;
    }

    btm_cb.pm_pend_link = MAX_L2CAP_LINKS;

    for (xx = 0; xx < BTM_MAX_PM_RECORDS; xx++) {
        btm_cb.pm_reg_db[xx].mask = 0;
    }

    if (cb != NULL) {
        (*cb)(btm_cb.acl_db[btm_cb.pm_pend_link].remote_addr, BTM_PM_STS_ERROR, BTM_DEV_RESET, 0);
    }
}

void btm_pm_sm_alloc(UINT8 ind) {
    tBTM_PM_MCB *p_db = &btm_cb.pm_mode_db[ind];

    memset(p_db, 0, sizeof(tBTM_PM_MCB));
    p_db->state = BTM_PM_ST_ACTIVE;
}

tBTM_PM_PWR_MD *btm_pm_compare_modes(tBTM_PM_PWR_MD *p_md1, tBTM_PM_PWR_MD *p_md2, tBTM_PM_PWR_MD *p_res) {
    UINT8 res;

    if (p_md1 == NULL) {
        *p_res = *p_md2;
        return p_md2;
    }

    if (p_md2->mode == BTM_PM_MD_ACTIVE || p_md1->mode == BTM_PM_MD_ACTIVE) {
        return NULL;
    }

    if (p_md1->mode & BTM_PM_MD_FORCE) {
        *p_res = *p_md1;
        p_res->mode &= ~BTM_PM_MD_FORCE;
        return p_res;
    }

    if (p_md2->mode & BTM_PM_MD_FORCE) {
        *p_res = *p_md2;
        p_res->mode &= ~BTM_PM_MD_FORCE;
        return p_res;
    }

    res = (UINT8)((p_md1->mode - 1) * 3 + (p_md2->mode - 1));
    res = btm_pm_md_comp_matrix[res];

    switch (res) {
        case 1:
            *p_res = *p_md1;
            return p_md1;

        case 2:
            *p_res = *p_md2;
            return p_md2;

        case 3:
            p_res->mode = p_md1->mode;
            p_res->max = (UINT16)((p_md1->max < p_md2->max) ? p_md1->max : p_md2->max);
            p_res->min = (UINT16)((p_md1->min > p_md2->min) ? p_md1->min : p_md2->min);

            if (p_res->max < p_res->min) {
                return NULL;
            }

            if (p_res->mode == BTM_PM_MD_SNIFF) {
                p_res->attempt = (UINT16)((p_md1->attempt > p_md2->attempt) ? p_md1->attempt : p_md2->attempt);
                p_res->timeout = (UINT16)((p_md1->timeout > p_md2->timeout) ? p_md1->timeout : p_md2->timeout);
            }
            return p_res;
    }

    return NULL;
}

tBTM_PM_MODE btm_pm_get_set_mode(UINT8 pm_id, tBTM_PM_MCB *p_cb, tBTM_PM_PWR_MD *p_mode, tBTM_PM_PWR_MD *p_res) {
    int xx;
    int loop_max;
    tBTM_PM_PWR_MD *p_md = NULL;

    if (p_mode != NULL && p_mode->mode & BTM_PM_MD_FORCE) {
        *p_res = *p_mode;
        p_res->mode &= ~BTM_PM_MD_FORCE;
        return p_res->mode;
    }

    loop_max = BTM_MAX_PM_RECORDS;
    for (xx = 0; xx < loop_max; xx++) {
        if (btm_cb.pm_reg_db[xx].mask & BTM_PM_REG_SET) {
            if (p_cb->req_mode[xx].mode == BTM_PM_MD_ACTIVE) {
                return BTM_PM_MD_ACTIVE;
            } else {
                if (btm_pm_compare_modes(p_md, &p_cb->req_mode[xx], p_res) == NULL) {
                    return BTM_PM_MD_ACTIVE;
                }
                p_md = p_res;
            }
        }
    }

    if (p_md == NULL) {
        if (p_mode) {
            *p_res = *p_mode;
        } else {
            return BTM_PM_MD_ACTIVE;
        }
    } else {
        if ((pm_id == BTM_PM_SET_ONLY_ID) &&
            ((btm_pm_compare_modes(p_mode, p_md, p_res)) == NULL)) {
            return BTM_PM_MD_ACTIVE;
        }
    }

    return p_res->mode;
}

tBTM_STATUS btm_pm_snd_md_req(UINT8 pm_id, int link_ind, tBTM_PM_PWR_MD *p_mode) {
    tBTM_PM_PWR_MD md_res;
    tBTM_PM_MODE mode;
    void *p_buf;
    tBTM_PM_MCB *p_cb = &btm_cb.pm_mode_db[link_ind];
    BOOLEAN chg_ind = FALSE;

    mode = btm_pm_get_set_mode(pm_id, p_cb, p_mode, &md_res);
    md_res.mode = mode;

    if (p_cb->state == mode) {
        if ((mode == BTM_PM_MD_ACTIVE) ||
            ((md_res.max >= p_cb->interval) && (md_res.min <= p_cb->interval))) {
            return BTM_CMD_STORED;
        }
        chg_ind = TRUE;
    }

    p_cb->chg_ind = chg_ind;

    if (mode != BTM_PM_MD_ACTIVE && p_cb->state != BTM_PM_MD_ACTIVE) {
        p_cb->chg_ind = TRUE;
    }

    if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) == NULL) {
        return BTM_NO_RESOURCES;
    }

    if (p_cb->chg_ind == TRUE) {
        md_res.mode = BTM_PM_MD_ACTIVE;
    }

    btm_cb.pm_pend_link = (UINT8)link_ind;
    btm_cb.pm_pend_id = pm_id;

    switch (md_res.mode) {
        case BTM_PM_MD_ACTIVE:
            switch (p_cb->state) {
                case BTM_PM_ST_SNIFF:
                    btsnd_hcic_exit_sniff_mode(p_buf, btm_cb.acl_db[link_ind].hci_handle);
                    break;
                case BTM_PM_ST_PARK:
                    btsnd_hcic_exit_park_mode(p_buf, btm_cb.acl_db[link_ind].hci_handle);
                    break;
                default:
                    btm_cb.pm_pend_link = MAX_L2CAP_LINKS;
                    break;
            }
            break;

        case BTM_PM_MD_HOLD:
            btsnd_hcic_hold_mode(p_buf, btm_cb.acl_db[link_ind].hci_handle, md_res.max, md_res.min);
            break;

        case BTM_PM_MD_SNIFF:
            btsnd_hcic_sniff_mode(p_buf, btm_cb.acl_db[link_ind].hci_handle, md_res.max, md_res.min, md_res.attempt, md_res.timeout);
            break;

        case BTM_PM_MD_PARK:
            btsnd_hcic_park_mode(p_buf, btm_cb.acl_db[link_ind].hci_handle, md_res.max, md_res.min);
            break;

        default:
            btm_cb.pm_pend_link = MAX_L2CAP_LINKS;
            break;
    }

    if (btm_cb.pm_pend_link == MAX_L2CAP_LINKS) {
        GKI_freebuf(p_buf);
    }

    return BTM_CMD_STARTED;
}

void btm_pm_proc_cmd_status(UINT8 status) {
    tBTM_PM_MCB *p_cb;
    tBTM_PM_STATUS pm_status;

    if (btm_cb.pm_pend_link >= MAX_L2CAP_LINKS) {
        return;
    }

    p_cb = &btm_cb.pm_mode_db[btm_cb.pm_pend_link];

    if (status == 0) {
        p_cb->state = BTM_PM_ST_PENDING;
        pm_status = BTM_PM_ST_PENDING;
    } else {
        pm_status = BTM_PM_STS_ERROR;
    }

    if ((btm_cb.pm_pend_id != BTM_PM_SET_ONLY_ID) &&
        (btm_cb.pm_reg_db[btm_cb.pm_pend_id].mask & BTM_PM_REG_NOTIF)) {
        (*btm_cb.pm_reg_db[btm_cb.pm_pend_id].cback)(
            btm_cb.acl_db[btm_cb.pm_pend_link].remote_addr, pm_status, 0, status);
    }

    btm_cb.pm_pend_link = MAX_L2CAP_LINKS;
}

void btm_pm_proc_mode_change(UINT8 hci_status, UINT16 hci_handle, UINT8 mode, UINT16 interval) {
    tACL_CONN *p;
    tBTM_PM_MCB *p_cb = NULL;
    int xx;
    int yy;
    tBTM_SEC_DEV_REC *p_dev_rec;

    if ((xx = btm_handle_to_acl_index(hci_handle)) >= MAX_L2CAP_LINKS) {
        return;
    }

    p = &btm_cb.acl_db[xx];

    if (mode == 0) {
        if ((p->restore_pkt_types) && (btm_num_sco_links_active() == 0)) {
            p->restore_pkt_types = 0;
            if (btm_cb.trace_level >= 5) {
                LogMsg_2(0x000D0004, "btm mode change AFTER unsniffing; hci hdl 0x%x, types 0x%02x", hci_handle, p->pkt_types_mask);
            }
            btsnd_hcic_change_conn_type(p->hci_handle, p->pkt_types_mask);
        }
    }

    p_cb = &btm_cb.pm_mode_db[xx];
    p_cb->state = mode;
    p_cb->interval = interval;

    for (yy = 0; yy < BTM_MAX_PM_RECORDS; yy++) {
        if ((mode == BTM_PM_MD_ACTIVE) && (p_cb->req_mode[yy].mode == BTM_PM_MD_HOLD)) {
            p_cb->req_mode[yy].mode = BTM_PM_MD_ACTIVE;
        }
    }

    if (p_cb->chg_ind == TRUE) {
        btm_pm_snd_md_req(BTM_PM_SET_ONLY_ID, xx, NULL);
    }

    for (yy = 0; yy < BTM_MAX_PM_RECORDS; yy++) {
        if (btm_cb.pm_reg_db[yy].mask & BTM_PM_REG_NOTIF) {
            (*btm_cb.pm_reg_db[yy].cback)(p->remote_addr, mode, interval, hci_status);
        }
    }

    if (btm_cb.acl_db[xx].switch_role_state == BTM_ACL_SWKEY_STATE_MODE_CHANGE) {
        if (((p_dev_rec = btm_find_dev(btm_cb.acl_db[xx].remote_addr)) != NULL) &&
            (p_dev_rec->sec_flags & BTM_SEC_ENCRYPTED)) {
            if (btsnd_hcic_set_conn_encrypt(hci_handle, FALSE)) {
                btm_cb.acl_db[xx].switch_role_state = BTM_ACL_SWKEY_STATE_ENCRYPTION_OFF;
                return;
            }
        } else {
            if (btsnd_hcic_switch_role(btm_cb.acl_db[xx].remote_addr, (UINT8)!btm_cb.acl_db[xx].link_role)) {
                btm_cb.acl_db[xx].switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;
                return;
            }
        }

        btm_cb.acl_db[xx].switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;

        if (btm_cb.switch_role_ref_data.p_switch_role_cb) {
            btm_cb.switch_role_ref_data.status = hci_status;
            (*btm_cb.switch_role_ref_data.p_switch_role_cb)(&btm_cb.switch_role_ref_data);
            btm_cb.switch_role_ref_data.p_switch_role_cb = NULL;
        }
    }
}
