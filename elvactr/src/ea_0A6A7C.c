/* ROM 0x0A6A7C: gated repaint of the 96 "hotspot box" records at A5-0x1568
 * (0x18-byte stride, flag byte at +0x10).
 *
 *   0A6A7C  tst.w -$ad4(a5) ; bge.b $a6acc  ; pending word >= 0 -> bare rts
 *   0A6A82  clr.w -$ad4(a5)                 ; consume the request
 *   0A6A86  a0 = A5-0x1568 ; d7 = 0x5F      ; 96 records, a0 += 0x18
 *   each:  mid = ((w[+2] - w[+0]) asr.w #1) + w[+0] - w[A5+0x1BC4]
 *          bclr.b #1,flags ; if (mid > 0xA0) bset.b #1,flags
 *          bset.b #2 / bclr.b #0 / bset.b #4 / bset.b #5
 *   0A6ACC  rts
 *
 * The caller is the hotspot-cursor task 0x0A667E, which clears A5-0xAD4 at its
 * top (0x0A667E) and calls here at 0x0A66E0 after the frame's TRAP #5, so the
 * pass only runs when something else set the word negative inside that window:
 * 0x0B93C0 (camera task, only when the scroll word A5+0x1BE4 is non-zero) and
 * 0x1415DE.  Nothing else reads or clears it.  D0's high word is preserved;
 * D7 ends 0x0000FFFF (0x5F down through the last dbra); A0 ends one record past
 * the 96th (A5-0x1568 + 0x900 = 0x407398 for A5 = 0x408000). */
#include "ea_auto.h"

int Ea_0A6A7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0;

    /* 0x0A6A7C tst.w -$ad4(a5) ; 0x0A6A80 bge.b $a6acc */
    if ((int16_t)rd16(m, a5 - 0x0AD4u) >= 0) {
        r->a[7] += 4u;                              /* 0x0A6ACC rts */
        return 0;
    }
    wr16(m, a5 - 0x0AD4u, 0u);                      /* 0x0A6A82 clr.w -$ad4(a5) */

    a0 = a5 - 0x1568u;                              /* 0x0A6A86 lea -$1568(a5),a0 */
    r->d[7] = 0x0000005Fu;                          /* 0x0A6A8A moveq #$5f,d7 (whole long) */
    d0 = r->d[0];                                   /* only D0's low word is touched */

    for (;;) {
        /* 0x0A6A8C bclr.b #$1,$10(a0): nothing reads the byte in between, so
         * the five bit ops collapse into one read-modify-write. */
        uint8_t f = (uint8_t)(rd8(m, a0 + 0x10u) & (uint8_t)0xFDu);
        uint16_t w;

        w = rd16(m, a0 + 2u);                       /* 0x0A6A92 move.w $2(a0),d0 */
        w = (uint16_t)(w - rd16(m, a0));            /* 0x0A6A96 sub.w (a0),d0 */
        w = (uint16_t)((int32_t)(int16_t)w >> 1);   /* 0x0A6A98 asr.w #$1,d0 */
        w = (uint16_t)(w + rd16(m, a0));            /* 0x0A6A9A add.w (a0),d0 */
        w = (uint16_t)(w - rd16(m, a5 + 0x1BC4u));  /* 0x0A6A9C sub.w $1bc4(a5),d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;

        /* 0x0A6AA0 cmpi.w #$a0,d0 ; 0x0A6AA4 ble.b $a6aac */
        if ((int16_t)w > 0x00A0) {
            f |= 0x02u;                             /* 0x0A6AA6 bset.b #$1,$10(a0) */
        }
        f |= 0x04u;                                 /* 0x0A6AAC bset.b #$2,$10(a0) */
        f &= (uint8_t)0xFEu;                        /* 0x0A6AB2 bclr.b #$0,$10(a0) */
        f |= 0x10u;                                 /* 0x0A6AB8 bset.b #$4,$10(a0) */
        f |= 0x20u;                                 /* 0x0A6ABE bset.b #$5,$10(a0) */
        wr8(m, a0 + 0x10u, f);                      /* 0x0A6ABE..0x0A6AC2 store */

        a0 += 0x18u;                                /* 0x0A6AC4 lea $18(a0),a0 (no CCR) */

        /* 0x0A6AC8 dbra d7,$a6a8c : low word only, no CCR change */
        {
            uint16_t d7w = (uint16_t)(r->d[7] - 1u);
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)d7w;
            if (d7w == 0xFFFFu)
                break;
        }
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0A6ACC rts */
    return 0;
}
