/* ROM 0x0976A6: draw one complete object from its ROM vertex-list tables.
 *
 * It runs up to ten stages (A4+0x104 is the stage number, A4+0x102 counts the
 * sub-parts); every stage picks a long pointer out of a ROM table, sets the
 * object-local offset A4+0xd8/+0xdc and calls one of the three fan submitters
 * (0x978C6 / 0x97972 / 0x97914).  As soon as one of them returns D1 != 0 the
 * routine accumulates that span into A4+0x36 (A4+0x102 is bumped) and returns;
 * when the sum goes negative it plays the hit sound and clears A4+0xca.
 *
 *   0976a6  $104(a4) = 0 ; a2 = 0x97ab0[ $c6(a4) ] ; jsr 0x978c6
 *   0976be  d1 != 0 ?  (only when $c6!=0 and d6==1: d1 += (d1&0x3fff)>>4)
 *                      -> 0x978a0 accumulate
 *   0976e0  stages 1..8: a2 = 0x97a7c[4|2|0 + $c4(a4)] (stages 1-6) or
 *           0x97a60[$c2(a4)] (stages 7-8), $d8/$dc = +-($9c|$94|$8c|$84) and
 *           $a0-0xe00, then jsr 0x97972 (x) / 0x97914 (-x)
 *   09787c  stage 9: a2 = 0x97a48[$c0(a4)] ; jsr 0x978c6 ; $104 = 0xffff
 *   0978a0  $102 += 1 ; $36 -= d1&0x3fff ; negative -> 0x979d4
 *   0978bc  a0 = (a7)+ ; jmp (a0)   (returns through the popped address)
 *
 * The three fan submitters are separate functions in functions.tsv; they are
 * reproduced here as static helpers because they are not in gl_auto.h. */
#include "gl_auto.h"

static void sG0257EA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0257EA, A1-faithful */

/* ROM 0x0978C6: submit one polygon fan from a ROM vertex list.  (A2) is the
 * dbra count (negative = empty list), followed by 4-byte vertex deltas that are
 * relative to A4+8/+0xc. */
static int sGl_0978C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    int16_t d6;
    uint32_t d2, d3, d4, d5;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;         /* 0x0978C6 clr.w d1 */
    d6 = (int16_t)rd16(m, a2);                      /* 0x0978C8 move.w (a2)+,d6 */
    a2 += 2u;
    if (d6 < 0) {                                   /* 0x0978CA bmi.b $97912 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x097912 rts */
        return 0;
    }

    for (;;) {
        d2 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x0978CC */
        a2 += 1u;
        d4 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x0978CE */
        a2 += 1u;
        d3 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x0978D0 */
        a2 += 1u;
        d5 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x0978D2 */
        a2 += 1u;

        d2 += rd32(m, a4 + 0x08u);                  /* 0x0978E4 */
        d4 += rd32(m, a4 + 0x0Cu);                  /* 0x0978E8 */
        d3 += rd32(m, a4 + 0x08u);                  /* 0x0978EC */
        d5 += rd32(m, a4 + 0x0Cu);                  /* 0x0978F0 */
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        if (rd16(m, a4 + 0xC8u) == 1u) {            /* 0x0978F4 */
            push_long(m, r, 0x00097902u);           /* 0x0978FC jsr $256a2.l */
            push_long(m, r, 0x000256A6u);           /* 0x0256A2 jsr $257ea(pc) */
            sG0257EA(m, r);
        } else {
            push_long(m, r, 0x0009790Au);           /* 0x097904 jsr $25676.l */
            push_long(m, r, 0x0002567Au);           /* 0x025676 jsr $256aa(pc) */
            Gl_0256AA(m, r);
            if ((uint16_t)r->d[1] != 0u) {          /* 0x09790A */
                break;
            }
        }
        Gl_025930(m, r);                            /* the thunk's bra.w $25930 */

        d6 = (int16_t)((uint16_t)d6 - 1u);          /* 0x09790E dbra d6,$978cc */
        if (d6 == -1) break;
    }

    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x097912 rts */
    return 0;
}

/* ROM 0x097914: same fan submit with A4+0xd8/+0xdc added to the world position. */
static int sGl_097914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    int16_t d6;
    uint32_t d2, d3, d4, d5;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;         /* 0x097914 clr.w d1 */
    d6 = (int16_t)rd16(m, a2);                      /* 0x097916 move.w (a2)+,d6 */
    a2 += 2u;
    if (d6 < 0) {                                   /* 0x097918 bmi.b $97970 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x097970 rts */
        return 0;
    }

    for (;;) {
        d2 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x09791A */
        a2 += 1u;
        d4 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x09791C */
        a2 += 1u;
        d3 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x09791E */
        a2 += 1u;
        d5 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8); /* 0x097920 */
        a2 += 1u;

        d2 += rd32(m, a4 + 0x08u);                  /* 0x097932 */
        d4 += rd32(m, a4 + 0x0Cu);                  /* 0x097936 */
        d3 += rd32(m, a4 + 0x08u);                  /* 0x09793A */
        d5 += rd32(m, a4 + 0x0Cu);                  /* 0x09793E */
        d2 += rd32(m, a4 + 0xD8u);                  /* 0x097942 */
        d3 += rd32(m, a4 + 0xD8u);                  /* 0x097946 */
        d4 += rd32(m, a4 + 0xDCu);                  /* 0x09794A */
        d5 += rd32(m, a4 + 0xDCu);                  /* 0x09794E */
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        if (rd16(m, a4 + 0xC8u) == 1u) {            /* 0x097952 */
            push_long(m, r, 0x00097960u);           /* 0x09795A jsr $256a2.l */
            push_long(m, r, 0x000256A6u);           /* 0x0256A2 jsr $257ea(pc) */
            sG0257EA(m, r);
        } else {
            push_long(m, r, 0x00097968u);           /* 0x097962 jsr $25676.l */
            push_long(m, r, 0x0002567Au);           /* 0x025676 jsr $256aa(pc) */
            Gl_0256AA(m, r);
            if ((uint16_t)r->d[1] != 0u) {          /* 0x097968 */
                break;
            }
        }
        Gl_025930(m, r);                            /* the thunk's bra.w $25930 */

        d6 = (int16_t)((uint16_t)d6 - 1u);          /* 0x09796C dbra d6,$9791a */
        if (d6 == -1) break;
    }

    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x097970 rts */
    return 0;
}

/* ROM 0x097972: fan submit with the X deltas negated (mirrored half). */
static int sGl_097972(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    int16_t d6;
    uint32_t d2, d3, d4, d5;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;         /* 0x097972 clr.w d1 */
    d6 = (int16_t)rd16(m, a2);                      /* 0x097974 move.w (a2)+,d6 */
    a2 += 2u;
    if (d6 < 0) {                                   /* 0x097976 bmi.b $979d2 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0979d2 rts */
        return 0;
    }

    for (;;) {
        /* 0x097978..0x097992: bytes d3, d4, -d2, d5 (d3 and d2 negated) */
        d3 = (uint32_t)(int32_t)(int16_t)((uint16_t)(uint8_t)(0u - rd8(m, a2)) << 8);
        a2 += 1u;
        d4 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;
        d2 = (uint32_t)(int32_t)(int16_t)((uint16_t)(uint8_t)(0u - rd8(m, a2)) << 8);
        a2 += 1u;
        d5 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;

        d2 += rd32(m, a4 + 0x08u);                  /* 0x097994 */
        d4 += rd32(m, a4 + 0x0Cu);                  /* 0x097998 */
        d3 += rd32(m, a4 + 0x08u);                  /* 0x09799C */
        d5 += rd32(m, a4 + 0x0Cu);                  /* 0x0979A0 */
        d2 += rd32(m, a4 + 0xD8u);                  /* 0x0979A4 */
        d3 += rd32(m, a4 + 0xD8u);                  /* 0x0979A8 */
        d4 += rd32(m, a4 + 0xDCu);                  /* 0x0979AC */
        d5 += rd32(m, a4 + 0xDCu);                  /* 0x0979B0 */
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        if (rd16(m, a4 + 0xC8u) == 1u) {            /* 0x0979B4 */
            push_long(m, r, 0x000979C2u);           /* 0x0979BC jsr $256a2.l */
            push_long(m, r, 0x000256A6u);           /* 0x0256A2 jsr $257ea(pc) */
            sG0257EA(m, r);
        } else {
            push_long(m, r, 0x000979CAu);           /* 0x0979C4 jsr $25676.l */
            push_long(m, r, 0x0002567Au);           /* 0x025676 jsr $256aa(pc) */
            Gl_0256AA(m, r);
            if ((uint16_t)r->d[1] != 0u) {          /* 0x0979CA */
                break;
            }
        }
        Gl_025930(m, r);                            /* the thunk's bra.w $25930 */

        d6 = (int16_t)((uint16_t)d6 - 1u);          /* 0x0979CE dbra d6,$97978 */
        if (d6 == -1) break;
    }

    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0979d2 rts */
    return 0;
}

/* ROM 0x0257EA: walk the span table at A5-0x3CF0 (count at A5-0x3CF8) and
 * clear the hit bits of the entries whose window contains (D5,D4,D3,D2).
 * Same as Gl_0257EA in gl_auto.h, but this copy also leaves A1 holding the
 * entry pointer the ROM loads it with (0x25842/0x25856/0x25864), which the
 * shared translation does not. */
static void sG0257EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d7w;
    int32_t v;

    sp -= 4u;                                       /* 0x0257EA move.l d7,-(a7) */
    wr32(m, sp, r->d[7]);

    d7w = rd16(m, a5 - 0x3CF8u);                    /* 0x0257EC */
    if (d7w & 0x8000u) {                            /* 0x0257F0 bpl */
        r->d[7] = rd32(m, sp);                      /* 0x0257F2 */
        r->a[7] = sp + 8u;
        return;
    }

    a0 = a5 - 0x3CF0u;                              /* 0x0257F6 lea -$3cf0(a5),a0 */
    for (;;) {
        v = (int32_t)rd32(m, a0); a0 += 4u;         /* 0x0257FA cmp.l (a0)+,d5 */
        if ((int32_t)r->d[5] <= v) {
            a0 += 0x1Cu;                            /* 0x025816 */
        } else {
            v = (int32_t)rd32(m, a0); a0 += 4u;     /* 0x0257FE */
            if ((int32_t)r->d[4] > v) {
                a0 += 0x18u;                        /* 0x025822 */
            } else {
                v = (int32_t)rd32(m, a0); a0 += 4u; /* 0x025802 */
                if ((int32_t)r->d[3] <= v) {
                    a0 += 0x14u;                    /* 0x02582E */
                } else {
                    v = (int32_t)rd32(m, a0); a0 += 4u; /* 0x025806 */
                    if ((int32_t)r->d[2] <= v) {
                        v = (int32_t)rd16(m, a0); a0 += 2u; /* 0x02583A tst.w (a0)+ */
                        if (v == 0) {
                            a0 += 0xAu;             /* 0x02583E lea $a(a0),a0 */
                            a1 = rd32(m, a0);       /* 0x025842 movea.l (a0)+,a1 */
                            a0 += 4u;
                            r->a[1] = a1;
                            wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFCu)); /* 0x025844 */
                        } else {
                            if ((int32_t)r->d[2] <= (int32_t)rd32(m, a0 + 2u)) { /* 0x025850 bgt */
                                a1 = rd32(m, a0 + 0x0Au); /* 0x025856 */
                                r->a[1] = a1;
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFEu)); /* 0x02585A */
                            }
                            if ((int32_t)r->d[3] > (int32_t)rd32(m, a0 + 6u)) { /* 0x02585E ble */
                                a1 = rd32(m, a0 + 0x0Au); /* 0x025864 */
                                r->a[1] = a1;
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu)); /* 0x025868 */
                            }
                            a0 += 0xEu;                 /* 0x02586C */
                        }
                    } else {
                        a0 += 0x10u;                    /* 0x02580A */
                    }
                }
            }
        }
        d7w = (uint16_t)(d7w - 1u);                 /* dbra d7 */
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[7] = rd32(m, sp);                          /* 0x025874 move.l (a7)+,d7 */
    r->a[0] = a0;
    r->a[7] = sp + 8u;
}

/* stage table bases (long pointers relative to the object ROM data) */
#define TBL_C0 0x00097A48u
#define TBL_C2 0x00097A60u
#define TBL_C4 0x00097A7Cu
#define TBL_C6 0x00097AB0u

int Gl_0976A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d1, w;

    wr16(m, a4 + 0x104u, 0u);                       /* 0x0976A6 move.w #$0,$104(a4) */
    r->a[2] = rd32(m, TBL_C6 + (uint32_t)rd8(m, a4 + 0xC6u) * 4u); /* 0x0976AC..0x0976B6 */
    push_long(m, r, 0x000976BEu);                   /* 0x0976BA jsr $978c6(pc) */
    sGl_0978C6(m, r);

    d1 = (uint16_t)r->d[1];
    if (d1 == 0u) {                                 /* 0x0976C0 beq.b $976e0 */
        /* 0x0976E0 stage 1 */
        wr16(m, a4 + 0x104u, 1u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)(uint8_t)(4u + rd8(m, a4 + 0xC4u)) * 4u);
        wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x9Cu));   /* 0x0976F4 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xA0u));   /* 0x0976FA */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x097700 */
        push_long(m, r, 0x0009770Cu);               /* 0x097708 jsr $97972(pc) */
        sGl_097972(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x09770C */

        /* 0x097712 stage 2 */
        wr16(m, a4 + 0x104u, 2u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)(uint8_t)(4u + rd8(m, a4 + 0xC4u)) * 4u);
        r->d[0] = rd32(m, a4 + 0x9Cu);              /* 0x097726 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x09772A neg.l d0 */
        wr32(m, a4 + 0xD8u, r->d[0]);               /* 0x09772C */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xA0u));   /* 0x097730 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x097736 */
        push_long(m, r, 0x00097742u);               /* 0x09773E jsr $97914(pc) */
        sGl_097914(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097742 */

        /* 0x097748 stage 3 */
        wr16(m, a4 + 0x104u, 3u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)(uint8_t)(2u + rd8(m, a4 + 0xC4u)) * 4u);
        wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x94u));   /* 0x09775C */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x98u));   /* 0x097762 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x097768 */
        push_long(m, r, 0x00097774u);               /* 0x097770 jsr $97972(pc) */
        sGl_097972(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097774 */

        /* 0x09777A stage 4 */
        wr16(m, a4 + 0x104u, 4u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)(uint8_t)(2u + rd8(m, a4 + 0xC4u)) * 4u);
        r->d[0] = rd32(m, a4 + 0x94u);              /* 0x09778E */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x097792 neg.l d0 */
        wr32(m, a4 + 0xD8u, r->d[0]);               /* 0x097794 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x98u));   /* 0x097798 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x09779E */
        push_long(m, r, 0x000977AAu);               /* 0x0977A6 jsr $97914(pc) */
        sGl_097914(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x0977AA */

        /* 0x0977B0 stage 5 */
        wr16(m, a4 + 0x104u, 5u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)rd8(m, a4 + 0xC4u) * 4u); /* 0x0977BC moveb */
        wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x8Cu));   /* 0x0977C4 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x90u));   /* 0x0977CA */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x0977D0 */
        push_long(m, r, 0x000977DCu);               /* 0x0977D8 jsr $97972(pc) */
        sGl_097972(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x0977DC */

        /* 0x0977E2 stage 6 */
        wr16(m, a4 + 0x104u, 6u);
        r->a[2] = rd32(m, TBL_C4 + (uint32_t)rd8(m, a4 + 0xC4u) * 4u);
        r->d[0] = rd32(m, a4 + 0x8Cu);              /* 0x0977F6 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x0977FA neg.l d0 */
        wr32(m, a4 + 0xD8u, r->d[0]);               /* 0x0977FC */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x90u));   /* 0x097800 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x097806 */
        push_long(m, r, 0x00097812u);               /* 0x09780E jsr $97914(pc) */
        sGl_097914(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097812 */

        /* 0x097818 stage 7 */
        wr16(m, a4 + 0x104u, 7u);
        r->a[2] = rd32(m, TBL_C2 + (uint32_t)rd8(m, a4 + 0xC2u) * 4u); /* 0x09781E..0x097828 */
        wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x84u));   /* 0x09782C */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x88u));   /* 0x097832 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x097838 */
        push_long(m, r, 0x00097844u);               /* 0x097840 jsr $97972(pc) */
        sGl_097972(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097844 */

        /* 0x097848 stage 8 */
        wr16(m, a4 + 0x104u, 8u);
        r->a[2] = rd32(m, TBL_C2 + (uint32_t)rd8(m, a4 + 0xC2u) * 4u);
        r->d[0] = rd32(m, a4 + 0x84u);              /* 0x09785C */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x097860 neg.l d0 */
        wr32(m, a4 + 0xD8u, r->d[0]);               /* 0x097862 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x88u));   /* 0x097866 */
        wr32(m, a4 + 0xDCu, rd32(m, a4 + 0xDCu) - 0xE00u); /* 0x09786C */
        push_long(m, r, 0x00097878u);               /* 0x097874 jsr $97914(pc) */
        sGl_097914(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097878 */

        /* 0x09787C stage 9 */
        wr16(m, a4 + 0x104u, 9u);
        r->a[2] = rd32(m, TBL_C0 + (uint32_t)rd8(m, a4 + 0xC0u) * 4u); /* 0x097882..0x09788C */
        push_long(m, r, 0x00097894u);               /* 0x097890 jsr $978c6(pc) */
        sGl_0978C6(m, r);
        if ((uint16_t)r->d[1] != 0u) goto accumulate; /* 0x097894 */
        wr16(m, a4 + 0x104u, 0xFFFFu);              /* 0x097898 */
        goto do_return;                             /* 0x09789E bra.b $978bc */
    }

    /* 0x0976C2 tst.b $c6(a4) ; beq.w $978a0 ; 0x0976CA cmpi.w #$1,d6 */
    if (rd8(m, a4 + 0xC6u) != 0u && (uint16_t)r->d[6] == 1u) {
        /* 0x0976D2 move.w d1,d0 ; andi.w #$3fff,d1 ; lsr.w #$4,d1 ; add.w d0,d1 */
        uint16_t d0w = d1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        w = (uint16_t)(d1 & 0x3FFFu);
        w = (uint16_t)(w >> 4);
        d1 = (uint16_t)(w + d0w);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

accumulate:
    /* 0x0978A0 addq.w #$1,$102(a4) ; D0 = d1 & 0x3fff ; $36 -= that */
    wr16(m, a4 + 0x102u, (uint16_t)(rd16(m, a4 + 0x102u) + 1u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d1 & 0x3FFFu);
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)(d1 & 0x3FFFu));
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) {                      /* 0x0978AE bmi.b $978c0 */
        /* 0x0978C0 movea.l (a7)+,a0 ; bra.w $979d4 */
        uint32_t a0 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[0] = a0;
        r->d[0] = 0x00010000u;                      /* 0x0979D4 move.l #$10000,d0 */
        push_long(m, r, 0x000979E0u);               /* 0x0979DA jsr $1f24.l */
        Gl_001F24(m, r);
        wr16(m, a5 - 0x4732u,
             (uint16_t)(rd16(m, a5 - 0x4732u) + 0x000Fu)); /* 0x0979E0 addi.w #$f */
        wr16(m, a4 + 0xCAu, 0xFFFFu);               /* 0x0979E6 move.w #$ffff,$ca(a4) */
        return 0;                                   /* 0x0979EC bra.w $97522 = the caller */
    }
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) {    /* 0x0978B0 tst.w $3a(a4) ; bpl */
        wr16(m, a4 + 0x3Au, 1u);                    /* 0x0978B6 */
    }

do_return:
    /* 0x0978BC movea.l (a7)+,a0 ; jmp (a0) */
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
