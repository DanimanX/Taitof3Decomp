/* ROM 0x006388: draw slow-motion editor window (12x4) and "MIN-MAX" header at *(A5-0x562) via Pb_005F96/Pb_005688, reset A5-0x58C, and load delay (-*(A5-0x58E)>>1) before 63EE trap #5. */
#include "pb_auto.h"

int Pb_006388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7] - 16u;
    uint32_t a0;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x006388 movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    a0 = rd32(m, a5 - 0x0562u);                     /* 0x00638C movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x006390 move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x006392 move.w #$6, -(a7) */
    push_word(m, r, 0x0004u);                       /* 0x006396 move.w #$4, -(a7) */
    push_word(m, r, 0x000Cu);                       /* 0x00639A move.w #$c, -(a7) */
    push_long(m, r, 0x000063A4u);                   /* 0x00639E jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x0063A4 lea.l $a(a7), a7 */

    d0w = (uint16_t)(rd16(m, a0) + 1u);             /* 0x0063A8..0x0063AA move.w (a0), d0 ; addq.w #$1, d0 */
    d1w = (uint16_t)(rd16(m, a0 + 2u) + 1u);        /* 0x0063AC..0x0063B0 move.w $2(a0), d1 ; addq.w #$1, d1 */
    d0 = set_word(d0, d0w);
    d1 = set_word(d1, d1w);

    r->a[7] -= 8u;                                  /* 0x0063B2 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);

    push_word(m, r, 0x0008u);                       /* 0x0063B6 move.w #$8, -(a7) */
    d1w = (uint16_t)(d1w << 7);                     /* 0x0063BA lsl.w #$7, d1 */
    d0w = (uint16_t)(d0w + d0w);                    /* 0x0063BC add.w d0, d0 */
    d0w = (uint16_t)(d0w + d1w);                    /* 0x0063BE add.w d1, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0w;           /* 0x0063C0 ext.l d0 */
    d0 += 0x0061C000u;                              /* 0x0063C2 addi.l #$61c000, d0 */
    r->d[0] = d0;
    r->d[1] = set_word(d1, d1w);
    push_long(m, r, d0);                            /* 0x0063C8 move.l d0, -(a7) */
    push_long(m, r, 0x000064D8u);                   /* 0x0063CA move.l #$64d8, -(a7) */
    push_long(m, r, 0x000063D6u);                   /* 0x0063D0 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x0063D6 lea.l $a(a7), a7 */

    d0 = rd32(m, r->a[7] + 0u);                     /* 0x0063DA movem.l (a7)+, d0-d1 */
    d1 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr32(m, a5 - 0x058Cu, 0u);                      /* 0x0063DE move.l #$0, -$58c(a5) */
    d1w = rd16(m, a5 - 0x058Eu);                    /* 0x0063E6 move.w -$58e(a5), d1 */
    d1w = (uint16_t)(0u - d1w);                     /* 0x0063EA neg.w d1 */
    d1w >>= 1;                                      /* 0x0063EC lsr.w #$1, d1 */
    r->d[0] = d0;
    r->d[1] = set_word(d1, d1w);
    r->pc = 0x000063EEu;
    return 0;
}
