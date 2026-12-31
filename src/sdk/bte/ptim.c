
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef long INT32;
typedef unsigned char BOOLEAN;

#define TRUE 1
#define FALSE 0
#define NULL 0

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void (*p_cback)(struct _tle *);
    INT32 ticks;
    UINT32 param;
    UINT16 event;
    UINT8 in_use;
    UINT8 pad;
} TIMER_LIST_ENT;

typedef struct {
    TIMER_LIST_ENT *p_first;
    TIMER_LIST_ENT *p_last;
    INT32 last_ticks;
} TIMER_LIST_Q;

typedef struct {
    TIMER_LIST_Q timer_queue;
    INT32 period;
    UINT8 timer_id;
} tPTIM_CB;

typedef struct {
    UINT16 event;
    UINT16 len;
    UINT16 offset;
    UINT16 layer_specific;
} BT_HDR;

extern void GKI_init_timer_list(TIMER_LIST_Q *p_timer_listq);
extern UINT16 GKI_update_timer_list(TIMER_LIST_Q *p_timer_listq, INT32 num_units_since_last_update);
extern void GKI_remove_from_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);
extern void GKI_add_to_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);
extern void GKI_start_timer(UINT8 tnum, INT32 ticks, BOOLEAN is_continuous);
extern void GKI_stop_timer(UINT8 tnum);
extern void *GKI_getbuf(UINT16 size);
extern void bta_sys_sendmsg(void *p_msg);

void ptim_init(tPTIM_CB *p_cb, UINT16 period, UINT8 timer_id);
void ptim_timer_update(tPTIM_CB *p_cb);
void ptim_start_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout);
void ptim_stop_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle);

void ptim_init(tPTIM_CB *p_cb, UINT16 period, UINT8 timer_id) {
    GKI_init_timer_list(&p_cb->timer_queue);
    p_cb->period = period;
    p_cb->timer_id = timer_id;
}

void ptim_timer_update(tPTIM_CB *p_cb) {
    TIMER_LIST_ENT *p_tle;
    BT_HDR *p_msg;

    GKI_update_timer_list(&p_cb->timer_queue, p_cb->period);

    while ((p_tle = p_cb->timer_queue.p_first) != NULL && p_tle->ticks <= 0) {
        GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

        if (p_tle->p_cback != NULL) {
            (*p_tle->p_cback)(p_tle);
        } else if (p_tle->event != 0) {
            if ((p_msg = (BT_HDR *)GKI_getbuf(sizeof(BT_HDR))) != NULL) {
                p_msg->event = p_tle->event;
                bta_sys_sendmsg(p_msg);
            }
        }
    }

    if (p_tle == NULL) {
        GKI_stop_timer(p_cb->timer_id);
    }
}

void ptim_start_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle, UINT16 type, INT32 timeout) {
    if (p_cb->timer_queue.p_first == NULL) {
        GKI_start_timer(p_cb->timer_id, p_cb->period / 10, TRUE);
    }

    GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

    p_tle->event = type;
    p_tle->ticks = timeout;

    GKI_add_to_timer_list(&p_cb->timer_queue, p_tle);
}

void ptim_stop_timer(tPTIM_CB *p_cb, TIMER_LIST_ENT *p_tle) {
    GKI_remove_from_timer_list(&p_cb->timer_queue, p_tle);

    if (p_cb->timer_queue.p_first == NULL) {
        GKI_stop_timer(p_cb->timer_id);
    }
}
