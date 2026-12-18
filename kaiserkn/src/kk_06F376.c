/* ROM 0x06F376: verify bits 4..7 of (A0) have matching bits in (A0+1) and bits 0..3 of (A1) have matching bits in (A1+1), returning D0.b = 0xFF if all set bits match or 0x00 on first mismatch. */
#include "kk_auto.h"

int Kk_06F376(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d0w = 0x0003u;                                        /* 0x06F376 move.w #$3,d0 */
    uint16_t d1w = 0x0004u;                                        /* 0x06F37A move.w #$4,d1 */

    for (;;) {
        uint8_t bit = (uint8_t)(d1w & 7u);
        if (((rd8(m, a0) >> bit) & 1u) != 0u &&                    /* 0x06F37E..0x06F380 btst d1,(a0) ; beq.b $6f388 */
            ((rd8(m, a0 + 1u) >> bit) & 1u) == 0u) {               /* 0x06F382..0x06F386 btst d1,$1(a0) ; beq.b $6f3aa */
            goto mismatch;
        }
        d1w = (uint16_t)(d1w + 1u);                                /* 0x06F388 addq.w #$1,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x06F38A dbra d0,$6f37e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    d0w = 0x0003u;                                                 /* 0x06F38E move.w #$3,d0 */
    d1w = 0x0000u;                                                 /* 0x06F392 move.w #$0,d1 */
    for (;;) {
        uint8_t bit = (uint8_t)(d1w & 7u);
        if (((rd8(m, a1) >> bit) & 1u) != 0u &&                    /* 0x06F396..0x06F398 btst d1,(a1) ; beq.b $6f3a0 */
            ((rd8(m, a1 + 1u) >> bit) & 1u) == 0u) {               /* 0x06F39A..0x06F39E btst d1,$1(a1) ; beq.b $6f3aa */
            goto mismatch;
        }
        d1w = (uint16_t)(d1w + 1u);                                /* 0x06F3A0 addq.w #$1,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x06F3A2 dbra d0,$6f396 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((d0w & 0xFF00u) | 0x00FFu); /* 0x06F3A6..0x06F3B0 bra.w $6f3b0 ; move.b #$ff,d0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x06F3B4 rts */
    return 0;

mismatch:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0w & 0xFF00u);           /* 0x06F3AA move.b #$0,d0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x06F3AE..0x06F3B4 bra.b $6f3b4 ; rts */
    return 0;
}
