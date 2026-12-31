extern void *memset(void *s, int c, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);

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
    UINT16 result;
    BOOLEAN mtu_present;
    UINT8 pad0;
    UINT16 mtu;
    BOOLEAN qos_present;
    UINT8 pad1[0x20 - 0x07];
    BOOLEAN flush_to_present;
    UINT8 pad2;
    UINT16 flush_to;
    UINT8 pad3[0x3C - 0x24];
} tL2CAP_CFG_INFO;

typedef void tL2CA_CONNECT_IND_CB(BD_ADDR bd_addr, UINT16 lcid, UINT16 psm, UINT8 id);
typedef void tL2CA_CONNECT_CFM_CB(UINT16 lcid, UINT16 result);
typedef void tL2CA_CONNECT_PND_CB(UINT16 lcid);
typedef void tL2CA_CONFIG_IND_CB(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
typedef void tL2CA_CONFIG_CFM_CB(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
typedef void tL2CA_DISCONNECT_IND_CB(UINT16 lcid, BOOLEAN ack_needed);
typedef void tL2CA_DISCONNECT_CFM_CB(UINT16 lcid, UINT16 result);
typedef void tL2CA_QOS_VIOLATION_IND_CB(BD_ADDR bd_addr);
typedef void tL2CA_DATA_IND_CB(UINT16 lcid, BT_HDR *p_buf);
typedef void tL2CA_CONGESTION_STATUS_CB(UINT16 lcid, BOOLEAN is_congested);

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
    tL2CA_CONGESTION_STATUS_CB *pL2CA_CongestionStatus_Cb;
} tL2CAP_APPL_INFO;

typedef struct {
    UINT8 con_state;
    UINT8 con_flags;
    BD_ADDR device_address;
    UINT8 timer_entry[0x18];
    UINT16 rem_mtu_size;
    UINT16 connection_id;
    UINT8 pad0[0x414 - 0x24];
    void (*p_cb)(UINT16 result);
    UINT8 pad1[0x472 - 0x418];
    UINT16 disconnect_reason;
} tCONN_CB;

typedef struct {
    tL2CAP_CFG_INFO l2cap_my_cfg;
    UINT8 pad0[0x4604 - 0x3C];
    tL2CAP_APPL_INFO reg_info;
    UINT16 max_attr_list_size;
    UINT16 max_recs_per_search;
    UINT8 trace_level;
    UINT8 pad1[3];
} tSDP_CB;

tSDP_CB sdp_cb;

extern BOOLEAN BTM_SetSecurityLevel(BOOLEAN is_originator, char *p_name, UINT8 service_id,
                                    UINT8 sec_level, UINT16 psm, UINT32 mx_proto_id,
                                    UINT32 mx_chan_id);
extern UINT8 L2CA_Register(UINT16 psm, tL2CAP_APPL_INFO *p_cb_info);
extern UINT16 L2CA_ConnectReq(UINT16 psm, BD_ADDR bd_addr);
extern BOOLEAN L2CA_ConnectRsp(BD_ADDR bd_addr, UINT8 id, UINT16 lcid, UINT16 result, UINT16 status);
extern BOOLEAN L2CA_ConfigReq(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_ConfigRsp(UINT16 lcid, tL2CAP_CFG_INFO *p_cfg);
extern BOOLEAN L2CA_DisconnectReq(UINT16 lcid);
extern BOOLEAN L2CA_DisconnectRsp(UINT16 lcid);
extern void GKI_freebuf(void *p_buf);
extern void btu_start_timer(void *p_tle, UINT16 type, UINT32 timeout);
extern tCONN_CB *sdpu_allocate_ccb(void);
extern void sdpu_release_ccb(tCONN_CB *p_ccb);
extern tCONN_CB *sdpu_find_ccb_by_cid(UINT16 cid);
extern void sdp_disc_connected(tCONN_CB *p_ccb);
extern void sdp_disc_server_rsp(tCONN_CB *p_ccb, BT_HDR *p_msg);
extern void sdp_server_handle_client_req(tCONN_CB *p_ccb, BT_HDR *p_msg);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define SDP_TRACE_ERROR0(m)         { if (sdp_cb.trace_level >= 1) LogMsg_0(0x000A0000, m); }
#define SDP_TRACE_WARNING0(m)       { if (sdp_cb.trace_level >= 2) LogMsg_0(0x000A0001, m); }
#define SDP_TRACE_WARNING1(m, p1)   { if (sdp_cb.trace_level >= 2) LogMsg_1(0x000A0001, m, (UINT32)(p1)); }
#define SDP_TRACE_WARNING2(m, p1, p2) { if (sdp_cb.trace_level >= 2) LogMsg_2(0x000A0001, m, (UINT32)(p1), (UINT32)(p2)); }
#define SDP_TRACE_EVENT0(m)         { if (sdp_cb.trace_level >= 4) LogMsg_0(0x000A0003, m); }
#define SDP_TRACE_EVENT1(m, p1)     { if (sdp_cb.trace_level >= 4) LogMsg_1(0x000A0003, m, (UINT32)(p1)); }
#define SDP_TRACE_EVENT2(m, p1, p2) { if (sdp_cb.trace_level >= 4) LogMsg_2(0x000A0003, m, (UINT32)(p1), (UINT32)(p2)); }

void sdp_init(void);
void sdp_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id);
void sdp_connect_cfm(UINT16 l2cap_cid, UINT16 result);
void sdp_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void sdp_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg);
void sdp_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed);
void sdp_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg);
tCONN_CB *sdp_conn_originate(UINT8 *p_bd_addr);
void sdp_disconnect(tCONN_CB *p_ccb, UINT16 reason);
void sdp_disconnect_cfm(UINT16 l2cap_cid, UINT16 result);
void sdp_conn_timeout(tCONN_CB *p_ccb);

void sdp_init(void) {
    memset(&sdp_cb, 0, sizeof(tSDP_CB));

    sdp_cb.l2cap_my_cfg.mtu_present = 1;
    sdp_cb.l2cap_my_cfg.mtu = 0x0100;
    sdp_cb.l2cap_my_cfg.flush_to_present = 1;
    sdp_cb.l2cap_my_cfg.flush_to = 0xFFFF;

    sdp_cb.max_attr_list_size = 0x00F0;
    sdp_cb.max_recs_per_search = 0x0015;

    if (!BTM_SetSecurityLevel(0, "Service Discovery", 0, 0, 1, 0, 0)) {
        SDP_TRACE_ERROR0("Security Registration Server failed");
        return;
    }

    if (!BTM_SetSecurityLevel(1, "Service Discovery", 0, 0, 1, 0, 0)) {
        SDP_TRACE_ERROR0("Security Registration for Client failed");
        return;
    }

    sdp_cb.trace_level = 0;

    sdp_cb.reg_info.pL2CA_ConnectInd_Cb = sdp_connect_ind;
    sdp_cb.reg_info.pL2CA_ConnectCfm_Cb = sdp_connect_cfm;
    sdp_cb.reg_info.pL2CA_ConnectPnd_Cb = (tL2CA_CONNECT_PND_CB *)0;
    sdp_cb.reg_info.pL2CA_ConfigInd_Cb = sdp_config_ind;
    sdp_cb.reg_info.pL2CA_ConfigCfm_Cb = sdp_config_cfm;
    sdp_cb.reg_info.pL2CA_DisconnectInd_Cb = sdp_disconnect_ind;
    sdp_cb.reg_info.pL2CA_DisconnectCfm_Cb = sdp_disconnect_cfm;
    sdp_cb.reg_info.pL2CA_QoSViolationInd_Cb = (tL2CA_QOS_VIOLATION_IND_CB *)0;
    sdp_cb.reg_info.pL2CA_DataInd_Cb = sdp_data_ind;
    sdp_cb.reg_info.pL2CA_CongestionStatus_Cb = (tL2CA_CONGESTION_STATUS_CB *)0;

    if (!L2CA_Register(1, &sdp_cb.reg_info)) {
        SDP_TRACE_ERROR0("SDP Registration failed");
    }
}

void sdp_connect_ind(BD_ADDR bd_addr, UINT16 l2cap_cid, UINT16 psm, UINT8 l2cap_id) {
    tCONN_CB *p_ccb;
    (void)psm;

    if ((p_ccb = sdpu_allocate_ccb()) == (tCONN_CB *)0) {
        return;
    }

    p_ccb->con_state = 2;

    memcpy(&p_ccb->device_address[0], bd_addr, 6);
    p_ccb->connection_id = l2cap_cid;

    L2CA_ConnectRsp(bd_addr, l2cap_id, l2cap_cid, 0, 0);
    L2CA_ConfigReq(l2cap_cid, &sdp_cb.l2cap_my_cfg);

    SDP_TRACE_EVENT1("SDP - Rcvd L2CAP conn ind, sent config req, CID 0x%x", p_ccb->connection_id);
}

void sdp_connect_cfm(UINT16 l2cap_cid, UINT16 result) {
    tCONN_CB *p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING1("SDP - Rcvd conn cnf for unknown CID 0x%x", l2cap_cid);
        return;
    }

    if ((result == 0) && (p_ccb->con_state == 1)) {
        p_ccb->con_state = 2;
        L2CA_ConfigReq(l2cap_cid, &sdp_cb.l2cap_my_cfg);
        SDP_TRACE_EVENT1("SDP - got conn cnf, sent cfg req, CID: 0x%x", p_ccb->connection_id);
    } else {
        SDP_TRACE_WARNING2("SDP - Rcvd conn cnf with error: 0x%x  CID 0x%x", result, p_ccb->connection_id);

        if (p_ccb->p_cb) {
            if ((result == 0x0E) || (result == 0x05) || (result == 0x18) ||
                (result == 0x29) || (result == 0x06)) {
                (*p_ccb->p_cb)(0xFFF6);
            } else if (result == 0x0F) {
                (*p_ccb->p_cb)(0xFFF7);
            } else {
                (*p_ccb->p_cb)(0xFFF1);
            }
        }

        sdpu_release_ccb(p_ccb);
    }
}

void sdp_config_ind(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    tCONN_CB *p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (!p_cfg->mtu_present) {
        p_ccb->rem_mtu_size = 0x0100;
    } else if (p_cfg->mtu > 0x0100) {
        p_ccb->rem_mtu_size = 0x0100;
    } else {
        p_ccb->rem_mtu_size = p_cfg->mtu;
    }

    p_cfg->flush_to_present = 0;
    p_cfg->mtu_present = 0;
    p_cfg->result = 0;

    L2CA_ConfigRsp(l2cap_cid, p_cfg);

    SDP_TRACE_EVENT1("SDP - Rcvd cfg ind, sent cfg cfm, CID: 0x%x", l2cap_cid);

    p_ccb->con_flags |= 0x02;

    if (p_ccb->con_flags & 0x04) {
        p_ccb->con_state = 3;

        if (p_ccb->con_flags & 0x01) {
            sdp_disc_connected(p_ccb);
        } else {
            btu_start_timer(&p_ccb->timer_entry, 5, 30);
        }
    }
}

void sdp_config_cfm(UINT16 l2cap_cid, tL2CAP_CFG_INFO *p_cfg) {
    tCONN_CB *p_ccb;

    SDP_TRACE_EVENT2("SDP - Rcvd cfg cfm, CID: 0x%x  Result: %d", l2cap_cid, p_cfg->result);

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP cfg ind, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (p_cfg->result == 0) {
        p_ccb->con_flags |= 0x04;

        if (p_ccb->con_flags & 0x02) {
            p_ccb->con_state = 3;

            if (p_ccb->con_flags & 0x01) {
                sdp_disc_connected(p_ccb);
            } else {
                btu_start_timer(&p_ccb->timer_entry, 5, 30);
            }
        }
    } else {
        sdp_disconnect(p_ccb, 0xFFF2);
    }
}

void sdp_disconnect_ind(UINT16 l2cap_cid, BOOLEAN ack_needed) {
    tCONN_CB *p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP disc, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    if (ack_needed) {
        L2CA_DisconnectRsp(l2cap_cid);
    }

    SDP_TRACE_EVENT1("SDP - Rcvd L2CAP disc, CID: 0x%x", l2cap_cid);

    if (p_ccb->p_cb) {
        (*p_ccb->p_cb)((UINT16)((p_ccb->con_state == 3) ? 0 : 0xFFF1));
    }

    sdpu_release_ccb(p_ccb);
}

void sdp_data_ind(UINT16 l2cap_cid, BT_HDR *p_msg) {
    tCONN_CB *p_ccb;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) != (tCONN_CB *)0) {
        if (p_ccb->con_state == 3) {
            if (p_ccb->con_flags & 0x01) {
                sdp_disc_server_rsp(p_ccb, p_msg);
            } else {
                sdp_server_handle_client_req(p_ccb, p_msg);
            }
        } else {
            SDP_TRACE_WARNING2("SDP - Ignored L2CAP data while in state: %d, CID: 0x%x",
                               p_ccb->con_state, l2cap_cid);
        }
    } else {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP data, unknown CID: 0x%x", l2cap_cid);
    }

    GKI_freebuf(p_msg);
}

tCONN_CB *sdp_conn_originate(UINT8 *p_bd_addr) {
    tCONN_CB *p_ccb;
    UINT16 cid;

    if ((p_ccb = sdpu_allocate_ccb()) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING0("SDP - no spare CCB for orig");
        return (tCONN_CB *)0;
    }

    SDP_TRACE_EVENT0("SDP - Originate started");

    p_ccb->con_flags |= 0x01;
    memcpy(&p_ccb->device_address[0], p_bd_addr, 6);
    p_ccb->con_state = 1;

    cid = L2CA_ConnectReq(1, p_bd_addr);
    if (cid != 0) {
        p_ccb->connection_id = cid;
        return p_ccb;
    } else {
        SDP_TRACE_WARNING0("SDP - Originate failed");
        sdpu_release_ccb(p_ccb);
        return (tCONN_CB *)0;
    }
}

void sdp_disconnect(tCONN_CB *p_ccb, UINT16 reason) {
    SDP_TRACE_EVENT1("SDP - disconnect  CID: 0x%x", p_ccb->connection_id);

    if (p_ccb->con_state != 1) {
        L2CA_DisconnectReq(p_ccb->connection_id);
        p_ccb->disconnect_reason = reason;
    } else {
        if (p_ccb->p_cb) {
            (*p_ccb->p_cb)(reason);
        }
        sdpu_release_ccb(p_ccb);
    }
}

void sdp_disconnect_cfm(UINT16 l2cap_cid, UINT16 result) {
    tCONN_CB *p_ccb;
    (void)result;

    if ((p_ccb = sdpu_find_ccb_by_cid(l2cap_cid)) == (tCONN_CB *)0) {
        SDP_TRACE_WARNING1("SDP - Rcvd L2CAP disc cfm, unknown CID: 0x%x", l2cap_cid);
        return;
    }

    SDP_TRACE_EVENT1("SDP - Rcvd L2CAP disc cfm, CID: 0x%x", l2cap_cid);

    if (p_ccb->p_cb) {
        (*p_ccb->p_cb)(p_ccb->disconnect_reason);
    }

    sdpu_release_ccb(p_ccb);
}

void sdp_conn_timeout(tCONN_CB *p_ccb) {
    SDP_TRACE_EVENT2("SDP - CCB timeout in state: %d  CID: 0x%x", p_ccb->con_state, p_ccb->connection_id);

    L2CA_DisconnectReq(p_ccb->connection_id);

    if (p_ccb->p_cb) {
        (*p_ccb->p_cb)(0xFFF1);
    }

    sdpu_release_ccb(p_ccb);
}
