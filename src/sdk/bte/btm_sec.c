typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];
typedef UINT8 DEV_CLASS[3];
typedef UINT8 BD_NAME[64];
typedef UINT8 LINK_KEY[16];
typedef UINT8 PIN_CODE[16];

#define TRUE 1
#define FALSE 0
#define NULL 0

#define BTM_SUCCESS 0
#define BTM_CMD_STARTED 1
#define BTM_NO_RESOURCES 3
#define BTM_MODE_UNSUPPORTED 4
#define BTM_ILLEGAL_VALUE 5
#define BTM_DEVICE_TIMEOUT 8
#define BTM_FAILED_ON_SECURITY 10

#define BTM_SEC_MAX_SERVICES 24
#define BTM_SEC_MAX_DEVICE_RECORDS 16
#define BTM_SEC_MAX_RMT_NAME_CALLBACKS 2
#define BTM_SEC_MAX_LINK_KEY_CALLBACKS 2
#define BTM_SEC_SERVICE_NAME_LEN 21
#define BTM_MAX_REM_BD_NAME_LEN 64
#define BTM_SEC_INVALID_HANDLE 0xFFFF
#define BTM_SEC_MODE_LINK 3
#define BTM_SEC_PROTO_RFCOMM 3
#define BTM_SEC_MAX_SERVICE_ID 46
#define BTM_SEC_TRUST_ALL 0xFFFFFFFF

#define BTM_SEC_NONE 0x00
#define BTM_SEC_IN_AUTHORIZE 0x01
#define BTM_SEC_IN_AUTHENTICATE 0x02
#define BTM_SEC_IN_ENCRYPT 0x04
#define BTM_SEC_OUT_AUTHORIZE 0x08
#define BTM_SEC_OUT_AUTHENTICATE 0x10
#define BTM_SEC_OUT_ENCRYPT 0x20
#define BTM_SEC_BONDING 0x40
#define BTM_SEC_IN_USE 0x80

#define BTM_SEC_AUTHORIZED 0x01
#define BTM_SEC_AUTHENTICATED 0x02
#define BTM_SEC_ENCRYPTED 0x04
#define BTM_SEC_NAME_KNOWN 0x08
#define BTM_SEC_LINK_KEY_KNOWN 0x10

#define BTM_SEC_STATE_IDLE 0
#define BTM_SEC_STATE_AUTHENTICATING 1
#define BTM_SEC_STATE_ENCRYPTING 2
#define BTM_SEC_STATE_GETTING_NAME 3
#define BTM_SEC_STATE_AUTHORIZING 4
#define BTM_SEC_STATE_DISCONNECTING 5

#define BTM_PIN_TYPE_FIXED 1
#define BTM_DEV_STATE_READY 2

#define HCI_SUCCESS 0x00
#define HCI_ERR_PAGE_TIMEOUT 0x04
#define HCI_ERR_AUTH_FAILURE 0x05
#define HCI_ERR_KEY_MISSING 0x06
#define HCI_ERR_CONNECTION_TOUT 0x08
#define HCI_ERR_COMMAND_DISALLOWED 0x0C
#define HCI_ERR_HOST_REJECT_RESOURCES 0x0D
#define HCI_ERR_HOST_REJECT_SECURITY 0x0E
#define HCI_ERR_HOST_REJECT_DEVICE 0x0F
#define HCI_ERR_PEER_USER 0x13
#define HCI_ERR_HOST_BUSY_PAIRING 0x17
#define HCI_ERR_PAIRING_NOT_ALLOWED 0x18
#define HCI_ERR_UNSPECIFIED 0x1F
#define HCI_ERR_LMP_RESPONSE_TIMEOUT 0x22
#define HCI_ERR_LMP_ERR_TRANS_COLLISION 0x23
#define HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE 0x25
#define HCI_ERR_UNIT_KEY_USED 0x26
#define HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED 0x29

#define BD_ADDR_LEN 6
#define DEV_CLASS_LEN 3
#define LINK_KEY_LEN 16
#define PIN_CODE_LEN 16
#define BD_FEATURES_LEN 8

#define BTM_TRACE_ERROR0(m) if (btm_cb.trace_level >= 1) LogMsg_0(0x000d0000, m)
#define BTM_TRACE_ERROR1(m, a) if (btm_cb.trace_level >= 1) LogMsg_1(0x000d0000, m, (UINT32)(a))
#define BTM_TRACE_ERROR3(m, a, b, c) if (btm_cb.trace_level >= 1) LogMsg_3(0x000d0000, m, (UINT32)(a), (UINT32)(b), (UINT32)(c))
#define BTM_TRACE_WARNING0(m) if (btm_cb.trace_level >= 2) LogMsg_0(0x000d0001, m)
#define BTM_TRACE_WARNING1(m, a) if (btm_cb.trace_level >= 2) LogMsg_1(0x000d0001, m, (UINT32)(a))
#define BTM_TRACE_WARNING3(m, a, b, c) if (btm_cb.trace_level >= 2) LogMsg_3(0x000d0001, m, (UINT32)(a), (UINT32)(b), (UINT32)(c))
#define BTM_TRACE_WARNING6(m, a, b, c, d, e, f) if (btm_cb.trace_level >= 2) LogMsg_6(0x000d0001, m, (UINT32)(a), (UINT32)(b), (UINT32)(c), (UINT32)(d), (UINT32)(e), (UINT32)(f))
#define BTM_TRACE_API1(m, a) if (btm_cb.trace_level >= 3) LogMsg_1(0x000d0002, m, (UINT32)(a))
#define BTM_TRACE_API3(m, a, b, c) if (btm_cb.trace_level >= 3) LogMsg_3(0x000d0002, m, (UINT32)(a), (UINT32)(b), (UINT32)(c))
#define BTM_TRACE_API6(m, a, b, c, d, e, f) if (btm_cb.trace_level >= 3) LogMsg_6(0x000d0002, m, (UINT32)(a), (UINT32)(b), (UINT32)(c), (UINT32)(d), (UINT32)(e), (UINT32)(f))
#define BTM_TRACE_EVENT0(m) if (btm_cb.trace_level >= 4) LogMsg_0(0x000d0003, m)
#define BTM_TRACE_EVENT1(m, a) if (btm_cb.trace_level >= 4) LogMsg_1(0x000d0003, m, (UINT32)(a))
#define BTM_TRACE_EVENT2(m, a, b) if (btm_cb.trace_level >= 4) LogMsg_2(0x000d0003, m, (UINT32)(a), (UINT32)(b))
#define BTM_TRACE_EVENT3(m, a, b, c) if (btm_cb.trace_level >= 4) LogMsg_3(0x000d0003, m, (UINT32)(a), (UINT32)(b), (UINT32)(c))
#define BTM_TRACE_EVENT4(m, a, b, c, d) if (btm_cb.trace_level >= 4) LogMsg_4(0x000d0003, m, (UINT32)(a), (UINT32)(b), (UINT32)(c), (UINT32)(d))
#define BTM_TRACE_EVENT5(m, a, b, c, d, e) if (btm_cb.trace_level >= 4) LogMsg_5(0x000d0003, m, (UINT32)(a), (UINT32)(b), (UINT32)(c), (UINT32)(d), (UINT32)(e))
#define BTM_TRACE_EVENT6(m, a, b, c, d, e, f) if (btm_cb.trace_level >= 4) LogMsg_6(0x000d0003, m, (UINT32)(a), (UINT32)(b), (UINT32)(c), (UINT32)(d), (UINT32)(e), (UINT32)(f))
#define BTM_TRACE_DEBUG0(m) if (btm_cb.trace_level >= 5) LogMsg_0(0x000d0004, m)
#define BTM_TRACE_DEBUG1(m, a) if (btm_cb.trace_level >= 5) LogMsg_1(0x000d0004, m, (UINT32)(a))

typedef UINT8 tBTM_AUTHORIZE_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, UINT8 *service_name, UINT8 service_id, BOOLEAN is_originator);
typedef UINT8 tBTM_PIN_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name);
typedef UINT8 tBTM_LINK_KEY_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, UINT8 *key, UINT8 key_type);
typedef UINT8 tBTM_LINK_KEY_REQ_CALLBACK(BD_ADDR bd_addr, LINK_KEY key);
typedef UINT8 tBTM_AUTH_COMPLETE_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name, int result);
typedef UINT8 tBTM_ABORT_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dev_class, BD_NAME bd_name);
typedef void tBTM_RMT_NAME_CALLBACK(BD_ADDR bd_addr, DEV_CLASS dc, BD_NAME bd_name);
typedef BOOLEAN tBTM_FILTER_CB(BD_ADDR bd_addr, DEV_CLASS dc);
typedef void tBTM_MKEY_CALLBACK(BD_ADDR bd_addr, UINT8 status, UINT8 key_flag);
typedef void tBTM_SEC_CALLBACK(BD_ADDR bd_addr, void *p_ref_data, UINT8 result);

typedef struct {
    tBTM_AUTHORIZE_CALLBACK *p_authorize_callback;
    tBTM_PIN_CALLBACK *p_pin_callback;
    tBTM_LINK_KEY_CALLBACK *p_link_key_callback;
    tBTM_LINK_KEY_REQ_CALLBACK *p_link_key_req_callback;
    tBTM_AUTH_COMPLETE_CALLBACK *p_auth_complete_callback;
    tBTM_ABORT_CALLBACK *p_abort_callback;
} tBTM_APPL_INFO;

typedef struct {
    void *p_next;
    void *p_prev;
    UINT32 ticks;
    UINT32 pad_0c;
    UINT32 param;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    UINT32 mx_proto_id;
    UINT32 orig_mx_chan_id;
    UINT32 term_mx_chan_id;
    UINT16 psm;
    UINT8 security_flags;
    UINT8 service_id;
    UINT8 orig_service_name[BTM_SEC_SERVICE_NAME_LEN + 1];
    UINT8 term_service_name[BTM_SEC_SERVICE_NAME_LEN + 1];
} tBTM_SEC_SERV_REC;

typedef struct {
    tBTM_SEC_SERV_REC *p_cur_service;
    tBTM_SEC_CALLBACK *p_callback;
    void *p_ref_data;
    UINT32 timestamp;
    UINT32 trusted_mask[2];
    UINT16 hci_handle;
    UINT16 clock_offset;
    BD_ADDR bd_addr;
    DEV_CLASS dev_class;
    LINK_KEY link_key;
    UINT8 sec_bd_name[BTM_MAX_REM_BD_NAME_LEN + 1];
    UINT8 sec_flags;
    UINT8 features[BD_FEATURES_LEN];
    UINT8 sec_state;
    BOOLEAN is_originator;
    UINT8 security_required;
    BOOLEAN link_key_not_sent;
    UINT8 link_key_type;
    BOOLEAN link_key_changed;
    UINT8 sec_status;
    UINT8 pad_86[2];
} tBTM_SEC_DEV_REC;

typedef struct {
    UINT8 pad_00[0x20];
    UINT8 pin_type;
    UINT8 pin_code_len;
    PIN_CODE pin_code;
    UINT8 pad_32[0x636 - 0x32];
    UINT8 hci_version;
    UINT8 pad_637[0x64e - 0x637];
    UINT8 devcb_state;
    UINT8 pad_64f[0x190c - 0x64f];
    tBTM_APPL_INFO api;
    tBTM_LINK_KEY_CALLBACK *p_dev_link_key_cb[BTM_SEC_MAX_LINK_KEY_CALLBACKS];
    tBTM_RMT_NAME_CALLBACK *p_rmt_name_callback[BTM_SEC_MAX_RMT_NAME_CALLBACKS];
    tBTM_FILTER_CB *p_conn_filter_cb;
    tBTM_SEC_DEV_REC *p_collided_dev_rec;
    TIMER_LIST_ENT sec_pin_code_req_tle;
    BD_ADDR sec_pin_code_req_bd_addr;
    UINT8 pad_195a[2];
    TIMER_LIST_ENT sec_collision_tle;
    UINT32 dev_rec_count;
    UINT8 security_mode;
    BOOLEAN pairing_disabled;
    BOOLEAN connect_only_paired;
    BOOLEAN security_mode_changed;
    BOOLEAN pin_type_changed;
    BOOLEAN bond_created_connection;
    UINT8 disconnect_after_bond_reason;
    UINT8 pin_code_len_bond;
    PIN_CODE pin_code_bond;
    tBTM_SEC_SERV_REC sec_serv_rec[BTM_SEC_MAX_SERVICES];
    tBTM_SEC_DEV_REC sec_dev_rec[BTM_SEC_MAX_DEVICE_RECORDS];
    tBTM_MKEY_CALLBACK *p_mkey_cb;
    BD_ADDR connecting_bda;
    DEV_CLASS connecting_dc;
    UINT8 pad_27bd[2];
    UINT8 acl_disc_reason;
    UINT8 trace_level;
} tBTM_CB;

typedef struct {
    UINT16 clock_offset;
    UINT8 pad_02[9];
    UINT8 page_scan_rep_mode;
    UINT8 page_scan_per_mode;
    UINT8 page_scan_mode;
} tBTM_INQ_RESULTS;

typedef struct {
    tBTM_INQ_RESULTS results;
} tBTM_INQ_INFO;

extern tBTM_CB btm_cb;
extern UINT8 lbl_8059d2e0[];

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern void LogMsg_3(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3);
extern void LogMsg_4(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4);
extern void LogMsg_5(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5);
extern void LogMsg_6(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2, UINT32 p3, UINT32 p4, UINT32 p5, UINT32 p6);

extern int memcmp(const void *s1, const void *s2, unsigned long n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *s, int c, unsigned long n);
extern int strncmp(const char *s1, const char *s2, unsigned long n);
extern char *strncpy(char *dst, const char *src, unsigned long n);

extern tBTM_SEC_DEV_REC *btm_find_dev(BD_ADDR bd_addr);
extern tBTM_SEC_DEV_REC *btm_find_dev_by_handle(UINT16 handle);
extern tBTM_SEC_DEV_REC *btm_sec_alloc_dev(BD_ADDR bd_addr);
extern tBTM_INQ_INFO *BTM_InqDbRead(BD_ADDR p_bda);
extern UINT8 BTM_DeleteStoredLinkKey(BD_ADDR bd_addr, void *p_cb);
extern UINT8 *BTM_ReadLocalFeatures(void);
extern UINT8 btm_initiate_rem_name(BD_ADDR remote_bda, void *p_cur, UINT8 origin, UINT32 timeout, void *p_cb);

extern BOOLEAN btsnd_hcic_write_pin_type(UINT8 type);
extern BOOLEAN btsnd_hcic_pin_code_neg_reply(BD_ADDR bd_addr);
extern BOOLEAN btsnd_hcic_pin_code_req_reply(BD_ADDR bd_addr, UINT8 pin_code_len, PIN_CODE pin_code);
extern BOOLEAN btsnd_hcic_auth_request(UINT16 handle);
extern BOOLEAN btsnd_hcic_write_auth_enable(UINT8 flag);
extern BOOLEAN btsnd_hcic_write_encr_mode(UINT8 mode);
extern BOOLEAN btsnd_hcic_create_conn(BD_ADDR dest, UINT16 packet_types, UINT8 page_scan_rep_mode, UINT8 page_scan_mode, UINT16 clock_offset, UINT8 allow_switch);
extern BOOLEAN btsnd_hcic_reject_conn(void *buffer, BD_ADDR bd_addr, UINT8 reason);
extern BOOLEAN btsnd_hcic_disconnect(UINT16 handle, UINT8 reason);
extern BOOLEAN btsnd_hcic_link_key_req_reply(BD_ADDR bd_addr, LINK_KEY link_key);
extern BOOLEAN btsnd_hcic_link_key_neg_reply(BD_ADDR bd_addr);
extern BOOLEAN btsnd_hcic_set_conn_encrypt(UINT16 handle, BOOLEAN enable);

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern void l2c_link_hci_conn_req(BD_ADDR bd_addr);
extern void *l2cu_allocate_lcb(BD_ADDR p_bd_addr);
extern BOOLEAN l2cu_create_conn(void *p_lcb);

BOOLEAN BTM_SecRegister(tBTM_APPL_INFO *p_cb_info);
BOOLEAN BTM_SecAddRmtNameNotifyCallback(tBTM_RMT_NAME_CALLBACK *p_callback);
BOOLEAN BTM_SecDeleteRmtNameNotifyCallback(tBTM_RMT_NAME_CALLBACK *p_callback);
void BTM_SetSecurityMode_deadstrip(UINT8 mode);
void BTM_SetEncryption_deadstrip(UINT16 h, UINT8 s, UINT8 f, UINT8 r);
void BTM_SetPinType(UINT8 pin_type, PIN_CODE pin_code, UINT8 pin_code_len);
BOOLEAN BTM_SetSecurityLevel(BOOLEAN is_originator, char *p_name, UINT8 service_id, UINT8 sec_level, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id);
void BTM_PINCodeReply(BD_ADDR bd_addr, UINT8 res, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]);
void BTM_DeviceAuthorized(BD_ADDR bd_addr, UINT8 res, UINT32 trusted_mask[]);
UINT8 BTM_SecBond(BD_ADDR bd_addr, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]);
UINT8 btm_sec_l2cap_access_req(BD_ADDR bd_addr, UINT16 psm, UINT16 handle, BOOLEAN is_originator, tBTM_SEC_CALLBACK *p_callback);
void btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator, UINT32 mx_proto_id, UINT32 mx_chan_id, tBTM_SEC_CALLBACK *p_callback, void *p_ref_data);
void btm_sec_conn_req(UINT8 *bda, UINT8 *dc);
void btm_sec_init(UINT8 sec_mode);
void btm_sec_dev_reset(void);
void btm_sec_abort_access_req(BD_ADDR bd_addr);
void btm_sec_rmt_name_request_complete(UINT8 *p_bd_addr, UINT8 *p_bd_name, UINT8 status);
void btm_sec_auth_complete(UINT16 handle, UINT8 status);
void btm_sec_mkey_comp_event(UINT16 handle, UINT8 status, UINT8 key_flg);
void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable);
BOOLEAN btm_sec_is_bonding(UINT16 handle);
void btm_sec_connected(UINT8 *bda, UINT16 handle, UINT8 status, UINT8 enc_mode);
UINT8 btm_sec_disconnect(UINT16 handle, UINT8 reason);
void btm_sec_disconnected(UINT16 handle, UINT8 reason);
void btm_sec_link_key_notification(UINT8 *p_bda, UINT8 *p_link_key, UINT8 key_type);
void btm_sec_link_key_request(UINT8 *p_bda);
void btm_sec_pin_code_request_timeout(void);
void btm_sec_pin_code_request(UINT8 *p_bda);
void btm_sec_update_clock_offset(UINT16 handle, UINT16 clock_offset);
UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC *p_dev_rec);
UINT8 btm_sec_start_authorization(tBTM_SEC_DEV_REC *p_dev_rec);
void btm_sec_collision_timeout(void);
UINT32 *btm_read_trusted_mask(BD_ADDR bd_addr);

static void btm_restore_mode(void);
static tBTM_SEC_SERV_REC *btm_sec_find_first_serv(UINT16 psm);
static tBTM_SEC_SERV_REC *btm_sec_find_next_serv(tBTM_SEC_SERV_REC *p_cur);
static tBTM_SEC_SERV_REC *btm_sec_find_mx_serv(UINT8 is_originator, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id);
static BOOLEAN btm_sec_start_get_name(tBTM_SEC_DEV_REC *p_dev_rec);
static BOOLEAN btm_sec_start_authentication(tBTM_SEC_DEV_REC *p_dev_rec);
static BOOLEAN btm_sec_start_encryption(tBTM_SEC_DEV_REC *p_dev_rec);
static BOOLEAN btm_sec_is_trusted(tBTM_SEC_DEV_REC *p_dev_rec);

BOOLEAN BTM_SecRegister(tBTM_APPL_INFO *p_cb_info) {
    btm_cb.api = *p_cb_info;
    BTM_TRACE_EVENT0("BTM_Sec: application registered");
    return TRUE;
}

BOOLEAN BTM_SecAddRmtNameNotifyCallback(tBTM_RMT_NAME_CALLBACK *p_callback) {
    int i;
    for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; i++) {
        if (btm_cb.p_rmt_name_callback[i] == NULL) {
            btm_cb.p_rmt_name_callback[i] = p_callback;
            return TRUE;
        }
    }
    return FALSE;
}

BOOLEAN BTM_SecDeleteRmtNameNotifyCallback(tBTM_RMT_NAME_CALLBACK *p_callback) {
    int i;
    for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; i++) {
        if (btm_cb.p_rmt_name_callback[i] == p_callback) {
            btm_cb.p_rmt_name_callback[i] = NULL;
            return TRUE;
        }
    }
    return FALSE;
}

void BTM_SetSecurityMode_deadstrip(UINT8 mode) {
    BTM_TRACE_API1("BTM_SetSecurityMode: mode:%d", mode);
    BTM_TRACE_DEBUG0("BTM_SetSecurityMode: Authen Enable -> FALSE");
    BTM_TRACE_DEBUG0("BTM_SetSecurityMode: Authen Enable -> TRUE");
}

void BTM_SetPinType(UINT8 pin_type, PIN_CODE pin_code, UINT8 pin_code_len) {
    BTM_TRACE_API3("BTM_SetPinType: pin type %d [variable-0, fixed-1], code %s, length %d",
                   pin_type, (char *)pin_code, pin_code_len);

    if (btm_cb.devcb_state > 1) {
        btsnd_hcic_write_pin_type(pin_type);
    }

    btm_cb.pin_type = pin_type;
    btm_cb.pin_code_len = pin_code_len;
    memcpy(btm_cb.pin_code, pin_code, pin_code_len);
}

BOOLEAN BTM_SetSecurityLevel(BOOLEAN is_originator, char *p_name, UINT8 service_id, UINT8 sec_level, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id) {
    tBTM_SEC_SERV_REC *p_srec;
    UINT16 index;
    UINT16 first_unused_record = 0xFFFF;
    BOOLEAN record_allocated = FALSE;

    p_srec = &btm_cb.sec_serv_rec[0];

    for (index = 0; index < BTM_SEC_MAX_SERVICES; index++, p_srec++) {
        if (p_srec->security_flags & BTM_SEC_IN_USE) {
            if (p_srec->psm == psm &&
                p_srec->mx_proto_id == mx_proto_id &&
                service_id == p_srec->service_id &&
                (strncmp(p_name, (char *)p_srec->orig_service_name, BTM_SEC_SERVICE_NAME_LEN) == 0 ||
                 strncmp(p_name, (char *)p_srec->term_service_name, BTM_SEC_SERVICE_NAME_LEN) == 0)) {
                record_allocated = TRUE;
                break;
            }
        } else if (!record_allocated) {
            record_allocated = TRUE;
            first_unused_record = index;
        }
    }

    if (record_allocated) {
        if (index >= BTM_SEC_MAX_SERVICES) {
            index = first_unused_record;
            p_srec = &btm_cb.sec_serv_rec[index];
        }

        p_srec->psm = psm;
        p_srec->service_id = service_id;
        p_srec->mx_proto_id = mx_proto_id;

        if (is_originator) {
            p_srec->orig_mx_chan_id = mx_chan_id;
            p_srec->security_flags &= ~(BTM_SEC_OUT_AUTHORIZE | BTM_SEC_OUT_AUTHENTICATE | BTM_SEC_OUT_ENCRYPT);
            strncpy((char *)p_srec->orig_service_name, p_name, BTM_SEC_SERVICE_NAME_LEN);
        } else {
            p_srec->term_mx_chan_id = mx_chan_id;
            p_srec->security_flags &= ~(BTM_SEC_IN_AUTHORIZE | BTM_SEC_IN_AUTHENTICATE | BTM_SEC_IN_ENCRYPT);
            strncpy((char *)p_srec->term_service_name, p_name, BTM_SEC_SERVICE_NAME_LEN);
        }

        p_srec->security_flags |= (UINT8)(sec_level | BTM_SEC_IN_USE);

        BTM_TRACE_API6("BTM_SEC_REG[%d]: id %d, is_orig %d, psm 0x%04x, proto_id %d, chan_id %d",
                       index, service_id, is_originator, psm, mx_proto_id, mx_chan_id);
        BTM_TRACE_API3("               : sec: 0x%x, service name [%s] (up to %d chars saved)",
                       p_srec->security_flags, p_name, BTM_SEC_SERVICE_NAME_LEN);
    } else {
        BTM_TRACE_WARNING1("BTM_SEC_REG: Out of Service Records (%d)", BTM_SEC_MAX_SERVICES);
    }

    return record_allocated;
}

void BTM_PINCodeReply(BD_ADDR bd_addr, UINT8 res, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]) {
    tBTM_SEC_DEV_REC *p_dev_rec;

    if (btm_cb.sec_pin_code_req_tle.param == 0) {
        return;
    }

    btu_stop_timer(&btm_cb.sec_pin_code_req_tle);
    btm_cb.sec_pin_code_req_tle.param = 0;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);

    if (res != BTM_SUCCESS) {
        btm_cb.acl_disc_reason = HCI_ERR_HOST_REJECT_SECURITY;
        btsnd_hcic_pin_code_neg_reply(bd_addr);
    } else {
        btm_cb.acl_disc_reason = HCI_SUCCESS;
        btsnd_hcic_pin_code_req_reply(bd_addr, pin_len, p_pin);

        if ((p_dev_rec = btm_find_dev(bd_addr)) != NULL) {
            p_dev_rec->trusted_mask[0] = trusted_mask[0];
            p_dev_rec->trusted_mask[1] = trusted_mask[1];
        }
    }
}

void BTM_DeviceAuthorized(BD_ADDR bd_addr, UINT8 res, UINT32 trusted_mask[]) {
    tBTM_SEC_DEV_REC *p_dev_rec;

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        BTM_TRACE_WARNING6("Security Manager: Attempting Authorization of Unknown Device Address [%02x%02x%02x%02x%02x%02x]",
                           bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);
        return;
    }

    BTM_TRACE_EVENT2("Security Manager: authorized status:%d State:%d",
                     res, (p_dev_rec) ? p_dev_rec->sec_state : 0);

    if (res == BTM_SUCCESS) {
        p_dev_rec->sec_flags |= BTM_SEC_AUTHORIZED;
        p_dev_rec->trusted_mask[0] = trusted_mask[0];
        p_dev_rec->trusted_mask[1] = trusted_mask[1];
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHORIZING) {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (res != BTM_SUCCESS) {
        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*p_dev_rec->p_callback)(bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }
        return;
    }

    if ((res = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*p_dev_rec->p_callback)(bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }
    }
}

UINT8 BTM_SecBond(BD_ADDR bd_addr, UINT8 pin_len, UINT8 *p_pin, UINT32 trusted_mask[]) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_INQ_INFO *p_inq_info;
    UINT8 *p_features;
    UINT8 allow_switch;

    BTM_TRACE_API6("BTM_SecBond BDA: %02x:%02x:%02x:%02x:%02x:%02x",
                   bd_addr[0], bd_addr[1], bd_addr[2], bd_addr[3], bd_addr[4], bd_addr[5]);

    if (pin_len > PIN_CODE_LEN) {
        BTM_TRACE_ERROR1("BTM_SecBond: Illegal Pin len:%d", pin_len);
        return BTM_ILLEGAL_VALUE;
    }

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        if ((p_dev_rec = btm_sec_alloc_dev(bd_addr)) == NULL) {
            BTM_TRACE_ERROR0("BTM_SecBond: no device block");
            return BTM_NO_RESOURCES;
        }
    }

    if (p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE &&
        (p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED)) {
        BTM_TRACE_WARNING0("BTM_SecBond -> Already Paired");
        return BTM_SUCCESS;
    }

    if (BTM_DeleteStoredLinkKey(bd_addr, NULL) != BTM_SUCCESS) {
        return BTM_NO_RESOURCES;
    }

    p_dev_rec->security_required = BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE;
    p_dev_rec->is_originator = TRUE;
    p_dev_rec->trusted_mask[0] = trusted_mask[0];
    p_dev_rec->trusted_mask[1] = trusted_mask[1];

    btm_cb.pin_code_len_bond = pin_len;
    if (pin_len != 0) {
        memcpy(btm_cb.pin_code_bond, p_pin, pin_len);
    }

    p_dev_rec->sec_flags &= ~(BTM_SEC_LINK_KEY_KNOWN | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if ((p_dev_rec->dev_class[1] & 0x1F) == 0x05 &&
        (p_dev_rec->dev_class[2] & 0x40) != 0) {
        if (btm_cb.pin_type != BTM_PIN_TYPE_FIXED) {
            btm_cb.pin_type_changed = TRUE;
            btsnd_hcic_write_pin_type(BTM_PIN_TYPE_FIXED);
        }
    }

    btm_cb.disconnect_after_bond_reason = 0;

    if (p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE) {
        p_dev_rec->sec_flags &= ~BTM_SEC_LINK_KEY_KNOWN;
        if (!btm_sec_start_authentication(p_dev_rec)) {
            return BTM_NO_RESOURCES;
        }
        btm_cb.bond_created_connection = FALSE;
        return BTM_CMD_STARTED;
    }

    if (btm_cb.security_mode != BTM_SEC_MODE_LINK) {
        BTM_TRACE_DEBUG0("BTM_SecBond: Authen Enable -> TRUE");
        if (!btsnd_hcic_write_auth_enable(TRUE)) {
            BTM_TRACE_ERROR0("BTM_SecBond: no buffer");
            return BTM_NO_RESOURCES;
        }
        btm_cb.security_mode_changed = TRUE;
    }

    btm_cb.bond_created_connection = TRUE;
    p_features = BTM_ReadLocalFeatures();
    allow_switch = (UINT8)((p_features[0] & 0x20) ? TRUE : FALSE);
    p_dev_rec->sec_status = 0;

    if ((p_inq_info = BTM_InqDbRead(bd_addr)) != NULL) {
        allow_switch = btsnd_hcic_create_conn(bd_addr, 0x0018,
                                              p_inq_info->results.page_scan_rep_mode,
                                              p_inq_info->results.page_scan_mode,
                                              (UINT16)(p_inq_info->results.clock_offset | 0x8000),
                                              allow_switch);
    } else {
        allow_switch = btsnd_hcic_create_conn(bd_addr, 0x0018, 1, 0, p_dev_rec->clock_offset, allow_switch);
    }
    if (allow_switch) {
        return BTM_CMD_STARTED;
    }

    BTM_TRACE_ERROR0("BTM_SecBond: no buffer");
    btm_restore_mode();
    return BTM_NO_RESOURCES;
}

static void btm_restore_mode(void) {
    if (btm_cb.security_mode_changed) {
        btm_cb.security_mode_changed = FALSE;
        BTM_TRACE_DEBUG1("btm_restore_mode: Authen Enable -> %d",
                         (btm_cb.security_mode == BTM_SEC_MODE_LINK));
        btsnd_hcic_write_auth_enable((UINT8)(btm_cb.security_mode == BTM_SEC_MODE_LINK));
    }
}

void BTM_SetEncryption_deadstrip(UINT16 h, UINT8 s, UINT8 f, UINT8 r) {
    BTM_TRACE_WARNING0("Security Manager: BTM_SetEncryption not connected");
    BTM_TRACE_EVENT0("Security Manager: BTM_SetEncryption already encrypted");
    BTM_TRACE_EVENT0("Security Manager: BTM_SetEncryption busy");
    BTM_TRACE_EVENT4("Security Manager: BTM_SetEncryption Handle:%d State:%d Flags:0x%x Required:0x%x", h, s, f, r);
}

UINT8 btm_sec_l2cap_access_req(BD_ADDR bd_addr, UINT16 psm, UINT16 handle, BOOLEAN is_originator, tBTM_SEC_CALLBACK *p_callback) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_SEC_SERV_REC *p_serv_rec;
    UINT8 security_required;
    UINT8 rc;

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        if ((p_dev_rec = btm_sec_alloc_dev(bd_addr)) == NULL) {
            BTM_TRACE_WARNING1("Security Manager: l2cap_access_req PSM:%d no resources", psm);
            if (p_callback) {
                (*p_callback)(bd_addr, NULL, BTM_NO_RESOURCES);
            }
            return BTM_NO_RESOURCES;
        }
    }

    p_dev_rec->hci_handle = handle;

    if ((p_serv_rec = btm_sec_find_first_serv(psm)) == NULL) {
        BTM_TRACE_WARNING1("Security Manager: l2cap_access_req PSM:%d no application registerd", psm);
        if (p_callback) {
            (*p_callback)(bd_addr, NULL, BTM_MODE_UNSUPPORTED);
        }
        return BTM_MODE_UNSUPPORTED;
    }

    if (!is_originator || (is_originator && p_dev_rec->p_cur_service == NULL)) {
        p_dev_rec->p_cur_service = p_serv_rec;
    }

    security_required = p_serv_rec->security_flags;

    if (btm_sec_find_next_serv(p_serv_rec) != NULL) {
        BTM_TRACE_EVENT1("Security Manager: l2cap_access_req PSM:%d postponed for multiplexer", psm);
        if (p_callback) {
            (*p_callback)(bd_addr, NULL, BTM_SUCCESS);
        }
        return BTM_SUCCESS;
    }

    p_dev_rec->p_callback = p_callback;
    p_dev_rec->p_ref_data = NULL;
    p_dev_rec->security_required = security_required;
    p_dev_rec->is_originator = is_originator;

    BTM_TRACE_EVENT5("Security Manager: l2cap_access_req PSM:%d Handle:%d State:%d Flags:0x%x Required:0x%x",
                     psm, handle, p_dev_rec->sec_state, p_dev_rec->sec_flags, security_required);

    if (!is_originator && (security_required & BTM_SEC_IN_AUTHORIZE)) {
        p_dev_rec->sec_flags &= (UINT8)~BTM_SEC_AUTHORIZED;
        BTM_TRACE_EVENT3("Security Manager: trusted:0x%04x%04x Flags:0x%x",
                         p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0], p_dev_rec->sec_flags);
    }

    if ((rc = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_callback) {
            (*p_callback)(bd_addr, p_dev_rec->p_ref_data, rc);
            p_dev_rec->p_callback = NULL;
        }
    }

    return rc;
}

void btm_sec_mx_access_request(BD_ADDR bd_addr, UINT16 psm, BOOLEAN is_originator, UINT32 mx_proto_id, UINT32 mx_chan_id, tBTM_SEC_CALLBACK *p_callback, void *p_ref_data) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_SEC_SERV_REC *p_serv_rec;
    UINT8 rc;

    if ((p_dev_rec = btm_find_dev(bd_addr)) == NULL) {
        if ((p_dev_rec = btm_sec_alloc_dev(bd_addr)) == NULL) {
            if (p_callback) {
                (*p_callback)(bd_addr, p_ref_data, BTM_NO_RESOURCES);
            }
            return;
        }
    }

    if ((p_serv_rec = btm_sec_find_mx_serv(is_originator, psm, mx_proto_id, mx_chan_id)) == NULL) {
        if (p_callback) {
            (*p_callback)(bd_addr, p_ref_data, BTM_MODE_UNSUPPORTED);
        }
        BTM_TRACE_ERROR3("Security Manager: MX service not found PSM:%d Proto:%d SCN:%d",
                         psm, mx_proto_id, mx_chan_id);
        return;
    }

    p_dev_rec->p_cur_service = p_serv_rec;
    p_dev_rec->security_required = p_serv_rec->security_flags;
    p_dev_rec->is_originator = is_originator;
    p_dev_rec->p_callback = p_callback;
    p_dev_rec->p_ref_data = p_ref_data;
    p_dev_rec->sec_flags &= (UINT8)~BTM_SEC_AUTHORIZED;

    if ((rc = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*p_callback)(bd_addr, p_ref_data, rc);
            p_dev_rec->p_callback = NULL;
        }
    }
}

void btm_sec_conn_req(UINT8 *bda, UINT8 *dc) {
    void *p_buf;
    tBTM_SEC_DEV_REC *p_dev_rec;

    if (btm_cb.connect_only_paired) {
        p_dev_rec = btm_find_dev(bda);
        if (p_dev_rec == NULL || !(p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN)) {
            BTM_TRACE_EVENT0("Security Manager: connect request from not paired device");
            if ((p_buf = GKI_getpoolbuf(2)) != NULL) {
                btsnd_hcic_reject_conn(p_buf, bda, HCI_ERR_HOST_REJECT_DEVICE);
            }
            return;
        }
    }

    if (btm_cb.p_conn_filter_cb) {
        if (!(*btm_cb.p_conn_filter_cb)(bda, dc)) {
            if ((p_buf = GKI_getpoolbuf(2)) != NULL) {
                btsnd_hcic_reject_conn(p_buf, bda, HCI_ERR_HOST_REJECT_DEVICE);
            }
            return;
        }
    }

    memcpy(btm_cb.connecting_bda, bda, BD_ADDR_LEN);
    memcpy(btm_cb.connecting_dc, dc, DEV_CLASS_LEN);
    l2c_link_hci_conn_req(bda);
}

void btm_sec_init(UINT8 sec_mode) {
    btm_cb.security_mode = sec_mode;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);
}

void btm_sec_dev_reset(void) {
    if (btm_cb.security_mode == BTM_SEC_MODE_LINK) {
        btsnd_hcic_write_auth_enable(TRUE);
        btsnd_hcic_write_encr_mode(1);
    }
}

void btm_sec_abort_access_req(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev(bd_addr);

    if (!p_dev_rec) {
        return;
    }

    if (btm_cb.api.p_abort_callback) {
        (*btm_cb.api.p_abort_callback)(bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHORIZING &&
        p_dev_rec->sec_state != BTM_SEC_STATE_AUTHENTICATING) {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
        p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
        p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
    }
    p_dev_rec->p_callback = NULL;
}

void btm_sec_rmt_name_request_complete(UINT8 *p_bd_addr, UINT8 *p_bd_name, UINT8 status) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    int i;
    UINT8 res;

    if (p_bd_addr) {
        p_dev_rec = btm_find_dev(p_bd_addr);
    } else {
        p_dev_rec = &btm_cb.sec_dev_rec[0];
        for (i = 0; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
            if ((p_dev_rec->sec_flags & BTM_SEC_IN_USE) &&
                p_dev_rec->sec_state == BTM_SEC_STATE_GETTING_NAME) {
                break;
            }
        }
        if (i == BTM_SEC_MAX_DEVICE_RECORDS) {
            p_dev_rec = NULL;
        }
    }

    BTM_TRACE_EVENT2("Security Manager: rmt_name_complete status:%d State:%d",
                     status, (p_dev_rec) ? p_dev_rec->sec_state : 0);

    if (!p_dev_rec) {
        return;
    }

    if (status == HCI_SUCCESS) {
        memcpy(p_dev_rec->sec_bd_name, p_bd_name, BTM_MAX_REM_BD_NAME_LEN);
        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;

        for (i = 0; i < BTM_SEC_MAX_RMT_NAME_CALLBACKS; i++) {
            if (btm_cb.p_rmt_name_callback[i]) {
                (*btm_cb.p_rmt_name_callback[i])(p_bd_addr, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
            }
        }
    }

    if (p_dev_rec->link_key_not_sent) {
        if ((p_dev_rec->security_required & BTM_SEC_BONDING) && !p_dev_rec->sec_status) {
            return;
        }
        p_dev_rec->link_key_not_sent = FALSE;
        if (btm_cb.api.p_link_key_callback) {
            (*btm_cb.api.p_link_key_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                              p_dev_rec->sec_bd_name, p_dev_rec->link_key,
                                              p_dev_rec->link_key_type);
        }
        for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; i++) {
            if (btm_cb.p_dev_link_key_cb[i]) {
                (*btm_cb.p_dev_link_key_cb[i])(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                               p_dev_rec->sec_bd_name, p_dev_rec->link_key,
                                               p_dev_rec->link_key_type);
            }
        }
    }

    if ((p_dev_rec->security_required & BTM_SEC_BONDING) &&
        (p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED)) {
        p_dev_rec->security_required &= ~(BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_PEER_USER);
        return;
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_GETTING_NAME) {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (status != HCI_SUCCESS) {
        if (p_dev_rec->p_callback) {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_FAILED_ON_SECURITY);
            p_dev_rec->p_callback = NULL;
        }
        return;
    }

    if ((res = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_dev_rec->p_callback) {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }
    }
}

void btm_sec_auth_complete(UINT16 handle, UINT8 status) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);
    UINT8 res;

    BTM_TRACE_EVENT2("Security Manager: auth_complete status:%d State:%d",
                     status, (p_dev_rec) ? p_dev_rec->sec_state : 0);

    btm_restore_mode();

    if (btm_cb.pin_type_changed) {
        btm_cb.pin_type_changed = FALSE;
        btsnd_hcic_write_pin_type(btm_cb.pin_type);
    }

    if (p_dev_rec && (p_dev_rec->security_required & BTM_SEC_BONDING) && !btm_cb.bond_created_connection) {
        p_dev_rec->security_required &= ~(BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE);
        if (btm_cb.disconnect_after_bond_reason != 0) {
            btm_sec_disconnect(handle, btm_cb.disconnect_after_bond_reason);
        }
    }

    if (!p_dev_rec) {
        return;
    }

    if (p_dev_rec->sec_state != BTM_SEC_STATE_AUTHENTICATING) {
        if (btm_cb.api.p_auth_complete_callback && status != HCI_SUCCESS) {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                   p_dev_rec->sec_bd_name, status);
        }
        return;
    }

    if (status == HCI_ERR_COMMAND_DISALLOWED &&
        ((p_dev_rec->sec_flags & (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED)) ==
         (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED))) {
        status = HCI_SUCCESS;
    }

    if (btm_cb.api.p_auth_complete_callback) {
        (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                               p_dev_rec->sec_bd_name, status);
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if (p_dev_rec->security_required & BTM_SEC_BONDING) {
        p_dev_rec->security_required &= ~(BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_PEER_USER);
        return;
    }

    if (status != HCI_SUCCESS) {
        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_FAILED_ON_SECURITY);
            p_dev_rec->p_callback = NULL;
        }
        btsnd_hcic_disconnect(p_dev_rec->hci_handle, HCI_ERR_AUTH_FAILURE);
        return;
    }

    p_dev_rec->sec_flags |= BTM_SEC_AUTHENTICATED;

    if ((res = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }
    }
}

void btm_sec_mkey_comp_event(UINT16 handle, UINT8 status, UINT8 key_flg) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);
    BD_ADDR bd_addr = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

    BTM_TRACE_EVENT2("Security Manager: mkey comp status:%d State:%d",
                     status, (p_dev_rec) ? p_dev_rec->sec_state : 0);

    if (btm_cb.p_mkey_cb) {
        if (!p_dev_rec) {
            (*btm_cb.p_mkey_cb)(bd_addr, status, key_flg);
        } else {
            (*btm_cb.p_mkey_cb)(p_dev_rec->bd_addr, status, key_flg);
        }
    }
}

void btm_sec_encrypt_change(UINT16 handle, UINT8 status, UINT8 encr_enable) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);
    UINT8 res;

    (void)encr_enable;

    BTM_TRACE_EVENT2("Security Manager: encrypt_change status:%d State:%d",
                     status, (p_dev_rec) ? p_dev_rec->sec_state : 0);

    if (!p_dev_rec) {
        return;
    }

    if (status == HCI_ERR_LMP_ERR_TRANS_COLLISION) {
        btm_cb.p_collided_dev_rec = p_dev_rec;
        btm_cb.sec_collision_tle.param = (UINT32)btm_sec_collision_timeout;
        btu_start_timer(&btm_cb.sec_collision_tle, 0x16, 1);
        return;
    }

    if (status != HCI_SUCCESS) {
        if (p_dev_rec->p_callback) {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_FAILED_ON_SECURITY);
            p_dev_rec->p_callback = NULL;
        }
        return;
    }

    p_dev_rec->sec_flags |= (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if (p_dev_rec->sec_state != BTM_SEC_STATE_ENCRYPTING) {
        return;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;

    if ((res = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
        if (p_dev_rec->p_callback) {
            (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, res);
            p_dev_rec->p_callback = NULL;
        }
    }
}

BOOLEAN btm_sec_is_bonding(UINT16 handle) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);

    if (p_dev_rec && (p_dev_rec->security_required & BTM_SEC_BONDING)) {
        return TRUE;
    }
    return FALSE;
}

void btm_sec_connected(UINT8 *bda, UINT16 handle, UINT8 status, UINT8 enc_mode) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev(bda);
    UINT8 res;
    int i;

    BTM_TRACE_EVENT3("Security Manager: btm_sec_connected handle:%d status:%d enc_mode:%d",
                     handle, status, enc_mode);

    if (!p_dev_rec) {
        if (status == HCI_SUCCESS) {
            if ((p_dev_rec = btm_sec_alloc_dev(bda)) == NULL) {
                return;
            }
        } else {
            return;
        }
    } else {
        p_dev_rec->timestamp = btm_cb.dev_rec_count++;
        p_dev_rec->sec_status = 1;
    }

    if (p_dev_rec->security_required & BTM_SEC_BONDING) {
        btm_restore_mode();
        if (btm_cb.pin_type_changed) {
            btm_cb.pin_type_changed = FALSE;
            btsnd_hcic_write_pin_type(btm_cb.pin_type);
        }
    }

    if (status != HCI_SUCCESS) {
        if (status == HCI_ERR_AUTH_FAILURE ||
            status == HCI_ERR_KEY_MISSING ||
            status == HCI_ERR_HOST_REJECT_SECURITY ||
            status == HCI_ERR_PAIRING_NOT_ALLOWED ||
            status == HCI_ERR_UNIT_KEY_USED ||
            status == HCI_ERR_PAIRING_WITH_UNIT_KEY_NOT_SUPPORTED ||
            status == HCI_ERR_ENCRY_MODE_NOT_ACCEPTABLE ||
            status == HCI_ERR_HOST_BUSY_PAIRING ||
            status == HCI_ERR_LMP_RESPONSE_TIMEOUT ||
            (p_dev_rec->security_required & BTM_SEC_BONDING)) {
            p_dev_rec->security_required &= ~(BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE);
            p_dev_rec->sec_flags &= ~BTM_SEC_LINK_KEY_KNOWN;

            if (btm_cb.sec_pin_code_req_tle.param != 0) {
                btu_stop_timer(&btm_cb.sec_pin_code_req_tle);
                btm_cb.sec_pin_code_req_tle.param = 0;
                status = HCI_ERR_HOST_REJECT_SECURITY;
            }

            if (btm_cb.acl_disc_reason == HCI_ERR_HOST_REJECT_SECURITY) {
                status = HCI_ERR_HOST_REJECT_SECURITY;
            }

            if (btm_cb.api.p_auth_complete_callback) {
                (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                       p_dev_rec->sec_bd_name, status);
            }
            return;
        }

        if (p_dev_rec->p_callback) {
            if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            if (status == HCI_ERR_CONNECTION_TOUT ||
                status == HCI_ERR_UNSPECIFIED ||
                status == HCI_ERR_PAGE_TIMEOUT) {
                (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_DEVICE_TIMEOUT);
            } else {
                (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, BTM_FAILED_ON_SECURITY);
            }
        }
        return;
    }

    if ((p_dev_rec->security_required & BTM_SEC_BONDING) && p_dev_rec->link_key_not_sent) {
        p_dev_rec->link_key_not_sent = FALSE;
        if (btm_cb.api.p_link_key_callback) {
            (*btm_cb.api.p_link_key_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                              p_dev_rec->sec_bd_name, p_dev_rec->link_key,
                                              p_dev_rec->link_key_type);
        }
        for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; i++) {
            if (btm_cb.p_dev_link_key_cb[i]) {
                (*btm_cb.p_dev_link_key_cb[i])(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                               p_dev_rec->sec_bd_name, p_dev_rec->link_key,
                                               p_dev_rec->link_key_type);
            }
        }
        if (btm_cb.api.p_auth_complete_callback) {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                   p_dev_rec->sec_bd_name, HCI_SUCCESS);
        }
        p_dev_rec->security_required &= ~(BTM_SEC_BONDING | BTM_SEC_OUT_AUTHENTICATE);
        btsnd_hcic_disconnect(handle, HCI_ERR_PEER_USER);
        return;
    }

    p_dev_rec->hci_handle = handle;
    p_dev_rec->sec_flags &= ~(BTM_SEC_AUTHORIZED | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);

    if (enc_mode) {
        p_dev_rec->sec_flags |= (BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);
    }

    if (btm_cb.security_mode == BTM_SEC_MODE_LINK) {
        p_dev_rec->sec_flags |= BTM_SEC_AUTHENTICATED;
    }

    p_dev_rec->link_key_changed = FALSE;

    if (!(p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) || p_dev_rec->is_originator) {
        if ((res = btm_sec_execute_procedure(p_dev_rec)) != BTM_CMD_STARTED) {
            if (p_dev_rec->p_callback) {
                if (p_dev_rec->is_originator && p_dev_rec->p_cur_service &&
                    p_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                    p_dev_rec->p_cur_service->orig_mx_chan_id = 0;
                }
                (*p_dev_rec->p_callback)(p_dev_rec->bd_addr, p_dev_rec->p_ref_data, res);
                p_dev_rec->p_callback = NULL;
            }
        }
    }
}

UINT8 btm_sec_disconnect(UINT16 handle, UINT8 reason) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);
    UINT8 old_state;

    if (!p_dev_rec) {
        return BTM_ILLEGAL_VALUE;
    }

    if (p_dev_rec->security_required & BTM_SEC_BONDING) {
        btm_cb.disconnect_after_bond_reason = reason;
        return BTM_SUCCESS;
    }

    if ((old_state = p_dev_rec->sec_state) == BTM_SEC_STATE_DISCONNECTING) {
        return BTM_CMD_STARTED;
    }

    p_dev_rec->sec_state = BTM_SEC_STATE_DISCONNECTING;

    if (btsnd_hcic_disconnect(handle, reason)) {
        return BTM_CMD_STARTED;
    }

    p_dev_rec->sec_state = old_state;
    return BTM_NO_RESOURCES;
}

void btm_sec_disconnected(UINT16 handle, UINT8 reason) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev_by_handle(handle);

    if (!p_dev_rec) {
        return;
    }

    if ((p_dev_rec->security_required & BTM_SEC_BONDING) && btm_cb.api.p_auth_complete_callback) {
        if (reason == HCI_ERR_HOST_BUSY_PAIRING) {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                   p_dev_rec->sec_bd_name, HCI_ERR_HOST_BUSY_PAIRING);
        } else {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                   p_dev_rec->sec_bd_name, HCI_ERR_AUTH_FAILURE);
        }
    }

    if (btm_cb.sec_pin_code_req_tle.param != 0 &&
        memcmp(btm_cb.sec_pin_code_req_bd_addr, p_dev_rec->bd_addr, BD_ADDR_LEN) == 0) {
        btu_stop_timer(&btm_cb.sec_pin_code_req_tle);
        btm_cb.sec_pin_code_req_tle.param = 0;
        memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);

        if (btm_cb.api.p_auth_complete_callback) {
            (*btm_cb.api.p_auth_complete_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                   p_dev_rec->sec_bd_name, HCI_ERR_HOST_REJECT_SECURITY);
        }
    }

    p_dev_rec->hci_handle = BTM_SEC_INVALID_HANDLE;
    p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
    p_dev_rec->sec_flags &= ~(BTM_SEC_AUTHORIZED | BTM_SEC_AUTHENTICATED | BTM_SEC_ENCRYPTED);
    p_dev_rec->security_required &= BTM_SEC_IN_USE;
    p_dev_rec->p_callback = NULL;
}

void btm_sec_link_key_notification(UINT8 *p_bda, UINT8 *p_link_key, UINT8 key_type) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev(p_bda);
    int i;

    if (!p_dev_rec) {
        if ((p_dev_rec = btm_sec_alloc_dev(p_bda)) == NULL) {
            return;
        }
    }

    BTM_TRACE_EVENT6("btm_sec_link_key_notification()  BDA: %02x:%02x:%02x:%02x:%02x:%02x",
                     p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);
    BTM_TRACE_EVENT1("                                TYPE: %d", key_type);

    if (btm_cb.hci_version < 1) {
        p_dev_rec->link_key_type = 0xFF;
    } else {
        p_dev_rec->link_key_type = key_type;
    }

    p_dev_rec->sec_flags |= BTM_SEC_LINK_KEY_KNOWN;
    memcpy(p_dev_rec->link_key, p_link_key, LINK_KEY_LEN);

    if (!(p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) ||
        ((p_dev_rec->security_required & BTM_SEC_BONDING) && !p_dev_rec->sec_status)) {
        p_dev_rec->link_key_not_sent = TRUE;
        return;
    }

    if (btm_cb.api.p_link_key_callback) {
        (*btm_cb.api.p_link_key_callback)(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                          p_link_key, p_dev_rec->link_key_type);
    }

    for (i = 0; i < BTM_SEC_MAX_LINK_KEY_CALLBACKS; i++) {
        if (btm_cb.p_dev_link_key_cb[i]) {
            (*btm_cb.p_dev_link_key_cb[i])(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name,
                                           p_link_key, p_dev_rec->link_key_type);
        }
    }
}

void btm_sec_link_key_request(UINT8 *p_bda) {
    tBTM_SEC_DEV_REC *p_dev_rec = btm_find_dev(p_bda);
    LINK_KEY link_key;

    BTM_TRACE_EVENT6("btm_sec_link_key_request()  BDA: %02x:%02x:%02x:%02x:%02x:%02x",
                     p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);

    if (p_dev_rec && (p_dev_rec->sec_flags & BTM_SEC_LINK_KEY_KNOWN)) {
        btsnd_hcic_link_key_req_reply(p_bda, p_dev_rec->link_key);
        return;
    }

    if (!p_dev_rec) {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
    }

    if (!(p_dev_rec->security_required & BTM_SEC_BONDING) && btm_cb.api.p_link_key_req_callback) {
        if (p_dev_rec) {
            if (!(*btm_cb.api.p_link_key_req_callback)(p_bda, p_dev_rec->link_key)) {
                btsnd_hcic_link_key_req_reply(p_bda, p_dev_rec->link_key);
                return;
            }
        } else {
            if (!(*btm_cb.api.p_link_key_req_callback)(p_bda, link_key)) {
                btsnd_hcic_link_key_req_reply(p_bda, link_key);
                return;
            }
        }
    }

    btsnd_hcic_link_key_neg_reply(p_bda);
}

void btm_sec_pin_code_request_timeout(void) {
    tBTM_CB *p_cb = &btm_cb;
    if (p_cb->trace_level >= 4) {
        LogMsg_0(0xD0003, "btm_sec_pin_code_request_timeout()");
    }
    p_cb->sec_pin_code_req_tle.param = 0;
    memset(btm_cb.sec_pin_code_req_bd_addr, 0xFF, BD_ADDR_LEN);
    btsnd_hcic_pin_code_neg_reply(p_cb->connecting_bda);
}

void btm_sec_pin_code_request(UINT8 *p_bda) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    BOOLEAN send_neg_reply = FALSE;
    int i = 0;

    BTM_TRACE_EVENT6("btm_sec_pin_code_request()  BDA: %02x:%02x:%02x:%02x:%02x:%02x",
                     p_bda[0], p_bda[1], p_bda[2], p_bda[3], p_bda[4], p_bda[5]);

    if (!btm_cb.pairing_disabled && btm_cb.pin_type == BTM_PIN_TYPE_FIXED) {
        if (btm_find_dev(p_bda) == NULL) {
            for (p_dev_rec = &btm_cb.sec_dev_rec[0]; i < BTM_SEC_MAX_DEVICE_RECORDS; i++, p_dev_rec++) {
                if (!(p_dev_rec->sec_flags & BTM_SEC_IN_USE)) {
                    break;
                }
            }
        }

        if (i >= BTM_SEC_MAX_DEVICE_RECORDS) {
            btsnd_hcic_pin_code_neg_reply(p_bda);
        } else {
            btsnd_hcic_pin_code_req_reply(p_bda, btm_cb.pin_code_len, btm_cb.pin_code);
        }
        return;
    }

    if ((p_dev_rec = btm_find_dev(p_bda)) == NULL) {
        p_dev_rec = btm_sec_alloc_dev(p_bda);
    }

    memcpy(btm_cb.sec_pin_code_req_bd_addr, p_bda, BD_ADDR_LEN);

    if (p_dev_rec) {
        if (!memcmp(p_bda, btm_cb.connecting_bda, BD_ADDR_LEN)) {
            memcpy(p_dev_rec->dev_class, btm_cb.connecting_dc, DEV_CLASS_LEN);
        }

        if (p_dev_rec->security_required & BTM_SEC_BONDING) {
            BTM_TRACE_EVENT0("btm_sec_pin_code_request bonding sending reply");
            btsnd_hcic_pin_code_req_reply(p_bda, btm_cb.pin_code_len_bond, btm_cb.pin_code_bond);

            if (btm_cb.security_mode_changed) {
                btm_cb.security_mode_changed = FALSE;
                BTM_TRACE_DEBUG1("btm_sec_pin_code_request: Authen Enable -> %d",
                                 (btm_cb.security_mode == BTM_SEC_MODE_LINK));
                btsnd_hcic_write_auth_enable((UINT8)(btm_cb.security_mode == BTM_SEC_MODE_LINK));
            }
        } else {
            if (btm_cb.pairing_disabled || btm_cb.api.p_pin_callback == NULL ||
                (!p_dev_rec->is_originator &&
                 (p_dev_rec->dev_class[1] & 0x1F) == 0x05 &&
                 (p_dev_rec->dev_class[2] & 0x40) != 0)) {
                send_neg_reply = TRUE;
            } else {
                memcpy(btm_cb.connecting_bda, p_bda, BD_ADDR_LEN);
                memcpy(btm_cb.connecting_dc, p_dev_rec->dev_class, DEV_CLASS_LEN);
                btm_cb.sec_pin_code_req_tle.param = (UINT32)btm_sec_pin_code_request_timeout;
                btu_start_timer(&btm_cb.sec_pin_code_req_tle, 0x16, 60);
                (*btm_cb.api.p_pin_callback)(p_bda, p_dev_rec->dev_class, p_dev_rec->sec_bd_name);
            }
        }
    } else {
        send_neg_reply = TRUE;
    }

    if (send_neg_reply) {
        BTM_TRACE_WARNING3("btm_sec_pin_code_request(): Pairing disabled:%d; PIN callback:%x, Dev Rec:%x!",
                           btm_cb.pairing_disabled, btm_cb.api.p_pin_callback, p_dev_rec);
        btsnd_hcic_pin_code_neg_reply(p_bda);
    }
}

void btm_sec_update_clock_offset(UINT16 handle, UINT16 clock_offset) {
    tBTM_SEC_DEV_REC *p_dev_rec;
    tBTM_INQ_INFO *p_inq_info;

    if ((p_dev_rec = btm_find_dev_by_handle(handle)) == NULL) {
        return;
    }

    clock_offset |= 0x8000;
    p_dev_rec->clock_offset = clock_offset;

    if ((p_inq_info = BTM_InqDbRead(p_dev_rec->bd_addr)) == NULL) {
        return;
    }

    p_inq_info->results.clock_offset = clock_offset;
}

static inline BOOLEAN btm_sec_are_all_trusted(UINT32 p_mask[]) {
    UINT32 trusted_inx;
    for (trusted_inx = 0; trusted_inx < 2; trusted_inx++) {
        if (p_mask[trusted_inx] != 0xFFFFFFFF) {
            return FALSE;
        }
    }
    return TRUE;
}

UINT8 btm_sec_execute_procedure(tBTM_SEC_DEV_REC *p_dev_rec) {
    void *p_lcb;

    BTM_TRACE_EVENT3("btm_sec_execute_procedure: Required:0x%x Flags:0x%x State:%d",
                     p_dev_rec->security_required, p_dev_rec->sec_flags, p_dev_rec->sec_state);

    if (p_dev_rec->sec_state != BTM_SEC_STATE_IDLE) {
        return BTM_CMD_STARTED;
    }

    if (p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE) {
        if ((p_lcb = l2cu_allocate_lcb(p_dev_rec->bd_addr)) == NULL) {
            if (lbl_8059d2e0[0] >= 2) {
                LogMsg_0(0x00080001, "L2CAP - no LCB for L2CA_conn_req");
            }
            return BTM_NO_RESOURCES;
        }
        if (!l2cu_create_conn(p_lcb)) {
            return BTM_NO_RESOURCES;
        }
        p_dev_rec->is_originator = TRUE;
        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) && p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE) {
        BTM_TRACE_EVENT0("Security Manager: Start get name");
        if (btm_sec_start_get_name(p_dev_rec)) {
            return BTM_CMD_STARTED;
        }
        p_dev_rec->sec_flags |= BTM_SEC_NAME_KNOWN;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_AUTHENTICATED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_AUTHENTICATE)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_AUTHENTICATE))) &&
        p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE) {
        BTM_TRACE_EVENT0("Security Manager: Start authentication");
        if (!btm_sec_start_authentication(p_dev_rec)) {
            return BTM_NO_RESOURCES;
        }
        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_ENCRYPTED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_ENCRYPT)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_ENCRYPT))) &&
        p_dev_rec->hci_handle != BTM_SEC_INVALID_HANDLE) {
        BTM_TRACE_EVENT0("Security Manager: Start encryption");
        if (!btm_sec_start_encryption(p_dev_rec)) {
            return BTM_NO_RESOURCES;
        }
        return BTM_CMD_STARTED;
    }

    if (!(p_dev_rec->sec_flags & BTM_SEC_AUTHORIZED) &&
        ((p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_OUT_AUTHORIZE)) ||
         (!p_dev_rec->is_originator && (p_dev_rec->security_required & BTM_SEC_IN_AUTHORIZE)))) {
        if (!btm_sec_are_all_trusted(p_dev_rec->trusted_mask) &&
            p_dev_rec->p_cur_service->service_id < BTM_SEC_MAX_SERVICE_ID &&
            !(p_dev_rec->trusted_mask[(UINT32)p_dev_rec->p_cur_service->service_id / 32] &
              (1UL << ((UINT32)p_dev_rec->p_cur_service->service_id % 32)))) {
            BTM_TRACE_EVENT0("Security Manager: Start authorization");
            return btm_sec_start_authorization(p_dev_rec);
        }
    }

    p_dev_rec->security_required &= (BTM_SEC_IN_USE | BTM_SEC_BONDING);

    BTM_TRACE_EVENT2("Security Manager: trusted:0x%04x%04x",
                     p_dev_rec->trusted_mask[1], p_dev_rec->trusted_mask[0]);
    BTM_TRACE_EVENT0("Security Manager: access granted");

    return BTM_SUCCESS;
}

static BOOLEAN btm_sec_start_get_name(tBTM_SEC_DEV_REC *p_dev_rec) {
    UINT8 tempstate = p_dev_rec->sec_state;

    p_dev_rec->sec_state = BTM_SEC_STATE_GETTING_NAME;

    if (btm_initiate_rem_name(p_dev_rec->bd_addr, NULL, 2, 30, NULL) != BTM_CMD_STARTED) {
        p_dev_rec->sec_state = tempstate;
        return FALSE;
    }
    return TRUE;
}

static BOOLEAN btm_sec_start_authentication(tBTM_SEC_DEV_REC *p_dev_rec) {
    p_dev_rec->sec_state = BTM_SEC_STATE_AUTHENTICATING;
    return btsnd_hcic_auth_request(p_dev_rec->hci_handle);
}

static BOOLEAN btm_sec_start_encryption(tBTM_SEC_DEV_REC *p_dev_rec) {
    if (!btsnd_hcic_set_conn_encrypt(p_dev_rec->hci_handle, TRUE)) {
        return FALSE;
    }
    p_dev_rec->sec_state = BTM_SEC_STATE_ENCRYPTING;
    return TRUE;
}

UINT8 btm_sec_start_authorization(tBTM_SEC_DEV_REC *p_dev_rec) {
    UINT8 result;
    UINT8 *p_service_name = NULL;
    UINT8 service_id;

    if ((p_dev_rec->sec_flags & BTM_SEC_NAME_KNOWN) ||
        p_dev_rec->hci_handle == BTM_SEC_INVALID_HANDLE) {
        if (!btm_cb.api.p_authorize_callback) {
            return BTM_MODE_UNSUPPORTED;
        }

        if (p_dev_rec->p_cur_service) {
            if (p_dev_rec->is_originator) {
                p_service_name = p_dev_rec->p_cur_service->orig_service_name;
            } else {
                p_service_name = p_dev_rec->p_cur_service->term_service_name;
            }
            service_id = p_dev_rec->p_cur_service->service_id;
        } else {
            service_id = 0;
        }

        p_dev_rec->sec_state = BTM_SEC_STATE_AUTHORIZING;
        result = (*btm_cb.api.p_authorize_callback)(p_dev_rec->bd_addr, p_dev_rec->dev_class,
                                                    p_dev_rec->sec_bd_name, p_service_name,
                                                    service_id, p_dev_rec->is_originator);

        if (result == BTM_SUCCESS) {
            p_dev_rec->sec_flags |= BTM_SEC_AUTHORIZED;
            p_dev_rec->sec_state = BTM_SEC_STATE_IDLE;
        }
        return result;
    }

    btm_sec_start_get_name(p_dev_rec);
    return BTM_CMD_STARTED;
}

static tBTM_SEC_SERV_REC *btm_sec_find_first_serv(UINT16 psm) {
    tBTM_SEC_SERV_REC *p_serv_rec = &btm_cb.sec_serv_rec[0];
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICES; i++, p_serv_rec++) {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) && p_serv_rec->psm == psm) {
            return p_serv_rec;
        }
    }
    return NULL;
}

static tBTM_SEC_SERV_REC *btm_sec_find_next_serv(tBTM_SEC_SERV_REC *p_cur) {
    tBTM_SEC_SERV_REC *p_serv_rec = &btm_cb.sec_serv_rec[0];
    BOOLEAN found = FALSE;
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICES; i++, p_serv_rec++) {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) && p_serv_rec->psm == p_cur->psm) {
            if (!found) {
                if (p_cur == p_serv_rec) {
                    found = TRUE;
                }
            } else {
                return p_serv_rec;
            }
        }
    }
    return NULL;
}

static tBTM_SEC_SERV_REC *btm_sec_find_mx_serv(UINT8 is_originator, UINT16 psm, UINT32 mx_proto_id, UINT32 mx_chan_id) {
    tBTM_SEC_SERV_REC *p_serv_rec = &btm_cb.sec_serv_rec[0];
    int i;

    for (i = 0; i < BTM_SEC_MAX_SERVICES; i++, p_serv_rec++) {
        if ((p_serv_rec->security_flags & BTM_SEC_IN_USE) &&
            p_serv_rec->psm == psm &&
            p_serv_rec->mx_proto_id == mx_proto_id &&
            ((is_originator && p_serv_rec->orig_mx_chan_id == mx_chan_id) ||
             (!is_originator && p_serv_rec->term_mx_chan_id == mx_chan_id))) {
            return p_serv_rec;
        }
    }
    return NULL;
}

static BOOLEAN btm_sec_is_trusted(tBTM_SEC_DEV_REC *p_dev_rec) {
    if (p_dev_rec->trusted_mask[0] == BTM_SEC_TRUST_ALL &&
        p_dev_rec->trusted_mask[1] == BTM_SEC_TRUST_ALL) {
        return TRUE;
    }
    return FALSE;
}

void btm_sec_collision_timeout(void) {
    UINT8 status;

    BTM_TRACE_EVENT0("btm_sec_collision_timeout()");
    btm_cb.sec_collision_tle.param = 0;

    status = btm_sec_execute_procedure(btm_cb.p_collided_dev_rec);

    if (status != BTM_CMD_STARTED) {
        if (btm_cb.p_collided_dev_rec->p_callback) {
            if (btm_cb.p_collided_dev_rec->is_originator &&
                btm_cb.p_collided_dev_rec->p_cur_service &&
                btm_cb.p_collided_dev_rec->p_cur_service->mx_proto_id == BTM_SEC_PROTO_RFCOMM) {
                btm_cb.p_collided_dev_rec->p_cur_service->orig_mx_chan_id = 0;
            }
            (*btm_cb.p_collided_dev_rec->p_callback)(btm_cb.p_collided_dev_rec->bd_addr,
                                                     btm_cb.p_collided_dev_rec->p_ref_data,
                                                     status);
            btm_cb.p_collided_dev_rec->p_callback = NULL;
        }
    }
}

UINT32 *btm_read_trusted_mask(BD_ADDR bd_addr) {
    tBTM_SEC_DEV_REC *p_dev_rec;

    if ((p_dev_rec = btm_find_dev(bd_addr)) != NULL) {
        return p_dev_rec->trusted_mask;
    }
    return NULL;
}
