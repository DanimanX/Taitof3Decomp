/* ROM 0x1475DA: push one 18-byte sprite/line record on the queue whose head
 * pointer is A5+0x1D1C, when the free counter A5+0x1CFE is non-zero: two zero
 * words, the depth word 0x80, D1, D0, D4, D4 and finally the long in D6.
 *
 *   1475DA  tst.w $1cfe(a5) ; beq 1475FE
 *   1475E0  movea.l $1d1c(a5),a0
 *   1475E4..1475F4  eight predecrement pushes (16 bytes + long)
 *   1475F6  subq.w #$1,$1cfe(a5) ; move.l a0,$1d1c(a5) ; rts */
#include "ea_auto.h"

int Ea_1475DA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CFEu) == 0u)                /* 0x1475DA tst/beq */
        goto L_1475FE;

    a0 = rd32(m, a5 + 0x1D1Cu);                     /* 0x1475E0 movea.l $1d1c(a5),a0 */
    wr16(m, a0 - 2u, 0u);                           /* 0x1475E4 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x1475E6 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0080u);                      /* 0x1475E8 move.w #$80,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);            /* 0x1475EC move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[0]);            /* 0x1475EE move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475F0 move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[4]);            /* 0x1475F2 move.w d4,-(a0) */
    a0 -= 2u;
    wr32(m, a0 - 4u, r->d[6]);                      /* 0x1475F4 move.l d6,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CFEu,                           /* 0x1475F6 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, a0);                      /* 0x1475FA move.l a0,$1d1c(a5) */
    r->a[0] = a0;

L_1475FE:
    r->a[7] += 4u;                                  /* 0x1475FE rts */
    return 0;
}
