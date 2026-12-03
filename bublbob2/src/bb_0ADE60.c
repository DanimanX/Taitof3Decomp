/* ROM 0x0ADE60: every 8 ticks of A4+0x26 ((A4+0x26 & 7) == 0), spawn a sparkle
 * effect 0x146 at (A4+6, A4+0xA) via 0x0AFC24. */
#include "bb_auto.h"

int Bb_0ADE60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = (uint16_t)(rd16(m, a4 + 0x26u) & 7u); /* 0x0ADE60-0x0ADE64 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                             /* 0x0ADE68 bne.b $ade80 */
        push_word(m, r, 0x0146u);               /* 0x0ADE6A move.w #$146,-(a7) */
        push_word(m, r, rd16(m, a4 + 6u));      /* 0x0ADE6E move.w $6(a4),-(a7) */
        push_word(m, r, rd16(m, a4 + 0x0Au));   /* 0x0ADE72 move.w $a(a4),-(a7) */
        push_long(m, r, 0x000ADE7Cu);           /* 0x0ADE76 jsr $afc24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0ADE7C lea $6(a7),a7 */
    }
    r->a[7] += 4u;                              /* 0x0ADE80 rts */
    return 0;
}
