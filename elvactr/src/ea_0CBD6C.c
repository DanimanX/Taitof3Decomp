/* ROM 0x0CBD6C: leave the "clear the front-line gfx band" state handler: look
 * the cell at A5+0x1C86 up in the 0x7BC0 table, queue sound command 0x2B with
 * that cell's byte, set A5+0x1C36/A5+0x1C78, fill 0xE8 words of 0xBBBB into
 * gfx RAM (0xC92A8), bump A5+0x1C46 and re-arm the step at 0x0CBDB4.
 *
 *   0CBD6C  push.w (A5+0x1C86) ; jsr 0x380C ; addq.w #2,a7
 *   0CBD78  D7 = sign-extended byte 1(A0)
 *   0CBD7E  push.w 0, D7.w, 0x2B, (A5+0x1C86) ; jsr 0x32CA ; addq.l #8,a7
 *   0CBD94  st.b A5+0x1C36 ; move.w #3,A5+0x1C78
 *   0CBD9E  D0.w = 0xBBBB ; bsr 0xC92A8
 *   0CBDAA  A5+0x1C46 += 1 ; A5+0x1C42 = 0x0CBDB4 ; rts */
#include "ea_auto.h"

/* ROM 0x000032CA: queue sound command 0x789 from a cell descriptor. Stack
 * args from the return slot S: +4 word id, +6 byte, +8 byte, +10 byte. */
static void ea_s32CA(const f3mem_t *m, f3regs_t *r);

/* ROM 0x00003706: filter the byte at A5-0x7F2A against A5-0x7E1C/-0x7E1A and
 * store it at A5-0x7E18. Only D0 changes. */
static void ea_s3706(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0000380C: A0 = 0x7BC0[arg-1] + 1, or 0 when arg-1 is out of range. */
static void ea_s380C(const f3mem_t *m, f3regs_t *r);

/* ROM 0x000C92A8: fill 0xE8 words of D0 into the gfx band at 0x626230
 * (0x626200 when A5-0x7EC2 is set); A0 ends past the fill, D1 = 0xFFFF. */
static void ea_sC92A8(const f3mem_t *m, f3regs_t *r);

static void ea_s32CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = s - 20u;
    wr32(m, s - 4u, a2);
    wr32(m, s - 8u, a1);
    wr32(m, s - 12u, a0);
    wr32(m, s - 16u, d1);
    wr32(m, s - 20u, d0);

    /* a7 = s-20, so the ROM's $18/$1d/$1f/$1b(a7) are s+4/s+9/s+11/s+7. */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, s + 4u);    /* 0x0032CE */
    a0 = rd32(m, a5 - 0x7EB4u);                   /* 0x0032D2 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0032D6 */
    a0 += 1u;                                     /* 0x0032DA adda.w #1 */
    d0 = rd8(m, a0) & 0x7Fu;                      /* 0x0032DE..0x0032E2 */
    a1 = a5 - 0x7EACu;                            /* 0x0032E6 */
    if (rd8(m, a1 + (int16_t)(uint16_t)d0) != 0) { /* 0x0032EA tst.b ; beq 0x3368 */
        a1 = 0xC00000u;                           /* 0x0032F0 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0032F6 */
        if ((rd8(m, s + 9u) & 0x80u) != 0)        /* 0x0032FC tst.b ; bpl */
            wr8(m, s + 9u, rd8(m, a0 + 1u));      /* 0x003302 */
        if ((rd8(m, s + 11u) & 0x80u) != 0)       /* 0x003308 */
            wr8(m, s + 11u, rd8(m, a0 + 1u));     /* 0x00330E */
        wr16(m, a5 - 0x7E1Cu, 0u);                /* 0x003314 */
        wr16(m, a5 - 0x7E1Au, 0u);                /* 0x003318 */
        wr8(m, a5 - 0x7E19u, rd8(m, s + 9u));     /* 0x00331C */
        push_long(m, r, 0x003326u);               /* 0x003322 bsr.w $3706 */
        ea_s3706(m, r);
        wr8(m, s + 9u, rd8(m, a5 - 0x7E18u));     /* 0x003326 */
        wr16(m, a5 - 0x7E1Cu, 0u);                /* 0x00332C */
        wr16(m, a5 - 0x7E1Au, 0u);                /* 0x003330 */
        wr8(m, a5 - 0x7E19u, rd8(m, s + 11u));    /* 0x003334 */
        push_long(m, r, 0x00333Au);               /* 0x00333A bsr.w $3706 */
        ea_s3706(m, r);
        wr8(m, s + 11u, rd8(m, a5 - 0x7E18u));    /* 0x00333E */

        a2 = a5 - 0x7E2Cu;                        /* 0x003344 */
        wr16(m, a2, 0x0789u); a2 += 2u;           /* 0x003348 */
        wr8(m, a2, rd8(m, a0)); a2 += 1u;         /* 0x00334C */
        wr8(m, a2, rd8(m, s + 9u)); a2 += 1u;     /* 0x00334E */
        wr8(m, a2, rd8(m, s + 11u)); a2 += 1u;    /* 0x003352 */
        wr8(m, a2, rd8(m, s + 7u)); a2 += 1u;     /* 0x003356 */
        wr8(m, a2, 0u); a2 += 1u;                 /* 0x00335A */
        push_long(m, r, 0x003362u);               /* 0x00335E bsr.w $2E8C */
        r->a[1] = a1;                             /* 0x002E8C takes A1/D1 from the file */
        r->d[1] = d1;
        Ea_002E8C(m, r);
        d1 = (d1 & 0xFFFF0000u) |                 /* 0x003362 add.w d1,d1 */
             (uint16_t)(2u * (uint16_t)r->d[1]);
        wr16(m, a1 + 0x480u, (uint16_t)d1);       /* 0x003364 */
    }

    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, s - 20u);
    r->d[1] = rd32(m, s - 16u);
    r->a[0] = rd32(m, s - 12u);
    r->a[1] = rd32(m, s - 8u);
    r->a[2] = rd32(m, s - 4u);
    r->a[7] = s + 4u;                             /* 0x00336C rts */
}

static void ea_s3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    r->a[7] = sp - 4u;                            /* 0x003706 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0 = rd16(m, a5 - 0x7F2Au);                   /* 0x00370A/0x00370C */
    if (rd16(m, a5 - 0x7E1Cu) != 0) {             /* 0x003710 tst.w */
        d0 = (uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if ((int16_t)d0 < 0) {                    /* 0x00371A bge 0x373C */
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8); /* 0x00371C..0x003720 */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));         /* 0x003722 */
        } else {
            d0 = rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if ((int16_t)d0 <= 0) {                   /* 0x00372C ble 0x373C */
            d0 = rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        } else {
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8); /* 0x00372E/0x003732 */
            d0 = (uint16_t)(-(int16_t)d0);        /* 0x003734 neg.w */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));         /* 0x003736 */
        }
    }
    d0 = (uint16_t)((d0 & 0xFF00u) | (d0 & 0x007Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);                /* 0x003744 */

    r->d[0] = rd32(m, r->a[7]);                   /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                            /* 0x00374C rts */
}

static void ea_s380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t s = r->a[7];
    uint16_t d0;

    r->a[7] = s - 4u;                             /* 0x00380C move.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0 = (uint16_t)(rd16(m, s + 4u) - 1u);        /* 0x003814/0x003818 $8(a7) */
    if ((uint16_t)d0 >= rd16(m, 0x00008334u)) {   /* 0x00381A cmp.w $8334.l ; bcc */
        r->a[0] = 0u;                             /* 0x00382A movea.l #0,a0 */
    } else {
        r->a[0] = rd32(m, 0x00007BC0u +               /* 0x003822 */
                       (uint32_t)((int32_t)(int16_t)d0 * 4)) + 1u; /* 0x003826 */
    }

    r->d[0] = rd32(m, r->a[7]);                   /* 0x003830 move.l (a7)+,d0 */
    r->a[7] = s + 4u;                             /* 0x003832 rts */
}

static void ea_sC92A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x626230u;
    uint16_t d1 = 0x00E7u;
    unsigned i;

    if (rd16(m, a5 - 0x7EC2u) != 0)               /* 0x0C92B2 tst.w ; beq */
        a0 = 0x626200u;                           /* 0x0C92B8 */

    for (i = 0; i <= 0x00E7u; ++i) {              /* 0x0C92BE move.w d0,(a0)+ */
        wr16(m, a0, (uint16_t)r->d[0]);
        a0 += 2u;
    }
    r->a[0] = a0;                                 /* 0x0C92BE (a0)+ */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(d1 - 0xE8u); /* 0x0C92C0 dbra */
}

int Ea_0CBD6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t sp = r->a[7];
    uint16_t v = rd16(m, a5 + 0x1C86u);           /* 0x0CBD6C */

    push_word(m, r, v);                           /* 0x0CBD6C */
    push_long(m, r, 0x0CBD76u);                   /* 0x0CBD70 jsr $380c */
    ea_s380C(m, r);
    r->a[7] = r->a[7] + 2u;                       /* 0x0CBD76 addq.w #2,a7 */

    d7 = (d7 & 0xFFFFFF00u) | rd8(m, r->a[0] + 1u);          /* 0x0CBD78 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d7 & 0xFFu); /* 0x0CBD7C ext.w */
    r->d[7] = d7;

    push_word(m, r, 0u);                          /* 0x0CBD7E */
    push_word(m, r, (uint16_t)d7);                /* 0x0CBD82 */
    push_word(m, r, 0x002Bu);                     /* 0x0CBD84 */
    push_word(m, r, v);                           /* 0x0CBD88 */
    push_long(m, r, 0x0CBD92u);                   /* 0x0CBD8C jsr $32ca */
    ea_s32CA(m, r);
    r->a[7] = r->a[7] + 8u;                       /* 0x0CBD92 addq.l #8,a7 */

    wr8(m, a5 + 0x1C36u, 0xFFu);                  /* 0x0CBD94 st.b */
    wr16(m, a5 + 0x1C78u, 3u);                    /* 0x0CBD98 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xBBBBu;  /* 0x0CBD9E move.w #$bbbb,d0 */
    push_long(m, r, 0x0CBDA6u);                   /* 0x0CBDA2 bsr.w $c92a8 */
    ea_sC92A8(m, r);

    wr16(m, a5 + 0x1C46u,
         (uint16_t)(rd16(m, a5 + 0x1C46u) + 1u)); /* 0x0CBDA6 addq.w #1 */
    wr32(m, a5 + 0x1C42u, 0x000CBDB4u);           /* 0x0CBDAA move.l #$cbdb4 */

    r->a[7] = sp + 4u;                            /* 0x0CBDB2 rts */
    return 0;
}
