/* ROM 0x06463E: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x0BDBEC): probe (A4+0x4A - 1 + D0.w, A4+0x46 + D1.w) via 0x0BDBEC and return ((A0+2).w - (A0).w) & 0x7FFF in D0.w. */
#include "pb_auto.h"

int Pb_06463E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint16_t d2w, d3w, d0w, d1w;
    uint32_t tmp;

    r->a[7] = save_sp;                              /* 0x06463E movem.l d2-d3, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);

    d2w = (uint16_t)r->d[0];                        /* 0x064642 move.w d0, d2 */
    d3w = (uint16_t)r->d[1];                        /* 0x064644 move.w d1, d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x064646 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x06464A move.w $4a(a4), d1 */
    d1w = (uint16_t)(d1w - 1u);                     /* 0x06464E subq.w #$1, d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    tmp = r->d[1];                                  /* 0x064650 exg.l d1, d0 */
    r->d[1] = r->d[0];
    r->d[0] = tmp;

    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + d2w)); /* 0x064652 add.w d2, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + d3w)); /* 0x064654 add.w d3, d0 */

    push_long(m, r, 0x0006465Cu);                   /* 0x064656 jsr $bdbec.l */
    r->pc = 0x000BDBECu;                            /* 0x0BDBEC holds ROM data table (0014 0014 0018 000e...) */
    return 0;

    d0w = rd16(m, r->a[0] + 2u);                    /* 0x06465C move.w $2(a0), d0 */
    d0w = (uint16_t)(d0w - rd16(m, r->a[0]));       /* 0x064660 sub.w (a0), d0 */
    d0w &= 0x7FFFu;                                 /* 0x064662 andi.w #$7fff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x064666 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x06466A rts */
    return 0;
}
