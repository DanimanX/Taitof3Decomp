/* ROM 0x0BEF1A: draw the object's portrait/ID number into the F3 text RAM
 * tile map: pick the tile base from +0x50 & 0xF, write the two tile-map longs
 * at 0x61C000/0x61C080 (or 0x61C04C/0x61C0CC when +0x4 has its high word
 * set), and when the number +0x106 changed, either store one digit tile at
 * 0x61C104 (0x61C14E) or format the number into 0x61C102 (0x61C14C) with the
 * decimal writer at 0x006AA8. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_0BEF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d0 = wset(d0, rd16(m, a4 + 0x0106u));        /* 0x0BEF1A move.w $106(a4),d0 */
    if ((int16_t)d0 < 0)                         /* 0x0BEF1E bpl.b */
        d0 = 0u;                                 /* 0x0BEF20 moveq #0,d0 */
    d1 = wset(d1, rd16(m, a4 + 0x0050u));        /* 0x0BEF22 move.w $50(a4),d1 */
    if ((int16_t)d1 <= 0)                        /* 0x0BEF26 bgt.b */
        d1 = 0u;                                 /* 0x0BEF28 moveq #0,d1 */
    d1 &= 0xFu;                                  /* 0x0BEF2A andi.l #$f,d1 */

    if ((int16_t)rd16(m, a4 + 0x04u) == 0) {     /* 0x0BEF30 tst.w $4(a4) */
        wr32(m, 0x0061C000u, 0x08310850u);       /* 0x0BEF36 */
        d1 += 0x102A1030u;                       /* 0x0BEF40 addi.l #$102a1030,d1 */
        wr32(m, 0x0061C080u, d1);                /* 0x0BEF46 move.l d1,$61c080.l */
        if ((uint16_t)d0 != rd16(m, a4 + 0x0852u)) {   /* 0x0BEF4C beq.b $bef84 */
            wr16(m, a4 + 0x0852u, (uint16_t)d0); /* 0x0BEF52 */
            wr16(m, 0x0061C100u, 0x0442u);       /* 0x0BEF56 move.w #$442,$61c100 */
            if ((int16_t)d0 < 0x0A) {            /* 0x0BEF5E blt.b $bef86 */
                wr16(m, 0x0061C102u, 0u);        /* 0x0BEF86 clr.w $61c102 */
                d0 = wset(d0, (uint16_t)((d0 & 0xFu) + 0x1030u)); /* 0x0BEF8C/0x0BEF90 */
                wr16(m, 0x0061C104u, (uint16_t)d0); /* 0x0BEF94 */
            } else {
                d0 &= 0x7Fu;                     /* 0x0BEF64 andi.l #$7f,d0 */
                push_word(m, r, 8u);             /* 0x0BEF6A move.w #$8,-(a7) */
                push_long(m, r, 0x0061C102u);    /* 0x0BEF6E pea.l $61c102 */
                push_word(m, r, 2u);             /* 0x0BEF74 move.w #$2,-(a7) */
                push_long(m, r, d0);             /* 0x0BEF78 move.l d0,-(a7) */
                push_long(m, r, 0x0BEF80u);      /* 0x0BEF7A jsr $6aa8 */
                Ea_006AA8(m, r);
                d0 = r->d[0];                    /* D0 = writer's end pointer */
                r->a[7] += 12u;                  /* 0x0BEF80 lea $c(a7),a7 */
            }
        }
    } else {
        wr32(m, 0x0061C04Cu, 0x06320650u);       /* 0x0BEF9C */
        d1 += 0x102A1030u;                       /* 0x0BEFA6 addi.l #$102a1030,d1 */
        wr32(m, 0x0061C0CCu, d1);                /* 0x0BEFAC move.l d1,$61c0cc.l */
        if ((uint16_t)d0 != rd16(m, a4 + 0x0852u)) {   /* 0x0BEFB2 beq.b $befea */
            wr16(m, a4 + 0x0852u, (uint16_t)d0); /* 0x0BEFB8 */
            wr16(m, 0x0061C14Au, 0x0442u);       /* 0x0BEFBC move.w #$442,$61c14a */
            if ((int16_t)d0 < 0x0A) {            /* 0x0BEFC4 blt.b $befec */
                wr16(m, 0x0061C14Cu, 0u);        /* 0x0BEFEC clr.w $61c14c */
                d0 = wset(d0, (uint16_t)((d0 & 0xFu) + 0x1030u)); /* 0x0BEFF2/0x0BEFF6 */
                wr16(m, 0x0061C14Eu, (uint16_t)d0); /* 0x0BEFFA */
            } else {
                d0 &= 0x7Fu;                     /* 0x0BEFCA andi.l #$7f,d0 */
                push_word(m, r, 8u);             /* 0x0BEFD0 move.w #$8,-(a7) */
                push_long(m, r, 0x0061C14Cu);    /* 0x0BEFD4 pea.l $61c14c */
                push_word(m, r, 2u);             /* 0x0BEFDA move.w #$2,-(a7) */
                push_long(m, r, d0);             /* 0x0BEFDE move.l d0,-(a7) */
                push_long(m, r, 0x0BEFE6u);      /* 0x0BEFE0 jsr $6aa8 */
                Ea_006AA8(m, r);
                d0 = r->d[0];                    /* D0 = writer's end pointer */
                r->a[7] += 12u;                  /* 0x0BEFE6 lea $c(a7),a7 */
            }
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                               /* 0x0BEF84 / 0x0BEF9A / 0x0BF000 rts */
    return 0;
}
