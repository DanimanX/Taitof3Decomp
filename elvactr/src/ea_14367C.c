/* ROM 0x14367C: per-frame repaint of the 0x620000/0x627000 tile strips picked
 * by the -0x7EC2(A5) side flag, then a tail jump into 0x14328E, the object's
 * physics / sub-state / sprite-queue chain (1432AC 1432F8 143382 1435CC
 * 143610 14332A 143470) whose rts returns to this routine's caller.
 *
 * The first six instructions (0x14367C..0x143690) sit on the same bytes the
 * 0x143610 queue builder reads as its sprite-pointer table, so they are code
 * that also happens to be data. */
#include "ea_auto.h"

/* 0x1436AA / 0x1436C2 / ...: one word strip fill.  D0 is the dbra counter,
 * D1 the value; the pointer moves up for (a0)+ and down for -(a0). */
static void h_fill(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint16_t count,
                   uint16_t val, int backward)
{
    r->d[0] = set_word(r->d[0], count);
    r->d[1] = set_word(r->d[1], val);
    for (;;) {
        if (backward) {
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[1]);
        } else {
            wr16(m, a0, (uint16_t)r->d[1]);
            a0 += 2u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
}

/* 0x143580: take the first free 0xA-byte slot at A4+0x60 and seed it from the
 * two pushed words (x at (8,a6), kind at (0xA,a6)); link a6, saves D0/A0. */
static void h_143580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a6;

    r->a[7] -= 4u;                                   /* 0x143580 link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    push_movem(m, r, 0x0101u);                       /* 0x143584 movem d0/a0 */

    a0 = a4 + 0x0060u;                               /* 0x143588 */
    r->d[0] = set_word(r->d[0], 0x000Fu);
    for (;;) {
        if (rd16(m, a0) == 0) {                      /* 0x143590 tst.w/bne */
            wr16(m, a0, 0x0001u);                    /* 0x143596 */
            wr16(m, a0 + 0x02u, 0x0004u);            /* 0x14359A */
            wr16(m, a0 + 0x04u, rd16(m, a6 + 0x08u));/* 0x1435A0 (8,a6) */
            r->d[0] = set_word(r->d[0],
                               (uint16_t)(rd16(m, a5 + 0x1C9Eu) + 0xFFE0u));
            wr16(m, a0 + 0x06u, (uint16_t)r->d[0]);  /* 0x1435AE */
            wr16(m, a0 + 0x08u, rd16(m, a6 + 0x0Au));/* 0x1435B2 (0xA,a6) */
            break;                                   /* 0x1435B8 bra */
        }
        a0 += 0x000Au;                               /* 0x1435BC */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, r->a[7]);                      /* 0x1435C4 movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[6] = rd32(m, a6);                           /* 0x1435C8 unlk a6 */
    r->a[7] = a6 + 4u;
    r->a[7] += 4u;                                   /* 0x1435CA rts */
}

/* 0x1433A4: dispatch the sub-state word at A1+8 through the long table at
 * 0x1433B4 (3 real handlers; entry 3 is the bare rts at 0x1433B2). */
static void h_1433A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a1 = r->a[1];
    uint32_t tgt;

    r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x08u));      /* 0x1433A4 */
    tgt = rd32(m, 0x1433B4u +
               (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] * 4)); /* 0x1433A8 */
    r->a[2] = tgt;
    push_long(m, r, 0x1433B2u);                      /* 0x1433B0 jsr (a2) */

    if (tgt == 0x1433C4u) {                          /* state 0 */
        if ((int16_t)rd16(m, r->a[0]) < 0) {         /* 0x1433C4 tst.w/bpl */
            wr16(m, a1 + 0x08u, 0x0001u);            /* 0x1433CA */
            wr8(m, a4 + 0x23u, (uint8_t)(rd8(m, a4 + 0x23u) |
                                         (1u << (r->d[0] & 7u)))); /* 0x1433D0 */
        }
    } else if (tgt == 0x1433D6u) {                   /* state 1 */
        uint32_t d1 = rd32(m, a1 + 0x16u);           /* 0x1433D6 */
        uint32_t d2 = rd32(m, a1 + 0x1Au);

        wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + d1); /* 0x1433DE */
        wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + d2); /* 0x1433E2 */
        wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u); /* 0x1433E6 */
        if ((int32_t)rd32(m, a1 + 0x1Au) > 0x00060000) /* 0x1433EE ble */
            wr32(m, a1 + 0x1Au, 0x00060000u);        /* 0x1433FA */
        r->d[1] = d1;
        r->d[2] = d2;
        if ((int16_t)rd16(m, a1 + 0x12u) >= 0x03F0) { /* 0x143402 blt */
            wr8(m, a4 + 0x23u, (uint8_t)(rd8(m, a4 + 0x23u) &
                                         ~(1u << (r->d[0] & 7u)))); /* 0x14340C */
            wr16(m, a1 + 0x08u, 0x0002u);            /* 0x143410 */
            wr16(m, a1 + 0x0Au, 0x0001u);            /* 0x143416 */
            wr16(m, a1 + 0x0Cu, 0x0004u);            /* 0x14341C */
            wr16(m, a1 + 0x12u, 0x03F0u);            /* 0x143422 */
            wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + 0x8000u); /* 0x143428 */
            r->d[0] = set_word(r->d[0],
                               (uint16_t)(rd16(m, a4 + 0x0Au) + 0xFFE8u));
            push_word(m, r, 0x0001u);                /* 0x143438 */
            push_word(m, r, (uint16_t)r->d[0]);      /* 0x14343C */
            push_long(m, r, 0x143442u);              /* 0x14343E */
            h_143580(m, r);
            r->a[7] += 4u;                           /* 0x143442 addq.w #4,a7 */
            r->d[0] = set_word(r->d[0],
                               (uint16_t)(rd16(m, a4 + 0x0Au) + 0x0040u));
            push_word(m, r, 0x0000u);                /* 0x14344C */
            push_word(m, r, (uint16_t)r->d[0]);      /* 0x143450 */
            push_long(m, r, 0x143456u);              /* 0x143452 */
            h_143580(m, r);
            r->a[7] += 4u;                           /* 0x143456 addq.w #4,a7 */
        }
    } else if (tgt == 0x14345Au) {                   /* state 2 */
        uint16_t w = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u); /* 0x14345A */
        wr16(m, a1 + 0x0Cu, w);
        if ((int16_t)w <= 0) {                       /* 0x14345E bgt */
            wr16(m, a1 + 0x08u, 0x0003u);            /* 0x143462 */
            wr16(m, a1 + 0x0Au, 0x0002u);            /* 0x143468 */
        }
    }
    r->a[7] += 4u;                                   /* 0x1433B2 rts of jsr (a2) */
    r->a[7] += 4u;                                   /* 0x1433B2 rts */
}

/* 0x143382: run the sub-state dispatcher on both blocks of the object. */
static void h_143382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = a5 - 0x0842u;                          /* 0x143382 */
    r->a[1] = a4 + 0x0024u;
    r->d[0] = set_word(r->d[0], 0x0000u);
    push_long(m, r, 0x143392u);
    h_1433A4(m, r);

    r->a[0] = a5 + 0x009Au;                          /* 0x143392 */
    r->a[1] = a4 + 0x0042u;
    r->d[0] = set_word(r->d[0], 0x0001u);
    push_long(m, r, 0x1433A2u);
    h_1433A4(m, r);
    r->a[7] += 4u;                                   /* 0x1433A2 rts */
}

/* 0x143494: queue one 0x60-block sprite from the 0x143510/0x14351C tables. */
static void h_143494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;

    if ((int16_t)rd16(m, a0) >= 0)                    /* 0x143494 bpl */
        goto done;
    if (rd16(m, a1 + 0x08u) == 0)                     /* 0x14349A beq */
        goto done;

    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x4Eu)); /* 0x1434A2 */
    a2 = rd32(m, 0x143510u +
              (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x1434A6 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x14351Cu +
              (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2))); /* 0x1434AE */
    r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x0Eu)); /* 0x1434B6 */
    r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x12u)); /* 0x1434BA */
    r->d[3] = set_word(r->d[3], rd16(m, a1 + 0x0Au)); /* 0x1434BE */
    if ((uint16_t)r->d[3] != 0) {                     /* 0x1434C2 beq */
        r->d[0] = set_word(r->d[0],
                    (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x12u)));
        r->d[1] = set_word(r->d[1],
                    (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x16u)));
        r->d[4] = set_word(r->d[4],
                    (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu));
        r->d[1] = set_word(r->d[1],
                    (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4]));
    }
    a2 += (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 8); /* 0x1434D8 */
    r->d[3] = rd32(m, a2);                            /* 0x1434DC */
    a2 += 4u;
    r->d[0] = set_word(r->d[0],
                (uint16_t)((uint16_t)r->d[0] + rd16(m, a2))); /* 0x1434DE */
    a2 += 2u;
    r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] + rd16(m, a2))); /* 0x1434E0 */
    r->d[0] = set_word(r->d[0],
                (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    if (rd16(m, a5 + 0x1CF2u) == 0)                   /* 0x1434EA beq */
        goto done;

    {
        uint32_t a3 = rd32(m, a5 + 0x1D04u);          /* 0x1434F0 */
        a3 -= 2u; wr16(m, a3, 0x0000u);               /* 0x1434F4 clr.w */
        a3 -= 2u; wr16(m, a3, 0x0001u);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);
        a3 -= 2u; wr16(m, a3, 0x0000u);
        a3 -= 2u; wr16(m, a3, 0x0000u);
        a3 -= 4u; wr32(m, a3, r->d[3]);               /* 0x143504 */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a3);
        r->a[3] = a3;
    }
done:
    r->a[7] += 4u;                                    /* 0x14350E rts */
}

/* 0x143470: draw both 0x60-blocks of the object unless the 0x34FE lock. */
static void h_143470(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x34FEu) != 0) {                 /* 0x143470 beq */
        r->a[7] += 4u;
        return;
    }
    r->a[0] = a5 - 0x0842u;                           /* 0x14347A */
    r->a[1] = r->a[4] + 0x0024u;
    push_long(m, r, 0x143486u);
    h_143494(m, r);
    r->a[0] = a5 + 0x009Au;                           /* 0x143486 */
    r->a[1] = r->a[4] + 0x0042u;
    push_long(m, r, 0x143492u);
    h_143494(m, r);
    r->a[7] += 4u;                                    /* 0x143492 rts */
}

/* 0x1435CC: step the 16 animation timers at A4+0x60 through the word table at
 * 0x143602 (0,0,4,4,4,4,-1). */
static void h_1435CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x0060u, a1 = 0x143602u;

    r->d[0] = set_word(r->d[0], 0x000Fu);
    for (;;) {
        if (rd16(m, a0) != 0) {                       /* 0x1435D8 beq */
            uint16_t t = (uint16_t)(rd16(m, a0 + 0x02u) - 1u);
            wr16(m, a0 + 0x02u, t);                   /* 0x1435DE */
            if ((int16_t)t <= 0) {                    /* 0x1435E2 bgt */
                wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u)); /* 0x1435E6 */
                r->d[1] = set_word(r->d[1], rd16(m, a0));  /* 0x1435E8 */
                wr16(m, a0 + 0x02u,
                     rd16(m, a1 + (uint32_t)((int32_t)(int16_t)
                            (uint16_t)r->d[1] * 2)));      /* 0x1435EA */
                if ((int16_t)rd16(m, a0 + 0x02u) < 0)      /* 0x1435F0 bpl */
                    wr16(m, a0, 0x0000u);                  /* 0x1435F4 */
            }
        }
        a0 += 0x000Au;                                /* 0x1435F8 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                    /* 0x143600 rts */
}

/* 0x143610: queue every active A4+0x60 slot; the sprite pointer comes from the
 * long table at 0x14367C, indexed by the slot's state word. */
static void h_143610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = a4 + 0x0060u, a1 = 0x14367Cu;

    if (rd16(m, a5 + 0x34FEu) != 0) {                 /* 0x143610 beq */
        r->a[7] += 4u;
        return;
    }
    r->d[0] = set_word(r->d[0], 0x000Fu);             /* 0x143622 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x1BC4u)); /* 0x143626 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x1BC6u)); /* 0x14362A */
    for (;;) {
        r->d[3] = set_word(r->d[3], rd16(m, a0));     /* 0x14362E */
        if ((uint16_t)r->d[3] != 0) {                 /* 0x143630 beq */
            r->d[4] = set_word(r->d[4], rd16(m, a0 + 0x04u)); /* 0x143634 */
            r->d[5] = set_word(r->d[5], rd16(m, a0 + 0x06u)); /* 0x143638 */
            r->d[4] = set_word(r->d[4],
                        (uint16_t)((uint16_t)r->d[4] - (uint16_t)r->d[1]));
            r->d[5] = set_word(r->d[5],
                        (uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[2]));
            r->d[6] = set_word(r->d[6],
                        (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu));
            r->d[4] = set_word(r->d[4],
                        (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[6]));
            if (rd16(m, a5 + 0x1CF2u) != 0) {         /* 0x14364A beq */
                uint32_t a2 = rd32(m, a5 + 0x1D04u);  /* 0x143650 */
                a2 -= 2u; wr16(m, a2, 0x0000u);       /* 0x143654 clr.w */
                a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x08u));
                a2 -= 2u; wr16(m, a2, 0x004Eu);
                a2 -= 2u; wr16(m, a2, (uint16_t)r->d[5]);
                a2 -= 2u; wr16(m, a2, (uint16_t)r->d[4]);
                a2 -= 2u; wr16(m, a2, 0x0000u);
                a2 -= 2u; wr16(m, a2, 0x0000u);
                a2 -= 4u;
                wr32(m, a2, rd32(m, a1 +
                        (uint32_t)((int32_t)(int16_t)
                                   (uint16_t)r->d[3] * 4))); /* 0x143666 */
                wr16(m, a5 + 0x1CF2u,
                     (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
                wr32(m, a5 + 0x1D04u, a2);
                r->a[2] = a2;
            }
        }
        a0 += 0x000Au;                                /* 0x143672 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                    /* 0x14367A rts */
}

/* 0x14332A: queue the object's own 0x37E16 sprite unless the 0x34FE lock. */
static void h_14332A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0;

    if (rd16(m, a5 + 0x34FEu) != 0) {                 /* 0x14332A beq */
        r->a[7] += 4u;
        return;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Au)); /* 0x143334 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0Eu)); /* 0x143338 */
    r->d[0] = set_word(r->d[0],
                (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x12u)));
    r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x16u)));
    r->d[0] = set_word(r->d[0],
                (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu));
    r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]));
    if (rd16(m, a5 + 0x1CF2u) == 0) {                 /* 0x14335A beq */
        r->a[7] += 4u;
        return;
    }
    a0 = rd32(m, a5 + 0x1D04u);                       /* 0x14335C */
    a0 -= 2u; wr16(m, a0, 0x0000u);                   /* 0x143360 clr.w */
    a0 -= 2u; wr16(m, a0, 0x0001u);
    a0 -= 2u; wr16(m, a0, 0x004Cu);
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);
    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 4u; wr32(m, a0, 0x00037E16u);               /* 0x143372 */
    wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a0);
    r->a[0] = a0;
    r->a[7] += 4u;                                    /* 0x143380 rts */
}

/* 0x1432AC: advance the two 32-bit velocities at A4+0x16/0x1A. */
static void h_1432AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x1Au);                /* 0x1432AC */

    wr32(m, a4 + 0x1Au, rd32(m, a4 + 0x1Au) + 0xFFFFF000u); /* 0x1432B0 */
    if ((int32_t)rd32(m, a4 + 0x1Au) < (int32_t)0xFFFC0000u) /* 0x1432B8 bge */
        wr32(m, a4 + 0x1Au, 0xFFFC0000u);             /* 0x1432C4 */
    wr32(m, a4 + 0x12u, rd32(m, a4 + 0x12u) + d0);    /* 0x1432CC */
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x08u) - 1u); /* 0x1432D0 */
        wr16(m, a4 + 0x08u, w);
        if ((int16_t)w > 0) {                         /* 0x1432D4 bgt */
            r->d[0] = d0;
            r->a[7] += 4u;
            return;
        }
    }
    wr16(m, a4 + 0x08u, 0x0004u);                     /* 0x1432D8 */
    r->d[0] = set_word(d0, rd16(m, a4 + 0x0Au));      /* 0x1432DE */
    r->d[0] = set_word(r->d[0],
                (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x12u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0040u));
    push_word(m, r, 0x0000u);                         /* 0x1432EA */
    push_word(m, r, (uint16_t)r->d[0]);               /* 0x1432EE */
    push_long(m, r, 0x1432F4u);                       /* 0x1432F0 */
    h_143580(m, r);
    r->a[7] += 4u;                                    /* 0x1432F4 addq.w #4,a7 */
    r->a[7] += 4u;                                    /* 0x1432F6 rts */
}

/* 0x1432F8: integrate the vertical velocity at A4+0x1E into A4+0x16. */
static void h_1432F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x1Eu);                /* 0x1432F8 */

    if (d0 == 0 && rd32(m, a4 + 0x16u) == 0) {        /* 0x1432FC/0x143304 */
        r->d[0] = d0;
        r->a[7] += 4u;
        return;
    }
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + 0xFFFFE000u); /* 0x143308 */
    wr32(m, a4 + 0x16u, rd32(m, a4 + 0x16u) + d0);    /* 0x143310 */
    if ((int32_t)rd32(m, a4 + 0x16u) < 0) {           /* 0x143314 bpl */
        wr32(m, a4 + 0x16u, 0u);                      /* 0x143318 */
        wr32(m, a4 + 0x1Eu, 0u);                      /* 0x143320 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                    /* 0x143328 rts */
}

int Ea_14367C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x14367C..0x143690: the 0x143610 sprite-pointer table, executed as code */
    r->d[0] &= 0xFFFFFF00u;                           /* 0x14367C ori.b #$0,d0 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] | 0x0Au) & 0xFFu); /* 0x143680 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] | 0x32u) & 0xFFu); /* 0x143684 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] | 0x5Au) & 0xFFu); /* 0x143688 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] | 0x82u) & 0xFFu); /* 0x14368C */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] | 0xAAu) & 0xFFu); /* 0x143690 */

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x143694/0x143698 */
        h_fill(m, r, 0x6261D0u, 0x0000u, 0x00FFu, 1); /* 0x1436B4 */
    } else {
        h_fill(m, r, 0x626030u, 0x0000u, 0x00FFu, 0); /* 0x14369C */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x1436C8/0x1436CC */
        h_fill(m, r, 0x6263D0u, 0x0000u, 0x77FFu, 1); /* 0x1436E8 */
    } else {
        h_fill(m, r, 0x626230u, 0x0000u, 0x77FFu, 0); /* 0x1436D0 */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x1436FC/0x143700 */
        h_fill(m, r, 0x6265D0u, 0x0000u, 0x7000u, 1); /* 0x14371C */
    } else {
        h_fill(m, r, 0x626430u, 0x0000u, 0x7000u, 0); /* 0x143704 */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x143730/0x143734 */
        h_fill(m, r, 0x6205CEu, 0x00E6u, 0x1800u, 1); /* 0x143750 */
    } else {
        h_fill(m, r, 0x620432u, 0x00E6u, 0x1800u, 0); /* 0x143738 */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x143764/0x143768 */
        h_fill(m, r, 0x6273D0u, 0x0000u, 0x300Fu, 1); /* 0x143784 */
    } else {
        h_fill(m, r, 0x627230u, 0x0000u, 0x300Fu, 0); /* 0x14376C */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x143798/0x14379C */
        h_fill(m, r, 0x6275D0u, 0x0000u, 0xF300u, 1); /* 0x1437B8 */
    } else {
        h_fill(m, r, 0x627430u, 0x0000u, 0xF300u, 0); /* 0x1437A0 */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x1437CC/0x1437D0 */
        h_fill(m, r, 0x6277D0u, 0x0000u, 0x16AEu, 1); /* 0x1437EC */
    } else {
        h_fill(m, r, 0x627630u, 0x0000u, 0x16AEu, 0); /* 0x1437D4 */
    }

    if (rd16(m, a5 - 0x7EC2u) != 0) {                 /* 0x143800/0x143804 */
        h_fill(m, r, 0x6207CEu, 0x00E6u, 0x1C00u, 1); /* 0x143820 */
    } else {
        h_fill(m, r, 0x620632u, 0x00E6u, 0x1C00u, 0); /* 0x143808 */
    }

    wr16(m, a4, 0x0000u);                             /* 0x143834 */
    wr16(m, a4 + 0x04u, 0x77FFu);                     /* 0x143838 */

    /* 0x14383E bra.w 0x14328E: the object update chain, whose rts returns */
    push_long(m, r, 0x143292u);                       /* 0x14328E bsr 1432AC */
    h_1432AC(m, r);
    push_long(m, r, 0x143296u);                       /* 0x143292 bsr 1432F8 */
    h_1432F8(m, r);
    push_long(m, r, 0x14329Au);                       /* 0x143296 bsr 143382 */
    h_143382(m, r);
    push_long(m, r, 0x14329Eu);                       /* 0x14329A bsr 1435CC */
    h_1435CC(m, r);
    push_long(m, r, 0x1432A2u);                       /* 0x14329E bsr 143610 */
    h_143610(m, r);
    push_long(m, r, 0x1432A6u);                       /* 0x1432A2 bsr 14332A */
    h_14332A(m, r);
    push_long(m, r, 0x1432AAu);                       /* 0x1432A6 bsr 143470 */
    h_143470(m, r);
    r->a[7] += 4u;                                    /* 0x1432AA rts */
    return 0;
}
