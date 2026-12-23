/* ROM 0x0541EA: call Kk_09752A with a zero byte argument, return its result (D0 = 0 when the ring buffer is full, else 1) */
#include "kk_auto.h"

int Kk_0541EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0541EA: move.b #$0, -(a7) */
    r->a[7] = sp - 2u;
    wr8(m, r->a[7], 0u);

    /* 0x0541EE: jsr $9752A */
    push_long(m, r, 0x0541F4u);
    if (Kk_09752A(m, r) < 0) return -1;   /* leaves D0 = 1, or 0 when the ring buffer is full */

    /* 0x0541F4: addq.l #$2, a7 */
    r->a[7] += 2u;

    /* 0x0541F6: rts */
    r->a[7] = sp + 4u;
    return 0;
}
