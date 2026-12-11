/* ROM 0x04B898: load segment step ($146) and target ($14A) from (A0)+ offset by $148(A4) and save updated pointer to $14C(A4). */
#include "gl_auto.h"

int Gl_04B898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t base = rd16(m, a4 + 0x0148u);
    uint16_t w;

    w = (uint16_t)(rd16(m, a0) + base);                                 /* 0x04B898..0x04B89A move.w (a0)+, d0 ; add.w $148(a4), d0 */
    a0 += 2u;
    wr16(m, a4 + 0x0146u, w);                                           /* 0x04B89E move.w d0, $146(a4) */

    w = (uint16_t)(rd16(m, a0) + base);                                 /* 0x04B8A2..0x04B8A4 move.w (a0)+, d0 ; add.w $148(a4), d0 */
    a0 += 2u;
    wr16(m, a4 + 0x014Au, w);                                           /* 0x04B8A8 move.w d0, $14a(a4) */

    r->d[0] = set_word(r->d[0], w);
    r->a[0] = a0;
    wr32(m, a4 + 0x014Cu, a0);                                          /* 0x04B8AC move.l a0, $14c(a4) */
    r->a[7] += 4u;                                                      /* 0x04B8B0 rts */
    return 0;
}
