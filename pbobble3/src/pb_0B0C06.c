/* ROM 0x0B0C06: scan (rd16(0x41F788)+1) 16-byte slots at A4 for an entry with slot[5]>=5, bit7 of slot[0] set, and slot[2]!=0xFF; returns D0.w = 1 if found, 0 otherwise. */
#include "pb_auto.h"

int Pb_0B0C06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B0C08 movea.l a4, a1 */
    uint16_t d1 = rd16(m, 0x0041F788u);             /* 0x0B0C0A move.w $41f788.l, d1 */
    uint16_t d0 = 0u;                               /* 0x0B0C06 clr.w d0 */

    for (;;) {
        if (rd8(m, a1 + 5u) >= 5u &&                /* 0x0B0C10 cmpi.b #$5, $5(a1) */
            (rd8(m, a1) & 0x80u) != 0u &&           /* 0x0B0C18 btst.b #$7, (a1) */
            rd8(m, a1 + 2u) != 0xFFu) {             /* 0x0B0C1E cmpi.b #$ff, $2(a1) */
            d0 = 1u;                                /* 0x0B0C32 move.w #$1, d0 */
            break;
        }
        a1 += 0x10u;                                /* 0x0B0C26 adda.l #$10, a1 */
        d1 = (uint16_t)(d1 - 1u);                   /* 0x0B0C2C dbra d1, $b0c10 */
        if (d1 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                  /* 0x0B0C36 rts */
    return 0;
}
