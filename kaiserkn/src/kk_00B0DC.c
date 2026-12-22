/* ROM 0x00B0DC: add stage-clear bonus (30000/50000/100000) to D7, format digits at A5+0x3124 via Kk_00B496, and spawn task 0x5E via Kk_000C3E. */
#include "kk_auto.h"

int Kk_00B0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint32_t d0 = 0x00007530u;                                     /* 0x00B0DC move.l #$7530,d0 */
    uint32_t a1, a0;
    uint16_t d1w;

    if (rd8(m, a3 + 0xE9u) != 0u) {                                /* 0x00B0E2..0x00B0E6 tst.b $e9(a3) ; beq.b $b104 */
        uint16_t w = rd16(m, a5 + 0x13A6u);
        if (w >= 0x000Au) {                                        /* 0x00B0E8..0x00B0EE cmpi.w #$a,$13a6(a5) ; bcs.b $b104 */
            d0 = 0x0000C350u;                                      /* 0x00B0F0 move.l #$c350,d0 */
            if (w >= 0x000Cu) {                                    /* 0x00B0F6..0x00B0FC cmpi.w #$c,$13a6(a5) ; bcs.b $b104 */
                d0 = 0x000186A0u;                                  /* 0x00B0FE move.l #$186a0,d0 */
            }
        }
    }

    r->d[7] += d0;                                                 /* 0x00B104 add.l d0,d7 */
    a1 = 0x0000B0C8u;                                              /* 0x00B106 lea.l $b0c8(pc),a1 */
    a0 = a5 + 0x3124u;                                             /* 0x00B10A lea.l $3124(a5),a0 */
    d1w = 9u;                                                      /* 0x00B10E moveq #$9,d1 */
    do {
        /* DATA 0x00B0C8-0x00B0DB: $B106 selects this template and $B110 copies ten words to A5+$3124. */
        wr16(m, a0, rd16(m, a1));                                  /* 0x00B110 move.w (a1)+,(a0)+ */
        a1 += 2u;
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00B112 dbra d1,$b110 */
    } while (d1w != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;                                         /* 0x00B10E..0x00B112 moveq #$9,d1 ; dbra */
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x0000B11Au);                                  /* 0x00B116 jsr $b496(pc) */
    if (Kk_00B496(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00413124u);                                  /* 0x00B11A move.l #$413124,-(a7) */
    push_word(m, r, 0x005Eu);                                      /* 0x00B120 move.w #$5e,-(a7) */
    push_long(m, r, 0x0000B128u);                                  /* 0x00B124 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00B128 addq.l #$6,a7 */

    r->a[7] += 4u;                                                 /* 0x00B12A rts */
    return 0;
}
