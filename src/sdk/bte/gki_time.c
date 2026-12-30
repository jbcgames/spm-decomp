#include <common.h>

typedef struct _tle {
    struct _tle *p_next;
    struct _tle *p_prev;
    void *param;
    s32 ticks;
    s32 ticks_initial;
    u16 event;
    u8 in_use;
} TIMER_LIST_ENT;

typedef struct {
    TIMER_LIST_ENT *p_first;
    TIMER_LIST_ENT *p_last;
    s32 last_ticks;
} TIMER_LIST_Q;

typedef struct {
    u8 pad0[0x28828];
    u32 OSTicks;
    u8 pad1[0x28838 - 0x2882C];
    s32 OSTicksTilExp;
    s32 OSNumOrigTicks;
    s32 OSWaitTmr[8];
    s32 OSTaskTmr0[8];
    s32 OSTaskTmr0R[8];
    s32 OSTaskTmr1[8];
    s32 OSTaskTmr1R[8];
    u8 pad2[0x28AE0 - 0x288E0];
} tGKI_CB;

extern tGKI_CB gki_cb;
extern u8 GKI_get_taskid(void);
extern void GKI_disable(void);
extern void GKI_enable(void);

void gki_timers_init(void);
u32 GKI_get_tick_count(void);
void GKI_start_timer(u8 tnum, s32 ticks, s32 is_continuous);
void GKI_stop_timer(u8 tnum);
void GKI_init_timer_list(TIMER_LIST_Q *p_timer_listq);
u16 GKI_update_timer_list(TIMER_LIST_Q *p_timer_listq, s32 num_units_since_last_update);
void GKI_add_to_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);
void GKI_remove_from_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle);

void gki_timers_init(void) {
    u8 tt;
    gki_cb.OSTicksTilExp = 0;
    gki_cb.OSNumOrigTicks = 0;
    for (tt = 0; tt < 8; tt++) {
        gki_cb.OSWaitTmr[tt] = 0;
        gki_cb.OSTaskTmr0[tt] = 0;
        gki_cb.OSTaskTmr0R[tt] = 0;
        gki_cb.OSTaskTmr1[tt] = 0;
        gki_cb.OSTaskTmr1R[tt] = 0;
    }
}

u32 GKI_get_tick_count(void) {
    return gki_cb.OSTicks;
}

void GKI_start_timer(u8 tnum, s32 ticks, s32 is_continuous) {
    s32 reload;
    s32 orig_ticks;
    u8 task_id = GKI_get_taskid();
    s32 bad_timer = 0;

    if (ticks <= 0) {
        ticks = 1;
    }

    orig_ticks = ticks;
    if (is_continuous) {
        reload = ticks;
    } else {
        reload = 0;
    }

    GKI_disable();

    if (0x7FFFFFFF - (gki_cb.OSNumOrigTicks - gki_cb.OSTicksTilExp) > ticks) {
        ticks += gki_cb.OSNumOrigTicks - gki_cb.OSTicksTilExp;
    } else {
        ticks = 0x7FFFFFFF;
    }

    switch (tnum) {
        case 0:
            gki_cb.OSTaskTmr0R[task_id] = reload;
            gki_cb.OSTaskTmr0[task_id] = ticks;
            break;
        case 1:
            gki_cb.OSTaskTmr1R[task_id] = reload;
            gki_cb.OSTaskTmr1[task_id] = ticks;
            break;
        default:
            bad_timer = 1;
            break;
    }

    if (!bad_timer) {
        if (orig_ticks > 0) {
            if (gki_cb.OSNumOrigTicks == 0 || (orig_ticks < gki_cb.OSTicksTilExp && gki_cb.OSTicksTilExp > 0)) {
                gki_cb.OSNumOrigTicks = orig_ticks + (gki_cb.OSNumOrigTicks - gki_cb.OSTicksTilExp);
                gki_cb.OSTicksTilExp = orig_ticks;
            }
        }
    }

    GKI_enable();
}

void GKI_stop_timer(u8 tnum) {
    u8 task_id = GKI_get_taskid();

    switch (tnum) {
        case 0:
            gki_cb.OSTaskTmr0R[task_id] = 0;
            gki_cb.OSTaskTmr0[task_id] = 0;
            break;
        case 1:
            gki_cb.OSTaskTmr1R[task_id] = 0;
            gki_cb.OSTaskTmr1[task_id] = 0;
            break;
        default:
            break;
    }
}

void GKI_init_timer_list(TIMER_LIST_Q *p_timer_listq) {
    p_timer_listq->p_first = NULL;
    p_timer_listq->p_last = NULL;
    p_timer_listq->last_ticks = 0;
}

u16 GKI_update_timer_list(TIMER_LIST_Q *p_timer_listq, s32 num_units_since_last_update) {
    TIMER_LIST_ENT *p_tle;
    u16 num_time_out = 0;
    s32 rem_ticks;
    s32 temp_ticks;

    p_tle = p_timer_listq->p_first;
    while (p_tle != NULL && p_tle->ticks <= 0) {
        num_time_out++;
        p_tle = p_tle->p_next;
    }

    rem_ticks = num_units_since_last_update;
    while (p_tle != NULL && rem_ticks > 0) {
        temp_ticks = p_tle->ticks;
        p_tle->ticks -= rem_ticks;
        if (p_tle->ticks <= 0) {
            p_tle->ticks = 0;
            num_time_out++;
        }
        rem_ticks -= temp_ticks;
        p_tle = p_tle->p_next;
    }

    if (p_timer_listq->last_ticks > 0) {
        p_timer_listq->last_ticks -= num_units_since_last_update;
        if (p_timer_listq->last_ticks < 0) {
            p_timer_listq->last_ticks = 0;
        }
    }

    return num_time_out;
}

void GKI_add_to_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle) {
    TIMER_LIST_ENT *p_temp;

    if (p_tle->ticks < 0) {
        return;
    }

    if (p_tle->ticks >= p_timer_listq->last_ticks) {
        if (p_timer_listq->p_first == NULL) {
            p_timer_listq->p_first = p_tle;
        } else {
            if (p_timer_listq->p_last != NULL) {
                p_timer_listq->p_last->p_next = p_tle;
            }
            p_tle->p_prev = p_timer_listq->p_last;
        }
        p_tle->p_next = NULL;
        p_timer_listq->p_last = p_tle;
        p_tle->ticks -= p_timer_listq->last_ticks;
        p_timer_listq->last_ticks = p_tle->ticks + p_timer_listq->last_ticks;
    } else {
        p_temp = p_timer_listq->p_first;
        while (p_tle->ticks > p_temp->ticks) {
            if (p_temp->ticks > 0) {
                p_tle->ticks -= p_temp->ticks;
            }
            p_temp = p_temp->p_next;
        }
        if (p_temp == p_timer_listq->p_first) {
            p_tle->p_next = p_timer_listq->p_first;
            p_timer_listq->p_first->p_prev = p_tle;
            p_timer_listq->p_first = p_tle;
        } else {
            p_temp->p_prev->p_next = p_tle;
            p_tle->p_prev = p_temp->p_prev;
            p_temp->p_prev = p_tle;
            p_tle->p_next = p_temp;
        }
        p_temp->ticks -= p_tle->ticks;
    }

    p_tle->in_use = 1;
}

void GKI_remove_from_timer_list(TIMER_LIST_Q *p_timer_listq, TIMER_LIST_ENT *p_tle) {
    if (p_tle == NULL || !p_tle->in_use || p_timer_listq->p_first == NULL) {
        return;
    }

    if (p_tle->p_next != NULL) {
        p_tle->p_next->ticks += p_tle->ticks;
    } else {
        p_timer_listq->last_ticks -= p_tle->ticks;
    }

    if (p_timer_listq->p_first == p_tle) {
        p_timer_listq->p_first = p_tle->p_next;
        if (p_timer_listq->p_first != NULL) {
            p_timer_listq->p_first->p_prev = NULL;
        }
        if (p_timer_listq->p_last == p_tle) {
            p_timer_listq->p_last = NULL;
        }
    } else if (p_timer_listq->p_last == p_tle) {
        p_timer_listq->p_last = p_tle->p_prev;
        if (p_timer_listq->p_last != NULL) {
            p_timer_listq->p_last->p_next = NULL;
        }
    } else {
        if (p_tle->p_next != NULL && p_tle->p_next->p_prev == p_tle) {
            p_tle->p_next->p_prev = p_tle->p_prev;
        } else {
            return;
        }
        if (p_tle->p_prev != NULL && p_tle->p_prev->p_next == p_tle) {
            p_tle->p_prev->p_next = p_tle->p_next;
        } else {
            return;
        }
    }

    p_tle->p_next = p_tle->p_prev = NULL;
    p_tle->ticks = (s32)0x80000000;
    p_tle->in_use = 0;
}
