/* ROM 0x0EDCD8: controller auto-repeat for the 2-byte raw input word at A0.
 * (A0) = held bits, (A0+1) = previous bits, (A0+2) = latched bits, (A0+7) =
 * reload delay, (A0+8) = repeat interval, (A0+9)/(A0+A) = horizontal/vertical
 * counters. (A0+4) collects the accepted bits: the low nibble when the
 * horizontal counter runs out (the path is chosen by the caller's Z flag, the
 * entry BNE), the high nibble when the two high nibbles match and the vertical
 * counter runs out; (A0+2) is always ORed in at the end. D0.b ends as the
 * latched byte, D1.b as the last compared high nibble. The first BNE tests the
 * caller's Z, so 0x0EDCD8 is a continuation, not a callable entry. The capture
 * must carry the SR column (F3_EXITPC=1 F3_SRCOL=1): the harness only loads
 * r->sr when regs.tsv has it, and the first BNE needs the caller's Z. */
#include "bb_auto.h"

int Bb_0EDCD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0, d1, t;

    if (r->sr & 4u) {                          /* 0x0EDCD8 bne.b 0x0EDCFC: Z set, fall through */
        t = (uint8_t)(rd8(m, a0 + 9u) - 1u);    /* 0x0EDCDA subq.b #1,$9(a0) */
        wr8(m, a0 + 9u, t);
        if (t == 0u) {                          /* 0x0EDCDE bne.b 0x0EDD02 */
            wr8(m, a0 + 9u, rd8(m, a0 + 8u));   /* 0x0EDCE0 move.b $8(a0),$9(a0) */
            d0 = (uint8_t)(rd8(m, a0) & 0x0Fu); /* 0x0EDCE6-0x0EDCE8 */
            d1 = (uint8_t)(rd8(m, a0 + 2u) & 0x0Fu); /* 0x0EDCEC-0x0EDCF0 */
            d0 = (uint8_t)(d0 | d1);            /* 0x0EDCF4 or.b d1,d0 */
            wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | d0)); /* 0x0EDCF6 */
        }
    } else {
        wr8(m, a0 + 9u, rd8(m, a0 + 7u));       /* 0x0EDCFC move.b $7(a0),$9(a0) */
    }

    d0 = (uint8_t)(rd8(m, a0) & 0xF0u);         /* 0x0EDD02-0x0EDD04 */
    d1 = (uint8_t)(rd8(m, a0 + 1u) & 0xF0u);    /* 0x0EDD08-0x0EDD0A */
    if (d0 == d1) {                             /* 0x0EDD10 cmp.b d1,d0 ; bne */
        t = (uint8_t)(rd8(m, a0 + 0xAu) - 1u);  /* 0x0EDD14 subq.b #1,$a(a0) */
        wr8(m, a0 + 0xAu, t);
        if (t == 0u) {                          /* 0x0EDD18 bne.b 0x0EDD3C */
            wr8(m, a0 + 0xAu, rd8(m, a0 + 8u)); /* 0x0EDD1A move.b $8(a0),$a(a0) */
            d0 = (uint8_t)(rd8(m, a0) & 0xF0u); /* 0x0EDD20-0x0EDD22 */
            d1 = (uint8_t)(rd8(m, a0 + 2u) & 0xF0u); /* 0x0EDD26-0x0EDD2A */
            d0 = (uint8_t)(d0 | d1);            /* 0x0EDD2E or.b d1,d0 */
            wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | d0)); /* 0x0EDD30 */
        }
    } else {
        wr8(m, a0 + 0xAu, rd8(m, a0 + 7u));     /* 0x0EDD36 move.b $7(a0),$a(a0) */
    }

    d0 = rd8(m, a0 + 2u);                       /* 0x0EDD3C move.b $2(a0),d0 */
    wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | d0)); /* 0x0EDD40 or.b d0,$4(a0) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->a[7] += 4u;                              /* 0x0EDD44 rts */
    return 0;
}
