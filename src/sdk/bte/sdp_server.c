
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL 0

#define SDP_PDU_ERROR_RESPONSE 0x01
#define SDP_PDU_SERVICE_SEARCH_REQ 0x02
#define SDP_PDU_SERVICE_SEARCH_RSP 0x03
#define SDP_PDU_SERVICE_ATTR_REQ 0x04
#define SDP_PDU_SERVICE_ATTR_RSP 0x05
#define SDP_PDU_SERVICE_SEARCH_ATTR_REQ 0x06
#define SDP_PDU_SERVICE_SEARCH_ATTR_RSP 0x07

#define SDP_INVALID_SERV_REC_HDL 0x0002
#define SDP_INVALID_REQ_SYNTAX 0x0003
#define SDP_INVALID_PDU_SIZE 0x0004
#define SDP_INVALID_CONT_STATE 0x0005

#define SDP_MAX_RECORDS 20
#define SDP_MAX_LIST_BYTE_COUNT 1000
#define SDP_CONTINUATION_LEN 2
#define SDP_INACT_TIMEOUT 30
#define BTU_TTYPE_SDP 5
#define L2CAP_MIN_OFFSET 9
#define SDP_DATA_BUF_SIZE 2

#define DATA_ELE_SEQ_DESC_TYPE 6
#define SIZE_IN_NEXT_BYTE 5
#define SIZE_IN_NEXT_WORD 6

#define BE_STREAM_TO_UINT8(u8, p) { u8 = (UINT8)(*(p)); (p) += 1; }
#define BE_STREAM_TO_UINT16(u16, p) { u16 = (UINT16)(((UINT16)(*(p)) << 8) + (UINT16)(*((p) + 1))); (p) += 2; }
#define BE_STREAM_TO_UINT32(u32, p) { u32 = ((UINT32)(*((p) + 3)) + ((UINT32)(*((p) + 2)) << 8) + ((UINT32)(*((p) + 1)) << 16) + ((UINT32)(*(p)) << 24)); (p) += 4; }

#define UINT8_TO_BE_STREAM(p, u8) { *(p)++ = (UINT8)(u8); }
#define UINT16_TO_BE_STREAM(p, u16) { *(p)++ = (UINT8)((u16) >> 8); *(p)++ = (UINT8)(u16); }
#define UINT32_TO_BE_STREAM(p, u32) { *(p)++ = (UINT8)((u32) >> 24); *(p)++ = (UINT8)((u32) >> 16); *(p)++ = (UINT8)((u32) >> 8); *(p)++ = (UINT8)(u32); }

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void *p_cback;
    UINT32 param;
    UINT32 ticks;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    UINT8 pad_00[0x08];
    TIMER_LIST_ENT timer_entry;
    UINT16 rem_mtu_size;
    UINT16 connection_id;
    UINT16 list_len;
    UINT8 rsp_list[SDP_MAX_LIST_BYTE_COUNT];
    UINT8 pad_40e[0x476 - 0x40e];
    UINT16 cont_offset;
} tCONN_CB;

typedef struct {
    UINT16 num_uids;
    UINT8 pad[0x124 - 2];
} tSDP_UUID_SEQ;

typedef struct {
    UINT16 start;
    UINT16 end;
} tSDP_ATTR_SEQ_ENTRY;

typedef struct {
    UINT16 num_attr;
    tSDP_ATTR_SEQ_ENTRY attr_entry[16];
} tSDP_ATTR_SEQ;

typedef struct {
    UINT32 len;
    UINT8 *value_ptr;
    UINT16 id;
    UINT8 type;
    UINT8 pad;
} tSDP_ATTRIBUTE;

typedef struct {
    UINT32 record_handle;
} tSDP_RECORD;

typedef struct {
    UINT8 pad[0x4630];
    UINT8 trace_level;
} tSDP_CB;

extern tSDP_CB sdp_cb;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void sdpu_build_n_send_error(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 error_code, char *p_error_text);
extern UINT8 *sdpu_extract_uid_seq(UINT8 *p, UINT16 param_len, tSDP_UUID_SEQ *p_seq);
extern UINT8 *sdpu_extract_attr_seq(UINT8 *p, UINT16 param_len, tSDP_ATTR_SEQ *p_seq);
extern tSDP_RECORD *sdp_db_service_search(tSDP_RECORD *p_rec, tSDP_UUID_SEQ *p_seq);
extern tSDP_RECORD *sdp_db_find_record(UINT32 handle);
extern tSDP_ATTRIBUTE *sdp_db_find_attr_in_rec(tSDP_RECORD *p_rec, UINT16 start_attr, UINT16 end_attr);
extern UINT8 *sdpu_build_attrib_entry(UINT8 *p_out, tSDP_ATTRIBUTE *p_attr);
extern void *GKI_getpoolbuf(UINT8 pool_id);
extern UINT8 L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);

void sdp_server_handle_client_req(tCONN_CB *p_ccb, BT_HDR *p_msg);
void process_service_search(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end);
void process_service_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end);
void process_service_search_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end);

void sdp_server_handle_client_req(tCONN_CB *p_ccb, BT_HDR *p_msg) {
    UINT8 *p_req = (UINT8 *)(p_msg + 1) + p_msg->offset;
    UINT8 *p_req_end = p_req + p_msg->len;
    UINT8 pdu_id;
    UINT16 trans_num;
    UINT16 param_len;

    btu_start_timer(&p_ccb->timer_entry, BTU_TTYPE_SDP, SDP_INACT_TIMEOUT);

    pdu_id = *p_req++;

    BE_STREAM_TO_UINT16(trans_num, p_req);
    BE_STREAM_TO_UINT16(param_len, p_req);

    if ((p_req + param_len) > p_req_end) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_PDU_SIZE, NULL);
        return;
    }

    switch (pdu_id) {
        case SDP_PDU_SERVICE_SEARCH_REQ:
            process_service_search(p_ccb, trans_num, param_len, p_req, p_req_end);
            break;

        case SDP_PDU_SERVICE_ATTR_REQ:
            process_service_attr_req(p_ccb, trans_num, param_len, p_req, p_req_end);
            break;

        case SDP_PDU_SERVICE_SEARCH_ATTR_REQ:
            process_service_search_attr_req(p_ccb, trans_num, param_len, p_req, p_req_end);
            break;

        default:
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, NULL);
            if (sdp_cb.trace_level >= 2) {
                LogMsg_1(0x000A0001, "SDP - server got unknown PDU: 0x%x", pdu_id);
            }
            break;
    }
}

void process_service_search(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end) {
    UINT16 max_replies;
    UINT16 cur_handles;
    UINT16 rem_handles;
    UINT16 cont_offset;
    tSDP_UUID_SEQ uid_seq;
    UINT8 *p_rsp;
    UINT8 *p_rsp_start;
    UINT8 *p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 num_rsp_handles;
    UINT32 rsp_handles[SDP_MAX_RECORDS];
    tSDP_RECORD *p_rec = NULL;
    BT_HDR *p_buf;
    BOOLEAN is_cont = FALSE;

    (void)p_req_end;

    p_req = sdpu_extract_uid_seq(p_req, param_len, &uid_seq);

    if ((!p_req) || (!uid_seq.num_uids)) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, NULL);
        return;
    }

    BE_STREAM_TO_UINT16(max_replies, p_req);

    if (max_replies > SDP_MAX_RECORDS) {
        max_replies = SDP_MAX_RECORDS;
    }

    for (num_rsp_handles = 0; num_rsp_handles < max_replies;) {
        p_rec = sdp_db_service_search(p_rec, &uid_seq);

        if (p_rec) {
            rsp_handles[num_rsp_handles++] = p_rec->record_handle;
        } else {
            break;
        }
    }

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }
        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }

        rem_handles = (UINT16)(num_rsp_handles - cont_offset);
    } else {
        rem_handles = num_rsp_handles;
        cont_offset = 0;
    }

    cur_handles = (UINT16)((p_ccb->rem_mtu_size - 12) / 4);

    if (rem_handles <= cur_handles) {
        cur_handles = rem_handles;
    } else {
        p_ccb->cont_offset += cur_handles;
        is_cont = TRUE;
    }

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(SDP_DATA_BUF_SIZE)) == NULL) {
        if (sdp_cb.trace_level >= 1) {
            LogMsg_0(0x000A0000, "SDP - no buf for search rsp");
        }
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_SEARCH_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    UINT16_TO_BE_STREAM(p_rsp, num_rsp_handles);
    UINT16_TO_BE_STREAM(p_rsp, cur_handles);

    for (rem_handles = cont_offset; rem_handles < (cont_offset + cur_handles); rem_handles++) {
        UINT32_TO_BE_STREAM(p_rsp, rsp_handles[rem_handles]);
    }

    if (is_cont) {
        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = (UINT16)(p_rsp - p_rsp_param_len - 2);
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = (UINT16)(p_rsp - p_rsp_start);

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

void process_service_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end) {
    UINT16 max_list_len;
    UINT16 len_to_send;
    UINT16 cont_offset;
    tSDP_ATTR_SEQ attr_seq;
    UINT8 *p_rsp;
    UINT8 *p_rsp_start;
    UINT8 *p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 xx;
    UINT32 rec_handle;
    tSDP_RECORD *p_rec;
    tSDP_ATTRIBUTE *p_attr;
    BT_HDR *p_buf;
    BOOLEAN is_cont = FALSE;

    (void)is_cont;

    BE_STREAM_TO_UINT32(rec_handle, p_req);

    if (p_req > p_req_end) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_SERV_REC_HDL, NULL);
        return;
    }

    BE_STREAM_TO_UINT16(max_list_len, p_req);

    if (max_list_len > (p_ccb->rem_mtu_size - 10)) {
        max_list_len = (UINT16)(p_ccb->rem_mtu_size - 10);
    }

    p_req = sdpu_extract_attr_seq(p_req, param_len, &attr_seq);

    if ((!p_req) || (!attr_seq.num_attr) || (p_req > p_req_end)) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, NULL);
        return;
    }

    p_rec = sdp_db_find_record(rec_handle);
    if (!p_rec) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_SERV_REC_HDL, NULL);
        return;
    }

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }
        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }
    } else {
        p_ccb->cont_offset = 0;

        p_rsp = &p_ccb->rsp_list[3];

        for (xx = 0; xx < attr_seq.num_attr; xx++) {
            p_attr = sdp_db_find_attr_in_rec(p_rec, attr_seq.attr_entry[xx].start, attr_seq.attr_entry[xx].end);

            if (p_attr) {
                if (p_attr->len > (UINT32)((UINT16)(SDP_MAX_LIST_BYTE_COUNT - (UINT16)(p_rsp - &p_ccb->rsp_list[0])) - 6)) {
                    break;
                }

                p_rsp = sdpu_build_attrib_entry(p_rsp, p_attr);

                if (attr_seq.attr_entry[xx].start != attr_seq.attr_entry[xx].end) {
                    attr_seq.attr_entry[xx].start = (UINT16)(p_attr->id + 1);
                    xx--;
                }
            }
        }

        p_ccb->list_len = (UINT16)(p_rsp - &p_ccb->rsp_list[0]);

        if (p_ccb->list_len > 255) {
            p_ccb->rsp_list[0] = (UINT8)((DATA_ELE_SEQ_DESC_TYPE << 3) | SIZE_IN_NEXT_WORD);
            p_ccb->rsp_list[1] = (UINT8)((p_ccb->list_len - 3) >> 8);
            p_ccb->rsp_list[2] = (UINT8)(p_ccb->list_len - 3);
        } else {
            p_ccb->cont_offset = 1;
            p_ccb->rsp_list[1] = (UINT8)((DATA_ELE_SEQ_DESC_TYPE << 3) | SIZE_IN_NEXT_BYTE);
            p_ccb->rsp_list[2] = (UINT8)(p_ccb->list_len - 3);
            p_ccb->list_len -= 1;
        }
    }

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(SDP_DATA_BUF_SIZE)) == NULL) {
        if (sdp_cb.trace_level >= 1) {
            LogMsg_0(0x000A0000, "SDP - no buf for search rsp");
        }
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_ATTR_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    if (p_ccb->list_len <= max_list_len) {
        len_to_send = p_ccb->list_len;
    } else {
        len_to_send = max_list_len;
    }

    UINT16_TO_BE_STREAM(p_rsp, len_to_send);

    memcpy(p_rsp, &p_ccb->rsp_list[p_ccb->cont_offset], len_to_send);
    p_rsp += len_to_send;

    p_ccb->cont_offset += len_to_send;
    p_ccb->list_len -= len_to_send;

    if (p_ccb->list_len) {
        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = (UINT16)(p_rsp - p_rsp_param_len - 2);
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = (UINT16)(p_rsp - p_rsp_start);

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}

void process_service_search_attr_req(tCONN_CB *p_ccb, UINT16 trans_num, UINT16 param_len, UINT8 *p_req, UINT8 *p_req_end) {
    UINT16 max_list_len;
    UINT16 len_to_send;
    UINT16 cont_offset;
    tSDP_UUID_SEQ uid_seq;
    tSDP_ATTR_SEQ attr_seq;
    tSDP_ATTR_SEQ attr_seq_sav;
    UINT8 *p_rsp;
    UINT8 *p_rsp_start;
    UINT8 *p_rsp_param_len;
    UINT16 rsp_param_len;
    UINT16 xx;
    UINT16 seq_len;
    tSDP_RECORD *p_rec;
    tSDP_ATTRIBUTE *p_attr;
    BT_HDR *p_buf;
    BOOLEAN maxxed_out = FALSE;
    UINT8 *p_seq_start;

    (void)p_req_end;

    p_req = sdpu_extract_uid_seq(p_req, param_len, &uid_seq);

    if ((!p_req) || (!uid_seq.num_uids)) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, NULL);
        return;
    }

    BE_STREAM_TO_UINT16(max_list_len, p_req);

    if (max_list_len > (p_ccb->rem_mtu_size - 10)) {
        max_list_len = (UINT16)(p_ccb->rem_mtu_size - 10);
    }

    p_req = sdpu_extract_attr_seq(p_req, param_len, &attr_seq);

    if ((!p_req) || (!attr_seq.num_attr)) {
        sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_REQ_SYNTAX, NULL);
        return;
    }

    attr_seq_sav = attr_seq;

    if (*p_req) {
        if (*p_req++ != SDP_CONTINUATION_LEN) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }
        BE_STREAM_TO_UINT16(cont_offset, p_req);

        if (cont_offset != p_ccb->cont_offset) {
            sdpu_build_n_send_error(p_ccb, trans_num, SDP_INVALID_CONT_STATE, NULL);
            return;
        }
    } else {
        p_ccb->cont_offset = 0;

        p_rsp = &p_ccb->rsp_list[3];

        for (p_rec = sdp_db_service_search(NULL, &uid_seq); p_rec; p_rec = sdp_db_service_search(p_rec, &uid_seq)) {
            attr_seq = attr_seq_sav;

            p_seq_start = p_rsp;
            p_rsp += 3;

            for (xx = 0; xx < attr_seq.num_attr; xx++) {
                p_attr = sdp_db_find_attr_in_rec(p_rec, attr_seq.attr_entry[xx].start, attr_seq.attr_entry[xx].end);

                if (p_attr) {
                    if (p_attr->len > (UINT32)((UINT16)(SDP_MAX_LIST_BYTE_COUNT - (UINT16)(p_rsp - &p_ccb->rsp_list[0])) - 6)) {
                        maxxed_out = TRUE;
                        break;
                    }

                    p_rsp = sdpu_build_attrib_entry(p_rsp, p_attr);

                    if (attr_seq.attr_entry[xx].start != attr_seq.attr_entry[xx].end) {
                        attr_seq.attr_entry[xx].start = (UINT16)(p_attr->id + 1);
                        xx--;
                    }
                }
            }

            if (maxxed_out) {
                break;
            }

            seq_len = (UINT16)(p_rsp - p_seq_start - 3);
            if (seq_len) {
                UINT8_TO_BE_STREAM(p_seq_start, (DATA_ELE_SEQ_DESC_TYPE << 3) | SIZE_IN_NEXT_WORD);
                UINT16_TO_BE_STREAM(p_seq_start, seq_len);
            } else {
                p_rsp = p_seq_start;
            }
        }

        p_ccb->list_len = (UINT16)(p_rsp - &p_ccb->rsp_list[0]);

        if (p_ccb->list_len > 255) {
            p_ccb->rsp_list[0] = (UINT8)((DATA_ELE_SEQ_DESC_TYPE << 3) | SIZE_IN_NEXT_WORD);
            p_ccb->rsp_list[1] = (UINT8)((p_ccb->list_len - 3) >> 8);
            p_ccb->rsp_list[2] = (UINT8)(p_ccb->list_len - 3);
        } else {
            p_ccb->cont_offset = 1;
            p_ccb->rsp_list[1] = (UINT8)((DATA_ELE_SEQ_DESC_TYPE << 3) | SIZE_IN_NEXT_BYTE);
            p_ccb->rsp_list[2] = (UINT8)(p_ccb->list_len - 3);
            p_ccb->list_len -= 1;
        }
    }

    if ((p_buf = (BT_HDR *)GKI_getpoolbuf(SDP_DATA_BUF_SIZE)) == NULL) {
        if (sdp_cb.trace_level >= 1) {
            LogMsg_0(0x000A0000, "SDP - no buf for search rsp");
        }
        return;
    }

    p_buf->offset = L2CAP_MIN_OFFSET;
    p_rsp = p_rsp_start = (UINT8 *)(p_buf + 1) + L2CAP_MIN_OFFSET;

    UINT8_TO_BE_STREAM(p_rsp, SDP_PDU_SERVICE_SEARCH_ATTR_RSP);
    UINT16_TO_BE_STREAM(p_rsp, trans_num);

    p_rsp_param_len = p_rsp;
    p_rsp += 2;

    if (p_ccb->list_len <= max_list_len) {
        len_to_send = p_ccb->list_len;
    } else {
        len_to_send = max_list_len;
    }

    UINT16_TO_BE_STREAM(p_rsp, len_to_send);

    memcpy(p_rsp, &p_ccb->rsp_list[p_ccb->cont_offset], len_to_send);
    p_rsp += len_to_send;

    p_ccb->cont_offset += len_to_send;
    p_ccb->list_len -= len_to_send;

    if (p_ccb->list_len) {
        UINT8_TO_BE_STREAM(p_rsp, SDP_CONTINUATION_LEN);
        UINT16_TO_BE_STREAM(p_rsp, p_ccb->cont_offset);
    } else {
        UINT8_TO_BE_STREAM(p_rsp, 0);
    }

    rsp_param_len = (UINT16)(p_rsp - p_rsp_param_len - 2);
    UINT16_TO_BE_STREAM(p_rsp_param_len, rsp_param_len);

    p_buf->len = (UINT16)(p_rsp - p_rsp_start);

    L2CA_DataWrite(p_ccb->connection_id, p_buf);
}
