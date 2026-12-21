/* ROM 0x032B90: if the opponent's move A3+0x5A is 0x2F..0x32, set the status byte via Kk_02A770, clear A2+0x58 and yield one frame via 0x02A8A2 (then loop); any other move leaves to 0x030FBC. */
#include "kk_auto.h"

int Kk_032B90(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mv = rd16(m, r->a[3] + 0x5Au);

    if (mv != 0x002Fu &&                                             /* 0x032B90 cmpi.w #$2f, $5a(a3) ; 0x032B96 beq.w $32bbc */
        mv != 0x0030u &&                                             /* 0x032B9A cmpi.w #$30, $5a(a3) ; 0x032BA0 beq.w $32bbc */
        mv != 0x0031u &&                                             /* 0x032BA4 cmpi.w #$31, $5a(a3) ; 0x032BAA beq.w $32bbc */
        mv != 0x0032u) {                                             /* 0x032BAE cmpi.w #$32, $5a(a3) ; 0x032BB4 beq.w $32bbc */
        r->pc = 0x030FBCu;                                           /* 0x032BB8 bra.w $30fbc */
        return 0;
    }

    push_long(m, r, 0x00032BC2u);                                    /* 0x032BBC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x032BC2 clr.w $58(a2) */
    push_long(m, r, 0x00032BCCu);                                    /* 0x032BC6 jsr $2a8a2.l */
    push_word(m, r, 1u);                                             /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
    /* 0x032BCC bra.w $32b90 runs after the yield (no capture reaches it yet, not counted) */
}
