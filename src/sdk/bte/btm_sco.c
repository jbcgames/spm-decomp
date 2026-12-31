#define NULL ((void *)0)
extern void *memcpy(void *, const void *, unsigned long);
extern int memcmp(const void *, const void *, unsigned long);

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 tBTM_STATUS;

#define TRUE 1
#define FALSE 0

#define BTM_MAX_SCO_LINKS 3
#define BTM_INVALID_SCO_DISC_REASON 0xFFFF
#define BTM_INVALID_HCI_HANDLE 0xFFFF
#define BTM_LINK_TYPE_SCO 0
#define BTM_LINK_TYPE_ESCO 2

#define SCO_ST_UNUSED 0
#define SCO_ST_LISTENING 1
#define SCO_ST_W4_CONN_RSP 2
#define SCO_ST_CONNECTING 3
#define SCO_ST_CONNECTED 4
#define SCO_ST_DISCONNECTING 5
#define SCO_ST_PEND_UNPARK 6
#define SCO_ST_PEND_ROLECHANGE 7

#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_NO_RESOURCES 3
#define BTM_WRONG_MODE 6
#define BTM_UNKNOWN_ADDR 7

#define BTM_ESCO_CHG_EVT 1
#define BTM_ESCO_CONN_REQ_EVT 2

#define HCI_SUCCESS 0x00
#define HCI_ERR_HOST_REJECT_RESOURCES 0x0D
#define HCI_ERR_PEER_USER 0x13
#define HCI_ERR_LMP_RESPONSE_TIMEOUT 0x23
#define HCI_PROTO_VERSION_2_0 3

typedef void (tBTM_SCO_CB)(UINT16 sco_inx);
typedef void (tBTM_ESCO_CBACK)(UINT8 event, void *p_data);

typedef struct {
    UINT32 tx_bw;
    UINT32 rx_bw;
    UINT16 max_latency;
    UINT16 voice_contfmt;
    UINT16 packet_types;
    UINT8 retrans_effort;
} tBTM_ESCO_PARAMS;

typedef struct {
    UINT16 rx_pkt_len;
    UINT16 tx_pkt_len;
    BD_ADDR bd_addr;
    UINT8 link_type;
    UINT8 tx_interval;
    UINT8 retrans_window;
    UINT8 air_mode;
} tBTM_ESCO_DATA;

typedef struct {
    tBTM_ESCO_CBACK *p_esco_cback;
    tBTM_ESCO_PARAMS setup;
    tBTM_ESCO_DATA data;
} tBTM_ESCO_INFO;

typedef struct {
    tBTM_SCO_CB *p_conn_cb;
    tBTM_SCO_CB *p_disc_cb;
    UINT16 state;
    UINT16 hci_handle;
    BOOLEAN is_orig;
    BOOLEAN rem_bd_known;
    tBTM_ESCO_INFO esco;
} tSCO_CONN;

typedef struct {
    tBTM_SCO_CB *p_conn_cb;
    tSCO_CONN sco_db[BTM_MAX_SCO_LINKS];
    UINT8 pad_sco[6];
    UINT16 sco_disc_reason;
    tBTM_ESCO_PARAMS def_esco_parms;
    BOOLEAN esco_supported;
    UINT8 desired_sco_mode;
} tSCO_CB;

typedef struct {
    UINT16 max_latency;
    UINT16 packet_types;
    UINT8 retrans_effort;
} tBTM_CHG_ESCO_PARAMS;

typedef struct {
    UINT16 sco_inx;
    BD_ADDR bd_addr;
    DEV_CLASS dev_class;
    UINT8 link_type;
} tBTM_ESCO_CONN_REQ_EVT_DATA;

typedef struct {
    UINT16 sco_inx;
    UINT16 rx_pkt_len;
    UINT16 tx_pkt_len;
    BD_ADDR bd_addr;
    UINT8 hci_status;
    UINT8 tx_interval;
    UINT8 retrans_window;
} tBTM_CHG_ESCO_EVT_DATA;

typedef struct {
    UINT8 pad0[0x636];
    UINT8 hci_version;
    UINT8 pad1[0x1F];
    UINT16 btm_sco_pkt_types_supported;
    UINT8 pad2[0x11F8];
    tSCO_CB sco_cb;
    UINT8 pad3[0xEB4];
    UINT8 trace_level;
} tBTM_CB;

extern tBTM_CB btm_cb;
extern const tBTM_ESCO_PARAMS btm_esco_defaults;

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);
extern void btm_chg_all_acl_pkt_types(BOOLEAN starting);
extern UINT16 BTM_GetHCIConnHandle(BD_ADDR remote_bda);
extern BOOLEAN btsnd_hcic_reject_conn(void *p_buf, BD_ADDR dest, UINT8 reason);
extern BOOLEAN btsnd_hcic_reject_esco_conn(void *p_buf, BD_ADDR dest, UINT8 reason);
extern BOOLEAN btsnd_hcic_accept_conn(void *p_buf, BD_ADDR dest, UINT8 role);
extern BOOLEAN btsnd_hcic_accept_esco_conn(void *p_buf, BD_ADDR bd_addr, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 content_fmt, UINT8 retrans_effort, UINT16 packet_types);
extern BOOLEAN btsnd_hcic_add_SCO_conn(UINT16 handle, UINT16 packet_types);
extern BOOLEAN btsnd_hcic_setup_esco_conn(UINT16 handle, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 voice, UINT8 retrans_effort, UINT16 packet_types);
extern BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason);
extern BOOLEAN btsnd_hcic_change_conn_type(UINT16 handle, UINT16 packet_types);


void btm_sco_init(void);
void btm_esco_conn_rsp(UINT16 sco_inx, UINT8 hci_status, BD_ADDR bda, tBTM_ESCO_PARAMS *p_parms);
void btm_sco_chk_pend_unpark(UINT8 hci_status, UINT16 hci_handle, UINT8 mode);
void btm_sco_conn_req(BD_ADDR bda, DEV_CLASS dev_class, UINT8 link_type);
void btm_sco_connected(UINT8 hci_status, BD_ADDR bda, UINT16 hci_handle, tBTM_ESCO_DATA *p_esco_data);
tBTM_STATUS BTM_RemoveSco(UINT16 sco_inx);
void btm_remove_sco_links(BD_ADDR bda);
void btm_sco_removed(UINT16 hci_handle, UINT8 reason);
void btm_sco_acl_removed(BD_ADDR bda);
void btm_route_sco_data(void *p_msg);
tBTM_STATUS BTM_ChangeEScoLinkParms(UINT16 sco_inx, tBTM_CHG_ESCO_PARAMS *p_parms);
void btm_esco_proc_conn_chg(UINT8 status, UINT16 handle, UINT8 tx_interval, UINT8 retrans_window, UINT16 rx_pkt_len, UINT16 tx_pkt_len);
BOOLEAN btm_is_sco_active(UINT16 handle);
UINT8 btm_num_sco_links_active(void);
BOOLEAN btm_is_sco_active_by_bdaddr(BD_ADDR remote_bda);


static tBTM_STATUS btm_send_connect_request(UINT16 acl_handle, tBTM_ESCO_PARAMS *p_setup) {
    UINT16 temp_pkt_types;

    btm_chg_all_acl_pkt_types(TRUE);

    if (!btm_cb.sco_cb.esco_supported) {
        if (!btsnd_hcic_add_SCO_conn(acl_handle, (UINT16)((p_setup->packet_types & 0x0007) << 5))) {
            return BTM_NO_RESOURCES;
        }
    } else {
        temp_pkt_types = (UINT16)(p_setup->packet_types & btm_cb.btm_sco_pkt_types_supported & 0x003F);
        if (btm_cb.hci_version >= HCI_PROTO_VERSION_2_0) {
            temp_pkt_types |= (UINT16)((p_setup->packet_types | btm_cb.btm_sco_pkt_types_supported) & 0x03C0);
        }

        if (btm_cb.trace_level >= 3) {
            LogMsg_6(0x000D0002,
                     "      txbw 0x%x, rxbw 0x%x, lat 0x%x, voice 0x%x, retrans 0x%02x, pkt 0x%04x",
                     p_setup->tx_bw, p_setup->rx_bw, p_setup->max_latency,
                     p_setup->voice_contfmt, p_setup->retrans_effort, temp_pkt_types);
        }

        if (!btsnd_hcic_setup_esco_conn(acl_handle, p_setup->tx_bw, p_setup->rx_bw,
                                        p_setup->max_latency, p_setup->voice_contfmt,
                                        p_setup->retrans_effort, temp_pkt_types)) {
            return BTM_NO_RESOURCES;
        }
        p_setup->packet_types = temp_pkt_types;
    }

    return BTM_CMD_STARTED;
}

void btm_sco_init(void) {
    btm_cb.sco_cb.sco_disc_reason = BTM_INVALID_SCO_DISC_REASON;
    btm_cb.sco_cb.def_esco_parms = btm_esco_defaults;
    btm_cb.sco_cb.desired_sco_mode = BTM_LINK_TYPE_ESCO;
}

void btm_esco_conn_rsp(UINT16 sco_inx, UINT8 hci_status, BD_ADDR bda, tBTM_ESCO_PARAMS *p_parms) {
    tSCO_CONN *p_sco = NULL;
    void *p_buf;
    UINT16 temp_pkt_types;

    if ((p_buf = GKI_getpoolbuf(2)) == NULL) {
        if (btm_cb.trace_level >= 1) {
            LogMsg_0(0x000D0000, "btm_esco_conn_rsp -> No Resources");
        }
        return;
    }

    if (sco_inx < BTM_MAX_SCO_LINKS) {
        p_sco = &btm_cb.sco_cb.sco_db[sco_inx];
    }

    if (hci_status != HCI_SUCCESS) {
        if (p_sco) {
            p_sco->state = (UINT16)((p_sco->state == SCO_ST_W4_CONN_RSP) ? SCO_ST_LISTENING : SCO_ST_UNUSED);
        }

        if (!btm_cb.sco_cb.esco_supported) {
            btsnd_hcic_reject_conn(p_buf, bda, hci_status);
        } else {
            btsnd_hcic_reject_esco_conn(p_buf, bda, hci_status);
        }
    } else {
        btm_chg_all_acl_pkt_types(TRUE);
        p_sco->state = SCO_ST_CONNECTING;

        if (btm_cb.sco_cb.esco_supported && p_sco->esco.data.link_type == BTM_LINK_TYPE_ESCO) {
            if (p_parms) {
                p_sco->esco.setup = *p_parms;
            }

            p_sco->esco.setup.packet_types = btm_cb.sco_cb.def_esco_parms.packet_types;
            temp_pkt_types = (UINT16)(p_sco->esco.setup.packet_types & btm_cb.btm_sco_pkt_types_supported & 0x003F);
            if ((temp_pkt_types & 0x0038) == 0) {
                temp_pkt_types |= 0x0008;
            }

            if (btm_cb.hci_version >= HCI_PROTO_VERSION_2_0) {
                temp_pkt_types |= (UINT16)((p_sco->esco.setup.packet_types | btm_cb.btm_sco_pkt_types_supported) & 0x03C0);
            }

            btsnd_hcic_accept_esco_conn(p_buf, bda,
                                        p_sco->esco.setup.tx_bw,
                                        p_sco->esco.setup.rx_bw,
                                        p_sco->esco.setup.max_latency,
                                        p_sco->esco.setup.voice_contfmt,
                                        p_sco->esco.setup.retrans_effort,
                                        temp_pkt_types);
            p_sco->esco.setup.packet_types = temp_pkt_types;
        } else {
            btsnd_hcic_accept_conn(p_buf, bda, 0);
        }
    }
}

void btm_sco_chk_pend_unpark(UINT8 hci_status, UINT16 hci_handle, UINT8 mode) {
    UINT16 xx;
    UINT16 acl_handle;
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state == SCO_ST_PEND_UNPARK && mode == 0 && hci_status == HCI_SUCCESS &&
            (acl_handle = BTM_GetHCIConnHandle(p->esco.data.bd_addr)) == hci_handle) {
            if (btm_cb.trace_level >= 3) {
                LogMsg_2(0x000D0002,
                         "btm_sco_chk_pend_unpark -> (e)SCO Link for ACL handle 0x%04x, Desired Type %d",
                         acl_handle, btm_cb.sco_cb.desired_sco_mode);
            }

            if (btm_send_connect_request(acl_handle, &p->esco.setup) == BTM_CMD_STARTED) {
                p->state = SCO_ST_CONNECTING;
            }
        }
    }
}

void btm_sco_conn_req(BD_ADDR bda, DEV_CLASS dev_class, UINT8 link_type) {
    tSCO_CB *p_sco = &btm_cb.sco_cb;
    tSCO_CONN *p = &p_sco->sco_db[0];
    UINT16 xx;
    tBTM_ESCO_CONN_REQ_EVT_DATA evt_data;

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (((p->state == SCO_ST_LISTENING && p->rem_bd_known) ||
             p->state == SCO_ST_CONNECTING) &&
            !memcmp(p->esco.data.bd_addr, bda, 6)) {
            p->rem_bd_known = TRUE;
            p->esco.data.link_type = link_type;
            memcpy(p->esco.data.bd_addr, bda, 6);

            if (!p->esco.p_esco_cback) {
                btm_esco_conn_rsp(xx, HCI_SUCCESS, bda, NULL);
            } else {
                memcpy(evt_data.bd_addr, bda, 6);
                memcpy(evt_data.dev_class, dev_class, 3);
                evt_data.link_type = link_type;
                evt_data.sco_inx = xx;
                p->state = SCO_ST_W4_CONN_RSP;
                (*p->esco.p_esco_cback)(BTM_ESCO_CONN_REQ_EVT, &evt_data);
            }
            return;
        }
    }

    if (btm_cb.sco_cb.p_conn_cb != NULL) {
        p = &btm_cb.sco_cb.sco_db[0];
        for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
            if (p->state == SCO_ST_UNUSED) {
                p->is_orig = FALSE;
                p->state = SCO_ST_LISTENING;
                p->esco.data.link_type = link_type;
                memcpy(p->esco.data.bd_addr, bda, 6);
                p->rem_bd_known = TRUE;
                break;
            }
        }

        if (xx < BTM_MAX_SCO_LINKS) {
            (*btm_cb.sco_cb.p_conn_cb)(xx);
            return;
        }
    }

    if (btm_cb.trace_level >= 2) {
        LogMsg_0(0x000D0001, "btm_sco_conn_req: No one wants this SCO connection; rejecting it");
    }

    btm_esco_conn_rsp(BTM_MAX_SCO_LINKS, HCI_ERR_HOST_REJECT_RESOURCES, bda, NULL);
}

void btm_sco_connected(UINT8 hci_status, BD_ADDR bda, UINT16 hci_handle, tBTM_ESCO_DATA *p_esco_data) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    UINT16 xx;
    UINT16 state;
    BOOLEAN spt = FALSE;
    tBTM_CHG_ESCO_PARAMS parms;

    btm_cb.sco_cb.sco_disc_reason = hci_status;

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        state = p->state;
        if ((state == SCO_ST_CONNECTING ||
             state == SCO_ST_LISTENING ||
             state == SCO_ST_W4_CONN_RSP) &&
            p->rem_bd_known &&
            (!bda || !memcmp(p->esco.data.bd_addr, bda, 6))) {
            if (hci_status != HCI_SUCCESS) {
                if (state == SCO_ST_CONNECTING) {
                    if (hci_status != HCI_ERR_LMP_RESPONSE_TIMEOUT) {
                        p->state = SCO_ST_UNUSED;
                        (*p->p_disc_cb)(xx);
                    }
                } else {
                    p->state = SCO_ST_LISTENING;
                }
                return;
            }

            if (state == SCO_ST_LISTENING) {
                spt = TRUE;
            }

            p->state = SCO_ST_CONNECTED;
            p->hci_handle = hci_handle;

            if (!btm_cb.sco_cb.esco_supported) {
                p->esco.data.link_type = BTM_LINK_TYPE_SCO;
                if (spt) {
                    parms.packet_types = p->esco.setup.packet_types;
                    parms.max_latency = p->esco.setup.max_latency;
                    parms.retrans_effort = p->esco.setup.retrans_effort;
                    BTM_ChangeEScoLinkParms(xx, &parms);
                }
            } else {
                if (p_esco_data != NULL) {
                    p->esco.data = *p_esco_data;
                }
            }

            (*p->p_conn_cb)(xx);
            return;
        }
    }
}

tBTM_STATUS BTM_RemoveSco(UINT16 sco_inx) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[sco_inx];
    UINT16 tempstate;

    if (sco_inx >= BTM_MAX_SCO_LINKS || p->state == SCO_ST_UNUSED) {
        return BTM_UNKNOWN_ADDR;
    }

    if (p->hci_handle == BTM_INVALID_HCI_HANDLE || p->state == SCO_ST_PEND_UNPARK) {
        p->hci_handle = BTM_INVALID_HCI_HANDLE;
        p->state = SCO_ST_UNUSED;
        p->esco.p_esco_cback = NULL;
        return BTM_SUCCESS;
    }

    tempstate = p->state;
    p->state = SCO_ST_DISCONNECTING;

    if (!btsnd_hcic_disconnect(p->hci_handle, HCI_ERR_PEER_USER)) {
        p->state = tempstate;
        return BTM_NO_RESOURCES;
    }

    return BTM_CMD_STARTED;
}

void btm_remove_sco_links(BD_ADDR bda) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    UINT16 xx;

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->rem_bd_known && !memcmp(p->esco.data.bd_addr, bda, 6)) {
            BTM_RemoveSco(xx);
        }
    }
}

void btm_sco_removed(UINT16 hci_handle, UINT8 reason) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    UINT16 xx;

    btm_cb.sco_cb.sco_disc_reason = reason;

    if (btm_num_sco_links_active() <= 1) {
        btm_chg_all_acl_pkt_types(FALSE);
    }

    p = &btm_cb.sco_cb.sco_db[0];
    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state != SCO_ST_UNUSED && p->state != SCO_ST_LISTENING && p->hci_handle == hci_handle) {
            p->state = SCO_ST_UNUSED;
            p->hci_handle = BTM_INVALID_HCI_HANDLE;
            p->rem_bd_known = FALSE;
            p->esco.p_esco_cback = NULL;
            (*p->p_disc_cb)(xx);
            return;
        }
    }
}

void btm_sco_acl_removed(BD_ADDR bda) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    UINT16 xx;

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state != SCO_ST_UNUSED &&
            (!bda || (!memcmp(p->esco.data.bd_addr, bda, 6) && p->rem_bd_known))) {
            p->state = SCO_ST_UNUSED;
            p->esco.p_esco_cback = NULL;
            (*p->p_disc_cb)(xx);
        }
    }
}

void btm_route_sco_data(void *p_msg) {
    GKI_freebuf(p_msg);
}

tBTM_STATUS BTM_ChangeEScoLinkParms(UINT16 sco_inx, tBTM_CHG_ESCO_PARAMS *p_parms) {
    tBTM_ESCO_PARAMS *p_setup;
    tSCO_CONN *p_sco;
    UINT16 temp_pkt_types;

    if (sco_inx >= BTM_MAX_SCO_LINKS || btm_cb.sco_cb.sco_db[sco_inx].state != SCO_ST_CONNECTED) {
        return BTM_WRONG_MODE;
    }

    p_sco = &btm_cb.sco_cb.sco_db[sco_inx];
    p_setup = &p_sco->esco.setup;

    if (p_sco->esco.data.link_type == BTM_LINK_TYPE_SCO || !btm_cb.sco_cb.esco_supported) {
        p_setup->packet_types = (UINT16)(p_parms->packet_types & (btm_cb.btm_sco_pkt_types_supported & 0x0007));

        if (btm_cb.trace_level >= 3) {
            LogMsg_2(0x000D0002,
                     "BTM_ChangeEScoLinkParms -> SCO Link for handle 0x%04x, pkt 0x%04x",
                     p_sco->hci_handle, p_setup->packet_types);
        }

        if (!btsnd_hcic_change_conn_type(p_sco->hci_handle, (UINT16)((p_setup->packet_types & 0x0007) << 5))) {
            return BTM_NO_RESOURCES;
        }
    } else {
        temp_pkt_types = (UINT16)(p_parms->packet_types & btm_cb.btm_sco_pkt_types_supported & 0x003F);
        if (btm_cb.hci_version >= HCI_PROTO_VERSION_2_0) {
            temp_pkt_types |= (UINT16)((p_parms->packet_types | btm_cb.btm_sco_pkt_types_supported) & 0x03C0);
        }

        if (btm_cb.trace_level >= 3) {
            LogMsg_1(0x000D0002, "BTM_ChangeEScoLinkParms -> eSCO Link for handle 0x%04x", p_sco->hci_handle);
        }

        if (btm_cb.trace_level >= 3) {
            LogMsg_6(0x000D0002,
                     "      txbw 0x%x, rxbw 0x%x, lat 0x%x, voice 0x%x, retrans 0x%02x, pkt 0x%04x",
                     p_setup->tx_bw, p_setup->rx_bw, p_parms->max_latency,
                     p_setup->voice_contfmt, p_parms->retrans_effort, temp_pkt_types);
        }

        if (!btsnd_hcic_setup_esco_conn(p_sco->hci_handle, p_setup->tx_bw, p_setup->rx_bw,
                                        p_parms->max_latency, p_setup->voice_contfmt,
                                        p_parms->retrans_effort, temp_pkt_types)) {
            return BTM_NO_RESOURCES;
        }
        p_parms->packet_types = temp_pkt_types;
    }

    return BTM_CMD_STARTED;
}

void btm_esco_proc_conn_chg(UINT8 status, UINT16 handle, UINT8 tx_interval, UINT8 retrans_window, UINT16 rx_pkt_len, UINT16 tx_pkt_len) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    tBTM_CHG_ESCO_EVT_DATA data;
    UINT16 xx;

    if (btm_cb.trace_level >= 4) {
        LogMsg_2(0x000D0003, "btm_esco_proc_conn_chg -> handle 0x%04x, status 0x%02x", handle, status);
    }

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (p->state == SCO_ST_CONNECTED && handle == p->hci_handle) {
            if (p->esco.p_esco_cback) {
                memcpy(data.bd_addr, p->esco.data.bd_addr, 6);
                data.hci_status = status;
                data.sco_inx = xx;
                data.rx_pkt_len = p->esco.data.rx_pkt_len = rx_pkt_len;
                data.tx_pkt_len = p->esco.data.tx_pkt_len = tx_pkt_len;
                data.tx_interval = p->esco.data.tx_interval = tx_interval;
                data.retrans_window = p->esco.data.retrans_window = retrans_window;

                (*p->esco.p_esco_cback)(BTM_ESCO_CHG_EVT, &data);
            }
            return;
        }
    }
}

BOOLEAN btm_is_sco_active(UINT16 handle) {
    UINT16 xx;
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (handle == p->hci_handle && p->state == SCO_ST_CONNECTED) {
            return TRUE;
        }
    }
    return FALSE;
}

UINT8 btm_num_sco_links_active(void) {
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];
    UINT16 xx;
    UINT8 num_scos = 0;

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        switch (p->state) {
            case SCO_ST_W4_CONN_RSP:
            case SCO_ST_CONNECTING:
            case SCO_ST_CONNECTED:
            case SCO_ST_DISCONNECTING:
            case SCO_ST_PEND_UNPARK:
                num_scos++;
                break;
        }
    }
    return num_scos;
}

BOOLEAN btm_is_sco_active_by_bdaddr(BD_ADDR remote_bda) {
    UINT8 xx;
    tSCO_CONN *p = &btm_cb.sco_cb.sco_db[0];

    for (xx = 0; xx < BTM_MAX_SCO_LINKS; xx++, p++) {
        if (!memcmp(p->esco.data.bd_addr, remote_bda, 6) && p->state == SCO_ST_CONNECTED) {
            return TRUE;
        }
    }
    return FALSE;
}
