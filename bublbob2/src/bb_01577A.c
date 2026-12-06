/* ROM 0x01577A: type 5 wall check, right screen edge: x + 1 + x1 of the hit
 * box past 0x130 snaps x back to the previous x, zeroes the x fraction /8 and
 * sets the right-wall (+1 bit 2) and horizontal-hit (bit 1) flags.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u) /* cmpi.w #b,a ; bmi */
#define PL(a, b) (!MI(a, b))

static int s_01577A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7;

    /* 0x01577A movem.l d3-d7/a0-a1/a6,-(a7) (restored by the movem.l at the end) */
    d7 = rd16(m, a6 + 6u);                     /* 0x01577C move.w $6(a6),d7 */
    d7 = (uint16_t)(d7 + 1u);                  /* 0x015780 addq.w #1,d7 */
    d7 = (uint16_t)(d7 + rd16(m, r->a[4] + 2u)); /* 0x015782 add.w $2(a4),d7 */
    if (PL(d7, 0x130u)) {                      /* 0x015786 cmpi.w #$130,d7 ; 0x01578A bmi.s -> 0x0157A4 */
        wr16(m, a6 + 6u, rd16(m, a6 + 0x1Au)); /* 0x01578C move.w $1A(a6),$6(a6) */
        wr16(m, a6 + 8u, 0xFFFFu);             /* 0x015792 move.w #$FFFF,$8(a6) */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x04u)); /* 0x015798 bset #2,$1(a6) */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x01579E bset #1,$1(a6) */
    }
    r->a[7] += 4u;                             /* 0x0157A4 movem.l (a7)+ ; 0x0157A8 rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_01577A (unchanged translation). */
int Bb_01577A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x20u;                    /* movem.l d3-d7/a0-a1/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[3]);
    wr32(m, r->a[7] + 0x04u, r->d[4]);
    wr32(m, r->a[7] + 0x08u, r->d[5]);
    wr32(m, r->a[7] + 0x0Cu, r->d[6]);
    wr32(m, r->a[7] + 0x10u, r->d[7]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[1]);
    wr32(m, r->a[7] + 0x1Cu, r->a[6]);
    rc = s_01577A(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
