/* ROM 0x16217C: "can the actor at A4 step onto the floor strip?" It is entered
 * with the caller's Z flag (the branch at 0x16217C is the routine's own first
 * instruction) and picks between the two frame counters A4+0xC2/A4+0xC4,
 * keyed by the A4+0xAC mode word, then runs one of four probe variants:
 *
 *   0x161FF4  x + 0x14 probe (mode set, counter C4)
 *   0x161F4E  x + 0x18 probe (mode set, counter C4 clear)
 *   0x161F9A  x - 0x14 probe (mode clear, counter C2)
 *   0x161F44  x - 0x18 probe (mode clear, counter C2 clear)
 *
 * Each probe walks the solid map (0x0BD516 grid bit, then the 0x0BD642 row
 * walk) and reports -1 in D0 (0xFF to the caller) on a hit, recording the
 * landing cell's four words at A4+0xBE..0xC4; D0 = 0 means "no step".
 *
 *   16217C  beq 0x16218A          Z from the caller
 *   16217E  tst.w $c4(a4) ; beq 0x16220E (return 0xFF) ; bra 0x1621D8
 *   16218A  tst.w $c2(a4) ; beq 0x16220E (return 0xFF) ; bra 0x1621D8
 *   1621D8  tst.w $ac(a4) ...
 *   162206  bne 0x16220E ; moveq #0,d0 ; rts     (0x16220E: moveq #$ff,d0) */
#include "ea_auto.h"

/* 0x0BD516: one grid bit at (D0,D1) through A5+0x994. Returns 1 when the
 * tested bit is clear or the point is off the grid (the ROM's Z flag: the
 * caller branches on it after the movem restore), 0 when the bit is set. */
static int sub_bd516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */
            int32_t off = (int32_t)(int16_t)x;
            uint32_t bits;

            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y); /* 0x0BD534 */
            bits = (rd8(m, a0 + (uint32_t)(off >> 3)) >>
                    (7u - ((uint32_t)off & 7u))) & 1u;             /* 0x0BD538 */
            d0 = set_word((uint32_t)off, bits ? 0xFFFFu : 0u);     /* 0x0BD53C..3E */
            r->a[0] = a0;
            z = bits == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD642: walk the row table at A5+0x988 from the (D0,D1) cell down to the
 * first entry whose word is below D1. D0 = that word, A0 = the long that
 * follows it; a point off the grid returns D0 = 0x7FFF, A0 = 0x0BD5AE. */
static void sub_bd642(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2;
    uint16_t x, y;

    d2 = set_word(r->d[2], (uint16_t)r->d[2]);        /* 0x0BD642 move.w d2,-(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[2]);

    x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)); /* 0x0BD644 */
    x = (uint16_t)((int16_t)x >> 2);                  /* 0x0BD648 asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu))                   /* 0x0BD64A bcc 0x0BD67C */
        goto out;
    y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)); /* 0x0BD650/52 */
    y = (uint16_t)((int16_t)y >> 1);                  /* 0x0BD656 asr.w #1 */
    d2 = set_word(d2, y);
    if (y >= rd16(m, a5 + 0x099Eu))                   /* 0x0BD658 bcc 0x0BD67C */
        goto out;

    {
        uint32_t a0 = rd32(m, a5 + 0x0988u);          /* 0x0BD65E */
        uint16_t k = rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)x); /* 0x0BD662 */

        d0 = set_word(d0, (uint16_t)(0u - k));        /* 0x0BD666 neg.w */
        a0 += (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0 - 2u); /* 0x0BD668 */
        a0 -= 4u;                                     /* 0x0BD66C subq.w #4 */
        for (;;) {                                    /* 0x0BD66E */
            a0 += 4u;
            if ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0)) /* 0x0BD670 bgt */
                continue;
            break;
        }
        d0 = set_word(d0, rd16(m, a0));               /* 0x0BD674 move.w (a0)+,d0 */
        a0 += 2u;
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */
        r->a[0] = a0;
    }
    goto restore;

out:
    d0 = set_word(d0, 0x7FFFu);                       /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x0BD5AEu;                              /* 0x0BD680 movea.l #$bd5ae,a0 */

restore:
    r->d[2] = rd32(m, r->a[7]);                       /* 0x0BD678/0x0BD686 move.w (a7)+,d2 */
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    (void)d2;
}

/* 0x161F56..0x161F98: probe the cell column at D0.w, row $4a(a4) and, when
 * the walk lands on a step no more than 3 units below the row, latch the
 * landing cell into A4+0xBC..0xC4 and report a hit (D0 = -1). */
static void sub_161f56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x161F56 move.w $4a(a4),d1 */
    push_long(m, r, 0x161F60u);                       /* 0x161F5A jsr $bd642.l */
    sub_bd642(m, r, r->a[5]);
    d0 = r->d[0];
    if ((uint16_t)d0 == 0x7FFFu) {                    /* 0x161F60/0x161F64 beq */
        r->d[0] = set_word(d0, 0u);                   /* 0x161F76 moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)d0);        /* 0x161F68 move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x004Au))); /* 0x161F6A */
    if ((int16_t)(uint16_t)d0 >= 4) {                 /* 0x161F6E blt */
        r->d[0] = set_word(d0, 0u);                   /* 0x161F76 moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }

    /* 0x161F7A: record the landing cell */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x161F7A subq.w #1 */
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);              /* 0x161F7C */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0]));          /* 0x161F80 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 2u));     /* 0x161F84 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 4u));     /* 0x161F8A */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 6u));     /* 0x161F90 */
    r->d[0] = 0xFFFFFFFFu;                            /* 0x161F96 moveq #$ff,d0 */
    r->a[7] += 4u;                                    /* 0x161F98 rts */
}

/* 0x161F44: the x - 0x18 variant. */
static void sub_161f44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x161F44 move.w $46(a4),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0018u));   /* 0x161F48 subi.w #$18 */
    sub_161f56(m, r);                                 /* 0x161F4C bra 0x161F56 */
}

/* 0x161F4E: the x + 0x18 variant. */
static void sub_161f4e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x161F4E */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0018u)); /* 0x161F52 */
    sub_161f56(m, r);                                 /* fall through 0x161F56 */
}

/* 0x161F9A (delta -0x14) / 0x161FF4 (delta +0x14): the two probes that first
 * test the grid bit at row $4a(a4)-4, and on a clear bit walk the row and move
 * the actor's row counter $4a(a4) onto the landing cell. */
static void sub_161f9a_body(const f3mem_t *m, f3regs_t *r, uint16_t delta)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    int z;

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0046u) + delta)); /* 0x161F9A/9E */
    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x004Au) - 4u));    /* 0x161FA2/FA6 */
    r->d[0] = d0;
    r->d[2] = d2;
    /* 0x161FAA movem.l d0/d2,-(a7) */
    push_long(m, r, d2);
    push_long(m, r, d0);
    d1 = set_word(r->d[1], (uint16_t)d2);             /* 0x161FAE move.w d2,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, delta == 0xFFECu ? 0x161FB6u : 0x162010u); /* 0x161FB0/0x16200A */
    z = sub_bd516(m, r, a5, &r->d[0], &r->d[1]);
    d0 = rd32(m, r->a[7]);                            /* 0x161FB6 movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = d0;
    r->d[2] = d2;
    if (z == 0) {                                     /* 0x161FBA/0x162014 beq */
        r->d[0] = 0u;                                 /* 0x161FBE moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }

    /* 0x161FC2/0x16201C: walk the row */
    d1 = set_word(r->d[1], (uint16_t)d2);             /* 0x161FC2 move.w d2,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, delta == 0xFFECu ? 0x161FCAu : 0x162024u); /* 0x161FC4/0x16201E */
    sub_bd642(m, r, a5);
    d0 = r->d[0];
    if ((uint16_t)d0 == 0x7FFFu) {                    /* 0x161FCA beq 0x161FBE */
        r->d[0] = 0u;                                 /* 0x161FBE moveq #0,d0 */
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x161FD0 subq.w #1 */
    wr16(m, a4 + 0x004Au, (uint16_t)d0);              /* 0x161FD2 */
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);              /* 0x161FD6 */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0]));          /* 0x161FDA */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 2u));     /* 0x161FDE */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 4u));     /* 0x161FE4 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 6u));     /* 0x161FEA */
    r->d[0] = 0xFFFFFFFFu;                            /* 0x161FF0 moveq #$ff,d0 */
    r->a[7] += 4u;                                    /* 0x161FF2 rts */
}

/* 0x161F9A: x - 0x14. */
static void sub_161f9a(const f3mem_t *m, f3regs_t *r)
{
    sub_161f9a_body(m, r, 0xFFECu);
}

/* 0x161FF4: x + 0x14. */
static void sub_161ff4(const f3mem_t *m, f3regs_t *r)
{
    sub_161f9a_body(m, r, 0x0014u);
}

int Ea_16217C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a4 = r->a[4];

    if ((r->sr & 0x0004u) != 0u)                      /* 0x16217C beq.b $16218a */
        goto l218a;
    if (rd16(m, a4 + 0x00C4u) == 0u)                  /* 0x16217E/0x162182 */
        goto ret_ff;
    goto l21d8;                                       /* 0x162186 bra.w */

l218a:
    if (rd16(m, a4 + 0x00C2u) == 0u)                  /* 0x16218A/0x16218E */
        goto ret_ff;
    /* 0x162192 bra.w $1621d8 */

l21d8:
    if (rd16(m, a4 + 0x00ACu) == 0u)                  /* 0x1621D8 beq 0x1621f4 */
        goto l21f4;
    if (rd16(m, a4 + 0x00C4u) == 0u)                  /* 0x1621E0 beq 0x1621ee */
        goto l21ee;
    push_long(m, r, 0x1621ECu);                       /* 0x1621E8 bsr $161ff4 */
    sub_161ff4(m, r);
    goto l2206;

l21ee:
    push_long(m, r, 0x1621F2u);                       /* 0x1621EE bsr $161f4e */
    sub_161f4e(m, r);
    goto l2206;

l21f4:
    if (rd16(m, a4 + 0x00C2u) == 0u)                  /* 0x1621F4 beq 0x162202 */
        goto l2202;
    push_long(m, r, 0x162200u);                       /* 0x1621FC bsr $161f9a */
    sub_161f9a(m, r);
    goto l2206;

l2202:
    push_long(m, r, 0x162206u);                       /* 0x162202 bsr $161f44 */
    sub_161f44(m, r);

l2206:
    if (r->d[0] != 0u)                                /* 0x162206 bne 0x16220e */
        goto ret_ff;
    r->d[0] = 0u;                                     /* 0x16220A moveq #0,d0 */
    r->a[7] = e + 4u;
    return 0;

ret_ff:
    r->d[0] = 0xFFFFFFFFu;                            /* 0x16220E moveq #$ff,d0 */
    r->a[7] = e + 4u;
    return 0;
}
