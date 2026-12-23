/* ROM 0x0874A6: queue palette zero-fill via 0x002812, yielding 1 frame via 0x000A86 while DMA queue is full. */
#include "kk_auto.h"

int Kk_0874A6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t seq;

    if (r->pc == 0x0874B4u) {                                        /* back from the yield */
        r->a[7] += 2u;                                             /* 0x0874B4 addq.l #$2,a7 ; 0x0874B6 bra.b $874a6 */
    }
    seq = rd16(m, r->a[5] - 0x016Cu);                              /* the queue routines give each entry a new number */

    push_long(m, r, 0x000874AAu);                                  /* 0x0874A6 jsr $2812.w */
    if (Kk_002812(m, r) < 0) {
        return -1;
    }

    if (rd16(m, r->a[5] - 0x016Cu) == seq) {                       /* 0x0874AA beq.b $874b8: Z=0 when the queue is full */
        push_word(m, r, 1u);                                       /* 0x0874AC move.w #$1,-(a7) */
        push_long(m, r, 0x000874B4u);                              /* 0x0874B0 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x0874B8 rts */
    return 0;
}
