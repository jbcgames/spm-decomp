typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char INT8;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef int INT32;
typedef unsigned int UINT32;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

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
    INT32 devId;
    UINT8 pad_04[0x0C];
    UINT8 ep_bulk_out;
    UINT8 ep_bulk_in;
    UINT8 ep_intr_in;
    UINT8 ep_ctrl;
    UINT32 vid;
    UINT32 pid;
    UINT8 hci_cmd_usb_pool_id;
    UINT8 hci_acl_usb_pool_id;
    UINT8 pad_1E[2];
    void (*p_cback)(UINT8 event, INT8 status);
    void *p_reg_cback;
    UINT8 trace_enabled;
    UINT8 usb_state;
    UINT8 pad_2A;
    UINT8 intr_read_pending;
    BUFFER_Q bulk_tx_q;
    UINT8 bulk_writes_outstanding;
    UINT8 pad_39[3];
    BUFFER_Q ctrl_tx_q;
    UINT8 ctrl_writes_outstanding;
    UINT8 pad_49[3];
} tUUSB_CB;

extern tUUSB_CB lbl_80596480;
extern UINT8 lbl_805964e0[0x1000];
extern UINT8 lbl_805974e0[0x1000];

extern UINT8 lbl_805af030;
extern UINT8 lbl_805af031;
extern UINT32 lbl_805af034;
extern UINT32 lbl_805af038;
extern UINT8 lbl_805af03c;
extern UINT32 lbl_805af040;
extern UINT32 lbl_805af044;
extern INT32 lbl_805ae508;
extern INT32 lbl_805ae50c;

extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern void OSReport(const char *fmt, ...);
extern void OSSwitchFiberEx(UINT32 arg0, UINT32 arg1, UINT32 arg2, UINT32 arg3,
                            UINT32 pc, UINT32 sp);
extern void GKI_disable(void);
extern void GKI_enable(void);
extern void GKI_freebuf(void *p_buf);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern UINT16 GKI_get_buf_size(void *p_buf);
extern UINT8 GKI_create_pool(UINT16 size, UINT16 count, UINT8 perm, void *p_mem_pool);
extern void GKI_delete_pool(UINT8 pool_id);
extern void GKI_init_q(BUFFER_Q *p_q);
extern void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
extern void GKI_enqueue_head(BUFFER_Q *p_q, void *p_buf);
extern void *GKI_dequeue(BUFFER_Q *p_q);
extern INT32 IPCCltInit(void);
extern INT32 IUSB_OpenLib(void);
extern INT32 IUSB_CloseLib(void);
extern INT32 IUSB_OpenDeviceIds(const char *dev, UINT16 vid, UINT16 pid, INT32 *fd);
extern INT32 IUSB_CloseDeviceAsync(INT32 fd, void (*cb)(INT32, void *), void *arg);
extern INT32 IUSB_ReadBlkMsgAsync(INT32 fd, UINT32 ep, UINT32 len, void *buf,
                                  void (*cb)(INT32, void *), void *arg);
extern INT32 IUSB_ReadIntrMsgAsync(INT32 fd, UINT32 ep, UINT32 len, void *buf,
                                   void (*cb)(INT32, void *), void *arg);
extern INT32 IUSB_WriteCtrlMsgAsync(INT32 fd, UINT8 reqType, UINT8 req, UINT16 val, UINT16 idx,
                                    UINT16 len, void *buf, void (*cb)(INT32, void *), void *arg);
extern INT32 IUSB_WriteBlkMsgAsync(INT32 fd, UINT32 ep, UINT32 len, void *buf,
                                   void (*cb)(INT32, void *), void *arg);
extern void bta_ci_hci_msg_handler(void *p_buf);
extern BT_HDR *l2cap_link_chk_pkt_start(BT_HDR *p_buf);
extern BOOLEAN l2cap_link_chk_pkt_end(void);

void uusb_CloseDeviceCB(INT32 err, void *arg);
void uusb_ReadIntrDataCB(INT32 err, void *arg);
void uusb_ReadBulkDataCB(INT32 err, void *arg);
void uusb_issue_bulk_read(void);
void uusb_issue_intr_read(void);
void uusb_WriteCtrlDataCB(INT32 err, void *arg);
void uusb_WriteBulkDataCB(INT32 err, void *arg);
INT32 uusb_get_devId(UINT32 vid, UINT32 pid);
void UUSB_Register(void *p_cback);
void UUSB_Open(void *p_open, void (*p_cback)(UINT8, INT8));
UINT16 UUSB_Read(UINT8 ep, UINT8 *p_buf, UINT16 len);
UINT16 UUSB_Write(INT32 ep, UINT8 *p_buf, UINT16 len, void *p_orig_buf);
void UUSB_Close(void);
void UUSB_Unregister(void);

void uusb_CloseDeviceCB(INT32 err, void *arg) {
    (void)arg;

    lbl_80596480.devId = 0;
    lbl_80596480.ep_bulk_out = 0;
    lbl_80596480.ep_bulk_in = 0;
    lbl_80596480.ep_intr_in = 0;
    lbl_80596480.ep_ctrl = 0;
    lbl_805af030 = 0;

    IUSB_CloseLib();

    GKI_disable();
    lbl_80596480.trace_enabled = 0;
    lbl_80596480.usb_state = 5;
    lbl_805af031 = 0;
    GKI_enable();

    if (lbl_80596480.p_cback != NULL) {
        lbl_80596480.p_cback(4, (INT8)err);
    }
}

void uusb_ReadIntrDataCB(INT32 err, void *arg) {
    BT_HDR *p_dst;
    BT_HDR *p_buf = (BT_HDR *)arg;
    UINT32 cp_len;
    UINT8 *p;
    INT32 i;

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: uusb_ReadIntrDataCB called\n");
    }

    lbl_80596480.intr_read_pending = 0;

    if (lbl_80596480.usb_state != 2) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_ReadIntrDataCB: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ************\n* uusb_ReadIntrDataCB(): usb_state != UUSB_PPC_OPENED_ST - stop reading\n************\n");
        }
        GKI_freebuf(p_buf);
        GKI_delete_pool(lbl_80596480.hci_cmd_usb_pool_id);
        lbl_80596480.hci_cmd_usb_pool_id = 0xFF;
        return;
    }

    if (p_buf != NULL) {
        if (err <= 0) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: uusb_ReadIntrDataCB(): Got Error code %d\n", err);
            }
            GKI_freebuf(p_buf);
        } else {
            p_dst = (BT_HDR *)GKI_getpoolbuf(2);
            if (p_dst == NULL) {
                GKI_freebuf(p_buf);
            } else {
                p_buf->len = (UINT16)err;
                p_buf->event = 0x1000;
                cp_len = (UINT32)(p_buf->len + p_buf->offset + sizeof(BT_HDR));
                cp_len = (cp_len & ~3U) + 4;
                memcpy(p_dst, p_buf, cp_len);

                if (lbl_80596480.trace_enabled) {
                    OSReport("HCISU_LOG: uusb_ReadIntrDataCB: len(%d) offset (%d) cp_len(%d) data = ",
                             p_dst->len, p_dst->offset, cp_len);
                }

                p = (UINT8 *)(p_dst + 1) + p_dst->offset;
                for (i = 0; i < err; i++, p++) {
                    if (lbl_80596480.trace_enabled) {
                        OSReport("%02x ", *p);
                    }
                }
                if (lbl_80596480.trace_enabled) {
                    OSReport("\n");
                }

                OSSwitchFiberEx((UINT32)p_dst, 0, 0, 0, (UINT32)bta_ci_hci_msg_handler,
                                (UINT32)(lbl_805964e0 + sizeof(lbl_805964e0)));
                GKI_freebuf(p_buf);
            }
        }
    }

    uusb_issue_intr_read();
}

void uusb_ReadBulkDataCB(INT32 err, void *arg) {
    BT_HDR *p_dst;
    BT_HDR *p_buf = (BT_HDR *)arg;
    UINT32 cp_len;
    UINT8 *p;
    INT32 i;

    if (lbl_80596480.usb_state != 2) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_readBulkDataCB: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ****\n* uusb_readBulkDataCB(): usb_state != UUSB_PPC_OPENED_ST - stop reading\n****\n");
        }
        GKI_freebuf(p_buf);
        GKI_delete_pool(lbl_80596480.hci_acl_usb_pool_id);
        lbl_80596480.hci_acl_usb_pool_id = 0xFF;
        return;
    }

    if (err <= 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_ReadBulkDataCB(): Got Error code %d\n", err);
        }
        GKI_freebuf(p_buf);
    } else {
        p_buf->len = (UINT16)err;
        p_dst = (BT_HDR *)GKI_getpoolbuf(3);
        if (p_dst == NULL) {
            GKI_freebuf(p_buf);
        } else {
            cp_len = (UINT32)(p_buf->len + p_buf->offset + sizeof(BT_HDR));
            cp_len = (cp_len & ~3U) + 4;
            memcpy(p_dst, p_buf, cp_len);

            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_LOG: uusb_ReadBulkDataCB: len(%d) offset(%d) cp_len(%d) data = ",
                         p_dst->len, p_dst->offset, cp_len);
            }

            p = (UINT8 *)(p_dst + 1) + p_dst->offset;
            for (i = 0; i < p_dst->len; i++, p++) {
                if (lbl_80596480.trace_enabled) {
                    OSReport("%02x ", *p);
                }
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("\n");
            }

            if ((p_dst = l2cap_link_chk_pkt_start(p_dst)) != NULL && l2cap_link_chk_pkt_end()) {
                OSSwitchFiberEx((UINT32)p_dst, 0, 0, 0, (UINT32)bta_ci_hci_msg_handler,
                                (UINT32)(lbl_805974e0 + sizeof(lbl_805974e0)));
            }
            GKI_freebuf(p_buf);
        }
    }

    uusb_issue_bulk_read();
}

void uusb_issue_bulk_read(void) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    INT32 err;

    while (TRUE) {
        p_buf = (BT_HDR *)GKI_getpoolbuf(lbl_80596480.hci_acl_usb_pool_id);
        if (p_buf != NULL) {
            break;
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ****\n* uusb_issue_bulk_read(): unable to get buffer - try again\n****\n");
        }
    }

    p_buf->event = 0x1100;
    p_buf->len = 0;
    p_data = (UINT8 *)(((UINT32)(p_buf + 1) + 31) & ~31U);
    p_buf->offset = (UINT16)(p_data - (UINT8 *)(p_buf + 1));

    err = IUSB_ReadBlkMsgAsync(
        lbl_80596480.devId, lbl_80596480.ep_bulk_in,
        (UINT32)(GKI_get_buf_size(p_buf) - sizeof(BT_HDR) - 32 - p_buf->offset),
        p_data, uusb_ReadBulkDataCB, p_buf);

    if (err != 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_issue_bulk_read: IUSB_ReadBlkMsgAsync failed with err = %d\n", err);
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ****\n* uusb_issue_bulk_read: IUSB_ReadBlkMsgAsync failed with err = %d\n****\n", err);
        }
        GKI_freebuf(p_buf);
    }
}

void uusb_issue_intr_read(void) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    INT32 err;

    while (TRUE) {
        p_buf = (BT_HDR *)GKI_getpoolbuf(lbl_80596480.hci_cmd_usb_pool_id);
        if (p_buf != NULL) {
            break;
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ****\n* uusb_issue_intr_read(): unable to get buffer - try again\n****\n");
        }
    }

    p_buf->event = 0x1000;
    p_buf->len = 0;
    p_data = (UINT8 *)(((UINT32)(p_buf + 1) + 31) & ~31U);
    p_buf->offset = (UINT16)(p_data - (UINT8 *)(p_buf + 1));

    err = IUSB_ReadIntrMsgAsync(
        lbl_80596480.devId, lbl_80596480.ep_intr_in,
        (UINT32)(GKI_get_buf_size(p_buf) - sizeof(BT_HDR) - 32 - p_buf->offset),
        p_data, uusb_ReadIntrDataCB, p_buf);

    if (err != 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: IUSB_ReadIntrMsgAsync failed with err = %d\n", err);
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ****\n* uusb_issue_intr_read(): IUSB_ReadIntrMsgAsync failed with err = %d\n****\n", err);
        }
        GKI_freebuf(p_buf);
    }

    lbl_80596480.intr_read_pending = 1;
}

void uusb_WriteCtrlDataCB(INT32 err, void *arg) {
    BT_HDR *p_buf;

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: uusb_WriteCtrlDataCB called with err = %d\n", err);
    }

    if (err < 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_WriteCtrlDataCB(): Got error (%d)\n", err);
        }
    }

    if (arg != NULL) {
        GKI_freebuf(arg);
        GKI_disable();
        lbl_80596480.ctrl_writes_outstanding--;
        GKI_enable();
    }

    if (lbl_80596480.ctrl_writes_outstanding < 5 && lbl_80596480.ctrl_tx_q.count != 0) {
        p_buf = (BT_HDR *)GKI_dequeue(&lbl_80596480.ctrl_tx_q);
        if (IUSB_WriteCtrlMsgAsync(lbl_80596480.devId, 0x20, 0, 0, 0, p_buf->len,
                                   (UINT8 *)(p_buf + 1) + p_buf->offset,
                                   uusb_WriteCtrlDataCB, p_buf) < 0) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: uusb_WriteCtrlDataCB(): error - unable to write data packet\n");
            }
            GKI_enqueue_head(&lbl_80596480.ctrl_tx_q, p_buf);
        } else {
            GKI_disable();
            lbl_80596480.ctrl_writes_outstanding++;
            GKI_enable();
        }
    }
}

void uusb_WriteBulkDataCB(INT32 err, void *arg) {
    BT_HDR *p_buf;

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: uusb_WriteBulkDataCB called with err = %d\n", err);
    }

    if (err < 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: uusb_WriteBulkDataCB(): Got error (%d)\n", err);
        }
    }

    if (arg != NULL) {
        GKI_freebuf(arg);
        GKI_disable();
        lbl_80596480.bulk_writes_outstanding--;
        GKI_enable();
    }

    if (lbl_80596480.bulk_writes_outstanding < 5 && lbl_80596480.bulk_tx_q.count != 0) {
        p_buf = (BT_HDR *)GKI_dequeue(&lbl_80596480.bulk_tx_q);
        if (IUSB_WriteBlkMsgAsync(lbl_80596480.devId, lbl_80596480.ep_bulk_out, p_buf->len,
                                  (UINT8 *)(p_buf + 1) + p_buf->offset,
                                  uusb_WriteBulkDataCB, p_buf) < 0) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: uusb_WriteBulkDataCB(): error - unable to write data packet\n");
            }
            GKI_enqueue_head(&lbl_80596480.bulk_tx_q, p_buf);
        } else {
            GKI_disable();
            lbl_80596480.bulk_writes_outstanding++;
            GKI_enable();
        }
    }
}

INT32 uusb_get_devId(UINT32 vid, UINT32 pid) {
    INT32 err;

    if (lbl_805af038 == 1) {
        if (lbl_805af034 == 0) {
            err = IUSB_OpenDeviceIds("oh0", (UINT16)vid, (UINT16)pid, &lbl_80596480.devId);
        } else if (lbl_805af034 == 1) {
            err = IUSB_OpenDeviceIds("oh1", (UINT16)vid, (UINT16)pid, &lbl_80596480.devId);
        }
    } else {
        err = IUSB_OpenDeviceIds("oh1", (UINT16)vid, (UINT16)pid, &lbl_80596480.devId);
    }

    if (err < 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: ERROR from IUSB_OpenDeviceIds (%d) : Device (vendor 0x%x product 0x%x) not found\n",
                     err, 0x057E, 0x0305);
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: No suitable Bluetooth Device was found. Exiting...\n");
        }
    } else {
        lbl_805ae50c = err;
    }

    return err;
}

void UUSB_Register(void *p_cback) {
    memset(&lbl_80596480, 0, sizeof(tUUSB_CB));

    GKI_disable();
    lbl_80596480.usb_state = 5;
    GKI_enable();

    if (!lbl_805af031) {
        lbl_80596480.trace_enabled = 0;
        lbl_805af031 = 1;
    }

    if (IPCCltInit() != 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: UUSB_Register: ERROR - failed IPCCltInit\n");
        }
        return;
    }

    if (IUSB_OpenLib() != 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: UUSB_Register: ERROR - failed IUSB_OpenLib\n");
        }
        return;
    }

    lbl_80596480.p_reg_cback = p_cback;
    if (lbl_805af03c == 1) {
        lbl_80596480.vid = lbl_805af040;
        lbl_80596480.pid = lbl_805af044;
    } else {
        lbl_80596480.vid = 0x057E;
        lbl_80596480.pid = 0x0305;
    }

    lbl_80596480.ep_bulk_out = 0;
    lbl_80596480.ep_bulk_in = 0;
    lbl_80596480.ep_intr_in = 0;
    lbl_80596480.ep_ctrl = 0;

    if (uusb_get_devId(lbl_80596480.vid, lbl_80596480.pid) < 0) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: UUSB_Register: Error returned from get_devId()\n");
        }
        return;
    }

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: UUSB_Register: uusb_get_dev_id returned with usb.devId = %d\n",
                 lbl_80596480.devId);
    }

    lbl_80596480.ep_bulk_out = 0x02;
    lbl_80596480.ep_bulk_in = 0x82;
    lbl_80596480.ep_intr_in = 0x81;
    lbl_80596480.ep_ctrl = 0x00;

    GKI_init_q(&lbl_80596480.bulk_tx_q);
    lbl_80596480.bulk_writes_outstanding = 0;
    GKI_init_q(&lbl_80596480.ctrl_tx_q);
    lbl_80596480.ctrl_writes_outstanding = 0;

    lbl_80596480.hci_cmd_usb_pool_id = GKI_create_pool(0x294, 0x2D, 1, NULL);
    lbl_80596480.hci_acl_usb_pool_id = GKI_create_pool(0x708, 0x1E, 1, NULL);

    if ((lbl_80596480.hci_cmd_usb_pool_id == 0xFF) || (lbl_80596480.hci_acl_usb_pool_id == 0xFF)) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_LOG: UUSB_Register: Unable to create memory pools\n");
        }
        return;
    }

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: UUSB_Register: hci_cmd_usb_pool_id (%d) hci_acl_usb_pool_id(%d)\n", lbl_80596480.hci_cmd_usb_pool_id, lbl_80596480.hci_acl_usb_pool_id);
    }

    GKI_disable();
    lbl_80596480.usb_state = 4;
    GKI_enable();

    lbl_805ae508 = 1;
}

void UUSB_Open(void *p_open, void (*p_cback)(UINT8, INT8)) {
    (void)p_open;

    if (lbl_80596480.usb_state != 4) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_LOG: UUSB_Open: USB is not in registered state, unable to open\n");
        }
        return;
    }

    if (lbl_80596480.hci_cmd_usb_pool_id == 0xFF || lbl_80596480.hci_acl_usb_pool_id == 0xFF) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_LOG: UUSB_Open: USB Buffer Pool's Invalid\n");
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_LOG: UUSB_Open: hci_cmd_usb_pool_id = %d\n",
                     lbl_80596480.hci_cmd_usb_pool_id);
        }
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_LOG: UUSB_Open: hci_acl_usb_pool_id = %d\n",
                     lbl_80596480.hci_acl_usb_pool_id);
        }
        return;
    }

    GKI_disable();
    lbl_80596480.p_cback = p_cback;
    lbl_80596480.usb_state = 2;
    GKI_enable();

    uusb_issue_intr_read();
    uusb_issue_bulk_read();

    lbl_805ae508 = 0;
}

UINT16 UUSB_Read(UINT8 ep, UINT8 *p_buf, UINT16 len) {
    (void)ep;
    (void)p_buf;
    (void)len;
    return 0;
}

UINT16 UUSB_Write(INT32 ep, UINT8 *p_buf, UINT16 len, void *p_orig_buf) {
    INT32 err = 0;
    BT_HDR *p_tx;
    UINT8 *p_data;
    UINT16 i;

    if (lbl_80596480.usb_state != 2) {
        if (lbl_80596480.trace_enabled) {
            OSReport("HCISU_ERR: UUSB_Write: usb_state != UUSB_PPC_OPENED_ST\n");
        }
        return 0;
    }

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: buffer size = %d\n", GKI_get_buf_size(p_orig_buf) - sizeof(BT_HDR));
    }

    if (lbl_80596480.trace_enabled) {
        OSReport("HCISU_LOG: UUSB_Write: ep(%d) len(%d) data = ", ep, len);
    }

    for (i = 0; i < len; i++) {
        if (lbl_80596480.trace_enabled) {
            OSReport("%02x ", p_buf[i]);
        }
    }

    if (lbl_80596480.trace_enabled) {
        OSReport("\n");
    }

    switch (ep) {
    case 0:
        p_tx = (BT_HDR *)GKI_getpoolbuf(lbl_80596480.hci_cmd_usb_pool_id);
        if (p_tx == NULL) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: UUSB_Write: Unable to get buffer from hci_cmd_usb_pool\n");
            }
            return 0;
        }
        p_tx->len = len;
        p_data = (UINT8 *)(((UINT32)(p_tx + 1) + 31) & ~31U);
        p_tx->offset = (UINT16)(p_data - (UINT8 *)(p_tx + 1));
        memcpy(p_data, p_buf, len);

        if (lbl_80596480.ctrl_writes_outstanding < 5 && lbl_80596480.ctrl_tx_q.count == 0) {
            err = IUSB_WriteCtrlMsgAsync(lbl_80596480.devId, 0x20, 0, 0, 0, len, p_data,
                                         uusb_WriteCtrlDataCB, p_tx);
        } else {
            GKI_enqueue(&lbl_80596480.ctrl_tx_q, p_tx);
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: UUSB_WRITE(): Ctrl Queue count =  %d\n",
                         lbl_80596480.ctrl_tx_q.count);
            }
            return 0;
        }

        if (err != 0) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error...  (%d), writes outstanding (%d)\n",
                         err, lbl_80596480.ctrl_writes_outstanding);
            }
            if (err != -22) {
                if (lbl_80596480.trace_enabled) {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error... IOS_ERROR_FAIL_ALLOC  (%d), writes outstanding (%d)\n",
                             err, lbl_80596480.bulk_writes_outstanding);
                }
            }
            if (err == -8) {
                if (lbl_80596480.trace_enabled) {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteCtrlMsgAsync error... IOS_ERROR_QFULL  (%d), writes outstanding (%d)\n",
                             err, lbl_80596480.bulk_writes_outstanding);
                }
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            GKI_freebuf(p_tx);
        } else {
            GKI_disable();
            lbl_80596480.ctrl_writes_outstanding++;
            GKI_enable();
        }
        break;

    case 1:
        break;
    case 2:
        p_tx = (BT_HDR *)GKI_getpoolbuf(lbl_80596480.hci_acl_usb_pool_id);
        if (p_tx == NULL) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: UUSB_Write: Unable to get buffer from hci_acl_usb_pool\n");
            }
            return 0;
        }
        p_tx->len = len;
        p_data = (UINT8 *)(((UINT32)(p_tx + 1) + 31) & ~31U);
        p_tx->offset = (UINT16)(p_data - (UINT8 *)(p_tx + 1));
        memcpy(p_data, p_buf, len);

        if (len > 0xBE) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: UUSB_Write - writing mem data\n");
            }
        }

        if (lbl_80596480.bulk_writes_outstanding < 5 && lbl_80596480.bulk_tx_q.count == 0) {
            err = IUSB_WriteBlkMsgAsync(lbl_80596480.devId, lbl_80596480.ep_bulk_out, len, p_data,
                                        uusb_WriteBulkDataCB, p_tx);
        } else {
            GKI_enqueue(&lbl_80596480.bulk_tx_q, p_tx);
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: UUSB_WRITE(): Bulk Queue count =  %d\n",
                         lbl_80596480.bulk_tx_q.count);
            }
            return 0;
        }

        if (err != 0) {
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error...  (%d), writes outstanding (%d)\n",
                         err, lbl_80596480.bulk_writes_outstanding);
            }
            if (err != -22) {
                if (lbl_80596480.trace_enabled) {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error... IOS_ERROR_FAIL_ALLOC  (%d), writes outstanding (%d)\n",
                             err, lbl_80596480.bulk_writes_outstanding);
                }
            }
            if (err == -8) {
                if (lbl_80596480.trace_enabled) {
                    OSReport("HCISU_ERR: * UUSB_Write(): IUSB_WriteBlkMsgAsync error... IOS_ERROR_QFULL  (%d), writes outstanding (%d)\n",
                             err, lbl_80596480.bulk_writes_outstanding);
                }
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            if (lbl_80596480.trace_enabled) {
                OSReport("HCISU_ERR: *************************************************************************************\n");
            }
            GKI_freebuf(p_tx);
        } else {
            GKI_disable();
            lbl_80596480.bulk_writes_outstanding++;
            GKI_enable();
        }
        break;
    case 3:
        break;
    default:
        break;
    }

    return (UINT16)err;
}

void UUSB_Close(void) {
    GKI_disable();
    lbl_80596480.usb_state = 0;
    GKI_enable();

    if (lbl_80596480.bulk_tx_q.count != 0) {
        while (lbl_80596480.bulk_tx_q.count != 0) {
            GKI_freebuf(GKI_dequeue(&lbl_80596480.bulk_tx_q));
        }
    }

    if (lbl_80596480.ctrl_tx_q.count != 0) {
        while (lbl_80596480.ctrl_tx_q.count != 0) {
            GKI_freebuf(GKI_dequeue(&lbl_80596480.ctrl_tx_q));
        }
    }

    IUSB_CloseDeviceAsync(lbl_80596480.devId, uusb_CloseDeviceCB, NULL);
}

void UUSB_Unregister(void) {
    IUSB_CloseLib();

    GKI_disable();
    lbl_80596480.usb_state = 5;
    lbl_80596480.trace_enabled = 0;
    lbl_805af031 = 0;
    GKI_enable();
}
