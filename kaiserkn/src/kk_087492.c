/* ROM 0x087492: queue packed-RGB palette upload via 0x0027FA, yielding 1 frame via 0x000A86 while DMA queue is full. */
#include "kk_auto.h"

int Kk_087492(const f3mem_t *m, f3regs_t *r)
{
    uint16_t seq;

    if (r->pc == 0x0874A0u) {                                        /* back from the yield */
        r->a[7] += 2u;                                             /* 0x0874A0 addq.l #$2,a7 ; 0x0874A2 bra.b $87492 */
    }
    seq = rd16(m, r->a[5] - 0x016Cu);                              /* the queue routines give each entry a new number */

    push_long(m, r, 0x00087496u);                                  /* 0x087492 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }

    if (rd16(m, r->a[5] - 0x016Cu) == seq) {                       /* 0x087496 beq.b $874a4: Z=0 when the queue is full */
        push_word(m, r, 1u);                                       /* 0x087498 move.w #$1,-(a7) */
        push_long(m, r, 0x000874A0u);                              /* 0x08749C jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x0874A4 rts */
    return 0;
}
