/* ROM 0x0AE112: count down word timer A4+0x26; on underflow trigger music
 * 0x95 via 0x045B5C (unless muted in attract), set bit 2 of (A4), set timer
 * 0x0400, and enter state 0x4B. */
#include "bb_auto.h"

int Bb_0AE112(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));    /* 0x0AE112 subq.w #1,$26(a4) */
    if (t == 0u) {                              /* 0x0AE116 bcc.b $ae142 */
        if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0AE118-0x0AE124 */
            wr16(m, a5 + 0x20C8u, 0x0095u);     /* 0x0AE126 */
            push_long(m, r, 0x000AE132u);       /* 0x0AE12C jsr $45b5c */
            if (Bb_045B5C(m, r) < 0)
                return -1;
        }
        wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x0AE132 bset #2,(a4) */
        wr16(m, a4 + 0x26u, 0x0400u);           /* 0x0AE136 */
        wr8(m, a4 + 0x24u, 0x4Bu);              /* 0x0AE13C */
    }
    r->a[7] += 4u;                              /* 0x0AE142 rts */
    return 0;
}
