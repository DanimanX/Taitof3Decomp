/* ROM 0x1356FE: fill the 9-entry (8-byte) display list at A5+0x362E from one
 * of the sprite-list blocks selected by the low 3 bits of the game word at
 * A5-0x6104 (0x401EFC):
 *
 *   1356FE  d0 = w[A5-0x6104] & 7
 *   135706  if long tbl[0x135744 + d0*4] == 0 -> rts
 *   135712  a3 = tbl[d0] ; a4 = A5+0x362E ; d7 = 8
 *   135722  (loop) word 0xFFFF -> (a4) ; if long (a3) < 0 -> skip copy
 *   13572C  copy 4 words (a3)+ -> +0,+2,+4,+6 of (a4)
 *   13573A  a4 += 8 ; dbra d7 -> loop
 *
 * Table 0x135744: 0x135764, 0x1357B0 x5, 0, 0 (indices 6-7 are the rts).
 * Each block holds 8 records plus a 0xFFFFFFFF terminator; a negative long
 * leaves that slot all-0xFFFF and does not advance a3. */
#include "ea_auto.h"

int Ea_1356FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, a3, a4;
    uint16_t d7;

    d0 = set_word(r->d[0], rd16(m, a5 - 0x6104u));     /* 0x1356FE move.w -$6104(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 7u));  /* 0x135702 andi.w #$7,d0 */
    r->d[0] = d0;

    a3 = rd32(m, 0x00135744u + (uint32_t)(uint16_t)d0 * 4u); /* 0x135706 tst.l tbl(pc,d0.w) */
    if (a3 == 0u) {                                    /* 0x13570E beq.w */
        r->a[7] = sp + 4u;                             /* 0x135742 rts */
        return 0;
    }
    r->a[3] = a3;                                      /* 0x135712 movea.l tbl(pc,d0.w),a3 */
    a4 = a5 + 0x362Eu;                                 /* 0x13571A lea $362e(a5),a4 */
    r->d[7] = set_word(r->d[7], 8u);                   /* 0x13571E move.w #$8,d7 */
    d7 = (uint16_t)r->d[7];

    for (;;) {
        wr16(m, a4, 0xFFFFu);                          /* 0x135722 move.w #$ffff,(a4) */
        if ((int32_t)rd32(m, a3) >= 0) {               /* 0x135726 tst.l (a3) ; 0x135728 bmi */
            wr16(m, a4 + 0u, rd16(m, a3 + 0u));        /* 0x13572C move.w (a3)+,(a4) */
            wr16(m, a4 + 2u, rd16(m, a3 + 2u));        /* 0x13572E */
            wr16(m, a4 + 4u, rd16(m, a3 + 4u));        /* 0x135732 */
            wr16(m, a4 + 6u, rd16(m, a3 + 6u));        /* 0x135736 */
            a3 += 8u;
            r->a[3] = a3;
        }
        a4 += 8u;                                      /* 0x13573A lea $8(a4),a4 */
        d7 = (uint16_t)(d7 - 1u);                      /* 0x13573E dbra d7 */
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 == -1)
            break;
    }
    r->a[4] = a4;
    r->a[7] = sp + 4u;                                 /* 0x135742 rts */
    return 0;
}
