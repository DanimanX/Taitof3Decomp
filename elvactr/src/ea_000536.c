/* ROM 0x000536: the debug text emitter. It ORs 0xC8 into the byte argument,
 * pushes that as a cue onto the 0x00077C ring, then formats the three words of
 * the record the second argument points at (A0, A0+2, A0+4) as 2-, 2- and
 * 1-decimal-digit hex byte pairs through 0x000722/0x0007A6, queues a NUL, a
 * second NUL, and finally the sign-extended word at A6+0xE as a two-digit
 * byte. Stack frame: 8(A6) = lead byte, 0xA(A6) = record long, 0xE(A6) = word.
 *
 *   000536  link a6,#0 ; 0x00077C(8(A6)|0xC8)
 *   00054A  0x000722(word (A0), 1) ; 0x000722(word (A0+2), 1)
 *   000570  0x000722(word (A0+4), 1)
 *   000584  0x00077C(0) ; 0x00077C(0) ; 0x000722(ext.l word 0xE(A6), 2)
 *   0005AA  0x00077C(0xFF) ; unlk ; rts */
#include "ea_auto.h"

/* .b write to a data register: only the low byte changes. */
static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | (uint32_t)v;
}

/* divu.w div,Dn: 32-bit dividend, 16-bit divisor, quotient in the low word and
 * remainder in the high word; Dn is unchanged on overflow. */
static uint32_t divu_w(uint32_t d, uint16_t div)
{
    uint32_t q;

    if (div == 0u)
        return d;
    q = d / (uint32_t)div;
    if (q > 0xFFFFu)
        return d;
    return ((d % (uint32_t)div) << 16) | q;
}

/* swap Dn: exchange the two word halves. */
static uint32_t swap_words(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

/* 0x00077C: append the byte pushed at 4(SP) to the 128-byte cue ring at
 * A5-0x8000 (0x400000) indexed by A5-0x7F80. The ring is full when the next
 * index would equal the read index at A5-0x7F7E; D0 = 1 when queued, 0 when
 * dropped, and A0 is left at A5-0x8000. */
static void sub_77c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t idx;

    r->a[0] = a5 - 0x8000u;                              /* 0x00077C lea -$8000(a5),a0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F80u));            /* 0x000780 */
    idx = (uint16_t)d0;
    wr8(m, (a5 - 0x8000u) + (uint32_t)(int32_t)(int16_t)idx,
        rd8(m, r->a[7] + 4u));                           /* 0x000784 move.b $4(a7),(a0,d0.w) */
    d0 = set_word(d0, (uint16_t)(idx + 1u));             /* 0x00078A addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                         /* 0x00078C cmpi.w #$80 */
        d0 = 0u;                                         /* 0x000792 moveq #0,d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) {         /* 0x000794 cmp.w */
        d0 = 0u;                                         /* 0x00079A moveq #0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, (uint16_t)d0);             /* 0x00079E */
        d0 = 1u;                                         /* 0x0007A2 moveq #1,d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x0007A4 rts */
}

/* 0x0007A6: decimal formatter. Frame: 8(A6) = value long, 0xC(A6) = buffer,
 * 0x10(A6) = fill byte (must be '0'), 0x12(A6) = field width. Writes a
 * NUL-terminated right-aligned decimal rendering of the value, padding with the
 * fill byte; at most 8 digits. */
static void sub_7a6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint32_t a6;

    r->a[7] -= 4u;                                       /* 0x0007A6 link a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[7] -= 28u;                                      /* 0x0007AA movem.l d1-d5/d7/a0 */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, d3);
    wr32(m, r->a[7] + 12u, d4);
    wr32(m, r->a[7] + 16u, d5);
    wr32(m, r->a[7] + 20u, d7);
    wr32(m, r->a[7] + 24u, a0);

    d7 = rd32(m, a6 + 0x08u);                            /* 0x0007AE */
    a0 = rd32(m, a6 + 0x0Cu);                            /* 0x0007B2 */
    d1 = set_word(d1, rd16(m, a6 + 0x10u));              /* 0x0007B6 */
    d2 = set_word(d2, rd16(m, a6 + 0x12u));              /* 0x0007BA */
    d7 = divu_w(d7, 0x2710u);                            /* 0x0007BE divu.w #$2710,d7 */
    d5 = 0u;                                             /* 0x0007C2 clr.l d5 */
    d5 = set_word(d5, (uint16_t)d7);                     /* 0x0007C4 move.w d7,d5 */
    d7 = set_word(d7, 0u);                               /* 0x0007C6 clr.w d7 */
    d7 = swap_words(d7);                                 /* 0x0007C8 swap d7 */
    d3 = set_word(d3, 0x0008u);                          /* 0x0007CA moveq #$8,d3 */
    d4 = 0x000003E8u;                                    /* 0x0007CC move.l #$3e8,d4 */

scan:
    /* 0x0007D2: divide the running value by the place value */
    d5 = divu_w(d5, (uint16_t)d4);
    if ((uint16_t)d5 == 0u && (int16_t)(uint16_t)d3 > 1) {   /* 0x0007D4/0x0007DA */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));    /* 0x0007E0 */
        if ((uint16_t)d3 == 4u) {                            /* 0x0007E2 bne 0x0007F2 */
            d4 = 0x000003E8u;                                /* 0x0007E8 */
            d5 = d7;                                         /* 0x0007EE move.l d7,d5 */
        } else {
            d4 = divu_w(d4, 0x000Au) & 0xFFFFu;              /* 0x0007F2/0x0007F6 */
            d5 = set_word(d5, 0u);                           /* 0x0007FC clr.w d5 */
            d5 = swap_words(d5);                             /* 0x0007FE swap d5 */
        }
        goto scan;                                           /* 0x000800 bra 0x0007D2 */
    }

    /* 0x000802: pad out to the field width */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3));
pad:
    if ((int16_t)(uint16_t)d2 <= 0)                      /* 0x000804 cmpi.w #$0,d2 ; ble */
        goto emit;
    wr8(m, a0, (uint8_t)d1);                             /* 0x00080A move.b d1,(a0)+ */
    a0 += 1u;
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));    /* 0x00080C */
    goto pad;

emit:
    /* 0x000810: one digit, then the next place value */
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x30u));
    wr8(m, a0, (uint8_t)d5);                             /* 0x000814 move.b d5,(a0)+ */
    a0 += 1u;
    if ((int16_t)(uint16_t)d3 <= 1)                      /* 0x000816 cmpi.w #$1,d3 ; ble */
        goto finish;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));    /* 0x00081C */
    if ((uint16_t)d3 == 4u) {                            /* 0x00081E bne 0x00082E */
        d4 = 0x000003E8u;                                /* 0x000824 */
        d5 = d7;                                         /* 0x00082A move.l d7,d5 */
    } else {
        d4 = divu_w(d4, 0x000Au) & 0xFFFFu;              /* 0x00082E/0x000832 */
        d5 = set_word(d5, 0u);                           /* 0x000838 clr.w d5 */
        d5 = swap_words(d5);                             /* 0x00083A swap d5 */
    }
    d5 = divu_w(d5, (uint16_t)d4);                       /* 0x00083C divu.w d4,d5 */
    goto emit;                                           /* 0x00083E bra 0x000810 */

finish:
    wr8(m, a0, 0u);                                      /* 0x000840 move.b #0,(a0)+ */
    a0 += 1u;

    d1 = rd32(m, r->a[7] + 0u);                          /* 0x000844 movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d4 = rd32(m, r->a[7] + 12u);
    d5 = rd32(m, r->a[7] + 16u);
    d7 = rd32(m, r->a[7] + 20u);
    a0 = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[6] = rd32(m, r->a[7]);                          /* 0x000848 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                       /* 0x00084A rts pops the PC */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[7] = d7;
    r->a[0] = a0;
}

/* 0x000722: format 8(A6) as 2 * word 0xC(A6) decimal digits into A5-0x7F7C,
 * then re-read the digits in pairs, pack each pair as ((hi-'0')<<4)|(lo-'0')
 * and queue every packed byte through 0x00077C. */
static void sub_722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0, a6;
    uint16_t cnt;

    r->a[7] -= 4u;                                       /* 0x000722 link a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[7] -= 4u;                                       /* 0x000726 movem.l d2 */
    wr32(m, r->a[7], d2);

    d0 = set_word(d0, (uint16_t)(rd16(m, a6 + 0x0Cu) << 1)); /* 0x00072A/0x00072E */
    push_word(m, r, (uint16_t)d0);                       /* 0x000730 */
    push_word(m, r, 0x0030u);                            /* 0x000732 */
    push_long(m, r, a5 - 0x7F7Cu);                       /* 0x000736 pea -$7f7c(a5) */
    push_long(m, r, rd32(m, a6 + 0x08u));                /* 0x00073A */
    push_long(m, r, 0x000742u);                          /* 0x00073E bsr 0x0007A6 */
    sub_7a6(m, r);
    r->a[7] += 0x000Cu;                                  /* 0x000742 lea $c(a7),a7 */

    a0 = a5 - 0x7F7Cu;                                   /* 0x000746 */
    cnt = (uint16_t)(rd16(m, a6 + 0x0Cu) - 1u);          /* 0x00074A/0x00074E */
    for (;;) {
        d0 = set_byte(d0, (uint8_t)(rd8(m, a0) - 0x30u));    /* 0x000750 move.b (a0)+,d0 */
        a0 += 1u;                                            /* 0x000752 subi.b #$30 */
        d0 = set_byte(d0, (uint8_t)((uint8_t)d0 << 4));      /* 0x000756 asl.b #$4 */
        d1 = set_byte(d1, (uint8_t)(rd8(m, a0) - 0x30u));    /* 0x000758/0x00075A */
        a0 += 1u;
        d0 = set_byte(d0, (uint8_t)((uint8_t)d0 | (uint8_t)d1)); /* 0x00075E or.b d1,d0 */

        r->a[7] -= 4u;                                       /* 0x000760 movem.l a0 */
        wr32(m, r->a[7], a0);
        r->a[7] -= 2u;                                       /* 0x000764 move.b d0,-(a7) */
        wr8(m, r->a[7], (uint8_t)d0);
        push_long(m, r, 0x00076Au);                          /* 0x000766 bsr 0x00077C */
        sub_77c(m, r);
        r->a[7] += 2u;                                       /* 0x00076A addq.l #$2,a7 */
        a0 = rd32(m, r->a[7]);                               /* 0x00076C movem.l (a7)+,a0 */
        r->a[7] += 4u;
        cnt = (uint16_t)(cnt - 1u);                          /* 0x000770 dbra d2 */
        if (cnt == 0xFFFFu)
            break;
    }

    d2 = rd32(m, r->a[7]);                               /* 0x000774 movem.l (a7)+,d2 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);                          /* 0x000778 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                       /* 0x00077A rts pops the PC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
}

int Ea_000536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0, a6;

    r->a[7] -= 4u;                                       /* 0x000536 link a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];

    /* 0x00053A..0x000548: lead byte | 0xC8 */
    d0 = set_byte(d0, (uint8_t)(rd8(m, a6 + 0x08u) | 0xC8u));
    r->a[7] -= 2u;                                       /* 0x000542 move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)d0);
    push_long(m, r, 0x000548u);                          /* 0x000544 bsr 0x00077C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x000548 addq.l #$2,a7 */
    d0 = r->d[0];                                        /* 0x00054E D0.w only */

    /* 0x00054A..0x00055A: first word of the record, one decimal byte */
    a0 = rd32(m, a6 + 0x0Au);
    d0 = set_word(d0, rd16(m, a0));
    push_word(m, r, 1u);                                 /* 0x000550 */
    push_long(m, r, d0);                                 /* 0x000554 move.l d0,-(a7) */
    push_long(m, r, 0x00055Au);                          /* 0x000556 bsr 0x000722 */
    sub_722(m, r);
    r->a[7] += 6u;                                       /* 0x00055A addq.l #$6,a7 */

    /* 0x00055C..0x00056E: second word */
    a0 = rd32(m, a6 + 0x0Au);
    d0 = set_word(d0, rd16(m, a0 + 2u));
    push_word(m, r, 1u);                                 /* 0x000564 */
    push_long(m, r, d0);                                 /* 0x000568 */
    push_long(m, r, 0x00056Eu);                          /* 0x00056A bsr 0x000722 */
    sub_722(m, r);
    r->a[7] += 6u;                                       /* 0x00056E */

    /* 0x000570..0x000582: third word */
    a0 = rd32(m, a6 + 0x0Au);
    d0 = set_word(d0, rd16(m, a0 + 4u));
    push_word(m, r, 1u);                                 /* 0x000578 */
    push_long(m, r, d0);                                 /* 0x00057C */
    push_long(m, r, 0x000582u);                          /* 0x00057E bsr 0x000722 */
    sub_722(m, r);
    r->a[7] += 6u;                                       /* 0x000582 */

    /* 0x000584..0x000596: two NUL cues */
    d0 = set_byte(d0, 0u);                               /* 0x000584 clr.b d0 */
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x00058Cu);                          /* 0x000588 bsr 0x00077C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x00058C */
    d0 = r->d[0];

    d0 = set_byte(d0, 0u);                               /* 0x00058E clr.b d0 */
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x000596u);                          /* 0x000592 bsr 0x00077C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x000596 */
    d0 = r->d[0];

    /* 0x000598..0x0005A8: the signed word argument, two decimal bytes */
    d0 = set_word(d0, rd16(m, a6 + 0x0Eu));
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;       /* 0x00059C ext.l d0 */
    push_word(m, r, 2u);                                 /* 0x00059E */
    push_long(m, r, d0);                                 /* 0x0005A2 */
    push_long(m, r, 0x0005A8u);                          /* 0x0005A4 bsr 0x000722 */
    sub_722(m, r);
    r->a[7] += 6u;                                       /* 0x0005A8 */

    /* 0x0005AA: the mute cue */
    r->a[7] -= 2u;                                       /* 0x0005AA move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0005B2u);                          /* 0x0005AE bsr 0x00077C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x0005B2 */

    r->a[6] = rd32(m, r->a[7]);                          /* 0x0005B4 unlk a6 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                                   /* 0x0005B6 rts pops the PC */
    return 0;
}
