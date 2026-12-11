/* ROM 0x068DCC: sprite-effect frame step. Copies the angle byte A4+0x41 into
 * A4+0x38, clears A4+0x39, (re)seeds the 8 block records at A4+0x80 via
 * Gl_068FAC when A5-0x5CE4 is zero, then integrates every live block (drag on
 * A4+0x14/0x18, gravity A4+0x1C on the first pass, position updates from the
 * speeds and the scroll delta A5-0x294C) before tail-jumping to the block
 * drawer Gl_068E94. If no block is free (or the spawn is still pending) the
 * effect is killed: word A4 = 0 and return. */
#include "gl_auto.h"

int Gl_068DCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d7;
    uint32_t d0, d7hi;
    int16_t s;

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x068DCC move.b $41(a4), d1 */
    wr8(m, a4 + 0x38u, (uint8_t)r->d[1]);                   /* 0x068DD0 move.b d1, $38(a4) */
    wr8(m, a4 + 0x39u, 0u);                                 /* 0x068DD4 move.b #$0, $39(a4) */
    push_long(m, r, 0x00068DDEu);                           /* 0x068DDA jsr $68fac(pc) */
    if (Gl_068FAC(m, r) < 0) return -1;
    wr32(m, a4 + 0x04u, 0x00068DE6u);                       /* 0x068DDE move.l #$68de6, $4(a4) */

    /* 0x068DE6 */
    if (rd16(m, a5 - 0x5CE4u) != 0u)                        /* 0x068DE6 tst.w -$5ce4(a5) ; bne $68e70 */
        goto kill;
    d7hi = r->d[7] & 0xFFFF0000u;                           /* 0x068DF2: Gl_068F8C only writes the low word of D7 */
    push_long(m, r, 0x00068DF2u);                           /* 0x068DEE jsr $68f8c(pc) */
    if (Gl_068F8C(m, r) < 0) return -1;
    r->d[7] = d7hi | (r->d[7] & 0xFFFFu);
    if ((uint16_t)r->d[0] == rd16(m, a4 + 0x62u))           /* 0x068DF2 beq $68e70 (cmp.w $62(a4), d0) */
        goto kill;

    a3 = a4 + 0x80u;                                        /* 0x068DF6 lea.l $80(a4), a3 */
    d7 = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);              /* 0x068DFA subq.w #$1, d7 */
    for (;;) {
        if (rd8(m, a3) != 0u) {                             /* 0x068E00 tst.b (a3) ; beq $68e64 */
            /* 0x068E04 drag on the two plane speeds */
            d0 = (uint32_t)((int32_t)rd32(m, a3 + 0x14u) >> 5);
            wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) - d0);  /* 0x068E0A sub.l d0, $14(a3) */
            d0 = (uint32_t)((int32_t)rd32(m, a3 + 0x18u) >> 5);
            wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) - d0);  /* 0x068E14 sub.l d0, $18(a3) */

            if (rd8(m, a3 + 7u) == 0u) {                    /* 0x068E18 tst.b $7(a3) ; bne $68e3e */
                wr32(m, a3 + 0x1Cu, rd32(m, a3 + 0x1Cu) + 0x18u); /* 0x068E1E addi.l #$18, $1c(a3) */
                d0 = rd32(m, a3 + 0x1Cu);                   /* 0x068E26 */
                wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + d0); /* 0x068E2A add.l d0, $10(a3) */
                if ((int32_t)rd32(m, a3 + 0x10u) >= 0x80000) /* 0x068E2E cmpi.l #$80000 ; blt $68e3a */
                    wr8(m, a3, 0u);                         /* 0x068E38 clr.b (a3) */
                wr8(m, a3 + 7u, (uint8_t)(rd8(m, a3 + 7u) + 1u)); /* 0x068E3A addq.b #$1, $7(a3) */
            }

            d0 = rd32(m, a3 + 0x14u);                       /* 0x068E3E */
            wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) + d0);  /* 0x068E42 add.l d0, $8(a3) */
            d0 = rd32(m, a3 + 0x18u) + rd32(m, a5 - 0x294Cu); /* 0x068E46..0x068E4A */
            wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d0);  /* 0x068E4E add.l d0, $c(a3) */
            d0 = rd8(m, a3 + 3u);                           /* 0x068E52 move.b $3(a3), d0 */
            wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) + (uint8_t)d0)); /* 0x068E56 add.b d0, $2(a3) */
            wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) & 0x3Fu));       /* 0x068E5A andi.b #$3f, $2(a3) */
            wr8(m, a3 + 7u, (uint8_t)(rd8(m, a3 + 7u) - 1u));          /* 0x068E60 subq.b #$1, $7(a3) */
        }
        a3 += 0x20u;                                        /* 0x068E64 adda.w #$20, a3 */
        s = (int16_t)(d7 - 1u);                             /* 0x068E68 dbra d7, $68e00 */
        d7 = (uint16_t)s;
        if (s == -1)
            break;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    return Gl_068E94(m, r);                                 /* 0x068E6C bra.w $68e94 */

kill:
    wr16(m, a4, 0u);                                        /* 0x068E70 clr.w (a4) */
    r->a[7] += 4u;                                          /* 0x068E72 rts */
    return 0;
}
