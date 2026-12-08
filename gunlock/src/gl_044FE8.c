/* ROM 0x044FE8: sprite/step driver of the object at A4: when A4+0x6D is set it
 * advances the script at 0x0451EA through 0x0452F6 and, while the script is
 * still running, appends two 0x02D184 records (X +/- 0x1000, Y - 0x4800, rows
 * 0x32/0x33); when the script ends it switches to the 0x045072 state and plays
 * sounds 0x4F and 0x4E (tails into 0x045072). With A4+0x6D clear it only plays
 * 0x4F and clears A4+0x2C0.
 *
 *   044FE8  tst.b A4+0x6D ; beq 0x045038
 *   044FEE  A0 = 0x451EA ; 0x0452F6() ; D0 != 0 -> 0x04504A
 *   044FF8  A0 = 0xC1456, D3 = 0x32, D5 = A4+0x2C6 ; 0x02D184(X-0x1000)
 *   04501C  D5 += 0xA ; 0x02D184(X+0x1000) (tail jmp)
 *   045038  0x0B57D2(0x4F) ; A4+0x2C0 = 0 ; rts
 *   04504A  state 0x045072, A4+0x2CC = 0, A4+0x2C6 = 0 ; 0x0B57D2(0x4F)
 *           0x0B562A(0x4E) ; falls into 0x045072
 */
#include "gl_auto.h"

static int s0452F6(const f3mem_t *m, f3regs_t *r);
static int s0450BE(const f3mem_t *m, f3regs_t *r);
static int s0450A2(const f3mem_t *m, f3regs_t *r);
static int s045072(const f3mem_t *m, f3regs_t *r);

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
    return -1;                                     /* 0x0B5644 not translated */
}

/* ---- 0x0452F6, 0x0450BE and 0x0450A2, the 0x045072 chain (same code as
 * gl_0452F6.c / gl_045072.c, kept here because only gl_auto.h routines may be
 * called across files and these are not there yet) ---------------------- */

/* ROM 0x0452F6: advance the table script at A0 (A4+0x2C2 index, A4+0x2C4
 * delay); D0 = 0 while running, D0.w = 0xFF past the count word. */
static int s0452F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t d0, d1, w;

    d0 = rd16(m, a4 + 0x2C2u);                     /* 0x0452F6 move.w $2c2(a4),d0 */
    w = (uint16_t)(rd16(m, a4 + 0x2C4u) - 1u);     /* 0x0452FA subq.w #$1,$2c4(a4) */
    wr16(m, a4 + 0x2C4u, w);
    if ((int16_t)w >= 0)                           /* 0x0452FE bpl.b $45322 */
        goto ret0;

    w = rd16(m, a0);                               /* 0x045300 cmp.w (a0)+,d0 */
    a0 += 2u;
    r->a[0] = a0;
    if ((int16_t)d0 >= (int16_t)w) {               /* 0x045302 blt.b $45308 */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x045304 moveq #$ff,d0 */
        r->a[7] += 4u;                             /* 0x045306 rts */
        return 0;
    }

    d1 = d0;                                       /* 0x045308 move.w d0,d1 */
    d0 = (uint16_t)(d0 + d0);                      /* 0x04530A add.w d0,d0 */
    d0 = (uint16_t)(d0 + d1);                      /* 0x04530C add.w d1,d0 */
    a0 += (uint32_t)((int16_t)d0 * 2);             /* 0x04530E lea (a0,d0.w*2),a0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    wr16(m, a4 + 0x2C4u, rd16(m, a0));             /* 0x045312 move.w (a0)+,$2c4(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x2CEu, rd16(m, a0));             /* 0x045316 move.w (a0)+,$2ce(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x2C6u, rd16(m, a0));             /* 0x04531A move.w (a0),$2c6(a4) */
    r->a[0] = a0;
    wr16(m, a4 + 0x2C2u,
         (uint16_t)(rd16(m, a4 + 0x2C2u) + 1u));    /* 0x04531E addq.w #$1,$2c2(a4) */
ret0:
    r->d[0] = 0u;                                  /* 0x045322 moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x045324 rts */
    return 0;
}

/* ROM 0x0450BE..0x0451E4: four dbra rows of 0x02DB04 sprites from the scripts
 * 0xC14A8/0xC14BE, then (if A4+0x6D) the two 0x025930 hit boxes, tail jmp. */
static int s0450BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t cnt;

    r->a[0] = 0x000C14A8u;                         /* 0x0450BE lea.l $c14a8.l,a0 */
    r->d[3] = 0x00000032u;                         /* 0x0450C4 moveq #$32,d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x2CEu); /* 0x0450C6 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x2C6u); /* 0x0450CA */
    cnt = rd16(m, a4 + 0x2CCu);                    /* 0x0450CE/0x0450D0 moveq #0,d6 */

    for (;;) {                                     /* 0x0450D4 X-0x1300 row */
        r->d[0] = rd32(m, a4 + 0x08u) - 0x1300u;   /* 0x0450D4/0x0450D8 */
        r->d[1] = (uint32_t)(uint16_t)cnt;         /* 0x0450DE move.l d6,d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(-(int16_t)(uint16_t)cnt)); /* 0x0450E0 neg.w */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                /* 0x0450E2 swap */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                /* 0x0450E4 asr.l */
        r->d[1] = r->d[1] - 0x4800u + rd32(m, a4 + 0x0Cu);          /* 0x0450E6/0x0450EC */
        push_long(m, r, 0x0450F6u);                /* 0x0450F0 jsr $2db04.l */
        Gl_02DB04(m, r);
        if (--cnt == 0xFFFFu)                      /* 0x0450F6 dbra d6,$450d4 */
            break;
    }

    cnt = rd16(m, a4 + 0x2CCu);                    /* 0x0450FA move.w $2cc(a4),d6 */
    for (;;) {                                     /* 0x0450FE X+0x1400 row */
        r->d[0] = rd32(m, a4 + 0x08u) + 0x1400u;   /* 0x0450FE/0x045102 */
        r->d[1] = (uint32_t)(uint16_t)cnt;         /* 0x045108 move.l d6,d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(-(int16_t)(uint16_t)cnt)); /* 0x04510A neg.w */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                /* 0x04510C swap */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                /* 0x04510E asr.l */
        r->d[1] = r->d[1] - 0x4800u + rd32(m, a4 + 0x0Cu);          /* 0x045110/0x045116 */
        push_long(m, r, 0x045120u);                /* 0x04511A jsr $2db04.l */
        Gl_02DB04(m, r);
        if (--cnt == 0xFFFFu)                      /* 0x045120 dbra d6,$450fe */
            break;
    }

    r->a[0] = 0x000C14BEu;                         /* 0x045124 lea.l $c14be.l,a0 */
    cnt = rd16(m, a4 + 0x2CCu);                    /* 0x04512A move.w $2cc(a4),d6 */
    for (;;) {                                     /* 0x04512E X-0x900 row */
        r->d[0] = rd32(m, a4 + 0x08u) - 0x0900u;   /* 0x04512E/0x045132 */
        r->d[1] = (uint32_t)(uint16_t)cnt;         /* 0x045138 move.l d6,d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(-(int16_t)(uint16_t)cnt)); /* 0x04513A neg.w */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                /* 0x04513C swap */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                /* 0x04513E asr.l */
        r->d[1] = r->d[1] - 0x4800u + rd32(m, a4 + 0x0Cu);          /* 0x045140/0x045146 */
        push_long(m, r, 0x045150u);                /* 0x04514A jsr $2db04.l */
        Gl_02DB04(m, r);
        if (--cnt == 0xFFFFu)                      /* 0x045150 dbra d6,$4512e */
            break;
    }

    cnt = rd16(m, a4 + 0x2CCu);                    /* 0x045154 move.w $2cc(a4),d6 */
    for (;;) {                                     /* 0x045158 X+0xa00 row */
        r->d[0] = rd32(m, a4 + 0x08u) + 0x0A00u;   /* 0x045158/0x04515C */
        r->d[1] = (uint32_t)(uint16_t)cnt;         /* 0x045162 move.l d6,d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(-(int16_t)(uint16_t)cnt)); /* 0x045164 neg.w */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                /* 0x045166 swap */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                /* 0x045168 asr.l */
        r->d[1] = r->d[1] - 0x4800u + rd32(m, a4 + 0x0Cu);          /* 0x04516A/0x045170 */
        push_long(m, r, 0x04517Au);                /* 0x045174 jsr $2db04.l */
        Gl_02DB04(m, r);
        if (--cnt == 0xFFFFu)                      /* 0x04517A dbra d6,$45158 */
            break;
    }
    r->d[6] = (r->d[6] & 0xFFFF0000u) | cnt;       /* D6 ends at 0xFFFF */

    if (rd8(m, a4 + 0x6Du) == 0u) {                /* 0x04517E tst.b $6d(a4) */
        r->a[7] += 4u;                             /* 0x045184 rts */
        return 0;
    }

    /* 0x045186: left hit box (D2 = X-0x1B00, D3 = X-0x600) */
    r->d[2] = rd32(m, a4 + 0x08u);                 /* 0x045186 move.l $8(a4),d2 */
    r->d[3] = r->d[2];                             /* 0x04518A move.l d2,d3 */
    r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;       /* 0x04518C/0x045190 */
    r->d[5] = r->d[4];                             /* 0x045196 move.l d4,d5 */
    r->d[2] -= 0x1B00u;                            /* 0x045198 subi.l #$1b00,d2 */
    r->d[3] -= 0x0600u;                            /* 0x04519E subi.l #$600,d3 */
    r->d[0] = 0x00000000u;                         /* 0x0451A4 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x0451A6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(uint16_t)rd16(m, a4 + 0x2CCu))); /* 0x0451AA neg.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x0451AC swap */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);   /* 0x0451AE asr.l #$4,d0 */
    r->d[4] += r->d[0];                            /* 0x0451B0 add.l d0,d4 */
    push_long(m, r, 0x0451B8u);                    /* 0x0451B2 jsr $25930.l */
    Gl_025930(m, r);

    /* 0x0451B8: right hit box (D2 = X+0x700, D3 = X+0x1C00) */
    r->d[2] = rd32(m, a4 + 0x08u);                 /* 0x0451B8 move.l $8(a4),d2 */
    r->d[3] = r->d[2];                             /* 0x0451BC move.l d2,d3 */
    r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;       /* 0x0451BE/0x0451C2 */
    r->d[5] = r->d[4];                             /* 0x0451C8 move.l d4,d5 */
    r->d[2] += 0x0700u;                            /* 0x0451CA addi.l #$700,d2 */
    r->d[3] += 0x1C00u;                            /* 0x0451D0 addi.l #$1c00,d3 */
    r->d[0] = 0x00000000u;                         /* 0x0451D6 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x0451D8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(uint16_t)rd16(m, a4 + 0x2CCu))); /* 0x0451DC neg.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x0451DE swap */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);   /* 0x0451E0 asr.l #$4,d0 */
    r->d[4] += r->d[0];                            /* 0x0451E2 add.l d0,d4 */
    Gl_025930(m, r);                               /* 0x0451E4 jmp $25930.l (tail) */
    return 0;                                      /* its rts pops our caller */
}

/* ROM 0x0450A2: script step + rows (see the notes above). */
static int s0450A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = 0x000452ACu;                         /* 0x0450A2 lea.l $452ac(pc),a0 */
    push_long(m, r, 0x0450AAu);                    /* 0x0450A6 jsr $452f6(pc) */
    s0452F6(m, r);

    if (r->d[0] != 0u) {                           /* 0x0450AA beq.b $450be */
        push_word(m, r, 0x004Eu);                  /* 0x0450AC move.w #$4e,-(a7) */
        push_long(m, r, 0x0450B6u);                /* 0x0450B0 jsr $b57d2.l */
        Gl_0B57D2(m, r);
        r->a[7] += 2u;                             /* 0x0450B6 addq.l #$2,a7 */
        wr16(m, a4 + 0x2C0u, 0u);                  /* 0x0450B8 clr.w $2c0(a4) */
        r->a[7] += 4u;                             /* 0x0450BC rts */
        return 0;
    }
    return s0450BE(m, r);                          /* falls through 0x0450BE */
}
static int s045072(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x2CCu) + 2u);     /* 0x045072 addq.w #$2,$2cc(a4) */
    wr16(m, a4 + 0x2CCu, w);
    if (w <= 0x0013u)                              /* 0x045076/0x04507C bls.b $450be */
        return s0450BE(m, r);

    wr32(m, a4 + 0x2C8u, 0x0004508Cu);             /* 0x04507E move.l #$4508c,$2c8(a4) */
    wr16(m, a4 + 0x2CCu, 0x0013u);                 /* 0x045086 move.w #$13,$2cc(a4) */

    /* 0x04508C: next state 0x0450A2 with the script reset */
    if (rd8(m, a4 + 0x6Du) != 0u)                  /* 0x04508C tst.b $6d(a4) */
        return s0450BE(m, r);                      /* 0x045090 bne.b $450be */
    wr32(m, a4 + 0x2C8u, 0x000450A2u);             /* 0x045092 move.l #$450a2,$2c8(a4) */
    wr16(m, a4 + 0x2C2u, 0u);                      /* 0x04509A clr.w $2c2(a4) */
    wr16(m, a4 + 0x2C4u, 0u);                      /* 0x04509E clr.w $2c4(a4) */
    return s0450A2(m, r);                          /* 0x0450A2 */
}

int Gl_044FE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x6Du) == 0u)                  /* 0x044FE8 tst.b $6d(a4) */
        goto l45038;

    r->a[0] = 0x000451EAu;                         /* 0x044FEE lea.l $451ea(pc),a0 */
    push_long(m, r, 0x044FF6u);                    /* 0x044FF2 jsr $452f6(pc) */
    s0452F6(m, r);
    if (r->d[0] != 0u)                             /* 0x044FF6 bne.b $4504a */
        goto l4504A;

    r->a[0] = 0x000C1456u;                         /* 0x044FF8 lea.l $c1456.l,a0 */
    r->d[3] = 0x00000032u;                         /* 0x044FFE moveq #$32,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x2C6u); /* 0x045000 */
    r->d[0] = rd32(m, a4 + 0x08u) - 0x1000u;       /* 0x045004/0x04500A */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x4800u;       /* 0x045010 */
    push_long(m, r, 0x04501Cu);                    /* 0x045016 jsr $2d184.l */
    Gl_02D184(m, r);

    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[5] + 0x000Au); /* 0x04501C addi.w #$a,d5 */
    r->d[0] = rd32(m, a4 + 0x08u) + 0x1000u;       /* 0x045020/0x045026 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x4800u;       /* 0x04502C */
    Gl_02D184(m, r);                               /* 0x045032 jmp $2d184.l (tail) */
    return 0;                                      /* its rts pops our caller */

l45038:
    push_word(m, r, 0x004Fu);                      /* 0x045038 move.w #$4f,-(a7) */
    push_long(m, r, 0x045042u);                    /* 0x04503C jsr $b57d2.l */
    Gl_0B57D2(m, r);
    r->a[7] += 2u;                                 /* 0x045042 addq.l #$2,a7 */
    wr16(m, a4 + 0x2C0u, 0u);                      /* 0x045044 clr.w $2c0(a4) */
    r->a[7] += 4u;                                 /* 0x045048 rts */
    return 0;

l4504A:
    wr32(m, a4 + 0x2C8u, 0x00045072u);             /* 0x04504A move.l #$45072,$2c8(a4) */
    wr16(m, a4 + 0x2CCu, 0u);                      /* 0x045052 clr.w $2cc(a4) */
    wr16(m, a4 + 0x2C6u, 0u);                      /* 0x045056 clr.w $2c6(a4) */
    push_word(m, r, 0x004Fu);                      /* 0x04505A move.w #$4f,-(a7) */
    push_long(m, r, 0x045064u);                    /* 0x04505E jsr $b57d2.l */
    Gl_0B57D2(m, r);
    r->a[7] += 2u;                                 /* 0x045064 addq.l #$2,a7 */
    push_word(m, r, 0x004Eu);                      /* 0x045066 move.w #$4e,-(a7) */
    push_long(m, r, 0x045070u);                    /* 0x04506A jsr $b562a.l */
    if (s0B562A(m, r) < 0)
        return -1;                                 /* 0x0B5644 not translated */
    r->a[7] += 2u;                                 /* 0x045070 addq.l #$2,a7 */
    return s045072(m, r);                          /* falls into 0x045072 */
}
