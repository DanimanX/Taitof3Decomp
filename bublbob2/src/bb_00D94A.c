/* ROM 0x00D94A: set up the sprite/hitbox record at A4 for the object at A6:
 * frame word A4+4 from 0x00D9AC, flag bit2 of (A4), X = A6+0x2E plus a
 * facing offset (table 0x00D99E by bit 4 of (A6)), Y = A6+0x32 - 0x17. */
#include "bb_auto.h"

/* ROM 0x00D9AC: A4+4 = frame from the table at 0x00D9E8 (indexed by
 * A5-0x7DA4 == 1 when ROM word 0xFFFFE != 2, else by A5-0x7DA4, or from
 * 0x00D9F0 by A5-0x7DA4 - A5-0x7DD4 when that is non-zero). */
static void h_00D9AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    if (rd16(m, 0x000FFFFEu) != 2u) {           /* 0x00D9AC cmpi.w #2,$ffffe.l ; beq */
        uint16_t i = (rd16(m, a5 - 0x7DA4u) == 1u) ? 0xFFFFu : 0u; /* 0x00D9B6 seq ; ext.w */
        d0 = (d0 & 0xFFFF0000u) | i;
        wr16(m, a4 + 4u, rd16(m, 0x0000D9E8u + (uint32_t)((int32_t)(int16_t)i * 2))); /* 0x00D9C0 */
    } else {
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x7DA4u); /* 0x00D9C8 */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 - 0x7DD4u); /* 0x00D9CC */
        if ((uint16_t)d1 == 0u) {               /* 0x00D9D0 tst.w ; bne */
            wr16(m, a4 + 4u, rd16(m, 0x0000D9E8u + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x00D9D4 */
        } else {
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - d1); /* 0x00D9DC sub.w d1,d0 */
            wr16(m, a4 + 4u, rd16(m, 0x0000D9F0u + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x00D9DE */
        }
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* rts */
}

int Bb_00D94A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a6 = r->a[6];
    uint32_t d0, d1;

    push_long(m, r, 0x0000D94Eu);               /* 0x00D94A bsr.w 0x00D9AC */
    h_00D9AC(m, r);
    /* 0x00D94E bra 0x00D956 */
    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u));  /* 0x00D956 bset #2,(a4) */
    d0 = (rd8(m, a6) & 0x10u) ? 0xFFFFFFFFu : 0u; /* 0x00D95A bfexts (a6){3:1},d0 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x0000D99Eu + d0 * 2u); /* 0x00D95E move.w $d99e(pc,d0.w*2),d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + rd16(m, a6 + 0x2Eu)); /* 0x00D962 */
    wr16(m, a4 + 6u, (uint16_t)d1);             /* 0x00D966 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFE9u + rd16(m, a6 + 0x32u)); /* 0x00D96A ; 0x00D96E */
    wr16(m, a4 + 0x0Au, (uint16_t)d1);          /* 0x00D972 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x00D976 rts */
    return 0;
}
