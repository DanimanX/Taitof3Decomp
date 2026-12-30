/* ROM 0x0B1442: scan 0x41F788+1 stride-0x10 slots from A4; clear bit 3 of 0x41F838 if none have both bit 7 and bit 1 set. */
#include "pb_auto.h"

int Pb_0B1442(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B1442 movea.l a4, a1 */
    uint16_t d0w = rd16(m, 0x0041F788u);            /* 0x0B1444 move.w $41f788.l, d0 */

    for (;;) {
        uint8_t b = rd8(m, a1);
        if ((b & 0x80u) != 0u && (b & 0x02u) != 0u) { /* 0x0B144A..0x0B1454 btst #7,(a1) ; beq ; btst #1,(a1) ; bne */
            break;
        }
        a1 += 0x10u;                                /* 0x0B1456 adda.l #$10, a1 */
        if (d0w == 0u) {                            /* 0x0B145C dbra d0, $b144a */
            d0w = 0xFFFFu;
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & ~0x08u)); /* 0x0B1460 bclr.b #$3, $41f838.l */
            break;
        }
        d0w--;
    }

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                  /* 0x0B1468 rts */
    return 0;
}
