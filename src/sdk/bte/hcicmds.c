typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 LAP[3];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 LINK_KEY[16];
typedef UINT8 PIN_CODE[16];

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void btu_hcif_send_cmd(BT_HDR *p_msg);
extern unsigned long strlen(const char *s);

#define HCI_CMD_POOL_ID 2
#define HCIC_PREAMBLE_SIZE 3
#define BD_ADDR_LEN 6
#define LAP_LEN 3
#define DEV_CLASS_LEN 3
#define LINK_KEY_LEN 16
#define PIN_CODE_LEN 16

#define UINT8_TO_STREAM(p, u8)   { *(p)++ = (UINT8)(u8); }
#define UINT16_TO_STREAM(p, u16) { *(p)++ = (UINT8)(u16); *(p)++ = (UINT8)((u16) >> 8); }
#define UINT32_TO_STREAM(p, u32) { *(p)++ = (UINT8)(u32); *(p)++ = (UINT8)((u32) >> 8); *(p)++ = (UINT8)((u32) >> 16); *(p)++ = (UINT8)((u32) >> 24); }
#define LAP_TO_STREAM(p, a)      { int ijk; for (ijk = 0; ijk < LAP_LEN; ijk++) *(p)++ = (UINT8)(a)[LAP_LEN - 1 - ijk]; }
#define BDADDR_TO_STREAM(p, a)   { int ijk; for (ijk = 0; ijk < BD_ADDR_LEN; ijk++) *(p)++ = (UINT8)(a)[BD_ADDR_LEN - 1 - ijk]; }
#define DEVCLASS_TO_STREAM(p, a) { int ijk; for (ijk = 0; ijk < DEV_CLASS_LEN; ijk++) *(p)++ = (UINT8)(a)[DEV_CLASS_LEN - 1 - ijk]; }
#define ARRAY16_TO_STREAM(p, a)  { int ijk; for (ijk = 0; ijk < 16; ijk++) *(p)++ = (UINT8)(a)[16 - 1 - ijk]; }
#define ARRAY_TO_STREAM(p, a, len) { int ijk; for (ijk = 0; ijk < (len); ijk++) *(p)++ = (UINT8)(a)[ijk]; }

BOOLEAN btsnd_hcic_inquiry(const LAP inq_lap, UINT8 duration, UINT8 response_cnt);
BOOLEAN btsnd_hcic_inq_cancel(void);
BOOLEAN btsnd_hcic_per_inq_mode(UINT16 max_period, UINT16 min_period, const LAP inq_lap, UINT8 duration, UINT8 response_cnt);
BOOLEAN btsnd_hcic_create_conn(BD_ADDR dest, UINT16 packet_types, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset, UINT8 allow_switch);
BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason);
BOOLEAN btsnd_hcic_add_SCO_conn(UINT16 handle, UINT16 packet_types);
void btsnd_hcic_accept_conn(void *buffer, BD_ADDR dest, UINT8 role);
void btsnd_hcic_reject_conn(void *buffer, BD_ADDR dest, UINT8 reason);
BOOLEAN btsnd_hcic_link_key_req_reply(BD_ADDR bd_addr, LINK_KEY link_key);
BOOLEAN btsnd_hcic_link_key_neg_reply(BD_ADDR bd_addr);
BOOLEAN btsnd_hcic_pin_code_req_reply(BD_ADDR bd_addr, UINT8 pin_code_len, PIN_CODE pin_code);
BOOLEAN btsnd_hcic_pin_code_neg_reply(BD_ADDR bd_addr);
BOOLEAN btsnd_hcic_change_conn_type(UINT16 handle, UINT16 packet_types);
BOOLEAN btsnd_hcic_auth_request(UINT16 handle);
BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);
BOOLEAN btsnd_hcic_rmt_name_req(BD_ADDR bd_addr, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset);
BOOLEAN btsnd_hcic_rmt_name_req_cancel(BD_ADDR bd_addr);
BOOLEAN btsnd_hcic_rmt_features_req(UINT16 handle);
BOOLEAN btsnd_hcic_rmt_ver_req(UINT16 handle);
BOOLEAN btsnd_hcic_read_rmt_clk_offset(UINT16 handle);
BOOLEAN btsnd_hcic_setup_esco_conn(UINT16 handle, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 voice, UINT8 retrans_effort, UINT16 packet_types);
void btsnd_hcic_accept_esco_conn(void *buffer, BD_ADDR bd_addr, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 content_fmt, UINT8 retrans_effort, UINT16 packet_types);
void btsnd_hcic_reject_esco_conn(void *buffer, BD_ADDR bd_addr, UINT8 reason);
BOOLEAN btsnd_hcic_hold_mode(void *buffer, UINT16 handle, UINT16 max_hold_period, UINT16 min_hold_period);
BOOLEAN btsnd_hcic_sniff_mode(void *buffer, UINT16 handle, UINT16 max_sniff_period, UINT16 min_sniff_period, UINT16 sniff_attempt, UINT16 sniff_timeout);
BOOLEAN btsnd_hcic_exit_sniff_mode(void *buffer, UINT16 handle);
BOOLEAN btsnd_hcic_park_mode(void *buffer, UINT16 handle, UINT16 beacon_max_interval, UINT16 beacon_min_interval);
BOOLEAN btsnd_hcic_exit_park_mode(void *buffer, UINT16 handle);
BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role);
BOOLEAN btsnd_hcic_write_policy_set(UINT16 handle, UINT16 settings);
BOOLEAN btsnd_hcic_reset(void);
void btsnd_hcic_set_event_filter(void *buffer, UINT8 filt_type, UINT8 filt_cond_type, UINT8 *filt_cond, UINT8 filt_cond_len);
BOOLEAN btsnd_hcic_write_pin_type(UINT8 type);
void btsnd_hcic_read_stored_key(void *buffer, BD_ADDR bd_addr, BOOLEAN read_all_flag);
void btsnd_hcic_write_stored_key(void *buffer, UINT8 num_keys, BD_ADDR *bd_addr, LINK_KEY *link_key);
BOOLEAN btsnd_hcic_delete_stored_key(BD_ADDR bd_addr, BOOLEAN delete_all_flag);
void btsnd_hcic_change_name(void *buffer, UINT8 *name);
void btsnd_hcic_write_page_tout(void *buffer, UINT16 timeout);
void btsnd_hcic_write_scan_enable(void *buffer, UINT8 flag);
void btsnd_hcic_write_pagescan_cfg(void *buffer, UINT16 interval, UINT16 window);
void btsnd_hcic_write_inqscan_cfg(void *buffer, UINT16 interval, UINT16 window);
BOOLEAN btsnd_hcic_write_auth_enable(UINT8 flag);
BOOLEAN btsnd_hcic_write_encr_mode(UINT8 mode);
void btsnd_hcic_write_dev_class(void *buffer, DEV_CLASS dev_class);
void btsnd_hcic_write_auto_flush_tout(void *buffer, UINT16 handle, UINT16 tout);
BOOLEAN btsnd_hcic_set_host_buf_size(UINT16 acl_len, UINT8 sco_len, UINT16 acl_num, UINT16 sco_num);
BOOLEAN btsnd_hcic_write_link_super_tout(UINT16 handle, UINT16 timeout);
void btsnd_hcic_write_cur_iac_lap(void *buffer, UINT8 num_cur_iac, LAP * const iac_lap);
BOOLEAN btsnd_hcic_read_local_ver(void);
BOOLEAN btsnd_hcic_read_local_features(void);
void btsnd_hcic_read_buffer_size(void *buffer);
BOOLEAN btsnd_hcic_read_bd_addr(void);
BOOLEAN btsnd_hcic_get_link_quality(UINT16 handle);
BOOLEAN btsnd_hcic_read_rssi(UINT16 handle);
BOOLEAN btsnd_hcic_set_afh_channels(UINT8 first, UINT8 last);
void btsnd_hcic_write_inqscan_type(void *buffer, UINT8 type);
void btsnd_hcic_write_inquiry_mode(void *buffer, UINT8 mode);
void btsnd_hcic_write_pagescan_type(void *buffer, UINT8 type);
void btsnd_hcic_vendor_spec_cmd(void *buffer, UINT16 opcode, UINT8 len, UINT8 *p_data);

BOOLEAN btsnd_hcic_inquiry(const LAP inq_lap, UINT8 duration, UINT8 response_cnt) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 5;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0401);
    UINT8_TO_STREAM(pp, 5);
    LAP_TO_STREAM(pp, inq_lap);
    UINT8_TO_STREAM(pp, duration);
    UINT8_TO_STREAM(pp, response_cnt);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_inq_cancel(void) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0402);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_per_inq_mode(UINT16 max_period, UINT16 min_period, const LAP inq_lap, UINT8 duration, UINT8 response_cnt) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 9;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0403);
    UINT8_TO_STREAM(pp, 9);
    UINT16_TO_STREAM(pp, max_period);
    UINT16_TO_STREAM(pp, min_period);
    LAP_TO_STREAM(pp, inq_lap);
    UINT8_TO_STREAM(pp, duration);
    UINT8_TO_STREAM(pp, response_cnt);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_create_conn(BD_ADDR dest, UINT16 packet_types, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset, UINT8 allow_switch) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 13;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0405);
    UINT8_TO_STREAM(pp, 13);
    BDADDR_TO_STREAM(pp, dest);
    UINT16_TO_STREAM(pp, packet_types);
    UINT8_TO_STREAM(pp, page_scan_rep_mode);
    UINT8_TO_STREAM(pp, page_scan_mode);
    UINT16_TO_STREAM(pp, clock_offset);
    UINT8_TO_STREAM(pp, allow_switch);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 3;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0406);
    UINT8_TO_STREAM(pp, 3);
    UINT16_TO_STREAM(pp, handle);
    UINT8_TO_STREAM(pp, reason);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_add_SCO_conn(UINT16 handle, UINT16 packet_types) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0407);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, packet_types);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_accept_conn(void *buffer, BD_ADDR dest, UINT8 role) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0409);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, dest);
    UINT8_TO_STREAM(pp, role);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_reject_conn(void *buffer, BD_ADDR dest, UINT8 reason) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040A);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, dest);
    UINT8_TO_STREAM(pp, reason);

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_link_key_req_reply(BD_ADDR bd_addr, LINK_KEY link_key) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 22;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040B);
    UINT8_TO_STREAM(pp, 22);
    BDADDR_TO_STREAM(pp, bd_addr);
    ARRAY16_TO_STREAM(pp, link_key);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_link_key_neg_reply(BD_ADDR bd_addr) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 6;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040C);
    UINT8_TO_STREAM(pp, 6);
    BDADDR_TO_STREAM(pp, bd_addr);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_pin_code_req_reply(BD_ADDR bd_addr, UINT8 pin_code_len, PIN_CODE pin_code) {
    BT_HDR *p;
    UINT8 *pp;
    int i;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 23;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040D);
    UINT8_TO_STREAM(pp, 23);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, pin_code_len);

    for (i = 0; i < pin_code_len; i++)
        *pp++ = *pin_code++;
    for (; i < PIN_CODE_LEN; i++)
        *pp++ = 0;

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_pin_code_neg_reply(BD_ADDR bd_addr) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 6;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040E);
    UINT8_TO_STREAM(pp, 6);
    BDADDR_TO_STREAM(pp, bd_addr);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_change_conn_type(UINT16 handle, UINT16 packet_types) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x040F);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, packet_types);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_auth_request(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0411);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 3;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0413);
    UINT8_TO_STREAM(pp, 3);
    UINT16_TO_STREAM(pp, handle);
    UINT8_TO_STREAM(pp, enable);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_rmt_name_req(BD_ADDR bd_addr, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 10;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0419);
    UINT8_TO_STREAM(pp, 10);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, page_scan_rep_mode);
    UINT8_TO_STREAM(pp, page_scan_mode);
    UINT16_TO_STREAM(pp, clock_offset);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_rmt_name_req_cancel(BD_ADDR bd_addr) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 6;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x041A);
    UINT8_TO_STREAM(pp, 6);
    BDADDR_TO_STREAM(pp, bd_addr);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_rmt_features_req(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x041B);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_rmt_ver_req(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x041D);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_read_rmt_clk_offset(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x041F);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_setup_esco_conn(UINT16 handle, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 voice, UINT8 retrans_effort, UINT16 packet_types) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 17;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0428);
    UINT8_TO_STREAM(pp, 17);
    UINT16_TO_STREAM(pp, handle);
    UINT32_TO_STREAM(pp, tx_bw);
    UINT32_TO_STREAM(pp, rx_bw);
    UINT16_TO_STREAM(pp, max_latency);
    UINT16_TO_STREAM(pp, voice);
    UINT8_TO_STREAM(pp, retrans_effort);
    UINT16_TO_STREAM(pp, packet_types);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_accept_esco_conn(void *buffer, BD_ADDR bd_addr, UINT32 tx_bw, UINT32 rx_bw, UINT16 max_latency, UINT16 content_fmt, UINT8 retrans_effort, UINT16 packet_types) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 21;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0429);
    UINT8_TO_STREAM(pp, 21);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT32_TO_STREAM(pp, tx_bw);
    UINT32_TO_STREAM(pp, rx_bw);
    UINT16_TO_STREAM(pp, max_latency);
    UINT16_TO_STREAM(pp, content_fmt);
    UINT8_TO_STREAM(pp, retrans_effort);
    UINT16_TO_STREAM(pp, packet_types);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_reject_esco_conn(void *buffer, BD_ADDR bd_addr, UINT8 reason) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x042A);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, reason);

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_hold_mode(void *buffer, UINT16 handle, UINT16 max_hold_period, UINT16 min_hold_period) {
    BT_HDR *p;
    UINT8 *pp;
    if ((p = (BT_HDR *)buffer) == 0) {
        if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
            return 0;
    }

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 6;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0801);
    UINT8_TO_STREAM(pp, 6);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, max_hold_period);
    UINT16_TO_STREAM(pp, min_hold_period);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_sniff_mode(void *buffer, UINT16 handle, UINT16 max_sniff_period, UINT16 min_sniff_period, UINT16 sniff_attempt, UINT16 sniff_timeout) {
    BT_HDR *p;
    UINT8 *pp;
    if ((p = (BT_HDR *)buffer) == 0) {
        if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
            return 0;
    }

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 10;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0803);
    UINT8_TO_STREAM(pp, 10);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, max_sniff_period);
    UINT16_TO_STREAM(pp, min_sniff_period);
    UINT16_TO_STREAM(pp, sniff_attempt);
    UINT16_TO_STREAM(pp, sniff_timeout);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_exit_sniff_mode(void *buffer, UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;
    if ((p = (BT_HDR *)buffer) == 0) {
        if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
            return 0;
    }

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0804);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_park_mode(void *buffer, UINT16 handle, UINT16 beacon_max_interval, UINT16 beacon_min_interval) {
    BT_HDR *p;
    UINT8 *pp;
    if ((p = (BT_HDR *)buffer) == 0) {
        if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
            return 0;
    }

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 6;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0805);
    UINT8_TO_STREAM(pp, 6);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, beacon_max_interval);
    UINT16_TO_STREAM(pp, beacon_min_interval);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_exit_park_mode(void *buffer, UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;
    if ((p = (BT_HDR *)buffer) == 0) {
        if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
            return 0;
    }

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0806);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_switch_role(BD_ADDR bd_addr, UINT8 role) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x080B);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, role);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_write_policy_set(UINT16 handle, UINT16 settings) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x080D);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, settings);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_reset(void) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C03);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_set_event_filter(void *buffer, UINT8 filt_type, UINT8 filt_cond_type, UINT8 *filt_cond, UINT8 filt_cond_len) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->offset = 0;
    UINT16_TO_STREAM(pp, 0x0C05);

    if (filt_type) {
        p->len = (UINT16)(HCIC_PREAMBLE_SIZE + 2 + filt_cond_len);
        UINT8_TO_STREAM(pp, (UINT8)(2 + filt_cond_len));
        UINT8_TO_STREAM(pp, filt_type);
        UINT8_TO_STREAM(pp, filt_cond_type);

        if (filt_cond_type == 1) {
            DEVCLASS_TO_STREAM(pp, filt_cond);
            filt_cond += DEV_CLASS_LEN;
            DEVCLASS_TO_STREAM(pp, filt_cond);
            filt_cond += DEV_CLASS_LEN;
            filt_cond_len -= (2 * DEV_CLASS_LEN);
        } else if (filt_cond_type == 2) {
            BDADDR_TO_STREAM(pp, filt_cond);
            filt_cond += BD_ADDR_LEN;
            filt_cond_len -= BD_ADDR_LEN;
        }

        if (filt_cond_len)
            ARRAY_TO_STREAM(pp, filt_cond, filt_cond_len);
    } else {
        p->len = HCIC_PREAMBLE_SIZE + 1;
        UINT8_TO_STREAM(pp, 1);
        UINT8_TO_STREAM(pp, filt_type);
    }

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_write_pin_type(UINT8 type) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C0A);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, type);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_read_stored_key(void *buffer, BD_ADDR bd_addr, BOOLEAN read_all_flag) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C0D);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, read_all_flag);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_stored_key(void *buffer, UINT8 num_keys, BD_ADDR *bd_addr, LINK_KEY *link_key) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);
    int j;

    p->len = (UINT16)(HCIC_PREAMBLE_SIZE + 1 + (num_keys * (BD_ADDR_LEN + LINK_KEY_LEN)));
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C11);
    UINT8_TO_STREAM(pp, p->len - HCIC_PREAMBLE_SIZE);

    if (num_keys > 11)
        num_keys = 11;

    UINT8_TO_STREAM(pp, num_keys);

    for (j = 0; j < num_keys; j++) {
        BDADDR_TO_STREAM(pp, bd_addr[j]);
        ARRAY16_TO_STREAM(pp, link_key[j]);
    }

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_delete_stored_key(BD_ADDR bd_addr, BOOLEAN delete_all_flag) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C12);
    UINT8_TO_STREAM(pp, 7);
    BDADDR_TO_STREAM(pp, bd_addr);
    UINT8_TO_STREAM(pp, delete_all_flag);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_change_name(void *buffer, UINT8 *name) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);
    UINT16 len = (UINT16)(strlen((char *)name) + 1);

    p->len = HCIC_PREAMBLE_SIZE + 248;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C13);
    UINT8_TO_STREAM(pp, 248);
    ARRAY_TO_STREAM(pp, name, len);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_page_tout(void *buffer, UINT16 timeout) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C18);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, timeout);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_scan_enable(void *buffer, UINT8 flag) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C1A);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, flag);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_pagescan_cfg(void *buffer, UINT16 interval, UINT16 window) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C1C);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, interval);
    UINT16_TO_STREAM(pp, window);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_inqscan_cfg(void *buffer, UINT16 interval, UINT16 window) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C1E);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, interval);
    UINT16_TO_STREAM(pp, window);

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_write_auth_enable(UINT8 flag) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C20);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, flag);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_write_encr_mode(UINT8 mode) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C22);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, mode);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_write_dev_class(void *buffer, DEV_CLASS dev_class) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 3;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C24);
    UINT8_TO_STREAM(pp, 3);
    DEVCLASS_TO_STREAM(pp, dev_class);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_auto_flush_tout(void *buffer, UINT16 handle, UINT16 tout) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C28);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, tout);

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_set_host_buf_size(UINT16 acl_len, UINT8 sco_len, UINT16 acl_num, UINT16 sco_num) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 7;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C33);
    UINT8_TO_STREAM(pp, 7);
    UINT16_TO_STREAM(pp, acl_len);
    UINT8_TO_STREAM(pp, sco_len);
    UINT16_TO_STREAM(pp, acl_num);
    UINT16_TO_STREAM(pp, sco_num);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_write_link_super_tout(UINT16 handle, UINT16 timeout) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 4;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C37);
    UINT8_TO_STREAM(pp, 4);
    UINT16_TO_STREAM(pp, handle);
    UINT16_TO_STREAM(pp, timeout);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_write_cur_iac_lap(void *buffer, UINT8 num_cur_iac, LAP * const iac_lap) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);
    int i;

    p->len = (UINT16)(HCIC_PREAMBLE_SIZE + 1 + (LAP_LEN * num_cur_iac));
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C3A);
    UINT8_TO_STREAM(pp, p->len - HCIC_PREAMBLE_SIZE);
    UINT8_TO_STREAM(pp, num_cur_iac);

    for (i = 0; i < num_cur_iac; i++) {
        LAP_TO_STREAM(pp, iac_lap[i]);
    }

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_read_local_ver(void) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1001);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_read_local_features(void) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1003);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_read_buffer_size(void *buffer) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1005);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
}

BOOLEAN btsnd_hcic_read_bd_addr(void) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 0;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1009);
    UINT8_TO_STREAM(pp, 0);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_get_link_quality(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1403);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_read_rssi(UINT16 handle) {
    BT_HDR *p;
    UINT8 *pp;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 2;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x1405);
    UINT8_TO_STREAM(pp, 2);
    UINT16_TO_STREAM(pp, handle);

    btu_hcif_send_cmd(p);
    return 1;
}

BOOLEAN btsnd_hcic_set_afh_channels(UINT8 first, UINT8 last) {
    BT_HDR *p;
    UINT8 *pp;
    UINT8 channels[10] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F };
    int i;

    if ((p = (BT_HDR *)GKI_getpoolbuf(HCI_CMD_POOL_ID)) == 0)
        return 0;

    pp = (UINT8 *)(p + 1);
    p->len = HCIC_PREAMBLE_SIZE + 10;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C3F);
    UINT8_TO_STREAM(pp, 10);

    if (first <= last && last <= 78) {
        for (i = first; i <= last; i++) {
            channels[i / 8] &= ~(1 << (i % 8));
        }
    }

    ARRAY_TO_STREAM(pp, channels, 10);

    btu_hcif_send_cmd(p);
    return 1;
}

void btsnd_hcic_write_inqscan_type(void *buffer, UINT8 type) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C43);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, type);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_inquiry_mode(void *buffer, UINT8 mode) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C45);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, mode);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_write_pagescan_type(void *buffer, UINT8 type) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = HCIC_PREAMBLE_SIZE + 1;
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0x0C47);
    UINT8_TO_STREAM(pp, 1);
    UINT8_TO_STREAM(pp, type);

    btu_hcif_send_cmd(p);
}

void btsnd_hcic_vendor_spec_cmd(void *buffer, UINT16 opcode, UINT8 len, UINT8 *p_data) {
    BT_HDR *p = (BT_HDR *)buffer;
    UINT8 *pp = (UINT8 *)(p + 1);

    p->len = (UINT16)(HCIC_PREAMBLE_SIZE + len);
    p->offset = 0;

    UINT16_TO_STREAM(pp, 0xFC00 | opcode);
    UINT8_TO_STREAM(pp, len);
    ARRAY_TO_STREAM(pp, p_data, len);

    btu_hcif_send_cmd(p);
}
