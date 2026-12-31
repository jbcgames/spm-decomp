typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned char BOOLEAN;
typedef UINT8 BD_ADDR[6];

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)

#define UINT16_TO_BE_STREAM(p, u16) \
    do {                            \
        *(p)++ = (UINT8)((u16) >> 8); \
        *(p)++ = (UINT8)(u16);      \
    } while (0)

#define UINT32_TO_BE_STREAM(p, u32)  \
    do {                             \
        *(p)++ = (UINT8)((u32) >> 24); \
        *(p)++ = (UINT8)((u32) >> 16); \
        *(p)++ = (UINT8)((u32) >> 8);  \
        *(p)++ = (UINT8)(u32);       \
    } while (0)

#define BE_STREAM_TO_UINT16(u16, p)                             \
    do {                                                        \
        (u16) = (UINT16)(((UINT16)(*(p)) << 8) + (*((p) + 1))); \
        (p) += 2;                                               \
    } while (0)

#define BE_STREAM_TO_UINT32(u32, p)                                                                         \
    do {                                                                                                    \
        (u32) = ((((UINT32)(*(p)) << 24) + ((UINT32)(*((p) + 1)) << 16)) +                                  \
                 ((UINT32)(*((p) + 3)) + ((UINT32)(*((p) + 2)) << 8)));                                                                             \
        (p) += 4;                                                                                           \
    } while (0)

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
    INT32 ticks;
    UINT16 event;
    UINT16 in_use;
    u8 pad[4];
} TIMER_LIST_ENT;

typedef struct {
    UINT16 len;
    u16 pad;
    union {
        UINT16 uuid16;
        UINT32 uuid32;
        UINT8 uuid128[16];
    } uu;
} tSDP_UUID;

typedef struct t_sdp_disc_attr {
    struct t_sdp_disc_attr *p_next_attr;
    UINT16 attr_id;
    UINT16 attr_len_type;
    union {
        UINT8 u8;
        UINT16 u16;
        UINT32 u32;
        UINT8 array[4];
        struct t_sdp_disc_attr *p_sub_attr;
    } attr_value;
} tSDP_DISC_ATTR;

typedef struct t_sdp_disc_rec {
    tSDP_DISC_ATTR *p_first_attr;
    struct t_sdp_disc_rec *p_next_rec;
    UINT32 time_read;
    BD_ADDR remote_bd_addr;
} tSDP_DISC_REC;

typedef struct {
    UINT32 mem_size;
    UINT32 mem_free;
    tSDP_DISC_REC *p_first_rec;
    UINT16 num_uuid_filters;
    tSDP_UUID uuid_filters[3];
    UINT16 num_attr_filters;
    UINT16 attr_filters[12];
    u8 pad[2];
    UINT8 *p_free_mem;
} tSDP_DISCOVERY_DB;

typedef struct {
    u8 pad0[2];
    BD_ADDR device_address;
    TIMER_LIST_ENT timer_entry;
    u8 pad1[2];
    UINT16 connection_id;
    UINT16 list_len;
    UINT8 rsp_list[1000];
    u8 pad2[2];
    tSDP_DISCOVERY_DB *p_db;
    u8 pad3[4];
    UINT32 handles[21];
    UINT16 num_handles;
    UINT16 cur_handle;
    UINT16 transaction_id;
    u8 pad4[2];
    UINT8 disc_state;
    BOOLEAN is_attr_search;
} tCONN_CB;

typedef struct {
    u8 pad[0x462C];
    UINT16 max_attr_list_size;
    UINT16 max_recs_per_search;
    UINT8 trace_level;
} tSDP_CB;

extern tSDP_CB lbl_8059dee0;

extern void *GKI_getpoolbuf(UINT8 pool_id);
extern void *memcpy(void *, const void *, unsigned long);
extern void sdp_disconnect(tCONN_CB *p_ccb, UINT16 reason);
extern UINT8 L2CA_DataWrite(UINT16 cid, BT_HDR *p_data);
extern void btu_start_timer(TIMER_LIST_ENT *p_tle, UINT16 type, UINT32 timeout);
extern void btu_stop_timer(TIMER_LIST_ENT *p_tle);
extern UINT8 *sdpu_build_attrib_seq(UINT8 *p_out, UINT16 *p_attr, UINT16 num_attrs);
extern UINT8 *sdpu_get_len_from_type(UINT8 *p, UINT8 type, UINT32 *p_len);
extern BOOLEAN sdpu_is_base_uuid(UINT8 *p_uuid);
extern void LogMsg_0(UINT32 trace_set_mask, const char *fmt_str);
extern void LogMsg_1(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1);
extern void LogMsg_2(UINT32 trace_set_mask, const char *fmt_str, UINT32 p1, UINT32 p2);

UINT8 *sdpu_build_uuid_seq(UINT8 *p_out, UINT16 num_uuids, tSDP_UUID *p_uuid_list);
void sdp_snd_service_search_req(tCONN_CB *p_ccb, UINT8 cont_len, UINT8 *p_cont);
void sdp_disc_connected(tCONN_CB *p_ccb);
void sdp_disc_server_rsp(tCONN_CB *p_ccb, BT_HDR *p_msg);
void process_service_search_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
void process_service_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
void process_service_search_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len);
UINT8 *save_attr_seq(tCONN_CB *p_ccb, UINT8 *p, UINT8 *p_msg_end);
tSDP_DISC_REC *add_record(tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda);
UINT8 *add_attr(UINT8 *p, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_REC *p_rec, UINT16 attr_id,
                tSDP_DISC_ATTR *p_parent_attr, UINT8 nest_level);

UINT8 *sdpu_build_uuid_seq(UINT8 *p_out, UINT16 num_uuids, tSDP_UUID *p_uuid_list) {
    UINT16 xx;
    UINT8 *p_len;
    int i;

    *p_out++ = 0x35;
    p_len = p_out;
    p_out += 1;

    for (xx = 0; xx < num_uuids; xx++, p_uuid_list++) {
        if (p_uuid_list->len == 2) {
            *p_out++ = 0x19;
            UINT16_TO_BE_STREAM(p_out, p_uuid_list->uu.uuid16);
        } else if (p_uuid_list->len == 4) {
            *p_out++ = 0x1A;
            UINT32_TO_BE_STREAM(p_out, p_uuid_list->uu.uuid32);
        } else {
            *p_out++ = 0x1C;
            for (i = 0; i < p_uuid_list->len; i++) {
                *p_out++ = p_uuid_list->uu.uuid128[i];
            }
        }
    }

    *p_len = (UINT8)(p_out - p_len - 1);
    return p_out;
}

void sdp_snd_service_search_req(tCONN_CB *p_ccb, UINT8 cont_len, UINT8 *p_cont) {
    UINT8 *p, *p_start, *p_param_len;
    BT_HDR *p_cmd;
    UINT16 param_len;

    if ((p_cmd = (BT_HDR *)GKI_getpoolbuf(2)) == NULL) {
        sdp_disconnect(p_ccb, 6);
        return;
    }

    p_cmd->offset = 9;
    p = p_start = (UINT8 *)(p_cmd + 1) + 9;

    *p++ = 2;
    UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
    p_ccb->transaction_id++;

    p_param_len = p;
    p += 2;

    p = sdpu_build_uuid_seq(p, p_ccb->p_db->num_uuid_filters, p_ccb->p_db->uuid_filters);

    UINT16_TO_BE_STREAM(p, lbl_8059dee0.max_recs_per_search);

    *p++ = cont_len;
    if (cont_len && p_cont) {
        memcpy(p, p_cont, cont_len);
        p += cont_len;
    }

    param_len = (UINT16)(p - p_param_len - 2);
    UINT16_TO_BE_STREAM(p_param_len, param_len);

    p_ccb->disc_state = 1;
    p_cmd->len = (UINT16)(p - p_start);

    L2CA_DataWrite(p_ccb->connection_id, p_cmd);
    btu_start_timer(&p_ccb->timer_entry, 5, 30);
}

void sdp_disc_connected(tCONN_CB *p_ccb) {
    if (p_ccb->is_attr_search) {
        p_ccb->disc_state = 3;
        process_service_search_attr_rsp(p_ccb, NULL, 0);
    } else {
        p_ccb->num_handles = 0;
        sdp_snd_service_search_req(p_ccb, 0, NULL);
    }
}

void sdp_disc_server_rsp(tCONN_CB *p_ccb, BT_HDR *p_msg) {
    UINT8 *p, rsp_pdu;
    BOOLEAN invalid_pdu = TRUE;

    btu_stop_timer(&p_ccb->timer_entry);

    p = (UINT8 *)(p_msg + 1) + p_msg->offset;
    rsp_pdu = *p;
    p_msg->len--;

    switch (rsp_pdu) {
        case 3:
            if (p_ccb->disc_state == 1) {
                process_service_search_rsp(p_ccb, p + 1, p_msg->len);
                invalid_pdu = FALSE;
            }
            break;

        case 5:
            if (p_ccb->disc_state == 2) {
                process_service_attr_rsp(p_ccb, p + 1, p_msg->len);
                invalid_pdu = FALSE;
            }
            break;

        case 7:
            if (p_ccb->disc_state == 3) {
                process_service_search_attr_rsp(p_ccb, p + 1, p_msg->len);
                invalid_pdu = FALSE;
            }
            break;
    }

    if (invalid_pdu) {
        if (lbl_8059dee0.trace_level >= 2) {
            LogMsg_2(0xA0001, "SDP - Unexp. PDU: %d in state: %d", rsp_pdu, p_ccb->disc_state);
        }
        sdp_disconnect(p_ccb, 0xFFF3);
    }
}

void process_service_search_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len) {
    UINT16 xx, cur_handles, orig;
    UINT16 total;
    UINT8 cont_len;

    (void)len;

    p_reply += 4;
    BE_STREAM_TO_UINT16(total, p_reply);
    BE_STREAM_TO_UINT16(cur_handles, p_reply);

    orig = p_ccb->num_handles;
    p_ccb->num_handles += cur_handles;

    if (p_ccb->num_handles == 0) {
        if (lbl_8059dee0.trace_level >= 2) {
            LogMsg_0(0xA0001, "SDP - Rcvd ServiceSearchRsp, no matches");
        }
        sdp_disconnect(p_ccb, 0xFFF0);
        return;
    }

    if (p_ccb->num_handles > lbl_8059dee0.max_recs_per_search) {
        p_ccb->num_handles = lbl_8059dee0.max_recs_per_search;
    }

    for (xx = orig; xx < p_ccb->num_handles; xx++) {
        BE_STREAM_TO_UINT32(p_ccb->handles[xx], p_reply);
    }

    cont_len = *p_reply;
    if (cont_len != 0) {
        if (cont_len > 16) {
            sdp_disconnect(p_ccb, 5);
            return;
        }
        sdp_snd_service_search_req(p_ccb, cont_len, p_reply + 1);
    } else {
        p_ccb->disc_state = 2;
        process_service_attr_rsp(p_ccb, NULL, 0);
    }
}

void process_service_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len) {
    UINT8 *p_start, *p_param_len;
    UINT16 param_len, list_byte_count;
    BOOLEAN cont_request_needed = FALSE;
    BT_HDR *p_msg;
    UINT8 *p;

    (void)len;

    if (p_reply) {
        p_reply += 4;
        BE_STREAM_TO_UINT16(list_byte_count, p_reply);

        if ((p_ccb->list_len + list_byte_count) > 1000) {
            sdp_disconnect(p_ccb, 4);
            return;
        }

        memcpy(&p_ccb->rsp_list[p_ccb->list_len], p_reply, list_byte_count);
        p_ccb->list_len += list_byte_count;
        p_reply += list_byte_count;

        if (*p_reply) {
            if (*p_reply > 16) {
                sdp_disconnect(p_ccb, 5);
                return;
            }
            cont_request_needed = TRUE;
        } else {
            if (!save_attr_seq(p_ccb, &p_ccb->rsp_list[0], &p_ccb->rsp_list[p_ccb->list_len])) {
                sdp_disconnect(p_ccb, 0xFFF4);
                return;
            }
            p_ccb->list_len = 0;
            p_ccb->cur_handle++;
        }
    }

    if (p_ccb->cur_handle < p_ccb->num_handles) {
        if ((p_msg = (BT_HDR *)GKI_getpoolbuf(2)) == NULL) {
            sdp_disconnect(p_ccb, 6);
            return;
        }

        p_msg->offset = 9;
        p = p_start = (UINT8 *)(p_msg + 1) + 9;

        *p++ = 4;
        UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
        p_ccb->transaction_id++;

        p_param_len = p;
        p += 2;

        UINT32_TO_BE_STREAM(p, p_ccb->handles[p_ccb->cur_handle]);
        UINT16_TO_BE_STREAM(p, lbl_8059dee0.max_attr_list_size);

        if (p_ccb->p_db->num_attr_filters) {
            p = sdpu_build_attrib_seq(p, p_ccb->p_db->attr_filters, p_ccb->p_db->num_attr_filters);
        } else {
            p = sdpu_build_attrib_seq(p, NULL, 0);
        }

        if (cont_request_needed) {
            memcpy(p, p_reply, (unsigned long)(*p_reply + 1));
            p += *p_reply + 1;
        } else {
            *p++ = 0;
        }

        param_len = (UINT16)(p - p_param_len - 2);
        UINT16_TO_BE_STREAM(p_param_len, param_len);

        p_msg->len = (UINT16)(p - p_start);

        L2CA_DataWrite(p_ccb->connection_id, p_msg);
        btu_start_timer(&p_ccb->timer_entry, 5, 30);
    } else {
        sdp_disconnect(p_ccb, 0);
    }
}

void process_service_search_attr_rsp(tCONN_CB *p_ccb, UINT8 *p_reply, UINT16 len) {
    UINT8 *p, *p_end_list;
    UINT8 *p_param_len;
    UINT8 *p_start;
    BT_HDR *p_msg;
    UINT16 param_len, list_byte_count;
    BOOLEAN cont_request_needed = FALSE;
    UINT8 type;
    UINT32 seq_len;

    (void)len;

    if (p_reply) {
        p_reply += 4;
        BE_STREAM_TO_UINT16(list_byte_count, p_reply);

        if ((p_ccb->list_len + list_byte_count) > 1000) {
            sdp_disconnect(p_ccb, 4);
            return;
        }

        memcpy(&p_ccb->rsp_list[p_ccb->list_len], p_reply, list_byte_count);
        p_ccb->list_len += list_byte_count;
        p_reply += list_byte_count;

        if (*p_reply) {
            if (*p_reply > 16) {
                sdp_disconnect(p_ccb, 5);
                return;
            }
            cont_request_needed = TRUE;
        }
    }

    if (cont_request_needed || !p_reply) {
        if ((p_msg = (BT_HDR *)GKI_getpoolbuf(2)) == NULL) {
            sdp_disconnect(p_ccb, 6);
            return;
        }

        p_msg->offset = 9;
        p = p_start = (UINT8 *)(p_msg + 1) + 9;

        *p++ = 6;
        UINT16_TO_BE_STREAM(p, p_ccb->transaction_id);
        p_ccb->transaction_id++;

        p_param_len = p;
        p += 2;

        p = sdpu_build_uuid_seq(p, p_ccb->p_db->num_uuid_filters, p_ccb->p_db->uuid_filters);
        UINT16_TO_BE_STREAM(p, lbl_8059dee0.max_attr_list_size);

        if (p_ccb->p_db->num_attr_filters) {
            p = sdpu_build_attrib_seq(p, p_ccb->p_db->attr_filters, p_ccb->p_db->num_attr_filters);
        } else {
            p = sdpu_build_attrib_seq(p, NULL, 0);
        }

        if (p_reply) {
            memcpy(p, p_reply, (unsigned long)(*p_reply + 1));
            p += *p_reply + 1;
        } else {
            *p++ = 0;
        }

        param_len = (UINT16)(p - p_param_len - 2);
        UINT16_TO_BE_STREAM(p_param_len, param_len);

        p_msg->len = (UINT16)(p - p_start);

        L2CA_DataWrite(p_ccb->connection_id, p_msg);
        btu_start_timer(&p_ccb->timer_entry, 5, 30);
    } else {
        p = &p_ccb->rsp_list[0];
        type = *p++;

        if ((type >> 3) != 6) {
            if (lbl_8059dee0.trace_level >= 2) {
                LogMsg_1(0xA0001, "SDP - Wrong type: 0x%02x in attr_rsp", type);
            }
            return;
        }

        p = sdpu_get_len_from_type(p, type, &seq_len);
        p_end_list = &p_ccb->rsp_list[p_ccb->list_len];

        if ((p + seq_len) != p_end_list) {
            sdp_disconnect(p_ccb, 5);
            return;
        }

        while (p < p_end_list) {
            p = save_attr_seq(p_ccb, p, &p_ccb->rsp_list[p_ccb->list_len]);
            if (!p) {
                sdp_disconnect(p_ccb, 0xFFF4);
                return;
            }
        }

        sdp_disconnect(p_ccb, 0);
    }
}

UINT8 *save_attr_seq(tCONN_CB *p_ccb, UINT8 *p, UINT8 *p_msg_end) {
    UINT32 seq_len, attr_len;
    UINT16 attr_id;
    UINT8 type, *p_seq_end;
    tSDP_DISC_REC *p_rec;

    type = *p++;
    if ((type >> 3) != 6) {
        if (lbl_8059dee0.trace_level >= 2) {
            LogMsg_1(0xA0001, "SDP - Wrong type: 0x%02x in attr_rsp", type);
        }
        return NULL;
    }

    p = sdpu_get_len_from_type(p, type, &seq_len);
    if ((p + seq_len) > p_msg_end) {
        if (lbl_8059dee0.trace_level >= 2) {
            LogMsg_1(0xA0001, "SDP - Bad len in attr_rsp %d", seq_len);
        }
        return NULL;
    }

    p_rec = add_record(p_ccb->p_db, p_ccb->device_address);
    if (!p_rec) {
        if (lbl_8059dee0.trace_level >= 2) {
            LogMsg_0(0xA0001, "SDP - DB full");
        }
        return NULL;
    }

    p_seq_end = p + seq_len;

    while (p < p_seq_end) {
        type = *p++;
        p = sdpu_get_len_from_type(p, type, &attr_len);
        if (((type >> 3) != 1) || (attr_len != 2)) {
            if (lbl_8059dee0.trace_level >= 2) {
                LogMsg_2(0xA0001, "SDP - Bad type: 0x%02x or len: %d in attr_rsp", type, attr_len);
            }
            return NULL;
        }

        BE_STREAM_TO_UINT16(attr_id, p);
        p = add_attr(p, p_ccb->p_db, p_rec, attr_id, NULL, 0);
        if (!p) {
            if (lbl_8059dee0.trace_level >= 2) {
                LogMsg_0(0xA0001, "SDP - DB full");
            }
            return NULL;
        }
    }

    return p;
}

tSDP_DISC_REC *add_record(tSDP_DISCOVERY_DB *p_db, BD_ADDR p_bda) {
    tSDP_DISC_REC *p_rec;

    if (p_db->mem_free < sizeof(tSDP_DISC_REC)) {
        return NULL;
    }

    p_rec = (tSDP_DISC_REC *)p_db->p_free_mem;
    p_db->p_free_mem += sizeof(tSDP_DISC_REC);
    p_db->mem_free -= sizeof(tSDP_DISC_REC);

    p_rec->p_first_attr = NULL;
    p_rec->p_next_rec = NULL;
    memcpy(p_rec->remote_bd_addr, p_bda, 6);

    if (!p_db->p_first_rec) {
        p_db->p_first_rec = p_rec;
    } else {
        tSDP_DISC_REC *p_rec1 = p_db->p_first_rec;
        while (p_rec1->p_next_rec) {
            p_rec1 = p_rec1->p_next_rec;
        }
        p_rec1->p_next_rec = p_rec;
    }

    return p_rec;
}

UINT8 *add_attr(UINT8 *p, tSDP_DISCOVERY_DB *p_db, tSDP_DISC_REC *p_rec, UINT16 attr_id,
                tSDP_DISC_ATTR *p_parent_attr, UINT8 nest_level) {
    tSDP_DISC_ATTR *p_attr;
    UINT32 attr_len;
    UINT32 total_len;
    UINT16 attr_type;
    UINT16 id;
    UINT8 type;
    UINT8 *p_end;
    UINT8 is_additional_list = (UINT8)(nest_level & 0x80);

    nest_level &= ~0x80;

    type = *p++;
    p = sdpu_get_len_from_type(p, type, &attr_len);

    attr_len &= 0xFFF;
    attr_type = (UINT16)((type >> 3) & 0x0F);

    if (attr_len > 4) {
        total_len = attr_len - 4 + sizeof(tSDP_DISC_ATTR);
    } else {
        total_len = sizeof(tSDP_DISC_ATTR);
    }

    total_len = (total_len + 3) & ~3;

    if (p_db->mem_free < total_len) {
        return NULL;
    }

    p_attr = (tSDP_DISC_ATTR *)p_db->p_free_mem;
    p_attr->attr_id = attr_id;
    p_attr->attr_len_type = (UINT16)(((UINT16)attr_len) | (attr_type << 12));
    p_attr->p_next_attr = NULL;

    switch (attr_type) {
        case 1:
            if (is_additional_list != 0 && attr_len == 2) {
                BE_STREAM_TO_UINT16(id, p);
                if (id != 4) {
                    p -= 2;
                } else {
                    p_db->p_free_mem += sizeof(tSDP_DISC_ATTR);
                    p_db->mem_free -= sizeof(tSDP_DISC_ATTR);
                    p_end = p + attr_len;
                    total_len = 0;

                    if (nest_level >= 5) {
                        if (lbl_8059dee0.trace_level >= 1) {
                            LogMsg_0(0xA0000, "SDP - attr nesting too deep");
                        }
                        return p_end;
                    }

                    p = add_attr(p, p_db, p_rec, 4, p_attr, (UINT8)(nest_level + 1));
                    break;
                }
            }
            /* fall through */
        case 2:
            switch (attr_len) {
                case 1:
                    p_attr->attr_value.u8 = *p++;
                    break;
                case 2:
                    BE_STREAM_TO_UINT16(p_attr->attr_value.u16, p);
                    break;
                case 4:
                    BE_STREAM_TO_UINT32(p_attr->attr_value.u32, p);
                    break;
                default:
                    {
                        UINT8 *p_dst = p_attr->attr_value.array;
                        int i;
                        for (i = 0; i < (int)attr_len; i++) {
                            *p_dst++ = *p++;
                        }
                    }
                    break;
            }
            break;

        case 3:
            switch (attr_len) {
                case 2:
                    BE_STREAM_TO_UINT16(p_attr->attr_value.u16, p);
                    break;
                case 4:
                    BE_STREAM_TO_UINT32(p_attr->attr_value.u32, p);
                    if (p_attr->attr_value.u32 < 0x10000) {
                        attr_len = 2;
                        p_attr->attr_len_type = (UINT16)(((UINT16)attr_len) | (attr_type << 12));
                        p_attr->attr_value.u16 = (UINT16)p_attr->attr_value.u32;
                    }
                    break;
                case 16:
                    if (sdpu_is_base_uuid(p)) {
                        if ((p[0] == 0) && (p[1] == 0)) {
                            p_attr->attr_len_type = (UINT16)((p_attr->attr_len_type & ~0xFFF) | 2);
                            p += 2;
                            BE_STREAM_TO_UINT16(p_attr->attr_value.u16, p);
                            p += 12;
                        } else {
                            p_attr->attr_len_type = (UINT16)((p_attr->attr_len_type & ~0xFFF) | 4);
                            BE_STREAM_TO_UINT32(p_attr->attr_value.u32, p);
                            p += 12;
                        }
                    } else {
                        UINT8 *p_dst = p_attr->attr_value.array;
                        int i;
                        for (i = 0; i < (int)attr_len; i++) {
                            *p_dst++ = *p++;
                        }
                    }
                    break;
                default:
                    if (lbl_8059dee0.trace_level >= 2) {
                        LogMsg_1(0xA0001, "SDP - bad len in UUID attr: %d", attr_len);
                    }
                    return p + attr_len;
            }
            break;

        case 6:
        case 7:
            p_db->p_free_mem += sizeof(tSDP_DISC_ATTR);
            p_db->mem_free -= sizeof(tSDP_DISC_ATTR);
            p_end = p + attr_len;
            total_len = 0;

            if (nest_level >= 5) {
                if (lbl_8059dee0.trace_level >= 1) {
                    LogMsg_0(0xA0000, "SDP - attr nesting too deep");
                }
                return p_end;
            }
            if (is_additional_list != 0 || attr_id == 0x000D) {
                nest_level |= 0x80;
            }

            while (p < p_end) {
                p = add_attr(p, p_db, p_rec, 0, p_attr, (UINT8)(nest_level + 1));
                if (!p) {
                    return NULL;
                }
            }
            break;

        case 4:
        case 8:
            {
                UINT8 *p_dst = p_attr->attr_value.array;
                int i;
                for (i = 0; i < (int)attr_len; i++) {
                    *p_dst++ = *p++;
                }
            }
            break;

        case 5:
            switch (attr_len) {
                case 1:
                    p_attr->attr_value.u8 = *p++;
                    break;
                default:
                    if (lbl_8059dee0.trace_level >= 2) {
                        LogMsg_1(0xA0001, "SDP - bad len in boolean attr: %d", attr_len);
                    }
                    return p + attr_len;
            }
            break;

        case 0:
            break;
    }

    p_db->p_free_mem += total_len;
    p_db->mem_free -= total_len;

    if (!p_parent_attr) {
        if (!p_rec->p_first_attr) {
            p_rec->p_first_attr = p_attr;
        } else {
            tSDP_DISC_ATTR *p_attr1 = p_rec->p_first_attr;
            while (p_attr1->p_next_attr) {
                p_attr1 = p_attr1->p_next_attr;
            }
            p_attr1->p_next_attr = p_attr;
        }
    } else {
        if (!p_parent_attr->attr_value.p_sub_attr) {
            p_parent_attr->attr_value.p_sub_attr = p_attr;
        } else {
            tSDP_DISC_ATTR *p_attr1 = p_parent_attr->attr_value.p_sub_attr;
            while (p_attr1->p_next_attr) {
                p_attr1 = p_attr1->p_next_attr;
            }
            p_attr1->p_next_attr = p_attr;
        }
    }

    return p;
}
