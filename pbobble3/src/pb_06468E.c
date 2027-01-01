/* ROM 0x06468E: UNVERIFIED (in unver_ok.tsv; callee 0x0BDF32 holds ROM data table, not code): read A4+0x46/0x4A coordinates, push adjusted words, and call 0x0BDF32. */
#include "pb_auto.h"

int Pb_06468E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x46u);             /* 0x06468E move.w $46(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x4Au);             /* 0x064692 move.w $4a(a4), d1 */
    uint16_t d2w = d1w;                             /* 0x064696 move.w d1, d2 */

    d1w = (uint16_t)(d1w - 0x0028u);                /* 0x064698 subi.w #$28, d1 */
    d2w = (uint16_t)(d2w - 2u);                     /* 0x06469C subq.w #$2, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, d2w);                           /* 0x06469E move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0646A0 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x0646A2 move.w d0, -(a7) */
    push_long(m, r, 0x000646AAu);                   /* 0x0646A4 jsr $bdf32.l (ROM data table, not code) */
    r->pc = 0x000BDF32u;
    return 0;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x0646AA move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0646AC movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0646AE rts */
    return 0;
}
