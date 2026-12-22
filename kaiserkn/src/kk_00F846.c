/* ROM 0x00F846: initialize throw state 0x59 on attacker A2 / victim A3 and tail-jump to 0x006150.
 * 0x00F892 does the same for the throw 0x5A; 0x00F8E0 and 0x00F8E4 are two slots that only go to 0x005FA4. */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to the opponent's throw counter at A3+0xEA. */
static void sKk_007C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0])); /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                 /* 0x007C6C rts */
}

/* ROM 0x00656A: count input changes and adjust throw duration D6.w. */
static void sKk_00656A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];

    if (rd8(m, r->a[5] + 0x139Au) != 0u) {                         /* 0x00656A..0x00656E (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x006626 rts */
        return;
    }

    if (rd8(m, a4 + 6u) == 0u) {                                   /* 0x006572..0x006576 */
        uint16_t end = rd16(m, a4);                                /* 0x006578 move.w $0(a4), d2 */
        r->d[2] = set_word(r->d[2], end);
        for (unsigned i = 0; i < 3u && rd16(m, a2 + 0x62u) != end; ++i) { /* 0x00657C, 0x00659C, 0x0065BC */
            uint8_t mask = (i == 0u) ? 0x0Fu : ((i == 1u) ? 0x70u : 0xFFu);
            uint32_t off = (i == 2u) ? 0x68u : 0x66u;
            uint8_t d0b = (uint8_t)(rd8(m, a2 + off) & mask);      /* 0x006582/0x0065A2/0x0065C2 */
            uint8_t d1b = (uint8_t)(rd8(m, a2 + off + 1u) & mask); /* 0x006586/0x0065A6/0x0065C6 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d0b != d1b) {                                      /* 0x006592, 0x0065B2, 0x0065CA */
                wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006596, 0x0065B6, 0x0065CE */
                r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));     /* 0x00659A, 0x0065BA, 0x0065D2 */
            }
        }
    }

    uint32_t opp = rd32(m, a2 + 0x6Cu);
    for (unsigned i = 0; i < 3u; ++i) {
        uint8_t mask = (i == 0u) ? 0x0Fu : ((i == 1u) ? 0x70u : 0xFFu);
        uint32_t off = (i == 2u) ? 0x68u : 0x66u;
        uint8_t d0b = (uint8_t)(rd8(m, opp + off) & mask);         /* 0x0065D4/0x0065F2/0x006610 */
        uint8_t d1b = (uint8_t)(rd8(m, opp + off + 1u) & mask);    /* 0x0065DC/0x0065FA/0x006618 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d0b != d1b) {                                          /* 0x0065EC, 0x00660A, 0x006620 */
            r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 2u)); /* 0x0065F0, 0x00660E, 0x006624 */
        }
    }

    r->a[7] += 4u;                                                 /* 0x006626 rts */
}

/* ROM 0x000C34: remove task by ID via Kk_000B56 and allocate its replacement via Kk_000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                        /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fall through */
}

/* ROM 0x006150: initialize paired throw on A2/A3, loop until cancelled/done, and exit via jmp ($78(A2)). */
static int sKk_006150(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    push_long(m, r, 0x00006154u);                                  /* 0x006150 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x006154 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x006158 move.w $14(a3), d0 */
    push_long(m, r, 0x00006162u);                                  /* 0x00615C jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x006162 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a3, (uint8_t)(rd8(m, a3) | 0x04u));                     /* 0x006166 bset.b #$2, $0(a3) */
    wr8(m, a3 + 1u, (uint8_t)(rd8(m, a3 + 1u) & ~0x10u));          /* 0x00616C bclr.b #$4, $1(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x006172 bset.b #$2, $2(a2) */
    wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) & ~0x10u));          /* 0x006178 bclr.b #$4, $2(a3) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x00617E move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x006184 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x006188 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00618C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x006190 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x006194 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x006198 clr.w $1e(a2) */
    r->d[6] = 0u;                                                  /* 0x00619C moveq #$0, d6 */
    r->d[7] = 0u;                                                  /* 0x00619E moveq #$0, d7 */
    r->d[0] = set_word(r->d[0], 0x001Eu);                          /* 0x0061A0 move.w #$1e, d0 */
    push_long(m, r, 0x000061A8u);                                  /* 0x0061A4 jsr $7c68.w */
    sKk_007C68(m, r);

    push_long(m, r, 0x000061ACu);                                  /* 0x0061A8 jsr $656a(pc) */
    sKk_00656A(m, r);

    if (rd16(m, a2 + 0x5Eu) != 0u || (int16_t)(uint16_t)r->d[6] >= 0x50) { /* 0x0061AC..0x0061B6 */
        d0w = rd16(m, r->a[1] + 4u);                               /* 0x0061BA move.w $4(a1), d0 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x0061BE..0x0061C4 btst.b #$0, $c(a2) ; bne.b $61c8 */
            d0w = (uint16_t)(0u - d0w);                            /* 0x0061C6 neg.w d0 */
        }
        d0w = (uint16_t)(d0w + rd16(m, a2 + 4u));                  /* 0x0061C8 add.w $4(a2), d0 */
        wr16(m, a3 + 4u, d0w);                                     /* 0x0061CC move.w d0, $4(a3) */
        d0w = (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u));/* 0x0061D0..0x0061D4 move.w $8(a2), d0 ; add.w $6(a1), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a3 + 8u, d0w);                                     /* 0x0061D8 move.w d0, $8(a3) */

        push_long(m, r, a3);                                       /* 0x0061DC move.l a3, -(a7) */
        push_word(m, r, rd16(m, a3 + 0x14u));                      /* 0x0061DE move.w $14(a3), -(a7) */
        push_long(m, r, 0x000061E6u);                              /* 0x0061E2 jsr $c34.w */
        if (sKk_000C34(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x0061E6 addq.l #$6, a7 */

        r->d[2] = rd32(m, r->a[4] - 4u);                           /* 0x0061E8 move.l -$4(a4), d2 */
        if (r->d[2] != 0u) {                                       /* 0x0061EC beq.b $61f4 (no capture reaches it yet, not counted) */
            r->a[4] -= 0x1Au;                                      /* 0x0061EE lea.l -$1a(a4), a4 */
        } else {
            r->a[4] -= 0x10u;                                      /* 0x0061F4 lea.l -$10(a4), a4 */
        }

        push_long(m, r, 0x000061FCu);                              /* 0x0061F8 jsr $631a(pc) */
        if (Kk_00631A(m, r) < 0) {
            return -1;
        }

        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x04u));      /* 0x0061FC bclr.b #$2, $2(a2) */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x006202 bclr.b #$0, $3(a2) */
        wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                  /* 0x006208 move.w $bc(a2), $1c(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x00620E move.w $20(a2), $1e(a2) */
        wr8(m, r->a[5] + 0x3C25u, 0xFFu);                          /* 0x006214 st.b $3c25(a5) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x006218 clr.w $5e(a2) */
        r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x56u));          /* 0x00621C move.w $56(a3), d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a3 + 0x0Cu));          /* 0x006220 move.w $c(a3), d1 */
        r->d[2] = set_word(r->d[2], rd16(m, a3 + 0x04u));          /* 0x006224 move.w $4(a3), d2 */
        push_long(m, r, 0x0000622Cu);                              /* 0x006228 jsr $75cc.w */
        if (Kk_0075CC(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x00006230u);                              /* 0x00622C jsr $76f0.w */
        if (Kk_0076F0(m, r) < 0) {
            return -1;
        }
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x006230 movea.l $78(a2), a0 */
        return 0;                                                  /* 0x006234 jmp (a0) (stack untouched) */
    }

    /* 0x006236 (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_00F846(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    switch (r->pc) {                                               /* the other three slots of this handler group */
    case 0x00F892u: goto L_00F892;
    case 0x00F8E0u: goto L_00F8E0;
    case 0x00F8E4u: goto L_00F8E4;
    default: break;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));          /* 0x00F846 bclr.b #$3, $3(a2) */
    d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);               /* 0x00F84C..0x00F850 move.w $c(a2), d0 ; eori.w #$100, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);                                      /* 0x00F854 move.w d0, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0010u);                                  /* 0x00F858 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0059u);                                  /* 0x00F85E move.w #$59, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x00F864 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x00F868 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x00F86E move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                       /* 0x00F874 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0050u);                                  /* 0x00F878 move.w #$50, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                  /* 0x00F87E move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x00F884 clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                  /* 0x00F888 move.w #$cf, $be(a2) */
    return sKk_006150(m, r);                                       /* 0x00F88E jmp $6150.w */

L_00F892:                                                          /* same throw, mirrored: action 0x5A, bit 3 of A2+3 set */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));           /* 0x00F892 bset.b #$3, $3(a2) */
    d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);               /* 0x00F898 move.w $c(a2), d0 ; 0x00F89C eori.w #$100, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);                                      /* 0x00F8A0 move.w d0, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0010u);                                  /* 0x00F8A4 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x005Au);                                  /* 0x00F8AA move.w #$5a, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x00F8B0 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x00F8B4 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x00F8BA move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFF4u);                                  /* 0x00F8C0 move.w #$fff4, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0060u);                                  /* 0x00F8C6 move.w #$60, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Au);                                  /* 0x00F8CC move.w #$a, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x00F8D2 clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00A2u);                                  /* 0x00F8D6 move.w #$a2, $be(a2) */
    r->pc = 0x006150u; return 0;                                   /* 0x00F8DC jmp $6150.w */
L_00F8E0:
    r->pc = 0x005FA4u; return 0;                                   /* 0x00F8E0 jmp $5fa4.w */
L_00F8E4:
    r->pc = 0x005FA4u; return 0;                                   /* 0x00F8E4 jmp $5fa4.w */
}
