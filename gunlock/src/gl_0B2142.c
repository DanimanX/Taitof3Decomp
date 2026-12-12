/* ROM 0x0B2142: pack the two 16-bit stack words at A6-$1C / A6-$20 (optionally
 * swapped and negated when the flag byte at 0x4022AF is non-zero), bias both by
 * $CF, then build D1 = (D5<<8)|D4.lowbyte and D0 = (D5 bit8)<<5 | (D4 bit8)<<4.
 *
 *   0B2142  move.w -$1c(a6),d4 ; move.w -$20(a6),d5
 *   0B214A  tst.b -$5d51(a5)  (0x408000-0x5D51 = 0x4022AF) ; beq.b 0B2156
 *   0B2150  exg.l d4,d5 ; neg.w d4 ; neg.w d5        (only when the byte != 0)
 *   0B2156  move.w #$cf,d0 ; add.w d0,d4 ; add.w d0,d5
 *   0B215E  move.w d5,d1 ; lsl.w #8,d1 ; move.b d4,d1
 *   0B2164  move.w d5,d0 ; andi.w #$100,d0 ; lsl.w #5,d0
 *   0B216C  move.w d4,d2 ; andi.w #$100,d2 ; lsl.w #4,d2 ; add.w d2,d0
 *   0B2176  rts
 *
 * Only D0/D1/D2/D4/D5 change; the high words of D0/D1/D2 are preserved by the
 * .w/.b ops, and the stack is untouched (rts just pops the caller's PC). */
#include "gl_auto.h"

int Gl_0B2142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t d4, d5, t;

    /* 0x0B2142  move.w -$1c(a6),d4  (word op: high word of D4 untouched) */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a6 - 0x001Cu);
    /* 0x0B2146  move.w -$20(a6),d5 */
    d5 = (r->d[5] & 0xFFFF0000u) | rd16(m, a6 - 0x0020u);

    /* 0x0B214A  tst.b -$5d51(a5)  ->  0x0B214E beq.b 0x0B2156:
     * the swap/negate block runs only when that flag byte is non-zero. */
    if (rd8(m, a5 - 0x5D51u) != 0) {
        t = d4; d4 = d5; d5 = t;                                    /* 0x0B2150 exg.l d4,d5 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - (d4 & 0xFFFFu));  /* 0x0B2152 neg.w d4 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)(0u - (d5 & 0xFFFFu));  /* 0x0B2154 neg.w d5 */
    }

    /* 0x0B2156  move.w #$cf,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00CFu;
    /* 0x0B215A  add.w d0,d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + 0x00CFu);
    /* 0x0B215C  add.w d0,d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) + 0x00CFu);
    r->d[4] = d4;
    r->d[5] = d5;

    /* 0x0B215E  move.w d5,d1
     * 0x0B2160  lsl.w #$8,d1
     * 0x0B2162  move.b d4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((((d5 & 0xFFFFu) << 8) & 0xFFFFu) | (d4 & 0x00FFu));

    /* 0x0B2164  move.w d5,d0
     * 0x0B2166  andi.w #$100,d0
     * 0x0B216A  lsl.w #$5,d0   (D5 bit 8 -> bit 5) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(((d5 & 0x0100u) << 5) & 0xFFFFu);

    /* 0x0B216C  move.w d4,d2
     * 0x0B216E  andi.w #$100,d2
     * 0x0B2172  lsl.w #$4,d2   (D4 bit 8 -> bit 4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(((d4 & 0x0100u) << 4) & 0xFFFFu);

    /* 0x0B2174  add.w d2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((r->d[0] & 0xFFFFu) + (r->d[2] & 0xFFFFu));

    /* 0x0B2176  rts */
    r->a[7] = sp + 4u;
    return 0;
}
