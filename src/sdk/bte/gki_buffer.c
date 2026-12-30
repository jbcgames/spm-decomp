#include <common.h>

#define GKI_MAX_TASKS 8
#define GKI_NUM_FIXED_BUF_POOLS 5
#define GKI_NUM_TOTAL_BUF_POOLS 9
#define GKI_INVALID_TASK 0xF0
#define GKI_INVALID_POOL 0xFF
#define GKI_PUBLIC_POOL 0
#define GKI_RESTRICTED_POOL 1
#define GKI_MAX_USER_BUF_SIZE 0xFFF3
#define MAGIC_NO 0xDDBADDBA

#define BUF_STATUS_FREE 0
#define BUF_STATUS_UNLINKED 1
#define BUF_STATUS_QUEUED 2

#define GKI_ERROR_BUF_CORRUPTED 0xFFFF
#define GKI_ERROR_FREEBUF_BAD_QID 0xFFFD
#define GKI_ERROR_FREEBUF_BUF_LINKED 0xFFFC
#define GKI_ERROR_SEND_MSG_BAD_DEST 0xFFFB
#define GKI_ERROR_SEND_MSG_BUF_LINKED 0xFFFA
#define GKI_ERROR_ENQUEUE_BUF_LINKED 0xFFF9
#define GKI_ERROR_DELETE_POOL_BAD_QID 0xFFF8
#define GKI_ERROR_OUT_OF_BUFFERS 0xFFF7
#define GKI_ERROR_GETBUF_ZERO 0xFFF6

typedef struct _buffer_hdr {
    struct _buffer_hdr *p_next;
    u8 q_id;
    u8 task_id;
    u8 status;
    u8 Type;
} BUFFER_HDR_T;

typedef struct _free_queue {
    BUFFER_HDR_T *p_first;
    BUFFER_HDR_T *p_last;
    u16 size;
    u16 total;
    u16 cur_cnt;
    u16 max_cnt;
} FREE_QUEUE_T;

typedef struct {
    void *p_first;
    void *p_last;
    u16 count;
} BUFFER_Q;

typedef struct {
    u8 bufpool0[0xE40];
    u8 bufpool1[0x1C78 - 0xE40];
    u8 bufpool2[0x9298 - 0x1C78];
    u8 bufpool3[0x166F0 - 0x9298];
    u8 bufpool4[0x287AC - 0x166F0];
    u8 OSRdyTbl[GKI_MAX_TASKS];
    u8 pad0[0x2888C - 0x287B4];
    BUFFER_HDR_T *OSTaskQFirst[GKI_MAX_TASKS][4];
    BUFFER_HDR_T *OSTaskQLast[GKI_MAX_TASKS][4];
    FREE_QUEUE_T freeq[GKI_NUM_TOTAL_BUF_POOLS];
    u8 *pool_start[GKI_NUM_TOTAL_BUF_POOLS];
    u8 *pool_end[GKI_NUM_TOTAL_BUF_POOLS];
    u16 pool_size[GKI_NUM_TOTAL_BUF_POOLS];
    u8 pad_pool[6];
    u16 pool_access_mask;
    u8 pool_list[GKI_NUM_TOTAL_BUF_POOLS];
    u8 curr_total_no_of_pools;
    u8 pad1[0x28AE0 - 0x54 - 0x28A88];
} tGKI_COM_CB;

typedef struct {
    u8 os[0x54];
    tGKI_COM_CB com;
} tGKI_CB;

extern tGKI_CB gki_cb;
extern void GKI_disable(void);
extern void GKI_enable(void);
extern u8 GKI_get_taskid(void);
extern void GKI_exception(u16 code, char *msg);
extern u8 GKI_send_event(u8 task_id, u16 event);
extern void *GKI_os_malloc(u32 size);
extern void GKI_os_free(void *p_mem);

void gki_init_free_queue(u8 id, u16 size, u16 total, void *p_mem);
void gki_buffer_init(void);
void GKI_init_q(BUFFER_Q *p_q);
void *GKI_getbuf(u16 size);
void *GKI_getpoolbuf(u8 pool_id);
void GKI_freebuf(void *p_buf);
u16 GKI_get_buf_size(void *p_buf);
void GKI_send_msg(u8 task_id, u8 mbox, void *msg);
void *GKI_read_mbox(u8 mbox);
void GKI_enqueue(BUFFER_Q *p_q, void *p_buf);
void GKI_enqueue_head(BUFFER_Q *p_q, void *p_buf);
void *GKI_dequeue(BUFFER_Q *p_q);
void *GKI_remove_from_queue(BUFFER_Q *p_q, void *p_buf);
void *GKI_getfirst(BUFFER_Q *p_q);
void *GKI_getnext(void *p_buf);
u8 GKI_queue_is_empty(BUFFER_Q *p_q);
u8 GKI_create_pool(u16 size, u16 count, u8 permission, void *p_mem_pool);
void GKI_delete_pool(u8 pool_id);

static u8 gki_chk_buf_damage(void *p_buf) {
    u32 *magic;
    magic = (u32 *)((u8 *)p_buf + GKI_get_buf_size(p_buf));
    if ((u32)magic & 1) {
        return 1;
    }
    if (*magic == MAGIC_NO) {
        return 0;
    }
    return 1;
}

static void gki_add_to_pool_list(u8 pool_id) {
    s32 i, j;
    u8 *p_pool_list;

    p_pool_list = gki_cb.com.pool_list;
    for (i = 0; i < gki_cb.com.curr_total_no_of_pools; i++) {
        if (gki_cb.com.freeq[pool_id].size <= gki_cb.com.freeq[p_pool_list[i]].size) {
            break;
        }
    }

    for (j = gki_cb.com.curr_total_no_of_pools; j > i; j--) {
        p_pool_list[j] = p_pool_list[j - 1];
    }

    p_pool_list[i] = pool_id;
}

static void gki_remove_from_pool_list(u8 pool_id) {
    u8 i;

    for (i = 0; i < gki_cb.com.curr_total_no_of_pools; i++) {
        if (pool_id == gki_cb.com.pool_list[i]) {
            break;
        }
    }

    while (i < gki_cb.com.curr_total_no_of_pools - 1) {
        gki_cb.com.pool_list[i] = gki_cb.com.pool_list[i + 1];
        i++;
    }
}

static u8 gki_set_pool_permission(u8 pool_id, u8 permission) {
    if (pool_id < GKI_NUM_TOTAL_BUF_POOLS) {
        if (permission == GKI_RESTRICTED_POOL) {
            gki_cb.com.pool_access_mask |= (u16)(1 << pool_id);
        } else {
            gki_cb.com.pool_access_mask &= (u16)~(1 << pool_id);
        }
        return 0;
    }
    return 1;
}

void gki_init_free_queue(u8 id, u16 size, u16 total, void *p_mem) {
    u16 i;
    u16 act_size;
    BUFFER_HDR_T *hdr;
    BUFFER_HDR_T *hdr1 = NULL;
    u32 *magic;
    s32 tempsize = size;

    tempsize = (tempsize + 3) & ~3;
    act_size = (u16)(tempsize + sizeof(BUFFER_HDR_T) + sizeof(u32));

    if (p_mem) {
        gki_cb.com.pool_start[id] = (u8 *)p_mem;
        gki_cb.com.pool_end[id] = (u8 *)p_mem + (act_size * total);
    }

    gki_cb.com.pool_size[id] = act_size;

    gki_cb.com.freeq[id].size = (u16)tempsize;
    gki_cb.com.freeq[id].total = total;
    gki_cb.com.freeq[id].cur_cnt = 0;
    gki_cb.com.freeq[id].max_cnt = 0;

    if (p_mem) {
        hdr = (BUFFER_HDR_T *)p_mem;
        gki_cb.com.freeq[id].p_first = hdr;
        for (i = 0; i < total; i++) {
            hdr->task_id = GKI_INVALID_TASK;
            hdr->q_id = id;
            hdr->status = BUF_STATUS_FREE;
            magic = (u32 *)((u8 *)hdr + sizeof(BUFFER_HDR_T) + tempsize);
            *magic = MAGIC_NO;
            hdr1 = hdr;
            hdr = (BUFFER_HDR_T *)((u8 *)hdr + act_size);
            hdr1->p_next = hdr;
        }
        hdr1->p_next = NULL;
        gki_cb.com.freeq[id].p_last = hdr1;
    }
}

void gki_buffer_init(void) {
    u8 i, tt, mb;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    for (tt = 0; tt < GKI_MAX_TASKS; tt++) {
        for (mb = 0; mb < 4; mb++) {
            p_cb->OSTaskQFirst[tt][mb] = NULL;
            p_cb->OSTaskQLast[tt][mb] = NULL;
        }
    }

    for (tt = 0; tt < GKI_NUM_TOTAL_BUF_POOLS; tt++) {
        p_cb->pool_start[tt] = NULL;
        p_cb->pool_end[tt] = NULL;
        p_cb->pool_size[tt] = 0;

        p_cb->freeq[tt].p_first = 0;
        p_cb->freeq[tt].p_last = 0;
        p_cb->freeq[tt].size = 0;
        p_cb->freeq[tt].total = 0;
        p_cb->freeq[tt].cur_cnt = 0;
        p_cb->freeq[tt].max_cnt = 0;
    }

    p_cb->pool_access_mask = 0xFFF0;

    gki_init_free_queue(0, 0x40, 0x30, p_cb->bufpool0);
    gki_init_free_queue(1, 0x80, 0x1A, p_cb->bufpool1);
    gki_init_free_queue(2, 0x294, 0x2D, p_cb->bufpool2);
    gki_init_free_queue(3, 0x708, 0x1E, p_cb->bufpool3);
    gki_init_free_queue(4, 0x2000, 0x9, p_cb->bufpool4);

    for (i = 0; i < GKI_NUM_FIXED_BUF_POOLS; i++) {
        p_cb->pool_list[i] = i;
    }

    p_cb->curr_total_no_of_pools = GKI_NUM_FIXED_BUF_POOLS;
}

void GKI_init_q(BUFFER_Q *p_q) {
    p_q->p_first = p_q->p_last = NULL;
    p_q->count = 0;
}

void *GKI_getbuf(u16 size) {
    u8 i;
    FREE_QUEUE_T *Q;
    BUFFER_HDR_T *p_hdr;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    if (size == 0) {
        GKI_exception(GKI_ERROR_GETBUF_ZERO, "getbuf: Size is zero");
        return NULL;
    }

    for (i = 0; i < p_cb->curr_total_no_of_pools; i++) {
        if (size <= p_cb->freeq[p_cb->pool_list[i]].size) {
            break;
        }
    }

    if (i == p_cb->curr_total_no_of_pools) {
        GKI_exception(GKI_ERROR_OUT_OF_BUFFERS, "getbuf: Size is too big");
        return NULL;
    }

    GKI_disable();

    for (; i < p_cb->curr_total_no_of_pools; i++) {
        if (((u16)1 << p_cb->pool_list[i]) & p_cb->pool_access_mask) {
            continue;
        }

        Q = &p_cb->freeq[p_cb->pool_list[i]];
        if (Q->cur_cnt < Q->total) {
            p_hdr = Q->p_first;
            Q->p_first = p_hdr->p_next;

            if (!Q->p_first) {
                Q->p_last = NULL;
            }

            if (++Q->cur_cnt > Q->max_cnt) {
                Q->max_cnt = Q->cur_cnt;
            }

            GKI_enable();

            p_hdr->task_id = GKI_get_taskid();
            p_hdr->status = BUF_STATUS_UNLINKED;
            p_hdr->p_next = NULL;
            p_hdr->Type = 0;
            return (void *)((u8 *)p_hdr + sizeof(BUFFER_HDR_T));
        }
    }

    GKI_enable();
    return NULL;
}

void *GKI_getpoolbuf(u8 pool_id) {
    FREE_QUEUE_T *Q;
    BUFFER_HDR_T *p_hdr;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    if (pool_id >= GKI_NUM_TOTAL_BUF_POOLS) {
        return NULL;
    }

    GKI_disable();

    Q = &p_cb->freeq[pool_id];
    if (Q->cur_cnt < Q->total) {
        p_hdr = Q->p_first;
        Q->p_first = p_hdr->p_next;

        if (!Q->p_first) {
            Q->p_last = NULL;
        }

        if (++Q->cur_cnt > Q->max_cnt) {
            Q->max_cnt = Q->cur_cnt;
        }

        GKI_enable();

        p_hdr->task_id = GKI_get_taskid();
        p_hdr->status = BUF_STATUS_UNLINKED;
        p_hdr->p_next = NULL;
        p_hdr->Type = 0;
        return (void *)((u8 *)p_hdr + sizeof(BUFFER_HDR_T));
    }

    GKI_enable();
    return GKI_getbuf(p_cb->freeq[pool_id].size);
}

void GKI_freebuf(void *p_buf) {
    FREE_QUEUE_T *Q;
    BUFFER_HDR_T *p_hdr;

    if (!p_buf || gki_chk_buf_damage(p_buf)) {
        GKI_exception(GKI_ERROR_BUF_CORRUPTED, "Free - Buf Corrupted");
        return;
    }

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));

    if (p_hdr->status != BUF_STATUS_UNLINKED) {
        GKI_exception(GKI_ERROR_FREEBUF_BUF_LINKED, "Freeing Linked Buf");
        return;
    }

    if (p_hdr->q_id >= GKI_NUM_TOTAL_BUF_POOLS) {
        GKI_exception(GKI_ERROR_FREEBUF_BAD_QID, "Bad Buf QId");
        return;
    }

    GKI_disable();

    Q = &gki_cb.com.freeq[p_hdr->q_id];
    if (Q->p_last) {
        Q->p_last->p_next = p_hdr;
    } else {
        Q->p_first = p_hdr;
    }

    Q->p_last = p_hdr;
    p_hdr->p_next = NULL;
    p_hdr->status = BUF_STATUS_FREE;
    p_hdr->task_id = GKI_INVALID_TASK;
    if (Q->cur_cnt > 0) {
        Q->cur_cnt--;
    }

    GKI_enable();
}

u16 GKI_get_buf_size(void *p_buf) {
    BUFFER_HDR_T *p_hdr;

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));
    if ((u32)p_hdr & 1) {
        return 0;
    }

    if (p_hdr->q_id < GKI_NUM_TOTAL_BUF_POOLS) {
        return gki_cb.com.freeq[p_hdr->q_id].size;
    }

    return 0;
}

void GKI_send_msg(u8 task_id, u8 mbox, void *msg) {
    BUFFER_HDR_T *p_hdr;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    if (task_id >= GKI_MAX_TASKS || mbox >= 4 || p_cb->OSRdyTbl[task_id] == 0) {
        GKI_exception(GKI_ERROR_SEND_MSG_BAD_DEST, "Sending to unknown dest");
        GKI_freebuf(msg);
        return;
    }

    if (gki_chk_buf_damage(msg)) {
        GKI_exception(GKI_ERROR_BUF_CORRUPTED, "Send - Buffer corrupted");
        return;
    }

    p_hdr = (BUFFER_HDR_T *)((u8 *)msg - sizeof(BUFFER_HDR_T));

    if (p_hdr->status != BUF_STATUS_UNLINKED) {
        GKI_exception(GKI_ERROR_SEND_MSG_BUF_LINKED, "Send - buffer linked");
        return;
    }

    GKI_disable();

    if (p_cb->OSTaskQFirst[task_id][mbox]) {
        p_cb->OSTaskQLast[task_id][mbox]->p_next = p_hdr;
    } else {
        p_cb->OSTaskQFirst[task_id][mbox] = p_hdr;
    }

    p_cb->OSTaskQLast[task_id][mbox] = p_hdr;

    p_hdr->p_next = NULL;
    p_hdr->status = BUF_STATUS_QUEUED;
    p_hdr->task_id = task_id;

    GKI_enable();

    GKI_send_event(task_id, (u16)(1 << mbox));
}

void *GKI_read_mbox(u8 mbox) {
    u8 task_id = GKI_get_taskid();
    void *p_buf = NULL;
    BUFFER_HDR_T *p_hdr;

    if (task_id >= GKI_MAX_TASKS || mbox >= 4) {
        return NULL;
    }

    GKI_disable();

    if (gki_cb.com.OSTaskQFirst[task_id][mbox]) {
        p_hdr = gki_cb.com.OSTaskQFirst[task_id][mbox];
        gki_cb.com.OSTaskQFirst[task_id][mbox] = p_hdr->p_next;

        p_hdr->p_next = NULL;
        p_hdr->status = BUF_STATUS_UNLINKED;

        p_buf = (u8 *)p_hdr + sizeof(BUFFER_HDR_T);
    }

    GKI_enable();

    return p_buf;
}

void GKI_enqueue(BUFFER_Q *p_q, void *p_buf) {
    BUFFER_HDR_T *p_hdr;

    if (gki_chk_buf_damage(p_buf)) {
        GKI_exception(GKI_ERROR_BUF_CORRUPTED, "Enqueue - Buffer corrupted");
        return;
    }

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));

    if (p_hdr->status != BUF_STATUS_UNLINKED) {
        GKI_exception(GKI_ERROR_ENQUEUE_BUF_LINKED, "Eneueue - buf already linked");
        return;
    }

    GKI_disable();

    if (p_q->p_first) {
        BUFFER_HDR_T *p_last_hdr = (BUFFER_HDR_T *)((u8 *)p_q->p_last - sizeof(BUFFER_HDR_T));
        p_last_hdr->p_next = p_hdr;
    } else {
        p_q->p_first = p_buf;
    }

    p_q->p_last = p_buf;
    p_q->count++;

    p_hdr->p_next = NULL;
    p_hdr->status = BUF_STATUS_QUEUED;

    GKI_enable();
}

void GKI_enqueue_head(BUFFER_Q *p_q, void *p_buf) {
    BUFFER_HDR_T *p_hdr;

    if (gki_chk_buf_damage(p_buf)) {
        GKI_exception(GKI_ERROR_BUF_CORRUPTED, "Enqueue - Buffer corrupted");
        return;
    }

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));

    if (p_hdr->status != BUF_STATUS_UNLINKED) {
        GKI_exception(GKI_ERROR_ENQUEUE_BUF_LINKED, "Eneueue head - buf already linked");
        return;
    }

    GKI_disable();

    if (p_q->p_first) {
        p_hdr->p_next = (BUFFER_HDR_T *)((u8 *)p_q->p_first - sizeof(BUFFER_HDR_T));
        p_q->p_first = p_buf;
    } else {
        p_q->p_first = p_buf;
        p_q->p_last = p_buf;
        p_hdr->p_next = NULL;
    }
    p_q->count++;

    p_hdr->status = BUF_STATUS_QUEUED;

    GKI_enable();
}

void *GKI_dequeue(BUFFER_Q *p_q) {
    BUFFER_HDR_T *p_hdr;

    GKI_disable();

    if (!p_q || !p_q->count) {
        GKI_enable();
        return NULL;
    }

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_q->p_first - sizeof(BUFFER_HDR_T));

    if (p_hdr->p_next) {
        p_q->p_first = ((u8 *)p_hdr->p_next + sizeof(BUFFER_HDR_T));
    } else {
        p_q->p_first = NULL;
        p_q->p_last = NULL;
    }

    p_q->count--;

    p_hdr->p_next = NULL;
    p_hdr->status = BUF_STATUS_UNLINKED;

    GKI_enable();

    return (u8 *)p_hdr + sizeof(BUFFER_HDR_T);
}

void *GKI_remove_from_queue(BUFFER_Q *p_q, void *p_buf) {
    BUFFER_HDR_T *p_prev;
    BUFFER_HDR_T *p_buf_hdr;

    GKI_disable();

    if (p_buf == p_q->p_first) {
        GKI_enable();
        return GKI_dequeue(p_q);
    }

    p_buf_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));
    p_prev = (BUFFER_HDR_T *)((u8 *)p_q->p_first - sizeof(BUFFER_HDR_T));

    for (; p_prev; p_prev = p_prev->p_next) {
        if (p_prev->p_next == p_buf_hdr) {
            p_prev->p_next = p_buf_hdr->p_next;

            if (p_buf == p_q->p_last) {
                p_q->p_last = p_prev + 1;
            }

            p_q->count--;

            p_buf_hdr->p_next = NULL;
            p_buf_hdr->status = BUF_STATUS_UNLINKED;

            GKI_enable();
            return p_buf;
        }
    }

    GKI_enable();
    return NULL;
}

void *GKI_getfirst(BUFFER_Q *p_q) {
    return p_q->p_first;
}

void *GKI_getnext(void *p_buf) {
    BUFFER_HDR_T *p_hdr;

    p_hdr = (BUFFER_HDR_T *)((u8 *)p_buf - sizeof(BUFFER_HDR_T));

    if (p_hdr->p_next) {
        return (u8 *)p_hdr->p_next + sizeof(BUFFER_HDR_T);
    } else {
        return NULL;
    }
}

u8 GKI_queue_is_empty(BUFFER_Q *p_q) {
    return (u8)(p_q->count == 0);
}

u8 GKI_create_pool(u16 size, u16 count, u8 permission, void *p_mem_pool) {
    u8 xx;
    u32 mem_needed;
    s32 tempsize = size;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    if (size > GKI_MAX_USER_BUF_SIZE) {
        return GKI_INVALID_POOL;
    }

    for (xx = 0; xx < GKI_NUM_TOTAL_BUF_POOLS; xx++) {
        if (!p_cb->pool_start[xx]) {
            break;
        }
    }

    if (xx == GKI_NUM_TOTAL_BUF_POOLS) {
        return GKI_INVALID_POOL;
    }

    tempsize = (tempsize + 3) & ~3;
    mem_needed = (u32)((tempsize + sizeof(BUFFER_HDR_T) + sizeof(u32)) * count);

    if (!p_mem_pool) {
        p_mem_pool = GKI_os_malloc(mem_needed);
    }

    if (p_mem_pool) {
        gki_init_free_queue(xx, size, count, p_mem_pool);
        gki_add_to_pool_list(xx);
        gki_set_pool_permission(xx, permission);
        p_cb->curr_total_no_of_pools++;
        return xx;
    } else {
        return GKI_INVALID_POOL;
    }
}

void GKI_delete_pool(u8 pool_id) {
    FREE_QUEUE_T *Q;
    tGKI_COM_CB *p_cb = &gki_cb.com;

    if (pool_id >= GKI_NUM_TOTAL_BUF_POOLS || !p_cb->pool_start[pool_id]) {
        return;
    }

    GKI_disable();
    Q = &p_cb->freeq[pool_id];

    if (!Q->cur_cnt) {
        Q->size = 0;
        Q->total = 0;
        Q->cur_cnt = 0;
        Q->max_cnt = 0;
        Q->p_first = NULL;
        Q->p_last = NULL;

        GKI_os_free(p_cb->pool_start[pool_id]);

        p_cb->pool_start[pool_id] = NULL;
        p_cb->pool_end[pool_id] = NULL;
        p_cb->pool_size[pool_id] = 0;

        gki_remove_from_pool_list(pool_id);
        p_cb->curr_total_no_of_pools--;
    } else {
        GKI_exception(GKI_ERROR_DELETE_POOL_BAD_QID, "Deleting bad pool");
    }

    GKI_enable();
}
