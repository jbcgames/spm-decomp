typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define BD_ADDR_LEN 6
typedef UINT8 BD_ADDR[BD_ADDR_LEN];
#define DEV_CLASS_LEN 3
typedef UINT8 DEV_CLASS[DEV_CLASS_LEN];
#define LINK_KEY_LEN 16
typedef UINT8 LINK_KEY[LINK_KEY_LEN];

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *s, int c, unsigned long n);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    UINT32 param;
    UINT32 ticks;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad[5];
} TIMER_LIST_ENT;

typedef struct {
    void *p_first;
    void *p_last;
    UINT16 count;
    UINT16 pad;
} BUFFER_Q;

typedef struct {
    UINT8 pad[0x4C];
    TIMER_LIST_ENT cmd_cmpl_timer;
    BUFFER_Q cmd_xmit_q;
    BUFFER_Q cmd_cmpl_q;
    UINT16 pad2;
    UINT16 hci_cmd_pool_id;
    UINT16 controller_cmd_window;
    UINT16 pad3;
} tBTU_CB;

typedef struct {
    UINT8 pad[0x64E];
    UINT8 devcb_state;
} tBTM_CB;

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
    UINT8 qos_flags;
    UINT8 service_type;
    UINT8 pad[2];
    UINT32 token_rate;
    UINT32 token_bucket_size;
    UINT32 peak_bandwidth;
    UINT32 latency;
    UINT32 delay_variation;
} FLOW_SPEC;

extern tBTU_CB btu_cb;
extern tBTM_CB btm_cb;

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void GKI_freebuf(void *p_buf);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void GKI_enqueue_head(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern BOOLEAN GKI_queue_is_empty(BUFFER_Q *p_q);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void bte_hcisu_send(void *p_msg, UINT16 event);

extern void btm_process_inq_complete(UINT8 status);
extern void btm_process_inq_results(UINT8 *p, UINT8 with_rssi);
extern BOOLEAN l2c_link_hci_disc_comp(UINT16 handle, UINT8 reason);
extern void btm_sco_removed(UINT16 hci_handle, UINT8 reason);
extern void btm_sec_disconnected(UINT16 handle, UINT8 reason);
extern void btm_sec_auth_complete(UINT16 handle, UINT8 status);
extern void btm_process_remote_name(BD_ADDR bda, UINT8 *name, UINT16 evt_len, UINT8 hci_status);
extern void btm_sec_rmt_name_request_complete(UINT8 *p_bd_addr, UINT8 *p_bd_name, UINT8 status);
extern void btm_acl_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable);
extern void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable);
extern void btm_sec_mkey_comp_event(UINT16 handle, UINT8 status, UINT8 key_flg);
extern void btm_read_remote_features_complete(UINT8 *p);
extern void btm_read_remote_version_complete(UINT8 *p);
extern BOOLEAN BTM_IsDeviceUp(void);
extern void BTM_DeviceReset(void *p_cb);
extern void l2c_link_role_changed(BD_ADDR bd_addr, UINT8 new_role);
extern void btm_acl_role_changed(UINT8 hci_status, BD_ADDR bd_addr, UINT8 new_role);
extern void l2c_link_process_num_completed_pkts(UINT8 *p);
extern void btm_sco_chk_pend_unpark(UINT8 hci_status, UINT16 hci_handle, UINT8 mode);
extern void btm_pm_proc_mode_change(UINT8 hci_status, UINT16 hci_handle, UINT8 mode, UINT16 interval);
extern void hidd_pm_proc_mode_change(UINT8 hci_status, UINT8 mode, UINT16 interval);
extern void btm_return_link_keys_evt(void *result);
extern void l2c_pin_code_request(BD_ADDR bd_addr);
extern void btm_sec_pin_code_request(UINT8 *p_bda);
extern void btm_sec_link_key_request(UINT8 *p_bda);
extern void btm_process_clk_off_comp_evt(UINT16 hci_handle, UINT16 clock_offset);
extern void btm_sec_update_clock_offset(UINT16 handle, UINT16 clock_offset);
extern void l2c_link_hci_qos_violation(UINT16 handle);
extern void btm_esco_proc_conn_chg(UINT8 status, UINT16 handle, UINT8 tx_interval, UINT8 retrans_window, UINT16 rx_pkt_len, UINT16 tx_pkt_len);
extern void btm_vendor_specific_evt(UINT8 *p, UINT8 evt_len);
extern void btm_sec_connected(UINT8 *bda, UINT16 handle, UINT8 status, UINT8 enc_mode);
extern void l2c_link_hci_conn_comp(UINT8 status, UINT16 handle, BD_ADDR p_bda);
extern void btm_sco_connected(UINT8 hci_status, BD_ADDR bda, UINT16 hci_handle, tBTM_ESCO_DATA *p_esco_data);
extern void btm_sec_conn_req(UINT8 *bda, UINT8 *dc);
extern void btm_sco_conn_req(BD_ADDR bda, DEV_CLASS dev_class, UINT8 link_type);
extern void btm_qos_setup_complete(UINT8 status, UINT16 handle, FLOW_SPEC *p_flow);
extern void btm_reset_complete(void);
extern void btm_event_filter_complete(UINT8 *p);
extern void btm_read_stored_link_key_complete(UINT8 *p);
extern void btm_write_stored_link_key_complete(UINT8 *p);
extern void btm_delete_stored_link_key_complete(UINT8 *p);
extern void btm_read_local_version_complete(UINT8 *p, UINT16 evt_len);
extern void btm_read_link_policy_complete(UINT8 *p);
extern void btm_read_hci_buf_size_complete(UINT8 *p, UINT16 evt_len);
extern void btm_read_local_features_complete(UINT8 *p, UINT16 evt_len);
extern void btm_read_local_name_complete(UINT8 *p, UINT16 evt_len);
extern void btm_read_local_addr_complete(UINT8 *p, UINT16 evt_len);
extern void btm_read_link_quality_complete(UINT8 *p);
extern void btm_read_rssi_complete(UINT8 *p);
extern void btm_vsc_complete(UINT8 *p, UINT16 opcode, UINT16 evt_len);
extern void btm_pm_proc_cmd_status(UINT8 status);
extern void l2c_link_role_change_failed(void);
extern BOOLEAN btm_is_sco_active(UINT16 handle);
extern void btm_report_device_status(UINT8 status);
extern void btm_sec_link_key_notification(UINT8 *p_bda, UINT8 *p_link_key, UINT8 key_type);

#define STREAM_TO_UINT8(u8, p)   do { (u8) = (UINT8)(*(p)); (p) += 1; } while (0)
#define STREAM_TO_UINT16(u16, p) do { (u16) = (UINT16)(((UINT16)(*(p))) + (((UINT16)(*((p) + 1))) << 8)); (p) += 2; } while (0)
#define STREAM_TO_UINT32(u32, p) do { (u32) = (((UINT32)(*(p))) + ((((UINT32)(*((p) + 1)))) << 8) + ((((UINT32)(*((p) + 2)))) << 16) + ((((UINT32)(*((p) + 3)))) << 24)); (p) += 4; } while (0)
#define STREAM_TO_BDADDR(a, p)   do { register int ijk; register UINT8 *pbda = (UINT8 *)(a) + BD_ADDR_LEN - 1; for (ijk = 0; ijk < BD_ADDR_LEN; ijk++) *pbda-- = *(p)++; } while (0)
#define STREAM_TO_DEVCLASS(a, p) do { register int ijk; register UINT8 *pdc = (UINT8 *)(a) + DEV_CLASS_LEN - 1; for (ijk = 0; ijk < DEV_CLASS_LEN; ijk++) *pdc-- = *(p)++; } while (0)
#define STREAM_TO_ARRAY16(a, p)  do { register int ijk; register UINT8 *_pa = (UINT8 *)(a) + 15; for (ijk = 0; ijk < 16; ijk++) *_pa-- = *(p)++; } while (0)

void btu_hcif_process_event(BT_HDR *p_msg);
void btu_hcif_send_cmd(BT_HDR *p_buf);
void btu_hcif_connection_comp_evt(UINT8 *p);
void btu_hcif_connection_request_evt(UINT8 *p);
void btu_hcif_qos_setup_comp_evt(UINT8 *p);
void btu_hcif_esco_connection_comp_evt(UINT8 *p);
void btu_hcif_hdl_command_complete(UINT16 opcode, UINT8 *p, UINT16 evt_len);
void btu_hcif_command_complete_evt(UINT8 *p, UINT16 evt_len);
void btu_hcif_hdl_command_status(UINT16 opcode, UINT8 status, UINT8 *p_cmd);
void btu_hcif_command_status_evt(UINT8 *p);
void btu_hcif_cmd_timeout(void);
void btu_hcif_link_key_notification_evt(UINT8 *p);

static void btu_hcif_disconnection_comp_evt(UINT8 *p) {
    UINT16 handle;
    UINT8 reason;

    ++p;
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(reason, p);

    handle = (UINT16)(handle & 0x0FFF);

    if (!l2c_link_hci_disc_comp(handle, reason)) {
        btm_sco_removed(handle, reason);
    }

    btm_sec_disconnected(handle, reason);
}

static void btu_hcif_authentication_comp_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);

    btm_sec_auth_complete(handle, status);
}

static void btu_hcif_rmt_name_request_comp_evt(UINT8 *p, UINT16 evt_len) {
    UINT8 status;
    BD_ADDR bd_addr;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_BDADDR(bd_addr, p);

    evt_len -= (1 + BD_ADDR_LEN);

    btm_process_remote_name(bd_addr, p, evt_len, status);
    btm_sec_rmt_name_request_complete(bd_addr, p, status);
}

static void btu_hcif_encryption_change_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    UINT8 encr_enable;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(encr_enable, p);

    btm_acl_encrypt_change(handle, status, encr_enable);
    btm_sec_encrypt_change(handle, status, encr_enable);
}

static void btu_hcif_master_link_key_comp_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    UINT8 key_flg;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(key_flg, p);

    btm_sec_mkey_comp_event(handle, status, key_flg);
}

static void btu_hcif_hardware_error_evt(UINT8 *p) {
    (void)p;
    LogMsg_0(0x00070000, "Ctlr H/w error event");
    if (BTM_IsDeviceUp()) {
        BTM_DeviceReset(NULL);
    }
}

static void btu_hcif_role_change_evt(UINT8 *p) {
    UINT8 status;
    BD_ADDR bda;
    UINT8 role;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_BDADDR(bda, p);
    STREAM_TO_UINT8(role, p);

    if (status == 0) {
        l2c_link_role_changed(bda, role);
    }

    btm_acl_role_changed(status, bda, role);
}

static void btu_hcif_mode_change_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    UINT8 current_mode;
    UINT16 interval;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(current_mode, p);
    STREAM_TO_UINT16(interval, p);

    btm_sco_chk_pend_unpark(status, handle, current_mode);
    btm_pm_proc_mode_change(status, handle, current_mode, interval);
    hidd_pm_proc_mode_change(status, current_mode, interval);
}

static void btu_hcif_return_link_keys_evt(UINT8 *p) {
    UINT8 num_keys;
    UINT8 *p_ev;

    STREAM_TO_UINT8(num_keys, p);
    if (num_keys == 0) {
        return;
    }

    p_ev = p - 2;
    *p_ev = 1;
    btm_return_link_keys_evt(p_ev);
}

static void btu_hcif_pin_code_request_evt(UINT8 *p) {
    BD_ADDR bda;

    STREAM_TO_BDADDR(bda, p);
    l2c_pin_code_request(bda);
    btm_sec_pin_code_request(bda);
}

static void btu_hcif_link_key_request_evt(UINT8 *p) {
    BD_ADDR bda;

    STREAM_TO_BDADDR(bda, p);
    btm_sec_link_key_request(bda);
}

static void btu_hcif_read_clock_off_comp_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    UINT16 clock_offset;

    STREAM_TO_UINT8(status, p);
    if (status != 0) {
        return;
    }

    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT16(clock_offset, p);

    handle = (UINT16)(handle & 0x0FFF);

    btm_process_clk_off_comp_evt(handle, clock_offset);
    btm_sec_update_clock_offset(handle, clock_offset);
}

static void btu_hcif_qos_violation_evt(UINT8 *p) {
    UINT16 handle;

    STREAM_TO_UINT16(handle, p);
    handle = (UINT16)(handle & 0x0FFF);

    l2c_link_hci_qos_violation(handle);
}

static void btu_hcif_esco_connection_chg_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    UINT8 tx_interval;
    UINT8 retrans_window;
    UINT16 rx_pkt_len;
    UINT16 tx_pkt_len;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(tx_interval, p);
    STREAM_TO_UINT8(retrans_window, p);
    STREAM_TO_UINT16(rx_pkt_len, p);
    STREAM_TO_UINT16(tx_pkt_len, p);

    btm_esco_proc_conn_chg(status, handle, tx_interval, retrans_window, rx_pkt_len, tx_pkt_len);
}

void btu_hcif_process_event(BT_HDR *p_msg) {
    UINT8 *p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT8 hci_evt_code;
    UINT8 hci_evt_len;

    STREAM_TO_UINT8(hci_evt_code, p);
    STREAM_TO_UINT8(hci_evt_len, p);

    if (btm_cb.devcb_state == 0 && hci_evt_code != 0x0E && hci_evt_code != 0x0F) {
        return;
    }

    switch (hci_evt_code) {
    case 0x01:
        btm_process_inq_complete(*p);
        break;
    case 0x02:
        btm_process_inq_results(p, 0);
        break;
    case 0x22:
        btm_process_inq_results(p, 1);
        break;
    case 0x03:
        btu_hcif_connection_comp_evt(p);
        break;
    case 0x04:
        btu_hcif_connection_request_evt(p);
        break;
    case 0x05:
        btu_hcif_disconnection_comp_evt(p);
        break;
    case 0x06:
        btu_hcif_authentication_comp_evt(p);
        break;
    case 0x07:
        btu_hcif_rmt_name_request_comp_evt(p, hci_evt_len);
        break;
    case 0x08:
        btu_hcif_encryption_change_evt(p);
        break;
    case 0x0A:
        btu_hcif_master_link_key_comp_evt(p);
        break;
    case 0x0B:
        btm_read_remote_features_complete(p);
        break;
    case 0x0C:
        btm_read_remote_version_complete(p);
        break;
    case 0x0D:
        btu_hcif_qos_setup_comp_evt(p);
        break;
    case 0x0E:
        btu_hcif_command_complete_evt(p, hci_evt_len);
        break;
    case 0x0F:
        btu_hcif_command_status_evt(p);
        break;
    case 0x10:
        btu_hcif_hardware_error_evt(p);
        break;
    case 0x12:
        btu_hcif_role_change_evt(p);
        break;
    case 0x13:
        l2c_link_process_num_completed_pkts(p);
        break;
    case 0x14:
        btu_hcif_mode_change_evt(p);
        break;
    case 0x15:
        btu_hcif_return_link_keys_evt(p);
        break;
    case 0x16:
        btu_hcif_pin_code_request_evt(p);
        break;
    case 0x17:
        btu_hcif_link_key_request_evt(p);
        break;
    case 0x18:
        btu_hcif_link_key_notification_evt(p);
        break;
    case 0x1C:
        btu_hcif_read_clock_off_comp_evt(p);
        break;
    case 0x1E:
        btu_hcif_qos_violation_evt(p);
        break;
    case 0x21:
        break;
    case 0x2C:
        btu_hcif_esco_connection_comp_evt(p);
        break;
    case 0x2D:
        btu_hcif_esco_connection_chg_evt(p);
        break;
    case 0xEF:
    case 0xFF:
        btm_vendor_specific_evt(p, hci_evt_len);
        break;
    default:
        break;
    }
}

void btu_hcif_send_cmd(BT_HDR *p_buf) {
    if (p_buf && btu_cb.cmd_xmit_q.count) {
        GKI_enqueue(&btu_cb.cmd_xmit_q, p_buf);
        p_buf = NULL;
    }

    if (btu_cb.controller_cmd_window == 0 && btm_cb.devcb_state == 0) {
        btu_cb.controller_cmd_window = (UINT16)(btu_cb.cmd_xmit_q.count + 1);
    }

    while (btu_cb.controller_cmd_window != 0) {
        if (!p_buf) {
            p_buf = (BT_HDR *)GKI_dequeue(&btu_cb.cmd_xmit_q);
        }

        if (p_buf) {
            UINT8 *pp = (UINT8 *)(p_buf + 1) + p_buf->offset;
            UINT16 opcode;

            STREAM_TO_UINT16(opcode, pp);

            if (opcode != 0x0C03 && opcode != 0x0C35) {
                BT_HDR *p_cmd = (BT_HDR *)GKI_getpoolbuf(2);
                if (p_cmd) {
                    memcpy(p_cmd, p_buf, sizeof(BT_HDR));
                    memcpy((UINT8 *)(p_cmd + 1) + p_cmd->offset,
                           (UINT8 *)(p_buf + 1) + p_buf->offset,
                           p_buf->len);
                    GKI_enqueue(&btu_cb.cmd_cmpl_q, p_cmd);
                    btu_start_timer(&btu_cb.cmd_cmpl_timer, 60, 8);
                }
            }

            btu_cb.controller_cmd_window--;
            bte_hcisu_send(p_buf, 0x2000);
            p_buf = NULL;
        } else {
            break;
        }
    }

    if (p_buf) {
        GKI_enqueue(&btu_cb.cmd_xmit_q, p_buf);
    }
}

void btu_hcif_connection_comp_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    BD_ADDR bda;
    UINT8 link_type;
    UINT8 enc_mode;
    tBTM_ESCO_DATA esco_data;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_BDADDR(bda, p);
    STREAM_TO_UINT8(link_type, p);
    STREAM_TO_UINT8(enc_mode, p);

    handle = (UINT16)(handle & 0x0FFF);

    if (link_type == 1) {
        btm_sec_connected(bda, handle, status, enc_mode);
        l2c_link_hci_conn_comp(status, handle, bda);
    } else {
        memset(&esco_data, 0, sizeof(tBTM_ESCO_DATA));
        memcpy(esco_data.bd_addr, bda, BD_ADDR_LEN);
        btm_sco_connected(status, bda, handle, &esco_data);
    }
}

void btu_hcif_connection_request_evt(UINT8 *p) {
    BD_ADDR bda;
    DEV_CLASS dc;
    UINT8 link_type;

    STREAM_TO_BDADDR(bda, p);
    STREAM_TO_DEVCLASS(dc, p);
    STREAM_TO_UINT8(link_type, p);

    if (link_type == 1) {
        btm_sec_conn_req(bda, dc);
    } else {
        btm_sco_conn_req(bda, dc, link_type);
    }
}

void btu_hcif_qos_setup_comp_evt(UINT8 *p) {
    UINT8 status;
    UINT16 handle;
    FLOW_SPEC flow;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_UINT8(flow.qos_flags, p);
    STREAM_TO_UINT8(flow.service_type, p);
    STREAM_TO_UINT32(flow.token_rate, p);
    STREAM_TO_UINT32(flow.peak_bandwidth, p);
    STREAM_TO_UINT32(flow.latency, p);
    STREAM_TO_UINT32(flow.delay_variation, p);

    btm_qos_setup_complete(status, handle, &flow);
}

void btu_hcif_esco_connection_comp_evt(UINT8 *p) {
    tBTM_ESCO_DATA data;
    UINT16 handle;
    BD_ADDR bda;
    UINT8 status;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT16(handle, p);
    STREAM_TO_BDADDR(bda, p);
    STREAM_TO_UINT8(data.link_type, p);
    STREAM_TO_UINT8(data.tx_interval, p);
    STREAM_TO_UINT8(data.retrans_window, p);
    STREAM_TO_UINT16(data.rx_pkt_len, p);
    STREAM_TO_UINT16(data.tx_pkt_len, p);
    STREAM_TO_UINT8(data.air_mode, p);

    memcpy(data.bd_addr, bda, BD_ADDR_LEN);
    btm_sco_connected(status, bda, handle, &data);
}

void btu_hcif_hdl_command_complete(UINT16 opcode, UINT8 *p, UINT16 evt_len) {
    switch (opcode) {
    case 0x0C03:
        btm_reset_complete();
        break;
    case 0x0402:
        btm_process_inq_complete(0);
        break;
    case 0x0C05:
        btm_event_filter_complete(p);
        break;
    case 0x0C0D:
        btm_read_stored_link_key_complete(p);
        break;
    case 0x0C11:
        btm_write_stored_link_key_complete(p);
        break;
    case 0x0C12:
        btm_delete_stored_link_key_complete(p);
        break;
    case 0x1001:
        btm_read_local_version_complete(p, evt_len);
        break;
    case 0x080C:
        btm_read_link_policy_complete(p);
        break;
    case 0x1005:
        btm_read_hci_buf_size_complete(p, evt_len);
        break;
    case 0x1003:
        btm_read_local_features_complete(p, evt_len);
        break;
    case 0x0C14:
        btm_read_local_name_complete(p, evt_len);
        break;
    case 0x1009:
        btm_read_local_addr_complete(p, evt_len);
        break;
    case 0x1403:
        btm_read_link_quality_complete(p);
        break;
    case 0x1405:
        btm_read_rssi_complete(p);
        break;
    default:
        if ((opcode & 0xFC00) == 0xFC00) {
            btm_vsc_complete(p, opcode, evt_len);
        }
        break;
    }
}

void btu_hcif_command_complete_evt(UINT8 *p, UINT16 evt_len) {
    UINT16 cc_opcode;
    BT_HDR *p_cmd;

    STREAM_TO_UINT8(btu_cb.controller_cmd_window, p);
    STREAM_TO_UINT16(cc_opcode, p);
    evt_len -= 3;

    if (cc_opcode != 0x0C03 && cc_opcode != 0x0C35 && cc_opcode != 0) {
        if ((p_cmd = (BT_HDR *)GKI_dequeue(&btu_cb.cmd_cmpl_q)) != NULL) {
            UINT8 *pp = (UINT8 *)(p_cmd + 1);
            UINT16 cmd_opcode;

            STREAM_TO_UINT16(cmd_opcode, pp);
            if (cc_opcode == 0xFC4C && cmd_opcode != cc_opcode) {
                GKI_enqueue_head(&btu_cb.cmd_cmpl_q, p_cmd);
                return;
            }
            GKI_freebuf(p_cmd);
        }

        if (!GKI_queue_is_empty(&btu_cb.cmd_cmpl_q)) {
            btu_start_timer(&btu_cb.cmd_cmpl_timer, 60, 8);
        } else {
            btu_stop_timer(&btu_cb.cmd_cmpl_timer);
        }
    }

    btu_hcif_hdl_command_complete(cc_opcode, p, evt_len);
    btu_hcif_send_cmd(NULL);
}

void btu_hcif_hdl_command_status(UINT16 opcode, UINT8 status, UINT8 *p_cmd) {
    BD_ADDR bd_addr;
    UINT16 handle;
    tBTM_ESCO_DATA esco_data;

    switch (opcode) {
    case 0x0801:
    case 0x0803:
    case 0x0804:
    case 0x0805:
    case 0x0806:
        btm_pm_proc_cmd_status(status);
        break;
    default:
        if (status != 0) {
            switch (opcode) {
            case 0x0401:
                btm_process_inq_complete(status);
                break;
            case 0x0419:
                btm_process_remote_name(NULL, NULL, 0, status);
                btm_sec_rmt_name_request_complete(NULL, NULL, status);
                break;
            case 0x000D:
                btm_qos_setup_complete(status, 0, NULL);
                break;
            case 0x080B:
                btm_acl_role_changed(status, NULL, 0xFF);
                l2c_link_role_change_failed();
                break;
            case 0x0405:
                if (p_cmd != NULL) {
                    p_cmd++;
                    STREAM_TO_BDADDR(bd_addr, p_cmd);
                    btm_sec_connected(bd_addr, 0xFFFF, status, 0);
                    l2c_link_hci_conn_comp(status, 0xFFFF, bd_addr);
                }
                break;
            case 0x0428:
                if (p_cmd != NULL) {
                    p_cmd++;
                    STREAM_TO_UINT16(handle, p_cmd);
                    if (btm_is_sco_active(handle)) {
                        btm_esco_proc_conn_chg(status, handle, 0, 0, 0, 0);
                    } else {
                        btm_sco_connected(status, NULL, handle, &esco_data);
                    }
                }
                break;
            default:
                if ((opcode & 0xFC00) == 0xFC00) {
                    btm_vsc_complete(p_cmd, opcode, 1);
                }
                break;
            }
        }
        break;
    }
}

void btu_hcif_command_status_evt(UINT8 *p) {
    UINT8 status;
    UINT16 opcode;
    BT_HDR *p_cmd = NULL;
    UINT8 *p_cmd_params = NULL;
    UINT16 cmd_opcode;

    STREAM_TO_UINT8(status, p);
    STREAM_TO_UINT8(btu_cb.controller_cmd_window, p);
    STREAM_TO_UINT16(opcode, p);

    if (opcode != 0x0C03 && opcode != 0x0C35 && opcode != 0) {
        if ((p_cmd = (BT_HDR *)GKI_dequeue(&btu_cb.cmd_cmpl_q)) != NULL) {
            p_cmd_params = (UINT8 *)(p_cmd + 1) + p_cmd->offset;
            STREAM_TO_UINT16(cmd_opcode, p_cmd_params);
            if (cmd_opcode != opcode) {
                p_cmd_params = NULL;
                LogMsg_2(0x00070001, "Event mismatch opcode=%X cmd opcode=%X", opcode, cmd_opcode);
            }
        }

        if (!GKI_queue_is_empty(&btu_cb.cmd_cmpl_q)) {
            btu_start_timer(&btu_cb.cmd_cmpl_timer, 60, 8);
        } else {
            btu_stop_timer(&btu_cb.cmd_cmpl_timer);
        }
    }

    btu_hcif_hdl_command_status(opcode, status, p_cmd_params);

    if (p_cmd) {
        GKI_freebuf(p_cmd);
    }

    btu_hcif_send_cmd(NULL);
}

void btu_hcif_cmd_timeout(void) {
    BT_HDR *p_cmd;
    UINT8 *p;
    UINT16 opcode;
    UINT8 status;

    btu_cb.controller_cmd_window = 1;

    if ((p_cmd = (BT_HDR *)GKI_dequeue(&btu_cb.cmd_cmpl_q)) == NULL) {
        LogMsg_0(0x00070001, "Cmd timeout; no cmd in queue");
        return;
    }

    if (!GKI_queue_is_empty(&btu_cb.cmd_cmpl_q)) {
        btu_start_timer(&btu_cb.cmd_cmpl_timer, 60, 8);
    }

    p = (UINT8 *)(p_cmd + 1) + p_cmd->offset;
    STREAM_TO_UINT16(opcode, p);

    LogMsg_1(0x00070001, "BTU HCI command timeout - cmd opcode = 0x%02x", opcode);

    switch (opcode) {
    case 0x0801:
    case 0x0803:
    case 0x0804:
    case 0x0805:
    case 0x0806:
    case 0x0401:
    case 0x0419:
    case 0x000D:
    case 0x0405:
        btu_hcif_hdl_command_status(opcode, 0x1F, p);
        break;
    default:
        status = 0x1F;
        btu_hcif_hdl_command_complete(opcode, &status, 1);
        break;
    }

    GKI_freebuf(p_cmd);
    btm_report_device_status(2);
    btu_hcif_send_cmd(NULL);
}

void btu_hcif_link_key_notification_evt(UINT8 *p) {
    BD_ADDR bda;
    LINK_KEY key;
    UINT8 key_type;

    STREAM_TO_BDADDR(bda, p);
    STREAM_TO_ARRAY16(key, p);
    STREAM_TO_UINT8(key_type, p);

    btm_sec_link_key_notification(bda, key, key_type);
}
