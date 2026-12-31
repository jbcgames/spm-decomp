typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct {
    BT_HDR *p_rcv_msg[3];
    UINT16 rcv_len[3];
    UINT16 hci_evt;
    UINT8 rcv_msg_type[3];
    UINT8 prev_byte[3];
    UINT8 rcv_state[3];
    UINT8 pad0;
    UINT8 state;
    UINT8 app_id;
    UINT8 transport_id;
} tHCISU_H2_CB;

typedef struct {
    UINT8 pad0[0x7C];
    UINT16 hci_acl_data_size;
    UINT16 hci_acl_total_bufs;
} tBTU_CB;

typedef struct {
    UINT16 vid;
    UINT16 pid;
} tHCISU_H2_CFG;

typedef struct {
    UINT32 pad0;
    UINT16 vid;
    UINT16 pid;
    UINT16 app_id;
    UINT8 pad1;
    UINT8 flag;
} tUUSB_OPEN_PARAM;

extern tHCISU_H2_CB hcisu_h2_cb;
extern tBTU_CB btu_cb;

static const UINT8 hcisu_h2_hdr_len[4] = { 3, 4, 3, 2 };
static const UINT16 hcisu_h2_evt_tbl[4] = { 0x1300, 0x1100, 0x1200, 0x1000 };

extern void func_802a2310(signed char param);
extern UINT16 UUSB_Read(UINT8 ep, void *p_buf, UINT16 len);
extern void UUSB_Write(UINT8 ep, void *p_buf, UINT16 len, void *p_ctx);
extern void UUSB_Register(tUUSB_OPEN_PARAM *p_param);
extern void UUSB_Open(tUUSB_OPEN_PARAM *p_param, void (*p_cback)(UINT8, UINT8));
extern void UUSB_Close(void);
extern void UUSB_Unregister(void);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern UINT16 GKI_get_buf_size(void *p_buf);
extern void GKI_freebuf(void *memPtr);
extern void GKI_send_msg(UINT8 task_id, UINT8 mbox, void *p_msg);
extern BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *p_buf);
extern BOOLEAN l2cap_link_chk_pkt_end(void);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);

void hcisu_h2_usb_cback(UINT8 event, UINT8 param);
UINT32 hcisu_h2_receive_msg(UINT16 ep_idx, tHCISU_H2_CB *p_cb);
void hcisu_h2_send_msg_now(tHCISU_H2_CB *p_cb, BT_HDR *p_msg);
void hcisu_h2_init(UINT8 app_id, UINT8 transport_id, UINT16 hci_evt);
BOOLEAN hcisu_h2_open(tHCISU_H2_CFG *p_cfg);
void hcisu_h2_close(void);
BOOLEAN hcisu_h2_send(BT_HDR *p_msg);
UINT16 hcisu_h2_handle_event(UINT16 event);

void hcisu_h2_usb_cback(UINT8 event, UINT8 param) {
    switch (event) {
    case 0:
        break;
    case 4:
        func_802a2310((signed char)param);
        break;
    default:
        break;
    }
}

UINT32 hcisu_h2_receive_msg(UINT16 ep_idx, tHCISU_H2_CB *p_cb) {
    UINT8 byte;
    UINT16 msg_len;
    UINT16 len;
    UINT32 total_bytes = 0;
    BOOLEAN msg_received;
    UINT16 ep;

    if (p_cb->state != 2)
        return 0;

    ep = (UINT16)(ep_idx + 1);

    while (UUSB_Read((UINT8)ep, &byte, 1) != 0) {
        msg_received = 0;
        total_bytes++;

        switch (p_cb->rcv_state[ep_idx]) {
        case 0:
            if (ep == 1) {
                p_cb->p_rcv_msg[ep_idx] = (BT_HDR *)GKI_getpoolbuf(2);
                p_cb->rcv_msg_type[ep_idx] = 4;
            } else if (ep == 2) {
                p_cb->p_rcv_msg[ep_idx] = (BT_HDR *)GKI_getpoolbuf(3);
                p_cb->rcv_msg_type[ep_idx] = 2;
            } else if (ep == 3) {
                p_cb->p_rcv_msg[ep_idx] = (BT_HDR *)GKI_getpoolbuf(1);
                p_cb->rcv_msg_type[ep_idx] = 3;
            } else {
                break;
            }

            if (p_cb->p_rcv_msg[ep_idx] != 0) {
                p_cb->p_rcv_msg[ep_idx]->len = 0;
                p_cb->p_rcv_msg[ep_idx]->event = hcisu_h2_evt_tbl[p_cb->rcv_msg_type[ep_idx] - 1];
                p_cb->p_rcv_msg[ep_idx]->offset = 0;
                p_cb->rcv_state[ep_idx] = 1;
            } else {
                LogMsg_0(0x00070000, "HCIS: Unable to allocate buffer for incoming HCI message.");
                p_cb->rcv_state[ep_idx] = 2;
            }

            p_cb->rcv_len[ep_idx] = hcisu_h2_hdr_len[p_cb->rcv_msg_type[ep_idx] - 1];

            /* fall through */
        case 1:
            ((UINT8 *)(p_cb->p_rcv_msg[ep_idx] + 1))[p_cb->p_rcv_msg[ep_idx]->len++] = byte;
            p_cb->rcv_len[ep_idx]--;

            if (p_cb->rcv_len[ep_idx] == 0) {
                msg_len = byte;
                if (p_cb->rcv_msg_type[ep_idx] == 2) {
                    msg_len = (UINT16)((msg_len << 8) + p_cb->prev_byte[ep_idx]);
                    p_cb->p_rcv_msg[ep_idx] = l2cap_link_chk_pkt_start(p_cb->p_rcv_msg[ep_idx]);
                    if (p_cb->p_rcv_msg[ep_idx] == 0) {
                        p_cb->rcv_len[ep_idx] = msg_len;
                        if (msg_len == 0)
                            p_cb->rcv_state[ep_idx] = 0;
                        else
                            p_cb->rcv_state[ep_idx] = 4;
                        break;
                    }
                }

                p_cb->rcv_len[ep_idx] = msg_len;

                if ((UINT32)(msg_len + hcisu_h2_hdr_len[p_cb->rcv_msg_type[ep_idx] - 1] + 8) >
                    GKI_get_buf_size(p_cb->p_rcv_msg[ep_idx])) {
                    GKI_freebuf(p_cb->p_rcv_msg[ep_idx]);
                    p_cb->p_rcv_msg[ep_idx] = 0;
                    p_cb->rcv_state[ep_idx] = 4;
                    LogMsg_0(0x00070000, "HCIS: Invalid length for incoming HCI message.");
                    break;
                }

                if (msg_len != 0) {
                    p_cb->rcv_state[ep_idx] = 3;
                } else {
                    p_cb->rcv_state[ep_idx] = 0;
                    msg_received = 1;
                }
            } else {
                p_cb->prev_byte[ep_idx] = byte;
            }
            break;

        case 2:
            p_cb->rcv_len[ep_idx]--;
            if (p_cb->rcv_len[ep_idx] == 0) {
                msg_len = byte;
                if (p_cb->rcv_msg_type[ep_idx] == 2) {
                    msg_len = (UINT16)((msg_len << 8) + p_cb->prev_byte[ep_idx]);
                }
                p_cb->rcv_len[ep_idx] = msg_len;
                p_cb->rcv_state[ep_idx] = 4;
            } else {
                p_cb->prev_byte[ep_idx] = byte;
            }
            break;

        case 3:
            ((UINT8 *)(p_cb->p_rcv_msg[ep_idx] + 1))[p_cb->p_rcv_msg[ep_idx]->len++] = byte;
            p_cb->rcv_len[ep_idx]--;

            len = UUSB_Read((UINT8)(ep_idx + 1),
                            ((UINT8 *)(p_cb->p_rcv_msg[ep_idx] + 1)) + p_cb->p_rcv_msg[ep_idx]->len,
                            p_cb->rcv_len[ep_idx]);

            total_bytes += len;
            p_cb->p_rcv_msg[ep_idx]->len += len;
            p_cb->rcv_len[ep_idx] -= len;

            if (p_cb->rcv_len[ep_idx] == 0) {
                if (p_cb->rcv_msg_type[ep_idx] == 2) {
                    if (!l2cap_link_chk_pkt_end()) {
                        p_cb->rcv_state[ep_idx] = 0;
                        break;
                    }
                }
                p_cb->rcv_state[ep_idx] = 0;
                msg_received = 1;
            }
            break;

        case 4:
            p_cb->rcv_len[ep_idx]--;
            if (p_cb->rcv_len[ep_idx] == 0) {
                p_cb->rcv_state[ep_idx] = 0;
            }
            break;
        }

        if (msg_received) {
            GKI_send_msg(hcisu_h2_cb.app_id, 0, p_cb->p_rcv_msg[ep_idx]);
            p_cb->p_rcv_msg[ep_idx] = 0;
        }
    }

    return total_bytes;
}

void hcisu_h2_send_msg_now(tHCISU_H2_CB *p_cb, BT_HDR *p_msg) {
    UINT16 event = p_msg->event;
    UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT8 ep;
    UINT16 handle;
    (void)p_cb;

    if (event == 0x2100) {
        ep = 2;
    } else if (event == 0x2200) {
        ep = 3;
    } else if (event == 0x2000) {
        ep = 0;
    }

    if (event == 0x2100 && p_msg->len > btu_cb.hci_acl_total_bufs) {
        handle = (UINT16)(((p[0] + (p[1] << 8)) & 0xCFFF) | 0x1000);
        p += 2;

        while (p_msg->len > btu_cb.hci_acl_total_bufs) {
            UUSB_Write(ep, p, btu_cb.hci_acl_total_bufs, p_msg);

            p_msg->offset += btu_cb.hci_acl_data_size;
            p_msg->len -= btu_cb.hci_acl_data_size;
            p = (UINT8 *)(p_msg + 1) + p_msg->offset;

            *p++ = (UINT8)handle;
            *p++ = (UINT8)(handle >> 8);

            if (p_msg->len > btu_cb.hci_acl_total_bufs) {
                *p++ = (UINT8)btu_cb.hci_acl_data_size;
                *p++ = (UINT8)(btu_cb.hci_acl_data_size >> 8);
            } else {
                *p++ = (UINT8)(p_msg->len - 4);
                *p++ = (UINT8)((p_msg->len - 4) >> 8);
            }

            if (p_msg->layer_specific) {
                p_msg->layer_specific--;
                if (p_msg->layer_specific == 0) {
                    p_msg->event = 0x1900;
                    GKI_send_msg(hcisu_h2_cb.app_id, 0, p_msg);
                    return;
                }
            }
        }
    }

    UUSB_Write(ep, p, p_msg->len, p_msg);
    GKI_freebuf(p_msg);
}

void hcisu_h2_init(UINT8 app_id, UINT8 transport_id, UINT16 hci_evt) {
    hcisu_h2_cb.state = 0;
    hcisu_h2_cb.rcv_state[0] = 0;
    hcisu_h2_cb.rcv_state[1] = 0;
    hcisu_h2_cb.rcv_state[2] = 0;
    hcisu_h2_cb.app_id = app_id;
    hcisu_h2_cb.transport_id = transport_id;
    hcisu_h2_cb.hci_evt = hci_evt;
}

BOOLEAN hcisu_h2_open(tHCISU_H2_CFG *p_cfg) {
    tUUSB_OPEN_PARAM param;

    param.flag = 0;
    param.vid = p_cfg->vid;
    param.pid = p_cfg->pid;
    param.app_id = hcisu_h2_cb.app_id;
    hcisu_h2_cb.state = 2;

    UUSB_Register(&param);
    UUSB_Open(&param, hcisu_h2_usb_cback);

    return 1;
}

void hcisu_h2_close(void) {
    hcisu_h2_cb.state = 0;
    UUSB_Close();
    UUSB_Unregister();
}

BOOLEAN hcisu_h2_send(BT_HDR *p_msg) {
    hcisu_h2_send_msg_now(&hcisu_h2_cb, p_msg);
    return 1;
}

UINT16 hcisu_h2_handle_event(UINT16 event) {
    hcisu_h2_receive_msg((UINT16)(event - 8 - hcisu_h2_cb.hci_evt), &hcisu_h2_cb);
    return 0;
}
