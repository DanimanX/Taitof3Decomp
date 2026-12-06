/* ROM 0x015A0C: type 5 wall check, left screen edge: x - 1 + x0 of the hit
 * box below 8 snaps x back to the previous x, zeroes the x fraction /8 and
 * sets the left-wall (+1 bit 3) and horizontal-hit (bit 1) flags.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u) /* cmpi.w #b,a ; bmi */

static int s_015A0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7;

    /* 0x015A0C movem.l d3-d7/a0-a1/a6,-(a7) (restored by the movem.l at the end) */
    d7 = rd16(m, a6 + 6u);                     /* 0x015A10 move.w $6(a6),d7 */
    d7 = (uint16_t)(d7 - 1u);                  /* 0x015A14 subq.w #1,d7 */
    d7 = (uint16_t)(d7 + rd16(m, r->a[4] + 0u)); /* 0x015A16 add.w (a4),d7 */
    if (MI(d7, 8u)) {                          /* 0x015A18 cmpi.w #8,d7 ; 0x015A1C bpl.s -> 0x015A38 */
        wr16(m, a6 + 6u, rd16(m, a6 + 0x1Au)); /* 0x015A1E move.w $1A(a6),$6(a6) */
        wr16(m, a6 + 8u, 0xFFFFu);             /* 0x015A24 move.w #$FFFF,$8(a6) */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x08u)); /* 0x015A2A bset #3,$1(a6) */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x015A2E bset #1,$1(a6) */
    }
    r->a[7] += 4u;                             /* 0x015A36 movem.l (a7)+ ; 0x015A3A rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_015A0C (unchanged translation). */
int Bb_015A0C(const f3mem_t *m, f3regs_t *r)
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
    rc = s_015A0C(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
