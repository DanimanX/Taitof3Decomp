/* ROM 0x0D0276: emit the sprite columns of one scenery strip. A4+0x10 picks
 * the 16-byte entry of the 0x0D0434 table (and the layer count in D5); the
 * five overlapping 4-byte windows of that entry each yield a run length that
 * indexes the 0x0D03F0 word table for the tile words, and the run is queued
 * as 0x0A / 0x30 sprite records in the A5+0x1D00 ring. */
#include "ea_auto.h"

/* btst.b #n,Dn on a data register tests bit (n mod 32) of the whole long
 * (only a memory destination reduces the number to n mod 8). */
static int btst_reg(uint32_t reg, unsigned n)
{
    return (reg >> (n & 31u)) & 1u;
}

/* Queue one 8-word record into the A5+0x1D00 ring: three leading words,
 * (d1, d0, d2, d3) then the A1 long. */
static void ea_emit(const f3mem_t *m, f3regs_t *r, uint16_t head, uint16_t d0,
                    uint16_t d1, uint16_t d2, uint16_t d3, uint32_t last)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1D00u);

    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 2u; wr16(m, a0, head);
    a0 -= 2u; wr16(m, a0, d1);
    a0 -= 2u; wr16(m, a0, d0);
    a0 -= 2u; wr16(m, a0, d2);
    a0 -= 2u; wr16(m, a0, d3);
    a0 -= 4u; wr32(m, a0, last);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);
    r->a[0] = a0;
}

int Ea_0D0276(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a1 = r->a[1], a2, a3, d0, d1, d2, d5, d6;
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint32_t d7 = r->d[7];

    /* 0x0D0276 move.w $10(a4),d0 ; 0x0D027A lsr.w #$2,d0 ;
     * 0x0D027C move.w d0,d5 ; 0x0D027E andi.w #$f,d0 ; 0x0D0282 lsl.w #$4,d0 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0010u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 2));
    r->d[0] = d0;
    d5 = set_word(r->d[5], (uint16_t)d0);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x000Fu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 4));
    /* 0x0D0284 lea.l $d0434(pc),a3 ; 0x0D0288 adda.w d0,a3 ;
     * 0x0D028A lsr.w #$4,d5 ; 0x0D028C addq.w #$2,d5 ;
     * 0x0D028E lea.l $d03f0(pc),a2 ; 0x0D0292 moveq #$4,d6 */
    a3 = 0x000D0434u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d5 = set_word(d5, (uint16_t)(((uint16_t)d5 >> 4) + 2u));
    a2 = 0x000D03F0u;
    d6 = 4u;

    for (;;) {
        uint16_t dw;

        /* 0x0D0294 move.w $2(a3),d2 ; 0x0D0298 move.w (a3),d1 ;
         * 0x0D029A sub.w d1,d2 ; 0x0D029C ble.w $d03aa */
        d2 = set_word(r->d[2], rd16(m, a3 + 2u));
        d1 = set_word(r->d[1], rd16(m, a3));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d1));
        r->d[2] = d2;
        r->d[1] = d1;
        if ((int16_t)(uint16_t)d2 <= 0)
            goto next;

        /* 0x0D02A0 move.w $2(a2,d2.w*4),d3 ; 0x0D02A4 move.w (a2,d2.w*4),d2 */
        d3 = set_word(r->d[3], rd16(m, a2 +
                      (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u + 2u));
        d2 = set_word(d2, rd16(m, a2 +
                      (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u));
        /* 0x0D02A8 move.w d2,d4 ; 0x0D02AA lsr.w #$5,d4 ;
         * 0x0D02AC andi.w #$7,d5 */
        d4 = set_word(r->d[4], (uint16_t)d2);
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 >> 5));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 7u));
        /* 0x0D02B0 move.w ([$12,a4],d5.w*2),d0 : a long pointer at A4+0x12,
         * indexed by D5.w * 2 */
        d0 = set_word(d0, rd16(m, rd32(m, a4 + 0x0012u) +
                      (uint32_t)(int32_t)(int16_t)(uint16_t)d5 * 2u));
        /* 0x0D02B6 add.w $c(a4),d1 ; 0x0D02BA sub.w $1bc6(a5),d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x000Cu)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
        /* 0x0D02BE tst.l d7 ; 0x0D02C0 bpl.b $d0334 */
        if ((int32_t)d7 < 0) {
            /* 0x0D02C2 lea.l $d05a4(pc),a1 ; 0x0D02C6 tst.b (a1,d0.w) ;
             * 0x0D02CA bmi.w $d0324 */
            a1 = 0x000D05A4u;
            if ((rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0)
                 & 0x80u) != 0u) {
                /* 0x0D0324 move.w $a(a4),d0 ; subq.w #$8,d0 ;
                 * add.w d4,d0 ; sub.w $1bc4(a5),d0 ; bra.w $d0374 */
                d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x000Au) - 8u));
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4));
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
                goto l374;
            }
            /* 0x0D02CE move.b (a1,d0.w),d0 ; 0x0D02D2 ext.w d0 ;
             * 0x0D02D4 movea.l $2da(pc,d0.w*4),a1 — pre-indexed memory
             * indirect: one long read at 0xD02D6 + 0x2DA + d0.w * 4 */
            d0 = set_word(d0, rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0));
            d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0);
            a1 = rd32(m, 0x000D02D6u + 0x2DAu +
                      (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
            /* 0x0D02DC btst.b #$1,$f(a4) ; 0x0D02E2 beq.b $d02e6 */
            if ((rd8(m, a4 + 0x000Fu) & 0x02u) != 0u)
                a1 += 4u;                              /* 0x0D02E4 addq.w #$4,a1 */
            a1 = rd32(m, a1);                          /* 0x0D02E6 movea.l (a1),a1 */
            r->a[1] = a1;
            /* 0x0D02E8 move.w $a(a4),d0 ; 0x0D02EC subi.w #$10,d0 ;
             * 0x0D02F0 add.w d4,d0 ; 0x0D02F2 sub.w $1bc4(a5),d0 */
            d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x000Au) - 0x10u));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
            /* 0x0D02F6 tst.w $1cf0(a5) ; 0x0D02FA beq.b $d031e */
            if (rd16(m, a5 + 0x1CF0u) != 0u)
                ea_emit(m, r, 0x000Au, (uint16_t)d0, (uint16_t)d1,
                        (uint16_t)d2, (uint16_t)d3, a1);
            /* 0x0D031E addq.w #$8,d0 ; 0x0D0320 bra.w $d0374 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u));
            goto l374;
        }

        /* 0x0D0334 movea.l $23e(pc,d0.w*4),a1 — pre-indexed memory
         * indirect: one long read at 0xD0336 + 0x23E + d0.w * 4 ;
         * 0x0D033C move.w $a(a4),d0 ; subq.w #$8,d0 ;
         * add.w d4,d0 ; sub.w $1bc4(a5),d0 */
        a1 = rd32(m, 0x000D0336u + 0x23Eu +
                  (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
        r->a[1] = a1;
        d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x000Au) - 8u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
        /* 0x0D0348 tst.w d7 ; 0x0D034A bpl.b $d0374 ;
         * 0x0D034C tst.w $1cf0(a5) ; 0x0D0350 beq.b $d0374 */
        if ((int16_t)(uint16_t)d7 >= 0 || rd16(m, a5 + 0x1CF0u) == 0u)
            goto l374;
        ea_emit(m, r, 0x0030u, (uint16_t)d0, (uint16_t)d1,
                (uint16_t)d2, (uint16_t)d3, a1);

    l374:
        /* 0x0D0374 subq.w #$8,d0 ; 0x0D0376 add.w d4,d0 ;
         * 0x0D0378 btst.b #$e,d7 ; 0x0D037C beq.b $d03aa ;
         * 0x0D037E tst.w $1cf0(a5) ; 0x0D0382 beq.b $d03aa */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 8u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4));
        r->d[0] = d0;
        if (btst_reg(d7, 14u) != 0 && rd16(m, a5 + 0x1CF0u) != 0u) {
            /* 0x0D0384..0x0D039C: record 0x0A with the A5+0x1D00 ring long
             * replaced by the 0x3FE4A pattern pointer */
            uint32_t a0 = rd32(m, a5 + 0x1D00u);

            dw = (uint16_t)d0;
            a0 -= 2u; wr16(m, a0, 0x0000u);
            a0 -= 2u; wr16(m, a0, 0x0000u);
            a0 -= 2u; wr16(m, a0, 0x000Au);
            a0 -= 2u; wr16(m, a0, (uint16_t)d1);
            a0 -= 2u; wr16(m, a0, dw);
            a0 -= 2u; wr16(m, a0, (uint16_t)d2);
            a0 -= 2u; wr16(m, a0, (uint16_t)d3);
            a0 -= 4u; wr32(m, a0, 0x0003FE4Au);
            wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
            wr32(m, a5 + 0x1D00u, a0);
            r->a[0] = a0;
        }

    next:
        /* 0x0D03AA addq.w #$2,a3 ; 0x0D03AC subq.w #$1,d5 ;
         * 0x0D03AE lsl.l #$2,d7 ; 0x0D03B0 dbra d6,$d0294 */
        a3 += 2u;
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - 1u));
        d7 <<= 2;
        if (d6 == 0u) {
            d6 = 0xFFFFu;
            break;
        }
        d6 = (uint16_t)(d6 - 1u);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[6] = set_word(r->d[6], (uint16_t)d6);
    r->d[7] = d7;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                     /* 0x0D03B4 rts */
    return 0;
}
