/* ROM 0x007450: test fighter input edge bits (bit 6 of A2+0x66/0x67, else bit 2 of A2+0x68/0x69); returns 0 or 4 in D0.w. */
#include "kk_auto.h"

int Kk_007450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x66u);     /* 0x007450 move.b $66(a2),d0 */
    uint32_t d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);     /* 0x007454 move.b $67(a2),d1 */
    uint16_t d0w, d1w;

    d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)d0 >> 4);                   /* 0x007458 lsr.b #$4,d0 */
    d1 = (d1 & 0xFFFFFF00u) | ((uint8_t)d1 >> 4);                   /* 0x00745A lsr.b #$4,d1 */
    d0w = (uint16_t)(d0 & 0x0004u);                                 /* 0x00745C andi.w #$4,d0 */
    d1w = (uint16_t)(d1 & 0x0004u);                                 /* 0x007460 andi.w #$4,d1 */
    d0w ^= d1w;                                                     /* 0x007464 eor.w d1,d0 */
    d0 = set_word(d0, d0w);
    d1 = set_word(d1, d1w);

    if (d0w == 0u) {                                                /* 0x007466 bne.b $746a */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[7] += 4u;                                              /* 0x007468 rts */
        return 0;
    }

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2 + 0x68u);                   /* 0x00746A move.b $68(a2),d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);                   /* 0x00746E move.b $69(a2),d1 */
    d0w = (uint16_t)(d0 & 0x0004u);                                 /* 0x007472 andi.w #$4,d0 */
    d1w = (uint16_t)(d1 & 0x0004u);                                 /* 0x007476 andi.w #$4,d1 */
    d0w ^= d1w;                                                     /* 0x00747A eor.w d1,d0 */

    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(d1, d1w);
    r->a[7] += 4u;                                                  /* 0x00747C rts */
    return 0;
}
