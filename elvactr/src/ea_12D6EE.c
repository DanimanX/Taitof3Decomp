/* ROM 0x12D6EE: format a 32-bit value into the A5+0x1CC4 text buffer with the
 * digit-weight table picked by word 0x1C & 3 (0x12D770: decimal, 8*10^k,
 * hexadecimal or 4-bit digits), NUL-terminate it, right-align the string by
 * the width word at 0x10 and pass it with seven words to the text emitter
 * 0x12C348, whose 9-entry table at 0x12C38A dispatches to the glyph drawer
 * 0x12C40A (directly or after the 0x12C48C / 0x12C4BE width pass) and pushes
 * 16-byte entries through the A5+0x1CF0 / A5+0x1D00 display queues. */
#include "ea_auto.h"

/* asr.l: arithmetic right shift of a 32-bit value. */
static uint32_t asr32(uint32_t v, unsigned n)
{
    if (v & 0x80000000u)
        return ~(~v >> n);
    return v >> n;
}

/* muls.w: signed 16 x 16 -> 32-bit product. */
static uint32_t mulsw(uint32_t a, uint32_t b)
{
    return (uint32_t)((int32_t)(int16_t)(uint16_t)a
                      * (int32_t)(int16_t)(uint16_t)b);
}

/* 0x12C40A: walk the A1 string, look each character up in the 16-byte glyph
 * records of the A0 table and push a display entry per character into the
 * queue selected by 6+0x16 & 7 (nothing when the A5+0x1CF0 counter is 0).
 * The two measuring entries below branch here, so the rts pops the 0x12C382
 * return address 0x12C348 pushed. */
static void h_12C40A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->d[0] = 0u;                                         /* 12C40A clr.l d0 */
    r->d[1] = 0u;                                         /* 12C40C clr.l d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x0Cu));     /* 12C40E move.w $c(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x0Eu));     /* 12C412 move.w $e(a6),d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6 + 0x12u));     /* 12C416 move.w $12(a6),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)~r->d[2]);      /* 12C41A not.w d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0xFFu)); /* 12C41C andi.w #$ff */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u));    /* 12C420 addq.w #1 */

    for (;;) {                                            /* 12C422 */
        uint16_t c = rd8(m, r->a[1]);                     /* move.b (a1)+,d4 */

        r->a[1] += 1u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | c;
        if (c == 0u)
            break;                                        /* 12C424 beq $12c48a */
        r->d[4] = set_word(r->d[4], (uint16_t)(int16_t)(int8_t)c); /* 12C428 ext.w d4 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 0x20u));  /* 12C42A subi.w #$20 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] << 4));     /* 12C42E lsl.w #4 */
        r->a[2] = r->a[0] + (uint32_t)(int32_t)(int16_t)(r->d[4]); /* 12C430 lea (a0,d4.w) */
        r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 4u)); /* 12C434 move.w $4(a2),d4 */
        r->d[4] = mulsw(r->d[4], r->d[2]);                /* 12C438 muls.w d2,d4 */
        r->d[4] = asr32(r->d[4], 8);                      /* 12C43A asr.l #8,d4 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[0])); /* 12C43C add.w d0,d4 */
        r->d[6] = set_word(r->d[6], rd16(m, a6 + 0x16u)); /* 12C43E move.w $16(a6),d6 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] & 7u)); /* 12C442 andi.w #7 */
        r->a[3] = r->a[5] + 0x1CF0u;                      /* 12C446 lea $1cf0(a5),a3 */
        r->a[3] += (uint32_t)((int32_t)(int16_t)(r->d[6]) * 2); /* 12C44A lea (a3,d6.w*2) */
        if (rd16(m, r->a[3]) != 0u) {                     /* 12C44E tst.w (a3) */
            wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) - 1u)); /* 12C452 subq.w #1 */
            r->a[3] = r->a[5] + 0x1D00u;                  /* 12C454 lea $1d00(a5),a3 */
            r->a[3] += (uint32_t)((int32_t)(int16_t)(r->d[6]) * 4); /* 12C458 lea (a3,d6.w*4) */
            r->d[6] = r->a[3];                            /* 12C45C move.l a3,d6 */
            r->a[3] = rd32(m, r->a[3]);                   /* 12C45E movea.l (a3),a3 */
            r->a[3] -= 2u; wr16(m, r->a[3], 0u);          /* 12C460 clr.w -(a3) */
            r->a[3] -= 2u; wr16(m, r->a[3], 0u);          /* 12C462 clr.w -(a3) */
            r->a[3] -= 2u;                                /* 12C464 move.w $10(a6),-(a3) */
            wr16(m, r->a[3], rd16(m, a6 + 0x10u));
            r->a[3] -= 2u;                                /* 12C468 move.w d1,-(a3) */
            wr16(m, r->a[3], (uint16_t)r->d[1]);
            r->a[3] -= 2u;                                /* 12C46A move.w d4,-(a3) */
            wr16(m, r->a[3], (uint16_t)r->d[4]);
            r->a[3] -= 2u;                                /* 12C46C move.w $12(a6),-(a3) */
            wr16(m, r->a[3], rd16(m, a6 + 0x12u));
            r->a[3] -= 2u;                                /* 12C470 move.w $14(a6),-(a3) */
            wr16(m, r->a[3], rd16(m, a6 + 0x14u));
            r->a[3] -= 4u;                                /* 12C474 move.l (a2),-(a3) */
            wr32(m, r->a[3], rd32(m, r->a[2]));
            wr32(m, r->d[6], r->a[3]);                    /* 12C476 move.l a3,(d6.l) */
        }
        r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 8u)); /* 12C47A move.w $8(a2),d4 */
        r->d[4] = mulsw(r->d[4], r->d[2]);                /* 12C47E muls.w d2,d4 */
        r->d[4] = r->d[4] << 8;                           /* 12C480 asl.l #8,d4 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);      /* 12C482 swap d0 */
        r->d[0] += r->d[4];                               /* 12C484 add.l d4,d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);      /* 12C486 swap d0 */
    }
    r->a[7] += 4u;                                        /* 12C488 bra / 12C48A rts */
}

/* 0x12C48C: sum the glyph advances of the A1 string, scale by the inverse of
 * the width byte at 6+0x12, half it and subtract it from the x word at
 * 6+0x0C to centre the text; then fall into the drawer. */
static void h_12C48C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->a[2] = r->a[1];                                    /* 12C48C movea.l a1,a2 */
    r->d[0] = set_word(r->d[0], 0u);                      /* 12C48E clr.w d0 */
    for (;;) {
        uint16_t c = rd8(m, r->a[2]);                     /* 12C490 move.b (a2)+,d1 */

        r->a[2] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u)
            break;                                        /* 12C492 beq $12c4a4 */
        r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)c); /* 12C496 ext.w d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x20u));  /* 12C498 subi.w #$20 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 4));     /* 12C49C lsl.w #4 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]        /* 12C49E add.w $8(a0,d1.w),d0 */
                  + rd16(m, r->a[0]
                         + (uint32_t)(int32_t)(int16_t)(r->d[1]) + 8u)));
    }
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x12u));     /* 12C4A4 move.w $12(a6),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)~r->d[1]);      /* 12C4A8 not.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xFFu)); /* 12C4AA andi.w #$ff */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));    /* 12C4AE addq.w #1 */
    r->d[0] = mulsw(r->d[0], r->d[1]);                    /* 12C4B0 muls.w d1,d0 */
    r->d[0] = asr32(r->d[0], 8);                          /* 12C4B2 asr.l #8,d0 */
    r->d[0] = asr32(r->d[0], 1);                          /* 12C4B4 asr.l #1,d0 */
    wr16(m, a6 + 0x0Cu, (uint16_t)(rd16(m, a6 + 0x0Cu) - (uint16_t)r->d[0]));
                                                          /* 12C4B6 sub.w d0,$c(a6) */
    h_12C40A(m, r);                                       /* 12C4BA bra.w $12c40a */
}

/* 0x12C4BE: same width pass as 0x12C48C but without the extra halving. */
static void h_12C4BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->a[2] = r->a[1];                                    /* 12C4BE movea.l a1,a2 */
    r->d[0] = set_word(r->d[0], 0u);                      /* 12C4C0 clr.w d0 */
    for (;;) {
        uint16_t c = rd8(m, r->a[2]);                     /* 12C4C2 move.b (a2)+,d1 */

        r->a[2] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u)
            break;                                        /* 12C4C4 beq $12c4d6 */
        r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)c); /* 12C4C8 ext.w d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x20u));  /* 12C4CA subi.w #$20 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 4));     /* 12C4CE lsl.w #4 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]        /* 12C4D0 add.w $8(a0,d1.w),d0 */
                  + rd16(m, r->a[0]
                         + (uint32_t)(int32_t)(int16_t)(r->d[1]) + 8u)));
    }
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x12u));     /* 12C4D6 move.w $12(a6),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)~r->d[1]);      /* 12C4DA not.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xFFu)); /* 12C4DC andi.w #$ff */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));    /* 12C4E0 addq.w #1 */
    r->d[0] = mulsw(r->d[0], r->d[1]);                    /* 12C4E2 muls.w d1,d0 */
    r->d[0] = asr32(r->d[0], 8);                          /* 12C4E4 asr.l #8,d0 */
    wr16(m, a6 + 0x0Cu, (uint16_t)(rd16(m, a6 + 0x0Cu) - (uint16_t)r->d[0]));
                                                          /* 12C4E6 sub.w d0,$c(a6) */
    h_12C40A(m, r);                                       /* 12C4EA bra.w $12c40a */
}

/* 0x12C348: dispatch (word 6+0x18 & 0xF) through the 9 pairs at 0x12C38A,
 * which hold {drawer, glyph-table} pairs; a null entry emits nothing. */
static void h_12C348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                             /* 12C348 link.w a6,#0 */
    r->a[6] = r->a[7];
    a6 = r->a[6];
    push_movem(m, r, 0x0FFFu);                            /* 12C34C movem.l d0-d7/a0-a3 */

    if (rd32(m, a6 + 0x8u) != 0u) {                       /* 12C350 tst.l $8(a6) */
        r->a[1] = rd32(m, a6 + 0x8u);                     /* 12C358 movea.l $8(a6),a1 */
        r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x18u)); /* 12C35C move.w $18(a6),d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu)); /* 12C360 andi.w #$f */
        /* 12C364 tst.l $12c38a(pc,d0.w), one 8-byte pair per style */
        if (rd32(m, 0x12C366u + (uint32_t)((int32_t)(int16_t)(r->d[0]) * 8) + 0x24u)
                != 0u) {                                  /* 12C36C beq $12c382 */
            /* 12C370 movea.l $12c38a(pc,d0.w),a2 */
            r->a[2] = rd32(m, 0x12C372u
                           + (uint32_t)((int32_t)(int16_t)(r->d[0]) * 8) + 0x18u);
            /* 12C378 movea.l $12c38e(pc,d0.w),a0 */
            r->a[0] = rd32(m, 0x12C37Au
                           + (uint32_t)((int32_t)(int16_t)(r->d[0]) * 8) + 0x14u);
            push_long(m, r, 0x12C382u);                   /* 12C380 jsr (a2) */
            switch (r->a[2]) {
            case 0x12C40Au:                               /* 12C40A */
                h_12C40A(m, r);
                break;
            case 0x12C48Cu:                               /* 12C48C */
                h_12C48C(m, r);
                break;
            case 0x12C4BEu:                               /* 12C4BE */
                h_12C4BE(m, r);
                break;
            default:
                break;                                    /* no other entry exists */
            }
        }
    }
    /* 12C382 movem.l (a7)+,d0-d7/a0-a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[7] += 48u;
    r->a[7] = a6;                                         /* 12C386 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 12C388 rts */
}

int Ea_12D6EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t d1;

    push_long(m, r, r->a[6]);                             /* 12D6EE link.w a6,#0 */
    r->a[6] = r->a[7];
    a6 = r->a[6];
    push_movem(m, r, 0x1FFFu);                            /* 12D6F2 movem.l d0-d7/a0-a4 */

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x1Cu));     /* 12D6F6 move.w $1c(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));/* 12D6FA andi.w #$3,d0 */
    /* 12D6FE movea.l $12d770(pc,d0.w),a0: one long weight-table pointer */
    r->a[0] = rd32(m, 0x12D700u
                   + (uint32_t)((int32_t)(int16_t)(r->d[0]) * 4) + 0x70u);
    /* 12D702/12D704 nop */
    r->a[1] = r->a[5] + 0x1CC4u;                          /* 12D706 lea $1cc4(a5),a1 */
    r->d[0] = rd32(m, a6 + 0x8u);                         /* 12D70A move.l $8(a6),d0 */

    for (;;) {                                            /* 12D70E */
        uint8_t ch;

        d1 = rd32(m, r->a[0]);                            /* move.l (a0)+,d1 */
        r->a[0] += 4u;
        if (d1 == 0u)
            break;                                        /* 12D710 beq $12d73a */
        r->d[2] = 0u;                                     /* 12D714 clr.l d2 */
        if (r->d[0] >= d1) {                              /* 12D716 cmp.l d1,d0 */
            uint32_t num = r->d[0];                       /* 12D718 bcs $12d72a */

            /* 12D71C divu.l d1,d0: quotient in d0, remainder in d2 ... */
            r->d[0] = num / d1;
            r->d[2] = num % d1;
            /* 12D720 exg.l d0,d2: d0 = remainder (continue), d2 = digit */
            {
                uint32_t t = r->d[0];
                r->d[0] = r->d[2];
                r->d[2] = t;
            }
        }
        ch = (uint8_t)(r->d[2] & 0xFFu);                  /* 12D722 cmpi.b #$a,d2 */
        if (ch >= 0x0Au)                                  /* 12D726 bcc $12d732 */
            ch = (uint8_t)(ch + 0x37u);                   /* 12D732 addi.b #$37 */
        else
            ch = (uint8_t)(ch + 0x30u);                   /* 12D72A addi.b #$30 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | ch;
        wr8(m, r->a[1], ch);                              /* 12D736 move.b d2,(a1)+ */
        r->a[1] += 1u;                                    /* 12D738 bra $12d70e */
    }
    wr8(m, r->a[1], 0u);                                  /* 12D73A clr.b (a1) */
    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x10u));     /* 12D73C move.w $10(a6),d0 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)(r->d[0]);     /* 12D740 suba.w d0,a1 */

    /* 12D742..12D752: seven word arguments (0x1A down to 0x0C, 0x10 skipped) */
    push_word(m, r, rd16(m, a6 + 0x1Au));
    push_word(m, r, rd16(m, a6 + 0x18u));
    push_word(m, r, rd16(m, a6 + 0x16u));
    push_word(m, r, rd16(m, a6 + 0x14u));
    push_word(m, r, rd16(m, a6 + 0x12u));
    push_word(m, r, rd16(m, a6 + 0x0Eu));
    push_word(m, r, rd16(m, a6 + 0x0Cu));
    push_long(m, r, r->a[1]);                             /* 12D75E move.l a1,-(a7) */
    push_long(m, r, 0x12D764u);                           /* 12D760 bsr.w $12c348 */
    h_12C348(m, r);
    r->a[7] += 0x12u;                                     /* 12D764 lea $12(a7),a7 */

    /* 12D768 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 52u;
    r->a[7] = a6;                                         /* 12D76C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 12D76E rts */
    return 0;
}
