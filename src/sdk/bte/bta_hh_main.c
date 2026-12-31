typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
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
    BT_HDR hdr;
    BD_ADDR bd_addr;
    u8 pad[2];
    UINT16 sub_event;
} tBTA_HH_API_CONN;

typedef struct {
    BT_HDR hdr;
    UINT8 t_type;
} tBTA_HH_CMD_DATA;

typedef struct {
    u8 pad[0x1C];
    UINT8 state;
    u8 pad2[3];
} tBTA_HH_DEV_CB;

typedef struct {
    u8 pad[0x10];
    tBTA_HH_DEV_CB kdev[16];
    u8 pad2[4];
    UINT8 cb_index[16];
    void (*p_cback)(UINT16 event, void *p_data);
} tBTA_HH_CB;

typedef union {
    struct {
        BD_ADDR bda;
        UINT8 status;
        UINT8 handle;
    } conn;
    struct {
        UINT8 status;
        UINT8 handle;
    } dev_status;
    u8 raw[0x20];
} tBTA_HH;

typedef void (*tBTA_HH_ACTION)(tBTA_HH_DEV_CB *p_cb, void *p_data);

extern tBTA_HH_CB lbl_80599fe8;
extern UINT8 appl_trace_level;
extern const tBTA_HH_ACTION lbl_803f3008[];
extern const UINT8 (* const lbl_803f3080[])[2];

extern void *memset(void *, int, unsigned long);
extern void bdcpy(BD_ADDR a, const BD_ADDR b);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void bta_hh_api_enable(void *p_data);
extern void bta_hh_api_disable(void);
extern void bta_hh_disc_cmpl(void);
extern void bta_hh_get_acl_q_info(void);
extern UINT8 bta_hh_find_cb(BD_ADDR bda);

static char *bta_hh_state_code(UINT8 state);
void bta_hh_sm_execute(tBTA_HH_DEV_CB *p_cb, UINT16 event, void *p_data);
BOOLEAN bta_hh_hdl_event(BT_HDR *p_msg);
char *bta_hh_evt_code(UINT16 evt_code);

static char *bta_hh_state_code(UINT8 state) {
    switch (state) {
        case 0:
            return "BTA_HH_NULL_ST";
        case 1:
            return "BTA_HH_IDLE_ST";
        case 2:
            return "BTA_HH_W4_CONN_ST";
        case 3:
            return "BTA_HH_CONN_ST";
        default:
            return "unknown HID Host state";
    }
}

void bta_hh_sm_execute(tBTA_HH_DEV_CB *p_cb, UINT16 event, void *p_data) {
    const UINT8 (*state_table)[2];
    UINT8 action;
    tBTA_HH cback_data;
    UINT32 cback_event = 0;
    UINT8 in_state;

    memset(&cback_data, 0, sizeof(tBTA_HH));

    if (!p_cb) {
        if (lbl_80599fe8.p_cback) {
            switch (event) {
                case 0x1700:
                    cback_event = 2;
                    bdcpy(cback_data.conn.bda, ((tBTA_HH_API_CONN *)p_data)->bd_addr);
                    cback_data.conn.status = 9;
                    cback_data.conn.handle = 0xFF;
                    break;
                case 0x170A:
                    cback_event = ((tBTA_HH_API_CONN *)p_data)->sub_event;
                    if (cback_event == 11) {
                        bdcpy(cback_data.conn.bda, ((tBTA_HH_API_CONN *)p_data)->bd_addr);
                        cback_data.conn.status = 9;
                        cback_data.conn.handle = 0xFF;
                    } else {
                        cback_data.conn.status = 13;
                        cback_data.conn.handle = (UINT8)((BT_HDR *)p_data)->layer_specific;
                    }
                    break;
                case 0x1708:
                    cback_event = ((tBTA_HH_CMD_DATA *)p_data)->t_type;
                    if (cback_event == 7 || cback_event == 5 || cback_event == 9) {
                        cback_data.dev_status.status = 13;
                        cback_data.dev_status.handle = (UINT8)((BT_HDR *)p_data)->layer_specific;
                    } else if (cback_event != 10 && cback_event != 1) {
                        cback_data.dev_status.handle = (UINT8)((BT_HDR *)p_data)->layer_specific;
                        cback_data.dev_status.status = 13;
                    }
                    break;
                case 0x1701:
                    cback_event = 3;
                    cback_data.dev_status.status = 13;
                    cback_data.dev_status.handle = (UINT8)((BT_HDR *)p_data)->layer_specific;
                    break;
                default:
                    if (appl_trace_level >= 1) {
                        LogMsg_1(0x500, "wrong device handle: [%d]", ((BT_HDR *)p_data)->layer_specific);
                    }
                    break;
            }
            if ((cback_event & 0xFFFF) != 0) {
                lbl_80599fe8.p_cback((UINT16)(cback_event & 0xFFFF), &cback_data);
            }
        }
    } else {
        in_state = p_cb->state;
        if (appl_trace_level >= 4) {
            LogMsg_3(0x503, "bta_hh_sm_execute: State 0x%02x [%s], Event [%s]",
                     in_state, (UINT32)bta_hh_state_code(in_state), (UINT32)bta_hh_evt_code(event));
        }

        state_table = lbl_803f3080[p_cb->state - 1];
        event &= 0xFF;

        p_cb->state = state_table[event][1];

        if ((action = state_table[event][0]) != 12) {
            lbl_803f3008[action](p_cb, p_data);
        }

        if (in_state != p_cb->state) {
            if (appl_trace_level >= 5) {
                LogMsg_3(0x504, "HH State Change: [%s] -> [%s] after Event [%s]",
                         (UINT32)bta_hh_state_code(in_state),
                         (UINT32)bta_hh_state_code(p_cb->state),
                         (UINT32)bta_hh_evt_code(event));
            }
        }
    }
}

BOOLEAN bta_hh_hdl_event(BT_HDR *p_msg) {
    UINT8 index = 16;
    tBTA_HH_DEV_CB *p_cb = NULL;

    switch (p_msg->event) {
        case 0x170C:
            bta_hh_api_enable(p_msg);
            break;
        case 0x170D:
            bta_hh_api_disable();
            break;
        case 0x170F:
            bta_hh_disc_cmpl();
            break;
        case 0x170E:
            bta_hh_get_acl_q_info();
            break;
        default:
            if (p_msg->event == 0x1700) {
                index = bta_hh_find_cb(((tBTA_HH_API_CONN *)p_msg)->bd_addr);
            } else if (p_msg->event == 0x170A) {
                if (((tBTA_HH_API_CONN *)p_msg)->sub_event == 11) {
                    index = bta_hh_find_cb(((tBTA_HH_API_CONN *)p_msg)->bd_addr);
                } else {
                    index = lbl_80599fe8.cb_index[p_msg->layer_specific];
                }
            } else if (p_msg->layer_specific < 16) {
                index = lbl_80599fe8.cb_index[p_msg->layer_specific];
            }

            if (index != 16) {
                p_cb = &lbl_80599fe8.kdev[index];
            }

            if (appl_trace_level >= 5) {
                LogMsg_2(0x504, "bta_hh_hdl_event:: handle = %d dev_cb[%d] ",
                         p_msg->layer_specific, index);
            }
            bta_hh_sm_execute(p_cb, p_msg->event, p_msg);
            break;
    }

    return TRUE;
}

char *bta_hh_evt_code(UINT16 evt_code) {
    switch (evt_code) {
        case 0x170D:
            return "BTA_HH_API_DISABLE_EVT";
        case 0x170C:
            return "BTA_HH_API_ENABLE_EVT";
        case 0x1700:
            return "BTA_HH_API_OPEN_EVT";
        case 0x1701:
            return "BTA_HH_API_CLOSE_EVT";
        case 0x1702:
            return "BTA_HH_INT_OPEN_EVT";
        case 0x1703:
            return "BTA_HH_INT_CLOSE_EVT";
        case 0x1706:
            return "BTA_HH_INT_HANDSK_EVT";
        case 0x1704:
            return "BTA_HH_INT_DATA_EVT";
        case 0x1705:
            return "BTA_HH_INT_CTRL_DATA";
        case 0x1708:
            return "BTA_HH_API_WRITE_DEV_EVT";
        case 0x1707:
            return "BTA_HH_SDP_CMPL_EVT";
        case 0x170F:
            return "BTA_HH_DISC_CMPL_EVT";
        case 0x170A:
            return "BTA_HH_API_MAINT_DEV_EVT";
        case 0x1709:
            return "BTA_HH_API_GET_DSCP_EVT";
        case 0x170B:
            return "BTA_HH_OPEN_CMPL_EVT";
        case 0x170E:
            return "BTA_HH_API_GET_ACL_Q_EVT";
        default:
            return "unknown HID Host event code";
    }
}
