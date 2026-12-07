/* ROM 0x16427E: arm a stage object: remember the string/data pointer in
 * A4+0x20, clear A4+0x44, build the box words from 0x1503F8 (into the A5
 * scratch block at A5-0xAE4..), flag the two "active" bits at A5-0xAD8, hit
 * the 0x60-entry object box test (0x0A66FE) and the on-screen test 0x14F348,
 * then tail-jump into the object step table 0x003AAC. */
#include "ea_auto.h"

static void s_0A6870(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0,
                     uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d5,
                     uint32_t a5);
static void s_14FA3C(const f3mem_t *m, f3regs_t *r);
static void s_14F41E(const f3mem_t *m, f3regs_t *r);
static void s_0039F0(const f3mem_t *m, f3regs_t *r);
static void s_0A6954(const f3mem_t *m, f3regs_t *r);

/* ROM 0x1503F8: build the box/position scratch words in the A5 block from
 * A4+0x70/0x72/0x74 (origin), +0x76/0x78 (size) and +0x46/0x4A/0x52/0x54,
 * then clear the flag byte A5-0xAD8 (bit 2 set when A4+0xCC is non-zero). */
static void s_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x00ACu) != 0u)                    /* 0x1503F8 tst.w ; bne */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0072u));  /* 0x150404 */
    else
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0070u));  /* 0x1503FE */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);                /* 0x150408 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0076u))); /* 0x15040C */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);                /* 0x150410 */

    d0 = set_word(d0, rd16(m, a4 + 0x0074u));           /* 0x150414 */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);                /* 0x150418 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0078u))); /* 0x15041C */
    r->d[0] = d0;
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);                /* 0x150420 */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150424 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150428 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u))); /* 0x15042C */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);                /* 0x150434 */
    wr16(m, a5 - 0x0AE4u,                               /* 0x150438 add.w d0,-$ae4(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE4u) + (uint16_t)d0));
    wr16(m, a5 - 0x0AE2u,                               /* 0x15043C */
         (uint16_t)(rd16(m, a5 - 0x0AE2u) + (uint16_t)d0));
    wr16(m, a5 - 0x0AE0u,                               /* 0x150440 add.w d1,-$ae0(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE0u) + (uint16_t)d1));
    wr16(m, a5 - 0x0ADEu,                               /* 0x150444 */
         (uint16_t)(rd16(m, a5 - 0x0ADEu) + (uint16_t)d1));

    wr16(m, a5 - 0x0AD8u, 0u);                          /* 0x150448 move.w #0 */
    if (rd16(m, a4 + 0x00CCu) != 0u)                    /* 0x15044E tst.w ; beq */
        wr8(m, a5 - 0x0AD8u,
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u));   /* 0x150456 bset.b #2 */
    r->a[7] += 4u;                                      /* 0x15045C rts */
}

/* ROM 0x0A6870: test one 0x18-byte record at A0 against the two box pairs
 * (D0.w,D1.w upper-left / D2.w,D3.w lower-right vs A0+0..+6 and +8..+0xE);
 * on a hit set the record flag byte A0+0x10 from D5 (plus bit 3 while the
 * A5-0xAD8 bit 2 is set). */
static void s_0A6870(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0,
                     uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d5,
                     uint32_t a5)
{
    /* 0x0A6870: inside the first box pair? */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x02u) ||
        (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x06u) ||
        (int16_t)(uint16_t)d2 < (int16_t)rd16(m, a0 + 0x00u) ||
        (int16_t)(uint16_t)d3 < (int16_t)rd16(m, a0 + 0x04u))
        goto second;

    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));  /* 0x0A6886 bset.b #2 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x01u)); /* 0x0A688C bclr.b #0 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A6892 bclr.b #1 */
    wr8(m, a0 + 0x10u, (uint8_t)d5);                             /* 0x0A6898 move.b d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)                    /* 0x0A689C btst.b #2 */
        wr8(m, a0 + 0x10u,
            (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));              /* 0x0A68A4 bset.b #3 */
    r->a[7] += 4u;                                               /* 0x0A68AA rts */
    return;

second:
    /* 0x0A68AC: inside the second box pair? */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x0Au) ||
        (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x0Eu) ||
        (int16_t)(uint16_t)d2 < (int16_t)rd16(m, a0 + 0x08u) ||
        (int16_t)(uint16_t)d3 < (int16_t)rd16(m, a0 + 0x0Cu)) {
        r->a[7] += 4u;                                           /* 0x0A68E8 rts */
        return;
    }

    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));  /* 0x0A68C4 bset.b #2 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x01u));  /* 0x0A68CA bset.b #0 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A68D0 bclr.b #1 */
    wr8(m, a0 + 0x10u, (uint8_t)d5);                             /* 0x0A68D6 move.b d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)                    /* 0x0A68DA btst.b #2 */
        wr8(m, a0 + 0x10u,
            (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));              /* 0x0A68E2 bset.b #3 */
    r->a[7] += 4u;                                               /* 0x0A68E8 rts */
}

/* ROM 0x0A6854: run 0x0A6870 over the 0x60 records of A5-0x1568 (stride
 * 0x18) whose byte +0x13 is non-zero, using the D0-D3/D5 box arguments. */
static void s_0A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                         /* 0x0A6854 lea -$1568(a5),a0 */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3],
             d5 = r->d[5];
    uint16_t d7 = 0x005Fu;                              /* 0x0A6858 moveq #$5f,d7 */

    r->d[7] = 0x0000005Fu;
    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u) {                 /* 0x0A685A tst.b ; beq */
            push_long(m, r, 0x0A6866u);                 /* 0x0A6862 bsr.w $a6870 */
            s_0A6870(m, r, a0, d0, d1, d2, d3, d5, a5);
        }
        a0 += 0x18u;                                    /* 0x0A6866 lea $18(a0),a0 */
        d7 = (uint16_t)(d7 - 1u);                       /* 0x0A686A dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = set_word(r->d[7], d7);
    r->a[0] = a0;                                       /* the cursor register */
    r->a[7] += 4u;                                      /* 0x0A686E rts */
}

/* ROM 0x0A66FE: collect the A5-0xAE4 block words into D0-D4, build the record
 * flag value D5 from the A5-0xAD8 bits 0/1, run 0x0A6854, then (while bit 0
 * is set) 0x0A6ACE; D2-D5/D7 are saved and restored, D0/D1 are not. */
static void s_0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d5;

    push_movem(m, r, 0x00BCu);                          /* 0x0A66FE movem.l d2-d5/d7 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x0AE4u)); /* 0x0A6702 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x0AE0u)); /* 0x0A6706 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x0AE2u)); /* 0x0A670A */
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x0ADEu)); /* 0x0A670E */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x0ADCu)); /* 0x0A6712 */
    d5 = set_word(r->d[5], 0u);                         /* 0x0A6716 clr.w d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)           /* 0x0A6718 btst.b #0 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x0010u)); /* 0x0A6720 ori.w */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)           /* 0x0A6724 btst.b #1 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x0040u)); /* 0x0A672C ori.w */
    r->d[5] = d5;

    push_long(m, r, 0x0A6734u);                         /* 0x0A6730 bsr.w $a6854 */
    s_0A6854(m, r);

    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u) {         /* 0x0A6734 btst.b #0 */
        push_long(m, r, 0x0A6740u);                     /* 0x0A673C bsr.w $a6ace */
        Ea_0A6ACE(m, r);
    }

    r->d[2] = rd32(m, r->a[7] + 0x00u);                 /* 0x0A6740 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 0x04u);
    r->d[4] = rd32(m, r->a[7] + 0x08u);
    r->d[5] = rd32(m, r->a[7] + 0x0Cu);
    r->d[7] = rd32(m, r->a[7] + 0x10u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0A6744 rts */
}

/* ROM 0x15073C: release the pointer held at A4+0xD6 (clear its first long). */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t ptr = rd32(m, a4 + 0x00D6u);

    if (ptr != 0u)                                      /* 0x150740 tst.l ; beq */
        wr32(m, ptr, 0u);                               /* 0x150748..0x15074C clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x150752 rts */
}

/* ROM 0x0A6954: return the child object A4+0x04 to the free list at
 * A5-0xAE8 and clear its live byte +0x13 and the link. */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;
    if (d0 == 0u) {                                     /* 0x0A6954 move.l ; beq */
        r->a[7] += 4u;                                  /* 0x0A6974 rts */
        return;
    }
    r->a[1] = d0;                                       /* 0x0A695A movea.l d0,a1 */
    r->a[0] = rd32(m, a5 - 0x0AE8u) - 4u;               /* 0x0A695C..0x0A6960 */
    wr32(m, r->a[0], r->a[1]);
    wr32(m, a5 - 0x0AE8u, r->a[0]);                     /* 0x0A6962 */
    wr8(m, r->a[1] + 0x13u, 0u);                        /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                            /* 0x0A696C move.l #0,$4(a4) */
    r->a[7] += 4u;                                      /* 0x0A6974 rts */
}

/* ROM 0x0039F0: unlink the object at A4 from the two doubly-linked lists
 * (A4+0x34 forward / A4+0x38 backward, heads at A5-0x60E2 / A5-0x60E6), push
 * it back onto the free list at A5-0x60EE, free its child (0x0A6954) and
 * decrement the live count A5-0x60F0. D1 is saved and restored. */
static void s_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0;

    push_movem(m, r, 0x0002u);                          /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                           /* 0x0039F4 move.l $34(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                     /* 0x0039F8 bne $3a0a */
        r->a[0] = d0;                                   /* 0x003A0A movea.l d0,a0 */
        wr32(m, r->a[0] + 0x38u, rd32(m, a4 + 0x38u));  /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                       /* 0x0039FA */
        r->d[0] = d0;
        wr32(m, a5 - 0x60E6u, d0);                      /* 0x0039FE move.l d0,-$60e6(a5) */
        if (d0 == 0u)                                   /* 0x003A02 bne $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);                  /* 0x003A04 clr.l */
    }
    d0 = rd32(m, a4 + 0x38u);                           /* 0x003A12 */
    r->d[0] = d0;
    if (d0 != 0u) {                                     /* 0x003A16 beq $3a22 */
        r->a[0] = d0;                                   /* 0x003A18 movea.l d0,a0 */
        wr32(m, r->a[0] + 0x34u, rd32(m, a4 + 0x34u));  /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u));     /* 0x003A22 */
    }

    a0 = rd32(m, a5 - 0x60EEu) - 4u;                    /* 0x003A28..0x003A2C */
    r->a[0] = a0;
    wr32(m, a0, a4);                                    /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a5 - 0x60EEu, a0);                          /* 0x003A2E */
    if (rd32(m, a4 + 0x04u) != 0u) {                    /* 0x003A32 tst.l ; beq */
        push_long(m, r, 0x003A40u);                     /* 0x003A3A jsr $a6954.l */
        s_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                               /* 0x003A40 subq.w #1 */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));

    r->d[1] = rd32(m, r->a[7] + 0x00u);                 /* 0x003A44 movem.l (a7)+ */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x003A48 rts */
}

/* ROM 0x14F41E: run the 0x14FA3C walk on the object passed at 8(A6), then
 * clear its first long (0x3B96) and unlink/free it (0x0039F0); A4 restored. */
static void s_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved_a4 = r->a[4];

    r->a[4] = rd32(m, r->a[7] + 4u);                    /* 0x14F424 movea.l $8(a6),a4 */
    push_long(m, r, 0x14F42Eu);                         /* 0x14F428 jsr $14fa3c(pc) */
    s_14FA3C(m, r);
    push_long(m, r, 0x14F434u);                         /* 0x14F42E jsr $3b96.l */
    Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                         /* 0x14F434 jsr $39f0.l */
    s_0039F0(m, r);
    r->a[4] = saved_a4;                                 /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;                                      /* 0x14F43E rts */
}

/* ROM 0x14FA3C: release the A4+0xD6 buffer (0x15073C) and then unlink every
 * child reached from A4+0x38 whose +0x3C points back at A4, whose first long
 * is set and whose {14:1} bit at +0x5E is set, via 0x14F41E. */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {                    /* 0x14FA3C tst.l ; beq */
        push_long(m, r, 0x14FA48u);                     /* 0x14FA44 jsr $15073c(pc) */
        s_15073C(m, r);
    }

    a0 = rd32(m, a4 + 0x38u);                           /* 0x14FA4A movea.l $38(a4),a0 */
    for (;;) {
        if (a0 == 0u)                                   /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x3Cu) != a4)                  /* 0x14FA54 cmpa.l ; bne */
            break;
        if (rd32(m, a0 + 0x00u) == 0u)                  /* 0x14FA5C tst.l (a0) ; beq */
            break;
        if ((rd8(m, a0 + 0x5Fu) & 0x02u) == 0u)         /* 0x14FA62 bftst {14:1} ; beq */
            break;

        push_movem(m, r, 0x0301u);                      /* 0x14FA6C movem.l d0/a0-a1 */
        push_long(m, r, a0);                            /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);                     /* 0x14FA72 jsr $14f41e(pc) */
        s_14F41E(m, r);
        r->a[7] += 4u;                                  /* 0x14FA76 lea $4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0x00u);             /* 0x14FA7A movem.l (a7)+ */
        r->a[0] = rd32(m, r->a[7] + 0x04u);
        r->a[1] = rd32(m, r->a[7] + 0x08u);
        r->a[7] += 12u;

        a0 = rd32(m, r->a[0] + 0x38u);                  /* 0x14FA7E movea.l $38(a0),a0 */
        r->a[0] = a0;
    }
    r->a[0] = a0;                                       /* the cursor register */
    r->a[7] += 4u;                                      /* 0x14FA84 rts */
}

/* ROM 0x14F348: if A4+0x46 - A5+0x1BC4 is inside [-16, 336] (0x14F38A) and
 * A4+0x4A - A5+0x1BC6 inside [-16, 239] (0x14F38E), D0 = 0; otherwise release
 * the object's children (0x14FA3C), re-arm A4+0x0C = 0x3B96, A4+0x20 = A4+0x34,
 * A4+0x44 = 1 and D0 = -1. */
static void s_14F348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;
    int16_t lo, hi, v;

    d0 = set_word(r->d[0],                                   /* 0x14F348 */
                  (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)));
    r->d[0] = d0;
    v = (int16_t)(uint16_t)d0;                               /* 0x14F350 cmp2.w $14f38a(pc),d0 */
    lo = (int16_t)rd16(m, 0x0014F38Au);
    hi = (int16_t)rd16(m, 0x0014F38Cu);
    if (v < lo || v > hi)                                    /* 0x14F356 bcs */
        goto out;

    d0 = set_word(d0,
                  (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)));
    r->d[0] = d0;
    v = (int16_t)(uint16_t)d0;                               /* 0x14F360 cmp2.w $14f38e(pc),d0 */
    lo = (int16_t)rd16(m, 0x0014F38Eu);
    hi = (int16_t)rd16(m, 0x0014F390u);
    if (v < lo || v > hi)                                    /* 0x14F366 bcs */
        goto out;

    r->d[0] = 0u;                                            /* 0x14F368 moveq #0,d0 */
    r->a[7] += 4u;                                           /* 0x14F36A rts */
    return;

out:
    push_long(m, r, 0x14F370u);                              /* 0x14F36C bsr.w $14fa3c */
    s_14FA3C(m, r);
    wr32(m, a4 + 0x000Cu, 0x00003B96u);                      /* 0x14F370 */
    r->a[0] = a4 + 0x0034u;                                  /* 0x14F378 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                          /* 0x14F37C */
    wr16(m, a4 + 0x0044u, 1u);                               /* 0x14F380 */
    r->d[0] = 0xFFFFFFFFu;                                   /* 0x14F384 moveq #-$1,d0 */
    r->a[7] += 4u;                                           /* 0x14F386 rts */
}

int Ea_16427E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    wr32(m, a4 + 0x0020u, r->a[0]);                     /* 0x16427E move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                          /* 0x164282 clr.w $44(a4) */
    r->a[2] = a5 + 0x3794u;                             /* 0x164286 lea $3794(a5),a2 */

    push_long(m, r, 0x164290u);                         /* 0x16428A jsr $1503f8.l */
    s_1503F8(m, r);

    wr8(m, a5 - 0x0AD8u,                                /* 0x164290 bset.b #0 */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x01u));
    wr8(m, a5 - 0x0AD8u,                                /* 0x164296 bset.b #1 */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));

    push_long(m, r, 0x1642A2u);                         /* 0x16429C jsr $a66fe.l */
    s_0A66FE(m, r);

    push_long(m, r, 0x1642A8u);                         /* 0x1642A2 jsr $14f348.l */
    s_14F348(m, r);

    return Ea_003AAC(m, r);                             /* 0x1642A8 jmp $3aac.l */
}
