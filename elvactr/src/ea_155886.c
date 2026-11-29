/* ROM 0x155886: object step that walks the +0xD6 script pointer: when the
 * A5+0x4DC8 cutscene lock is clear it counts +0xD4 down, and on expiry
 * re-reads the next script word through 0x1555AA; a negative [A1] takes the
 * 0x155630 pad-fill/retire path, otherwise the new pointer/count are latched.
 * Every path then tail-jumps through the object's handler slot at A4+0x18
 * (thunk 0x003AA6). */
#include "ea_auto.h"

/* 0x1503C6: word-fill (D7..D6 ordered, both from the frame) with the word at
 * frame +0x10 over the buffer at frame +8. Same helper as the verified
 * ea_1556F0.c. */
static void s_1503c6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a6 = r->a[7] - 4u;           /* 0x1503C6 link.w a6,#0 */
    uint32_t a0, d4, d6, d7;

    /* 0x1503CA movem.l d4-d7,-(a7) */
    wr32(m, a6 - 16u, r->d[4]);
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[6]);
    wr32(m, a6 - 4u, r->d[7]);

    a0 = rd32(m, a6 + 8u);                      /* 0x1503CE movea.l 8(a6),a0 */
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);   /* 0x1503D2 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);   /* 0x1503D6 */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a6 + 0x10u);   /* 0x1503DA */
    /* 0x1503DE cmp.w d6,d7 ; 0x1503E0 ble 0x1503E6 ; 0x1503E4 exg.l d6,d7 */
    if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {
        uint32_t t = d6;
        d6 = d7;
        d7 = t;
    }
    for (;;) {                                  /* 0x1503E6 move.w d4,(a0,d7.w*2) */
        wr16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2), (uint16_t)d4);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6)   /* 0x1503EE ble loop */
            break;
    }
    r->a[0] = a0;
    r->d[4] = rd32(m, a6 - 16u);                /* 0x1503F0 movem.l (a7)+ */
    r->d[5] = rd32(m, a6 - 12u);
    r->d[6] = rd32(m, a6 - 8u);
    r->d[7] = rd32(m, a6 - 4u);
    r->a[7] = a6 + 8u;                          /* unlk + rts */
}

/* 0x1555AA: turn the object's (+0xDA,+0xDC) screen column into the two
 * clamped-by-nothing fill spans and write 0xBBBB over the row range read from
 * the script record at +0xD6, clearing A5+0x4DBC. */
static void s_1555aa(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, a0, a1;
    const uint32_t save_sp = r->a[7];

    d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));          /* 0x1555AA */
    d4 = set_word(r->d[4], rd16(m, a4 + 0x004Au));          /* 0x1555AE */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x00DAu));          /* 0x1555B2 */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x00DCu));          /* 0x1555B6 */
    d3 = 0u;                                                /* 0x1555BA moveq #0,d3 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x376Au));          /* 0x1555BC */
    if ((d1 & 0x02u) != 0u)                                 /* 0x1555C0 btst #1 */
        d3 = set_word(d3, rd16(m, a5 + 0x376Cu));           /* 0x1555C8 */
    if ((d1 & 0x04u) != 0u)                                 /* 0x1555CC btst #2 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x376Eu)));
    if ((d1 & 0x08u) != 0u)                                 /* 0x1555D8 btst #3 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x3770u)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x1555E4 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x1555E6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x1555E8 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC6u))); /* 0x1555EC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));       /* 0x1555F0 subq.w #2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 4u));       /* 0x1555F2 addq.w #4 */
    a0 = a5 + 0x4A68u;                                      /* 0x1555F4 lea 0x4A68(a5) */
    a1 = rd32(m, a4 + 0x00D6u);                             /* 0x1555F8 */
    d1 = set_word(d1, rd16(m, a1 + 0x0002u));               /* 0x1555FC */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;

    /* 0x155600..0x155606: count word, d2, d0, buffer */
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, a0);
    push_long(m, r, 0x0015560Eu);                           /* 0x155608 jsr 0x1503C6 */
    s_1503c6(m, r);
    r->a[7] = save_sp;                                      /* 0x15560E lea 0xA(a7),a7 */
    wr16(m, a5 + 0x4DBCu, 0u);                              /* 0x155612 */
    r->a[7] += 4u;                                          /* 0x155618 rts */
}

/* 0x155630: same span computation as 0x1556F0, but both ends are clamped to
 * the 0xFF80..0x168 window; it paints 0xBBBB, and when the span really ends on
 * that marker it refills the 0x626200 run, then drops A5+0x3792. */
static void s_155630(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3, a0, save_sp;
    const uint16_t lo = rd16(m, 0x001556ECu);   /* cmp2 bounds: 0xFF80 */
    const uint16_t hi = rd16(m, 0x001556EEu);   /*              0x0168 */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x00DAu));          /* 0x155630 */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x00DCu));          /* 0x155634 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x155638 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC6u))); /* 0x15563C */
    d3 = 0u;                                                /* 0x155640 moveq #0,d3 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x376Au));          /* 0x155642 */
    if ((d1 & 0x02u) != 0u)                                 /* 0x155646 btst #1 */
        d3 = set_word(d3, rd16(m, a5 + 0x376Cu));           /* 0x15564E */
    if ((d1 & 0x04u) != 0u)                                 /* 0x155652 btst #2 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x376Eu)));
    if ((d1 & 0x08u) != 0u)                                 /* 0x15565E btst #3 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x3770u)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x15566A */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x15566C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));       /* 0x15566E subq.w #2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 4u));       /* 0x155670 addq.w #4 */
    a0 = a5 + 0x4A68u;                                      /* 0x155672 lea 0x4A68(a5) */

    /* 0x155676 cmp2.w {0xFF80,0x168},d0 ; 0x15567C bcc skips the clamp */
    if ((int16_t)(uint16_t)d0 < (int16_t)lo ||
        (int16_t)(uint16_t)d0 > (int16_t)hi) {
        if ((int16_t)(uint16_t)d0 > (int16_t)lo)            /* 0x15567E bgt */
            d0 = set_word(d0, hi);                          /* 0x15568A */
        else
            d0 = set_word(d0, lo);                          /* 0x155684 */
    }
    /* 0x15568E cmp2.w {0xFF80,0x168},d2 ; 0x155694 bcc */
    if ((int16_t)(uint16_t)d2 < (int16_t)lo ||
        (int16_t)(uint16_t)d2 > (int16_t)hi) {
        if ((int16_t)(uint16_t)d2 > (int16_t)lo)            /* 0x155696 bgt */
            d2 = set_word(d2, hi);                          /* 0x1556A2 */
        else
            d2 = set_word(d2, lo);                          /* 0x15569C */
    }

    /* 0x1556A6 movem.l d0/d2,-(a7) */
    r->d[0] = d0;
    r->d[2] = d2;
    push_long(m, r, d2);
    push_long(m, r, d0);
    save_sp = r->a[7];
    push_word(m, r, 0xBBBBu);                               /* 0x1556AA */
    push_word(m, r, (uint16_t)d2);                          /* 0x1556AE */
    push_word(m, r, (uint16_t)d0);                          /* 0x1556B0 */
    push_long(m, r, a0);                                    /* 0x1556B2 */
    push_long(m, r, 0x001556BAu);                           /* 0x1556B4 jsr 0x1503C6 */
    s_1503c6(m, r);
    r->a[7] = save_sp;                                      /* 0x1556BA lea 0xA(a7),a7 */
    d0 = rd32(m, r->a[7]);                                  /* 0x1556BE movem.l + */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    a0 = r->a[0];

    /* 0x1556C2 cmpi.w #0xBBBB,(a0,d0.w*2) ; 0x1556C8 bne 0x1556E4 */
    if (rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)) == 0xBBBBu) {
        r->d[0] = d0;
        r->d[2] = d2;
        push_word(m, r, 0xBBBBu);                           /* 0x1556CC */
        push_word(m, r, (uint16_t)d2);                      /* 0x1556D0 */
        push_word(m, r, (uint16_t)d0);                      /* 0x1556D2 */
        push_long(m, r, 0x00626200u);                       /* 0x1556D4 pea 0x626200 */
        push_long(m, r, 0x001556E0u);                       /* 0x1556DA jsr 0x150DF0 */
        Ea_150DF0(m, r);
        r->a[7] += 10u;                                     /* 0x1556E0 lea 0xA(a7),a7 */
        d0 = r->d[0];                                       /* D0 = 0xBBBB survives */
        a0 = r->a[0];
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    wr16(m, a5 + 0x3792u, (uint16_t)(rd16(m, a5 + 0x3792u) - 1u)); /* 0x1556E4 */
    r->a[7] += 4u;                                          /* 0x1556EA rts */
}

/* 0x003AA6: movea.l 0x18(a4),a0 ; jmp (a0) -- the object's handler slot. */
static int s_jmp_3aa6(const f3mem_t *m, f3regs_t *r);

/* 0x155406: state handler. With A5+0x3790 set it repaints the column through
 * 0x1556F0 and re-arms the object at 0x3B96; otherwise it retires the object
 * when +0xDA leaves the 0..0xE7 window, else hands over to the generic 0x3AAC
 * step. */
static int s_155406(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    if (rd16(m, a5 + 0x3790u) != 0u) {                      /* 0x155406 tst.w */
        push_long(m, r, 0x00155412u);                       /* 0x15540E bsr 0x1556F0 */
        Ea_1556F0(m, r);
        wr32(m, a4 + 0x001Cu, 0x001553A2u);                 /* 0x155412 */
        r->a[0] = a4 + 0x0034u;                             /* 0x15541A lea 0x34(a4) */
        wr32(m, a4 + 0x0020u, r->a[0]);                     /* 0x15541E */
        wr16(m, a4 + 0x0044u, 0u);                          /* 0x155422 clr.w */
        wr32(m, a4 + 0x000Cu, 0x00003B96u);                 /* 0x155426 */
        wr16(m, a4 + 0x0044u, 1u);                          /* 0x15542E */
        wr32(m, a4, 0u);                                    /* 0x155434 jmp 0x3B96 */
        r->a[7] += 4u;
        return 0;
    }

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00DAu) -
                                      rd16(m, a5 + 0x1BC6u))); /* 0x15543A/0x15543E */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= 0) {                       /* 0x155442 blt */
        if ((int16_t)(uint16_t)d0 < (int16_t)0x00E8) {      /* 0x155450 bge */
            return Ea_003AAC(m, r);                         /* 0x155458 jmp 0x3AAC */
        }
    }
    push_long(m, r, 0x00155462u);                           /* 0x15545E bsr 0x155630 */
    s_155630(m, r);
    wr32(m, a4, 0u);                                        /* 0x155462 jmp 0x3B96 */
    r->a[7] += 4u;
    return 0;
}

static int s_jmp_3aa6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t t = rd32(m, a4 + 0x0018u);               /* 0x003AA6 */

    r->a[0] = t;
    switch (t) {
    case 0x00155406u:
        return s_155406(m, r);
    case 0x00003AACu:
        return Ea_003AAC(m, r);
    case 0x00003B96u:
        wr32(m, a4, 0u);                                    /* clr.l (a4) ; rts */
        r->a[7] += 4u;
        return 0;
    default:
        return -1;
    }
}

int Ea_155886(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint32_t entry_sp = r->a[7];
    uint16_t v;

    /* 0x155886 tst.w 0x4DC8(a5) ; 0x15588A bne.w 0x1558AA */
    if (rd16(m, a5 + 0x4DC8u) == 0u) {
        /* 0x15588E subq.w #1,0xD4(a4) ; 0x155892 bge.w 0x1558AA */
        v = (uint16_t)(rd16(m, a4 + 0x00D4u) - 1u);
        wr16(m, a4 + 0x00D4u, v);
        if ((int16_t)v < 0) {
            push_long(m, r, 0x0015589Au);                   /* 0x155896 bsr 0x1555AA */
            s_1555aa(m, r);
            /* 0x15589A addq.w #4,a1 (word add to an address register) */
            r->a[1] = (r->a[1] & 0xFFFF0000u) |
                      (uint32_t)(uint16_t)((uint16_t)r->a[1] + 4u);
            /* 0x15589C tst.w (a1) ; 0x15589E bmi.w 0x1558B0 */
            if ((int16_t)rd16(m, r->a[1]) < 0) {
                push_long(m, r, 0x001558B4u);               /* 0x1558B0 bsr 0x155630 */
                s_155630(m, r);
                wr32(m, a4, 0u);                            /* 0x1558B4 jmp 0x3B96 */
                r->a[7] = entry_sp + 4u;
                return 0;
            }
            wr32(m, a4 + 0x00D6u, r->a[1]);                 /* 0x1558A2 */
            wr16(m, a4 + 0x00D4u, rd16(m, r->a[1]));        /* 0x1558A6 */
        }
    }
    (void)entry_sp;
    return s_jmp_3aa6(m, r);                                /* 0x1558AA jmp 0x3AA6 */
}
