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
    UINT8 pad0[0x68];
    UINT16 lcid;
    UINT8 pad1[3];
    BOOLEAN is_initiator;
    UINT8 pad2[4];
    UINT8 flow;
} tRFC_MCB;

typedef struct {
    UINT8 dlci;
    UINT8 type;
    UINT8 cr;
    UINT8 ea;
    UINT8 pf;
    UINT8 credit;
} MX_FRAME;

typedef struct {
    UINT8 modem_signal;
    UINT8 break_signal;
    UINT8 discard_buffers;
    UINT8 break_signal_seq;
    BOOLEAN fc;
} tPORT_CTRL;

typedef struct {
    UINT8 baud_rate;
    UINT8 byte_size;
    UINT8 stop_bits;
    UINT8 parity;
    UINT8 parity_type;
    UINT8 fc_type;
    UINT8 xon_char;
    UINT8 xoff_char;
    UINT8 pad;
} tPORT_STATE;

typedef struct {
    UINT8 pad0[0x0B];
    UINT8 cfg_rx_flow;
    UINT8 pad1[0x414 - 0x0C];
    UINT8 trace_level;
} tRFC_CB;

extern tRFC_CB rfc_cb;

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern UINT8 rfc_calc_fcs(UINT16 len, UINT8 *p);
extern BOOLEAN rfc_check_fcs(UINT16 len, UINT8 *p, UINT8 received_fcs);
extern void rfc_check_send_cmd(tRFC_MCB *p_mcb, BT_HDR *p_buf);
extern int L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

#define RFCOMM_CMD_POOL_ID 2
#define L2CAP_MIN_OFFSET 9
#define RFCOMM_MIN_OFFSET 5
#define RFCOMM_CR(is_init, is_cmd) (((is_init) && (is_cmd)) || (!(is_init) && !(is_cmd)))
#define RFCOMM_FRAME_IS_CMD(is_init, cr) (((is_init) && !(cr)) || (!(is_init) && (cr)))
#define RFCOMM_FRAME_IS_RSP(is_init, cr) (((is_init) && (cr)) || (!(is_init) && !(cr)))
#define RFCOMM_VALID_DLCI(dlci) (((dlci) == 0) || (((dlci) >= 2) && ((dlci) <= 61)))
#define RFCOMM_TRACE_ERROR0(m)         { if (rfc_cb.trace_level >= 1) LogMsg_0(0x00090000, m); }
#define RFCOMM_TRACE_ERROR1(m, p1)     { if (rfc_cb.trace_level >= 1) LogMsg_1(0x00090000, m, (UINT32)(p1)); }
#define RFCOMM_TRACE_ERROR2(m, p1, p2) { if (rfc_cb.trace_level >= 1) LogMsg_2(0x00090000, m, (UINT32)(p1), (UINT32)(p2)); }

void rfc_send_sabme(tRFC_MCB *p_mcb, UINT8 dlci);
void rfc_send_ua(tRFC_MCB *p_mcb, UINT8 dlci);
void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf);
void rfc_send_disc(tRFC_MCB *p_mcb, UINT8 dlci);
void rfc_send_buf_uih(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf);
void rfc_send_pn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT16 mtu, UINT8 cl, UINT8 k);
void rfc_send_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command);
void rfc_send_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command);
void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_CTRL *p_pars);
void rfc_send_rls(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT8 status);
void rfc_send_rpn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_STATE *p_settings, UINT16 mask);
void rfc_send_test(tRFC_MCB *p_mcb, BOOLEAN is_command, BT_HDR *p_buf);
void rfc_send_credit(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 credit);
UINT8 rfc_parse_data(tRFC_MCB *p_mcb, MX_FRAME *p_frame, BT_HDR *p_buf);

void rfc_send_sabme(tRFC_MCB *p_mcb, UINT8 dlci) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 1) << 1);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = 0x3F;
    *p_data++ = 1;
    *p_data = rfc_calc_fcs(3, (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET);

    p_buf->len = 4;

    rfc_check_send_cmd(p_mcb, p_buf);
}

void rfc_send_ua(tRFC_MCB *p_mcb, UINT8 dlci) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 0) << 1);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = 0x73;
    *p_data++ = 1;
    *p_data = rfc_calc_fcs(3, (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET);

    p_buf->len = 4;

    rfc_check_send_cmd(p_mcb, p_buf);
}

void rfc_send_dm(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN pf) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 0) << 1);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = (UINT8)(0x0F | (pf ? 0x10 : 0));
    *p_data++ = 1;
    *p_data = rfc_calc_fcs(3, (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET);

    p_buf->len = 4;

    rfc_check_send_cmd(p_mcb, p_buf);
}

void rfc_send_disc(tRFC_MCB *p_mcb, UINT8 dlci) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 1) << 1);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_data = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = 0x53;
    *p_data++ = 1;
    *p_data = rfc_calc_fcs(3, (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET);

    p_buf->len = 4;

    rfc_check_send_cmd(p_mcb, p_buf);
}

void rfc_send_buf_uih(tRFC_MCB *p_mcb, UINT8 dlci, BT_HDR *p_buf) {
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 1) << 1);
    UINT8 credits;

    p_buf->offset -= 3;
    if (p_buf->len > 127)
        p_buf->offset--;

    if (dlci)
        credits = (UINT8)p_buf->layer_specific;
    else
        credits = 0;

    if (credits)
        p_buf->offset--;

    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = (UINT8)(0xEF | (credits ? 0x10 : 0));

    if (p_buf->len <= 127) {
        *p_data++ = (UINT8)(1 | (p_buf->len << 1));
        p_buf->len += 3;
    } else {
        *p_data++ = (UINT8)((p_buf->len & 0x7F) << 1);
        *p_data++ = (UINT8)(p_buf->len >> 7);
        p_buf->len += 4;
    }

    if (credits) {
        *p_data++ = credits;
        p_buf->len++;
    }

    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset + p_buf->len++;
    *p_data = rfc_calc_fcs(2, (UINT8 *)(p_buf + 1) + p_buf->offset);

    if (dlci == 0) {
        rfc_check_send_cmd(p_mcb, p_buf);
    } else {
        L2CA_DataWrite(p_mcb->lcid, p_buf);
    }
}

void rfc_send_pn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT16 mtu, UINT8 cl, UINT8 k) {
    BT_HDR *p_buf;
    UINT8 *p_data;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0x80);
    *p_data++ = (UINT8)(1 | (8 << 1));
    *p_data++ = dlci;
    *p_data++ = cl;

    if (is_command)
        *p_data++ = 0;
    else
        *p_data++ = rfc_cb.cfg_rx_flow;

    *p_data++ = 0;
    *p_data++ = (UINT8)(mtu & 0xFF);
    *p_data++ = (UINT8)(mtu >> 8);
    *p_data++ = 0;
    *p_data = k;

    p_buf->len = 10;

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_fcon(tRFC_MCB *p_mcb, BOOLEAN is_command) {
    BT_HDR *p_buf;
    UINT8 *p_data;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0xA0);
    *p_data++ = 1;

    p_buf->len = 2;

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_fcoff(tRFC_MCB *p_mcb, BOOLEAN is_command) {
    BT_HDR *p_buf;
    UINT8 *p_data;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0x60);
    *p_data++ = 1;

    p_buf->len = 2;

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_msc(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_CTRL *p_pars) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 signals;
    UINT8 break_duration;
    UINT8 len;

    signals = p_pars->modem_signal;
    break_duration = p_pars->break_signal;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    len = (UINT8)(break_duration ? 3 : 2);

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0xE0);
    *p_data++ = (UINT8)(1 | (len << 1));
    *p_data++ = (UINT8)(3 | (dlci << 2));
    *p_data++ = (UINT8)(1 |
                        ((p_pars->fc) ? 0x02 : 0) |
                        ((signals & 0x01) ? 0x04 : 0) |
                        ((signals & 0x02) ? 0x08 : 0) |
                        ((signals & 0x04) ? 0x40 : 0) |
                        ((signals & 0x08) ? 0x80 : 0));

    if (break_duration) {
        *p_data++ = (UINT8)(1 | 2 | (break_duration << 4));
    }

    p_buf->len = (UINT16)(len + 2);

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_rls(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, UINT8 status) {
    BT_HDR *p_buf;
    UINT8 *p_data;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0x50);
    *p_data++ = (UINT8)(1 | (2 << 1));
    *p_data++ = (UINT8)(3 | (dlci << 2));
    *p_data = (UINT8)(1 | status);

    p_buf->len = 4;

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_rpn(tRFC_MCB *p_mcb, UINT8 dlci, BOOLEAN is_command, tPORT_STATE *p_settings, UINT16 mask) {
    BT_HDR *p_buf;
    UINT8 *p_data;

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET + 3;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0x90);

    if (!p_settings) {
        *p_data++ = (UINT8)(1 | (1 << 1));
        *p_data++ = (UINT8)(3 | (dlci << 2));
        p_buf->len = 3;
    } else {
        *p_data++ = (UINT8)(1 | (8 << 1));
        *p_data++ = (UINT8)(3 | (dlci << 2));
        *p_data++ = p_settings->baud_rate;
        *p_data++ = (UINT8)((p_settings->byte_size) |
                            (p_settings->stop_bits << 2) |
                            (p_settings->parity << 3) |
                            (p_settings->parity_type << 4));
        *p_data++ = p_settings->fc_type;
        *p_data++ = p_settings->xoff_char;
        *p_data++ = p_settings->pad;
        *p_data++ = (UINT8)(mask & 0xFF);
        *p_data++ = (UINT8)(mask >> 8);
        p_buf->len = 10;
    }

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_test(tRFC_MCB *p_mcb, BOOLEAN is_command, BT_HDR *p_buf) {
    UINT8 *p_data;
    UINT16 xx;
    UINT8 *p_src;
    UINT8 *p_dest;

    if (p_buf->offset < (L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2)) {
        p_src = (UINT8 *)(p_buf + 1) + p_buf->offset + p_buf->len - 1;
        p_dest = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2 + p_buf->len - 1;

        for (xx = 0; xx < p_buf->len; xx++)
            *p_dest-- = *p_src--;

        p_buf->offset = L2CAP_MIN_OFFSET + RFCOMM_MIN_OFFSET + 2;
    }

    p_buf->offset -= 2;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | (is_command ? 2 : 0) | 0x20);
    *p_data++ = (UINT8)(1 | (p_buf->len << 1));

    p_buf->len += 2;

    rfc_send_buf_uih(p_mcb, 0, p_buf);
}

void rfc_send_credit(tRFC_MCB *p_mcb, UINT8 dlci, UINT8 credit) {
    BT_HDR *p_buf;
    UINT8 *p_data;
    UINT8 cr = (UINT8)(RFCOMM_CR(p_mcb->is_initiator, 1) << 1);

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(RFCOMM_CMD_POOL_ID)) == 0)
        return;

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;

    *p_data++ = (UINT8)(1 | cr | (dlci << 2));
    *p_data++ = 0xFF;
    *p_data++ = 1;
    *p_data++ = credit;
    *p_data = rfc_calc_fcs(2, (UINT8 *)(p_buf + 1) + p_buf->offset);

    p_buf->len = 5;

    rfc_check_send_cmd(p_mcb, p_buf);
}

UINT8 rfc_parse_data(tRFC_MCB *p_mcb, MX_FRAME *p_frame, BT_HDR *p_buf) {
    UINT8 ead, eal, fcs;
    UINT8 *p_data = (UINT8 *)(p_buf + 1) + p_buf->offset;
    UINT8 *p_start = p_data;
    UINT16 len;

    if (p_buf->len < 3) {
        RFCOMM_TRACE_ERROR1("Bad Length1: %d", p_buf->len);
        return 50;
    }

    ead = (UINT8)(*p_data & 1);
    p_frame->cr = (UINT8)((*p_data & 2) >> 1);
    p_frame->dlci = (UINT8)(*p_data++ >> 2);
    if (!ead) {
        p_frame->dlci += (*p_data++ << 6);
    }

    p_frame->type = (UINT8)(*p_data & ~0x10);
    p_frame->pf = (UINT8)((*p_data++ & 0x10) >> 4);

    eal = (UINT8)(*p_data & 1);
    len = (UINT16)(*p_data++ >> 1);
    if (eal == 0) {
        len += (*p_data++ << 7);
    }

    p_buf->len -= (3 + !ead + !eal + 1);
    p_buf->offset += (3 + !ead + !eal);

    if ((p_mcb->flow == 2) && (p_frame->type == 0xEF) && (p_frame->dlci != 0) && (p_frame->pf == 1)) {
        p_frame->credit = *p_data++;
        p_buf->len--;
        p_buf->offset++;
    } else {
        p_frame->credit = 0;
    }

    if (p_buf->len != len) {
        RFCOMM_TRACE_ERROR2("Bad Length2 %d %d", p_buf->len, len);
        return 50;
    }

    fcs = *(p_data + len);

    switch (p_frame->type) {
    case 0x2F:
        if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr) ||
            !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci) ||
            !rfc_check_fcs(3, p_start, fcs)) {
            RFCOMM_TRACE_ERROR0("Bad SABME");
            return 50;
        }
        return 0;

    case 0x63:
        if (RFCOMM_FRAME_IS_CMD(p_mcb->is_initiator, p_frame->cr) ||
            !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci) ||
            !rfc_check_fcs(3, p_start, fcs)) {
            RFCOMM_TRACE_ERROR0("Bad UA");
            return 50;
        }
        return 1;

    case 0x0F:
        if (RFCOMM_FRAME_IS_CMD(p_mcb->is_initiator, p_frame->cr) ||
            len || !RFCOMM_VALID_DLCI(p_frame->dlci) ||
            !rfc_check_fcs(3, p_start, fcs)) {
            RFCOMM_TRACE_ERROR0("Bad DM");
            return 50;
        }
        return 2;

    case 0x43:
        if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr) ||
            !p_frame->pf || len || !RFCOMM_VALID_DLCI(p_frame->dlci) ||
            !rfc_check_fcs(3, p_start, fcs)) {
            RFCOMM_TRACE_ERROR0("Bad DISC");
            return 50;
        }
        return 3;

    case 0xEF:
        if (!RFCOMM_VALID_DLCI(p_frame->dlci)) {
            RFCOMM_TRACE_ERROR0("Bad UIH - invalid DLCI");
            return 50;
        }
        if (!rfc_check_fcs(2, p_start, fcs)) {
            RFCOMM_TRACE_ERROR0("Bad UIH - FCS");
            return 50;
        }
        if (RFCOMM_FRAME_IS_RSP(p_mcb->is_initiator, p_frame->cr)) {
            RFCOMM_TRACE_ERROR0("Bad UIH - response");
            return 4;
        }
        return 4;
    }

    return 50;
}
