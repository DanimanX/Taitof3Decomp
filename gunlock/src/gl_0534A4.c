/* ROM 0x0534A4: per-frame driver for the scripted sprite object at A3. Pulls
 * the next (delay, code) word pair from the script pointer at (A3), clamps the
 * byte sub-position at 6/7(A3) into 0..0xA0, eases the two long velocities at
 * 0xC/0x10(A3) toward their targets and integrates them into 0x14/0x18(A3);
 * off screen vertically it clears the handler, otherwise hands the position to
 * the sprite emitter 0x2DA44 with the tile base 0x000C638E (or 0x000C639C and
 * D4 biased by -0x8000 when the byte at 6(A3) has bit 7 set). */
#include "gl_auto.h"

int Gl_0534A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0];
    uint16_t w;

    /* 0x0534A4 tst.w $4(a3) ; 0x0534A8 bmi.s $534bc */
    w = rd16(m, a3 + 0x4u);
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                 /* 0x0534AA subq.w #1,$4(a3) */
        wr16(m, a3 + 0x4u, w);
        if ((int16_t)w < 0) {                   /* 0x0534AE bpl.s $534bc */
            a0 = rd32(m, a3 + 0x0u);            /* 0x0534B0 movea.l (a3),a0 */
            wr16(m, a3 + 0x4u, rd16(m, a0));    /* 0x0534B2 move.w (a0)+,$4(a3) */
            a0 += 2u;
            wr16(m, a3 + 0x8u, rd16(m, a0));    /* 0x0534B6 move.w (a0)+,$8(a3) */
            a0 += 2u;
            wr32(m, a3 + 0x0u, a0);             /* 0x0534BA move.l a0,(a3) */
        }
    }

    /* 0x0534BC..0x0534C6: D0 = sext8(8(A3)), D1 = sext8(9(A3)) in their low word */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a3 + 0x8u));
    d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)rd8(m, a3 + 0x9u));

    d2 = (uint32_t)rd8(m, a3 + 0x6u);           /* 0x0534C8 moveq #0,d2 ; 0x0534CA move.b $6(a3),d2 */
    w = (uint16_t)((uint16_t)d0 + (uint16_t)d2);/* 0x0534CE add.w d2,d0 */
    d0 = set_word(d0, w);
    if ((int16_t)w < 0) {                       /* 0x0534D0 bpl.s $534d6 */
        d0 = 0u;                                /* 0x0534D2 moveq #0,d0 */
    } else if ((int16_t)w > 0x00A0) {           /* 0x0534D6 cmpi.w #$a0,d0 */
        d0 = set_word(d0, 0x00A0u);             /* 0x0534DC move.w #$a0,d0 */
    }

    d2 = (uint32_t)rd8(m, a3 + 0x7u);           /* 0x0534E0 moveq #0,d2 ; 0x0534E2 move.b $7(a3),d2 */
    w = (uint16_t)((uint16_t)d1 + (uint16_t)d2);/* 0x0534E6 add.w d2,d1 */
    d1 = set_word(d1, w);
    if ((int16_t)w < 0) {                       /* 0x0534E8 bpl.s $534ee */
        d1 = 0u;                                /* 0x0534EA moveq #0,d1 */
    } else if ((int16_t)w > 0x00A0) {           /* 0x0534EE cmpi.w #$a0,d1 */
        d1 = set_word(d1, 0x00A0u);             /* 0x0534F4 move.w #$a0,d1 */
    }

    wr8(m, a3 + 0x6u, (uint8_t)d0);             /* 0x0534F8 move.b d0,$6(a3) */
    wr8(m, a3 + 0x7u, (uint8_t)d1);             /* 0x0534FC move.b d1,$7(a3) */

    d0 = 0x000001FFu;                           /* 0x053500 move.l #$1ff,d0 */
    d0 -= rd32(m, a3 + 0x0Cu);                  /* 0x053506 sub.l $c(a3),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x05350A asr.l #$5,d0 */
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d0); /* 0x05350C add.l d0,$c(a3) */

    d0 = rd32(m, a3 + 0x0Cu);                   /* 0x053510 move.l $c(a3),d0 */
    if ((int32_t)d0 >= 0)                       /* 0x053514 bmi.s $5351a */
        wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + d0); /* 0x053516 add.l d0,$14(a3) */

    if ((int32_t)rd32(m, a3 + 0x14u) >= (int32_t)0x0000BC00) /* 0x05351A cmpi.l #$bc00 ; 0x053522 bge.s */
        goto clear_handler;                     /* 0x053584 */

    d0 = rd32(m, a5 - 0x294Cu);                 /* 0x053524 move.l -$294c(a5),d0 */
    d0 -= rd32(m, a3 + 0x10u);                  /* 0x053528 sub.l $10(a3),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x05352C asr.l #$5,d0 */
    wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + d0); /* 0x05352E add.l d0,$10(a3) */

    d0 = rd32(m, a3 + 0x10u);                   /* 0x053532 move.l $10(a3),d0 */
    if ((int32_t)d0 < 0)                        /* 0x053536 bpl.s $5353c */
        wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) + d0); /* 0x053538 add.l d0,$18(a3) */

    if ((int32_t)rd32(m, a3 + 0x18u) <= (int32_t)0xFFFF2800) /* 0x05353C cmpi.l #$ffff2800 ; 0x053544 ble.s */
        goto clear_handler;                     /* 0x053584 */

    if ((int32_t)rd32(m, a3 + 0x18u) >= (int32_t)0x0000D800) /* 0x053546 cmpi.l #$d800 ; 0x05354E bge.s */
        goto plain_rts;                         /* 0x053582 */

    d0 = rd32(m, a3 + 0x14u);                   /* 0x053550 movem.l $14(a3),d0-d1 */
    d1 = rd32(m, a3 + 0x18u);
    d3 = set_word(d3, rd16(m, a4 + 0x46u));     /* 0x053556 move.w $46(a4),d3 */
    d4 = set_word(d4, rd16(m, a3 + 0x6u));      /* 0x05355A move.w $6(a3),d4 */

    if (rd8(m, a3 + 0x6u) < 0x80u) {            /* 0x05355E cmpi.b #$80,$6(a3) ; 0x053564 bcc.s */
        a0 = 0x000C638Eu;                       /* 0x053566 lea $c638e.l,a0 */
    } else {
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x8000u)); /* 0x053572 subi.w #$8000,d4 */
        a0 = 0x000C639Cu;                       /* 0x053576 lea $c639c.l,a0 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->a[0] = a0;
    return Gl_02DA44(m, r);                     /* 0x05356C / 0x05357C jmp $2da44.l */

clear_handler:
    wr16(m, a3 + 0x0u, 0u);                     /* 0x053584 clr.w (a3) */
plain_rts:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x053582 / 0x053586 rts */
    return 0;
}
