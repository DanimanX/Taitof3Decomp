/* ROM 0x021B10: Projectile task entry point; pop object pointer A2, load parent A3 and anim table 0x022814, query Kk_04F858, and continue into Kk_021B28. */
#include "kk_auto.h"

int Kk_021B10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3;
    uint16_t d0w;

    a2 = rd32(m, r->a[7]);                                         /* 0x021B10 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    a3 = rd32(m, a2 + 0x2Cu);                                      /* 0x021B12 movea.l $2c(a2),a3 */
    r->a[3] = a3;

    r->a[4] = 0x00022814u;                                         /* 0x021B16 lea.l $22814(pc),a4 */
    wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 4u));     /* 0x021B1A addq.w #$4,$12(a2) */

    d0w = rd16(m, a2 + 4u);                                        /* 0x021B1E move.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x00021B28u);                                  /* 0x021B22 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }

    r->pc = 0x021B28u;                                             /* fall through to Kk_021B28 */
    return Kk_021B28(m, r);
}
