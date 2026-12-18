/* ROM 0x02081C: initialize particle/debris slot A4 from fighter A2 and PRNG 0x001FFA. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at A5-0x1E40 and return new word in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02081C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 2u, rd16(m, a2 + 4u));                            /* 0x02081C move.w $4(a2), $2(a4) */
    wr16(m, a4 + 0x0Au, rd16(m, a2 + 8u));                         /* 0x020822 move.w $8(a2), $a(a4) */
    wr16(m, a4 + 0x16u, rd16(m, a2 + 0x12u));                      /* 0x020828 move.w $12(a2), $16(a4) */
    wr16(m, a4 + 0x18u, rd16(m, a2 + 0x0Cu));                      /* 0x02082E move.w $c(a2), $18(a4) */

    push_long(m, r, 0x00020838u);                                  /* 0x020834 jsr $1ffa.w */
    sKk_001FFA(m, r);

    d0 = r->d[0] & 0x000001FFu;                                    /* 0x020838 andi.w #$1ff, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02083C swap d0 */
    d0 &= 0xFFFF0000u;                                             /* 0x02083E clr.w d0 */
    d0 >>= 8;                                                      /* 0x020840 lsr.l #$8, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x020842..0x020848 btst.b #$0, $c(a2) ; bne.b $2084c */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x02084A neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a4 + 6u, d0);                                          /* 0x02084C move.l d0, $6(a4) */
    wr32(m, a4 + 0x0Eu, 0u);                                       /* 0x020850 clr.l $e(a4) */
    wr32(m, a4 + 0x12u, 0xFFFFC000u);                              /* 0x020854 move.l #$ffffc000, $12(a4) */
    r->a[7] += 4u;                                                 /* 0x02085C rts */
    return 0;
}
