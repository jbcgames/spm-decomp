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

typedef void (*tGAP_CALLBACK)(UINT16 event, void *p_data);

typedef struct {
    void *p_data;
    tGAP_CALLBACK gap_cback;
    tGAP_CALLBACK gap_inq_rslt_cback;
    UINT16 event;
    UINT8 index;
    BOOLEAN in_use;
} tGAP_INFO;

typedef struct {
    UINT16 status;
    UINT8 num_resp;
} tGAP_INQ_CMPL;

typedef struct {
    UINT8 status;
    UINT8 num_resp;
} tBTM_INQUIRY_CMPL;

typedef struct {
    UINT16 status;
    UINT16 length;
    char remote_bd_name[64];
} tBTM_REMOTE_DEV_NAME;

typedef struct {
    UINT16 pad;
    BD_ADDR remote_bd_addr;
} tBTM_INQ_INFO;

typedef struct {
    UINT16 status;
    BD_ADDR bd_addr;
    char devname[66];
} tGAP_FINDADDR_RESULTS;

typedef struct {
    tGAP_CALLBACK p_cback;
    tBTM_INQ_INFO *p_cur_inq;
    tGAP_FINDADDR_RESULTS results;
    BOOLEAN in_use;
} tGAP_FINDADDR_CB;

typedef struct {
    tGAP_INFO blk[2];
    u8 pad[8];
    UINT8 trace_level;
    u8 pad2[3];
    tGAP_FINDADDR_CB findaddr_cb;
} tGAP_CB;

extern tGAP_CB lbl_8059c9e0;

extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);
extern unsigned long strlen(const char *s);
extern int strncmp(const char *s1, const char *s2, unsigned long n);
extern void *memcpy(void *, const void *, unsigned long);
extern tBTM_INQ_INFO *BTM_InqDbFirst(void);
extern tBTM_INQ_INFO *BTM_InqDbNext(tBTM_INQ_INFO *p_cur);
extern UINT8 BTM_ReadRemoteDeviceName(BD_ADDR remote_bda, void (*p_cb)(void *));

void btm_cback(UINT16 index, void *p_data);
void gap_btm_cback0(void *p1);
void gap_btm_cback1(void *p1);
void gap_find_addr_name_cb(tBTM_REMOTE_DEV_NAME *p);
void gap_find_addr_inq_cb(tBTM_INQUIRY_CMPL *p);
UINT16 gap_convert_btm_status(UINT8 btm_status);

void btm_cback(UINT16 index, void *p_data) {
    tGAP_INFO *p_cb;
    tGAP_INQ_CMPL inq_cmpl;

    if (index >= 2) {
        return;
    }

    p_cb = &lbl_8059c9e0.blk[index];
    if (!p_cb->in_use) {
        return;
    }

    switch (p_cb->event) {
        case 2:
            inq_cmpl.num_resp = ((tBTM_INQUIRY_CMPL *)p_data)->num_resp;
            inq_cmpl.status = (UINT16)((((tBTM_INQUIRY_CMPL *)p_data)->status == 0) ? 0 : 0x114);
            p_data = &inq_cmpl;
            if (lbl_8059c9e0.trace_level >= 4) {
                LogMsg_2(0xE0003, "   GAP Inquiry Complete Event (Status 0x%04x, Result(s) %d)",
                         inq_cmpl.status, inq_cmpl.num_resp);
            }
            break;

        case 3:
            if (*(UINT16 *)p_data != 0) {
                if (lbl_8059c9e0.trace_level >= 4) {
                    LogMsg_1(0xE0003, "   GAP Discovery Complete Event(SDP Result: 0x%04x)", *(UINT16 *)p_data);
                }
            } else {
                if (lbl_8059c9e0.trace_level >= 4) {
                    LogMsg_0(0xE0003, "   GAP Discovery Successfully Completed");
                }
            }
            break;

        case 4:
            ((tBTM_REMOTE_DEV_NAME *)p_data)->status =
                gap_convert_btm_status((UINT8)((tBTM_REMOTE_DEV_NAME *)p_data)->status);
            if (lbl_8059c9e0.trace_level >= 4) {
                LogMsg_1(0xE0003, "   GAP Remote Name Complete Event (status 0x%04x)",
                         ((tBTM_REMOTE_DEV_NAME *)p_data)->status);
            }
            break;
    }

    if (p_cb->gap_cback) {
        p_cb->gap_cback(p_cb->event, p_data);
    }

    if (p_cb) {
        p_cb->gap_cback = NULL;
        p_cb->in_use = FALSE;
    }
}

void gap_btm_cback0(void *p1) {
    btm_cback(0, p1);
}

void gap_btm_cback1(void *p1) {
    btm_cback(1, p1);
}

void gap_find_addr_name_cb(tBTM_REMOTE_DEV_NAME *p) {
    tGAP_FINDADDR_CB *p_cb = &lbl_8059c9e0.findaddr_cb;
    tGAP_FINDADDR_RESULTS *p_result = &p_cb->results;

    if (p_cb->in_use) {
        if (p->status == 0) {
            if (lbl_8059c9e0.trace_level >= 4) {
                LogMsg_2(0xE0003, "   GAP: FindAddrByName Rem Name Cmpl Evt (Status 0x%04x, Name [%s])",
                         p->status, (UINT32)p->remote_bd_name);
            }

            if (!strncmp((char *)p_result->devname, (char *)p->remote_bd_name, strlen((char *)p_result->devname))) {
                memcpy(p_result->bd_addr, p_cb->p_cur_inq->remote_bd_addr, 6);
                p_result->status = 0;
            } else {
                if ((p_cb->p_cur_inq = BTM_InqDbNext(p_cb->p_cur_inq)) != NULL) {
                    if (BTM_ReadRemoteDeviceName(p_cb->p_cur_inq->remote_bd_addr,
                                                 (void (*)(void *))gap_find_addr_name_cb) == 1) {
                        return;
                    } else {
                        p_result->status = gap_convert_btm_status((UINT8)p->status);
                    }
                } else {
                    p_result->status = 0x102;
                }
            }
        } else {
            if (lbl_8059c9e0.trace_level >= 4) {
                LogMsg_1(0xE0003, "   GAP: FindAddrByName Rem Name Cmpl Evt (Status 0x%04x)", p->status);
            }
            p_result->status = gap_convert_btm_status((UINT8)p->status);
        }

        if (p_cb->p_cback) {
            p_cb->p_cback(5, p_result);
        }

        p_cb->in_use = FALSE;
        p_cb->p_cback = NULL;
    }
}

void gap_find_addr_inq_cb(tBTM_INQUIRY_CMPL *p) {
    tGAP_FINDADDR_CB *p_cb = &lbl_8059c9e0.findaddr_cb;
    tGAP_FINDADDR_RESULTS *p_result = &p_cb->results;

    if (p_cb->in_use) {
        if (lbl_8059c9e0.trace_level >= 4) {
            LogMsg_2(0xE0003, "   GAP: FindAddrByName Inq Cmpl Evt (Status 0x%04x, Result(s) %d)",
                     p->status, p->num_resp);
        }

        if (p->status == 0) {
            p_result->status = 0x111;
            if ((p_cb->p_cur_inq = BTM_InqDbFirst()) != NULL) {
                if (BTM_ReadRemoteDeviceName(p_cb->p_cur_inq->remote_bd_addr,
                                             (void (*)(void *))gap_find_addr_name_cb) == 1) {
                    return;
                } else {
                    p_result->status = gap_convert_btm_status(p->status);
                }
            } else {
                p_result->status = 0x102;
            }
        } else {
            p_result->status = gap_convert_btm_status(p->status);
        }

        if (p_cb->p_cback) {
            p_cb->p_cback(5, p_result);
        }

        p_cb->in_use = FALSE;
        p_cb->p_cback = NULL;
    }
}

UINT16 gap_convert_btm_status(UINT8 btm_status) {
    switch (btm_status) {
        case 0:
            return 0;
        case 1:
            return 0x10B;
        case 2:
            return 0x103;
        case 4:
        case 5:
            return 0x109;
        case 6:
            return 0x10C;
        case 7:
            return 0x10D;
        case 8:
            return 0x115;
        default:
            return 0x114;
    }
}
