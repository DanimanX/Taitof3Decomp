/* ROM 0x0B955C: launch one particle/debris struct (A2) with velocity D0.
 * Sets +0x10 = 0x10000 and bails out immediately when the game flag at
 * A5-0x85E (0x4077A2) is set:
 *
 *   0B955C  long 0x10000 -> +0x10 ; if w[A5-0x85E] != 0 rts
 *   0B956C  if w[A5-0xAC4] == 0 neg.l d0        (direction flip)
 *   0B9574  long d0 -> +0x14 ; word 0 -> +0x18 ; word 0 -> +0x0E
 *   0B9580  long 0 -> +0x04 ; long 0 -> +0x08
 *   0B9588  word [A5-0xAC2] -> +0x04 ; word [A5-0xAC0] -> +0x08
 *   0B9594  word +0x08 -= 0x10
 *   0B959A  A6 = 0x0B95A2 (the tick body) ; long A6 -> (A2) ; rts
 *
 * The .w stores into +0x04/+0x08 hit the HIGH words of those longs. */
#include "ea_auto.h"

int Ea_0B955C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];

    wr32(m, a2 + 0x10u, 0x00010000u);                  /* 0x0B955C move.l #$10000,$10(a2) */
    if ((uint16_t)rd16(m, a5 - 0x085Eu) != 0u) {       /* 0x0B9564 tst.w ; 0x0B9568 beq */
        r->a[7] = sp + 4u;                             /* 0x0B956A rts */
        return 0;
    }

    if ((uint16_t)rd16(m, a5 - 0x0AC4u) == 0u)         /* 0x0B956C tst.w ; 0x0B9570 bne */
        r->d[0] = 0u - r->d[0];                        /* 0x0B9572 neg.l d0 */

    wr32(m, a2 + 0x14u, r->d[0]);                      /* 0x0B9574 move.l d0,$14(a2) */
    wr16(m, a2 + 0x18u, 0u);                           /* 0x0B9578 clr.w $18(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                           /* 0x0B957C clr.w $e(a2) */
    wr32(m, a2 + 0x04u, 0u);                           /* 0x0B9580 clr.l $4(a2) */
    wr32(m, a2 + 0x08u, 0u);                           /* 0x0B9584 clr.l $8(a2) */
    wr16(m, a2 + 0x04u, rd16(m, a5 - 0x0AC2u));        /* 0x0B9588 move.w -$ac2(a5),$4(a2) */
    wr16(m, a2 + 0x08u, rd16(m, a5 - 0x0AC0u));        /* 0x0B958E move.w -$ac0(a5),$8(a2) */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) - 0x0010u)); /* 0x0B9594 subi.w #$10 */
    r->a[6] = 0x000B95A2u;                             /* 0x0B959A lea $b95a2(pc),a6 */
    wr32(m, a2, r->a[6]);                              /* 0x0B959E move.l a6,(a2) */
    r->a[7] = sp + 4u;                                 /* 0x0B95A0 rts */
    return 0;
}
