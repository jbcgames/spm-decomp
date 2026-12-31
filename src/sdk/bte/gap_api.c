typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    void *p_first;
    void *p_last;
    UINT16 count;
    UINT16 pad;
} BUFFER_Q;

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
    UINT8 mode;
    UINT8 tx_win_sz;
    UINT8 max_transmit;
    UINT16 rtrans_tout;
    UINT16 mon_tout;
    UINT16 mps;
} tL2CAP_FCR_OPTS;

typedef struct {
    UINT16 result;
    BOOLEAN mtu_present;
    UINT8 pad0;
    UINT16 mtu;
    BOOLEAN qos_present;
    UINT8 pad1;
    FLOW_SPEC qos;
    BOOLEAN flush_to_present;
    UINT8 pad2;
    UINT16 flush_to;
    BOOLEAN fcr_present;
    UINT8 pad3;
    tL2CAP_FCR_OPTS fcr;
} tL2CAP_CFG_INFO;

typedef void (*tL2CA_CONNECT_IND_CB)(BD_ADDR, UINT16, UINT16, UINT8);
typedef void (*tL2CA_CONNECT_CFM_CB)(UINT16, UINT16);
typedef void (*tL2CA_CONNECT_PND_CB)(UINT16);
typedef void (*tL2CA_CONFIG_IND_CB)(UINT16, tL2CAP_CFG_INFO *);
typedef void (*tL2CA_CONFIG_CFM_CB)(UINT16, tL2CAP_CFG_INFO *);
typedef void (*tL2CA_DISCONNECT_IND_CB)(UINT16, BOOLEAN);
typedef void (*tL2CA_DISCONNECT_CFM_CB)(UINT16, UINT16);
typedef void (*tL2CA_QOS_VIOLATION_IND_CB)(BD_ADDR);
typedef void (*tL2CA_DATA_IND_CB)(UINT16, BT_HDR *);
typedef void (*tL2CA_CONGESTION_STATUS_CB)(UINT16, BOOLEAN);

typedef struct {
    tL2CA_CONNECT_IND_CB pL2CA_ConnectInd_Cb;
    tL2CA_CONNECT_CFM_CB pL2CA_ConnectCfm_Cb;
    tL2CA_CONNECT_PND_CB pL2CA_ConnectPnd_Cb;
    tL2CA_CONFIG_IND_CB pL2CA_ConfigInd_Cb;
    tL2CA_CONFIG_CFM_CB pL2CA_ConfigCfm_Cb;
    tL2CA_DISCONNECT_IND_CB pL2CA_DisconnectInd_Cb;
    tL2CA_DISCONNECT_CFM_CB pL2CA_DisconnectCfm_Cb;
    tL2CA_QOS_VIOLATION_IND_CB pL2CA_QoSViolationInd_Cb;
    tL2CA_DATA_IND_CB pL2CA_DataInd_Cb;
    tL2CA_CONGESTION_STATUS_CB pL2CA_CongestionStatus_Cb;
} tL2CAP_APPL_INFO;

typedef void (*tGAP_CONN_CALLBACK)(UINT16 gap_handle, UINT16 event);

typedef struct {
    UINT8 con_state;
    UINT8 con_flags;
    UINT8 pad0[2];
    UINT16 gap_handle;
    UINT16 connection_id;
    BOOLEAN rem_addr_specified;
    BD_ADDR rem_dev_address;
    UINT8 pad1;
    UINT16 psm;
    UINT16 rem_mtu_size;
    BUFFER_Q rx_queue;
    tGAP_CONN_CALLBACK p_callback;
    tL2CAP_CFG_INFO cfg;
    UINT8 pad_end[0x0C];
} tGAP_CCB;

typedef struct {
    tL2CAP_APPL_INFO reg_info;
    tGAP_CCB ccb_pool[8];
} tGAP_CONN;

typedef struct {
    UINT8 pad0[0x28];
    UINT8 trace_level;
    UINT8 pad1[0x84 - 0x29];
    tGAP_CONN conn;
} tGAP_CB;

extern tGAP_CB gap_cb;

extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern void GKI_freebuf(void *memPtr);
extern BOOLEAN L2CA_ConnectRsp(BD_ADDR p_bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
extern BOOLEAN L2CA_ConfigReq(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_ConfigRsp(UINT16 cid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_DisconnectReq(UINT16 cid);
extern BOOLEAN L2CA_DisconnectRsp(UINT16 cid);
extern void L2CA_Deregister(UINT16 psm);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define GAP_TRACE_WARNING0(m)      { if (gap_cb.trace_level >= 2) LogMsg_0(0x000E0001, m); }
#define GAP_TRACE_EVENT1(m, p1)    { if (gap_cb.trace_level >= 4) LogMsg_1(0x000E0003, m, (UINT32)(p1)); }
#define GAP_TRACE_EVENT2(m, p1, p2){ if (gap_cb.trace_level >= 4) LogMsg_2(0x000E0003, m, (UINT32)(p1), (UINT32)(p2)); }

void gap_conn_init(void);
void gap_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
void gap_connect_cfm(UINT16 l2cap_cid, UINT16 result);
void gap_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void gap_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void gap_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed);
void gap_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg);
void gap_congestion_ind(UINT16 lcid, BOOLEAN is_congested);

static tGAP_CCB *gap_find_ccb_by_cid(UINT16 cid) {
    UINT16 xx;
    tGAP_CCB *p_ccb;

    for (xx = 0, p_ccb = gap_cb.conn.ccb_pool; xx < 8; xx++, p_ccb++) {
        if ((p_ccb->con_state != 0) && (p_ccb->connection_id == cid))
            return p_ccb;
    }

    return 0;
}

static void gap_release_ccb(tGAP_CCB *p_ccb) {
    UINT16 xx;
    UINT16 psm = p_ccb->psm;

    while (p_ccb->rx_queue.p_first)
        GKI_freebuf(GKI_dequeue(&p_ccb->rx_queue));

    p_ccb->con_state = 0;

    for (xx = 0, p_ccb = gap_cb.conn.ccb_pool; xx < 8; xx++, p_ccb++) {
        if ((p_ccb->con_state != 0) && (p_ccb->psm == psm))
            return;
    }

    L2CA_Deregister(psm);
}

void gap_conn_init(void) {
    gap_cb.conn.reg_info.pL2CA_ConnectInd_Cb = gap_connect_ind;
    gap_cb.conn.reg_info.pL2CA_ConnectCfm_Cb = gap_connect_cfm;
    gap_cb.conn.reg_info.pL2CA_ConnectPnd_Cb = 0;
    gap_cb.conn.reg_info.pL2CA_ConfigInd_Cb = gap_config_ind;
    gap_cb.conn.reg_info.pL2CA_ConfigCfm_Cb = gap_config_cfm;
    gap_cb.conn.reg_info.pL2CA_DisconnectInd_Cb = gap_disconnect_ind;
    gap_cb.conn.reg_info.pL2CA_DisconnectCfm_Cb = 0;
    gap_cb.conn.reg_info.pL2CA_QoSViolationInd_Cb = 0;
    gap_cb.conn.reg_info.pL2CA_DataInd_Cb = gap_data_ind;
    gap_cb.conn.reg_info.pL2CA_CongestionStatus_Cb = gap_congestion_ind;
}

void gap_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id) {
    UINT16 xx;
    tGAP_CCB *p_ccb;

    for (xx = 0, p_ccb = gap_cb.conn.ccb_pool; xx < 8; xx++, p_ccb++) {
        if ((p_ccb->con_state == 1) && (p_ccb->psm == psm) &&
            (!p_ccb->rem_addr_specified || !memcmp(bd_addr, p_ccb->rem_dev_address, 6))) {
            break;
        }
    }

    if (xx == 8) {
        GAP_TRACE_WARNING0("*******");
        GAP_TRACE_WARNING0("WARNING: GAP Conn Indication for Unexpected Bd Addr...Disconnecting");
        GAP_TRACE_WARNING0("*******");

        L2CA_DisconnectReq(l2cap_cid);
        return;
    }

    p_ccb->con_state = 3;

    memcpy(p_ccb->rem_dev_address, bd_addr, 6);
    p_ccb->connection_id = l2cap_cid;

    L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, 0, 0);

    GAP_TRACE_EVENT1("GAP_CONN - Rcvd L2CAP conn ind, CID: 0x%x", p_ccb->connection_id);

    L2CA_ConfigReq(l2cap_cid, &p_ccb->cfg);
}

void gap_connect_cfm(UINT16 l2cap_cid, UINT16 result) {
    tGAP_CCB *p_ccb;

    if ((p_ccb = gap_find_ccb_by_cid(l2cap_cid)) == 0)
        return;

    if ((result == 0) && (p_ccb->con_state == 2)) {
        p_ccb->con_state = 3;
        L2CA_ConfigReq(l2cap_cid, &p_ccb->cfg);
    } else {
        if (p_ccb->p_callback)
            (*p_ccb->p_callback)(p_ccb->gap_handle, 0x101);
        gap_release_ccb(p_ccb);
    }
}

void gap_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    tGAP_CCB *p_ccb;

    if ((p_ccb = gap_find_ccb_by_cid(l2cap_cid)) == 0)
        return;

    if ((!p_cfg->mtu_present) || (p_cfg->mtu > 1691)) {
        p_ccb->rem_mtu_size = 1691;
    } else {
        p_ccb->rem_mtu_size = p_cfg->mtu;
    }

    p_cfg->flush_to_present = 0;
    p_cfg->mtu_present = 0;
    p_cfg->result = 0;

    L2CA_ConfigRsp(l2cap_cid, p_cfg);

    p_ccb->con_flags |= 2;

    if (p_ccb->con_flags & 4) {
        p_ccb->con_state = 4;
        (*p_ccb->p_callback)(p_ccb->gap_handle, 0x100);
    }
}

void gap_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    tGAP_CCB *p_ccb;

    if ((p_ccb = gap_find_ccb_by_cid(l2cap_cid)) == 0)
        return;

    if (p_cfg->result == 0) {
        p_ccb->con_flags |= 4;

        if (p_ccb->con_flags & 2) {
            p_ccb->con_state = 4;
            (*p_ccb->p_callback)(p_ccb->gap_handle, 0x100);
        }
    } else {
        (*p_ccb->p_callback)(p_ccb->gap_handle, 0x101);
        gap_release_ccb(p_ccb);
    }
}

void gap_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed) {
    tGAP_CCB *p_ccb;

    GAP_TRACE_EVENT1("GAP_CONN - Rcvd L2CAP disc, CID: 0x%x", l2cap_cid);

    if ((p_ccb = gap_find_ccb_by_cid(l2cap_cid)) == 0)
        return;

    if (ack_needed)
        L2CA_DisconnectRsp(l2cap_cid);

    (*p_ccb->p_callback)(p_ccb->gap_handle, 0x101);
    gap_release_ccb(p_ccb);
}

void gap_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg) {
    tGAP_CCB *p_ccb;

    if ((p_ccb = gap_find_ccb_by_cid(l2cap_cid)) == 0) {
        GKI_freebuf(p_msg);
        return;
    }

    if (p_ccb->con_state == 4) {
        GKI_enqueue(&p_ccb->rx_queue, p_msg);
        (*p_ccb->p_callback)(p_ccb->gap_handle, 0x102);
    } else {
        GKI_freebuf(p_msg);
    }
}

void gap_congestion_ind(UINT16 lcid, BOOLEAN is_congested) {
    tGAP_CCB *p_ccb;
    UINT16 event;

    GAP_TRACE_EVENT2("GAP_CONN - Rcvd L2CAP Is Congested (%d), CID: 0x%x", is_congested, lcid);

    if ((p_ccb = gap_find_ccb_by_cid(lcid)) == 0)
        return;

    event = (UINT16)(is_congested ? 0x103 : 0x104);
    (*p_ccb->p_callback)(p_ccb->gap_handle, event);
}
