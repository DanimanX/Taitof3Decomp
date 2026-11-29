/* ROM 0x004540: probe the map cell between (A4+0x46, A4+0x4A-1) and the same
 * cell offset by (D0.w, D1.w): 0x0BD9C8 returns the record box in A0 and the
 * answer is the wrapped width (box+2 - box) & 0x7FFF in D0.w. */
#include "ea_auto.h"

int Ea_004540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3;
    uint32_t t;

    d2 = r->d[2];
    d3 = r->d[3];
    r->a[7] = sp - 8u;                             /* 0x004540 movem.l d2-d3,-(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);

    d2 = set_word(d2, (uint16_t)d0);               /* 0x004544 move.w d0,d2 */
    d3 = set_word(d3, (uint16_t)d1);               /* 0x004546 move.w d1,d3 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));      /* 0x004548 move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));      /* 0x00454C move.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)(d1 - 1u));        /* 0x004550 subq.w #1,d1 */
    t = d0;                                        /* 0x004552 exg.l d1,d0 */
    d0 = d1;
    d1 = t;
    d1 = set_word(d1, (uint16_t)(d1 + d2));        /* 0x004554 add.w d2,d1 */
    d0 = set_word(d0, (uint16_t)(d0 + d3));        /* 0x004556 add.w d3,d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00455Eu);                    /* 0x004558 jsr $bd9c8 */
    (void)Ea_0BD9C8(m, r);

    d0 = rd16(m, r->a[0] + 2u);                    /* 0x00455E move.w $2(a0),d0 */
    d0 = (d0 - rd16(m, r->a[0])) & 0xFFFFu;        /* 0x004562 sub.w (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(d0 & 0x7FFFu)); /* 0x004564 andi.w #$7fff,d0 */

    r->d[2] = rd32(m, r->a[7] + 0u);               /* 0x004568 movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                             /* 0x00456C rts */
    return 0;
}
