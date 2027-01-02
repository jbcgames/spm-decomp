#include <common.h>

void func_800c1d10(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g);
void func_800c1d10(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g) {
    volatile u16 *fifo = (volatile u16 *)0xCC008000;
    (void)d;
    *fifo = a; *fifo = a; *fifo = a;
    *fifo = b; *fifo = b; *fifo = b;
    *fifo = c; *fifo = c; *fifo = c;
    *fifo = e; *fifo = e; *fifo = e;
    *fifo = f; *fifo = f; *fifo = f;
    *fifo = g; *fifo = g; *fifo = g;
}
