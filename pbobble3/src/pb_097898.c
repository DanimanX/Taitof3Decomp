/* ROM 0x097898: copy 3 sprite/UI entry templates from ROM 0x0978B6 into A5+0x3092..0x30BA. */
#include "pb_auto.h"

int Pb_097898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x3092u;            /* 0x097898 lea.l $3092(a5), a0 */
    uint32_t a1 = 0x000978B6u;                  /* 0x09789C lea.l $978b6(pc), a1 */
    uint16_t d7w = 2u;                          /* 0x0978A0 move.w #$2, d7 */

    do {
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978A4 move.w (a1)+, (a0)+ */
        wr16(m, a0, 0u);          a0 += 2u;           /* 0x0978A6 clr.w (a0)+ */
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978A8 move.w (a1)+, (a0)+ */
        wr16(m, a0, 0u);          a0 += 2u;           /* 0x0978AA clr.w (a0)+ */
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978AC move.w (a1)+, (a0)+ */
        wr32(m, a0, rd32(m, a1)); a0 += 4u; a1 += 4u; /* 0x0978AE move.l (a1)+, (a0)+ */
        d7w = (uint16_t)(d7w - 1u);                   /* 0x0978B0 dbra d7, $978a4 */
    } while (d7w != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] += 4u;                              /* 0x0978B4 rts */
    return 0;
}
