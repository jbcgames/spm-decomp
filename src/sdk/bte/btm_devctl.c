
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define BD_ADDR_LEN 6
typedef UINT8 BD_ADDR[BD_ADDR_LEN];
#define DEV_CLASS_LEN 3
typedef UINT8 DEV_CLASS[DEV_CLASS_LEN];
#define BD_FEATURES_LEN 8
typedef UINT8 BD_FEATURES[BD_FEATURES_LEN];
#define LINK_KEY_LEN 16
typedef UINT8 LINK_KEY[LINK_KEY_LEN];

#define BTM_MAX_LOC_BD_NAME_LEN 31

#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_BUSY 2
#define BTM_NO_RESOURCES 3
#define BTM_MODE_UNSUPPORTED 4
#define BTM_ILLEGAL_VALUE 5
#define BTM_DEV_RESET 12

#define BTM_DEV_STATE_WAIT_RESET_CMPLT 0
#define BTM_DEV_STATE_WAIT_AFTER_RESET 1
#define BTM_DEV_STATE_2 2
#define BTM_DEV_STATE_3 3
#define BTM_DEV_STATE_4 4
#define BTM_DEV_STATE_READY 5

#define BTM_DEV_STATUS_UP 0
#define BTM_DEV_STATUS_DOWN 1

#define BTM_DEV_RESET_MAX_RETRIES 5
#define BTM_DEV_RESET_TIMEOUT 4
#define BTM_DEV_RETRY_TIMEOUT 1

#define BTU_TTYPE_BTM_DEV_CTL 1
#define HCI_CMD_POOL_ID 2
#define HCI_PROTO_VERSION_2_0 3

#define BTM_TRACE_API 0x000D0002
#define BTM_TRACE_EVENT 0x000D0003
#define BTM_TRACE_DEBUG 0x000D0004

typedef struct {
    UINT8 pad[0x10];
    UINT32 param;
    UINT8 pad2[0x04];
} TIMER_LIST_ENT; /* 0x18 */

typedef void tBTM_CMPL_CB(void *p1);
typedef void tBTM_DEV_STATUS_CB(UINT8 status);
typedef void tBTM_VS_EVT_CB(UINT8 len, UINT8 *p);

typedef struct {
    UINT16 opcode;
    UINT16 param_len;
    UINT8 p_param_buf[256];
} tBTM_VSC_CMPL;

typedef void tBTM_VSC_CMPL_CB(tBTM_VSC_CMPL *p1);

typedef struct {
    UINT8 hci_version;
    UINT16 hci_revision;
    UINT8 lmp_version;
    UINT16 manufacturer;
    UINT16 lmp_subversion;
} tBTM_VERSION_INFO; /* 0x0A */

typedef struct {
    UINT8 event;
    UINT8 status;
    UINT16 max_keys;
    UINT16 read_keys;
} tBTM_READ_STORED_LINK_KEY_COMPLETE;

typedef struct {
    UINT8 event;
    UINT8 status;
    UINT8 num_keys;
} tBTM_WRITE_STORED_LINK_KEY_COMPLETE;

typedef struct {
    UINT8 event;
    UINT8 status;
    UINT16 num_keys;
} tBTM_DELETE_STORED_LINK_KEY_COMPLETE;

typedef struct {
    UINT8 event;
    UINT8 num_keys;
} tBTM_RETURN_LINK_KEYS_EVT;

typedef struct {
    BD_ADDR bd_addr;
    LINK_KEY link_key;
} tBTM_BD_ADDR_LINK_KEY_PAIR;

typedef struct {
    char bd_name[BTM_MAX_LOC_BD_NAME_LEN + 1]; /* 0x0000 */
    UINT8 pin_type;                             /* 0x0020 */
    UINT8 pin_code_len;                         /* 0x0021 */
    UINT8 pin_code[16];                         /* 0x0022 */
} tBTM_CFG;

typedef struct {
    tBTM_DEV_STATUS_CB *p_dev_status_cb;        /* 0x0568 */
    tBTM_VS_EVT_CB *p_vend_spec_cb;             /* 0x056C */
    tBTM_CMPL_CB *p_stored_link_key_cmpl_cb;    /* 0x0570 */
    TIMER_LIST_ENT reset_timer;                 /* 0x0574 */
    tBTM_CMPL_CB *p_reset_cmpl_cb;              /* 0x058C */
    TIMER_LIST_ENT rln_timer;                   /* 0x0590 */
    tBTM_CMPL_CB *p_rln_cmpl_cb;                /* 0x05A8 */
    TIMER_LIST_ENT rlinkp_timer;                /* 0x05AC */
    tBTM_CMPL_CB *p_rlinkp_cmpl_cb;             /* 0x05C4 */
    TIMER_LIST_ENT rssi_timer;                  /* 0x05C8 */
    tBTM_CMPL_CB *p_rssi_cmpl_cb;               /* 0x05E0 */
    TIMER_LIST_ENT lnk_quality_timer;           /* 0x05E4 */
    tBTM_CMPL_CB *p_lnk_qual_cmpl_cb;           /* 0x05FC */
    TIMER_LIST_ENT qossu_timer;                 /* 0x0600 */
    tBTM_CMPL_CB *p_qossu_cmpl_cb;              /* 0x0618 */
    tBTM_VSC_CMPL_CB *p_vsc_cmpl_cb;            /* 0x061C */
    tBTM_CMPL_CB *p_reset_only_cmpl_cb;         /* 0x0620 */
    UINT8 pad_624[0x0C];                        /* 0x0624 */
    BD_ADDR local_addr;                         /* 0x0630 */
    tBTM_VERSION_INFO local_version;            /* 0x0636 */
    BD_FEATURES local_features;                 /* 0x0640 */
    DEV_CLASS dev_class;                        /* 0x0648 */
    UINT16 page_timeout;                        /* 0x064C */
    UINT8 state;                                /* 0x064E */
    UINT8 retry_count;                          /* 0x064F */
    BOOLEAN vsc_busy;                           /* 0x0650 */
} tBTM_DEVCB;

typedef struct {
    tBTM_CFG cfg;                               /* 0x0000 .. 0x0032 */
    UINT8 pad_32[0x492];                        /* 0x0032 */
    UINT16 btm_def_link_policy;                 /* 0x04C4 */
    UINT8 pad_4c6[0xA2];                        /* 0x04C6 */
    tBTM_DEVCB devcb;                           /* 0x0568 .. 0x0654 */
    UINT16 btm_acl_pkt_types_supported;         /* 0x0654 */
    UINT16 btm_sco_pkt_types_supported;         /* 0x0656 */
    UINT8 pad_658[0x1044];                      /* 0x0658 */
    UINT16 page_scan_window;                    /* 0x169C */
    UINT16 page_scan_period;                    /* 0x169E */
    UINT16 inq_scan_window;                     /* 0x16A0 */
    UINT16 inq_scan_period;                     /* 0x16A2 */
    UINT16 inq_scan_type;                       /* 0x16A4 */
    UINT16 page_scan_type;                      /* 0x16A6 */
    UINT8 pad_16a8[0x260];                      /* 0x16A8 */
    BOOLEAN esco_supported;                     /* 0x1908 */
    UINT8 pad_1909[0xEB4];                      /* 0x1909 */
    UINT8 first_disabled_channel;               /* 0x27BD */
    UINT8 last_disabled_channel;                /* 0x27BE */
    UINT8 acl_disc_reason;                      /* 0x27BF */
    UINT8 trace_level;                          /* 0x27C0 */
} tBTM_CB;

typedef struct {
    UINT8 pad[0x7C];
    UINT16 hcit_acl_data_size;
    UINT16 hcit_acl_pkt_size;
} tBTU_CB;

extern tBTM_CB btm_cb;
extern tBTU_CB btu_cb;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);
extern char *strncpy(char *dst, const char *src, unsigned long n);

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2,
                     UINT32 p3, UINT32 p4);

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void *GKI_getbuf(UINT16 size);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void btm_inq_db_reset(void);
extern void btm_discovery_db_reset(void);
extern void btm_acl_device_down(void);
extern void l2cu_device_reset(void);
extern void l2c_link_processs_num_bufs(UINT16 num_lm_acl_bufs);
extern void btm_pm_reset(void);
extern void btm_sec_dev_reset(void);
extern UINT8 BTM_SetPinType(UINT8 pin_type, UINT8 *pin_code, UINT8 pin_code_len);
extern UINT8 BTM_SetInquiryMode(UINT8 mode);
extern UINT8 BTM_SetPageScanType(UINT16 scan_type);
extern UINT8 BTM_SetInquiryScanType(UINT16 scan_type);

extern BOOLEAN btsnd_hcic_reset(void);
extern BOOLEAN btsnd_hcic_set_afh_channels(UINT8 first, UINT8 last);
extern void btsnd_hcic_read_buffer_size(void *buffer);
extern void btsnd_hcic_write_dev_class(void *buffer, DEV_CLASS dev_class);
extern void btsnd_hcic_change_name(void *buffer, UINT8 *name);
extern BOOLEAN btsnd_hcic_set_host_buf_size(UINT16 acl_len, UINT8 sco_len, UINT16 acl_num,
                                            UINT16 sco_num);
extern BOOLEAN btsnd_hcic_read_local_ver(void);
extern BOOLEAN btsnd_hcic_read_bd_addr(void);
extern BOOLEAN btsnd_hcic_read_local_features(void);
extern void btsnd_hcic_vendor_spec_cmd(void *buffer, UINT16 opcode, UINT8 len, UINT8 *p_data);
extern void btsnd_hcic_write_page_tout(void *buffer, UINT16 timeout);
extern void btsnd_hcic_read_stored_key(void *buffer, BD_ADDR bd_addr, BOOLEAN read_all_flag);
extern void btsnd_hcic_write_stored_key(void *buffer, UINT8 num_keys, BD_ADDR *bd_addr,
                                        LINK_KEY *link_key);
extern BOOLEAN btsnd_hcic_delete_stored_key(BD_ADDR bd_addr, BOOLEAN delete_all_flag);

void btm_dev_init(void);
void btm_db_reset(void);
void BTM_DeviceReset(tBTM_CMPL_CB *p_cb);
void BTM_SendHciReset(tBTM_CMPL_CB *p_cb);
BOOLEAN BTM_IsDeviceUp(void);
UINT8 BTM_SetAfhChannels(UINT8 first, UINT8 last);
void btm_dev_timeout(TIMER_LIST_ENT *p_tle);
void btm_reset_complete(void);
void btm_read_hci_buf_size_complete(UINT8 *p, UINT16 evt_len);
void btm_read_local_version_complete(UINT8 *p, UINT16 evt_len);
void btm_read_local_features_complete(UINT8 *p);
UINT8 BTM_SetLocalDeviceName(char *p_name);
void btm_read_local_name_complete(UINT8 *p, UINT16 evt_len);

UINT8 BTM_ReadLocalDeviceAddr(tBTM_CMPL_CB *p_cb);
void btm_read_local_addr_complete(UINT8 *param, UINT16 evt_len);

UINT8 BTM_ReadLocalVersion(tBTM_VERSION_INFO *p_vers);
UINT8 BTM_SetDeviceClass(DEV_CLASS dev_class);
UINT8 *BTM_ReadDeviceClass(void);
UINT8 *BTM_ReadLocalFeatures(void);
tBTM_DEV_STATUS_CB *BTM_RegisterForDeviceStatusNotif(tBTM_DEV_STATUS_CB *p_cb);
UINT8 BTM_VendorSpecificCommand(UINT16 opcode, UINT8 param_len, UINT8 *p_param_buf,
                                tBTM_VSC_CMPL_CB *p_cb);
void btm_vsc_complete(UINT8 *p, UINT16 opcode, UINT16 evt_len);

UINT8 BTM_RegisterForVSEvents(tBTM_VS_EVT_CB *p_cb);
void btm_vendor_specific_evt(UINT8 *p, UINT8 evt_len);

UINT8 BTM_WritePageTimeout(UINT16 timeout);
UINT8 BTM_ReadStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB *p_cb);
UINT8 BTM_WriteStoredLinkKey(UINT8 num_keys, BD_ADDR *bd_addr, LINK_KEY *link_key,
                             tBTM_CMPL_CB *p_cb);
UINT8 BTM_DeleteStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB *p_cb);
void btm_read_stored_link_key_complete(UINT8 *p);
void btm_write_stored_link_key_complete(UINT8 *p);
void btm_delete_stored_link_key_complete(UINT8 *p);
void btm_return_link_keys_evt(tBTM_RETURN_LINK_KEYS_EVT *result);
void btm_report_device_status(UINT8 status);

static void btm_dev_reset(void) {
    btm_cb.devcb.state = BTM_DEV_STATE_WAIT_RESET_CMPLT;
    btm_cb.devcb.retry_count = BTM_DEV_RESET_MAX_RETRIES;
    btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_RESET_TIMEOUT);
    btsnd_hcic_reset();
}

static void btm_get_hci_buf_size(void) {
    UINT8 *p;

    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
        return;
    }

    btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_RETRY_TIMEOUT);

    if ((p = (UINT8 *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        btsnd_hcic_read_buffer_size(p);
    }
}

static void btm_get_local_version(void) {
    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
        return;
    }

    btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_RETRY_TIMEOUT);
    btsnd_hcic_read_local_ver();
    btsnd_hcic_read_bd_addr();
    btm_pm_reset();
}

static void btm_get_local_features(void) {
    if (--btm_cb.devcb.retry_count == 0) {
        btm_dev_reset();
        return;
    }

    btu_start_timer(&btm_cb.devcb.reset_timer, BTU_TTYPE_BTM_DEV_CTL, BTM_DEV_RETRY_TIMEOUT);
    btsnd_hcic_read_local_features();
}

static void btm_continue_reset(void) {
    btm_cb.devcb.state = BTM_DEV_STATE_2;
    btm_cb.devcb.retry_count = BTM_DEV_RESET_MAX_RETRIES;
    btm_get_hci_buf_size();

    BTM_SetDeviceClass(btm_cb.devcb.dev_class);
    BTM_SetLocalDeviceName(btm_cb.cfg.bd_name);
    BTM_SetPinType(btm_cb.cfg.pin_type, btm_cb.cfg.pin_code, btm_cb.cfg.pin_code_len);
}

void btm_dev_init(void) {
    static const DEV_CLASS default_dev_class = { 0, 0, 0 };

    memcpy(btm_cb.devcb.dev_class, default_dev_class, DEV_CLASS_LEN);
    btm_cb.devcb.page_timeout = 5120;

    btm_cb.devcb.reset_timer.param = 1;
    btm_cb.devcb.rln_timer.param = 2;
    btm_cb.devcb.rlinkp_timer.param = 4;

    btm_cb.btm_acl_pkt_types_supported = 0xCC18;
    btm_cb.btm_sco_pkt_types_supported = 0x003F;

    btm_cb.first_disabled_channel = 0xFF;
    btm_cb.last_disabled_channel = 0xFF;

    btm_dev_reset();
}

void btm_db_reset(void) {
    tBTM_CMPL_CB *p_cb;
    UINT8 status = BTM_DEV_RESET;

    btm_inq_db_reset();
    btm_discovery_db_reset();

    if (btm_cb.devcb.p_rln_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rln_cmpl_cb;
        btm_cb.devcb.p_rln_cmpl_cb = NULL;
        if (p_cb) {
            (*p_cb)(NULL);
        }
    }

    if (btm_cb.devcb.p_rlinkp_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rlinkp_cmpl_cb;
        btm_cb.devcb.p_rlinkp_cmpl_cb = NULL;
        if (p_cb) {
            (*p_cb)(&status);
        }
    }

    if (btm_cb.devcb.p_rssi_cmpl_cb) {
        p_cb = btm_cb.devcb.p_rssi_cmpl_cb;
        btm_cb.devcb.p_rssi_cmpl_cb = NULL;
        if (p_cb) {
            (*p_cb)(&status);
        }
    }
}

void BTM_DeviceReset(tBTM_CMPL_CB *p_cb) {
    if ((!btm_cb.devcb.p_reset_cmpl_cb) || (btm_cb.devcb.p_reset_cmpl_cb == p_cb)) {
        btm_acl_device_down();
        btm_db_reset();

        btm_cb.devcb.p_reset_cmpl_cb = p_cb;
        btm_dev_reset();

        btm_report_device_status(BTM_DEV_STATUS_DOWN);
    }
}

void BTM_SendHciReset(tBTM_CMPL_CB *p_cb) {
    if ((!btm_cb.devcb.p_reset_cmpl_cb) || (btm_cb.devcb.p_reset_cmpl_cb == p_cb) ||
        (btm_cb.devcb.p_reset_only_cmpl_cb == p_cb)) {
        btm_acl_device_down();
        btm_db_reset();

        btm_cb.devcb.p_reset_only_cmpl_cb = p_cb;
        btm_dev_reset();

        btm_report_device_status(BTM_DEV_STATUS_DOWN);
    }
}

BOOLEAN BTM_IsDeviceUp(void) {
    return (BOOLEAN)(btm_cb.devcb.state == BTM_DEV_STATE_READY);
}

UINT8 BTM_SetAfhChannels(UINT8 first, UINT8 last) {
    if (btm_cb.trace_level >= 3) {
        LogMsg_4(BTM_TRACE_API, "BTM_SetAfhChannels first: %d (%d) last: %d (%d)",
                 first, btm_cb.first_disabled_channel, last, btm_cb.last_disabled_channel);
    }

    if (!(btm_cb.devcb.local_features[5] & 0x08) &&
        !(btm_cb.devcb.local_features[4] & 0x10) &&
        !(btm_cb.devcb.local_features[5] & 0x10)) {
        return BTM_MODE_UNSUPPORTED;
    }

    if ((btm_cb.first_disabled_channel != first) || (btm_cb.last_disabled_channel != last)) {
        if (btsnd_hcic_set_afh_channels(first, last)) {
            btm_cb.first_disabled_channel = first;
            btm_cb.last_disabled_channel = last;
        } else {
            return BTM_NO_RESOURCES;
        }
    }

    return BTM_SUCCESS;
}

void btm_dev_timeout(TIMER_LIST_ENT *p_tle) {
    UINT32 timer_type = p_tle->param;

    if (timer_type == 1) {
        switch (btm_cb.devcb.state) {
        case BTM_DEV_STATE_WAIT_RESET_CMPLT:
            btm_dev_reset();
            break;

        case BTM_DEV_STATE_WAIT_AFTER_RESET:
            btm_continue_reset();
            break;

        case BTM_DEV_STATE_2:
            btm_get_hci_buf_size();
            break;

        case BTM_DEV_STATE_3:
            btm_get_local_version();
            break;

        default:
            break;
        }
    } else if (timer_type == 2) {
        tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_rln_cmpl_cb;

        btm_cb.devcb.p_rln_cmpl_cb = NULL;
        if (p_cb) {
            (*p_cb)(NULL);
        }
    }
}

void btm_reset_complete(void) {
    tBTM_CMPL_CB *p_cb;

    if (btm_cb.trace_level >= 4) {
        LogMsg_0(BTM_TRACE_EVENT, "btm_reset_complete");
    }

    if (btm_cb.devcb.p_reset_only_cmpl_cb) {
        p_cb = btm_cb.devcb.p_reset_only_cmpl_cb;
        btm_cb.devcb.p_reset_only_cmpl_cb = NULL;
        (*p_cb)(NULL);
        return;
    }

    if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT) {
        l2cu_device_reset();

        btm_cb.inq_scan_window = 0x0012;
        btm_cb.inq_scan_period = 0x0800;
        btm_cb.inq_scan_type = 0;

        btm_cb.page_scan_window = 0x0012;
        btm_cb.page_scan_period = 0x0800;
        btm_cb.page_scan_type = 0;

        btm_continue_reset();
    }
}

void btm_read_hci_buf_size_complete(UINT8 *p, UINT16 evt_len) {
    UINT8 status = *p++;
    UINT16 lm_num_acl_bufs;

    (void)evt_len;
    if (status == 0) {
        btu_cb.hcit_acl_data_size = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        p += 2;
        p++;
        lm_num_acl_bufs = (UINT16)(p[0] + ((UINT16)p[1] << 8));

        btu_cb.hcit_acl_pkt_size = (UINT16)(btu_cb.hcit_acl_data_size + 4);

        l2c_link_processs_num_bufs(lm_num_acl_bufs);

        btsnd_hcic_set_host_buf_size(0x069B, 0x1E, 0x14, 0x0A);
    }

    btm_cb.devcb.state = BTM_DEV_STATE_3;
    btm_cb.devcb.retry_count = BTM_DEV_RESET_MAX_RETRIES;
    btm_get_local_version();
}

void btm_read_local_version_complete(UINT8 *p, UINT16 evt_len) {
    tBTM_VERSION_INFO *p_vi = &btm_cb.devcb.local_version;
    UINT8 status = *p++;

    (void)evt_len;
    if (status == 0) {
        p_vi->hci_version = *p++;
        p_vi->hci_revision = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        p += 2;
        p_vi->lmp_version = *p++;
        p_vi->manufacturer = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        p += 2;
        p_vi->lmp_subversion = (UINT16)(p[0] + ((UINT16)p[1] << 8));
    }

    btm_cb.devcb.state = BTM_DEV_STATE_4;
    btm_cb.devcb.retry_count = BTM_DEV_RESET_MAX_RETRIES;
    btm_get_local_features();
}

void btm_read_local_features_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_reset_cmpl_cb;
    UINT8 status = *p++;
    UINT16 xx;
    UINT8 last;
    UINT8 first;

    btm_cb.devcb.p_reset_cmpl_cb = NULL;

    if (status == 0) {
        btm_cb.devcb.state = BTM_DEV_STATE_READY;

        for (xx = 0; xx < BD_FEATURES_LEN; xx++) {
            btm_cb.devcb.local_features[xx] = *p++;
        }

        btm_cb.btm_acl_pkt_types_supported = 0x0018;

        if (btm_cb.devcb.local_features[0] & 0x01) {
            btm_cb.btm_acl_pkt_types_supported |= 0x0C00;
        }
        if (btm_cb.devcb.local_features[0] & 0x02) {
            btm_cb.btm_acl_pkt_types_supported |= 0xC000;
        }

        if (btm_cb.devcb.local_version.hci_version >= HCI_PROTO_VERSION_2_0) {
            if (!(btm_cb.devcb.local_features[3] & 0x02)) {
                btm_cb.btm_acl_pkt_types_supported |= 0x1102;
            }
            if (!(btm_cb.devcb.local_features[3] & 0x04)) {
                btm_cb.btm_acl_pkt_types_supported |= 0x2204;
            }

            if ((btm_cb.devcb.local_features[3] & 0x02) ||
                (btm_cb.devcb.local_features[3] & 0x04)) {
                if (!(btm_cb.devcb.local_features[4] & 0x80)) {
                    btm_cb.btm_acl_pkt_types_supported |= 0x0300;
                }
                if (!(btm_cb.devcb.local_features[5] & 0x01)) {
                    btm_cb.btm_acl_pkt_types_supported |= 0x3000;
                }
            }
        }

        if (btm_cb.trace_level >= 5) {
            LogMsg_1(BTM_TRACE_DEBUG, "Local supported ACL packet types: 0x%04x",
                     btm_cb.btm_acl_pkt_types_supported);
        }

        btm_cb.btm_sco_pkt_types_supported = 0;
        btm_cb.esco_supported = FALSE;

        if (btm_cb.devcb.local_features[1] & 0x08) {
            btm_cb.btm_sco_pkt_types_supported = 0x0001;
            if (btm_cb.devcb.local_features[1] & 0x10) {
                btm_cb.btm_sco_pkt_types_supported |= 0x0002;
            }
            if (btm_cb.devcb.local_features[1] & 0x20) {
                btm_cb.btm_sco_pkt_types_supported |= 0x0004;
            }
        }

        if (btm_cb.devcb.local_features[3] & 0x80) {
            btm_cb.btm_sco_pkt_types_supported |= 0x0008;
        }
        if (btm_cb.devcb.local_features[4] & 0x01) {
            btm_cb.btm_sco_pkt_types_supported |= 0x0010;
        }
        if (btm_cb.devcb.local_features[4] & 0x02) {
            btm_cb.btm_sco_pkt_types_supported |= 0x0020;
        }

        if (btm_cb.btm_sco_pkt_types_supported & 0x0038) {
            btm_cb.esco_supported = TRUE;

            if (btm_cb.devcb.local_features[5] & 0x20) {
                if (!(btm_cb.devcb.local_features[5] & 0x80)) {
                    btm_cb.btm_sco_pkt_types_supported |= 0x0100;
                }
            } else {
                btm_cb.btm_sco_pkt_types_supported |= 0x0140;
            }

            if (btm_cb.devcb.local_features[5] & 0x40) {
                if (!(btm_cb.devcb.local_features[5] & 0x80)) {
                    btm_cb.btm_sco_pkt_types_supported |= 0x0200;
                }
            } else {
                btm_cb.btm_sco_pkt_types_supported |= 0x0280;
            }
        }

        if (btm_cb.trace_level >= 5) {
            LogMsg_1(BTM_TRACE_DEBUG, "Local supported SCO packet types: 0x%04x",
                     btm_cb.btm_sco_pkt_types_supported);
        }

        if (btm_cb.devcb.local_features[0] & 0x20) {
            btm_cb.btm_def_link_policy |= 0x0001;
        } else {
            btm_cb.btm_def_link_policy &= (UINT16)(~0x0001);
        }

        if (btm_cb.devcb.local_features[0] & 0x40) {
            btm_cb.btm_def_link_policy |= 0x0002;
        } else {
            btm_cb.btm_def_link_policy &= (UINT16)(~0x0002);
        }

        if (btm_cb.devcb.local_features[0] & 0x80) {
            btm_cb.btm_def_link_policy |= 0x0004;
        } else {
            btm_cb.btm_def_link_policy &= (UINT16)(~0x0004);
        }

        if (btm_cb.devcb.local_features[1] & 0x01) {
            btm_cb.btm_def_link_policy |= 0x0008;
        } else {
            btm_cb.btm_def_link_policy &= (UINT16)(~0x0008);
        }

        btm_sec_dev_reset();

        if (btm_cb.last_disabled_channel != 0xFF) {
            last = btm_cb.last_disabled_channel;
            first = btm_cb.first_disabled_channel;
            btm_cb.last_disabled_channel = 0xFF;
            btm_cb.first_disabled_channel = 0xFF;
            BTM_SetAfhChannels(first, last);
        }

        if (btm_cb.devcb.local_features[3] & 0x40) {
            BTM_SetInquiryMode(1);
        }

        BTM_SetPageScanType(1);
        BTM_SetInquiryScanType(1);

        btm_report_device_status(BTM_DEV_STATUS_UP);

        if (p_cb) {
            (*p_cb)(NULL);
        }
    }
}

UINT8 BTM_SetLocalDeviceName(char *p_name) {
    UINT8 *p;

    if (!p_name) {
        return BTM_ILLEGAL_VALUE;
    }

    if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT ||
        btm_cb.devcb.state == BTM_DEV_STATE_WAIT_AFTER_RESET) {
        return BTM_DEV_RESET;
    }

    if ((p = (UINT8 *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        if (btm_cb.cfg.bd_name != p_name) {
            memset(btm_cb.cfg.bd_name, 0, BTM_MAX_LOC_BD_NAME_LEN + 1);
            strncpy(btm_cb.cfg.bd_name, p_name, BTM_MAX_LOC_BD_NAME_LEN);
        }
        btsnd_hcic_change_name(p, (UINT8 *)btm_cb.cfg.bd_name);
        return BTM_CMD_STARTED;
    } else {
        return BTM_NO_RESOURCES;
    }
}

void btm_read_local_name_complete(UINT8 *p, UINT16 evt_len) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_rln_cmpl_cb;
    UINT8 status;
    (void)evt_len;

    btu_stop_timer(&btm_cb.devcb.rln_timer);

    btm_cb.devcb.p_rln_cmpl_cb = NULL;

    if (p_cb) {
        status = *p;

        if (status == 0) {
            (*p_cb)(p + 1);
        } else {
            (*p_cb)(NULL);
        }
    }
}

UINT8 BTM_ReadLocalDeviceAddr(tBTM_CMPL_CB *p_cb) {
    if (p_cb) {
        (*p_cb)(btm_cb.devcb.local_addr);
    }

    return BTM_SUCCESS;
}

void btm_read_local_addr_complete(UINT8 *param, UINT16 evt_len) {
    UINT8 status = *param++;
    (void)evt_len;

    if (status == 0) {
        btm_cb.devcb.local_addr[5] = *param++;
        btm_cb.devcb.local_addr[4] = *param++;
        btm_cb.devcb.local_addr[3] = *param++;
        btm_cb.devcb.local_addr[2] = *param++;
        btm_cb.devcb.local_addr[1] = *param++;
        btm_cb.devcb.local_addr[0] = *param++;
    }
}

UINT8 BTM_ReadLocalVersion(tBTM_VERSION_INFO *p_vers) {
    if (btm_cb.devcb.state < BTM_DEV_STATE_4) {
        return BTM_DEV_RESET;
    }

    *p_vers = btm_cb.devcb.local_version;

    return BTM_SUCCESS;
}

UINT8 BTM_SetDeviceClass(DEV_CLASS dev_class) {
    UINT8 *p;

    memcpy(btm_cb.devcb.dev_class, dev_class, DEV_CLASS_LEN);

    if (btm_cb.devcb.state == BTM_DEV_STATE_WAIT_RESET_CMPLT ||
        btm_cb.devcb.state == BTM_DEV_STATE_WAIT_AFTER_RESET) {
        return BTM_DEV_RESET;
    }

    if ((p = (UINT8 *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        btsnd_hcic_write_dev_class(p, dev_class);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

UINT8 *BTM_ReadDeviceClass(void) {
    return (UINT8 *)btm_cb.devcb.dev_class;
}

UINT8 *BTM_ReadLocalFeatures(void) {
    return (UINT8 *)btm_cb.devcb.local_features;
}

tBTM_DEV_STATUS_CB *BTM_RegisterForDeviceStatusNotif(tBTM_DEV_STATUS_CB *p_cb) {
    tBTM_DEV_STATUS_CB *p_prev = btm_cb.devcb.p_dev_status_cb;

    btm_cb.devcb.p_dev_status_cb = p_cb;
    return p_prev;
}

UINT8 BTM_VendorSpecificCommand(UINT16 opcode, UINT8 param_len, UINT8 *p_param_buf,
                                tBTM_VSC_CMPL_CB *p_cb) {
    void *p_buf;

    if (btm_cb.trace_level >= 4) {
        LogMsg_2(BTM_TRACE_EVENT,
                 "BTM: BTM_VendorSpecificCommand: Opcode: 0x%04X, ParamLen: %i.",
                 opcode, param_len);
    }

    if (btm_cb.devcb.vsc_busy) {
        if (btm_cb.trace_level >= 4) {
            LogMsg_0(BTM_TRACE_EVENT,
                     "BTM: Unable to send vendor specific command (controller is busy).");
        }
        return BTM_BUSY;
    }

    if ((p_buf = GKI_getbuf((UINT16)(param_len + 11))) != NULL) {
        btm_cb.devcb.p_vsc_cmpl_cb = p_cb;
        if (p_cb) {
            btm_cb.devcb.vsc_busy = TRUE;
        }

        btsnd_hcic_vendor_spec_cmd(p_buf, opcode, param_len, p_param_buf);

        if (p_cb != NULL) {
            return BTM_CMD_STARTED;
        } else {
            return BTM_SUCCESS;
        }
    } else {
        return BTM_NO_RESOURCES;
    }
}

void btm_vsc_complete(UINT8 *p, UINT16 opcode, UINT16 evt_len) {
    tBTM_VSC_CMPL vcs_cplt_params;
    tBTM_VSC_CMPL_CB *p_cb = btm_cb.devcb.p_vsc_cmpl_cb;

    btm_cb.devcb.vsc_busy = FALSE;
    btm_cb.devcb.p_vsc_cmpl_cb = NULL;

    if (p_cb) {
        vcs_cplt_params.opcode = opcode;
        vcs_cplt_params.param_len = evt_len;
        memcpy(vcs_cplt_params.p_param_buf, p, evt_len);
        (*p_cb)(&vcs_cplt_params);
    }
}

UINT8 BTM_RegisterForVSEvents(tBTM_VS_EVT_CB *p_cb) {
    if (btm_cb.devcb.p_vend_spec_cb != NULL && p_cb != NULL) {
        return BTM_BUSY;
    }

    btm_cb.devcb.p_vend_spec_cb = p_cb;
    return BTM_SUCCESS;
}

void btm_vendor_specific_evt(UINT8 *p, UINT8 evt_len) {
    if (btm_cb.devcb.local_version.manufacturer != 0x0012) {
        if (btm_cb.trace_level >= 4) {
            LogMsg_0(BTM_TRACE_EVENT,
                     "BTM Event: Received a vendor specific event from controller");
        }
    }

    btm_cb.devcb.p_vsc_cmpl_cb = NULL;
    btm_cb.devcb.vsc_busy = FALSE;

    if (btm_cb.devcb.p_vend_spec_cb) {
        (*btm_cb.devcb.p_vend_spec_cb)(evt_len, p);
    }
}

UINT8 BTM_WritePageTimeout(UINT16 timeout) {
    void *p_buf;

    if (btm_cb.trace_level >= 4) {
        LogMsg_1(BTM_TRACE_EVENT, "BTM: BTM_WritePageTimeout: Timeout: %d.", timeout);
    }

    btm_cb.devcb.page_timeout = (UINT16)((timeout * 625) / 1000);

    if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        btsnd_hcic_write_page_tout(p_buf, timeout);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

UINT8 BTM_ReadStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB *p_cb) {
    void *p_buf;
    BD_ADDR local_bd_addr;
    BOOLEAN read_all_flag = FALSE;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb) {
        return BTM_BUSY;
    }

    if (!bd_addr) {
        read_all_flag = TRUE;
        bd_addr = local_bd_addr;
    }

    if (btm_cb.trace_level >= 4) {
        LogMsg_1(BTM_TRACE_EVENT, "BTM: BTM_ReadStoredLinkKey: Read_All: %s",
                 (UINT32)(read_all_flag ? "TRUE" : "FALSE"));
    }

    if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;
        btsnd_hcic_read_stored_key(p_buf, bd_addr, read_all_flag);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

UINT8 BTM_WriteStoredLinkKey(UINT8 num_keys, BD_ADDR *bd_addr, LINK_KEY *link_key,
                             tBTM_CMPL_CB *p_cb) {
    void *p_buf;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb) {
        return BTM_BUSY;
    }

    if (btm_cb.trace_level >= 4) {
        LogMsg_1(BTM_TRACE_EVENT, "BTM: BTM_WriteStoredLinkKey: num_keys: %d", num_keys);
    }

    if (num_keys > 11) {
        num_keys = 11;
    }

    if ((p_buf = GKI_getpoolbuf(HCI_CMD_POOL_ID)) != NULL) {
        btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;
        btsnd_hcic_write_stored_key(p_buf, num_keys, bd_addr, link_key);
        return BTM_SUCCESS;
    } else {
        return BTM_NO_RESOURCES;
    }
}

UINT8 BTM_DeleteStoredLinkKey(BD_ADDR bd_addr, tBTM_CMPL_CB *p_cb) {
    BD_ADDR local_bd_addr;
    BOOLEAN delete_all_flag = FALSE;

    if (btm_cb.devcb.p_stored_link_key_cmpl_cb) {
        return BTM_BUSY;
    }

    if (!bd_addr) {
        delete_all_flag = TRUE;
        bd_addr = local_bd_addr;
    }

    if (btm_cb.trace_level >= 4) {
        LogMsg_1(BTM_TRACE_EVENT, "BTM: BTM_DeleteStoredLinkKey: delete_all_flag: %s",
                 (UINT32)(delete_all_flag ? "TRUE" : "FALSE"));
    }

    btm_cb.devcb.p_stored_link_key_cmpl_cb = p_cb;
    if (!btsnd_hcic_delete_stored_key(bd_addr, delete_all_flag)) {
        return BTM_NO_RESOURCES;
    } else {
        return BTM_SUCCESS;
    }
}

void btm_read_stored_link_key_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_READ_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = 2;
        result.status = *p++;
        result.max_keys = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        p += 2;
        result.read_keys = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        (*p_cb)(&result);
    }
}

void btm_write_stored_link_key_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_WRITE_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = 3;
        result.status = *p++;
        result.num_keys = *p;
        (*p_cb)(&result);
    }
}

void btm_delete_stored_link_key_complete(UINT8 *p) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    tBTM_DELETE_STORED_LINK_KEY_COMPLETE result;

    btm_cb.devcb.p_stored_link_key_cmpl_cb = NULL;

    if (p_cb) {
        result.event = 4;
        result.status = *p++;
        result.num_keys = (UINT16)(p[0] + ((UINT16)p[1] << 8));
        (*p_cb)(&result);
    }
}

void btm_return_link_keys_evt(tBTM_RETURN_LINK_KEYS_EVT *result) {
    tBTM_CMPL_CB *p_cb = btm_cb.devcb.p_stored_link_key_cmpl_cb;
    UINT8 i;
    UINT8 *p;
    UINT8 *q;
    BD_ADDR bda;
    LINK_KEY lk;

    if (p_cb) {
        p = (UINT8 *)(result + 1);
        for (i = 0; i < result->num_keys; i++) {
            q = p;
            bda[5] = *p++;
            bda[4] = *p++;
            bda[3] = *p++;
            bda[2] = *p++;
            bda[1] = *p++;
            bda[0] = *p++;

            lk[15] = *p++;
            lk[14] = *p++;
            lk[13] = *p++;
            lk[12] = *p++;
            lk[11] = *p++;
            lk[10] = *p++;
            lk[9] = *p++;
            lk[8] = *p++;
            lk[7] = *p++;
            lk[6] = *p++;
            lk[5] = *p++;
            lk[4] = *p++;
            lk[3] = *p++;
            lk[2] = *p++;
            lk[1] = *p++;
            lk[0] = *p++;

            *q++ = bda[0];
            *q++ = bda[1];
            *q++ = bda[2];
            *q++ = bda[3];
            *q++ = bda[4];
            *q++ = bda[5];

            *q++ = lk[0];
            *q++ = lk[1];
            *q++ = lk[2];
            *q++ = lk[3];
            *q++ = lk[4];
            *q++ = lk[5];
            *q++ = lk[6];
            *q++ = lk[7];
            *q++ = lk[8];
            *q++ = lk[9];
            *q++ = lk[10];
            *q++ = lk[11];
            *q++ = lk[12];
            *q++ = lk[13];
            *q++ = lk[14];
            *q++ = lk[15];
        }

        (*p_cb)(result);
    }
}

void btm_report_device_status(UINT8 status) {
    tBTM_DEV_STATUS_CB *p_cb = btm_cb.devcb.p_dev_status_cb;

    if (p_cb) {
        (*p_cb)(status);
    }
}
