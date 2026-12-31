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

typedef struct {
    UINT16 dl_len;
    u8 pad0[2];
    UINT8 *dsc_list;
} tBTA_HH_DEV_DSCP_INFO;

typedef struct {
    tBTA_HH_DEV_DSCP_INFO dscp_info;
    BD_ADDR addr;
    UINT16 attr_mask;
    UINT16 w4_evt;
    UINT8 index;
    UINT8 sub_class;
    UINT8 sec_mask;
    UINT8 app_id;
    UINT8 hid_handle;
    BOOLEAN vp;
    BOOLEAN in_use;
    BOOLEAN incoming_conn;
    BOOLEAN opened;
    UINT8 mode;
    UINT8 state;
    u8 pad0[3];
} tBTA_HH_DEV_CB;

typedef struct {
    u8 pad0[0x10];
    tBTA_HH_DEV_CB kdev[16];
    tBTA_HH_DEV_CB *p_cur;
    UINT8 cb_index[16];
    void (*p_cback)(UINT16 event, void *p_data);
    void *p_disc_db;
    UINT8 trace_level;
    UINT8 cnt_num;
    BOOLEAN w4_disable;
    u8 pad1;
} tBTA_HH_CB;

typedef struct {
    u8 pad0[0x08];
    UINT16 sdp_db_size;
} tBTA_HH_CFG;

typedef struct {
    BT_HDR hdr;
    UINT8 sec_mask;
    u8 pad0[0x30 - 0x09];
    void (*p_cback)(UINT16 event, void *p_data);
} tBTA_HH_API_ENABLE;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bd_addr;
    UINT8 sec_mask;
    UINT8 mode;
} tBTA_HH_API_CONN;

typedef struct {
    BT_HDR hdr;
    UINT8 t_type;
    UINT8 param;
    UINT8 rpt_id;
    u8 pad0;
    UINT16 data;
    u8 pad1[2];
    BT_HDR *p_data;
} tBTA_HH_CMD_DATA;

typedef struct {
    BT_HDR hdr;
    UINT32 data;
    BT_HDR *p_data;
} tBTA_HH_CBACK_DATA;

typedef struct {
    BT_HDR hdr;
    BD_ADDR bda;
    UINT16 attr_mask;
    UINT16 sub_event;
    UINT8 sub_class;
    UINT8 app_id;
} tBTA_HH_MAINT_DEV;

typedef union {
    BT_HDR hdr;
    tBTA_HH_API_ENABLE api_enable;
    tBTA_HH_API_CONN api_conn;
    tBTA_HH_CMD_DATA api_sndcmd;
    tBTA_HH_CBACK_DATA hid_cback;
    tBTA_HH_MAINT_DEV api_maintdev;
    UINT8 status;
} tBTA_HH_DATA;

typedef struct {
    BD_ADDR bda;
    UINT8 status;
    UINT8 handle;
} tBTA_HH_CONN;

typedef struct {
    UINT8 status;
    UINT8 handle;
} tBTA_HH_CBDATA;

typedef struct {
    UINT8 status;
    UINT8 handle;
    union {
        UINT8 proto_mode;
        BT_HDR rpt_data;
        UINT8 idle_rate;
    } rsp_data;
} tBTA_HH_HSDATA;

typedef struct {
    UINT8 handle;
    u8 pad0;
    UINT16 num_queued;
    UINT16 num_not_acked;
} tBTA_HH_ACL_QUEUE;

typedef struct {
    UINT16 num_avail_buffs;
    UINT16 num_buffs;
    UINT16 num_links;
    tBTA_HH_ACL_QUEUE queue_info[4];
} tBTA_HH_ACL_QUEUE_INFO;

typedef struct {
    u8 pad0[0x64];
    UINT8 sub_class;
    u8 pad1[3];
    tBTA_HH_DEV_DSCP_INFO dscp_info;
} tHID_DEV_SDP_INFO;

typedef struct {
    u8 pad0[0x16];
    UINT16 ctrl_cid;
    u8 pad1[0x34 - 0x18];
} tHID_HOST_DEV_CTB;

typedef struct {
    tHID_HOST_DEV_CTB devices[16];
} tHID_HOST_CTB;

typedef struct {
    BOOLEAN in_use;
    u8 pad0[0x38 - 0x01];
    UINT16 sent_not_acked;
    u8 pad1[0x4C - 0x3A];
    UINT16 link_xmit_q_count;
} tL2C_LCB;

typedef struct {
    u8 pad0[0x10];
    tL2C_LCB *p_lcb;
} tL2C_CCB;

typedef struct {
    u8 pad0[0x02];
    UINT16 num_lm_acl_bufs;
    UINT16 controller_xmit_window;
    u8 pad1[16];
} tL2C_CB;

extern tBTA_HH_CB lbl_80599fe8;
extern tHID_HOST_CTB lbl_8059ced8;
extern tL2C_CB lbl_8059d2e0;
extern char lbl_805ae570[4];
extern tBTA_HH_CFG *lbl_805ae548;
extern UINT8 appl_trace_level;

extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void *GKI_getbuf(UINT16 size);
extern void utl_freebuf(void **p);
extern void bta_sys_sendmsg(void *p_msg);
extern void bta_sys_conn_open(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
extern void bta_sys_conn_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
extern void bta_sys_busy(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
extern void bta_sys_idle(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
extern void bta_sys_sco_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
extern void HID_HostInit(void);
extern UINT8 HID_HostSetSecurityLevel(char *serv_name, UINT8 sec_lvl);
extern UINT8 HID_HostRegister(void (*dev_cback)(UINT8 dev_handle, UINT8 event, UINT32 data, BT_HDR *pdata));
extern UINT8 HID_HostDeregister(void);
extern UINT8 HID_HostGetSDPRecord(BD_ADDR addr, void *p_db, UINT32 db_len, void (*sdp_cback)(UINT16 result, UINT16 attr_mask, tHID_DEV_SDP_INFO *sdp_rec));
extern UINT8 HID_HostAddDev(BD_ADDR addr, UINT16 attr_mask, UINT8 *handle);
extern UINT8 HID_HostOpenDev(UINT8 dev_handle);
extern UINT8 HID_HostCloseDev(UINT8 dev_handle);
extern UINT8 HID_HostRemoveDev(UINT8 dev_handle);
extern UINT8 HID_HostWriteDev(UINT8 dev_handle, UINT8 t_type, UINT8 param, UINT16 data, UINT8 report_id, BT_HDR *pbuf);
extern void bta_hh_sm_execute(tBTA_HH_DEV_CB *p_cb, UINT16 event, tBTA_HH_DATA *p_data);
extern BOOLEAN bta_hh_tod_spt(tBTA_HH_DEV_CB *p_cb, UINT8 sub_class);
extern void bta_hh_add_device_to_list(tBTA_HH_DEV_CB *p_cb, UINT8 handle, UINT16 attr_mask, tBTA_HH_DEV_DSCP_INFO *p_dscp_info, UINT8 sub_class, UINT8 app_id);
extern void bta_hh_clean_up_kdev(tBTA_HH_DEV_CB *p_cb);
extern void bta_hh_trace_dev_db(void);
extern void bta_hh_co_open(UINT8 dev_handle, UINT8 sub_class, UINT16 attr_mask, UINT8 app_id);
extern void bta_hh_co_close(UINT8 dev_handle, UINT8 app_id);
extern void bta_hh_co_data(UINT8 dev_handle, UINT8 *p_rpt, UINT16 len, UINT8 mode, UINT8 sub_class, UINT8 app_id);
extern tL2C_CCB *l2cu_find_ccb_by_cid(tL2C_LCB *p_lcb, UINT16 local_cid);

void bta_hh_api_enable(tBTA_HH_DATA *p_data);
void bta_hh_api_disable(void);
void bta_hh_disc_cmpl(void);
void bta_hh_sdp_cback(UINT16 result, UINT16 attr_mask, tHID_DEV_SDP_INFO *sdp_rec);
void bta_hh_start_sdp(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_sdp_cmpl(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_api_disc_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_open_cmpl_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_open_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_data_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_handsk_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_ctrl_dat_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_close_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_get_dscp_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_maint_dev_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_get_acl_q_info(void);
void bta_hh_write_dev_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data);
void bta_hh_cback(UINT8 dev_handle, UINT8 event, UINT32 data, BT_HDR *pdata);

static char *bta_hh_evt_code(UINT16 evt_code) {
    switch (evt_code) {
    case 4:
        return "BTA_HH_GET_RPT_EVT";
    case 5:
        return "BTA_HH_SET_RPT_EVT";
    case 6:
        return "BTA_HH_GET_PROTO_EVT";
    case 7:
        return "BTA_HH_SET_PROTO_EVT";
    case 8:
        return "BTA_HH_GET_IDLE_EVT";
    case 9:
        return "BTA_HH_SET_IDLE_EVT";
    case 2:
        return "BTA_HH_OPEN_EVT";
    default:
        return "Unknown event";
    }
}

static char *bta_hh_hid_event_name(UINT8 event) {
    switch (event) {
    case 0:
        return "HID_HDEV_EVT_OPEN";
    case 1:
        return "HID_HDEV_EVT_CLOSE";
    case 2:
        return "HID_HDEV_EVT_RETRYING";
    case 3:
        return "HID_HDEV_EVT_INTR_DATA";
    case 4:
        return "HID_HDEV_EVT_INTR_DATC";
    case 5:
        return "HID_HDEV_EVT_CTRL_DATA";
    case 6:
        return "HID_HDEV_EVT_CTRL_DATC";
    case 7:
        return "HID_HDEV_EVT_HANDSHAKE";
    case 8:
        return "HID_HDEV_EVT_VC_UNPLUG";
    default:
        return "Unknown HID event";
    }
}

void bta_hh_api_enable(tBTA_HH_DATA *p_data) {
    UINT8 status = 6;
    UINT8 xx;

    HID_HostInit();

    memset(&lbl_80599fe8, 0, sizeof(tBTA_HH_CB));

    HID_HostSetSecurityLevel(lbl_805ae570, p_data->api_enable.sec_mask);

    if (HID_HostRegister(bta_hh_cback) == 0) {
        lbl_80599fe8.p_cback = p_data->api_enable.p_cback;
        status = 0;

        for (xx = 0; xx < 16; xx++) {
            lbl_80599fe8.kdev[xx].state = 1;
            lbl_80599fe8.kdev[xx].hid_handle = 0xFF;
            lbl_80599fe8.kdev[xx].index = xx;
            lbl_80599fe8.cb_index[xx] = 16;
        }
    }

    (*lbl_80599fe8.p_cback)(0, &status);
}

void bta_hh_api_disable(void) {
    UINT8 xx;

    if (lbl_80599fe8.p_cback == NULL) {
        return;
    }

    if (lbl_80599fe8.cnt_num == 0) {
        bta_hh_disc_cmpl();
    } else {
        lbl_80599fe8.w4_disable = TRUE;
        for (xx = 0; xx < 16; xx++) {
            if (lbl_80599fe8.kdev[xx].state == 3) {
                bta_hh_sm_execute(&lbl_80599fe8.kdev[xx], 0x1701, NULL);
            }
        }
    }
}

void bta_hh_disc_cmpl(void) {
    UINT8 status = 0;
    UINT8 xx;

    if (HID_HostDeregister() != 0) {
        status = 6;
    }

    for (xx = 0; xx < 16; xx++) {
        utl_freebuf((void **)&lbl_80599fe8.kdev[xx].dscp_info.dsc_list);
    }

    utl_freebuf((void **)&lbl_80599fe8.p_disc_db);

    (*lbl_80599fe8.p_cback)(1, &status);

    memset(&lbl_80599fe8, 0, sizeof(tBTA_HH_CB));
}

void bta_hh_sdp_cback(UINT16 result, UINT16 attr_mask, tHID_DEV_SDP_INFO *sdp_rec) {
    tBTA_HH_DEV_CB *p_cb = lbl_80599fe8.p_cur;
    UINT8 hdl;
    UINT8 status = 0x10;

    if (result == 0) {
        if (p_cb->sec_mask) {
            attr_mask |= 0x8000;
        }

        if (appl_trace_level >= 4) {
            LogMsg_3(0x00000503,
                     "bta_hh_sdp_cback: p_cb: %d result 0x%02x,                             attr_mask 0x%02x",
                     (UINT32)p_cb, result, attr_mask);
        }

        if (bta_hh_tod_spt(p_cb, sdp_rec->sub_class)) {
            if (p_cb->hid_handle == 0xFF) {
                if ((status = HID_HostAddDev(p_cb->addr, attr_mask, &hdl)) == 0) {
                    lbl_80599fe8.cb_index[hdl] = p_cb->index;
                    bta_hh_add_device_to_list(p_cb, hdl, attr_mask, &sdp_rec->dscp_info,
                                              sdp_rec->sub_class, p_cb->app_id);
                } else {
                    p_cb->app_id = 0;
                }
            }
        } else {
            status = 0xFF;
        }
    }

    utl_freebuf((void **)&lbl_80599fe8.p_disc_db);
    bta_hh_sm_execute(p_cb, 0x1707, (tBTA_HH_DATA *)&status);
}

void bta_hh_start_sdp(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    UINT8 status = 0x10;
    UINT8 hdl;

    p_cb->sec_mask = p_data->api_conn.sec_mask;
    p_cb->mode = p_data->api_conn.mode;

    if (p_cb->app_id != 0) {
        status = 0;

        if (appl_trace_level >= 5) {
            LogMsg_0(0x00000504, "bta_hh_start_sdp:: skip SDP for known devices");
        }

        if (p_cb->hid_handle == 0xFF) {
            if ((status = HID_HostAddDev(p_cb->addr, p_cb->attr_mask, &hdl)) == 0) {
                bta_hh_add_device_to_list(p_cb, hdl, p_cb->attr_mask, NULL, p_cb->sub_class,
                                          p_cb->app_id);
                lbl_80599fe8.cb_index[hdl] = p_cb->index;
            }
        }

        bta_hh_sm_execute(p_cb, 0x1707, (tBTA_HH_DATA *)&status);
        return;
    }

    if (lbl_80599fe8.p_disc_db == NULL) {
        lbl_80599fe8.p_disc_db = GKI_getbuf(lbl_805ae548->sdp_db_size);
        lbl_80599fe8.p_cur = p_cb;

        if ((status = HID_HostGetSDPRecord(p_data->api_conn.bd_addr, lbl_80599fe8.p_disc_db,
                                           lbl_805ae548->sdp_db_size, bta_hh_sdp_cback)) != 0) {
            if (appl_trace_level >= 5) {
                LogMsg_1(0x00000504,
                         "bta_hh_start_sdp:  HID_HostGetSDPRecord failed:                 Status 0x%2X",
                         status);
            }
            status = 7;
            utl_freebuf((void **)&lbl_80599fe8.p_disc_db);
        }
    }

    if (status != 0) {
        bta_hh_sm_execute(p_cb, 0x1707, (tBTA_HH_DATA *)&status);
    }
}

void bta_hh_sdp_cmpl(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CONN conn_dat;
    UINT8 status;

    if (appl_trace_level >= 5) {
        LogMsg_1(0x00000504, "bta_hh_sdp_cmpl:  status 0x%2X", p_data->status);
    }

    memset(&conn_dat, 0, sizeof(tBTA_HH_CONN));
    conn_dat.handle = p_cb->hid_handle;
    bdcpy(conn_dat.bda, p_cb->addr);

    status = p_data->status;

    if (status == 0) {
        if (!p_cb->incoming_conn) {
            HID_HostSetSecurityLevel(lbl_805ae570, p_cb->sec_mask);

            if ((status = HID_HostOpenDev(p_cb->hid_handle)) != 0) {
                if (appl_trace_level >= 5) {
                    LogMsg_1(0x00000504,
                             "bta_hh_sdp_cmpl:  HID_HostOpenDev failed:                     Status 0x%2X",
                             status);
                }
                HID_HostRemoveDev(p_cb->hid_handle);
            }
        } else {
            bta_hh_sm_execute(p_cb, 0x170B, NULL);
        }
    }

    if (status != 0) {
        if (p_data->status == 0xFF) {
            conn_dat.status = 10;
        } else {
            conn_dat.status = 7;
        }

        (*lbl_80599fe8.p_cback)(2, &conn_dat);

        bta_hh_sm_execute(p_cb, 0x1701, NULL);

        if (p_cb->app_id == 0 && !p_cb->incoming_conn) {
            bta_hh_clean_up_kdev(p_cb);
        }

        bta_hh_trace_dev_db();
    }
}

void bta_hh_api_disc_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CBDATA disc_dat;
    UINT8 status;

    disc_dat.handle = (UINT8)(p_data ? (UINT8)p_data->hdr.layer_specific : p_cb->hid_handle);
    disc_dat.status = 6;

    status = HID_HostCloseDev(disc_dat.handle);

    if (status != 0) {
        (*lbl_80599fe8.p_cback)(3, &disc_dat);
    }
}

void bta_hh_open_cmpl_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CONN conn;
    UINT8 dev_handle = (UINT8)(p_data ? (UINT8)p_data->hdr.layer_specific : p_cb->hid_handle);

    memset(&conn, 0, sizeof(tBTA_HH_CONN));
    conn.handle = dev_handle;
    bdcpy(conn.bda, p_cb->addr);

    lbl_80599fe8.cnt_num++;

    bta_hh_co_open(p_cb->hid_handle, p_cb->sub_class, p_cb->attr_mask, p_cb->app_id);

    bta_sys_conn_open(23, p_cb->app_id, p_cb->addr);

    if (p_cb->mode != 0) {
        if ((conn.status = HID_HostWriteDev(dev_handle, 7, p_cb->mode, 0, 0, NULL)) != 0) {
            conn.status = 8;
            (*lbl_80599fe8.p_cback)(2, &conn);
        } else {
            p_cb->w4_evt = 2;
        }
    } else {
        p_cb->opened = TRUE;
        (*lbl_80599fe8.p_cback)(2, &conn);
    }

    p_cb->incoming_conn = FALSE;
}

void bta_hh_open_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_API_CONN conn_data;
    UINT8 dev_handle = (UINT8)(p_data ? (UINT8)p_data->hdr.layer_specific : p_cb->hid_handle);

    if (appl_trace_level >= 4) {
        LogMsg_1(0x00000503, "bta_hh_open_act:  Device[%d] connected", dev_handle);
    }

    if (p_cb->app_id != 0) {
        bta_hh_sm_execute(p_cb, 0x170B, p_data);
    } else {
        p_cb->incoming_conn = TRUE;
        memset(&conn_data, 0, sizeof(tBTA_HH_API_CONN));
        bdcpy(conn_data.bd_addr, p_cb->addr);
        bta_hh_start_sdp(p_cb, (tBTA_HH_DATA *)&conn_data);
    }
}

void bta_hh_data_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    BT_HDR *pdata = p_data->hid_cback.p_data;
    UINT8 *p_rpt = (UINT8 *)(pdata + 1) + pdata->offset;

    bta_hh_co_data((UINT8)p_data->hdr.layer_specific, p_rpt, pdata->len, p_cb->mode,
                   p_cb->sub_class, p_cb->app_id);

    utl_freebuf((void **)&pdata);
}

void bta_hh_handsk_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CBDATA cback_data;
    tBTA_HH_HSDATA hs_data;
    tBTA_HH_CONN conn;

    if (appl_trace_level >= 5) {
        LogMsg_2(0x00000504, "HANDSHAKE received for: event = %s data= %d",
                 (UINT32)bta_hh_evt_code(p_cb->w4_evt), p_data->hid_cback.data);
    }

    switch (p_cb->w4_evt) {
    case 4:
    case 6:
    case 8:
        memset(&hs_data, 0, sizeof(tBTA_HH_HSDATA));
        hs_data.handle = p_cb->hid_handle;
        {
            UINT8 status;
            switch (p_data->hid_cback.data) {
            case 0:
                status = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                status = (UINT8)p_data->hid_cback.data;
                break;
            case 14:
            case 15:
            default:
                status = 5;
                break;
            }
            hs_data.status = status;
        }
        (*lbl_80599fe8.p_cback)(p_cb->w4_evt, &hs_data);
        p_cb->w4_evt = 0;
        break;

    case 5:
    case 7:
    case 9:
        cback_data.handle = p_cb->hid_handle;
        {
            UINT8 status;
            switch (p_data->hid_cback.data) {
            case 0:
                status = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                status = (UINT8)p_data->hid_cback.data;
                break;
            case 14:
            case 15:
            default:
                status = 5;
                break;
            }
            cback_data.status = status;
        }
        (*lbl_80599fe8.p_cback)(p_cb->w4_evt, &cback_data);
        p_cb->w4_evt = 0;
        break;

    case 2:
        {
            UINT8 status = 0;
            if (p_data->hid_cback.data) {
                status = 8;
            }
            conn.status = status;
        }
        conn.handle = p_cb->hid_handle;
        bdcpy(conn.bda, p_cb->addr);
        (*lbl_80599fe8.p_cback)(p_cb->w4_evt, &conn);
        bta_hh_trace_dev_db();
        p_cb->w4_evt = 0;
        if (conn.status == 0) {
            p_cb->opened = TRUE;
        }
        break;

    default:
        if (appl_trace_level >= 5) {
            LogMsg_0(0x00000504, "unknown transaction type");
        }
        break;
    }

    bta_sys_idle(23, p_cb->app_id, p_cb->addr);
}

void bta_hh_ctrl_dat_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    BT_HDR *pdata = p_data->hid_cback.p_data;
    UINT8 *data = (UINT8 *)(pdata + 1) + pdata->offset;
    tBTA_HH_HSDATA hs_data;

    if (appl_trace_level >= 5) {
        LogMsg_1(0x00000504, "Ctrl DATA received w4: event[%s]",
                 (UINT32)bta_hh_evt_code(p_cb->w4_evt));
    }

    hs_data.status = 0;
    hs_data.handle = p_cb->hid_handle;

    switch (p_cb->w4_evt) {
    case 8:
        hs_data.rsp_data.idle_rate = *data;
        break;

    case 4:
        memcpy(&hs_data.rsp_data.rpt_data, pdata, sizeof(BT_HDR));
        break;

    case 6:
        hs_data.rsp_data.proto_mode = *data;
        break;

    case 5:
    case 7:
    case 9:
    default:
        if (appl_trace_level >= 5) {
            LogMsg_1(0x00000504, "invalid  transaction type for DATA payload: 4_evt[%s]",
                     (UINT32)bta_hh_evt_code(p_cb->w4_evt));
        }
        break;
    }

    bta_sys_busy(23, p_cb->app_id, p_cb->addr);
    bta_sys_idle(23, p_cb->app_id, p_cb->addr);

    (*lbl_80599fe8.p_cback)(p_cb->w4_evt, &hs_data);

    p_cb->w4_evt = 0;
    utl_freebuf((void **)&pdata);
}

void bta_hh_close_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CONN conn_dat;
    tBTA_HH_CBDATA disc_dat = {0, 0};
    UINT32 reason = p_data->hid_cback.data;
    UINT16 event = (UINT16)(p_cb->vp ? 13 : 3);

    disc_dat.handle = p_cb->hid_handle;
    disc_dat.status = (UINT8)p_data->hid_cback.data;

    if ((reason & 0x0700) || reason == 15 || reason == 14 || !p_cb->opened) {
        conn_dat.handle = p_cb->hid_handle;
        conn_dat.status = (UINT8)((reason == 15) ? 12 : 6);
        bdcpy(conn_dat.bda, p_cb->addr);
        HID_HostCloseDev(p_cb->hid_handle);
        (*lbl_80599fe8.p_cback)(2, &conn_dat);
        bta_hh_trace_dev_db();
        return;
    }

    bta_hh_co_close(p_cb->hid_handle, p_cb->app_id);

    bta_sys_conn_close(23, p_cb->app_id, p_cb->addr);

    lbl_80599fe8.cnt_num--;
    p_cb->opened = FALSE;

    if (disc_dat.status) {
        disc_dat.status = 6;
    }

    (*lbl_80599fe8.p_cback)(event, &disc_dat);

    if (p_cb->vp) {
        HID_HostRemoveDev(p_cb->hid_handle);
        bta_hh_clean_up_kdev(p_cb);
    }

    bta_hh_trace_dev_db();

    p_cb->vp = FALSE;
    p_cb->w4_evt = 0;

    if (lbl_80599fe8.cnt_num == 0 && lbl_80599fe8.w4_disable) {
        bta_hh_disc_cmpl();
    }
}

void bta_hh_get_dscp_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    (void)p_data;
    (*lbl_80599fe8.p_cback)(10, &p_cb->dscp_info);
}

void bta_hh_maint_dev_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_MAINT_DEV *p_dev_info = &p_data->api_maintdev;
    tBTA_HH_CONN dev_info;
    UINT8 dev_handle;

    dev_info.status = 6;
    dev_info.handle = 0xFF;

    switch (p_dev_info->sub_event) {
    case 11:
        bdcpy(dev_info.bda, p_dev_info->bda);
        if (p_cb->hid_handle == 0xFF) {
            if (HID_HostAddDev(p_dev_info->bda, p_dev_info->attr_mask, &dev_handle) == 0) {
                dev_info.handle = dev_handle;
                dev_info.status = 0;
                bta_hh_add_device_to_list(p_cb, dev_handle, p_dev_info->attr_mask, NULL,
                                          p_dev_info->sub_class, p_dev_info->app_id);
                lbl_80599fe8.cb_index[dev_handle] = p_cb->index;
            }
        } else {
            dev_info.handle = p_cb->hid_handle;
            dev_info.status = 0;
        }
        bta_hh_trace_dev_db();
        break;

    case 12:
        dev_info.handle = (UINT8)p_dev_info->hdr.layer_specific;
        bdcpy(dev_info.bda, p_cb->addr);
        if (p_cb->state != 3) {
            if (HID_HostRemoveDev(dev_info.handle) == 0) {
                dev_info.status = 0;
                bta_hh_clean_up_kdev(p_cb);
            }
        }
        break;

    default:
        if (appl_trace_level >= 5) {
            LogMsg_0(0x00000504, "invalid command");
        }
        break;
    }

    (*lbl_80599fe8.p_cback)(p_dev_info->sub_event, &dev_info);
}

void bta_hh_get_acl_q_info(void) {
    UINT8 i;
    UINT8 num_links = 0;
    tBTA_HH_DEV_CB *p_cb;
    tBTA_HH_ACL_QUEUE_INFO get_queue_info;
    tL2C_CCB *p_ccb;
    tL2C_LCB *p_lcb;

    memset(&get_queue_info, 0, sizeof(tBTA_HH_ACL_QUEUE_INFO));

    for (i = 0; i < 16; i++) {
        p_cb = &lbl_80599fe8.kdev[i];
        if (p_cb->in_use && p_cb->state == 3) {
            get_queue_info.queue_info[num_links].handle = p_cb->hid_handle;
            if ((p_ccb = l2cu_find_ccb_by_cid(NULL, lbl_8059ced8.devices[p_cb->hid_handle].ctrl_cid)) != NULL) {
                if ((p_lcb = p_ccb->p_lcb) != NULL && p_lcb->in_use) {
                    get_queue_info.queue_info[num_links].num_queued = p_lcb->link_xmit_q_count;
                    get_queue_info.queue_info[num_links].num_not_acked = p_lcb->sent_not_acked;
                }
            }
            num_links++;
        }
    }

    get_queue_info.num_avail_buffs = lbl_8059d2e0.controller_xmit_window;
    get_queue_info.num_buffs = lbl_8059d2e0.num_lm_acl_bufs;
    get_queue_info.num_links = num_links;

    (*lbl_80599fe8.p_cback)(15, &get_queue_info);
}

void bta_hh_write_dev_act(tBTA_HH_DEV_CB *p_cb, tBTA_HH_DATA *p_data) {
    tBTA_HH_CBDATA cbdata = {0, 0};
    UINT16 event = p_data->api_sndcmd.t_type;
    UINT8 status;

    cbdata.handle = p_cb->hid_handle;

    if ((status = HID_HostWriteDev(p_cb->hid_handle, p_data->api_sndcmd.t_type,
                                   p_data->api_sndcmd.param, p_data->api_sndcmd.data,
                                   p_data->api_sndcmd.rpt_id, p_data->api_sndcmd.p_data)) != 0) {
        if (appl_trace_level >= 1) {
            LogMsg_1(0x00000500, "HID_HostWriteDev Error %d", status);
        }

        cbdata.status = 6;

        if (p_data->api_sndcmd.t_type != 1 && p_data->api_sndcmd.t_type != 10) {
            (*lbl_80599fe8.p_cback)(event, &cbdata);
        } else if (p_data->api_sndcmd.param == 5) {
            (*lbl_80599fe8.p_cback)(13, &cbdata);
        }
        return;
    }

    switch (p_data->api_sndcmd.t_type) {
    case 6:
    case 7:
    case 4:
    case 5:
    case 8:
    case 9:
        p_cb->w4_evt = event;
        break;
    case 1:
    case 10:
        if (p_data->api_sndcmd.param == 5) {
            p_cb->vp = TRUE;
        }
        break;
    case 11:
    default:
        if (appl_trace_level >= 5) {
            LogMsg_1(0x00000504, "bta_hh_write_dev_act:: cmd type = %d",
                     p_data->api_sndcmd.t_type);
        }
        break;
    }

    if (p_data->api_sndcmd.t_type != 1) {
        bta_sys_busy(23, p_cb->app_id, p_cb->addr);
        bta_sys_idle(23, p_cb->app_id, p_cb->addr);
    } else if (p_data->api_sndcmd.param == 3) {
        bta_sys_sco_close(23, p_cb->app_id, p_cb->addr);
    } else if (p_data->api_sndcmd.param == 4) {
        bta_sys_busy(23, p_cb->app_id, p_cb->addr);
    }
}

void bta_hh_cback(UINT8 dev_handle, UINT8 event, UINT32 data, BT_HDR *pdata) {
    tBTA_HH_CBACK_DATA *p_buf = NULL;
    UINT16 sm_event = 0x1710;
    UINT8 xx = 0;

    if (appl_trace_level >= 5) {
        LogMsg_1(0x00000504, "bta_hh_cback::HID_event [%s]",
                 (UINT32)bta_hh_hid_event_name(event));
    }

    switch (event) {
    case 0:
        sm_event = 0x1702;
        break;
    case 1:
        sm_event = 0x1703;
        break;
    case 3:
        sm_event = 0x1704;
        break;
    case 7:
        sm_event = 0x1706;
        break;
    case 5:
        sm_event = 0x1705;
        break;
    case 2:
        break;
    case 4:
    case 6:
        utl_freebuf((void **)&pdata);
        break;
    case 8:
        for (xx = 0; xx < 16; xx++) {
            if (lbl_80599fe8.kdev[xx].hid_handle == dev_handle) {
                lbl_80599fe8.kdev[xx].vp = TRUE;
                break;
            }
        }
        break;
    default:
        break;
    }

    if (sm_event != 0x1710) {
        if ((p_buf = (tBTA_HH_CBACK_DATA *)GKI_getbuf(0x18)) != NULL) {
            p_buf->hdr.event = sm_event;
            p_buf->hdr.layer_specific = (UINT16)dev_handle;
            p_buf->data = data;
            p_buf->p_data = pdata;
            bta_sys_sendmsg(p_buf);
        }
    }
}
