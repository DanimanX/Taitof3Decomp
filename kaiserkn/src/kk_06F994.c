/* ROM 0x06F994: loop yielding 5 frames at 0x000A86 then queuing a palette rotation (0x443204, count 0x0D) via 0x002D2C. */
#include "kk_auto.h"

int Kk_06F994(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0006F994u:
        goto L_06F994;
    case 0x0006F99Cu:
        goto L_06F99C;
    default:
        return -1;
    }

L_06F99C:
    r->a[7] += 2u;                                                  /* 0x06F99C addq.l #$2, a7 */
    r->a[1] = 0x00443204u;                                          /* 0x06F99E lea.l $443204.l, a1 */
    r->d[0] = 0x0000000Du;                                          /* 0x06F9A4 moveq #$d, d0 */
    push_long(m, r, 0x0006F9AAu);                                   /* 0x06F9A6 jsr $2d2c.w */
    if (Kk_002D2C(m, r) < 0) {
        return -1;
    }
    /* 0x06F9AA bra.b $6f994 */

L_06F994:
    push_word(m, r, 0x0005u);                                       /* 0x06F994 move.w #$5, -(a7) */
    push_long(m, r, 0x0006F99Cu);                                   /* 0x06F998 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
