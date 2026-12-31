
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef signed char INT8;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define BD_ADDR_LEN 6
typedef UINT8 BD_ADDR[BD_ADDR_LEN];
#define DEV_CLASS_LEN 3
typedef UINT8 DEV_CLASS[DEV_CLASS_LEN];
#define BD_NAME_LEN 248
typedef UINT8 BD_NAME[BD_NAME_LEN];
#define BD_FEATURES_LEN 8
typedef UINT8 BD_FEATURES[BD_FEATURES_LEN];

#define MAX_L2CAP_LINKS 4

#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_BUSY 2
#define BTM_NO_RESOURCES 3
#define BTM_MODE_UNSUPPORTED 4
#define BTM_ILLEGAL_VALUE 5
#define BTM_WRONG_MODE 6
#define BTM_UNKNOWN_ADDR 7
#define BTM_DEVICE_TIMEOUT 8
#define BTM_BAD_VALUE_RET 9
#define BTM_ERR_PROCESSING 10

#define BTM_ACL_SWKEY_STATE_IDLE 0
#define BTM_ACL_SWKEY_STATE_MODE_CHANGE 1
#define BTM_ACL_SWKEY_STATE_ENCRYPTION_OFF 2
#define BTM_ACL_SWKEY_STATE_SWITCHING 3
#define BTM_ACL_SWKEY_STATE_ENCRYPTION_ON 4
#define BTM_ACL_SWKEY_STATE_IN_PROGRESS 5

#define BTM_ROLE_MASTER 0
#define BTM_ROLE_SLAVE 1

#define BTM_PM_MD_ACTIVE 0
#define BTM_PM_MD_HOLD 1
#define BTM_PM_MD_SNIFF 2
#define BTM_PM_MD_PARK 3
#define BTM_PM_SET_ONLY_ID 0x80

#define BTM_ENABLE_MASTER_SLAVE_SWITCH 0x0001
#define BTM_ENABLE_HOLD_MODE 0x0002
#define BTM_ENABLE_SNIFF_MODE 0x0004
#define BTM_ENABLE_PARK_MODE 0x0008

#define BTM_ACL_PKT_TYPES_MASK_DM1 0x0008
#define BTM_ACL_PKT_TYPES_MASK_DH1 0x0010
#define BTM_ACL_PKT_TYPES_MASK_DM3 0x0400
#define BTM_ACL_PKT_TYPES_MASK_DH3 0x0800
#define BTM_ACL_PKT_TYPES_MASK_DM5 0x4000
#define BTM_ACL_PKT_TYPES_MASK_DH5 0x8000
#define BTM_ACL_PKT_TYPES_MASK_NO_2_DH1 0x0002
#define BTM_ACL_PKT_TYPES_MASK_NO_3_DH1 0x0004
#define BTM_ACL_PKT_TYPES_MASK_NO_2_DH3 0x0100
#define BTM_ACL_PKT_TYPES_MASK_NO_3_DH3 0x0200
#define BTM_ACL_PKT_TYPES_MASK_NO_2_DH5 0x1000
#define BTM_ACL_PKT_TYPES_MASK_NO_3_DH5 0x2000

#define BTM_ACL_SUPPORTED_PKTS_MASK 0xCC18
#define BTM_ACL_EXCEPTION_PKTS_MASK 0x3306

#define HCI_PROTO_VERSION_2_0 3
#define HCI_ERR_PEER_USER 0x13
#define HCI_ERR_HW_FAILURE 0x03

#define BTU_TTYPE_BTM_ACL 9
#define BTM_DEV_REPLY_TIMEOUT 3
#define BTM_DEFAULT_LINK_SUPER_TOUT 0x7D00

#define BTM_TRACE_API 0x000D0002
#define BTM_TRACE_EVENT 0x000D0003
#define BTM_TRACE_DEBUG 0x000D0004

typedef struct {
    UINT8 pad[0x10];
    UINT32 param;
    UINT8 pad2[0x04];
} TIMER_LIST_ENT; /* 0x18 */

typedef void tBTM_CMPL_CB(void *p1);
typedef void tBTM_ACL_DB_CHANGE_CB(BD_ADDR p_bda, DEV_CLASS p_dc, BD_NAME p_name,
                                   BD_FEATURES features, BOOLEAN is_new);

typedef struct {
    UINT16 hci_handle;        /* 0x00 */
    UINT16 pkt_types_mask;    /* 0x02 */
    UINT16 restore_pkt_types; /* 0x04 */
    UINT16 clock_offset;      /* 0x06 */
    BD_ADDR remote_addr;      /* 0x08 */
    DEV_CLASS remote_dc;      /* 0x0E */
    BD_NAME remote_name;      /* 0x11 */
    UINT8 pad_109;            /* 0x109 */
    UINT16 manufacturer;      /* 0x10A */
    UINT16 lmp_subversion;    /* 0x10C */
    UINT16 link_super_tout;   /* 0x10E */
    BD_FEATURES features;     /* 0x110 */
    UINT8 lmp_version;        /* 0x118 */
    BOOLEAN in_use;           /* 0x119 */
    UINT8 link_role;          /* 0x11A */
    UINT8 switch_role_state;  /* 0x11B */
} tACL_CONN; /* 0x11C */

typedef struct {
    UINT8 hci_status;
    UINT8 role;
    BD_ADDR remote_bd_addr;
} tBTM_ROLE_SWITCH_CMPL; /* 0x08 */

typedef struct {
    UINT8 hci_version;
    UINT16 hci_revision;
    UINT8 lmp_version;
    UINT16 manufacturer;
    UINT16 lmp_subversion;
} tBTM_VERSION_INFO; /* 0x0A */

typedef struct {
    UINT8 pad_00[0x34];                       /* 0x0000 */
    tACL_CONN acl_db[MAX_L2CAP_LINKS];        /* 0x0034 .. 0x04A4 */
    UINT8 pad_4a4[0x20];                      /* 0x04A4 */
    UINT16 btm_def_link_policy;               /* 0x04C4 */
    UINT16 btm_def_link_super_tout;           /* 0x04C6 */
    tBTM_ACL_DB_CHANGE_CB *p_bl_changed_cb;   /* 0x04C8 */
    UINT8 pad_4cc[0xE0];                      /* 0x04CC */
    TIMER_LIST_ENT rlinkp_timer;              /* 0x05AC */
    tBTM_CMPL_CB *p_rlinkp_cmpl_cb;           /* 0x05C4 */
    TIMER_LIST_ENT rssi_timer;                /* 0x05C8 */
    tBTM_CMPL_CB *p_rssi_cmpl_cb;             /* 0x05E0 */
    TIMER_LIST_ENT lnk_quality_timer;         /* 0x05E4 */
    tBTM_CMPL_CB *p_lnk_qual_cmpl_cb;         /* 0x05FC */
    TIMER_LIST_ENT qossu_timer;               /* 0x0600 */
    tBTM_CMPL_CB *p_qossu_cmpl_cb;            /* 0x0618 */
    UINT8 pad_61c[0x08];                      /* 0x061C */
    tBTM_ROLE_SWITCH_CMPL switch_role_ref_data; /* 0x0624 */
    tBTM_CMPL_CB *p_switch_role_cb;           /* 0x062C */
    BD_ADDR local_addr;                       /* 0x0630 */
    tBTM_VERSION_INFO local_version;          /* 0x0636 */
    BD_FEATURES local_features;               /* 0x0640 */
    UINT8 pad_648[0x0C];                      /* 0x0648 */
    UINT16 btm_acl_pkt_types_supported;       /* 0x0654 */
    UINT8 pad_656[0x215E];                    /* 0x0656 */
    BD_ADDR connecting_bda;                   /* 0x27B4 */
    UINT8 pad_27ba[0x05];                     /* 0x27BA */
    UINT8 acl_disc_reason;                    /* 0x27BF */
    UINT8 trace_level;                        /* 0x27C0 */
} tBTM_CB;

typedef struct {
    UINT8 pad[0x7C];
    UINT16 hcit_acl_data_size;
    UINT16 hcit_acl_pkt_size;
} tBTU_CB;

typedef struct {
    UINT8 pad[0x76];
    UINT8 sec_flags;
    BD_FEATURES features;
} tBTM_SEC_DEV_REC;

typedef struct {
    UINT16 max;
    UINT16 min;
    UINT16 attempt;
    UINT16 timeout;
    UINT8 mode;
} tBTM_PM_PWR_MD;

typedef struct {
    UINT8 status;
    UINT8 hci_status;
    BD_ADDR rem_bda;
    UINT16 settings;
} tBTM_LINK_POLICY_RESULTS;

typedef struct {
    UINT8 qos_flags;
    UINT8 service_type;
    UINT32 token_rate;
    UINT32 token_bucket_size;
    UINT32 peak_bandwidth;
    UINT32 latency;
    UINT32 delay_variation;
} FLOW_SPEC;

typedef struct {
    FLOW_SPEC flow;
    UINT16 handle;
    UINT8 status;
} tBTM_QOS_SETUP_CMPL;

typedef struct {
    UINT8 status;
    UINT8 hci_status;
    INT8 rssi;
    BD_ADDR rem_bda;
} tBTM_RSSI_RESULTS;

typedef struct {
    UINT8 status;
    UINT8 hci_status;
    UINT8 link_quality;
    BD_ADDR rem_bda;
} tBTM_LINK_QUALITY_RESULTS;

extern tBTM_CB btm_cb;
extern tBTU_CB btu_cb;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);
extern int memcmp(const void *s1, const void *s2, unsigned long n);

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2,
                     UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);

extern void btm_pm_sm_alloc(UINT8 ind);
extern BOOLEAN btsnd_hcic_read_rmt_clk_offset(UINT16 handle);
extern BOOLEAN btsnd_hcic_rmt_ver_req(UINT16 handle);
extern BOOLEAN btsnd_hcic_rmt_features_req(UINT16 handle);
extern BOOLEAN btsnd_hcic_change_conn_type(UINT16 handle, UINT16 packet_types);
extern BOOLEAN btsnd_hcic_write_link_super_tout(UINT16 handle, UINT16 timeout);
extern BOOLEAN btsnd_hcic_write_policy_set(UINT16 handle, UINT16 settings);
extern BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);
extern BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role);
extern BOOLEAN btsnd_hcic_read_rssi(UINT16 handle);
extern BOOLEAN btsnd_hcic_get_link_quality(UINT16 handle);
extern BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason);
extern tBTM_SEC_DEV_REC *btm_find_dev_by_handle(UINT16 handle);
extern tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);
extern void l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason);
extern BOOLEAN btm_is_sco_active_by_bdaddr(BD_ADDR remote_bda);
extern UINT8 BTM_ReadPowerMode(BD_ADDR remote_bda, UINT8 *p_mode);
extern UINT8 BTM_SetPowerMode(UINT8 pm_id, BD_ADDR remote_bda, tBTM_PM_PWR_MD *p_mode);
extern UINT8 *BTM_ReadLocalFeatures(void);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);

void btm_acl_init(void);
UINT8 btm_handle_to_acl_index(UINT16 hci_handle);
void btm_acl_created(BD_ADDR bda, DEV_CLASS dc, BD_NAME bdn, UINT16 hci_handle, UINT8 link_role);
void btm_acl_removed(BD_ADDR bda);
void btm_acl_device_down(void);
UINT8 BTM_SwitchRole(BD_ADDR remote_bd_addr, UINT8 new_role, tBTM_CMPL_CB *p_cb);
void btm_acl_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable);
UINT8 BTM_SetLinkPolicy(BD_ADDR remote_bda, UINT16 *settings);
void BTM_SetDefaultLinkPolicy(UINT16 settings);
void btm_read_link_policy_complete(UINT8 *p);
void btm_read_remote_version_complete(UINT8 *p);
void btm_read_remote_features_complete(UINT8 *p);
void BTM_SetDefaultLinkSuperTout(UINT16 timeout);
BOOLEAN BTM_IsAclConnectionUp(BD_ADDR remote_bda);
UINT16 BTM_GetNumAclLinks(void);
UINT16 btm_get_acl_disc_reason_code(void);
UINT16 BTM_GetHCIConnHandle(BD_ADDR remote_bda);
void btm_process_clk_off_comp_evt(UINT16 hci_handle, UINT16 clock_offset);
void btm_acl_role_changed(UINT8 hci_status, BD_ADDR bd_addr, UINT8 new_role);
void btm_acl_timeout(TIMER_LIST_ENT *p_tle);
UINT16 btm_get_max_packet_size(BD_ADDR addr);
UINT8 BTM_AclRegisterForChanges(tBTM_ACL_DB_CHANGE_CB *p_cb);
void btm_qos_setup_complete(UINT8 status, UINT16 handle, FLOW_SPEC *p_flow);
UINT8 BTM_ReadRSSI(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb);
UINT8 BTM_ReadLinkQuality(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb);
void btm_read_rssi_complete(UINT8 *p);
void btm_read_link_quality_complete(UINT8 *p);
UINT8 btm_remove_acl(BD_ADDR bd_addr);
void btm_chg_all_acl_pkt_types(BOOLEAN entering_sco);

static tACL_CONN *btm_bda_to_acl(BD_ADDR bda) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT16 xx;

    for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
        if ((p->in_use) && (!memcmp(p->remote_addr, bda, BD_ADDR_LEN))) {
            return p;
        }
    }

    return NULL;
}

static UINT8 btm_set_packet_types(tACL_CONN *p, UINT16 pkt_types) {
    UINT16 temp_pkt_types;

    temp_pkt_types = (UINT16)(pkt_types & BTM_ACL_SUPPORTED_PKTS_MASK & btm_cb.btm_acl_pkt_types_supported);

    if (btm_cb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
        temp_pkt_types |= (UINT16)((pkt_types & BTM_ACL_EXCEPTION_PKTS_MASK) |
                                   (btm_cb.btm_acl_pkt_types_supported & BTM_ACL_EXCEPTION_PKTS_MASK));
    } else {
        temp_pkt_types &= ~BTM_ACL_EXCEPTION_PKTS_MASK;
    }

    if (btm_cb.trace_level >= 4) {
        LogMsg_1(BTM_TRACE_EVENT, "SetPacketType Mask -> 0x%04x", temp_pkt_types);
    }

    if (!btsnd_hcic_change_conn_type(p->hci_handle, temp_pkt_types)) {
        return BTM_NO_RESOURCES;
    }

    p->pkt_types_mask = temp_pkt_types;
    return BTM_CMD_STARTED;
}

static UINT8 BTM_SetLinkSuperTout(BD_ADDR remote_bda, UINT16 timeout) {
    tACL_CONN *p = btm_bda_to_acl(remote_bda);

    if (p != NULL) {
        p->link_super_tout = timeout;

        if (p->link_role == BTM_ROLE_MASTER) {
            if (!btsnd_hcic_write_link_super_tout(p->hci_handle, timeout)) {
                return BTM_NO_RESOURCES;
            }
            return BTM_CMD_STARTED;
        } else {
            return BTM_SUCCESS;
        }
    }

    return BTM_UNKNOWN_ADDR;
}

void btm_acl_init(void) {
    btm_cb.btm_def_link_super_tout = BTM_DEFAULT_LINK_SUPER_TOUT;
    btm_cb.acl_disc_reason = 0xFF;
}

UINT8 btm_handle_to_acl_index(UINT16 hci_handle) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT8 xx;

    for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
        if ((p->in_use) && (p->hci_handle == hci_handle)) {
            break;
        }
    }

    return xx;
}

void btm_acl_created(BD_ADDR bda, DEV_CLASS dc, BD_NAME bdn, UINT16 hci_handle, UINT8 link_role) {
    tBTM_SEC_DEV_REC *p_dev_rec = NULL;
    tACL_CONN *p;
    UINT8 yy;

    if ((p = btm_bda_to_acl(bda)) != NULL) {
        p->hci_handle = hci_handle;
        p->link_role = link_role;
        if (btm_cb.trace_level >= 4) {
            LogMsg_6(BTM_TRACE_EVENT,
                     "Duplicate btm_acl_created: RemBdAddr: %02x%02x%02x%02x%02x%02x",
                     bda[0], bda[1], bda[2], bda[3], bda[4], bda[5]);
        }
        return;
    }

    for (yy = 0, p = &btm_cb.acl_db[0]; yy < MAX_L2CAP_LINKS; yy++, p++) {
        if (!p->in_use) {
            p->in_use = TRUE;
            p->hci_handle = hci_handle;
            p->link_role = link_role;
            p->restore_pkt_types = 0;

            btm_pm_sm_alloc(yy);

            memcpy(p->remote_addr, bda, BD_ADDR_LEN);
            if (dc) {
                memcpy(p->remote_dc, dc, DEV_CLASS_LEN);
            }
            if (bdn) {
                memcpy(p->remote_name, bdn, BD_NAME_LEN);
            }

            btsnd_hcic_read_rmt_clk_offset(p->hci_handle);
            btsnd_hcic_rmt_ver_req(p->hci_handle);

            p_dev_rec = btm_find_dev_by_handle(hci_handle);
            if (p_dev_rec) {
                for (yy = 0; yy < BD_FEATURES_LEN; yy++) {
                    if (p_dev_rec->features[yy] != 0) {
                        memcpy(p->features, p_dev_rec->features, BD_FEATURES_LEN);

                        btm_set_packet_types(p, btm_cb.btm_acl_pkt_types_supported);

                        if (btm_cb.btm_def_link_policy) {
                            BTM_SetLinkPolicy(p->remote_addr, &btm_cb.btm_def_link_policy);
                        }

                        { UINT16 tout = btm_cb.btm_def_link_super_tout; BTM_SetLinkSuperTout(p->remote_addr, tout); }

                        if (btm_cb.p_bl_changed_cb) {
                            (*btm_cb.p_bl_changed_cb)(p->remote_addr, p->remote_dc, p->remote_name,
                                                      p->features, TRUE);
                        }
                        return;
                    }
                }
            }

            btsnd_hcic_rmt_features_req(p->hci_handle);
            return;
        }
    }
}

void btm_acl_removed(BD_ADDR bda) {
    tACL_CONN *p;

    p = btm_bda_to_acl(bda);
    if (p != NULL) {
        p->in_use = FALSE;
        if (btm_cb.p_bl_changed_cb) {
            (*btm_cb.p_bl_changed_cb)(bda, NULL, NULL, NULL, FALSE);
        }
    }
}

void btm_acl_device_down(void) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT16 xx;

    for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
        if (p->in_use) {
            l2c_link_hci_disc_comp(p->hci_handle, HCI_ERR_HW_FAILURE);
        }
    }
}

UINT8 BTM_SwitchRole(BD_ADDR remote_bd_addr, UINT8 new_role, tBTM_CMPL_CB *p_cb) {
    tACL_CONN *p;
    tBTM_SEC_DEV_REC *p_dev_rec = NULL;
    UINT8 status;
    UINT8 mode;
    tBTM_PM_PWR_MD settings;

    if (!(btm_cb.local_features[0] & 0x20)) {
        return BTM_MODE_UNSUPPORTED;
    }

    if ((p = btm_bda_to_acl(remote_bd_addr)) == NULL) {
        return BTM_UNKNOWN_ADDR;
    }

    if (p->link_role == new_role) {
        return BTM_SUCCESS;
    }

    if (btm_is_sco_active_by_bdaddr(remote_bd_addr) == TRUE) {
        return BTM_NO_RESOURCES;
    }

    if (p->switch_role_state != BTM_ACL_SWKEY_STATE_IDLE) {
        if (btm_cb.trace_level >= 5) {
            LogMsg_0(BTM_TRACE_DEBUG,
                     "Role change request declined since the previous request for this device is not completed ");
        }
        return BTM_BUSY;
    }

    memset(&btm_cb.switch_role_ref_data, 0, sizeof(tBTM_ROLE_SWITCH_CMPL));

    if ((status = BTM_ReadPowerMode(p->remote_addr, &mode)) != BTM_SUCCESS) {
        return status;
    }

    if (mode == BTM_PM_MD_PARK || mode == BTM_PM_MD_SNIFF) {
        settings.mode = BTM_PM_MD_ACTIVE;
        status = BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, p->remote_addr, &settings);
        if (status != BTM_CMD_STARTED) {
            return BTM_WRONG_MODE;
        }
        p->switch_role_state = BTM_ACL_SWKEY_STATE_MODE_CHANGE;
    } else if (((p_dev_rec = btm_find_dev(remote_bd_addr)) != NULL) &&
               (p_dev_rec->sec_flags & 0x04)) {
        if (!btsnd_hcic_set_conn_encrypt(p->hci_handle, FALSE)) {
            return BTM_NO_RESOURCES;
        }
        p->switch_role_state = BTM_ACL_SWKEY_STATE_ENCRYPTION_OFF;
    } else {
        if (!btsnd_hcic_switch_role(remote_bd_addr, new_role)) {
            return BTM_NO_RESOURCES;
        }
        p->switch_role_state = BTM_ACL_SWKEY_STATE_IN_PROGRESS;
    }

    memcpy(btm_cb.switch_role_ref_data.remote_bd_addr, remote_bd_addr, BD_ADDR_LEN);
    btm_cb.switch_role_ref_data.role = new_role;
    btm_cb.p_switch_role_cb = p_cb;
    return BTM_CMD_STARTED;
}

void btm_acl_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable) {
    tACL_CONN *p;
    UINT8 xx;
    (void)status;

    xx = btm_handle_to_acl_index(handle);
    if (xx < MAX_L2CAP_LINKS) {
        p = &btm_cb.acl_db[xx];
    } else {
        return;
    }

    if (p->switch_role_state == BTM_ACL_SWKEY_STATE_ENCRYPTION_OFF) {
        if (encr_enable) {
            p->switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;
        } else {
            p->switch_role_state = BTM_ACL_SWKEY_STATE_SWITCHING;
        }

        if (!btsnd_hcic_switch_role(p->remote_addr, (UINT8)(!p->link_role))) {
            p->switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;
            if (btm_cb.p_switch_role_cb) {
                (*btm_cb.p_switch_role_cb)(&btm_cb.switch_role_ref_data);
                btm_cb.p_switch_role_cb = NULL;
            }
        }
    } else if (p->switch_role_state == BTM_ACL_SWKEY_STATE_ENCRYPTION_ON) {
        p->switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;
        if (btm_cb.p_switch_role_cb) {
            (*btm_cb.p_switch_role_cb)(&btm_cb.switch_role_ref_data);
            btm_cb.p_switch_role_cb = NULL;
        }
    }
}

UINT8 BTM_SetLinkPolicy(BD_ADDR remote_bda, UINT16 *settings) {
    tACL_CONN *p;
    UINT8 *localFeatures = BTM_ReadLocalFeatures();

    if (*settings != 0) {
        if ((*settings & BTM_ENABLE_MASTER_SLAVE_SWITCH) && (!(localFeatures[0] & 0x20))) {
            *settings &= (~BTM_ENABLE_MASTER_SLAVE_SWITCH);
            if (btm_cb.trace_level >= 3) {
                LogMsg_1(BTM_TRACE_API,
                         "BTM_SetLinkPolicy switch not supported (settings: 0x%04x)", *settings);
            }
        }
        if ((*settings & BTM_ENABLE_HOLD_MODE) && (!(localFeatures[0] & 0x40))) {
            *settings &= (~BTM_ENABLE_HOLD_MODE);
            if (btm_cb.trace_level >= 3) {
                LogMsg_1(BTM_TRACE_API,
                         "BTM_SetLinkPolicy hold not supported (settings: 0x%04x)", *settings);
            }
        }
        if ((*settings & BTM_ENABLE_SNIFF_MODE) && (!(localFeatures[0] & 0x80))) {
            *settings &= (~BTM_ENABLE_SNIFF_MODE);
            if (btm_cb.trace_level >= 3) {
                LogMsg_1(BTM_TRACE_API,
                         "BTM_SetLinkPolicy sniff not supported (settings: 0x%04x)", *settings);
            }
        }
        if ((*settings & BTM_ENABLE_PARK_MODE) && (!(localFeatures[1] & 0x01))) {
            *settings &= (~BTM_ENABLE_PARK_MODE);
            if (btm_cb.trace_level >= 3) {
                LogMsg_1(BTM_TRACE_API,
                         "BTM_SetLinkPolicy park not supported (settings: 0x%04x)", *settings);
            }
        }
    }

    if ((p = btm_bda_to_acl(remote_bda)) != NULL) {
        return (UINT8)(btsnd_hcic_write_policy_set(p->hci_handle, *settings) ? BTM_CMD_STARTED
                                                                     : BTM_NO_RESOURCES);
    }

    return BTM_UNKNOWN_ADDR;
}

void BTM_SetDefaultLinkPolicy(UINT16 settings) {
    btm_cb.btm_def_link_policy = settings;
}

void btm_read_link_policy_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.p_rlinkp_cmpl_cb;
    tBTM_LINK_POLICY_RESULTS results;
    UINT16 handle;
    tACL_CONN *p_acl_cb = &btm_cb.acl_db[0];
    UINT16 index;

    btu_stop_timer(&btm_cb.rlinkp_timer);

    btm_cb.p_rlinkp_cmpl_cb = NULL;

    if (p_cb) {
        results.hci_status = *p++;

        if (results.hci_status == 0) {
            results.status = BTM_SUCCESS;
            handle = (UINT16)(p[0] + ((UINT16)p[1] << 8));
            p += 2;
            results.settings = (UINT16)(p[0] + ((UINT16)p[1] << 8));

            for (index = 0; index < MAX_L2CAP_LINKS; index++, p_acl_cb++) {
                if ((p_acl_cb->in_use) && (handle == p_acl_cb->hci_handle)) {
                    memcpy(results.rem_bda, p_acl_cb->remote_addr, BD_ADDR_LEN);
                    break;
                }
            }
        } else {
            results.status = BTM_ERR_PROCESSING;
        }

        (*p_cb)(&results);
    }
}

void btm_read_remote_version_complete(UINT8 *p) {
    tACL_CONN *p_acl_cb = &btm_cb.acl_db[0];
    UINT8 status = *p++;
    UINT16 handle;
    int xx;

    if (status == 0) {
        handle = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        p += 2;

        for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p_acl_cb++) {
            if ((p_acl_cb->in_use) && (p_acl_cb->hci_handle == handle)) {
                p_acl_cb->lmp_version = *p++;
                p_acl_cb->manufacturer = (UINT16)(p[0] + ((UINT16)p[1] << 8));
                p += 2;
                p_acl_cb->lmp_subversion = (UINT16)(p[0] + ((UINT16)p[1] << 8));
                break;
            }
        }
    }
}

void btm_read_remote_features_complete(UINT8 *p) {
    tACL_CONN *p_acl_cb = &btm_cb.acl_db[0];
    tBTM_SEC_DEV_REC *p_dev_rec;
    UINT8 status = *p++;
    UINT16 handle;
    int xx;

    if (status != 0) {
        return;
    }

    handle = (UINT16)(p[0] + ((UINT16)p[1] << 8));
    p += 2;

    for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p_acl_cb++) {
        if ((p_acl_cb->in_use) && (p_acl_cb->hci_handle == handle)) {
            p_acl_cb->features[0] = *p++;
            p_acl_cb->features[1] = *p++;
            p_acl_cb->features[2] = *p++;
            p_acl_cb->features[3] = *p++;
            p_acl_cb->features[4] = *p++;
            p_acl_cb->features[5] = *p++;
            p_acl_cb->features[6] = *p++;
            p_acl_cb->features[7] = *p++;

            p_dev_rec = btm_find_dev_by_handle(handle);
            if (p_dev_rec) {
                memcpy(p_dev_rec->features, p_acl_cb->features, BD_FEATURES_LEN);
            }

            btm_set_packet_types(p_acl_cb, btm_cb.btm_acl_pkt_types_supported);

            if (btm_cb.btm_def_link_policy) {
                BTM_SetLinkPolicy(p_acl_cb->remote_addr, &btm_cb.btm_def_link_policy);
            }

            { UINT16 tout = btm_cb.btm_def_link_super_tout; BTM_SetLinkSuperTout(p_acl_cb->remote_addr, tout); }

            if (btm_cb.p_bl_changed_cb) {
                (*btm_cb.p_bl_changed_cb)(p_acl_cb->remote_addr, p_acl_cb->remote_dc,
                                          p_acl_cb->remote_name, p_acl_cb->features, TRUE);
            }
            break;
        }
    }
}

void BTM_SetDefaultLinkSuperTout(UINT16 timeout) {
    btm_cb.btm_def_link_super_tout = timeout;
}

BOOLEAN BTM_IsAclConnectionUp(BD_ADDR remote_bda) {
    tACL_CONN *p;

    if (btm_cb.trace_level >= 3) {
        LogMsg_6(BTM_TRACE_API,
                 "BTM_ReadClockOffset: RemBdAddr: %02x%02x%02x%02x%02x%02x",
                 remote_bda[0], remote_bda[1], remote_bda[2], remote_bda[3], remote_bda[4],
                 remote_bda[5]);
    }

    p = btm_bda_to_acl(remote_bda);
    if (p != NULL) {
        return TRUE;
    }

    return FALSE;
}

UINT16 BTM_GetNumAclLinks(void) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT16 xx;
    UINT16 yy;

    for (xx = yy = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
        if (p->in_use) {
            yy++;
        }
    }

    return yy;
}

UINT16 btm_get_acl_disc_reason_code(void) {
    return btm_cb.acl_disc_reason;
}

UINT16 BTM_GetHCIConnHandle(BD_ADDR remote_bda) {
    tACL_CONN *p;

    p = btm_bda_to_acl(remote_bda);
    if (p != NULL) {
        return p->hci_handle;
    }

    return 0xFFFF;
}

void btm_process_clk_off_comp_evt(UINT16 hci_handle, UINT16 clock_offset) {
    UINT8 xx;

    if ((xx = btm_handle_to_acl_index(hci_handle)) < MAX_L2CAP_LINKS) {
        btm_cb.acl_db[xx].clock_offset = clock_offset;
    }
}

void btm_acl_role_changed(UINT8 hci_status, BD_ADDR bd_addr, UINT8 new_role) {
    UINT8 *p_bda = (bd_addr) ? bd_addr : btm_cb.connecting_bda;
    tACL_CONN *p = btm_bda_to_acl(p_bda);
    tBTM_ROLE_SWITCH_CMPL *p_data = &btm_cb.switch_role_ref_data;

    if (p == NULL) {
        return;
    }

    p_data->hci_status = hci_status;

    if (hci_status == 0) {
        p_data->role = new_role;
        memcpy(p_data->remote_bd_addr, p_bda, BD_ADDR_LEN);
        p->link_role = new_role;
    }

    if (bd_addr != NULL) {
        BTM_SetLinkSuperTout(p->remote_addr, p->link_super_tout);
    }

    if (p->switch_role_state == BTM_ACL_SWKEY_STATE_SWITCHING) {
        if (btsnd_hcic_set_conn_encrypt(p->hci_handle, TRUE)) {
            p->switch_role_state = BTM_ACL_SWKEY_STATE_ENCRYPTION_ON;
            return;
        }
    }

    if (p && p->switch_role_state == BTM_ACL_SWKEY_STATE_IN_PROGRESS) {
        p->switch_role_state = BTM_ACL_SWKEY_STATE_IDLE;
    }

    if (btm_cb.p_switch_role_cb) {
        (*btm_cb.p_switch_role_cb)(p_data);
        btm_cb.p_switch_role_cb = NULL;
    }

    if (btm_cb.trace_level >= 4) {
        LogMsg_2(BTM_TRACE_EVENT, "Role Switch Event: new_role 0x%02x, HCI Status 0x%02x",
                 p_data->role, p_data->hci_status);
    }
}

void btm_acl_timeout(TIMER_LIST_ENT *p_tle) {
    UINT32 timer_type = p_tle->param;

    if (timer_type == 4) {
        tBTM_CMPL_CB *p_cb = btm_cb.p_rlinkp_cmpl_cb;
        tBTM_LINK_POLICY_RESULTS results;

        results.status = BTM_ERR_PROCESSING;
        results.settings = 0;

        btm_cb.p_rlinkp_cmpl_cb = NULL;

        if (p_cb) {
            (*p_cb)(&results);
        }
    }
}

UINT16 btm_get_max_packet_size(BD_ADDR addr) {
    tACL_CONN *p = btm_bda_to_acl(addr);
    UINT16 pkt_types = 0;
    UINT16 pkt_size = 0;

    if (p != NULL) {
        pkt_types = p->pkt_types_mask;
    } else {
        if (memcmp(btm_cb.local_addr, addr, BD_ADDR_LEN) == 0) {
            pkt_types = btm_cb.btm_acl_pkt_types_supported;
        }
    }

    if (pkt_types) {
        if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_3_DH5)) {
            pkt_size = 1021;
        } else if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_2_DH5)) {
            pkt_size = 679;
        } else if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_3_DH3)) {
            pkt_size = 552;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DH5) {
            pkt_size = 339;
        } else if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_2_DH3)) {
            pkt_size = 367;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DM5) {
            pkt_size = 224;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DH3) {
            pkt_size = 183;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DM3) {
            pkt_size = 121;
        } else if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_3_DH1)) {
            pkt_size = 83;
        } else if (!(pkt_types & BTM_ACL_PKT_TYPES_MASK_NO_2_DH1)) {
            pkt_size = 54;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DH1) {
            pkt_size = 27;
        } else if (pkt_types & BTM_ACL_PKT_TYPES_MASK_DM1) {
            pkt_size = 17;
        }
    }

    if ((pkt_size == 1021) && (btu_cb.hcit_acl_data_size == 1017)) {
        pkt_size = 1017;
    }

    return pkt_size;
}

UINT8 BTM_AclRegisterForChanges(tBTM_ACL_DB_CHANGE_CB *p_cb) {
    if (!p_cb) {
        btm_cb.p_bl_changed_cb = NULL;
    } else if (btm_cb.p_bl_changed_cb) {
        return BTM_BUSY;
    } else {
        btm_cb.p_bl_changed_cb = p_cb;
    }

    return BTM_SUCCESS;
}

void btm_qos_setup_complete(UINT8 status, UINT16 handle, FLOW_SPEC *p_flow) {
    tBTM_CMPL_CB *p_cb = btm_cb.p_qossu_cmpl_cb;
    tBTM_QOS_SETUP_CMPL qossu;

    btu_stop_timer(&btm_cb.qossu_timer);

    btm_cb.p_qossu_cmpl_cb = NULL;

    if (p_cb) {
        qossu.status = status;
        qossu.handle = handle;
        if (p_flow != NULL) {
            qossu.flow.qos_flags = p_flow->qos_flags;
            qossu.flow.service_type = p_flow->service_type;
            qossu.flow.token_rate = p_flow->token_rate;
            qossu.flow.peak_bandwidth = p_flow->peak_bandwidth;
            qossu.flow.latency = p_flow->latency;
            qossu.flow.delay_variation = p_flow->delay_variation;
        }
        if (btm_cb.trace_level >= 5) {
            LogMsg_1(BTM_TRACE_DEBUG, "BTM: p_flow->delay_variation: 0x%02x",
                     p_flow->delay_variation);
        }
        (*p_cb)(&qossu);
    }
}

UINT8 BTM_ReadRSSI(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb) {
    tACL_CONN *p;

    if (btm_cb.trace_level >= 3) {
        LogMsg_6(BTM_TRACE_API, "BTM_ReadRSSI: RemBdAddr: %02x%02x%02x%02x%02x%02x",
                 remote_bda[0], remote_bda[1], remote_bda[2], remote_bda[3], remote_bda[4],
                 remote_bda[5]);
    }

    if (btm_cb.p_rssi_cmpl_cb) {
        return BTM_BUSY;
    }

    p = btm_bda_to_acl(remote_bda);
    if (p != NULL) {
        btu_start_timer(&btm_cb.rssi_timer, BTU_TTYPE_BTM_ACL, BTM_DEV_REPLY_TIMEOUT);

        btm_cb.p_rssi_cmpl_cb = p_cb;

        if (!btsnd_hcic_read_rssi(p->hci_handle)) {
            btm_cb.p_rssi_cmpl_cb = NULL;
            btu_stop_timer(&btm_cb.rssi_timer);
            return BTM_NO_RESOURCES;
        } else {
            return BTM_CMD_STARTED;
        }
    }

    return BTM_UNKNOWN_ADDR;
}

UINT8 BTM_ReadLinkQuality(BD_ADDR remote_bda, tBTM_CMPL_CB *p_cb) {
    tACL_CONN *p;

    if (btm_cb.trace_level >= 3) {
        LogMsg_6(BTM_TRACE_API, "BTM_ReadLinkQuality: RemBdAddr: %02x%02x%02x%02x%02x%02x",
                 remote_bda[0], remote_bda[1], remote_bda[2], remote_bda[3], remote_bda[4],
                 remote_bda[5]);
    }

    if (btm_cb.p_lnk_qual_cmpl_cb) {
        return BTM_BUSY;
    }

    p = btm_bda_to_acl(remote_bda);
    if (p != NULL) {
        btu_start_timer(&btm_cb.lnk_quality_timer, BTU_TTYPE_BTM_ACL, BTM_DEV_REPLY_TIMEOUT);

        btm_cb.p_lnk_qual_cmpl_cb = p_cb;

        if (!btsnd_hcic_get_link_quality(p->hci_handle)) {
            btu_stop_timer(&btm_cb.lnk_quality_timer);
            btm_cb.p_lnk_qual_cmpl_cb = NULL;
            return BTM_NO_RESOURCES;
        } else {
            return BTM_CMD_STARTED;
        }
    }

    return BTM_UNKNOWN_ADDR;
}

void btm_read_rssi_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.p_rssi_cmpl_cb;
    tBTM_RSSI_RESULTS results;
    UINT16 handle;
    tACL_CONN *p_acl_cb = &btm_cb.acl_db[0];
    UINT16 index;

    btu_stop_timer(&btm_cb.rssi_timer);

    btm_cb.p_rssi_cmpl_cb = NULL;

    if (p_cb) {
        results.hci_status = *p++;

        if (results.hci_status == 0) {
            results.status = BTM_SUCCESS;

            handle = (UINT16)(p[0] + ((UINT16)p[1] << 8));
            p += 2;
            results.rssi = (INT8)*p;

            if (btm_cb.trace_level >= 4) {
                LogMsg_2(BTM_TRACE_EVENT, "BTM RSSI Complete: rssi %d, hci status 0x%02x",
                         results.rssi, results.hci_status);
            }

            for (index = 0; index < MAX_L2CAP_LINKS; index++, p_acl_cb++) {
                if ((p_acl_cb->in_use) && (handle == p_acl_cb->hci_handle)) {
                    memcpy(results.rem_bda, p_acl_cb->remote_addr, BD_ADDR_LEN);
                    break;
                }
            }
        } else {
            results.status = BTM_ERR_PROCESSING;
        }

        (*p_cb)(&results);
    }
}

void btm_read_link_quality_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.p_lnk_qual_cmpl_cb;
    tBTM_LINK_QUALITY_RESULTS results;
    UINT16 handle;
    tACL_CONN *p_acl_cb = &btm_cb.acl_db[0];
    UINT16 index;

    btu_stop_timer(&btm_cb.rssi_timer);

    btm_cb.p_lnk_qual_cmpl_cb = NULL;

    if (p_cb) {
        results.hci_status = *p++;

        if (results.hci_status == 0) {
            results.status = BTM_SUCCESS;

            handle = (UINT16)(p[0] + ((UINT16)p[1] << 8));
            p += 2;
            results.link_quality = *p;

            if (btm_cb.trace_level >= 4) {
                LogMsg_2(BTM_TRACE_EVENT,
                         "BTM Link Quality Complete: Link Quality %d, hci status 0x%02x",
                         results.link_quality, results.hci_status);
            }

            for (index = 0; index < MAX_L2CAP_LINKS; index++, p_acl_cb++) {
                if ((p_acl_cb->in_use) && (handle == p_acl_cb->hci_handle)) {
                    memcpy(results.rem_bda, p_acl_cb->remote_addr, BD_ADDR_LEN);
                    break;
                }
            }
        } else {
            results.status = BTM_ERR_PROCESSING;
        }

        (*p_cb)(&results);
    }
}

UINT8 btm_remove_acl(BD_ADDR bd_addr) {
    UINT16 hci_handle = BTM_GetHCIConnHandle(bd_addr);

    if (!btsnd_hcic_disconnect(hci_handle, HCI_ERR_PEER_USER)) {
        return BTM_NO_RESOURCES;
    }

    return BTM_SUCCESS;
}

void btm_chg_all_acl_pkt_types(BOOLEAN entering_sco) {
    tACL_CONN *p = &btm_cb.acl_db[0];
    UINT8 xx;
    UINT16 new_pkt_type_mask;
    UINT8 mode;
    tBTM_PM_PWR_MD parms;

    if (entering_sco) {
        for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
            if (p->in_use) {
                if (btm_cb.trace_level >= 5) {
                    LogMsg_1(BTM_TRACE_DEBUG, "btm BEFORE SCO setting to 1 slot; hci hdl 0x%x",
                             p->hci_handle);
                }

                p->restore_pkt_types = p->pkt_types_mask;

                new_pkt_type_mask = BTM_ACL_PKT_TYPES_MASK_DM1 | BTM_ACL_PKT_TYPES_MASK_DH1;

                if (btm_cb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
                    new_pkt_type_mask |=
                        BTM_ACL_PKT_TYPES_MASK_NO_2_DH3 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH3 |
                        BTM_ACL_PKT_TYPES_MASK_NO_2_DH5 | BTM_ACL_PKT_TYPES_MASK_NO_3_DH5;
                }

                btm_set_packet_types(p, new_pkt_type_mask);
            }
        }
    } else {
        for (xx = 0; xx < MAX_L2CAP_LINKS; xx++, p++) {
            if ((p->in_use) && (p->restore_pkt_types != 0)) {
                if (BTM_ReadPowerMode(p->remote_addr, &mode) == BTM_SUCCESS) {
                    if (mode == BTM_PM_MD_SNIFF) {
                        if (btm_cb.trace_level >= 5) {
                            LogMsg_1(BTM_TRACE_DEBUG,
                                     "btm last SCO removed; unsniffing hci hdl 0x%x",
                                     p->hci_handle);
                        }
                        parms.mode = BTM_PM_MD_ACTIVE;
                        BTM_SetPowerMode(BTM_PM_SET_ONLY_ID, p->remote_addr, &parms);
                    } else {
                        if (btm_cb.trace_level >= 5) {
                            LogMsg_2(BTM_TRACE_DEBUG,
                                     "btm last SCO removed; hci hdl 0x%x, types 0x%02x",
                                     p->hci_handle, p->pkt_types_mask);
                        }
                        btm_set_packet_types(p, p->restore_pkt_types);
                        p->restore_pkt_types = 0;
                    }
                }
            }
        }
    }
}
