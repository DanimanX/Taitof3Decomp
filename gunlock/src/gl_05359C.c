/* ROM 0x05359C: per-frame driver for the chasing sprite at A3. Steps the
 * (delay, code) script at (A3); the low script word may end it (negative -> the
 * handler at (A3) is cleared). Clamps the byte sub-position at 6(A3) into
 * 0..0xA0, eases 0xC(A3) by /32 and 0x10(A3) toward A5-0x294C by /8 and
 * integrates both into 0x14/0x18(A3). If bit 0 of the plane byte at 5(A3) is
 * set, it emits the sprite via 0x2D1C4 with tile base 0x000C63AA (0x000C63CC
 * when the word at 0x42(A4) is 3). */
#include "gl_auto.h"

int Gl_05359C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint16_t w;

    w = rd16(m, a3 + 0x4u);                     /* 0x05359C subq.w #1,$4(a3) */
    w = (uint16_t)(w - 1u);
    wr16(m, a3 + 0x4u, w);
    if ((int16_t)w < 0) {                       /* 0x0535A0 bpl.s $535b2 */
        a0 = rd32(m, a3 + 0x0u);                /* 0x0535A2 movea.l (a3),a0 */
        w = rd16(m, a0);                        /* 0x0535A4 move.w (a0)+,$4(a3) */
        a0 += 2u;
        wr16(m, a3 + 0x4u, w);
        if ((int16_t)w < 0)                     /* 0x0535A8 bmi.w $53632 */
            goto clear_handler;
        wr16(m, a3 + 0x8u, rd16(m, a0));        /* 0x0535AC move.w (a0)+,$8(a3) */
        a0 += 2u;
        wr32(m, a3 + 0x0u, a0);                 /* 0x0535B0 move.l a0,(a3) */
    }

    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a3 + 0x8u)); /* 0x0535B2/0x0535B6 */
    d2 = (uint32_t)rd8(m, a3 + 0x6u);           /* 0x0535B8 moveq #0,d2 ; 0x0535BA move.b $6(a3),d2 */
    w = (uint16_t)((uint16_t)d0 + (uint16_t)d2);/* 0x0535BE add.w d2,d0 */
    d0 = set_word(d0, w);
    if ((int16_t)w < 0) {                       /* 0x0535C0 bpl.s $535c6 */
        d0 = 0u;                                /* 0x0535C2 moveq #0,d0 */
    } else if ((int16_t)w > 0x00A0) {           /* 0x0535C6 cmpi.w #$a0,d0 */
        d0 = set_word(d0, 0x00A0u);             /* 0x0535CC move.w #$a0,d0 */
    }
    wr8(m, a3 + 0x6u, (uint8_t)d0);             /* 0x0535D0 move.b d0,$6(a3) */

    d0 = rd32(m, a3 + 0x0Cu);                   /* 0x0535D4 move.l $c(a3),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x0535D8 asr.l #$5,d0 */
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) - d0); /* 0x0535DA sub.l d0,$c(a3) */

    d0 = rd32(m, a3 + 0x0Cu);                   /* 0x0535DE move.l $c(a3),d0 */
    wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + d0); /* 0x0535E2 add.l d0,$14(a3) */

    d0 = rd32(m, a5 - 0x294Cu);                 /* 0x0535E6 move.l -$294c(a5),d0 */
    d0 -= rd32(m, a3 + 0x10u);                  /* 0x0535EA sub.l $10(a3),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);          /* 0x0535EE asr.l #$3,d0 */
    wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + d0); /* 0x0535F0 add.l d0,$10(a3) */

    d0 = rd32(m, a3 + 0x10u);                   /* 0x0535F4 move.l $10(a3),d0 */
    wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) + d0); /* 0x0535F8 add.l d0,$18(a3) */

    if ((rd8(m, a3 + 0x5u) & 1u) == 0u)         /* 0x0535FC btst #0,$5(a3) ; 0x053602 beq.s */
        goto plain_rts;                         /* 0x053634 rts */

    d0 = rd32(m, a3 + 0x14u);                   /* 0x053604 movem.l $14(a3),d0-d1 */
    d1 = rd32(m, a3 + 0x18u);
    d3 = set_word(d3, rd16(m, a4 + 0x46u));     /* 0x05360A move.w $46(a4),d3 */
    d4 = (d4 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3 + 0x6u); /* 0x05360E move.b $6(a3),d4 */
    d5 = (uint32_t)rd8(m, a3 + 0x9u);           /* 0x053612 moveq #0,d5 ; 0x053614 move.b $9(a3),d5 */
    a0 = 0x000C63AAu;                           /* 0x053618 lea $c63aa.l,a0 */
    if (rd16(m, a4 + 0x42u) == 3u)              /* 0x05361E cmpi.w #$3,$42(a4) ; 0x053624 bne.s */
        a0 = 0x000C63CCu;                       /* 0x053626 lea $c63cc.l,a0 */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5; r->a[0] = a0;
    return Gl_02D1C4(m, r);                     /* 0x05362C jmp $2d1c4.l */

clear_handler:
    wr16(m, a3 + 0x0u, 0u);                     /* 0x053632 clr.w (a3) */
plain_rts:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5; r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x053634 rts */
    return 0;
}
