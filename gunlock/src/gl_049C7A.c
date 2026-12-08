/* ROM 0x049C7A: one step of a spinning/exploding sub-object at A4: decay the
 * velocity A4+0x18/+0x1C, integrate the position, walk the small script at
 * A4+0x74 (word pairs delay/value feeding A4+0x72/A4+0x70), plot it through
 * 0x02D784, then once the first timer A4+0x6C runs out switch to the rising
 * "grow" phase (0x044 values up to 0xF00, two 0x025930 hit boxes, sprite
 * 0xC4F24 via 0x02D884) and finally clear the slot at 0x049E3E.
 *
 *   049C7A  state 0x49C9C, A4+0x3A/0x70/0x72 = 0, script 0x49E42, timer 0x12
 *   049C9C  A5-0x5CE4 (pool off) -> 0x049E3E
 *   049CA4  A4+0x6C -= 1 ; < 0 -> 0x049D10
 *   049CAA  velocity -= velocity>>3 ; position += velocity ; 0x0258D8
 *   049CD6  script step ; 0x02D784 (tail) with A0 = 0xC0612, D3 = 0x0C, D5 = A4+0x70
 *   049D10  state 0x49D2A, A4+0x44 = 0x1000 ; 0x0B562A(0x59) ; A4+0x44 -= 0x380
 *   049D32  state 0x49D4A, A4+0x44 = 0, timer = A5-0x5CF0+0x28
 *   049D50  state 0x49D5C, A4+0x34 = 0 ; A4+0x34 += 3 (clamp 0xA0)
 *   049D76  A4+0x44 += A4+0x34 ; > 0xF00 -> 0x049E3E
 *   049D88  A4+0x18/+0x1C -= >>5 (Y biased by -A5-0x294C/2 when A4+0x43)
 *   049DBE  A4+0x44 > 0xA00 -> 0x049E1A ; else two 0x025930 boxes
 *   049E1A  not.b A4+0x3A ; zero -> rts ; else 0x02D884 (tail), A0 = 0xC4F24
 */
#include "gl_auto.h"

/* ROM 0x0B562A: pool/credit gate around the sound dispatch 0x0B5644 (not
 * translated: reaching it returns -1). */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u)     /* 0x0B562A tst.b -$5d1c(a5) */
        goto tail;
    if (rd8(m, a5 - 0x5D50u) == 0u)                /* 0x0B5630 tst.b -$5d50(a5) */
        goto rts;
    if (rd8(m, a5 - 0x5CF7u) != 0u)                /* 0x0B5636 tst.b -$5cf7(a5) */
        goto tail;
rts:
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
tail:
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {    /* 0x0B563E FUN_000b563e */
        r->a[7] += 4u;                             /* 0x0B5642 bmi.b $b563c */
        return 0;
    }
    return -1;                                     /* falls into 0x0B5644 (sound), not translated */
}

int Gl_049C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t w;

    wr32(m, a4 + 0x04u, 0x00049C9Cu);              /* 0x049C7A move.l #$49c9c,$4(a4) */
    wr16(m, a4 + 0x3Au, 0u);                       /* 0x049C82 clr.w $3a(a4) */
    wr16(m, a4 + 0x70u, 0u);                       /* 0x049C86 clr.w $70(a4) */
    wr16(m, a4 + 0x72u, 0u);                       /* 0x049C8A clr.w $72(a4) */
    wr32(m, a4 + 0x74u, 0x00049E42u);              /* 0x049C8E move.l #$49e42,$74(a4) */
    wr16(m, a4 + 0x6Cu, 0x0012u);                  /* 0x049C96 move.w #$12,$6c(a4) */

    if (rd8(m, a5 - 0x5CE4u) != 0u)                /* 0x049C9C tst.b -$5ce4(a5) */
        goto l49E3E;                               /* 0x049CA0 bne.w $49e3e */

    w = (uint16_t)(rd16(m, a4 + 0x6Cu) - 1u);      /* 0x049CA4 subq.w #$1,$6c(a4) */
    wr16(m, a4 + 0x6Cu, w);
    if ((int16_t)w < 0)                            /* 0x049CA8 bmi.b $49d10 */
        goto l49D10;

    /* 0x049CAA: decay and integrate */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 3); /* 0x049CAA/0x049CB0 */
    r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 3); /* 0x049CB2 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x049CB4 sub.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[1]); /* 0x049CB8 sub.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x049CBC movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x049CC2 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x049CC6 add.l d1,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x049CCA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x049CD6u);                    /* 0x049CD0 jsr $258d8.l */
    Gl_0258D8(m, r);

    w = (uint16_t)(rd16(m, a4 + 0x72u) - 1u);      /* 0x049CD6 subq.w #$1,$72(a4) */
    wr16(m, a4 + 0x72u, w);
    if ((int16_t)w < 0) {                          /* 0x049CDA bpl.b $49cf8 */
        a0 = rd32(m, a4 + 0x74u);                  /* 0x049CDC movea.l $74(a4),a0 */
        for (;;) {
            w = rd16(m, a0);                       /* 0x049CE0 move.w (a0)+,$72(a4) */
            a0 += 2u;
            wr16(m, a4 + 0x72u, w);
            if ((int16_t)w >= 0)                   /* 0x049CE4 bpl.b $49cf0 */
                break;
            a0 = 0x00049E42u;                      /* 0x049CE6 lea.l $49e42(pc),a0 */
            wr32(m, a4 + 0x74u, a0);               /* 0x049CEA move.l a0,$74(a4) */
        }
        w = rd16(m, a0);                           /* 0x049CF0 move.w (a0)+,$70(a4) */
        a0 += 2u;
        wr16(m, a4 + 0x70u, w);
        wr32(m, a4 + 0x74u, a0);                   /* 0x049CF4 move.l a0,$74(a4) */
    }

    r->a[0] = 0x000C0612u;                         /* 0x049CF8 lea.l $c0612.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x049CFE movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = 0x0000000Cu;                         /* 0x049D04 moveq #$c,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x049D06 */
    Gl_02D784(m, r);                               /* 0x049D0A jmp $2d784.l (tail) */
    return 0;                                      /* its rts pops our caller */

l49D10:
    wr32(m, a4 + 0x04u, 0x00049D2Au);              /* 0x049D10 move.l #$49d2a,$4(a4) */
    wr16(m, a4 + 0x44u, 0x1000u);                  /* 0x049D18 move.w #$1000,$44(a4) */
    push_word(m, r, 0x0059u);                      /* 0x049D1E move.w #$59,-(a7) */
    push_long(m, r, 0x049D28u);                    /* 0x049D22 jsr $b562a.l */
    if (s0B562A(m, r) < 0)
        return -1;                                 /* 0x0B5644 not translated */
    r->a[7] += 2u;                                 /* 0x049D28 addq.l #$2,a7 */

    w = (uint16_t)(rd16(m, a4 + 0x44u) - 0x0380u); /* 0x049D2A subi.w #$380,$44(a4) */
    wr16(m, a4 + 0x44u, w);
    if ((int16_t)w < 0) {                          /* 0x049D30 bpl.b $49d88 */
        wr32(m, a4 + 0x04u, 0x00049D4Au);          /* 0x049D32 move.l #$49d4a,$4(a4) */
        wr16(m, a4 + 0x44u, 0u);                   /* 0x049D3A clr.w $44(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)(rd16(m, a5 - 0x5CF0u) + 0x28u); /* 0x049D3E/0x049D42 */
        wr16(m, a4 + 0x6Cu, (uint16_t)r->d[0]);    /* 0x049D46 move.w d0,$6c(a4) */

        w = (uint16_t)(rd16(m, a4 + 0x6Cu) - 1u);  /* 0x049D4A subq.w #$1,$6c(a4) */
        wr16(m, a4 + 0x6Cu, w);
        if ((int16_t)w < 0) {                      /* 0x049D4E bpl.b $49d88 */
            wr32(m, a4 + 0x04u, 0x00049D5Cu);      /* 0x049D50 move.l #$49d5c,$4(a4) */
            wr16(m, a4 + 0x34u, 0u);               /* 0x049D58 clr.w $34(a4) */
        }
        /* 0x049D5C: rise A4+0x34 by 3 up to 0xA0 */
        w = (uint16_t)(rd16(m, a4 + 0x34u) + 3u);  /* 0x049D5C addq.w #$3,$34(a4) */
        wr16(m, a4 + 0x34u, w);
        if (w > 0x00A0u) {                         /* 0x049D60 cmpi.w #$a0 ; bls */
            wr32(m, a4 + 0x04u, 0x00049D76u);      /* 0x049D68 move.l #$49d76,$4(a4) */
            wr16(m, a4 + 0x34u, 0x00A0u);          /* 0x049D70 move.w #$a0,$34(a4) */
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x34u); /* 0x049D76 */
        wr16(m, a4 + 0x44u,
             (uint16_t)(rd16(m, a4 + 0x44u) + (uint16_t)r->d[0])); /* 0x049D7A */
        if (rd16(m, a4 + 0x44u) > 0x0F00u)         /* 0x049D7E bhi.w $49e3e */
            goto l49E3E;
    }

    /* 0x049D88 (bpl targets fall through here) */
    if (rd8(m, a5 - 0x5CE4u) != 0u)                /* 0x049D88 tst.b -$5ce4(a5) */
        goto l49E3E;

    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x049D90 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    if (rd8(m, a4 + 0x43u) != 0u) {                /* 0x049D96 tst.b $43(a4) */
        r->d[2] = (uint32_t)((int32_t)rd32(m, a5 - 0x294Cu) >> 1); /* 0x049D9C/0x049DA0 */
        r->d[1] -= r->d[2];                        /* 0x049DA2 sub.l d2,d1 */
    }
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);   /* 0x049DA4 asr.l #$5,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);   /* 0x049DA6 asr.l #$5,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x049DA8 sub.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[1]); /* 0x049DAC sub.l d1,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x049DB0 movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x049DB6 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x049DBA add.l d1,$c(a4) */

    r->d[0] = 0u;                                  /* 0x049DBE moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x44u); /* 0x049DC0 */
    if ((uint16_t)r->d[0] > 0x0A00u)               /* 0x049DC4 bhi.b $49e1a */
        goto l49E1A;

    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x049DCA neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1000u)); /* 0x049DCC */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[0] >> 1)); /* 0x049DD0/0x049DD2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x049DD4 */
    r->d[7] = r->d[0];                             /* 0x049DD6 move.l d0,d7 */
    r->d[2] = rd32(m, a4 + 0x08u);                 /* 0x049DD8 movem */
    r->d[3] = r->d[2];                             /* 0x049DDC */
    r->d[4] = rd32(m, a4 + 0x0Cu);                 /* 0x049DDE */
    r->d[5] = r->d[4];                             /* 0x049DE2 */
    r->d[2] -= r->d[0];                            /* 0x049DE4 sub.l d0,d2 */
    r->d[3] += r->d[0];                            /* 0x049DE6 add.l d0,d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[0] >> 2)); /* 0x049DE8/0x049DEA */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1])); /* 0x049DEC */
    r->d[4] -= r->d[0];                            /* 0x049DEE sub.l d0,d4 */
    r->d[5] += r->d[0];                            /* 0x049DF0 add.l d0,d5 */
    push_long(m, r, 0x049DF8u);                    /* 0x049DF2 jsr $25930.l */
    Gl_025930(m, r);

    r->d[0] = r->d[7];                             /* 0x049DF8 move.l d7,d0 */
    r->d[2] = rd32(m, a4 + 0x08u);                 /* 0x049DFA movem */
    r->d[3] = r->d[2];                             /* 0x049DFE */
    r->d[4] = rd32(m, a4 + 0x0Cu);                 /* 0x049E00 */
    r->d[5] = r->d[4];                             /* 0x049E04 */
    r->d[4] -= r->d[0];                            /* 0x049E06 sub.l d0,d4 */
    r->d[5] += r->d[0];                            /* 0x049E08 add.l d0,d5 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[0] >> 2)); /* 0x049E0A/0x049E0C */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[1])); /* 0x049E0E */
    r->d[2] -= r->d[0];                            /* 0x049E10 sub.l d0,d2 */
    r->d[3] += r->d[0];                            /* 0x049E12 add.l d0,d3 */
    push_long(m, r, 0x049E1Au);                    /* 0x049E14 jsr $25930.l */
    Gl_025930(m, r);

l49E1A:
    w = (uint16_t)~rd8(m, a4 + 0x3Au);             /* 0x049E1A not.b $3a(a4) */
    wr8(m, a4 + 0x3Au, (uint8_t)w);
    if ((uint8_t)w == 0u) {                        /* 0x049E1E beq.b $49e3c */
        r->a[7] += 4u;                             /* 0x049E3C rts */
        return 0;
    }
    r->a[0] = 0x000C4F24u;                         /* 0x049E20 lea.l $c4f24.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x049E26 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = 0x0000001Cu;                         /* 0x049E2C moveq #$1c,d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, a4 + 0x44u) >> 4); /* 0x049E2E/0x049E32 lsr.w #$4 */
    r->d[5] = 0x00000001u;                         /* 0x049E34 moveq #$1,d5 */
    Gl_02D884(m, r);                               /* 0x049E36 jmp $2d884.l (tail) */
    return 0;                                      /* its rts pops our caller */

l49E3E:
    wr16(m, a4, 0u);                               /* 0x049E3E clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x049E40 rts */
    return 0;
}
