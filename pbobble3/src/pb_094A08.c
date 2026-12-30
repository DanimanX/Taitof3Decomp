/* ROM 0x094A08: draw 16px-advance ASCII string at stack args (str, x, y, attr) offset by camera (A5+0x3040, A5+0x3044) via Pb_08A8FA. */
#include "pb_auto.h"

int Pb_094A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x094A08 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 16u;                                 /* 0x094A0C movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x094A10..0x094A14 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x094A18..0x094A1C */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], rd16(m, a6 + 0x10u)); /* 0x094A20 move.w $10(a6), d2 */
    r->a[0] = rd32(m, a6 + 8u);                     /* 0x094A24 movea.l $8(a6), a0 */

    push_long(m, r, 0x00094A2Eu);                   /* 0x094A28 jsr $8a8fa.l */
    Pb_08A8FA(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x094A2E movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;                                   /* 0x094A32 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                  /* 0x094A34 rts */
    return 0;
}
