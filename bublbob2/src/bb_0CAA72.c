/* ROM 0x0CAA72: "walk" state handler: clear bit 7 of A6+1, set bit 2 of A6,
 * and while A6+0x6B == 0 advance the frame cursor (0x0CA9D0) and flip bit 0 of
 * A6+3 on the two mid frames (cursor 0x40 and 0xC0). */
#include "bb_auto.h"

int Bb_0CAA72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t v;

    wr8(m, a6 + 0x1u, (uint8_t)(rd8(m, a6 + 0x1u) & (uint8_t)~0x80u)); /* 0x0CAA72 bclr #7 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));  /* 0x0CAA78 bset #2 */
    if (rd8(m, a6 + 0x6Bu) != 0u) {             /* 0x0CAA7C tst.b/bne */
        r->a[7] += 4u;                          /* 0x0CAA9C rts */
        return 0;
    }
    push_long(m, r, 0x0CAA86u);                 /* 0x0CAA82 bsr $ca9d0 */
    Bb_0CA9D0(m, r);
    v = rd8(m, a6 + 0x64u);                     /* 0x0CAA86 cmpi.b #$40 */
    if (v == 0x40u || v == 0xC0u)               /* 0x0CAA8E cmpi.b #$c0 */
        wr8(m, a6 + 0x3u, (uint8_t)(rd8(m, a6 + 0x3u) ^ 0x01u)); /* 0x0CAA96 bchg #0 */
    r->a[7] += 4u;                              /* 0x0CAA9C rts */
    return 0;
}
