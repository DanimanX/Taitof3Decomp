/* ROM 0x0775FA: fetch the next animation/steering record of the A4 object
 * from the script pointer at $98(A4) while $62(A4) is negative. The record is
 * a target x ($7C, absolute or relative depending on the sign of $42), a
 * speed ($74), a y offset added to $84, a mode word ($A0) and a final delta
 * added to $9C. A negative mode word also shears the whole record by the
 * A5-0x5CF0 scanline count. The mode byte then selects the sprite/behaviour
 * pair from the 0x776E2/0x776F2/0x77702/0x77722 tables (cases 5 and 6). */
#include "gl_auto.h"

int Gl_0775FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2, d0, d1;
    uint16_t w;
    uint8_t mode;

    /* 0x0775FA tst.b $62(a4) ; 0x0775FE bpl.w $776d0 */
    if ((int8_t)rd8(m, a4 + 0x62u) >= 0) {
        r->a[7] = sp + 4u;                             /* 0x0776D0 rts */
        return 0;
    }

    a2 = rd32(m, a4 + 0x98u);                          /* 0x077602 movea.l $98(a4),a2 */
    r->a[2] = a2;

    /* 0x077606 tst.b $42(a4) ; 0x07760A bmi.b $77612 */
    if ((int8_t)rd8(m, a4 + 0x42u) >= 0) {
        wr32(m, a4 + 0x7Cu, rd32(m, a2));              /* 0x07760C move.l (a2)+,$7c(a4) */
        a2 += 4u;
    } else {
        d0 = rd32(m, a2);                              /* 0x077612 move.l (a2)+,d0 */
        a2 += 4u;
        wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) + d0); /* 0x077614 add.l d0,$7c(a4) */
    }

    wr32(m, a4 + 0x74u, rd32(m, a2));                  /* 0x077618 move.l (a2)+,$74(a4) */
    a2 += 4u;
    d0 = rd32(m, a2);                                  /* 0x07761C move.l (a2)+,d0 */
    a2 += 4u;
    wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) + d0);     /* 0x07761E add.l d0,$84(a4) */

    w = rd16(m, a2);                                   /* 0x077622 move.w (a2)+,$a0(a4) */
    a2 += 2u;
    wr16(m, a4 + 0xA0u, w);
    if ((w & 0x8000u) != 0u) {                         /* 0x077626 bpl.b $77640 */
        /* 0x077628 move.w -$5cf0(a5),d0 (high word of d0 kept) ;
         * 0x07762C mulu.w #$400,d0 ; 0x077630 sub.l d0,$9c(a4) ;
         * 0x077634 asr.l #$1,d0 ; 0x077636 sub.l d0,$84(a4) ;
         * 0x07763A andi.w #$fff,$a0(a4) */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x5CF0u);
        d0 = (uint32_t)(uint16_t)d0 * 0x00000400u;
        wr32(m, a4 + 0x9Cu, rd32(m, a4 + 0x9Cu) - d0);
        d0 = (uint32_t)((int32_t)d0 >> 1);
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - d0);
        wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) & 0x0FFFu));
    }

    /* 0x077640 move.l $84(a4),d0 ; 0x077644 sub.l $10(a4),d0 ; 0x077648 move.l d0,d1 ;
     * 0x07764A bpl.b $7764e ; 0x07764C neg.l d0 ; 0x07764E andi.l #$fffff800,d0 ;
     * 0x077654 move.l d0,$90(a4) ; 0x077658 asr.l #$1,d0 ; 0x07765A move.l d0,$94(a4) ;
     * 0x07765E asr.l #$4,d1 ; 0x077660 move.l d1,$78(a4) */
    d0 = rd32(m, a4 + 0x84u) - rd32(m, a4 + 0x10u);
    d1 = d0;
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    d0 &= 0xFFFFF800u;
    wr32(m, a4 + 0x90u, d0);
    d0 = (uint32_t)((int32_t)d0 >> 1);
    wr32(m, a4 + 0x94u, d0);
    d1 = (uint32_t)((int32_t)d1 >> 4);
    wr32(m, a4 + 0x78u, d1);
    r->d[1] = d1;

    /* 0x077664 cmpi.b #$5,$a0(a4) ; 0x07766A beq.b $77678 ;
     * 0x07766C cmpi.b #$6,$a0(a4) ; 0x077672 beq.b $7769c ;
     * 0x077674 bcs.b $776c6 ; 0x077676 bra.b $776c0 */
    mode = rd8(m, a4 + 0xA0u);
    if (mode == 5u) {
        /* 0x077678 tst.b -$34ef(a5) ; 0x07767C beq.b $776c0 */
        if (rd8(m, a5 - 0x34EFu) != 0u) {
            uint32_t idx = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x5CF0u);
            /* 0x07767E move.w -$5cf0(a5),d1 ; 0x077682 move.b $6e(PC,D1.w),$62(a4) ;
             * 0x07768A move.w $76(PC,D1.w*2),$a8(a4) ; 0x077692 move.b $8e(PC,D1.w),$aa(a4) */
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                    | (uint32_t)rd16(m, a5 - 0x5CF0u);
            wr8(m, a4 + 0x62u, rd8(m, 0x0776F2u + idx));
            wr16(m, a4 + 0xA8u, rd16(m, 0x077702u + idx * 2u));
            wr8(m, a4 + 0xAAu, rd8(m, 0x077722u + idx));
        } else {
            wr8(m, a4 + 0xA0u, 0u);                    /* 0x0776C0 move.b #$0,$a0(a4) */
        }
    } else if (mode == 6u) {
        /* 0x07769C tst.b -$34ef(a5) ; 0x0776A0 beq.b $776c0 */
        if (rd8(m, a5 - 0x34EFu) != 0u) {
            uint32_t idx = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x5CF0u);
            /* 0x0776A2 move.w -$5cf0(a5),d1 ; 0x0776A6 move.b $3a(PC,D1.w),$62(a4) ;
             * 0x0776AE move.w $52(PC,D1.w*2),$a8(a4) ; 0x0776B6 move.b $6a(PC,D1.w),$aa(a4) */
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                    | (uint32_t)rd16(m, a5 - 0x5CF0u);
            wr8(m, a4 + 0x62u, rd8(m, 0x0776E2u + idx));
            wr16(m, a4 + 0xA8u, rd16(m, 0x077702u + idx * 2u));
            wr8(m, a4 + 0xAAu, rd8(m, 0x077722u + idx));
        } else {
            wr8(m, a4 + 0xA0u, 0u);
        }
    } else if (mode < 5u) {
        /* 0x077674 bcs.b $776c6 : no table lookup */
    } else {
        wr8(m, a4 + 0xA0u, 0u);                        /* 0x077676 bra.b $776c0 */
    }

    /* 0x0776C6 move.l (a2)+,d0 ; 0x0776C8 add.l d0,$9c(a4) ;
     * 0x0776CC move.l a2,$98(a4) ; 0x0776D0 rts */
    d0 = rd32(m, a2);
    a2 += 4u;
    wr32(m, a4 + 0x9Cu, rd32(m, a4 + 0x9Cu) + d0);
    wr32(m, a4 + 0x98u, a2);
    r->a[2] = a2;
    r->d[0] = d0;

    r->a[7] = sp + 4u;
    return 0;
}
