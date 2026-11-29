/* ROM 0x0BE28A: per-frame step of the object at A4. With a live state word it
 * re-enters the animation (0x0C3904 clears the particle snapshot when the
 * frame counter changed, 0x0BE3D6 rebuilds the sub-state), marks the object
 * busy, runs its own handler through the pointer at A4+0x8, then 0x0C3932
 * (the pending sub-handler lists at A4+0x150/A4+0x190), 0x0BF416 (the
 * frame-indexed state table) and arms A4+0x68 from A4+0x66:
 *
 *   0BE28A  tst.w (a4) ; beq -> 0BE2C8
 *   0BE290  d0 = w[a5-0x6104] ; if (d0 == w[a4+0x3C]) skip the rebuild
 *   0BE29A  0x0C3904 ; if (l[a4] != 0x1FF01) 0x0BE3D6
 *   0BE2AC  b[a4+2] = 0xFF ; jsr ([$8,a4]) ; 0x0C3932 ; 0x0BF416
 *   0BE2C0  w[a4+0x68] = w[a4+0x66] ; rts
 *
 *   0BE2C8  (parked state) clear l[a4+0x42], w[a4+2], l[a4+0x72] ; 0x0BF56A ;
 *           0x0C272C ; if bit w[a4+4] of l[a5-0x6108] is clear -> 0x0C3932 ;
 *           else 0x0BE30C, clear w[a4+0xB2]/w[a4+0xB4], 0x0C3932, w[a4+2] = 1
 *
 * Blocked: the object handler reached through l[A4+0x8] (0x0BE400/0x0BE43C)
 * and the whole 0x0BE3D6 sub-state machine are separate routines that are not
 * translated yet, so this returns -1 when it would have to enter them. */
#include "ea_auto.h"

/* cmp2.w bounds test: carry clear (i.e. "inside") while lo <= v <= hi. */
static int in_cmp2(uint16_t v, uint16_t lo, uint16_t hi)
{
    return v >= lo && v <= hi;
}

/* 0x0C272C: publish the 0x00..0xFF option byte as the object's counter. */
static void s_c272c(const f3mem_t *m, uint32_t a4, uint32_t a5)
{
    wr16(m, a4 + 0x50u, rd16(m, a5 + 0x4EB4u));  /* 0x0C272C move.w $4eb4(a5),$50(a4) */
}

/* 0x0C5778: clamp w[A5-0x6104] through the PC table at 0x0C5772. The two
 * bounds there are 0xFFFF/0x0000, which is never "inside", so every compare
 * falls through to the bcc and D0 keeps the raw value; the tail is kept for
 * the day the table changes. */
static uint32_t s_c5778(const f3mem_t *m, uint32_t a5)
{
    uint16_t d0 = rd16(m, a5 - 0x6104u);         /* 0x0C5778 */
    uint16_t lo = rd16(m, 0x0C5772u);
    uint16_t hi = rd16(m, 0x0C5774u);

    if (in_cmp2(d0, lo, hi)) {                   /* 0x0C577C bcc.b $c5794 */
        if ((int16_t)d0 > (int16_t)hi)           /* 0x0C5784 cmp.w ; bgt */
            d0 = rd16(m, 0x0C5776u);             /* 0x0C5790 */
        else
            d0 = hi;                             /* 0x0C578A */
    }
    return d0;                                   /* 0x0C5794 rts */
}

/* 0x0C393C: run and then compact the big sub-handler list at A4+0x150
 * (count w[A4+0x14C]), and compact the small list at A4+0x10C (count
 * w[A4+0x108], the sum of its b[a2+0x1D] bytes into w[A4+0x10A]).
 * The per-entry handler call (l[a2+4]) is a routine of its own: unreachable
 * here, so it makes the whole step undecompiled. */
static int s_c393c(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    const uint32_t e = r->a[7];
    uint32_t d0, d1, d2, d7, a2, a3;
    int undec = 0;

    /* 0x0C393C movem.l d0-d1/d7/a2-a3,-(a7) */
    r->a[7] = e - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    d7 = (uint16_t)rd16(m, a4 + 0x14Cu);         /* 0x0C3940 */
    if ((int16_t)d7 < 0) {                       /* 0x0C3944 bmi -> 0x0C39B2 */
        wr16(m, a4 + 0x14Cu, 0xFFFFu);
        goto first_done;
    }

    a3 = a4 + 0x150u + (uint32_t)(int32_t)(int16_t)d7 * 4u; /* 0x0C3946/0x0C394A */
    for (;;) {                                   /* 0x0C394E */
        d0 = rd32(m, a3);
        if ((int32_t)d0 > 0) {                   /* 0x0C3950 ble */
            a2 = d0;                             /* 0x0C3952 movea.l d0,a2 */
            d0 = rd32(m, a2 + 0x4u);             /* 0x0C3954 */
            if ((int32_t)d0 > 0)                 /* 0x0C3958 ble */
                undec = 1;                       /* 0x0C395A jsr (d0.l): untranslated */
        }
        a3 -= 4u;                                /* 0x0C395E subq.w #$4,a3 */
        if (d7 == 0u)                            /* 0x0C3960 dbra d7 */
            break;
        d7--;
    }

    d7 = (uint16_t)rd16(m, a4 + 0x14Cu);         /* 0x0C3964 */
    a3 = a4 + 0x150u;                            /* 0x0C3968 */
    a2 = a3;                                     /* 0x0C396C */
    d1 = 0xFFu;                                  /* 0x0C396E moveq #$ff,d1 */
    for (;;) {                                   /* 0x0C3970 */
        d0 = rd32(m, a3);
        a3 += 4u;
        if (d0 != 0u) {                          /* 0x0C3972 beq */
            d1 = (d1 + 1u) & 0xFFFFu;            /* 0x0C3974 addq.w #$1,d1 */
            wr32(m, a2, d0);                     /* 0x0C3976 move.l d0,(a2)+ */
            a2 += 4u;
        }
        if (d7 == 0u)                            /* 0x0C3978 dbra d7 */
            break;
        d7--;
    }
    wr16(m, a4 + 0x14Cu, (uint16_t)d1);          /* 0x0C397C */

    d1 = 0xFFu;                                  /* 0x0C3980 */
    d2 = 0xFFu;                                  /* 0x0C3982 */
    d7 = (uint16_t)rd16(m, a4 + 0x108u);         /* 0x0C3984 */
    if ((int16_t)d7 >= 0) {                      /* 0x0C3988 bmi -> 0x0C39A2 */
        a3 = a4 + 0x10Cu;                        /* 0x0C398A */
        a2 = a3;                                 /* 0x0C398E */
        for (;;) {                               /* 0x0C3990 */
            d0 = rd32(m, a3);
            a3 += 4u;
            if (d0 != 0u) {                      /* 0x0C3992 beq */
                d1 = (d1 + 1u) & 0xFFFFu;        /* 0x0C3994 */
                wr32(m, a2, d0);                 /* 0x0C3996 */
                a2 += 4u;
                d2 = (d2 & 0xFFFFFF00u) |        /* 0x0C3998 sub.b $1d(d0),d2 */
                     (uint8_t)((uint8_t)d2 - rd8(m, d0 + 0x1Du));
            }
            if (d7 == 0u)                        /* 0x0C399E dbra d7 */
                break;
            d7--;
        }
    }
    d2 = (uint16_t)(int16_t)(int8_t)(uint8_t)d2; /* 0x0C39A2 ext.w d2 */
    wr16(m, a4 + 0x108u, (uint16_t)d1);          /* 0x0C39A4 */
    wr16(m, a4 + 0x10Au, (uint16_t)d2);          /* 0x0C39A8 */

first_done:
    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x0C39AC movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[7] = e + 4u;
    return undec ? -1 : 0;
}

/* 0x0C39BE: the same run/compact pass over the second list at A4+0x190
 * (count w[A4+0x14E]); its entries carry their handler at l[a2+4] too. */
static int s_c39be(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    const uint32_t e = r->a[7];
    uint32_t d0, d1, d7, a2, a3;
    int undec = 0;

    /* 0x0C39BE movem.l d0-d1/d7/a2-a3,-(a7) */
    r->a[7] = e - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    d7 = (uint16_t)rd16(m, a4 + 0x14Eu);         /* 0x0C39C2 */
    if ((int16_t)d7 < 0) {                       /* 0x0C39C6 bmi -> 0x0C39FC */
        wr16(m, a4 + 0x14Eu, 0xFFFFu);
        goto done;
    }

    a3 = a4 + 0x190u;                            /* 0x0C39C8 */
    for (;;) {                                   /* 0x0C39CC */
        a2 = rd32(m, a3);                        /* 0x0C39CC movea.l (a3),a2 */
        if (rd32(m, a2 + 0x4u) != 0u)            /* 0x0C39CE jsr ([$4,a2]) */
            undec = 1;
        a3 += 4u;                                /* 0x0C39D4 */
        if (d7 == 0u)                            /* 0x0C39D6 dbra d7 */
            break;
        d7--;
    }

    d7 = (uint16_t)rd16(m, a4 + 0x14Eu);         /* 0x0C39DA */
    a3 = a4 + 0x190u;                            /* 0x0C39DE */
    a2 = a3;                                     /* 0x0C39E2 */
    d1 = 0xFFu;                                  /* 0x0C39E4 moveq #$ff,d1 */
    for (;;) {                                   /* 0x0C39E6 */
        d0 = rd32(m, a3);
        a3 += 4u;
        if (d0 != 0u) {                          /* 0x0C39E8 beq */
            d1 = (d1 + 1u) & 0xFFFFu;            /* 0x0C39EA */
            wr32(m, a2, d0);                     /* 0x0C39EC */
            a2 += 4u;
        }
        if (d7 == 0u)                            /* 0x0C39EE dbra d7 */
            break;
        d7--;
    }
    wr16(m, a4 + 0x14Eu, (uint16_t)d1);          /* 0x0C39F2 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x0C39F6 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[7] = e + 4u;
    return undec ? -1 : 0;
}

/* 0x0C3932: 0x0C393C then 0x0C39BE. */
static int s_c3932(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    int rc = s_c393c(m, r, a4);                  /* 0x0C3932 bsr.w $c393c */

    if (s_c39be(m, r, a4) < 0)                   /* 0x0C3936 bsr.w $c39be */
        rc = -1;
    return rc;                                   /* 0x0C393A rts */
}

/* 0x0BF56A: drop the cached collision box (l[A4+0x84C], w[A4+0x850..0x856])
 * when any of it is still live, and blank the 0x61C000 cells of the half of
 * the tile map selected by w[A4+4]. */
static void s_bf56a(const f3mem_t *m, uint32_t a4)
{
    uint32_t a0;
    static const uint16_t lo[13] = { 0x000, 0x004, 0x008, 0x00C, 0x080, 0x084,
                                     0x088, 0x08C, 0x090, 0x100, 0x104, 0x108,
                                     0x10C };
    static const uint16_t hi[13] = { 0x040, 0x044, 0x048, 0x04C, 0x0BC, 0x0C0,
                                     0x0C4, 0x0C8, 0x0CC, 0x14C, 0x148, 0x144,
                                     0x140 };

    if ((int32_t)rd32(m, a4 + 0x84Cu) < 0 &&      /* 0x0BF56A tst.l ; bpl */
        (int16_t)rd16(m, a4 + 0x850u) < 0 &&     /* 0x0BF570 */
        (int16_t)rd16(m, a4 + 0x852u) < 0 &&     /* 0x0BF576 */
        (int16_t)rd16(m, a4 + 0x854u) < 0 &&     /* 0x0BF57C */
        (int16_t)rd16(m, a4 + 0x856u) < 0)       /* 0x0BF582 bmi -> 0x0BF568 */
        return;

    wr32(m, a4 + 0x84Cu, 0xFFFFFFFFu);           /* 0x0BF588 */
    wr16(m, a4 + 0x850u, 0xFFFFu);               /* 0x0BF590 */
    wr16(m, a4 + 0x852u, 0xFFFFu);               /* 0x0BF596 */
    wr16(m, a4 + 0x854u, 0xFFFFu);               /* 0x0BF59C */
    wr16(m, a4 + 0x856u, 0xFFFFu);               /* 0x0BF5A2 */

    a0 = 0x61C000u;                              /* 0x0BF5A8 lea.l $61c000 */
    if (rd16(m, a4 + 0x4u) == 0u) {              /* 0x0BF5AE tst.w ; bne */
        for (unsigned i = 0; i < 13u; ++i)       /* 0x0BF5B6..0x0BF5E4 */
            wr32(m, a0 + lo[i], 0u);
    } else {
        for (unsigned i = 0; i < 13u; ++i)       /* 0x0BF5EA..0x0BF61A */
            wr32(m, a0 + hi[i], 0u);
    }
}

/* 0x0BF416: dispatch on the state index. The table at 0x0BF424 holds
 * 0x0BF446 (index 0), 0x0BF470 (index 3) and the bare rts at 0x0BF444 for
 * every other index; the two real handlers are not translated. */
static int s_bf416(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    const uint32_t e = r->a[7];                  /* slot of the bsr return address */
    uint32_t d0 = s_c5778(m, a5);                /* 0x0BF416 jsr $c5778 (net zero on A7) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((d0 & 0xFFFFu) > 7u)                     /* past the 8-entry table */
        return -1;
    d0 = rd32(m, 0x0BF424u + (d0 & 0xFFFFu) * 4u); /* 0x0BF41C jmp ([...]) */
    if (d0 == 0x000BF444u)                       /* the shared bare rts */
        return (r->a[7] = e + 4u, 0);
    return -1;                                   /* 0x0BF446 / 0x0BF470 */
}

int Ea_0BE28A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, fn;
    int rc = 0;

    if (rd16(m, a4) != 0u) {                     /* 0x0BE28A tst.w (a4) ; beq */
        d0 = rd16(m, a5 - 0x6104u);              /* 0x0BE290 move.w -$6104(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == rd16(m, a4 + 0x3Cu))           /* 0x0BE294 cmp.w ; beq */
            goto busy;

        push_long(m, r, 0x0BE2A0u);              /* 0x0BE29A jsr $c3904 */
        Ea_0C3904(m, r);
        if (rd32(m, a4) == 0x0001FF01u)          /* 0x0BE2A0 cmpi.l ; beq */
            goto busy;
        return -1;                               /* 0x0BE2A8 bsr $0BE3D6: the
                                                  * object sub-state machine is
                                                  * not translated yet */

busy:
        wr8(m, a4 + 0x02u, 0xFFu);               /* 0x0BE2AC st.b $2(a4) */

        fn = rd32(m, a4 + 0x08u);                /* 0x0BE2B0 jsr ([$8,a4]) */
        if (fn != 0u)
            return -1;                           /* the object's own handler */

        push_long(m, r, 0x0BE2B6u);              /* 0x0BE2B6 jsr $c3932 */
        if (s_c3932(m, r, a4) < 0)
            return -1;

        push_long(m, r, 0x0BE2BCu);              /* 0x0BE2BC bsr.w $bf416 */
        if (s_bf416(m, r, a5) < 0)
            return -1;

        wr16(m, a4 + 0x68u, rd16(m, a4 + 0x66u)); /* 0x0BE2C0 */
        return rc;                               /* 0x0BE2C6 rts */
    }

    /* 0x0BE2C8: the parked state. */
    wr32(m, a4 + 0x42u, 0u);                     /* 0x0BE2C8 clr.l */
    wr16(m, a4 + 0x02u, 0u);                     /* 0x0BE2CC clr.w */
    wr32(m, a4 + 0x72u, 0u);                     /* 0x0BE2D0 clr.l */
    s_bf56a(m, a4);                              /* 0x0BE2D4 bsr.w $bf56a */
    s_c272c(m, a4, a5);                          /* 0x0BE2D8 jsr $c272c */

    d0 = rd16(m, a4 + 0x04u);                    /* 0x0BE2DE move.w $4(a4),d0 */
    d1 = rd32(m, a5 - 0x6108u);                  /* 0x0BE2E2 move.l -$6108(a5),d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    if ((d1 >> (d0 & 31u)) & 1u) {               /* 0x0BE2E6 btst.l d0,d1 ; beq */
        push_long(m, r, 0x0BE2EEu);              /* 0x0BE2EA bsr.w $be30c */
        Ea_0BE30C(m, r);
        wr16(m, a4 + 0xB2u, 0u);                 /* 0x0BE2EE clr.w */
        wr16(m, a4 + 0xB4u, 0u);                 /* 0x0BE2F2 clr.w */
        push_long(m, r, 0x0BE2FCu);              /* 0x0BE2F6 jsr $c3932 */
        if (s_c3932(m, r, a4) < 0)
            return -1;
        wr16(m, a4 + 0x02u, 1u);                 /* 0x0BE2FC move.w #$1,$2(a4) */
        return 0;                                /* 0x0BE302 rts */
    }

    push_long(m, r, 0x0BE30Au);                  /* 0x0BE304 jsr $c3932 */
    if (s_c3932(m, r, a4) < 0)
        return -1;
    return 0;                                    /* 0x0BE30A rts */
}
