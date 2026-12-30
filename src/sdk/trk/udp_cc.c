#include <common.h>

int udp_cc_post_stop(void) { return -1; }
int udp_cc_pre_continue(void) { return -1; }
int udp_cc_peek(void) { return 0; }
int udp_cc_write(const void* data, int size) { (void)data; (void)size; return 0; }
int udp_cc_read(void* data, int size) { (void)data; (void)size; return 0; }
int udp_cc_close(void) { return -1; }
int udp_cc_open(void) { return -1; }
int udp_cc_shutdown(void) { return -1; }
int udp_cc_initialize(void* flagOut, void* cb) { (void)flagOut; (void)cb; return -1; }
