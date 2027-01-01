/* ROM 0x064600: three tile-probe helpers on object A4 coordinates (+0x46/+0x4A) calling ROM table addresses 0x0BDAF2, 0x0BDAC8, 0x0BDBEC. */
#include "pb_auto.h"

/* helper 0x064610: probe tile table at 0x0BDAC8 using (A4+0x4A - 1 + D0.w, A4+0x46 + D1.w) and return masked span. */
static int sub_064610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t save_sp;
    uint16_t d2w, d3w;
    uint32_t d0, d1, tmp;

    if (r->pc == 0x0006462Eu) {
        goto L_06462E;
    }

    d2w = (uint16_t)r->d[0];                        /* 0x064614 move.w d0, d2 */
    d3w = (uint16_t)r->d[1];                        /* 0x064616 move.w d1, d3 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));    /* 0x064618 move.w $46(a4), d0 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 1u)); /* 0x06461C..0x064620 move.w $4a(a4), d1 ; subq.w #$1, d1 */

    save_sp = r->a[7] - 8u;                         /* 0x064610 movem.l d2-d3, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);

    tmp = d1;                                       /* 0x064622 exg.l d1, d0 */
    d1 = d0;
    d0 = tmp;
    d1 = set_word(d1, (uint16_t)(d1 + d2w));        /* 0x064624 add.w d2, d1 */
    d0 = set_word(d0, (uint16_t)(d0 + d3w));        /* 0x064626 add.w d3, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_long(m, r, 0x0006462Eu);                   /* 0x064628 jsr $bdac8.l (ROM data table, not code) */
    r->pc = 0x000BDAC8u;
    return 0;

L_06462E:
    r->d[0] = set_word(r->d[0], (uint16_t)((rd16(m, r->a[0] + 2u) - rd16(m, r->a[0])) & 0x7FFFu)); /* 0x06462E..0x064634 move.w $2(a0), d0 ; sub.w (a0), d0 ; andi.w #$7fff, d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x064638 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->pc = rd32(m, r->a[7]);                       /* 0x06463C rts */
    r->a[7] += 4u;
    return 0;
}

/* helper 0x06463E: probe tile table at 0x0BDBEC using (A4+0x4A - 1 + D0.w, A4+0x46 + D1.w) and return masked span. */
static int sub_06463E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t save_sp;
    uint16_t d2w, d3w;
    uint32_t d0, d1, tmp;

    if (r->pc == 0x0006465Cu) {
        goto L_06465C;
    }

    d2w = (uint16_t)r->d[0];                        /* 0x064642 move.w d0, d2 */
    d3w = (uint16_t)r->d[1];                        /* 0x064644 move.w d1, d3 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));    /* 0x064646 move.w $46(a4), d0 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 1u)); /* 0x06464A..0x06464E move.w $4a(a4), d1 ; subq.w #$1, d1 */

    save_sp = r->a[7] - 8u;                         /* 0x06463E movem.l d2-d3, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);

    tmp = d1;                                       /* 0x064650 exg.l d1, d0 */
    d1 = d0;
    d0 = tmp;
    d1 = set_word(d1, (uint16_t)(d1 + d2w));        /* 0x064652 add.w d2, d1 */
    d0 = set_word(d0, (uint16_t)(d0 + d3w));        /* 0x064654 add.w d3, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_long(m, r, 0x0006465Cu);                   /* 0x064656 jsr $bdbec.l (ROM data table, not code) */
    r->pc = 0x000BDBECu;
    return 0;

L_06465C:
    r->d[0] = set_word(r->d[0], (uint16_t)((rd16(m, r->a[0] + 2u) - rd16(m, r->a[0])) & 0x7FFFu)); /* 0x06465C..0x064662 move.w $2(a0), d0 ; sub.w (a0), d0 ; andi.w #$7fff, d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x064666 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->pc = rd32(m, r->a[7]);                       /* 0x06466A rts */
    r->a[7] += 4u;
    return 0;
}

int Pb_064600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    switch (r->pc) {                                /* mid-routine entries for post-table rts / merged sub-routines 064610 and 06463E */
    case 0x0006460Eu:
        goto L_06460E;
    case 0x00064610u:
    case 0x0006462Eu:
        return sub_064610(m, r);
    case 0x0006463Eu:
    case 0x0006465Cu:
        return sub_06463E(m, r);
    default:
        break;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u)); /* 0x064600 move.w $46(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au)); /* 0x064604 move.w $4a(a4), d1 */

    push_long(m, r, 0x0006460Eu);                   /* 0x064608 jsr $bdaf2.l (ROM data table, not code) */
    r->pc = 0x000BDAF2u;
    return 0;

L_06460E:
    r->pc = rd32(m, r->a[7]);                       /* 0x06460E rts */
    r->a[7] += 4u;
    return 0;
}
