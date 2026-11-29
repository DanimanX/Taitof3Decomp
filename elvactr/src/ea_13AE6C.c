/* ROM 0x13AE6C: four sub-block state timers. Each of the four 0x18-byte blocks
 * starting at A4+0x5E gets:
 *   - a negative +0x04 state skipped,
 *   - +0x06 counted down, and while it is still > 0 the block is left alone,
 *   - otherwise +0x06 reloaded with count[+0x04] from the 36-entry word table at
 *     0x13AF08 and +0x04 advanced; state 0x0E also arms the block whose offset
 *     comes from the (w[a0] & 3) entry of 0x13AF50 (18 bytes, timer 2,
 *     +0x14 = 0xFFFE0000), state 0x14 wraps to 0x12 and state 0x24 to 3:
 *
 *   13AE6C  a0 = A4+0x5E ; d0 = 3
 *   13AE74  per block: tst.w +4 / bmi next ; subq.w #1,+6 / bgt next ;
 *           d1 = +4 ; +6 = w[0x13AF08 + d1.w*2] ; +4 += 1 ; special cases
 *   13AEFE  a0 += 0x18 ; dbra d0,$13AE74
 *   13AF06  rts
 */
#include "ea_auto.h"

int Ea_13AE6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = 3u;

    r->a[0] = a4 + 0x5Eu;                      /* 0x13AE6C lea.l $5e(a4),a0 */
    r->d[0] = set_word(r->d[0], 3u);           /* 0x13AE70 move.w #$3,d0 */
    r->a[7] = r->a[7];                         /* (no stack use until the rts) */

    for (;;) {
        /* 0x13AE74 tst.w $4(a0) ; 0x13AE78 bmi.w $13aefe */
        if ((int16_t)rd16(m, r->a[0] + 4u) >= 0) {
            /* 0x13AE7C subq.w #1,$6(a0) ; 0x13AE80 bgt.w $13aefe */
            wr16(m, r->a[0] + 6u, (uint16_t)(rd16(m, r->a[0] + 6u) - 1u));
            if ((int16_t)rd16(m, r->a[0] + 6u) <= 0) {
                /* 0x13AE84 move.w $4(a0),d1 ;
                 * 0x13AE88 move.w (0x7e,PC,D1.w*2),$6(a0)  base 0x13AE8A+0x7E */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u));
                wr16(m, r->a[0] + 6u,
                     rd16(m, 0x13AF08u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 2u));

                /* 0x13AE92 addq.w #1,$4(a0) ; 0x13AE96 cmpi.w #$e,$4(a0) ;
                 * 0x13AE9C bne.w $13aeda */
                wr16(m, r->a[0] + 4u, (uint16_t)(rd16(m, r->a[0] + 4u) + 1u));
                if (rd16(m, r->a[0] + 4u) == 0x000Eu) {
                    uint32_t a1;

                    /* 0x13AEA0 move.w (a0),d1 ; 0x13AEA2 andi.w #$3,d1 ;
                     * 0x13AEA6 move.w (0xa8,PC,D1.w*2),d1  base 0x13AEA8+0xA8 */
                    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[0]) & 3u));
                    r->d[1] = set_word(r->d[1], rd16(m, 0x13AF50u
                                             + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 2u));

                    /* 0x13AEAE lea.l (a4,d1.w),a1 */
                    a1 = a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];
                    r->a[1] = a1;
                    wr16(m, a1 + 0x04u, 0x0014u);       /* 0x13AEB2 */
                    wr16(m, a1 + 0x06u, 0x0002u);       /* 0x13AEB8 */
                    wr32(m, a1 + 0x08u, 0u);            /* 0x13AEBE */
                    wr32(m, a1 + 0x0Cu, 0u);            /* 0x13AEC6 */
                    wr32(m, a1 + 0x14u, 0xFFFE0000u);   /* 0x13AECE */
                } else if (rd16(m, r->a[0] + 4u) == 0x0014u) {
                    /* 0x13AEDA cmpi.w #$14 ; 0x13AEE4 move.w #$12,$4(a0) */
                    wr16(m, r->a[0] + 4u, 0x0012u);
                } else if (rd16(m, r->a[0] + 4u) == 0x0024u) {
                    /* 0x13AEEE cmpi.w #$24 ; 0x13AEF8 move.w #$3,$4(a0) */
                    wr16(m, r->a[0] + 4u, 0x0003u);
                }
            }
        }

        /* 0x13AEFE lea.l $18(a0),a0 ; 0x13AF02 dbra d0,$13ae74 */
        r->a[0] += 0x18u;
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0w;
        if (d0w == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;                             /* 0x13AF06 rts */
    return 0;
}
