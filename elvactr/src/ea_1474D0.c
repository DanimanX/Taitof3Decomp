/* ROM 0x1474D0: push one sprite-attribute record (0x12 bytes) onto the queue
 * whose top pointer lives at A5+0x1D00, if the queue is not empty:
 *
 *   1474D0  tst.w $1cf0(a5) ; beq exit
 *   1474D6  a0 = long[A5+0x1D00]
 *   1474DA  clr.w -(a0) ; clr.w -(a0) ; move.w #$80,-(a0)
 *   1474E2  d1.w, d0.w, d4.w, d4.w pushed downwards, then long d6
 *   1474EC  subq.w #1,$1cf0(a5) ; long[A5+0x1D00] = a0 ; rts
 */
#include "ea_auto.h"

int Ea_1474D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d4 = (uint16_t)r->d[4];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF0u) != 0u) {          /* 0x1474D0 tst.w ; 0x1474D4 beq */
        a0 = rd32(m, a5 + 0x1D00u);             /* 0x1474D6 movea.l */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x1474DA clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x1474DC clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0x0080u);         /* 0x1474DE move.w #$80,-(a0) */
        a0 -= 2u; wr16(m, a0, d1);              /* 0x1474E2 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, d0);              /* 0x1474E4 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x1474E6 move.w d4,-(a0) */
        a0 -= 2u; wr16(m, a0, d4);              /* 0x1474E8 move.w d4,-(a0) */
        a0 -= 4u; wr32(m, a0, r->d[6]);         /* 0x1474EA move.l d6,-(a0) */
        wr16(m, a5 + 0x1CF0u,                  /* 0x1474EC subq.w #1,$1cf0(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);              /* 0x1474F0 move.l a0,$1d00(a5) */
        r->a[0] = a0;                           /* the movea.l leaves A0 there */
    }
    r->a[7] = sp + 4u;                          /* 0x1474F4 rts */
    return 0;
}
