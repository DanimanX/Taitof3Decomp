/* ROM 0x004100: copy three parameter words from the ROM table at (A3)+ into
 * A4+0x70..0x74, latch the advanced table pointer at A4+0x1C, and then, if the
 * flag bit A4+0x5E{13:1} is set and the signed word at A4+0x44 is positive,
 * add that word to the accumulator at A4+0xB6.
 *
 *   004100  move.w (a3)+,0x70(a4)
 *   004104  move.w (a3)+,0x72(a4)
 *   004108  move.w (a3)+,0x74(a4)
 *   00410C  bra.w 0x0041FE            (shared exit of this block)
 *   0041FE  move.l a3,0x1C(a4)
 *   004202  bftst 0x5E(a4){13:1}      -> bit 13 from the byte's MSB = a4+0x5F, mask 0x04
 *   004208  beq.b 0x004214            (flag clear: just rts)
 *   00420A  move.w 0x44(a4),d0
 *   00420E  ble.b 0x004214            (d0 <= 0 signed: just rts)
 *   004210  add.w d0,0xB6(a4)
 *   004214  rts
 *
 * D0's high word is untouched; A3 ends 6 past its entry value; nothing else moves. */
#include "ea_auto.h"

int Ea_004100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x004100..0x00410A: three words out of the table at A3 */
    wr16(m, a4 + 0x0070u, rd16(m, a3));            /* 0x004100 move.w (a3)+,0x70(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x0072u, rd16(m, a3));            /* 0x004104 */
    a3 += 2u;
    wr16(m, a4 + 0x0074u, rd16(m, a3));            /* 0x004108 */
    a3 += 2u;
    r->a[3] = a3;

    /* 0x00410C bra.w 0x0041FE */
    wr32(m, a4 + 0x001Cu, a3);                     /* 0x0041FE move.l a3,0x1C(a4) */

    if ((rd8(m, a4 + 0x005Fu) & 0x04u) != 0u) {    /* 0x004202 bftst 0x5E(a4){13:1} ; 0x004208 beq */
        v = rd16(m, a4 + 0x0044u);                 /* 0x00420A move.w 0x44(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)v;
        if ((int16_t)v > 0)                        /* 0x00420E ble.b */
            wr16(m, a4 + 0x00B6u,
                 (uint16_t)(rd16(m, a4 + 0x00B6u) + v)); /* 0x004210 add.w d0,0xB6(a4) */
    }

    r->a[7] = sp + 4u;                             /* 0x004214 rts */
    return 0;
}
