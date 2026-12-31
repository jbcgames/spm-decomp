
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL 0

#define BTU_TTYPE_L2CAP_CHNL 3

#define L2CAP_CHNL_CONNECT_TOUT 60
#define L2CAP_CHNL_CONNECT_TOUT_EXT 120
#define L2CAP_CHNL_CFG_TIMEOUT 30
#define L2CAP_CHNL_DISCONNECT_TOUT 30

#define L2CAP_CONN_OK 0
#define L2CAP_CONN_NO_PSM 2
#define L2CAP_CONN_SECURITY_BLOCK 3
#define L2CAP_CONN_NO_RESOURCES 4
#define L2CAP_CONN_TIMEOUT 0xEEEE
#define L2CAP_CONN_OTHER_ERROR 5

#define IB_CFG_DONE 0x01
#define OB_CFG_DONE 0x02
#define CFG_DONE_MASK 0x03

#define BTM_CMD_STARTED 1

typedef enum {
    CST_CLOSED,
    CST_ORIG_W4_SEC_COMP,
    CST_TERM_W4_SEC_COMP,
    CST_W4_L2CAP_CONNECT_RSP,
    CST_W4_L2CA_CONNECT_RSP,
    CST_CONFIG,
    CST_OPEN,
    CST_W4_L2CAP_DISCONNECT_RSP,
    CST_W4_L2CA_DISCONNECT_RSP
} tL2C_CHNL_STATE;

typedef enum {
    L2CEVT_LP_CONNECT_CFM = 0,
    L2CEVT_LP_CONNECT_CFM_NEG = 1,
    L2CEVT_LP_CONNECT_IND = 2,
    L2CEVT_LP_DISCONNECT_IND = 3,
    L2CEVT_LP_QOS_CFM = 4,
    L2CEVT_LP_QOS_CFM_NEG = 5,
    L2CEVT_LP_QOS_VIOLATION_IND = 6,
    L2CEVT_SEC_COMP = 7,
    L2CEVT_SEC_COMP_NEG = 8,
    L2CEVT_L2CAP_CONNECT_REQ = 10,
    L2CEVT_L2CAP_CONNECT_RSP = 11,
    L2CEVT_L2CAP_CONNECT_RSP_PND = 12,
    L2CEVT_L2CAP_CONNECT_RSP_NEG = 13,
    L2CEVT_L2CAP_CONFIG_REQ = 14,
    L2CEVT_L2CAP_CONFIG_RSP = 15,
    L2CEVT_L2CAP_CONFIG_RSP_NEG = 16,
    L2CEVT_L2CAP_DISCONNECT_REQ = 17,
    L2CEVT_L2CAP_DISCONNECT_RSP = 18,
    L2CEVT_L2CAP_DATA = 19,
    L2CEVT_L2CA_CONNECT_REQ = 20,
    L2CEVT_L2CA_CONNECT_RSP = 21,
    L2CEVT_L2CA_CONNECT_RSP_NEG = 22,
    L2CEVT_L2CA_CONFIG_REQ = 23,
    L2CEVT_L2CA_CONFIG_RSP = 24,
    L2CEVT_L2CA_CONFIG_RSP_NEG = 25,
    L2CEVT_L2CA_DISCONNECT_REQ = 26,
    L2CEVT_L2CA_DISCONNECT_RSP = 27,
    L2CEVT_L2CA_DATA_READ = 28,
    L2CEVT_L2CA_DATA_WRITE = 29,
    L2CEVT_TIMEOUT = 30
} tL2CEVT;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void *p_cback;
    UINT32 param;
    UINT32 ticks;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    void *p_first;
    void *p_last;
    UINT16 count;
    UINT16 pad;
} BUFFER_Q;

typedef struct {
    UINT16 result;
} tL2CAP_CFG_INFO;

typedef void (tL2CA_CONNECT_IND_CB)(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id);
typedef void (tL2CA_CONNECT_CFM_CB)(UINT16 lcid, UINT16 result);
typedef void (tL2CA_CONNECT_PND_CB)(UINT16 lcid);
typedef void (tL2CA_CONFIG_IND_CB)(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
typedef void (tL2CA_CONFIG_CFM_CB)(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
typedef void (tL2CA_DISCONNECT_IND_CB)(UINT16 lcid, BOOLEAN ack_needed);
typedef void (tL2CA_DISCONNECT_CFM_CB)(UINT16 lcid, UINT16 result);
typedef void (tL2CA_QOS_VIOLATION_IND_CB)(BD_ADDR bd_addr);
typedef void (tL2CA_DATA_IND_CB)(UINT16 lcid, BT_HDR *p_buf);

typedef struct {
    tL2CA_CONNECT_IND_CB *pL2CA_ConnectInd_Cb;
    tL2CA_CONNECT_CFM_CB *pL2CA_ConnectCfm_Cb;
    tL2CA_CONNECT_PND_CB *pL2CA_ConnectPnd_Cb;
    tL2CA_CONFIG_IND_CB *pL2CA_ConfigInd_Cb;
    tL2CA_CONFIG_CFM_CB *pL2CA_ConfigCfm_Cb;
    tL2CA_DISCONNECT_IND_CB *pL2CA_DisconnectInd_Cb;
    tL2CA_DISCONNECT_CFM_CB *pL2CA_DisconnectCfm_Cb;
    tL2CA_QOS_VIOLATION_IND_CB *pL2CA_QoSViolationInd_Cb;
    tL2CA_DATA_IND_CB *pL2CA_DataInd_Cb;
} tL2CAP_APPL_INFO;

typedef struct {
    BOOLEAN in_use;
    UINT8 pad;
    UINT16 psm;
    tL2CAP_APPL_INFO api;
} tL2C_RCB;

typedef struct {
    UINT8 pad_00[0x28];
    UINT16 handle;
    BD_ADDR remote_bd_addr;
} tL2C_LCB;

typedef struct {
    BOOLEAN in_use;
    UINT8 pad_01[3];
    tL2C_CHNL_STATE chnl_state;
    void *p_next_ccb;
    void *p_prev_ccb;
    tL2C_LCB *p_lcb;
    UINT16 local_cid;
    UINT16 remote_cid;
    TIMER_LIST_ENT timer_entry;
    tL2C_RCB *p_rcb;
    UINT8 config_done;
    UINT8 local_id;
    UINT8 remote_id;
    UINT8 flags;
    UINT8 pad_38[0x70 - 0x38];
    BUFFER_Q xmit_hold_q;
} tL2C_CCB;

typedef struct {
    BD_ADDR bd_addr;
    UINT8 status;
    UINT8 pad_07[3];
    UINT16 l2cap_result;
    UINT16 l2cap_status;
    UINT16 remote_cid;
} tL2C_CONN_INFO;

typedef struct {
    UINT8 l2cap_trace_level;
    UINT8 pad[0x800];
} tL2C_CB;

extern tL2C_CB l2cb;

extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void l2cu_release_ccb(tL2C_CCB *p_ccb);
extern void l2cu_send_peer_connect_req(tL2C_CCB *p_ccb);
extern void l2cu_send_peer_connect_rsp(tL2C_CCB *p_ccb, UINT16 result, UINT16 status);
extern void l2cu_send_peer_config_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern void l2cu_send_peer_config_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern void l2cu_send_peer_disc_req(tL2C_CCB *p_ccb);
extern void l2cu_send_peer_disc_rsp(tL2C_LCB *p_lcb, UINT8 remote_id, UINT16 local_cid, UINT16 remote_cid);
extern void l2cu_process_our_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern void l2cu_process_our_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern UINT8 l2cu_process_peer_cfg_req(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern void l2cu_process_peer_cfg_rsp(tL2C_CCB *p_ccb, tL2CAP_CFG_INFO *p_cfg);
extern void forward_peer_data(tL2C_CCB *p_ccb, BT_HDR *p_buf);
extern UINT8 btm_sec_l2cap_access_req(BD_ADDR bd_addr, UINT16 psm, UINT16 handle, BOOLEAN is_originator, void (*p_callback)(BD_ADDR, void *, UINT8));
extern void btm_sec_abort_access_req(BD_ADDR bd_addr);
extern void l2c_link_sec_comp(BD_ADDR bd_addr, void *p_ref_data, UINT8 status);
extern void GKI_freebuf(void *p_buf);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

void l2c_csm_execute(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_closed(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_orig_w4_sec_comp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_term_w4_sec_comp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_w4_l2cap_connect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_w4_l2ca_connect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_config(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_open(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_w4_l2cap_disconnect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);
void l2c_csm_w4_l2ca_disconnect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data);

void l2c_csm_execute(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    switch (p_ccb->chnl_state) {
        case CST_CLOSED:
            l2c_csm_closed(p_ccb, event, p_data);
            break;

        case CST_ORIG_W4_SEC_COMP:
            l2c_csm_orig_w4_sec_comp(p_ccb, event, p_data);
            break;

        case CST_TERM_W4_SEC_COMP:
            l2c_csm_term_w4_sec_comp(p_ccb, event, p_data);
            break;

        case CST_W4_L2CAP_CONNECT_RSP:
            l2c_csm_w4_l2cap_connect_rsp(p_ccb, event, p_data);
            break;

        case CST_W4_L2CA_CONNECT_RSP:
            l2c_csm_w4_l2ca_connect_rsp(p_ccb, event, p_data);
            break;

        case CST_CONFIG:
            l2c_csm_config(p_ccb, event, p_data);
            break;

        case CST_OPEN:
            l2c_csm_open(p_ccb, event, p_data);
            break;

        case CST_W4_L2CAP_DISCONNECT_RSP:
            l2c_csm_w4_l2cap_disconnect_rsp(p_ccb, event, p_data);
            break;

        case CST_W4_L2CA_DISCONNECT_RSP:
            l2c_csm_w4_l2ca_disconnect_rsp(p_ccb, event, p_data);
            break;

        default:
            break;
    }
}

void l2c_csm_closed(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2C_CONN_INFO *p_ci = (tL2C_CONN_INFO *)p_data;
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    tL2CA_CONNECT_CFM_CB *connect_cfm = p_ccb->p_rcb->api.pL2CA_ConnectCfm_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: CLOSED evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_LP_CONNECT_CFM:
            p_ccb->chnl_state = CST_ORIG_W4_SEC_COMP;
            btm_sec_l2cap_access_req(p_ccb->p_lcb->remote_bd_addr, p_ccb->p_rcb->psm, p_ccb->p_lcb->handle, TRUE, &l2c_link_sec_comp);
            break;

        case L2CEVT_LP_CONNECT_CFM_NEG:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling ConnectCfm_Cb(), CID: 0x%04x  Status: %d", p_ccb->local_cid, p_ci->status);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, p_ci->status);
            break;

        case L2CEVT_L2CA_CONNECT_REQ:
            if (btm_sec_l2cap_access_req(p_ccb->p_lcb->remote_bd_addr, p_ccb->p_rcb->psm, p_ccb->p_lcb->handle, TRUE, &l2c_link_sec_comp) == BTM_CMD_STARTED) {
                p_ccb->chnl_state = CST_ORIG_W4_SEC_COMP;
            }
            break;

        case L2CEVT_SEC_COMP:
            l2cu_send_peer_connect_req(p_ccb);
            p_ccb->chnl_state = CST_W4_L2CAP_CONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CONNECT_TOUT);
            break;

        case L2CEVT_SEC_COMP_NEG:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling ConnectCfm_Cb(), CID: 0x%04x  Status: %d", p_ccb->local_cid, L2CAP_CONN_TIMEOUT);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, L2CAP_CONN_SECURITY_BLOCK);
            break;

        case L2CEVT_L2CAP_CONNECT_REQ:
            p_ccb->chnl_state = CST_TERM_W4_SEC_COMP;
            btm_sec_l2cap_access_req(p_ccb->p_lcb->remote_bd_addr, p_ccb->p_rcb->psm, p_ccb->p_lcb->handle, FALSE, &l2c_link_sec_comp);
            break;

        case L2CEVT_TIMEOUT:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling ConnectCfm_Cb(), CID: 0x%04x  Status: %d", p_ccb->local_cid, L2CAP_CONN_TIMEOUT);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, L2CAP_CONN_TIMEOUT);
            break;

        case L2CEVT_L2CAP_DATA:
        case L2CEVT_L2CA_DATA_WRITE:
            GKI_freebuf(p_data);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_release_ccb(p_ccb);
            break;
    }
}

void l2c_csm_orig_w4_sec_comp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    tL2CA_CONNECT_CFM_CB *connect_cfm = p_ccb->p_rcb->api.pL2CA_ConnectCfm_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: ORIG_W4_SEC_COMP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_SEC_COMP:
            p_ccb->chnl_state = CST_W4_L2CAP_CONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CONNECT_TOUT);
            l2cu_send_peer_connect_req(p_ccb);
            p_ccb->flags = 0;
            break;

        case L2CEVT_SEC_COMP_NEG:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling ConnectCfm_Cb(), CID: 0x%04x  Status: %d", p_ccb->local_cid, L2CAP_CONN_OTHER_ERROR);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, L2CAP_CONN_OTHER_ERROR);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
        case L2CEVT_L2CAP_DATA:
            GKI_freebuf(p_data);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            btm_sec_abort_access_req(p_ccb->p_lcb->remote_bd_addr);
            l2cu_release_ccb(p_ccb);
            break;
    }
}

void l2c_csm_term_w4_sec_comp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: TERM_W4_SEC_COMP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            btm_sec_abort_access_req(p_ccb->p_lcb->remote_bd_addr);
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_SEC_COMP:
            p_ccb->chnl_state = CST_W4_L2CA_CONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CONNECT_TOUT);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Connect_Ind_Cb(), CID: 0x%04x", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_ConnectInd_Cb)(p_ccb->p_lcb->remote_bd_addr, p_ccb->local_cid, p_ccb->p_rcb->psm, p_ccb->remote_id);
            break;

        case L2CEVT_SEC_COMP_NEG:
            l2cu_send_peer_connect_rsp(p_ccb, L2CAP_CONN_SECURITY_BLOCK, 0);
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
        case L2CEVT_L2CAP_DATA:
            GKI_freebuf(p_data);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_L2CAP_DISCONNECT_REQ:
            l2cu_send_peer_disc_rsp(p_ccb->p_lcb, p_ccb->remote_id, p_ccb->local_cid, p_ccb->remote_cid);
            btm_sec_abort_access_req(p_ccb->p_lcb->remote_bd_addr);
            l2cu_release_ccb(p_ccb);
            break;
    }
}

void l2c_csm_w4_l2cap_connect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2C_CONN_INFO *p_ci = (tL2C_CONN_INFO *)p_data;
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    tL2CA_CONNECT_CFM_CB *connect_cfm = p_ccb->p_rcb->api.pL2CA_ConnectCfm_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: W4_L2CAP_CON_RSP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            p_ccb->chnl_state = CST_CLOSED;
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CAP_CONNECT_RSP:
            p_ccb->remote_cid = p_ci->remote_cid;
            p_ccb->chnl_state = CST_CONFIG;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Connect_Cfm_Cb(), CID: 0x%04x, Success", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_ConnectCfm_Cb)(p_ccb->local_cid, L2CAP_CONN_OK);
            break;

        case L2CEVT_L2CAP_CONNECT_RSP_PND:
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CONNECT_TOUT_EXT);
            if (p_ccb->p_rcb->api.pL2CA_ConnectPnd_Cb) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_0(0x00080002, "L2CAP - Calling Connect_Pnd_Cb()");
                }
                (*p_ccb->p_rcb->api.pL2CA_ConnectPnd_Cb)(0);
            }
            break;

        case L2CEVT_L2CAP_CONNECT_RSP_NEG:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling Connect_Cfm_Cb(), CID: 0x%04x, Failure Code: %d", p_ccb->local_cid, p_ci->l2cap_result);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, p_ci->l2cap_result);
            break;

        case L2CEVT_TIMEOUT:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Connect_Cfm_Cb(), CID: 0x%04x, Timeout", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*connect_cfm)(local_cid, L2CAP_CONN_TIMEOUT);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
        case L2CEVT_L2CAP_DATA:
            GKI_freebuf(p_data);
            break;
    }
}

void l2c_csm_w4_l2ca_connect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2C_CONN_INFO *p_ci = (tL2C_CONN_INFO *)p_data;
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: W4_L2CA_CON_RSP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CA_CONNECT_RSP:
            if ((!p_ci) || (p_ci->l2cap_result == L2CAP_CONN_OK)) {
                l2cu_send_peer_connect_rsp(p_ccb, L2CAP_CONN_OK, 0);
                p_ccb->chnl_state = CST_CONFIG;
                btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            } else {
                l2cu_send_peer_connect_rsp(p_ccb, p_ci->l2cap_result, p_ci->l2cap_status);
                btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CONNECT_TOUT_EXT);
            }
            break;

        case L2CEVT_L2CA_CONNECT_RSP_NEG:
            l2cu_send_peer_connect_rsp(p_ccb, p_ci->l2cap_result, p_ci->l2cap_status);
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_TIMEOUT:
            l2cu_send_peer_connect_rsp(p_ccb, L2CAP_CONN_NO_PSM, 0);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
        case L2CEVT_L2CAP_DATA:
            GKI_freebuf(p_data);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_send_peer_disc_req(p_ccb);
            p_ccb->chnl_state = CST_W4_L2CAP_DISCONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_DISCONNECT_TOUT);
            break;
    }
}

void l2c_csm_config(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2CAP_CFG_INFO *p_cfg = (tL2CAP_CFG_INFO *)p_data;
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: CONFIG evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CAP_CONFIG_REQ:
            if (l2cu_process_peer_cfg_req(p_ccb, p_cfg)) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_1(0x00080002, "L2CAP - Calling Config_Req_Cb(), CID: 0x%04x", p_ccb->local_cid);
                }
                (*p_ccb->p_rcb->api.pL2CA_ConfigInd_Cb)(p_ccb->local_cid, p_cfg);
            } else {
                l2cu_send_peer_config_rsp(p_ccb, p_cfg);
            }
            break;

        case L2CEVT_L2CAP_CONFIG_RSP:
            l2cu_process_peer_cfg_rsp(p_ccb, p_cfg);
            p_ccb->config_done |= OB_CFG_DONE;
            if (p_ccb->config_done & IB_CFG_DONE) {
                p_ccb->chnl_state = CST_OPEN;
                btu_stop_timer(&p_ccb->timer_entry);
                forward_peer_data(p_ccb, NULL);
            }
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Config_Rsp_Cb(), CID: 0x%04x", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_ConfigCfm_Cb)(p_ccb->local_cid, p_cfg);
            break;

        case L2CEVT_L2CAP_CONFIG_RSP_NEG:
            btu_stop_timer(&p_ccb->timer_entry);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_2(0x00080002, "L2CAP - Calling Config_Rsp_Cb(), CID: 0x%04x, Failure: %d", p_ccb->local_cid, p_cfg->result);
            }
            (*p_ccb->p_rcb->api.pL2CA_ConfigCfm_Cb)(p_ccb->local_cid, p_cfg);
            break;

        case L2CEVT_L2CAP_DISCONNECT_REQ:
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_DISCONNECT_TOUT);
            p_ccb->chnl_state = CST_W4_L2CA_DISCONNECT_RSP;
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  Conf Needed", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb)(p_ccb->local_cid, TRUE);
            break;

        case L2CEVT_L2CA_CONFIG_REQ:
            l2cu_process_our_cfg_req(p_ccb, p_cfg);
            l2cu_send_peer_config_req(p_ccb, p_cfg);
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            break;

        case L2CEVT_L2CA_CONFIG_RSP:
            l2cu_process_our_cfg_rsp(p_ccb, p_cfg);
            p_ccb->config_done |= IB_CFG_DONE;
            if (p_ccb->config_done & OB_CFG_DONE) {
                p_ccb->chnl_state = CST_OPEN;
                btu_stop_timer(&p_ccb->timer_entry);
                forward_peer_data(p_ccb, NULL);
            }
            l2cu_send_peer_config_rsp(p_ccb, p_cfg);
            break;

        case L2CEVT_L2CA_CONFIG_RSP_NEG:
            l2cu_send_peer_config_rsp(p_ccb, p_cfg);
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_send_peer_disc_req(p_ccb);
            p_ccb->chnl_state = CST_W4_L2CAP_DISCONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_DISCONNECT_TOUT);
            break;

        case L2CEVT_L2CAP_DATA:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling DataInd_Cb(), CID: 0x%04x", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_DataInd_Cb)(p_ccb->local_cid, (BT_HDR *)p_data);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
            if (p_ccb->config_done & OB_CFG_DONE) {
                GKI_enqueue(&p_ccb->xmit_hold_q, p_data);
            } else {
                GKI_freebuf(p_data);
            }
            break;

        case L2CEVT_TIMEOUT:
            l2cu_send_peer_disc_req(p_ccb);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;
    }
}

void l2c_csm_open(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    UINT16 local_cid = p_ccb->local_cid;
    tL2CAP_CFG_INFO *p_cfg;
    tL2C_CHNL_STATE tempstate;
    UINT8 tempcfgdone;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: OPEN evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_LP_QOS_VIOLATION_IND:
            if (p_ccb->p_rcb->api.pL2CA_QoSViolationInd_Cb) {
                (*p_ccb->p_rcb->api.pL2CA_QoSViolationInd_Cb)(p_ccb->p_lcb->remote_bd_addr);
            }
            break;

        case L2CEVT_L2CAP_CONFIG_REQ:
            p_cfg = (tL2CAP_CFG_INFO *)p_data;
            tempstate = p_ccb->chnl_state;
            tempcfgdone = p_ccb->config_done;
            p_ccb->chnl_state = CST_CONFIG;
            p_ccb->config_done = 0;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            if (l2cu_process_peer_cfg_req(p_ccb, p_cfg)) {
                (*p_ccb->p_rcb->api.pL2CA_ConfigInd_Cb)(p_ccb->local_cid, p_cfg);
            } else {
                btu_stop_timer(&p_ccb->timer_entry);
                p_ccb->chnl_state = tempstate;
                p_ccb->config_done = tempcfgdone;
                l2cu_send_peer_config_rsp(p_ccb, p_cfg);
            }
            break;

        case L2CEVT_L2CAP_DISCONNECT_REQ:
            p_ccb->chnl_state = CST_W4_L2CA_DISCONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_DISCONNECT_TOUT);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  Conf Needed", p_ccb->local_cid);
            }
            (*p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb)(p_ccb->local_cid, TRUE);
            break;

        case L2CEVT_L2CAP_DATA:
            (*p_ccb->p_rcb->api.pL2CA_DataInd_Cb)(p_ccb->local_cid, (BT_HDR *)p_data);
            break;

        case L2CEVT_L2CA_DISCONNECT_REQ:
            l2cu_send_peer_disc_req(p_ccb);
            p_ccb->chnl_state = CST_W4_L2CAP_DISCONNECT_RSP;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_DISCONNECT_TOUT);
            break;

        case L2CEVT_L2CA_DATA_WRITE:
            ((BT_HDR *)p_data)->event = p_ccb->local_cid;
            forward_peer_data(p_ccb, (BT_HDR *)p_data);
            break;

        case L2CEVT_L2CA_CONFIG_REQ:
            l2cu_process_our_cfg_req(p_ccb, (tL2CAP_CFG_INFO *)p_data);
            l2cu_send_peer_config_req(p_ccb, (tL2CAP_CFG_INFO *)p_data);
            p_ccb->chnl_state = CST_CONFIG;
            p_ccb->config_done = 0;
            btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_L2CAP_CHNL, L2CAP_CHNL_CFG_TIMEOUT);
            break;
    }
}

void l2c_csm_w4_l2cap_disconnect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2CA_DISCONNECT_CFM_CB *disconnect_cfm = p_ccb->p_rcb->api.pL2CA_DisconnectCfm_Cb;
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: W4_L2CAP_DISC_RSP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CAP_DISCONNECT_RSP:
            l2cu_release_ccb(p_ccb);
            if (disconnect_cfm) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_1(0x00080002, "L2CAP - Calling DisconnectCfm_Cb(), CID: 0x%04x", local_cid);
                }
                (*disconnect_cfm)(local_cid, L2CAP_CONN_OK);
            }
            break;

        case L2CEVT_L2CAP_DISCONNECT_REQ:
            l2cu_send_peer_disc_rsp(p_ccb->p_lcb, p_ccb->remote_id, p_ccb->local_cid, p_ccb->remote_cid);
            l2cu_release_ccb(p_ccb);
            if (disconnect_cfm) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_1(0x00080002, "L2CAP - Calling DisconnectCfm_Cb(), CID: 0x%04x", local_cid);
                }
                (*disconnect_cfm)(local_cid, L2CAP_CONN_OK);
            }
            break;

        case L2CEVT_TIMEOUT:
            l2cu_release_ccb(p_ccb);
            if (disconnect_cfm) {
                if (l2cb.l2cap_trace_level >= 3) {
                    LogMsg_1(0x00080002, "L2CAP - Calling DisconnectCfm_Cb(), CID: 0x%04x", local_cid);
                }
                (*disconnect_cfm)(local_cid, L2CAP_CONN_TIMEOUT);
            }
            break;

        case L2CEVT_L2CAP_DATA:
        case L2CEVT_L2CA_DATA_WRITE:
            GKI_freebuf(p_data);
            break;
    }
}

void l2c_csm_w4_l2ca_disconnect_rsp(tL2C_CCB *p_ccb, UINT16 event, void *p_data) {
    tL2CA_DISCONNECT_IND_CB *disconnect_ind = p_ccb->p_rcb->api.pL2CA_DisconnectInd_Cb;
    UINT16 local_cid = p_ccb->local_cid;

    if (l2cb.l2cap_trace_level >= 4) {
        LogMsg_1(0x00080003, "L2CAP - st: W4_L2CA_DISC_RSP evt: %d", event);
    }

    switch (event) {
        case L2CEVT_LP_DISCONNECT_IND:
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_TIMEOUT:
            l2cu_send_peer_disc_rsp(p_ccb->p_lcb, p_ccb->remote_id, p_ccb->local_cid, p_ccb->remote_cid);
            if (l2cb.l2cap_trace_level >= 3) {
                LogMsg_1(0x00080002, "L2CAP - Calling Disconnect_Ind_Cb(), CID: 0x%04x  No Conf Needed", p_ccb->local_cid);
            }
            l2cu_release_ccb(p_ccb);
            (*disconnect_ind)(local_cid, FALSE);
            break;

        case L2CEVT_L2CA_DISCONNECT_RSP:
            l2cu_send_peer_disc_rsp(p_ccb->p_lcb, p_ccb->remote_id, p_ccb->local_cid, p_ccb->remote_cid);
            l2cu_release_ccb(p_ccb);
            break;

        case L2CEVT_L2CAP_DATA:
        case L2CEVT_L2CA_DATA_WRITE:
            GKI_freebuf(p_data);
            break;
    }
}
