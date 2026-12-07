/* ROM 0x0CDA24: task body that expires on its own frame budget and, while
 * "engine running" and not expired, re-arms the object at (A4) through the
 * elevator controller at 0xCDE96 and registers its collision box:
 *
 *   0CDA24  move.w $7e(a4),d0 ; cmp.w $1c04(a5),d0 ; bcs 0cda32
 *   0CDA2E  clr.l (a4) ; rts                  (frame budget exhausted)
 *   0CDA32  tst.w $1be4(a5) ; beq 0cda18      (engine idle -> expire)
 *   0CDA38  clr.l (a4) ; rts
 *   0CDA18  bsr 0cde96                        (only reached by the beq)
 *   0CDA1C  move.l #$cda24,(a4) ; rts         (re-arm this very entry)
 *
 * The bsr target 0xCDA18 sits BEFORE the entry point and is missing from the
 * captured listing; it is the routine's real payload. 0xCDE96 saves $4(A4)
 * (the elevator anim state), ticks the controller at 0xCE028, runs the
 * collision registration at 0xCD892, then copies the saved state to $4A(A4).
 *
 * 0xCD892 calls the corner-refresh at 0xCD73A (which probes the map through
 * 0xBD516/0xBD642) and then, when the object is inside the 0x140x0xE8 view
 * port, pushes one 18-byte sprite-shadow record on each of the A5+0x1CFA and
 * A5+0x1CF2 queues.
 *
 * Translated: 0x0CDA24 (all branches), 0x0CDE96, 0x0CD892 (all branches),
 * 0x0CD73A (all branches), 0x0BD642, plus the 0xCE028 state-0 path including
 * its expiry hand-off to 0xCEDF6. NOT translated (returns -1): 0xCE028's
 * state!=0 dispatch (0xCEA66 / 0xCEA7A) and the 0xCEC04 player-object
 * jump-table arm. Every captured call enters with $4(A4)==0 and $6(A4) > 1,
 * so neither gap is reached by the capture. */
#include "ea_auto.h"

/* 0x0BD642: locate the map record for (D0.w, D1.w), using the same
 * A5+0x998/+0x99A origin and +0x99C/+0x99E size words as 0xBD516, the row
 * pointer table at A5+0x988 and this record's own word offsets:
 * D0 picks the row, negating that word walks back to the row's record list,
 * then the list is scanned in steps of 4 until the entry's first word is no
 * longer above D1.w. Returns the matching record in A0 and its first word in
 * D0; out of the map it returns A0 = 0x0BD5AE (a rodata stub) and D0 = 0x7FFF.
 * D2 is saved and restored by the ROM. */
static void ea_bd642(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, d0 = r->d[0];
    uint16_t d0w, d1w = (uint16_t)r->d[1], d2w = (uint16_t)r->d[2];

    d0w = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)); /* 0x0BD644 */
    d0w = (uint16_t)((int16_t)d0w >> 2);                    /* 0x0BD648 asr.w #2 */
    if (d0w >= rd16(m, a5 + 0x099Cu))                       /* 0x0BD64A / 0x0BD64E bcc */
        goto out;
    d2w = (uint16_t)(d1w - rd16(m, a5 + 0x099Au));          /* 0x0BD650 move.w d1,d2 */
    d2w = (uint16_t)((int16_t)d2w >> 1);                    /* 0x0BD652..0x0BD656 */
    if (d2w >= rd16(m, a5 + 0x099Eu))                       /* 0x0BD658 / 0x0BD65C bcc */
        goto out;

    a0 = rd32(m, a5 + 0x0988u);                             /* 0x0BD65E */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x0BD662 move.w (a0,d0.w*2),d0 */
    d0w = (uint16_t)(-(int16_t)d0w);                        /* 0x0BD666 neg.w d0 */
    a0 += (uint32_t)(int32_t)(int16_t)                      /* 0x0BD668 adda.w -2(a0,d0.w*2),a0 */
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u);
    a0 -= 4u;                                               /* 0x0BD66C subq.w #4,a0 */
    a0 += 4u;                                               /* 0x0BD66E addq.w #4,a0 */
    while ((int16_t)d1w > (int16_t)rd16(m, a0))             /* 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt */
        a0 += 4u;

    d0 = set_word(d0, rd16(m, a0));                         /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);          /* 0x0BD676 adda.w (a0),a0 */
    r->d[0] = d0;
    /* 0x0BD678 move.w (a7)+,d2 restores D2.w to its entry value */
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                      /* 0x0BD67A rts */
    return;

out:
    r->d[0] = set_word(r->d[0], 0x7FFFu);                   /* 0x0BD67C */
    /* 0x0BD686 move.w (a7)+,d2 restores D2.w to its entry value */
    r->a[0] = 0x000BD5AEu;                                  /* 0x0BD680 movea.l #$bd5ae,a0 */
    r->a[7] = sp + 4u;                                      /* 0x0BD688 rts */
}

/* 0x0CD73A: refresh the object's map-contact flags. It is a no-op unless the
 * anim state ($4A) or the state word ($4) is set. Each of the four edges is
 * probed twice with 0xBD516; a hit stores -1 in the edge flag, otherwise the
 * flag is cleared and, when the point is inside a record, 0xBD642 supplies the
 * record whose words 0/2 and 4/6 become the new edge coordinate and flag. */
static void ea_cd73a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];

    if (rd16(m, a4 + 0x04Au) == 0u &&                    /* 0x0CD73A / 0x0CD73E */
        rd16(m, a4 + 0x004u) == 0u) {                    /* 0x0CD742 / 0x0CD746 beq $cd890 */
        r->a[7] = sp + 4u;
        return;
    }
    push_long(m, r, 0x0CD74Cu);                          /* 0x0CD74A bsr.b $cd6ea */
    Ea_0CD6EA(m, r);

    /* --- $24/$2C -> $28 : left edge (0x0CD74C..0x0CD79E) --- */
    if (rd32(m, a4 + 0x24u) != 0u) {                     /* 0x0CD74C tst.l $24(a4) */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));    /* 0x0CD754 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));    /* 0x0CD758 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x0CD75C */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0CD75E */
        push_long(m, r, 0x0CD766u);                      /* 0x0CD760 jsr $bd516 */
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            wr16(m, a4 + 0x28u, 0xFFFFu);                /* 0x0CD768 */
        } else {
            wr16(m, a4 + 0x28u, 0u);                     /* 0x0CD770 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));   /* 0x0CD774 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));   /* 0x0CD778 */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
            push_long(m, r, 0x0CD782u);                  /* 0x0CD77C */
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {               /* 0x0CD784 beq.b $cd7a0 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));   /* 0x0CD786 */
                r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));   /* 0x0CD78A */
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
                push_long(m, r, 0x0CD796u);              /* 0x0CD790 jsr $bd642 */
                ea_bd642(m, r);
                wr16(m, a4 + 0x24u, rd16(m, r->a[0]));       /* 0x0CD796 */
                wr16(m, a4 + 0x28u, rd16(m, r->a[0] + 4u));  /* 0x0CD79A */
            }
        }
    }

    /* --- $34/$3C -> $38 : top edge (0x0CD7A0..0x0CD7EA) --- */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));    /* 0x0CD7A0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x34u));    /* 0x0CD7A4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x0CD7A8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0CD7AA */
    push_long(m, r, 0x0CD7B2u);                          /* 0x0CD7AC */
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x38u, 0xFFFFu);                    /* 0x0CD7B4 */
    } else {
        wr16(m, a4 + 0x38u, 0u);                         /* 0x0CD7BC */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));    /* 0x0CD7C0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x34u));    /* 0x0CD7C4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
        push_long(m, r, 0x0CD7D0u);                      /* 0x0CD7CA */
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {                   /* 0x0CD7D0 beq.b $cd7ec */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));   /* 0x0CD7D2 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x34u));   /* 0x0CD7D6 */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
            push_long(m, r, 0x0CD7E2u);                  /* 0x0CD7DC */
            ea_bd642(m, r);
            wr16(m, a4 + 0x34u, rd16(m, r->a[0]));       /* 0x0CD7E2 */
            wr16(m, a4 + 0x38u, rd16(m, r->a[0] + 4u));  /* 0x0CD7E6 */
        }
    }

    /* --- $26/$2C -> $2A : right edge (0x0CD7EC..0x0CD840) --- */
    if (rd32(m, a4 + 0x24u) != 0u) {                     /* 0x0CD7EC tst.l $24(a4) */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));    /* 0x0CD7F4 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));    /* 0x0CD7F8 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0CD7FC addq.w */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0CD7FE */
        push_long(m, r, 0x0CD806u);                      /* 0x0CD800 */
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            wr16(m, a4 + 0x2Au, 0xFFFFu);                /* 0x0CD808 */
        } else {
            wr16(m, a4 + 0x2Au, 0u);                     /* 0x0CD810 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));   /* 0x0CD814 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));   /* 0x0CD818 */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
            push_long(m, r, 0x0CD824u);                  /* 0x0CD81E */
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {               /* 0x0CD824 beq.b $cd842 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));   /* 0x0CD826 */
                r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));   /* 0x0CD82A */
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
                push_long(m, r, 0x0CD836u);              /* 0x0CD830 */
                ea_bd642(m, r);
                wr16(m, a4 + 0x26u, rd16(m, r->a[0] + 2u));  /* 0x0CD836 */
                wr16(m, a4 + 0x2Au, rd16(m, r->a[0] + 6u));  /* 0x0CD83C */
            }
        }
    }

    /* --- $36/$3C -> $3A : bottom edge (0x0CD842..0x0CD890) --- */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));    /* 0x0CD842 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x36u));    /* 0x0CD846 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0CD84A */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0CD84C */
    push_long(m, r, 0x0CD854u);                          /* 0x0CD84E */
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x3Au, 0xFFFFu);                    /* 0x0CD856 */
    } else {
        wr16(m, a4 + 0x3Au, 0u);                         /* 0x0CD85E */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));    /* 0x0CD862 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x36u));    /* 0x0CD866 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        push_long(m, r, 0x0CD872u);                      /* 0x0CD86C */
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {                   /* 0x0CD872 beq.b $cd890 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));   /* 0x0CD874 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x36u));   /* 0x0CD878 */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
            push_long(m, r, 0x0CD884u);                  /* 0x0CD87E */
            ea_bd642(m, r);
            wr16(m, a4 + 0x36u, rd16(m, r->a[0] + 2u));  /* 0x0CD884 */
            wr16(m, a4 + 0x3Au, rd16(m, r->a[0] + 6u));  /* 0x0CD88A */
        }
    }
    r->a[7] = sp + 4u;                                   /* 0x0CD890 rts */
}

/* 0x0CD892: refresh the map contact data, then register the object's
 * collision box in the two deferred sprite/collision queues.
 *
 * The box comes from the long at $44(A4): its +4 long is a descriptor whose
 * words +0/+2 are sizes, and the -4/-8/-6 longs/words in front of that
 * descriptor hold the box width/offset pair used for the second queue. The
 * full-format EAs `([$44,a4],$4)` / `([$44,a4],-4)` are memory-indirect, i.e.
 * the long at A4+$44 is a pointer and only the trailing displacement is
 * applied to it. Both queues hold 18-byte records: 16 bytes of fields plus a
 * trailing long, written by predecrement so the record lands at the final A0. */
static void ea_cd892(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t p, a0, a1 = r->a[1];
    uint16_t d3w;

    push_long(m, r, 0x0CD896u);                          /* 0x0CD892 bsr.w $cd73a */
    ea_cd73a(m, r);

    r->d[0] = set_word(r->d[0],                        /* 0x0CD896 move.w $c(a4),d0 */
                       (uint16_t)(rd16(m, a4 + 0x0Cu) - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],                        /* 0x0CD89A / 0x0CD89E */
                       (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BC6u)));
    if ((int16_t)(uint16_t)r->d[0] >= 0x140)             /* 0x0CD8A6 / 0x0CD8AA bge.w */
        goto done;
    if ((int16_t)(uint16_t)r->d[1] >= 0x0E8)             /* 0x0CD8AE / 0x0CD8B2 bge.w */
        goto done;

    p = rd32(m, a4 + 0x44u);                             /* the $44 pointer */
    a1 = rd32(m, p + 4u);                                /* 0x0CD8B6 ([$44,a4],$4) -> A1 */
    r->d[2] = set_word(r->d[2],                          /* 0x0CD8BE..0x0CD8C6 */
                       (uint16_t)(((uint16_t)(rd16(m, a1 + 2u) + 1u) << 4)
                                  + (uint16_t)r->d[0]));
    if ((int16_t)(uint16_t)r->d[2] <= 0)                 /* 0x0CD8C8 ble.w */
        goto done;
    r->d[2] = set_word(r->d[2],                          /* 0x0CD8CC..0x0CD8D2 */
                       (uint16_t)(((uint16_t)(rd16(m, a1) + 1u) << 4)
                                  + (uint16_t)r->d[1]));
    if ((int16_t)(uint16_t)r->d[2] <= 0)                 /* 0x0CD8D4 ble.b */
        goto done;

    if (rd16(m, a5 + 0x1CFAu) != 0u) {                   /* 0x0CD8D6 tst.w $1cfa(a5) */
        a0 = rd32(m, a5 + 0x1D14u);                      /* 0x0CD8DC */
        wr16(m, a0 - 2u, 0u);                            /* 0x0CD8E0 */
        wr16(m, a0 - 4u, 0u);                            /* 0x0CD8E4 */
        wr16(m, a0 - 6u, rd16(m, a4 + 0x4Cu));           /* 0x0CD8E8 move.w $4c(a4) */
        wr16(m, a0 - 8u, (uint16_t)r->d[1]);             /* 0x0CD8EC move.w d1 */
        wr16(m, a0 - 10u, (uint16_t)r->d[0]);            /* 0x0CD8EE move.w d0 */
        wr16(m, a0 - 12u, 0u);                           /* 0x0CD8F0 */
        wr16(m, a0 - 14u, 0u);                           /* 0x0CD8F4 */
        wr32(m, a0 - 18u, a1);                           /* 0x0CD8F8 move.l a1 */
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u)); /* 0x0CD8FA */
        wr32(m, a5 + 0x1D14u, a0 - 18u);                 /* 0x0CD8FE */
        r->a[0] = a0 - 18u;
    }

    r->d[2] = rd32(m, p - 4u);                           /* 0x0CD902 ([$44,a4],-4) */
    if ((int32_t)r->d[2] <= 0)                           /* 0x0CD90A ble.b */
        goto done;
    r->d[0] = set_word(r->d[0],                        /* 0x0CD90C add.w ([$44,a4],-8),d0 */
                       (uint16_t)((uint16_t)r->d[0] + rd16(m, p - 8u)));
    r->d[1] = set_word(r->d[1],                        /* 0x0CD914 add.w ([$44,a4],-6),d1 */
                       (uint16_t)((uint16_t)r->d[1] + rd16(m, p - 6u)));
    r->d[3] = set_word(r->d[3], rd16(m, 0x401EFCu));     /* 0x0CD91C move.w -$6104(a5),d3 */
    d3w = (uint16_t)r->d[3];
    r->d[3] = set_word(r->d[3],                          /* 0x0CD920 move.w $cd954(pc,d3.w),d3 */
                       rd16(m, 0x0CD954u + (uint32_t)((int32_t)(int16_t)d3w * 2)));

    if (rd16(m, a5 + 0x1CF2u) != 0u) {                   /* 0x0CD928 tst.w $1cf2(a5) */
        a0 = rd32(m, a5 + 0x1D04u);                      /* 0x0CD92E */
        wr16(m, a0 - 2u, 0u);                            /* 0x0CD932 */
        wr16(m, a0 - 4u, 0u);                            /* 0x0CD936 */
        wr16(m, a0 - 6u, (uint16_t)r->d[3]);             /* 0x0CD93A move.w d3 */
        wr16(m, a0 - 8u, (uint16_t)r->d[1]);             /* 0x0CD93C */
        wr16(m, a0 - 10u, (uint16_t)r->d[0]);            /* 0x0CD93E */
        wr16(m, a0 - 12u, 0u);                           /* 0x0CD940 */
        wr16(m, a0 - 14u, 0u);                           /* 0x0CD944 */
        wr32(m, a0 - 18u, r->d[2]);                      /* 0x0CD948 move.l d2 */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x0CD94A */
        wr32(m, a5 + 0x1D04u, a0 - 18u);                 /* 0x0CD94E */
        r->a[0] = a0 - 18u;
    }

done:
    r->a[1] = a1;
    r->a[7] = sp + 4u;                                   /* 0x0CD952 rts */
}

/* 0x0CE028: tick the elevator controller. $4(A4) selects the state: 0 keeps
 * counting down the $6(A4) timer (0xCEBD8) and, when it runs out, either hands
 * the object to a per-player arm (0xCEC04, not translated) or to the elevator
 * scheduler 0xCEDF6 with (0xFFFF, $a(A4)) pushed and A0 = A4.
 * States > 0 (0xCEA66) and < 0 (0xCEA7A) are not translated. */
static int ea_ce028(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint16_t t;
    int rc;

    if ((int16_t)rd16(m, a4 + 0x004u) != 0) {            /* 0x0CE028 tst / 0x0CE02C beq */
        r->a[7] = sp + 4u;                               /* 0x0CE030 bmi / 0x0CE034 bra */
        return -1;
    }

    t = (uint16_t)(rd16(m, a4 + 0x006u) - 1u);           /* 0x0CEBD8 subq.w #1,$6(a4) */
    wr16(m, a4 + 0x006u, t);
    if ((int16_t)t > 0) {                                /* 0x0CEBDC bgt.b $cec02 */
        r->a[7] = sp + 4u;
        return 0;
    }
    r->a[0] = a5 - 0x842u;                               /* 0x0CEBDE lea -$842(a5),a0 */
    r->a[1] = a5 + 0x09Au;                               /* 0x0CEBE2 lea $9a(a5),a1 */
    /* 0x0CEBE6..0x0CEBF0: per-player arms own this object -> 0xCEC04 jump table. */
    if (rd32(m, r->a[0] + 0x42u) == a4 || rd32(m, r->a[1] + 0x42u) == a4) {
        r->a[7] = sp + 4u;
        return -1;
    }
    push_word(m, r, rd16(m, a4 + 0x00Au));               /* 0x0CEBF2 move.w $a(a4),-(a7) */
    push_word(m, r, 0xFFFFu);                            /* 0x0CEBF6 move.w #$ffff,-(a7) */
    r->a[0] = a4;                                        /* 0x0CEBFA movea.l a4,a0 */
    push_long(m, r, 0x0CEC00u);                          /* 0x0CEBFC bsr.w $cedf6 */
    rc = Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                       /* 0x0CEC00 addq.w #4,a7 */
    r->a[7] = sp + 4u;                                   /* 0x0CEC02 rts */
    return rc < 0 ? -1 : 0;
}

/* 0x0CDE96: save the anim state $4(A4) on the stack, tick the controller
 * (0xCE028), run the collision registration (0xCD892), then store the saved
 * state in $4A(A4) and park the object on 0x0CDEAE until the caller re-arms
 * it. */
static int ea_cde96(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    int rc = 0;

    push_word(m, r, rd16(m, a4 + 0x004u));               /* 0x0CDE96 move.w $4(a4),-(a7) */
    push_long(m, r, 0x0CDE9Eu);                          /* 0x0CDE9A bsr.w $ce028 */
    if (ea_ce028(m, r) < 0)
        rc = -1;
    push_long(m, r, 0x0CDEA2u);                          /* 0x0CDE9E bsr.w $cd892 */
    ea_cd892(m, r);
    wr16(m, a4 + 0x04Au, rd16(m, r->a[7]));              /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr32(m, a4, 0x000CDEAEu);                            /* 0x0CDEA6 move.l #$cdeae,(a4) */
    r->a[7] = sp + 4u;                                   /* 0x0CDEAC rts */
    return rc;
}

int Ea_0CDA24(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x07Eu));   /* 0x0CDA24 move.w $7e(a4),d0 */
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x1C04u)) {    /* 0x0CDA28 cmp.w ; 0x0CDA2C bcs */
        wr32(m, a4, 0u);                                 /* 0x0CDA2E clr.l (a4) */
        r->a[7] = sp + 4u;                               /* 0x0CDA30 rts */
        return 0;
    }
    if (rd16(m, a5 + 0x1BE4u) != 0u) {                   /* 0x0CDA32 tst.w ; 0x0CDA36 beq */
        wr32(m, a4, 0u);                                 /* 0x0CDA38 clr.l (a4) */
        r->a[7] = sp + 4u;                               /* 0x0CDA3A rts */
        return 0;
    }

    push_long(m, r, 0x0CDA1Cu);                          /* 0x0CDA18 bsr.w $cde96 */
    rc = ea_cde96(m, r);
    wr32(m, a4, 0x000CDA24u);                            /* 0x0CDA1C re-arm this entry */
    r->a[7] = sp + 4u;                                   /* 0x0CDA22 rts */
    return rc;
}
