/* ROM 0x159788: repaint the text row at 0x626200 for the run from A4+0xD8 to
 * A4+0xDA, then release the text-lock word A5+0x4DC8:
 *
 *   159788  d0.w = A4+0xD8 ; d2.w = A4+0xDA
 *   159790  push d2.w, d0.w, 0x626200 (arg order: ptr, d0, d2)
 *   15979A  jsr $150F92 ; lea.l 8(a7),a7
 *   1597A4  move.w #0,A5+0x4DC8 ; rts
 */
#include "ea_auto.h"

int Ea_159788(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x00D8u)); /* 0x159788 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x00DAu)); /* 0x15978C */

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x159790 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);            /* 0x159792 move.w d0,-(a7) */
    push_long(m, r, 0x00626200u);                  /* 0x159794 pea.l $626200.l */
    push_long(m, r, 0x1597A0u);                    /* 0x15979A jsr $150f92.l */
    (void)Ea_150F92(m, r);
    r->a[7] += 8u;                                 /* 0x1597A0 lea.l $8(a7),a7 */

    wr16(m, a5 + 0x4DC8u, 0u);                     /* 0x1597A4 move.w #$0,$4dc8(a5) */
    r->a[7] += 4u;                                 /* 0x1597AA rts */
    return 0;
}
