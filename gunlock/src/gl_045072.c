/* ROM 0x045072: start the "swing up" phase of the object at A4: add 2 to the
 * sprite count A4+0x2CC and, once it passes 0x13, save the next state
 * 0x04508C (with the count clamped to 0x13) and fall into it. 0x04508C sets
 * the state to 0x0450A2 and resets the step script, then falls into 0x0450A2,
 * which draws the four sprite rows and runs the hit boxes. All three entries
 * share the 0x450BE body, written here as a static helper.
 *
 *   045072  A4+0x2CC += 2 ; if A4+0x2CC <= 0x13 -> 0x0450BE
 *   04507E  A4+0x2C8 = 0x04508C ; A4+0x2CC = 0x13
 *   04508C  tst.b A4+0x6D ; bne -> 0x0450BE
 *   045092  A4+0x2C8 = 0x0450A2 ; A4+0x2C2 = 0 ; A4+0x2C4 = 0
 *   0450A2  script step 0x0452F6 / command 0x4E, else the 0x0450BE body
 */
#include "gl_auto.h"

static int s0450BE(const f3mem_t *m, f3regs_t *r);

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

int Gl_045072(const f3mem_t *m, f3regs_t *r)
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
