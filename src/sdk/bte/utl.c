
#define NULL 0

extern void GKI_freebuf(void *p_buf);

void utl_freebuf(void **p);

void utl_freebuf(void **p) {
    if (*p != NULL) {
        GKI_freebuf(*p);
        *p = NULL;
    }
}
