/* ROM 0x064610: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x0BDAC8): probe (A4+0x46+D1.w, A4+0x4A-1+D0.w) via 0x0BDAC8 and return (A0+2 - A0) & 0x7FFF in D0.w. */
#include "pb_auto.h"

int Pb_064610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t tmp;
    uint16_t d0w;

    r->a[7] = save_sp;                              /* 0x064610 movem.l d2-d3, -(a7) */
    wr32(m, save_sp + 0u, d2);
    wr32(m, save_sp + 4u, d3);

    d2 = set_word(d2, (uint16_t)d0);                /* 0x064614 move.w d0, d2 */
    d3 = set_word(d3, (uint16_t)d1);                /* 0x064616 move.w d1, d3 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));       /* 0x064618 move.w $46(a4), d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));       /* 0x06461C move.w $4a(a4), d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x064620 subq.w #$1, d1 */
    tmp = d0;                                       /* 0x064622 exg.l d1, d0 */
    d0 = d1;
    d1 = tmp;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x064624 add.w d2, d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x064626 add.w d3, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;

    push_long(m, r, 0x0006462Eu);                   /* 0x064628 jsr $bdac8.l */
    r->pc = 0x000BDAC8u;                            /* 0x0BDAC8 holds ROM data table (0002 6150...) */
    return 0;

    d0w = rd16(m, r->a[0] + 0x0002u);               /* 0x06462E move.w $2(a0), d0 */
    d0w = (uint16_t)(d0w - rd16(m, r->a[0]));       /* 0x064632 sub.w (a0), d0 */
    d0w &= 0x7FFFu;                                 /* 0x064634 andi.w #$7fff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x064638 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x06463C rts */
    return 0;
}
