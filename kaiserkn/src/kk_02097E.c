/* ROM 0x02097E: task entry initializing sprite scroll parameters from stack arg into A2 and RNG, then entering Kk_0209B4 */
#include "kk_auto.h"

int Kk_02097E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t d0w, d2w, d3w, d5w;

    a2 = rd32(m, r->a[7]);                                      /* 0x02097E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    push_long(m, r, 0x00020984u);                               /* 0x020980 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;

    if ((r->d[0] & 0x8000u) == 0u) {                            /* 0x020984 bmi.b $2098c */
        r->a[3] = 0x00020A1Eu;                                  /* 0x020986..0x02098A lea.l $20a1e(pc), a3 ; bra.b $20990 */
    } else {
        r->a[3] = 0x00020A2Cu;                                  /* 0x02098C lea.l $20a2c(pc), a3 */
    }

    d2w = rd16(m, a2 + 4u);                                     /* 0x020990 move.w $4(a2), d2 */
    d0w = (uint16_t)(r->d[0] & 0x000Fu);                        /* 0x020994 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = (uint16_t)(d2w - d0w);                                /* 0x020998 sub.w d0, d2 */
    r->d[2] = set_word(r->d[2], d2w);

    r->d[3] = 0u;                                               /* 0x02099A moveq #$0, d3 */
    d3w = rd16(m, a2 + 8u);                                     /* 0x02099C move.w $8(a2), d3 */
    d0w = (uint16_t)(d0w & 0x0007u);                            /* 0x0209A0 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d3w = (uint16_t)(d3w + d0w);                                /* 0x0209A4 add.w d0, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->d[4] = set_word(r->d[4], 0x000Fu);                       /* 0x0209A6 move.w #$f, d4 */

    d5w = rd16(m, a2 + 0x12u);                                  /* 0x0209AA move.w $12(a2), d5 */
    d5w |= rd16(m, a2 + 0x0Cu);                                 /* 0x0209AE or.w $c(a2), d5 */
    r->d[5] = set_word(r->d[5], d5w);

    r->d[6] = 0u;                                               /* 0x0209B2 moveq #$0, d6 */

    r->pc = 0x000209B4u;
    return Kk_0209B4(m, r);
}
