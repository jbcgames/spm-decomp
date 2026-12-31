extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define HID_HOST_MAX_DEVICES 16

#define HID_PSM_CONTROL 0x0011
#define HID_PSM_INTERRUPT 0x0013

#define HID_HOST_MTU 640
#define HID_FLUSH_TO 0xFFFF

#define HID_SEC_REQUIRED 0x8000

#define HID_CONN_STATE_UNUSED 0
#define HID_CONN_STATE_CONNECTING_CTRL 1
#define HID_CONN_STATE_CONNECTING_INTR 2
#define HID_CONN_STATE_CONFIG 3
#define HID_CONN_STATE_CONNECTED 4
#define HID_CONN_STATE_DISCONNECTING 5
#define HID_CONN_STATE_SECURITY 6

#define HID_CONN_FLAGS_IS_ORIG 0x01
#define HID_CONN_FLAGS_HIS_CTRL_CFG_DONE 0x02
#define HID_CONN_FLAGS_MY_CTRL_CFG_DONE 0x04
#define HID_CONN_FLAGS_HIS_INTR_CFG_DONE 0x08
#define HID_CONN_FLAGS_MY_INTR_CFG_DONE 0x10
#define HID_CONN_FLAGS_ALL_CONFIGURED 0x1E
#define HID_CONN_FLAGS_CONGESTED 0x20

#define HID_DEV_NO_CONN 0
#define HID_DEV_CONNECTED 1

#define HID_SUCCESS 0
#define HID_ERR_NO_RESOURCES 3
#define HID_ERR_INVALID_PARAM 5
#define HID_ERR_CONGESTED 8
#define HID_ERR_ALREADY_CONN 9
#define HID_ERR_L2CAP_FAILED 14
#define HID_ERR_AUTH_FAILED 15

#define HID_L2CAP_CONN_FAIL 0x0100
#define HID_L2CAP_REQ_FAIL 0x0200
#define HID_L2CAP_CFG_FAIL 0x0400

#define HID_HDEV_EVT_OPEN 0
#define HID_HDEV_EVT_CLOSE 1
#define HID_HDEV_EVT_RETRYING 2
#define HID_HDEV_EVT_INTR_DATA 3
#define HID_HDEV_EVT_INTR_DATC 4
#define HID_HDEV_EVT_CTRL_DATA 5
#define HID_HDEV_EVT_CTRL_DATC 6
#define HID_HDEV_EVT_HANDSHAKE 7
#define HID_HDEV_EVT_VC_UNPLUG 8

#define HID_TRANS_HANDSHAKE 0
#define HID_TRANS_CONTROL 1
#define HID_TRANS_GET_REPORT 4
#define HID_TRANS_SET_REPORT 5
#define HID_TRANS_GET_PROTOCOL 6
#define HID_TRANS_SET_PROTOCOL 7
#define HID_TRANS_GET_IDLE 8
#define HID_TRANS_SET_IDLE 9
#define HID_TRANS_DATA 10
#define HID_TRANS_DATAC 11

#define HID_PAR_CONTROL_VIRTUAL_CABLE_UNPLUG 5
#define HID_PAR_GET_DP_BUF_SIZE 0x08
#define HID_PAR_REP_TYPE_MASK 0x03

#define L2CAP_CONN_OK 0
#define L2CAP_CONN_SECURITY_BLOCK 3
#define L2CAP_CONN_NO_RESOURCES 4

#define L2CAP_CFG_OK 0
#define L2CAP_MIN_OFFSET 9
#define HID_CONTROL_POOL_ID 2
#define HID_INTERRUPT_POOL_ID 2

#define BTM_SEC_SERVICE_HID_SEC_CTRL 6
#define BTM_SEC_PROTO_HID 0x11
#define BTM_SUCCESS 0

#define HCI_ERR_AUTH_FAILURE 0x05
#define HCI_ERR_KEY_MISSING 0x06
#define HCI_ERR_HOST_REJECT_SECURITY 0x0E
#define HCI_ERR_PAIRING_NOT_ALLOWED 0x18
#define HCI_ERR_UNIT_KEY_USED 0x26
#define HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED 0x29
#define HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE 0x25
#define HCI_ERR_REPEATED_ATTEMPTS 0x17

#define TRACE_TYPE_ERROR 0x00000000
#define TRACE_TYPE_WARNING 0x00000001
#define TRACE_TYPE_EVENT 0x00000003
#define TRACE_LAYER_HID 0x001E0000

#define HIDH_TRACE_ERROR0(m) \
    do { if (lbl_8059ced8.trace_level >= 1) LogMsg_0(TRACE_LAYER_HID | TRACE_TYPE_ERROR, (m)); } while (0)
#define HIDH_TRACE_WARNING0(m) \
    do { if (lbl_8059ced8.trace_level >= 2) LogMsg_0(TRACE_LAYER_HID | TRACE_TYPE_WARNING, (m)); } while (0)
#define HIDH_TRACE_WARNING1(m, p1) \
    do { if (lbl_8059ced8.trace_level >= 2) LogMsg_1(TRACE_LAYER_HID | TRACE_TYPE_WARNING, (m), (UINT32)(p1)); } while (0)
#define HIDH_TRACE_EVENT0(m) \
    do { if (lbl_8059ced8.trace_level >= 4) LogMsg_0(TRACE_LAYER_HID | TRACE_TYPE_EVENT, (m)); } while (0)
#define HIDH_TRACE_EVENT1(m, p1) \
    do { if (lbl_8059ced8.trace_level >= 4) LogMsg_1(TRACE_LAYER_HID | TRACE_TYPE_EVENT, (m), (UINT32)(p1)); } while (0)
#define HIDH_TRACE_EVENT2(m, p1, p2) \
    do { if (lbl_8059ced8.trace_level >= 4) LogMsg_2(TRACE_LAYER_HID | TRACE_TYPE_EVENT, (m), (UINT32)(p1), (UINT32)(p2)); } while (0)

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    UINT32 ticks;
    UINT32 ticks_initial;
    UINT32 param;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    UINT16 result;
    BOOLEAN mtu_present;
    UINT8 pad0;
    UINT16 mtu;
    UINT8 pad1[0x1A];
    BOOLEAN flush_to_present;
    UINT8 pad2;
    UINT16 flush_to;
    UINT8 pad3[0x18];
} tL2CAP_CFG_INFO;

typedef struct {
    void *fn[10];
} tL2CAP_APPL_INFO;

typedef struct {
    UINT8 conn_state;
    UINT8 conn_flags;
    UINT8 ctrl_id;
    UINT8 pad0;
    UINT16 ctrl_cid;
    UINT16 intr_cid;
    UINT16 rem_mtu_size;
    UINT16 disc_reason;
    TIMER_LIST_ENT timer_entry;
} tHID_CONN;

typedef struct {
    BOOLEAN in_use;
    BD_ADDR addr;
    UINT8 pad0;
    UINT16 attr_mask;
    UINT8 state;
    UINT8 pad1;
    UINT8 conn_tries;
    UINT8 pad2[3];
    tHID_CONN conn;
} tHID_HOST_DEV_CTB;

typedef void tHID_HOST_DEV_CALLBACK(UINT8 dev_handle, UINT8 event, UINT32 data, BT_HDR *pdata);

typedef struct {
    tHID_HOST_DEV_CTB devices[HID_HOST_MAX_DEVICES];
    tHID_HOST_DEV_CALLBACK *callback;
    tL2CAP_CFG_INFO l2cap_cfg;
    UINT8 pad[0x401 - 0x344 - sizeof(tL2CAP_CFG_INFO)];
    UINT8 trace_level;
    UINT8 pad_end[6];
} tHID_HOST_CTB;

typedef void tBTM_SEC_CALLBACK(BD_ADDR bd_addr, void *p_ref_data, UINT8 result);

extern const tL2CAP_APPL_INFO lbl_803f30c0;
extern tHID_HOST_CTB lbl_8059ced8;

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern BOOLEAN L2CA_Register(UINT16 psm, const tL2CAP_APPL_INFO *p_cb_info);
extern void L2CA_Deregister(UINT16 psm);
extern UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR p_bd_addr);
extern BOOLEAN L2CA_ConnectRsp(BD_ADDR p_bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
extern BOOLEAN L2CA_ConfigReq(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_ConfigRsp(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_DisconnectReq(UINT16 cid);
extern BOOLEAN L2CA_DisconnectRsp(UINT16 cid);
extern UINT8 L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
extern UINT8 btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator,
                                       UINT32 mx_proto_id, UINT32 mx_chan_id,
                                       tBTM_SEC_CALLBACK *p_callback, void *p_ref_data);
extern UINT16 btm_get_acl_disc_reason_code(void);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);

UINT8 hidh_conn_reg(void);
UINT8 hidh_conn_disconnect(UINT8 dhandle);
void hidh_sec_check_complete_term(BD_ADDR bd_addr, void *p_ref_data, UINT8 res);
void hidh_l2cif_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
void hidh_proc_repage_timeout(TIMER_LIST_ENT *p_tle);
void hidh_sec_check_complete_orig(BD_ADDR bd_addr, void *p_ref_data, UINT8 res);
void hidh_l2cif_connect_cfm(UINT16 l2cap_cid, UINT16 result);
void hidh_l2cif_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void hidh_l2cif_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void hidh_l2cif_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed);
void hidh_l2cif_disconnect_cfm(UINT16 l2cap_cid, UINT16 result);
void hidh_l2cif_cong_ind(UINT16 l2cap_cid, BOOLEAN congested);
void hidh_l2cif_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg);
UINT8 hidh_conn_snd_data(UINT8 dhandle, UINT8 trans_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR *buf);
UINT8 hidh_conn_initiate(UINT8 dhandle);
void hidh_conn_dereg(void);

static UINT8 find_conn_by_cid(UINT16 cid) {
    UINT8 xx;

    for (xx = 0; xx < HID_HOST_MAX_DEVICES; xx++) {
        if (lbl_8059ced8.devices[xx].in_use &&
            lbl_8059ced8.devices[xx].conn.conn_state != HID_CONN_STATE_UNUSED &&
            (lbl_8059ced8.devices[xx].conn.ctrl_cid == cid ||
             lbl_8059ced8.devices[xx].conn.intr_cid == cid)) {
            break;
        }
    }

    return xx;
}

UINT8 hidh_conn_reg(void) {
    int xx;

    lbl_8059ced8.l2cap_cfg.mtu_present = TRUE;
    lbl_8059ced8.l2cap_cfg.mtu = HID_HOST_MTU;
    lbl_8059ced8.l2cap_cfg.flush_to_present = TRUE;
    lbl_8059ced8.l2cap_cfg.flush_to = HID_FLUSH_TO;

    if (!L2CA_Register(HID_PSM_CONTROL, &lbl_803f30c0)) {
        HIDH_TRACE_ERROR0("HID Control Registration failed");
        return HID_ERR_L2CAP_FAILED;
    }

    if (!L2CA_Register(HID_PSM_INTERRUPT, &lbl_803f30c0)) {
        L2CA_Deregister(HID_PSM_CONTROL);
        HIDH_TRACE_ERROR0("HID Interrupt Registration failed");
        return HID_ERR_L2CAP_FAILED;
    }

    for (xx = 0; xx < HID_HOST_MAX_DEVICES; xx++) {
        lbl_8059ced8.devices[xx].in_use = FALSE;
        lbl_8059ced8.devices[xx].conn.conn_state = HID_CONN_STATE_UNUSED;
    }

    return HID_SUCCESS;
}

UINT8 hidh_conn_disconnect(UINT8 dhandle) {
    tHID_CONN *p_hcon = &lbl_8059ced8.devices[dhandle].conn;

    HIDH_TRACE_EVENT0("HID - disconnect");

    if (p_hcon->ctrl_cid != 0 || p_hcon->intr_cid != 0) {
        p_hcon->conn_state = HID_CONN_STATE_DISCONNECTING;

        if (p_hcon->intr_cid) {
            L2CA_DisconnectReq(p_hcon->intr_cid);
        }

        if (p_hcon->ctrl_cid) {
            L2CA_DisconnectReq(p_hcon->ctrl_cid);
        }
    } else {
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;
    }

    return HID_SUCCESS;
}

void hidh_sec_check_complete_term(BD_ADDR bd_addr, void *p_ref_data, UINT8 res) {
    tHID_HOST_DEV_CTB *p_dev = (tHID_HOST_DEV_CTB *)p_ref_data;
    UINT8 dhandle = (UINT8)(p_dev - lbl_8059ced8.devices);

    (void)bd_addr;

    if (res == BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        p_dev->conn.disc_reason = HID_SUCCESS;
        p_dev->conn.conn_state = HID_CONN_STATE_CONNECTING_INTR;

        L2CA_ConnectRsp(p_dev->addr, p_dev->conn.ctrl_id, p_dev->conn.ctrl_cid,
                        L2CAP_CONN_OK, 0);

        L2CA_ConfigReq(p_dev->conn.ctrl_cid, &lbl_8059ced8.l2cap_cfg);
    } else if (res != BTM_SUCCESS) {
        p_dev->conn.disc_reason = HID_ERR_AUTH_FAILED;
        hidh_conn_disconnect(dhandle);
    }
}

void hidh_l2cif_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id) {
    tHID_CONN *p_hcon;
    BOOLEAN bAccept = TRUE;
    int i;
    tHID_HOST_DEV_CTB *p_dev;

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP conn ind, PSM: 0x%04x  CID 0x%x", psm, l2cap_cid);

    for (i = 0; i < HID_HOST_MAX_DEVICES; i++) {
        if (lbl_8059ced8.devices[i].in_use &&
            memcmp(bd_addr, lbl_8059ced8.devices[i].addr, 6) == 0) {
            break;
        }
    }

    if (i == HID_HOST_MAX_DEVICES) {
        L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_SECURITY_BLOCK, 0);
        return;
    }

    p_dev = &lbl_8059ced8.devices[i];
    p_hcon = &p_dev->conn;

    if (psm == HID_PSM_INTERRUPT) {
        if (p_hcon->ctrl_cid == 0) {
            HIDH_TRACE_WARNING0("HID - Rcvd INTR L2CAP conn ind, but no CTL channel");
            bAccept = FALSE;
        }
        if (p_hcon->conn_state != HID_CONN_STATE_CONNECTING_INTR) {
            HIDH_TRACE_WARNING1("HID - Rcvd INTR L2CAP conn ind, wrong state: %d", p_hcon->conn_state);
            bAccept = FALSE;
        }
    } else {
        if (p_hcon->conn_state != HID_CONN_STATE_UNUSED) {
            HIDH_TRACE_WARNING1("HID - Rcvd CTL L2CAP conn ind, wrong state: %d", p_hcon->conn_state);
            bAccept = FALSE;
        }
    }

    if (!bAccept) {
        L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_NO_RESOURCES, 0);
        return;
    }

    if (psm == HID_PSM_CONTROL) {
        p_hcon->conn_flags = 0;
        p_hcon->ctrl_cid = l2cap_cid;
        p_hcon->ctrl_id = l2cap_id;
        p_hcon->disc_reason = HID_L2CAP_CONN_FAIL;
        p_hcon->conn_state = HID_CONN_STATE_SECURITY;

        btm_sec_mx_access_request(p_dev->addr, HID_PSM_CONTROL, FALSE,
                                  BTM_SEC_SERVICE_HID_SEC_CTRL,
                                  (UINT32)((p_dev->attr_mask & HID_SEC_REQUIRED) ? 1 : 2),
                                  hidh_sec_check_complete_term, p_dev);
        return;
    }

    p_hcon->conn_state = HID_CONN_STATE_CONFIG;
    p_hcon->intr_cid = l2cap_cid;

    L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, L2CAP_CONN_OK, 0);
    L2CA_ConfigReq(l2cap_cid, &lbl_8059ced8.l2cap_cfg);

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP conn ind, sent config req, PSM: 0x%04x  CID 0x%x", psm, l2cap_cid);
}

void hidh_proc_repage_timeout(TIMER_LIST_ENT *p_tle) {
    hidh_conn_initiate((UINT8)p_tle->param);
    lbl_8059ced8.devices[p_tle->param].conn_tries++;
    lbl_8059ced8.callback((UINT8)p_tle->param, HID_HDEV_EVT_RETRYING,
                          lbl_8059ced8.devices[p_tle->param].conn_tries, NULL);
}

void hidh_sec_check_complete_orig(BD_ADDR bd_addr, void *p_ref_data, UINT8 res) {
    tHID_HOST_DEV_CTB *p_dev = (tHID_HOST_DEV_CTB *)p_ref_data;
    UINT8 dhandle = (UINT8)(p_dev - lbl_8059ced8.devices);

    (void)bd_addr;

    if (res == BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        HIDH_TRACE_EVENT0("HID - Originator security pass.");
        p_dev->conn.disc_reason = HID_SUCCESS;

        if ((p_dev->conn.intr_cid = L2CA_ConnectReq(HID_PSM_INTERRUPT, lbl_8059ced8.devices[dhandle].addr)) == 0) {
            HIDH_TRACE_WARNING0("HID - INTR Originate failed");
            hidh_conn_disconnect(dhandle);
            lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, HID_L2CAP_REQ_FAIL, NULL);
            return;
        } else {
            p_dev->conn.conn_state = HID_CONN_STATE_CONNECTING_INTR;
        }
    }

    if (res != BTM_SUCCESS && p_dev->conn.conn_state == HID_CONN_STATE_SECURITY) {
        p_dev->conn.disc_reason = HID_ERR_AUTH_FAILED;
        hidh_conn_disconnect(dhandle);
    }
}

void hidh_l2cif_connect_cfm(UINT16 l2cap_cid, UINT16 result) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;
    tHID_HOST_DEV_CTB *p_dev = NULL;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_dev = &lbl_8059ced8.devices[dhandle];
        p_hcon = &p_dev->conn;
    }

    if (p_hcon == NULL ||
        !(p_hcon->conn_flags & HID_CONN_FLAGS_IS_ORIG) ||
        (l2cap_cid == p_hcon->ctrl_cid && p_hcon->conn_state != HID_CONN_STATE_CONNECTING_CTRL) ||
        (l2cap_cid == p_hcon->intr_cid && p_hcon->conn_state != HID_CONN_STATE_CONNECTING_INTR)) {
        HIDH_TRACE_WARNING1("HID - Rcvd unexpected conn cnf, CID 0x%x ", l2cap_cid);
        return;
    }

    if (result != L2CAP_CONN_OK) {
        if (l2cap_cid == p_hcon->ctrl_cid) {
            p_hcon->ctrl_cid = 0;
        } else {
            p_hcon->intr_cid = 0;
        }

        hidh_conn_disconnect(dhandle);
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, HID_L2CAP_CONN_FAIL | (UINT32)result, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->conn_state = HID_CONN_STATE_SECURITY;
        p_hcon->disc_reason = HID_L2CAP_CONN_FAIL;

        btm_sec_mx_access_request(p_dev->addr, HID_PSM_CONTROL, TRUE,
                                  BTM_SEC_SERVICE_HID_SEC_CTRL,
                                  (UINT32)((p_dev->attr_mask & HID_SEC_REQUIRED) ? 1 : 2),
                                  hidh_sec_check_complete_orig, p_dev);
    } else {
        p_hcon->conn_state = HID_CONN_STATE_CONFIG;
    }

    L2CA_ConfigReq(l2cap_cid, &lbl_8059ced8.l2cap_cfg);

    HIDH_TRACE_EVENT1("HID - got CTRL conn cnf, sent cfg req, CID: 0x%x", l2cap_cid);
}

void hidh_l2cif_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT1("HID - Rcvd cfg ind, sent cfg cfm, CID: 0x%x", l2cap_cid);

    if (!p_cfg->mtu_present || p_cfg->mtu > HID_HOST_MTU) {
        p_hcon->rem_mtu_size = HID_HOST_MTU;
    } else {
        p_hcon->rem_mtu_size = p_cfg->mtu;
    }

    p_cfg->flush_to_present = FALSE;
    p_cfg->mtu_present = FALSE;
    p_cfg->result = L2CAP_CFG_OK;

    L2CA_ConfigRsp(l2cap_cid, p_cfg);

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->conn_flags |= HID_CONN_FLAGS_HIS_CTRL_CFG_DONE;
    } else {
        p_hcon->conn_flags |= HID_CONN_FLAGS_HIS_INTR_CFG_DONE;
    }

    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED &&
        p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTED;
        lbl_8059ced8.devices[dhandle].state = HID_DEV_CONNECTED;
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}

void hidh_l2cif_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;

    HIDH_TRACE_EVENT2("HID - Rcvd cfg cfm, CID: 0x%x  Result: %d", l2cap_cid, p_cfg->result);

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (p_cfg->result != L2CAP_CFG_OK) {
        hidh_conn_disconnect(dhandle);
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, HID_L2CAP_CFG_FAIL | (UINT32)p_cfg->result, NULL);
        return;
    }

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->conn_flags |= HID_CONN_FLAGS_MY_CTRL_CFG_DONE;
    } else {
        p_hcon->conn_flags |= HID_CONN_FLAGS_MY_INTR_CFG_DONE;
    }

    if ((p_hcon->conn_flags & HID_CONN_FLAGS_ALL_CONFIGURED) == HID_CONN_FLAGS_ALL_CONFIGURED &&
        p_hcon->conn_state == HID_CONN_STATE_CONFIG) {
        p_hcon->conn_state = HID_CONN_STATE_CONNECTED;
        lbl_8059ced8.devices[dhandle].state = HID_DEV_CONNECTED;
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_OPEN, 0, NULL);
    }
}

void hidh_l2cif_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;
    UINT16 disc_res = HID_SUCCESS;
    UINT16 hid_close_evt_reason = 0;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP disc, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (ack_needed) {
        L2CA_DisconnectRsp(l2cap_cid);
    }

    HIDH_TRACE_EVENT1("HID - Rcvd L2CAP disc, CID: 0x%x", l2cap_cid);

    p_hcon->conn_state = HID_CONN_STATE_DISCONNECTING;

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->ctrl_cid = 0;
    } else {
        p_hcon->intr_cid = 0;
    }

    if (p_hcon->ctrl_cid == 0 && p_hcon->intr_cid == 0) {
        lbl_8059ced8.devices[dhandle].state = HID_DEV_NO_CONN;
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;

        if (!ack_needed) {
            hid_close_evt_reason = btm_get_acl_disc_reason_code();
        }

        disc_res = p_hcon->disc_reason;
        if (hid_close_evt_reason == HCI_ERR_AUTH_FAILURE ||
            hid_close_evt_reason == HCI_ERR_KEY_MISSING ||
            hid_close_evt_reason == HCI_ERR_HOST_REJECT_SECURITY ||
            hid_close_evt_reason == HCI_ERR_PAIRING_NOT_ALLOWED ||
            hid_close_evt_reason == HCI_ERR_UNIT_KEY_USED ||
            hid_close_evt_reason == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED ||
            hid_close_evt_reason == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE ||
            hid_close_evt_reason == HCI_ERR_REPEATED_ATTEMPTS) {
            disc_res = HID_ERR_AUTH_FAILED;
        }

        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, disc_res, NULL);
    }
}

void hidh_l2cif_disconnect_cfm(UINT16 l2cap_cid, UINT16 result) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;

    (void)result;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP disc cfm, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT1("HID - Rcvd L2CAP disc cfm, CID: 0x%x", l2cap_cid);

    if (l2cap_cid == p_hcon->ctrl_cid) {
        p_hcon->ctrl_cid = 0;
    } else {
        p_hcon->intr_cid = 0;
    }

    if (p_hcon->ctrl_cid == 0 && p_hcon->intr_cid == 0) {
        lbl_8059ced8.devices[dhandle].state = HID_DEV_NO_CONN;
        p_hcon->conn_state = HID_CONN_STATE_UNUSED;
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, p_hcon->disc_reason, NULL);
    }
}

void hidh_l2cif_cong_ind(UINT16 l2cap_cid, BOOLEAN congested) {
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP congestion status, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    HIDH_TRACE_EVENT2("HID - Rcvd L2CAP congestion status, CID: 0x%x  Cong: %d", l2cap_cid, congested);

    if (congested) {
        p_hcon->conn_flags |= HID_CONN_FLAGS_CONGESTED;
    } else {
        p_hcon->conn_flags &= ~HID_CONN_FLAGS_CONGESTED;
    }
}

void hidh_l2cif_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg) {
    UINT8 *p_data = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT8 ttype;
    UINT8 param;
    UINT8 rep_type;
    UINT8 evt;
    UINT8 dhandle;
    tHID_CONN *p_hcon = NULL;

    dhandle = find_conn_by_cid(l2cap_cid);
    if (dhandle != HID_HOST_MAX_DEVICES) {
        p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    }

    if (p_hcon == NULL) {
        HIDH_TRACE_WARNING1("HID - Rcvd L2CAP data, unknown CID: 0x%x", l2cap_cid);
        GKI_freebuf(p_msg);
        return;
    }

    ttype = (UINT8)((*p_data >> 4) & 0x0F);
    param = (UINT8)(*p_data & 0x0F);
    rep_type = (UINT8)(param & HID_PAR_REP_TYPE_MASK);

    p_msg->len--;
    p_msg->offset++;

    switch (ttype) {
    case HID_TRANS_HANDSHAKE:
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_HANDSHAKE, param, NULL);
        GKI_freebuf(p_msg);
        break;

    case HID_TRANS_CONTROL:
        switch (param) {
        case HID_PAR_CONTROL_VIRTUAL_CABLE_UNPLUG:
            hidh_conn_disconnect(dhandle);
            lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_VC_UNPLUG, 0, NULL);
            break;
        default:
            break;
        }
        GKI_freebuf(p_msg);
        break;

    case HID_TRANS_DATA:
        evt = (UINT8)((lbl_8059ced8.devices[dhandle].conn.intr_cid == l2cap_cid) ? HID_HDEV_EVT_INTR_DATA : HID_HDEV_EVT_CTRL_DATA);
        lbl_8059ced8.callback(dhandle, evt, rep_type, p_msg);
        break;

    case HID_TRANS_DATAC:
        evt = (UINT8)((lbl_8059ced8.devices[dhandle].conn.intr_cid == l2cap_cid) ? HID_HDEV_EVT_INTR_DATC : HID_HDEV_EVT_CTRL_DATC);
        lbl_8059ced8.callback(dhandle, evt, rep_type, p_msg);
        break;

    default:
        GKI_freebuf(p_msg);
        break;
    }
}

UINT8 hidh_conn_snd_data(UINT8 dhandle, UINT8 trans_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR *buf) {
    tHID_CONN *p_hcon = &lbl_8059ced8.devices[dhandle].conn;
    BT_HDR *pbuf;
    UINT8 *pout;
    UINT16 bytes_copied;
    BOOLEAN seg_req = FALSE;
    UINT16 data_size;
    UINT16 cid;
    UINT8 pool_id;
    UINT8 pad_len = 0;
    BOOLEAN blank_datc = FALSE;

    if (p_hcon->conn_flags & HID_CONN_FLAGS_CONGESTED) {
        if (buf) {
            GKI_freebuf(buf);
        }
        return HID_ERR_CONGESTED;
    }

    switch (trans_type) {
    case HID_TRANS_CONTROL:
    case HID_TRANS_GET_REPORT:
    case HID_TRANS_SET_REPORT:
    case HID_TRANS_GET_PROTOCOL:
    case HID_TRANS_SET_PROTOCOL:
    case HID_TRANS_GET_IDLE:
    case HID_TRANS_SET_IDLE:
        cid = p_hcon->ctrl_cid;
        pool_id = HID_CONTROL_POOL_ID;
        break;
    case HID_TRANS_DATA:
        cid = p_hcon->intr_cid;
        pool_id = HID_INTERRUPT_POOL_ID;
        break;
    default:
        return HID_ERR_INVALID_PARAM;
    }

    if (trans_type == HID_TRANS_SET_IDLE) {
        pad_len = 1;
    } else if (trans_type == HID_TRANS_GET_REPORT && (param & HID_PAR_GET_DP_BUF_SIZE)) {
        pad_len = 2;
    }

    do {
        if (buf == NULL || blank_datc) {
            if ((pbuf = (BT_HDR *)GKI_getpoolbuf(pool_id)) == NULL) {
                return HID_ERR_NO_RESOURCES;
            }
            pbuf->offset = L2CAP_MIN_OFFSET;
            seg_req = FALSE;
            data_size = 0;
            bytes_copied = 0;
            blank_datc = FALSE;
        } else if (buf->len > (p_hcon->rem_mtu_size - 1)) {
            if ((pbuf = (BT_HDR *)GKI_getpoolbuf(pool_id)) == NULL) {
                return HID_ERR_NO_RESOURCES;
            }
            pbuf->offset = L2CAP_MIN_OFFSET;
            seg_req = TRUE;
            data_size = buf->len;
            bytes_copied = (UINT16)(p_hcon->rem_mtu_size - 1);
        } else {
            pbuf = buf;
            pbuf->offset -= 1;
            seg_req = FALSE;
            data_size = buf->len;
            bytes_copied = buf->len;
        }

        pout = (UINT8 *)(pbuf + 1) + pbuf->offset;
        *pout++ = (UINT8)((trans_type << 4) | (param & 0x0F));

        if (trans_type == HID_TRANS_GET_REPORT && report_id != 0) {
            *pout = report_id;
            data_size = bytes_copied = 1;
        }

        if (seg_req) {
            memcpy(pout, (UINT8 *)(buf + 1) + buf->offset, bytes_copied);
            buf->offset += bytes_copied;
            buf->len -= bytes_copied;
        } else if (pad_len == 1) {
            pout[bytes_copied] = (UINT8)(data & 0xFF);
        } else if (pad_len == 2) {
            pout[bytes_copied] = (UINT8)(data & 0xFF);
            pout[bytes_copied + 1] = (UINT8)((data >> 8) & 0xFF);
        }

        pbuf->len = (UINT16)(bytes_copied + 1 + pad_len);
        data_size -= bytes_copied;

        if ((p_hcon->conn_flags & HID_CONN_FLAGS_CONGESTED) || !L2CA_DataWrite(cid, pbuf)) {
            return HID_ERR_CONGESTED;
        }

        if (data_size) {
            trans_type = HID_TRANS_DATAC;
        } else if (bytes_copied == (p_hcon->rem_mtu_size - 1)) {
            trans_type = HID_TRANS_DATAC;
            blank_datc = TRUE;
        }
    } while (data_size || blank_datc);

    return HID_SUCCESS;
}

UINT8 hidh_conn_initiate(UINT8 dhandle) {
    tHID_HOST_DEV_CTB *p_dev = &lbl_8059ced8.devices[dhandle];

    if (p_dev->conn.conn_state != HID_CONN_STATE_UNUSED) {
        return HID_ERR_ALREADY_CONN;
    }

    p_dev->conn.ctrl_cid = 0;
    p_dev->conn.intr_cid = 0;
    p_dev->conn.disc_reason = HID_L2CAP_CONN_FAIL;
    p_dev->conn.conn_flags = HID_CONN_FLAGS_IS_ORIG;

    if ((p_dev->conn.ctrl_cid = L2CA_ConnectReq(HID_PSM_CONTROL, p_dev->addr)) == 0) {
        HIDH_TRACE_WARNING0("HID - Originate failed");
        dhandle = (UINT8)((p_dev - lbl_8059ced8.devices) / sizeof(tHID_HOST_DEV_CTB));
        lbl_8059ced8.callback(dhandle, HID_HDEV_EVT_CLOSE, HID_ERR_L2CAP_FAILED, NULL);
    } else {
        p_dev->conn.conn_state = HID_CONN_STATE_CONNECTING_CTRL;
    }

    return HID_SUCCESS;
}

void hidh_conn_dereg(void) {
    L2CA_Deregister(HID_PSM_CONTROL);
    L2CA_Deregister(HID_PSM_INTERRUPT);
}
