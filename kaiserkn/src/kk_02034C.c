/* ROM 0x02034C: finish initializing slot 0 (A3+6 = D7.w), initialize slot 1 at A4+0x10 (ptr A0, Y = 0x60 + A2+8, field 8 = -1), then continue into Kk_02036C. */
#include "kk_auto.h"

int Kk_02034C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    if (r->pc != 0x02034Cu) {
        return -1;
    }

    wr16(m, a3 + 6u, (uint16_t)r->d[7]);                           /* 0x02034C move.w d7, $6(a3) */
    a3 = a4 + 0x10u;                                               /* 0x020350 lea.l $10(a4), a3 */
    r->a[3] = a3;
    wr32(m, a3 + 0x0Au, r->a[0]);                                  /* 0x020354 move.l a0, $a(a3) */
    wr16(m, a3 + 4u, 0x0060u);                                     /* 0x020358 move.w #$60, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 8u));                 /* 0x02035E move.w $8(a2), d0 */
    wr16(m, a3 + 4u, (uint16_t)(rd16(m, a3 + 4u) + (uint16_t)r->d[0])); /* 0x020362 add.w d0, $4(a3) */
    wr16(m, a3 + 8u, 0xFFFFu);                                     /* 0x020366 move.w #$ffff, $8(a3) */

    r->pc = 0x02036Cu;                                             /* 0x02036C fall through into Kk_02036C */
    return Kk_02036C(m, r);
}
