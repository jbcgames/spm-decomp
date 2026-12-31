typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned char UINT8;
typedef signed char INT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

typedef UINT8 BD_ADDR[6];
typedef void (*tBTA_SYS_CONN_CBACK)(UINT8 status, UINT8 id, UINT8 app_id, BD_ADDR peer_addr);

typedef struct {
    u8 pad[0x80];
    tBTA_SYS_CONN_CBACK p_rm_cb;
    tBTA_SYS_CONN_CBACK p_pm_cb;
    tBTA_SYS_CONN_CBACK p_compress_cb;
} tBTA_SYS_CB;

extern tBTA_SYS_CB lbl_80599d78;

void bta_sys_rm_register(tBTA_SYS_CONN_CBACK p_cback);
void bta_sys_compress_register(tBTA_SYS_CONN_CBACK p_cback);
void bta_sys_pm_register(tBTA_SYS_CONN_CBACK p_cback);
void bta_sys_conn_open(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_sys_conn_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_sys_sco_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_sys_idle(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);
void bta_sys_busy(UINT8 id, UINT8 app_id, BD_ADDR peer_addr);

void bta_sys_rm_register(tBTA_SYS_CONN_CBACK p_cback) {
    lbl_80599d78.p_rm_cb = p_cback;
}

void bta_sys_compress_register(tBTA_SYS_CONN_CBACK p_cback) {
    lbl_80599d78.p_compress_cb = p_cback;
}

void bta_sys_pm_register(tBTA_SYS_CONN_CBACK p_cback) {
    lbl_80599d78.p_pm_cb = p_cback;
}

void bta_sys_conn_open(UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    if (lbl_80599d78.p_rm_cb) {
        lbl_80599d78.p_rm_cb(0, id, app_id, peer_addr);
    }
    if (lbl_80599d78.p_pm_cb) {
        lbl_80599d78.p_pm_cb(0, id, app_id, peer_addr);
    }
    if (lbl_80599d78.p_compress_cb) {
        lbl_80599d78.p_compress_cb(0, id, app_id, peer_addr);
    }
}

void bta_sys_conn_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    if (lbl_80599d78.p_rm_cb) {
        lbl_80599d78.p_rm_cb(1, id, app_id, peer_addr);
    }
    if (lbl_80599d78.p_pm_cb) {
        lbl_80599d78.p_pm_cb(1, id, app_id, peer_addr);
    }
    if (lbl_80599d78.p_compress_cb) {
        lbl_80599d78.p_compress_cb(1, id, app_id, peer_addr);
    }
}

void bta_sys_sco_close(UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    if (lbl_80599d78.p_pm_cb) {
        lbl_80599d78.p_pm_cb(5, id, app_id, peer_addr);
    }
}

void bta_sys_idle(UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    if (lbl_80599d78.p_pm_cb) {
        lbl_80599d78.p_pm_cb(6, id, app_id, peer_addr);
    }
}

void bta_sys_busy(UINT8 id, UINT8 app_id, BD_ADDR peer_addr) {
    if (lbl_80599d78.p_pm_cb) {
        lbl_80599d78.p_pm_cb(7, id, app_id, peer_addr);
    }
}
