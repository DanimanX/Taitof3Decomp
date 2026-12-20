/* ROM 0x0367D6: CPU fighter AI main loop head; resets SP from A2+0x120, calls Kk_036D42 (exits to 0x036F0E if D0=0), checks D6 bit 12 (exits to 0x036C42 if set), checks Kk_02AE04/Kk_02A770, rolls PRNG via Kk_001FFA, and dispatches through weighted jump table at 0x036832. */
#include "kk_auto.h"

int Kk_0367D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d4w;

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x0367D6 movea.l $120(a2), a7 */

    push_long(m, r, 0x000367DEu);                                  /* 0x0367DA jsr $36d42(pc) */
    if (Kk_036D42(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0367DE beq.w $36f0e */
        r->pc = 0x00036F0Eu;
        return 0;
    }

    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x0367E2..0x0367E6 btst #$c, d6 ; bne.w $36c42 */
        r->pc = 0x00036C42u;
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x0367EA move.b #$ff, $67(a2) */

    push_long(m, r, 0x000367F6u);                                  /* 0x0367F0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x0367F6 beq.b $367fe */
        /* 0x0367F8 jsr $2a770.l */
        push_long(m, r, 0x000367FEu);
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x00036802u);                                  /* 0x0367FE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x036802 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = 0x00036832u;                                              /* 0x036806 lea.l $36832(pc), a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x03680A move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x03680E asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x036810 andi.w #$3, d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x036814 move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x036818 add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x03681A add.w d4, d4 */
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x03681C add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x03681E add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int16_t)d1w);         /* 0x036820 sub.w (a0, d1.w), d0 */
        int carry = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        r->d[0] = set_word(r->d[0], d0w);
        if (carry) {                                               /* 0x036824 bcs.b $3682c */
            break;
        }
        a0 += 0x24u;                                               /* 0x036826 lea.l $24(a0), a0 */
    }                                                              /* 0x03682A bra.b $36820 */

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x03682C movea.l $20(a0), a0 */
    r->a[0] = a0;
    r->pc = a0;                                                    /* 0x036830 jmp (a0) */
    return 0;
}
