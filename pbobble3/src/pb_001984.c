/* ROM 0x001984: exception handler tail printing saved fault value A5-0x2500 via Pb_0056B2, masking interrupts, and halting at 0x0019A6. */
#include "pb_auto.h"

int Pb_001984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;
    int rc;

    r->a[7] += 10u;                                 /* 0x001984 lea.l $a(a7), a7 */
    d1 = rd32(m, r->a[5] - 0x2500u);                /* 0x001988 move.l -$2500(a5), d1 */
    r->d[1] = d1;

    push_word(m, r, 0x0008u);                       /* 0x00198C move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x001990 move.l d0, -(a7) */
    push_word(m, r, 0x0002u);                       /* 0x001992 move.w #$2, -(a7) */
    push_long(m, r, d1);                            /* 0x001996 move.l d1, -(a7) */
    push_long(m, r, 0x0000199Eu);                   /* 0x001998 jsr $56b2.l */
    rc = Pb_0056B2(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 12u;                                 /* 0x00199E lea.l $c(a7), a7 */
    r->sr |= 0x0700u;                               /* 0x0019A2 ori.w #$700, sr */
    /* 0x0019A6 jmp $19a6.l: halt loop (capture exits at 0x0019A6) */
    return 0;
}
